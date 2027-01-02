// GAME_EXTRA_FLAGS: -mvu0-use-vf0-vf6
// SPDX-License-Identifier: GPL-3.0-only
/* Adapted 2027-01-02 from OpenRAC/rac4-decomp contributors.
 * https://github.com/OpenRAC/rac4-decomp/tree/edeadfc0501c3dcebb85f47b45071e6ea7ea41cd
 * src/game/math/segment_nearest_point_xy.c
 * ProjectRYNO types, names and boot object bindings. See drawCamera.LICENSE.
 */
#include "pathVu.h"

/* Dot product of two directions. */
static inline f32 dot(s128 a, s128 b)
{
	s128 saved[1];
	s32 acc;

	saved[0] = vu0_sum_acc(vu0_mul(a, b), vu0_ones(), acc);
	return vu0_read_x(saved[0]);
}

/* The same over x and y. */
static inline f32 dot_xy(s128 a, s128 b)
{
	s128 saved[1];

	saved[0] = vu0_sum_xy(vu0_mul(a, b));
	return vu0_read_x(saved[0]);
}

/* A vector scaled to length 1 in x and y. */
static inline s128 unit_of(s128 v)
{
	s128 r = v;

	vu0_unit_xy(&r);
	return r;
}

/* The length of a vector in x and y. */
static inline f32 length_xy(s128 v)
{
	s128 saved[2];

	return vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_mul(v, v)), saved));
}

/* The vector across a direction, level. */
static inline s128 across(s128 v)
{
	return vu0_pack(vu0_xy_floats(-vec_y(v), vec_x(v)), vu0_zw_const(0));
}

/* Whether one value is less than another. */
static inline s32 is_less(f32 a, f32 b)
{
	s32 r = 1;

	if (!(a < b)) {
		r = 0;
	}
	return r;
}

/* A vector turned to one of its lanes, kept in a slot. */
static inline s128 turned(s128 v, s32 lane)
{
	s128 saved[1];

	v = vu0_turn_to(v, lane * 4);
	saved[0] = v;
	return v;
}

/* The distance of two places in x and y. */
static inline f32 distance_xy(const s128 *a, const s128 *b)
{
	s128 from = *a;

	return length_xy(vu0_sub_xyz(*b, from));
}

/* A place with the height 0. */
static inline s128 level(s128 v)
{
	return vu0_set_z(v, vu0_const_x(0));
}

/* Finds the point of the line from a to b that is nearest to a position, level, and returns how far away it is. */
GAME_SECTION(ClosestPointOnSegment2D) f32 ClosestPointOnSegment2D(s128 *nearest, const s128 *position, const s128 *a, const s128 *b)
{
	s128 start, line, normal, point, at;
	f32 offset;
	s32 i;

	start = *a;
	line = vu0_sub_xyz(start, *b);
	start = level(start);
	normal = across(line);
	normal = unit_of(normal);
	offset = -dot(normal, start) + dot_xy(normal, *position);
	*nearest = vu0_sub_xyz(*position, vu0_scale_xyz(normal, vu0_float_x(offset)));
	*nearest = level(*nearest);
	point = *nearest;
	for (i = 0; i < 2; i++) {
		if (vu0_lane_by(*(const s128 *)&point, i) > vu0_lane_by(*a, i) + 0.001f && vu0_lane_by(*nearest, i) > vu0_lane_by(*b, i) + 0.001f) {
			break;
		}
		at = turned(*nearest, i);
		if (vec_x_here(at) < vu0_lane_by(*a, i) - 0.001f &&
			vec_x_here(at) < vu0_lane_by(*b, i) - 0.001f) {
			break;
		}
	}
	if (i < 2) {
		if ((u8)is_less(distance_xy(a, nearest), distance_xy(b, nearest))) {
			*nearest = *a;
		} else {
			*nearest = *b;
		}
		*nearest = level(*nearest);
	}
	return length_xy(vu0_sub_xyz(*position, *nearest));
}
