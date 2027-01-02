// GAME_EXTRA_FLAGS: -mvu0-use-vf0-vf3
// SPDX-License-Identifier: GPL-3.0-only
// License text in drawCamera.LICENSE
/*
 * Adapted on 2027-01-02 from OpenRAC rac4-decomp contributors.
 * https://github.com/OpenRAC/rac4-decomp/tree/edeadfc0501c3dcebb85f47b45071e6ea7ea41cd
 * src/game/weapons/target_score_moby.c
 * ProjectRYNO types, symbol bindings, vector helpers and boot section layout.
 */
#include "mobyutilVector.h"

typedef struct mobyComputeTargetScoreMoby {
	/* 0x00 */ u8 pad0[0x10];
	/* 0x10 */ s128 position;
} mobyComputeTargetScoreMoby_t;

extern f32 FastArcTan(f32 x, f32 y);
extern f32 FastDiffRots(f32 a, f32 b);
extern s32 MB_isCrate(mobyComputeTargetScoreMoby_t *moby);

/* The distance between two points. */
static inline f32 distance(s128 b, s128 a)
{
	s128 saved[2];
	return vu0_read_x(vu0_sqrt(vu0_sum_xyz(vu0_square(vu0_sub_xyz(a, b)), vu0_ones()), saved));
}

/* The distance between two points on the ground. */
static inline f32 flat_distance(s128 b, s128 a)
{
	s128 saved[2];
	return vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_square(vu0_sub_xyz(a, b))), saved));
}

/* The z of a point. */
static inline f32 height_of(const s128 *point)
{
	return vu0_load_f((const f32 *)point + 2);
}

/* Scores a moby as a target seen from a point (lower is better): distance plus yaw error times
 * distance, plus 8 for some classes. Sets the flag when it is beyond the range or an angle limit. */
GAME_SECTION(MB_ComputeTargetScore) f32 MB_ComputeTargetScore(s128 *from, mobyComputeTargetScoreMoby_t *moby, f32 ref_yaw, f32 range, f32 max_yaw, f32 max_elevation, s32 *rejected)
{
	f32 dist;
	f32 yaw;
	f32 pitch;
	f32 score;
	*rejected = 0;
	dist = distance(moby->position, *from);
	if (range < dist) {
		*rejected = 1;
	}
	yaw = FastDiffRots(FastArcTan(vec_x(moby->position) - vec_x(*from), vec_y(moby->position) - vec_y(*from)), ref_yaw);
	pitch = FastDiffRots(FastArcTan(flat_distance(moby->position, *from),
										height_of(&moby->position) - height_of(from)),
						  0.0f);
	if (0.0f < max_yaw && max_yaw < yaw) {
		*rejected = 1;
	}
	if (0.0f < max_elevation && max_elevation < pitch) {
		*rejected = 1;
	}
	score = dist + yaw * dist;
	if (MB_isCrate(moby)) {
		score += 8.0f;
	}
	return score;
}
