// GAME_EXTRA_FLAGS: -mvu0-use-vf0-vf2
// SPDX-License-Identifier: GPL-3.0-only
/* Adapted 2027-01-02 from OpenRAC/rac4-decomp contributors.
 * https://github.com/OpenRAC/rac4-decomp/tree/edeadfc0501c3dcebb85f47b45071e6ea7ea41cd
 * src/game/gameplay/target_list_collect.c
 * ProjectRYNO types, names and boot object bindings. See drawCamera.LICENSE.
 */
#include "pathVu.h"

typedef struct navMoby {
	/* 0x00 */ u8 pad00[0x10];
	/* 0x10 */ s128 pos;
	/* 0x20 */ u8 pad20[0xbc - 0x20];
	/* 0xbc */ s16 kind;
} navMoby_t;

typedef struct navTargetInfo {
	/* 0x00 */ u8 type;
	/* 0x01 */ u8 pad01[7];
	/* 0x08 */ s32 flags;
} navTargetInfo_t;

extern void FastMemZero16(void *, s32);
extern navTargetInfo_t *MB_GetEffectorVars(navMoby_t *);
extern navMoby_t *MobyEffectorList[];

static inline s32 is_set(s128 v)
{
	s32 r = 0;

	if (vec_x(v) != 0.0f || vec_y(v) != 0.0f || vec_z(v) != 0.0f || vec_w(v) != 0.0f) {
		r = 1;
	}
	return (u8)r;
}

static inline s32 is_far(const s128 *a, const s128 *b, f32 limit)
{
	s128 saved[1];
	s128 d = vu0_square(vu0_sub_xyz(*a, *b));
	s32 r = 1;

	d = vu0_sum_slot_xyz(d, vu0_ones(), saved);
	saved[0] = d;
	if (!(vu0_read_x(d) > limit)) {
		r = 0;
	}
	return (u8)r;
}

static inline s32 moby_count(navMoby_t **list)
{
	s32 i;

	for (i = 0; i < 0x80 && list[i] != 0; i++) {
	}
	return i;
}

static inline s32 kind_count(const s32 *list)
{
	s32 i;

	for (i = 0; i < 0x80 && list[i] != -1; i++) {
	}
	return i;
}

/* Lists the targets of the given kinds, without those of two exclusion lists and those too far from a point. Returns the last one of type 1. */
GAME_SECTION(NAVL_GetEffectorsOfType) navMoby_t *NAVL_GetEffectorsOfType(s32 *count, navMoby_t **out, s32 max, s32 flags, const s128 *pos, f32 radius, navMoby_t **skip, const s32 *skip_kinds)
{
	s32 use_radius;
	f32 limit;
	navMoby_t *found;
	navMoby_t *moby;
	s32 i;

	if (out == 0 || max == 0) {
none:
		return 0;
	}
	if (skip != 0 && moby_count(skip) == 0x80) {
		goto none;
	}
	if (skip_kinds != 0 && kind_count(skip_kinds) == 0x80) {
		goto none;
	}
	use_radius = 0;
	limit = 0.0f;
	if (radius != -1.0f && is_set(*pos)) {
		use_radius = 1;
		limit = radius * radius;
	}
	FastMemZero16(out, max * 4);
	found = 0;
	*count = 0;
	for (i = 0; (moby = MobyEffectorList[i]) != 0; i++) {
		navTargetInfo_t *info = MB_GetEffectorVars(moby);

		if (info == 0 || !(info->flags & flags) || *count >= max) {
			continue;
		}
		if (skip != 0) {
			s32 j;

			for (j = 0; skip[j] != 0 && moby != skip[j]; j++) {
			}
			if (skip[j] != 0) {
				continue;
			}
		}
		if (skip_kinds != 0) {
			s32 j;

			for (j = 0; skip_kinds[j] != -1 && moby->kind != skip_kinds[j]; j++) {
			}
			if (skip_kinds[j] != -1) {
				continue;
			}
		}
		if (use_radius && is_far(&moby->pos, pos, limit)) {
			continue;
		}
		out[(*count)++] = moby;
		if (info->type == 1) {
			found = moby;
		}
	}
	return found;
}
