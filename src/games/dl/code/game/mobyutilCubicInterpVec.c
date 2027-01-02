// GAME_EXTRA_FLAGS: -mvu0-use-vf0-vf5
// SPDX-License-Identifier: GPL-3.0-only
// License text in drawCamera.LICENSE
/*
 * Adapted on 2027-01-02 from OpenRAC rac4-decomp contributors.
 * https://github.com/OpenRAC/rac4-decomp/tree/edeadfc0501c3dcebb85f47b45071e6ea7ea41cd
 * src/game/math/vector_cubic_curve.c
 * ProjectRYNO types, symbol bindings, vector helpers and boot section layout.
 */
#include "mobyutilVector.h"

/* Gives the point at t of a cubic curve through two ends with two handles; w is zero. */
GAME_SECTION(MB_CubicInterpVec) s128 MB_CubicInterpVec(s128 start, s128 end, s128 from, s128 to, f32 t)
{
	s128 cubic;
	s128 square;
	s128 linear;

	if (t == 0.0f) {
		return start;
	}
	if (t == 1.0f) {
		return end;
	}
	square = vu0_sub_xyz(to, end);
	linear = vu0_sub_xyz(end, from);
	cubic = vu0_copy(square);
	square = vu0_sub_xyz(square, vu0_sub_xyz(from, start));
	square = vu0_scale_xyz(square, vu0_float_x(t * t));
	cubic = vu0_scale_xyz(cubic, vu0_float_x(t * t * t));
	cubic = vu0_add_xyz(cubic, square);
	linear = vu0_scale_xyz(linear, vu0_float_x(t));
	cubic = vu0_add_xyz(cubic, linear);
	cubic = vu0_add_xyz(cubic, start);
	return vu0_set_w(cubic, vu0_w_bits(0));
}
