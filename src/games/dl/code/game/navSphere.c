// GAME_EXTRA_FLAGS: -mvu0-use-vf0-vf6
// SPDX-License-Identifier: GPL-3.0-only
/* Adapted 2027-01-02 from OpenRAC/rac4-decomp contributors.
 * https://github.com/OpenRAC/rac4-decomp/tree/edeadfc0501c3dcebb85f47b45071e6ea7ea41cd
 * src/game/math/segment_unit_sphere_fraction.c
 * ProjectRYNO types, names and boot object bindings. See drawCamera.LICENSE.
 */
#include "navVu.h"

/* The sum of the x, y and z of v as a float; the vector is kept in a slot of its own. */
#define sum_float(v, weight, acc) \
	__extension__({ \
		s128 saved_[1]; \
		s128 r_ = vu0_sum_acc(v, weight, acc); \
		saved_[0] = r_; \
		vu0_read_x(r_); \
	})

/* Where the segment from a to end enters (or leaves) the unit sphere, as a fraction, or -1. */
GAME_SECTION(navg_CollideLineSegmentSphereLocal) f32 navg_CollideLineSegmentSphereLocal(const s128 *start, const s128 *end)
{
	s128 origin = *start, ones = vu0_ones(), delta;
	f32 qa, qb, qc, disc, root, t0, t1, inv;
	s32 acc;

	delta = vu0_sub_xyz(*end, origin);
	qa = sum_float(vu0_mul(delta, delta), ones, acc);
	qb = 2.0f * sum_float(vu0_mul(origin, delta), ones, acc);
	qc = sum_float(vu0_mul(origin, origin), ones, acc) - 1.0f;

	disc = qb * qb - 4.0f * qa * qc;
	if (qa <= 0.0f || disc < 0.0f) return -1.0f;
	root = sqrt_asm(disc);
	inv = 0.5f / qa;
	t0 = (-qb - root) * inv;
	t1 = (-qb + root) * inv;
	if (1.0f < t0) return -1.0f;
	if (t0 < 0.0f) {
		if (t1 < 0.0f || 1.0f < t1) return -1.0f;
		return t1;
	}
	return t0;
}
