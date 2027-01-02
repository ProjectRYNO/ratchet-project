// GAME_EXTRA_FLAGS: -mvu0-use-vf0-vf10
// SPDX-License-Identifier: GPL-3.0-only
/* Adapted 2027-01-02 from OpenRAC/rac4-decomp contributors.
 * https://github.com/OpenRAC/rac4-decomp/tree/edeadfc0501c3dcebb85f47b45071e6ea7ea41cd
 * src/game/collision/contact_points_prune.c
 * ProjectRYNO types, names and boot object bindings. See drawCamera.LICENSE.
 */
#include "chunkVu.h"
#include "chunkState.h"

/* A vector of ones for one resize. */
static inline s128 ones_here(void)
{
	s128 ones;

	/* The HI clobber keeps GCC from sharing this constant with the dot products. */
	__asm__("vmaxw.xyzw %0, $vf0, $vf0w" : "=j"(ones) : : "hi");
	return ones;
}

/* A vector in memory scaled to a length; a zero vector stays zero. */
static inline s128 resize(const s128 *v, f32 length, s32 *acc)
{
	s128 out, r, sum;
	s128 saved[2];
	s32 q;

	vu0_resize_begin(v, length, vu0_sum_acc(vu0_square(out), ones_here(), *acc), r, out, sum, q);
	saved[0] = sum;
	if (vu0_low_word(sum)) {
		out = vu0_times_q(r, q);
	} else {
		__asm__("vsub.xyz %0, $vf0, $vf0" : "+j"(out));
	}
	return out;
}

/* The dot product of two vectors. */
static inline f32 dot(s128 a, s128 b, s32 *acc)
{
	s128 sum[1];

	sum[0] = vu0_sum_acc(vu0_mul(a, b), vu0_ones(), *acc);
	return vu0_read_x(sum[0]);
}

/* v turned by the three rows of m. */
static inline s128 turn(s128 v, const s128 *m, s32 *acc)
{
	return vu0_turn_acc(v, m, *acc);
}

/* a x b. */
static inline s128 cross(s128 a, s128 b, s32 *acc)
{
	return vu0_cross_acc(b, a, b, *acc);
}

/* Copies a vector. */
static inline void set_vec(s128 *out, const s128 *v)
{
	*out = *v;
}

/* Drops the contact points that the new one, number index, makes needless. For each point, takes the part of its
 * offset at a right angle to direction: another point on the same side as the new one goes, and of three points one
 * of the older two goes if the new one lies outside the angle between them. */
GAME_SECTION(CS_RemoveUnusedPivots) void CS_RemoveUnusedPivots(chunkMoby_t *moby, s32 index, s128 *direction)
{
	chunkVars_t *contacts = moby->vars;
	s128 offsets[3];
	s128 point, along, newest;
	s32 i, n, acc;

	/* SN GCC removes these fixed constructor loops after allocating the vector arrays. */
	for (n = 2; n != -1; n--) {
	}
	point = turn(contacts->points[contacts->indices[index]], moby->rows, &acc);
	along = resize(direction, dot(*direction, point, &acc), &acc);
	newest = vu0_sub_xyz(point, along);
	for (i = 0; i < contacts->count; i++) {
		if (contacts->indices[i] == index) {
			set_vec(&offsets[i], &newest);
		} else {
			f32 length;

			offsets[i] = vu0_sub_xyz(contacts->points[contacts->indices[i]], contacts->points[contacts->indices[index]]);
			offsets[i] = turn(offsets[i], moby->rows, &acc);
			length = dot(*direction, offsets[i], &acc);
			along = resize(direction, length, &acc);
			offsets[i] = vu0_sub_xyz(offsets[i], along);
			if (dot(offsets[i], newest, &acc) > 0.0f) {
				contacts->indices[i] = contacts->indices[contacts->count - 1];
				contacts->count--;
			}
		}
	}
	if (contacts->count == 3) {
		s128 sides[2], normals[2];

		for (n = 1; n != -1; n--) {
		}
		for (n = 1; n != -1; n--) {
		}
		sides[0] = cross(offsets[2], offsets[0], &acc);
		sides[1] = cross(offsets[2], offsets[1], &acc);
		normals[0] = cross(offsets[1], offsets[0], &acc);
		normals[1] = cross(offsets[0], offsets[1], &acc);
		if (dot(sides[0], normals[0], &acc) < 0.0f) {
			contacts->indices[1] = contacts->indices[2];
			contacts->count--;
		} else if (dot(sides[1], normals[1], &acc) < 0.0f) {
			contacts->indices[0] = contacts->indices[2];
			contacts->count--;
		}
	}
}
