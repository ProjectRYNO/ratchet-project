// GAME_EXTRA_FLAGS: -mvu0-use-vf0-vf5
// SPDX-License-Identifier: GPL-3.0-only
// License text in drawCamera.LICENSE
/*
 * Adapted on 2027-01-02 from OpenRAC rac4-decomp contributors.
 * https://github.com/OpenRAC/rac4-decomp/tree/edeadfc0501c3dcebb85f47b45071e6ea7ea41cd
 * src/game/math/matrix_turn_half_toward.c
 * ProjectRYNO types, symbol bindings, vector helpers and boot section layout.
 */
#include "mobyutilVector.h"

extern void FastMemCopy(void *, const void *, u32);

static inline s128 unit_of(s128 v)
{
	s128 r, *unit = &r;

	r = v;
	vu0_normalize(unit);
	return r;
}

static inline f32 length_of(s128 v)
{
	s128 saved[2];
	s32 acc;
	s128 root = vu0_sqrt(vu0_sum_acc(vu0_mul(v, v), vu0_ones(), acc), saved);
	return vu0_read_x(root);
}

/* Rotates the three rows of a matrix half way from its third row toward a direction, and copies
   the rotation rows to the last argument when it is given. */
GAME_SECTION(MB_AlignWithNormal) void MB_AlignWithNormal(s128 *matrix, s128 direction, void *rotation_out)
{
	s128 rows[3];
	s128 half, x, y, z;
	f32 len;
	s32 state, acc;

	half = unit_of(direction);
	half = vu0_scale_xyz(vu0_cross_xyz(half, matrix[2], half), vu0_const_x(0x3f000000));
	len = length_of(half);
	x = matrix[0];
	y = matrix[1];
	z = matrix[2];
	half = vu0_set_w(half, vu0_w_float(-fastSqrt(1.0f - len * len)));
	vu0_quat_rows(rows, half, state, acc);
	matrix[0] = vu0_quat_turn_row(x, state, acc);
	matrix[1] = vu0_quat_turn_row(y, state, acc);
	matrix[2] = vu0_quat_turn_row(z, state, acc);
	if (rotation_out != 0) FastMemCopy(rotation_out, rows, 0x30);
}
