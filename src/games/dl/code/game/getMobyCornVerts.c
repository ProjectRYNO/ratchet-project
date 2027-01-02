// GAME_EXTRA_FLAGS: -mvu0-use-vf0-vf4
// SPDX-License-Identifier: GPL-3.0-only
/* Adapted for ProjectRYNO on 2027-01-02 from OpenRAC rac4-decomp contributors,
 * https://github.com/OpenRAC/rac4-decomp/tree/edeadfc0501c3dcebb85f47b45071e6ea7ea41cd
 * src/game/moby/moby_get_bangle_points.c and include/vu0.h.
 * Local types, symbols and sections.
 * See drawCamera.LICENSE for license terms. */
#include "common.h"
#include "types.h"
#include "game_section.h"

static inline s128 vu0_scale(s128 a, s128 b)
{
	s128 result;
	__asm__("vmulx.xyzw %0, %1, %2x" : "=j"(result) : "j"(a), "j"(b));
	return result;
}

static inline s128 vu0_scale_f(s128 v, f32 scale)
{
	s128 factor;
	s64 bits = *(s32 *)&scale;
	__asm__("qmtc2 %2, %1\n\tvmulx.xyz %0, %0, %1x" : "+j"(v), "=&j"(factor) : "r"(bits));
	return v;
}

static inline s128 vu0_add_xyz(s128 a, s128 b)
{
	__asm__("vadd.xyz %0, %0, %1" : "+j"(a) : "j"(b));
	return a;
}

static inline s128 vu0_set_w(s128 v, s128 other)
{
	__asm__("vmove.w %0, %1" : "+j"(v) : "j"(other));
	return v;
}

static inline s128 vu0_float_x(f32 value)
{
	s128 x;
	__asm__("move %0, %1" : "=r"(x) : "r"(value));
	return x;
}

static inline s128 vu0_turn(s128 v, const s128 *m)
{
	s128 r;
	s32 acc;
	__asm__("vmulax.xyzw ACC, %1, %2x" : "=l"(acc) : "j"(m[0]), "j"(v));
	__asm__("vmadday.xyzw ACC, %2, %3y" : "=l"(acc) : "0"(acc), "j"(m[1]), "j"(v));
	__asm__("vmaddaz.xyzw ACC, %2, %3z" : "=l"(acc) : "0"(acc), "j"(m[2]), "j"(v));
	__asm__("vmaddw.xyzw %0, $vf0, %2w" : "=&j"(r) : "l"(acc), "j"(v));
	return r;
}

static inline s128 vu0_unit_r(void)
{
	register s128 unit __asm__("vf0");
	return unit;
}

typedef struct moby {
	/* 0x00 */ u8 pad0[0x10];
	/* 0x10 */ s128 position;
	/* 0x20 */ u8 pad20[4];
	/* 0x24 */ u8 *cls;
	/* 0x28 */ u8 pad28[0x70 - 0x28];
	/* 0x70 */ f32 scale;
	/* 0x74 */ u8 pad74[0xc0 - 0x74];
	/* 0xc0 */ s128 rows[3];
} moby_t;

extern void FastVectorFromSignedShorts(s128 *, s64);

/* Writes the centre of bangle 'bangle' in world space and, when asked, its points scaled by the moby; returns the point count. */

GAME_SECTION(GetMobyCornVerts) s32 GetMobyCornVerts(moby_t *moby, s128 *center, s128 *points, s32 bangle)
{
	u8 *cls = moby->cls;
	s32 bangle_count = *(s16 *)(cls + 0x2e);
	u8 *table;
	u8 *entry;
	u8 *data;
	s32 point_count;
	s32 i;
	s128 *p;

	if (bangle_count == 0) {
		return 0;
	}
	table = cls + (bangle_count << 4);
	entry = (u8 *)(bangle + (s32)table);
	if (entry[1] == 0xff) {
		return 0;
	}
	data = table + (entry[1] << 4);
	*center = vu0_scale(*(s128 *)data, vu0_float_x(moby->scale * (1.0f / 1024.0f)));
	data += 0x10;
	*center = vu0_turn(*center, moby->rows);
	*center = vu0_add_xyz(*center, moby->position);
	point_count = *(s16 *)(data + 6);
	if (points != 0 && point_count > 0) {
		p = points;
		i = point_count;
		do {
			i--;
			FastVectorFromSignedShorts(p, *(s64 *)data);
			data += 8;
			*p = vu0_scale_f(*p, moby->scale * (1.0f / 1024.0f));
			*p = vu0_set_w(*p, vu0_unit_r());
			p++;
		} while (i);
	}
	return point_count;
}
