// GAME_EXTRA_FLAGS: -mvu0-use-vf0-vf5
// SPDX-License-Identifier: GPL-3.0-only
// License text in drawCamera.LICENSE
/*
 * Adapted on 2027-01-02 from OpenRAC rac4-decomp contributors.
 * https://github.com/OpenRAC/rac4-decomp/tree/edeadfc0501c3dcebb85f47b45071e6ea7ea41cd
 * src/game/collision/moby_get_random_volume_points.c
 * ProjectRYNO types, symbol bindings, vector helpers and boot section layout.
 */
#include "mobyutilVector.h"

typedef struct mobyGetRandomShadowPointsVec {
	/* 0x00 */ f32 x;
	/* 0x04 */ f32 y;
	/* 0x08 */ f32 z;
	/* 0x0c */ f32 w;
} __attribute__((aligned(16))) mobyGetRandomShadowPointsVec_t;

typedef struct mobyGetRandomShadowPointsWeight {
	/* 0x00 */ f32 total;
	/* 0x04 */ f32 near;
	/* 0x08 */ f32 far;
	/* 0x0c */ f32 side;
} mobyGetRandomShadowPointsWeight_t;

typedef struct mobyGetRandomShadowPointsMoby {
	/* 0x00 */ mobyGetRandomShadowPointsVec_t position;
} mobyGetRandomShadowPointsMoby_t;

extern s32 GetMobyShadowVolumes(void *, void *);
extern void MB_randSphere(s128 *, f32, f32);
extern f32 MB_randRange(f32, f32);
extern f32 FastArcTan(f32, f32);
extern f32 FastAddRots(f32, f32);
extern s128 Lerp___dupe3(s128, s128, f32);
extern f32 Lerp___dupe2(f32, f32, f32);
extern f32 MB_randRot(void);

/* The distance of two points. */
static inline f32 distance(const s128 *a, const s128 *b)
{
	s128 saved[2];
	s128 weight, d;

	d = vu0_sub_xyz(*a, *b);
	weight = vu0_ones();
	return vu0_read_x(vu0_sqrt(vu0_sum_lo_xyz(vu0_square(d), weight), saved));
}

/* The xyz dot product of a and b. */
static inline f32 dot(s128 a, s128 b)
{
	s128 saved[1];
	s128 weight, sum;
	f32 x;

	weight = vu0_ones();
	sum = vu0_sum_slot_xyz(vu0_mul(a, b), weight, &saved[0]);
	x = vu0_read_x(sum);
	saved[0] = sum;
	return x;
}

/* The level vector of a length at an angle. */
static inline s128 at_angle(f32 angle, f32 length)
{
	f32 pair[2];
	s32 vf15;

	s128 lanes = vu0_call_c60(angle, vf15);

	pair[0] = vec_x(lanes);
	pair[1] = vec_x(__builtin_prot3w(lanes));
	return vu0_join(vu0_quad_floats(pair[1] * length, pair[0] * length), vu0_pair_const_q(0, 0));
}

/* Sets x, y and z of v to such a vector. */
static inline void set_level(s128 *v, f32 angle, f32 length)
{
	*v = vu0_set_xyz(*v, at_angle(angle, length));
}

/* a - b */
static inline s128 difference(const s128 *a, const s128 *b)
{
	s128 start = *b;
	return vu0_sub_xyz(*a, start);
}

/* Sets v to the direction from b to a. */
static inline void set_direction(s128 *v, const s128 *a, const s128 *b)
{
	s128 *axis = v;
	*v = difference(a, b);
	((f32 *)v)[3] = 0.0f;
	vu0_normalize(axis);
}

/* Fills out with count random points inside the collision shapes of an object, of those that the mask picks: a shape is
 * a sphere or a capsule with a radius at each end, and one is chosen by its volume for each point. Without a usable shape the points lie in
 * the object's bounding sphere and the result is 0. */
GAME_SECTION(MB_GetRandomShadowPoints) s32 MB_GetRandomShadowPoints(mobyGetRandomShadowPointsMoby_t *moby, s128 *points_out, s32 point_count, s32 mask)
{
	mobyGetRandomShadowPointsWeight_t weights[64];
	s32 count;
	s128 *points, *a, *b;
	f32 total_weight, choice, part, near, far, first, last;
	s32 i, j, k, n;

	if (moby == 0 || points_out == 0) {
		return 0;
	}
	count = GetMobyShadowVolumes(moby, (void *)0x70000000);
	points = (s128 *)0x70000000;
	if ((u32)(count - 1) >= 64 || mask == 0 || !(mask & (0xFFFFFFFFu << (32 - count) >> (32 - count)))) {
		for (n = 0; n < point_count; n++) {
			MB_randSphere(&points_out[n], 0.0f, moby->position.w * 0.0009765625f);
			points_out[n] = vu0_add_xyz(points_out[n], vu0_scale_xyz(*(s128 *)&moby->position, vu0_lit_x(0.0009765625f)));
		}
		return 0;
	}
	total_weight = 0.0f;
	for (i = 0; i < count; i++) {
		weights[i].total = 0.0f;
		if (mask >> i & 1) {
			s128 *from = &points[i * 2];
			s128 *to = &points[i * 2 + 1];
			f32 begin = vu0_lane_w(*from);
			f32 end = vu0_lane_w(*to);

			if (end == 0.0f) {
				weights[i].near = begin * 4.18878f * begin * begin;
				weights[i].total += weights[i].near;
			} else {
				f32 middle = (begin + end) * 0.5f;

				weights[i].near = begin * 2.0944057f * begin * begin;
				weights[i].far = end * 2.0944057f * end * end;
				weights[i].total = weights[i].total + weights[i].near + weights[i].far;
				weights[i].side = distance(from, to) * 3.1415927f * middle * middle;
				weights[i].total += weights[i].side;
			}
			total_weight += weights[i].total;
		}
	}
	for (j = 0; j < point_count; j++) {
		choice = MB_randRange(0.0f, total_weight);
		for (k = 0; k < count; k++) {
			if (choice < weights[k].total) {
				break;
			}
			choice -= weights[k].total;
		}
		a = &points[k * 2];
		first = vu0_lane_w(*a);
		b = &points[k * 2 + 1];
		last = vu0_lane_w(*b);
		if (last == 0.0f) {
			MB_randSphere(&points_out[j], 0.0f, first);
			points_out[j] = vu0_add_xyz(points_out[j], *a);
		} else {
			near = weights[k].near;
			far = weights[k].far;
			part = MB_randRange(0.0f, weights[k].total);
			if (part < near) {
				MB_randSphere(&points_out[j], 0.0f, first);
				if (dot(vu0_sub_xyz(*b, *a), points_out[j]) > 0.0f) {
					points_out[j] = vu0_scale_xyz(points_out[j], vu0_lit_x(-1.0f));
				}
				points_out[j] = vu0_add_xyz(points_out[j], *a);
			} else if (part - near < far) {
				MB_randSphere(&points_out[j], 0.0f, last);
				if (dot(vu0_sub_xyz(*b, *a), points_out[j]) < 0.0f) {
					points_out[j] = vu0_scale_xyz(points_out[j], vu0_lit_x(-1.0f));
				}
				points_out[j] = vu0_add_xyz(points_out[j], *b);
			} else {
				s128 m[3];
				s128 center;
				f32 fraction = MB_randRange(0.0f, 1.0f);
				f32 radius;

				set_direction(&m[2], b, a);
				if (((f32 *)&m[2])[2] < 1.0f) {
					set_level(&m[0], FastAddRots(FastArcTan(((f32 *)&m[2])[0], ((f32 *)&m[2])[1]), 1.5707964f), 1.0f);
				} else {
					s128 xy = vu0_xy_const(0x3f800000, 0);

					m[0] = vu0_join(xy, vu0_z_const(0));
				}
				((s32 *)&m[0])[3] = 0;
				m[1] = vu0_cross_xyz(m[2], m[0], m[2]);
				((s32 *)&m[1])[3] = 0;
				center = Lerp___dupe3(*a, *b, fraction);
				center = vu0_set_w(center, vu0_w_bits(0x3f800000));
				radius = MB_randRange(0.0f, Lerp___dupe2(first, last, fraction));
				set_level(&points_out[j], MB_randRot(), radius);
				points_out[j] = vu0_turn(points_out[j], m);
				points_out[j] = vu0_add_xyz(points_out[j], center);
			}
		}
	}
	return 1;
}
