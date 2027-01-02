// GAME_EXTRA_FLAGS: -mvu0-use-vf0-vf5
// SPDX-License-Identifier: GPL-3.0-only
/* Adapted 2027-01-02 from OpenRAC/rac4-decomp contributors.
 * https://github.com/OpenRAC/rac4-decomp/tree/edeadfc0501c3dcebb85f47b45071e6ea7ea41cd
 * src/game/math/vector_turn_toward.c
 * ProjectRYNO types, names and boot object bindings. See drawCamera.LICENSE.
 */
#include "effectVu.h"

extern f32 FastArcSin(f32);
extern f32 Lerp___dupe2(f32, f32, f32);

/* The length of v. */
static inline f32 length(s128 v)
{
	s128 saved[2];
	s32 acc;

	return vu0_read_x(vu0_sqrt(vu0_sum_acc(vu0_mul(v, v), vu0_ones(), acc), saved));
}

/* A unit axis and half an angle as a quaternion. */
static inline void half_turn(s128 *axis, f32 half)
{
	f32 pair[2];
	s32 vf15;

	vu0_sin_cos(half, pair, vf15);
	*axis = vu0_scale_xyz(*axis, vu0_float_x(pair[0]));
	*axis = vu0_set_w(*axis, vu0_w_float(pair[1]));
}

/* Turns one direction towards another by a part of the angle between them, but by a least step; unit says that both have length 1, blend that the length goes over from one to the other. */
GAME_SECTION(VecSlerp) s128 VecSlerp(void *context, s128 from, s128 to, f32 part, f32 least, s32 unit, s32 blend)
{
	s128 axis;
	s128 result;
	f32 cosine;
	f32 from_length;
	f32 to_length;
	f32 angle;
	s32 acc;

	axis = vu0_cross_acc(to, from, to, acc);
	vu0_normalize(&axis);
	{
		s128 saved[1];

		saved[0] = vu0_sum_acc(vu0_mul(from, to), vu0_ones(), acc);
		cosine = vu0_read_x(saved[0]);
	}
	if (!unit) {
		f32 size;

		from_length = length(from);
		to_length = length(to);
		size = from_length * to_length;
		if (size == 0.0f) {
			return to;
		}
		cosine = cosine / size;
	} else {
		from_length = to_length = 1.0f;
	}
	angle = 1.5707964f - FastArcSin(cosine);
	if (least > 0.0f) {
		if (angle < least) {
			if (blend || unit) {
				result = to;
			} else {
				result = vu0_resize_own(to, from_length);
			}
			return result;
		}
		if (angle * part < least) {
			part = least / angle;
			angle = least;
		} else {
			angle = angle * part;
		}
	} else {
		angle = angle * part;
	}
	half_turn(&axis, angle * 0.5f);
	result = vu0_spin_acc(from, vu0_scale(axis, vu0_root2_x()), acc);
	if (blend && !unit) {
		result = vu0_resize_own(result, Lerp___dupe2(from_length, to_length, part));
	}
	return result;
}
