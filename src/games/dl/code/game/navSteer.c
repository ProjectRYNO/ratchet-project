// GAME_EXTRA_FLAGS: -mvu0-use-vf0-vf7
// SPDX-License-Identifier: GPL-3.0-only
/* Adapted 2027-01-02 from OpenRAC/rac4-decomp contributors.
 * https://github.com/OpenRAC/rac4-decomp/tree/edeadfc0501c3dcebb85f47b45071e6ea7ea41cd
 * src/game/gameplay/steering_compute_step.c
 * ProjectRYNO types, names and boot object bindings. See drawCamera.LICENSE.
 */
#include "pathVu.h"

typedef struct navMoby {
	/* 0x00 */ u8 pad00[0x10];
	/* 0x10 */ s128 pos;
} navMoby_t;
typedef struct navInfo {
	/* 0x00 */ u8 state;
	/* 0x04 */ f32 radius;
	/* 0x08 */ s32 flags;
} navInfo_t;

extern navInfo_t *MB_GetEffectorVars(navMoby_t *);

static inline f32 dot(s128 a, s128 b)
{
	s128 saved[1];
	s128 sum = vu0_sum_slot_xyz(vu0_mul(a, b), vu0_ones(), saved);

	saved[0] = sum;
	return vu0_read_x(sum);
}

static inline f32 dot_xy(s128 a, s128 b)
{
	s128 saved[1];
	s128 sum = vu0_sum_xy(vu0_mul(a, b));

	saved[0] = sum;
	return vu0_read_x(sum);
}

static inline s32 is_less(f32 a, f32 b)
{
	s32 less = 1;

	if (!(a < b)) {
		less = 0;
	}
	return (u8)less;
}

/* Whether v is shorter than the root of range; without in_space only its level part counts. */
static inline s32 is_within(s128 v, f32 range, s32 in_space)
{
	f32 squared;

	if (in_space) {
		squared = dot(v, v);
	} else {
		squared = dot_xy(v, v);
	}
	return is_less(squared, range);
}

static inline void add_to(s128 *v, s128 other)
{
	*v = vu0_add_xyz(*v, other);
}

/*
 * Works out the step from pos towards goal: away from (or, with flag 0x10, towards) the obstacles of the list, plus sideways past
 * those that reach over pos, plus speed towards the goal itself. Returns 1 when the goal is closer than reach.
 * Without in_space the step stays level.
 */
GAME_SECTION(NAVL_ProcessEffectors) s32 NAVL_ProcessEffectors(s128 *step, s128 *goal, s128 *pos, navMoby_t **list, s32 count, f32 reach, f32 speed, navMoby_t *self, s32 in_space)
{
	s128 toward, away, side;
	f32 range;
	s32 i;

	*step = 0;
	toward = vu0_sub_xyz(*goal, *pos);
	if (!in_space) {
		toward = vu0_set_z(toward, vu0_const_x(0));
	}
	range = reach * reach;
	for (i = 0; i < count; i++) {
		navMoby_t *moby = list[i];
		navInfo_t *info;
		f32 squared, push, size, bend;

		if (moby == 0 || moby == self) {
			continue;
		}
		info = MB_GetEffectorVars(moby);
		if (info == 0) {
			continue;
		}
		away = vu0_sub_xyz(*pos, moby->pos);
		squared = dot(away, away);
		if (squared > info->radius * 32.0f || squared <= 0.0f) {
			continue;
		}
		push = info->radius / squared;
		if (info->flags & 1) {
			if (info->flags & 0x10) {
				push = -push;
			}
		}
		add_to(step, vu0_resize_at(&away, push));
		if (!(info->flags & 1) || info->state != 0) {
			continue;
		}
		if (is_less(dot(away, away), info->radius * info->radius)) {
			s128 ahead = toward;
			s128 turned;
			s32 acc;

			size = __builtin_fabsf(push);
			turned = vu0_cross_acc(ahead, away, ahead, acc);
			side = away;
			side = vu0_cross_on_acc(side, turned, side, acc);
			if (dot(side, toward) < 0.0f) {
				bend = -size * 0.15f;
			} else {
				bend = size * 0.15f;
			}
			add_to(step, vu0_resize_at(&side, bend));
		}
	}
	if (in_space) {
		if (is_within(toward, range, in_space)) {
			return 1;
		}
		add_to(step, vu0_resize_at(&toward, speed));
	} else {
		if (is_within(toward, range, in_space)) {
			return 1;
		}
		add_to(step, vu0_resize_xy(&toward, speed));
		*step = vu0_set_z(*step, vu0_const_x(0));
	}
	return 0;
}
