// GAME_EXTRA_FLAGS: -mvu0-use-vf0-vf5
// SPDX-License-Identifier: GPL-3.0-only
// License text in drawCamera.LICENSE
/*
 * Adapted on 2027-01-02 from OpenRAC rac4-decomp contributors.
 * https://github.com/OpenRAC/rac4-decomp/tree/edeadfc0501c3dcebb85f47b45071e6ea7ea41cd
 * src/game/math/vector_spring.c
 * ProjectRYNO types, symbol bindings, vector helpers and boot section layout.
 */
#include "mobyutilVector.h"

extern void GainDampLimit(f32 *, f32, f32, f32, f32);

static inline f32 length_of(s128 to)
{
	s128 saved[2];
	s128 ones = vu0_ones();
	s128 sq = vu0_square(to);
	ones = vu0_sum_xyz(sq, ones);
	ones = vu0_sqrt(ones, saved);
	return vu0_read_x(saved[1]);
}

/* Springs a position towards a target by a sprung rate and returns the distance left; snaps when close. */
GAME_SECTION(AccelDelt___dupe2) f32 AccelDelt___dupe2(s128 *position, s128 *target, f32 *rate, f32 gain, f32 damping, f32 cap)
{
	s128 to;
	f32 distance, left;
	{
		s128 pos = *position;
		to = *target;
		VU0_OP("vsub.xyz %0, %0, %1" : "+j"(to) : "j"(pos));
		distance = length_of(to);
	}
	GainDampLimit(rate, distance, gain, damping, cap);
	{
		to = vu0_resize_at(&to, *rate);
		*position = vu0_add_xyz(*position, to);
	}
	left = distance - *rate;
	if (__builtin_fabsf(left) < cap * 0.01f) {
		*position = *target;
		*rate = 0.0f;
		return *rate;
	}
	return left;
}
