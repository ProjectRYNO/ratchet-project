// GAME_EXTRA_FLAGS: -mvu0-use-vf0-vf8
// SPDX-License-Identifier: GPL-3.0-only
/* Adapted for ProjectRYNO on 2027-01-02 from OpenRAC rac4-decomp contributors,
 * https://github.com/OpenRAC/rac4-decomp/tree/edeadfc0501c3dcebb85f47b45071e6ea7ea41cd
 * src/game/animation/moby_joint_world_matrix.c and include/vu0.h.
 * Local types, symbols and sections.
 * See drawCamera.LICENSE for license terms. */
#include "common.h"
#include "types.h"
#include "game_section.h"

static inline s128 vu0_add_xyz(s128 a, s128 b)
{
	__asm__("vadd.xyz %0, %0, %1" : "+j"(a) : "j"(b));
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
#define vu0_turn_clear(v, x, y, z, acc)                                       \
	__extension__({                                                           \
		s128 v_ = (v), r_;                                                   \
		__asm__("vsuba.xyzw ACC, $vf0, $vf0" : "=l"(acc));                    \
		__asm__("vmaddax.xyz ACC, %1, %2x" : "+l"(acc) : "j"(x), "j"(v_));    \
		__asm__("vmadday.xyz ACC, %1, %2y" : "+l"(acc) : "j"(y), "j"(v_));    \
		__asm__("vmaddaz.xyz ACC, %1, %2z" : "+l"(acc) : "j"(z), "j"(v_));    \
		__asm__("vmaddw.xyzw %0, $vf0, %1w" : "=&j"(r_) : "j"(v_), "l"(acc)); \
		r_;                                                                   \
	})

typedef struct moby {
	/* 0x00 */ u8 pad0[0x10];
	/* 0x10 */ s128 position;
	/* 0x20 */ u8 pad20[0x50];
	/* 0x70 */ f32 scale;
	/* 0x74 */ u8 pad74[0x4c];
	/* 0xc0 */ s128 basis[3];
} moby_t;

extern s128 *GetMobyAnimJointMat(moby_t *, s32);

/* Turns the four rows of a matrix by another one. */

static inline void turn_all(s128 *m, const s128 *by)
{
	s128 a = m[0], b = m[1], c = m[2], d = m[3];
	s128 x = by[0], y = by[1], z = by[2];
	s32 acc;

	m[0] = vu0_turn_clear(a, x, y, z, acc);
	m[1] = vu0_turn_clear(b, x, y, z, acc);
	m[2] = vu0_turn_clear(c, x, y, z, acc);
	m[3] = vu0_turn_clear(d, x, y, z, acc);
}

/* Gives a joint of an object as a matrix in the world, its place scaled by the object's own size. */

GAME_SECTION(GetMobyJointMatrix) void GetMobyJointMatrix(moby_t *moby, s32 joint, s128 *out)
{
	f32 scale = moby->scale * (1.0f / 1024.0f);
	s128 *matrix = GetMobyAnimJointMat(moby, joint);

	out[0] = matrix[0];
	out[1] = matrix[1];
	out[2] = matrix[2];
	out[3] = matrix[3];
	out[3] = vu0_scale_xyz(out[3], vu0_float_x(scale));
	turn_all(out, moby->basis);
	out[3] = vu0_add_xyz(out[3], moby->position);
}
