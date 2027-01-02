// GAME_EXTRA_FLAGS: -mvu0-use-vf0-vf3 -ffast-math
// SPDX-License-Identifier: GPL-3.0-only
// License text in drawCamera.LICENSE
/*
 * Adapted on 2027-01-02 from OpenRAC rac4-decomp contributors.
 * https://github.com/OpenRAC/rac4-decomp/tree/edeadfc0501c3dcebb85f47b45071e6ea7ea41cd
 * src/game/math/matrix_get_euler_angles.c
 * ProjectRYNO types, symbol bindings, vector helpers and boot section layout.
 */
#include "mobyutilVector.h"

extern f32 FastArcTan(f32, f32);

static inline f32 length_xy(s128 *v)
{
	s128 saved[2];
	s128 sum = vu0_sum_xy(vu0_square(*v));
	s128 root;
	root = vu0_sqrt(sum, saved);
	return vu0_read_x(root);
}

static inline void sin_cos(f32 angle, f32 *sine, f32 *cosine)
{
	f32 pair[2];
	s32 vf15;

	vu0_sin_cos(angle, pair, vf15);
	*sine = pair[0];
	*cosine = pair[1];
}

/* Extracts three rotation angles from a matrix: the second and third from the direction of its
   first row, then the first from its second row with those two turns undone. */
GAME_SECTION(DecomposeMtx4ToAng) void DecomposeMtx4ToAng(f32 *matrix, f32 *angles)
{
	f32 *forward = matrix;
	f32 sin_a, cos_a, x, y, z, first;
	angles[1] = FastArcTan(length_xy((s128 *)matrix), -forward[2]);
	angles[2] = FastArcTan(forward[0], forward[1]);
	if (__builtin_fabsf(angles[2]) > 1e-5f) {
		sin_cos(-angles[2], &sin_a, &cos_a);
		x = cos_a * matrix[4] - sin_a * matrix[5];
		y = sin_a * matrix[4] + cos_a * matrix[5];
	} else {
		x = matrix[4];
		y = matrix[5];
	}
	if (__builtin_fabsf(angles[1]) > 1e-5f) {
		sin_cos(-angles[1], &sin_a, &cos_a);
		z = -sin_a * x + cos_a * matrix[6];
		x = cos_a * x + sin_a * matrix[6];
	} else {
		z = matrix[6];
	}
	first = FastArcTan(__builtin_sqrtf(x * x + y * y), z);
	angles[0] = first;
	if (y < 0.0f) {
		if (first < 0.0f) angles[0] = -3.14159274f - first;
		else angles[0] = 3.14159274f - first;
	}
}
