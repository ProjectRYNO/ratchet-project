// GAME_EXTRA_FLAGS: -mvu0-use-vf0-vf3
// SPDX-License-Identifier: GPL-3.0-only
/* Adapted for ProjectRYNO on 2027-01-02 from OpenRAC rac4-decomp contributors,
 * https://github.com/OpenRAC/rac4-decomp/tree/edeadfc0501c3dcebb85f47b45071e6ea7ea41cd
 * src/game/collision/moby_set_collision_sphere.c and include/vu0.h.
 * Local types, symbols and sections.
 * See drawCamera.LICENSE for license terms. */
#include "common.h"
#include "types.h"
#include "game_section.h"

static inline s128 vu0_axis_w(void)
{
	s128 v;
	__asm__("qmfc2 %0, $vf0" : "=r"(v));
	return v;
}

static inline s128 vu0_sub_xyz(s128 a, s128 b)
{
	__asm__("vsub.xyz %0, %0, %1" : "+j"(a) : "j"(b));
	return a;
}

static inline s128 vu0_scale_xyz(s128 v, s128 scale)
{
	__asm__("vmulx.xyz %0, %0, %1x" : "+j"(v) : "j"(scale));
	return v;
}

static inline s128 vu0_float_x(f32 value)
{
	s128 x;
	__asm__("move %0, %1" : "=r"(x) : "r"(value));
	return x;
}

static inline s128 vu0_turn4(s128 v, const s128 *m)
{
	s128 r;
	s32 acc;
	__asm__("vmulax.xyzw ACC, %1, %2x" : "=l"(acc) : "j"(m[0]), "j"(v));
	__asm__("vmadday.xyzw ACC, %2, %3y" : "=l"(acc) : "0"(acc), "j"(m[1]), "j"(v));
	__asm__("vmaddaz.xyzw ACC, %2, %3z" : "=l"(acc) : "0"(acc), "j"(m[2]), "j"(v));
	__asm__("vmaddw.xyzw %0, %2, %3w" : "=j"(r) : "l"(acc), "j"(m[3]), "j"(v));
	return r;
}

static inline s128 vu0_low_pair(s128 hi, s128 lo)
{
	s128 r;
	__asm__("pextlw %0, %z2, %1" : "=r"(r) : "r"(lo), "rJ"(hi));
	return r;
}

static inline s128 vu0_high_pair(s128 hi, s128 lo)
{
	s128 r;
	__asm__("pextuw %0, %z2, %1" : "=r"(r) : "r"(lo), "rJ"(hi));
	return r;
}

static inline s128 vu0_upper_pair(s128 hi, s128 lo)
{
	s128 r;
	__asm__("pcpyud %0, %2, %1" : "=r"(r) : "r"(hi), "r"(lo));
	return r;
}

static inline s128 vu0_lower_pair(s128 hi, s128 lo)
{
	s128 r;
	__asm__("pcpyld %0, %2, %1" : "=r"(r) : "r"(lo), "r"(hi));
	return r;
}

static inline void vu0_transpose(s128 *out, const s128 *in)
{
	s128 a = in[0], b = in[1], c = in[2], d = in[3];
	s128 ab;
	s128 cd;
	s128 ab2;
	s128 cd2;

	cd = vu0_low_pair(d, c);
	ab = vu0_low_pair(b, a);
	cd2 = vu0_high_pair(d, c);
	ab2 = vu0_high_pair(b, a);
	out[0] = vu0_lower_pair(cd, ab);
	out[1] = vu0_upper_pair(cd, ab);
	out[2] = vu0_lower_pair(cd2, ab2);
	out[3] = vu0_upper_pair(cd2, ab2);
}

typedef struct collisionSphere {
	/* 0x00 */ s32 f0;
	/* 0x04 */ f32 range;
	/* 0x08 */ u8 pad8[8];
	/* 0x10 */ f32 center[4];
} collisionSphere_t;

typedef struct collisionSphereTable {
	/* 0x00 */ s32 f0;
	/* 0x04 */ s32 size;
	/* 0x08 */ u8 pad8[8];
	/* 0x10 */ collisionSphere_t spheres[1];
} collisionSphereTable_t;

typedef struct moby {
	/* 0x00 */ u8 pad00[0x10];
	/* 0x10 */ s128 pos;
	/* 0x20 */ u8 pad20[0x50];
	/* 0x70 */ f32 scale;
	/* 0x74 */ u8 pad74[0x24];
	/* 0x98 */ collisionSphereTable_t *table;
	/* 0x9c */ u8 pad9C[0x24];
	/* 0xc0 */ s128 basis[4];
} moby_t;

static inline void copy_rows(s128 *out, const s128 *in)
{
	out[0] = in[0];
	out[1] = in[1];
	out[2] = in[2];
	out[3] = vu0_axis_w();
}

static inline void store(f32 *p, s128 v)
{
	*(s128 *)p = v;
}

/* Stores a sphere of the object's table: a world point in the object's own axes, its radius and its range, all in model units. */

GAME_SECTION(SetMobyCollPill) void SetMobyCollPill(moby_t *moby, s32 index, s128 *center, f32 radius, f32 range)
{
	u8 *data = (u8 *)moby->table;

	if (index < ((collisionSphereTable_t *)data)->size >> 5) {
		s128 inverse[4];
		s128 local[1];
		s128 offset, p;
		f32 scale;

		data += index * sizeof(collisionSphere_t) + 0x10;

		copy_rows(inverse, moby->basis);
		scale = 1024.0f / moby->scale;
		p = moby->pos;
		offset = *center;
		vu0_transpose(inverse, inverse);
		offset = vu0_sub_xyz(offset, p);
		local[0] = vu0_turn4(offset, inverse);
		*(s128 *)((collisionSphere_t *)data)->center = vu0_scale_xyz(local[0], vu0_float_x(scale));
		((collisionSphere_t *)data)->range = range * scale;
		((collisionSphere_t *)data)->center[3] = radius * scale;
	}
}
