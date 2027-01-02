// GAME_EXTRA_FLAGS: -mvu0-use-vf0-vf5
// SPDX-License-Identifier: GPL-3.0-only
/* Adapted 2027-01-02 from OpenRAC/rac4-decomp contributors.
 * https://github.com/OpenRAC/rac4-decomp/blob/edeadfc0501c3dcebb85f47b45071e6ea7ea41cd/src/game/animation/moby_motion_pick_anim_by_masks.c
 * ProjectRYNO symbols, types and section registration. See drawCamera.LICENSE.
 */
#include "common.h"
#include "types.h"
#include "game_section.h"

typedef struct animTraits {
	/* 0x000 */ u8 pad0[0xc];
	/* 0x00c */ f32 linearSpeed;
	/* 0x010 */ f32 angularSpeed;
} animTraits_t;

typedef struct animInfo {
	/* 0x000 */ u8 pad0[4];
	/* 0x004 */ animTraits_t *traits;
} animInfo_t;

typedef struct animEntry {
	/* 0x000 */ u8 pad0[0x18];
	/* 0x018 */ animInfo_t *info;
} animEntry_t;

typedef struct animClass {
	/* 0x000 */ u8 pad0[0x24];
	/* 0x024 */ f32 length;
	/* 0x028 */ u8 pad28[0x20];
	/* 0x048 */ animEntry_t *entries[0];
} animClass_t;

typedef struct animObject {
	/* 0x000 */ u8 pad0[0x24];
	/* 0x024 */ animClass_t *cls;
	/* 0x028 */ u8 pad28[0x48];
	/* 0x070 */ f32 length;
} animObject_t;

/* One bit per entry of the object: which entries suit each value of a trait. */
typedef struct animMasks {
	/* 0x000 */ u64 action[32];
	/* 0x100 */ u64 reaction[7];
	/* 0x138 */ u64 elevation[5];
	/* The five-entry motion search can read the first two direction masks. */
	/* 0x160 */ union {
		/* 0x00 */ u64 search[7];
		/* 0x00 */ struct {
			/* 0x00 */ u64 motion[3];
			/* 0x18 */ u64 direction[4];
		} masks;
	} selection;
	/* 0x198 */ u64 groups[33];
	/* 0x2a0 */ u64 alert[4];
} animMasks_t;

typedef struct animContext {
	/* 0x000 */ u8 pad0[0x30];
	/* 0x030 */ u8 elevation;
	/* 0x031 */ u8 alert;
	/* 0x032 */ u8 reaction;
	/* 0x033 */ u8 action;
	/* 0x034 */ u8 pad34[4];
	/* 0x038 */ animMasks_t *animCache;
	/* 0x03c */ animMasks_t *attachAnimCache;
	/* 0x040 */ u8 pad40[0x1c];
	/* 0x05c */ animObject_t *attachment;
	/* 0x060 */ u8 pad60[0x140];
	/* 0x1a0 */ u64 groupCache;
	/* 0x1a8 */ u64 attachGroupCache;
} animContext_t;

extern s32 MB_GetBestAnimSlow(animObject_t *obj, animContext_t *ctx, s32 motion, s32 direction, f32 desiredSpeed, f32 desiredTurn);
extern s32 MB_UseLinearAnim(f32 value, f32 end, f32 start);

/* Leaves the entries that suit the given value of a trait; as long as there are none, the values
 * around it count too, one step further out at a time. */
#define NARROW(table, index, count, steps) \
	{ \
		s32 step = 0; \
		s32 above; \
		s32 below; \
	\
		found = (table)[index]; \
		while ((found & entries) == 0 && step < (steps)) { \
			step++; \
			above = (index) + step; \
			below = (index) - step; \
			above = above < (count) ? above : (count) - 1; \
			below = below > -1 ? below : 0; \
			found |= (table)[above] | (table)[below]; \
		} \
		entries &= found; \
	}

/* Picks among the object's entries the one that best suits the context, as `MB_GetBestAnimSlow` does, but
 * from the tables of bit masks when there are any: each trait narrows the set, the most important
 * first, then linear and angular speeds decide. Returns its index, or -1. */
GAME_SECTION(MB_GetBestAnimFast) s32 MB_GetBestAnimFast(animObject_t *obj, animContext_t *ctx, s32 motion, s32 direction, f32 desiredSpeed, f32 desiredTurn)
{
	animMasks_t *masks = obj == ctx->attachment ? ctx->attachAnimCache : ctx->animCache;
	u64 entries;
	u64 found;
	s32 reaction;
	s32 action;
	s32 elevation;
	s32 alert;
	f32 bestAngular;
	f32 bestLinear;
	s32 best;
	s32 i;

	if (masks == 0) {
		return MB_GetBestAnimSlow(obj, ctx, motion, direction, desiredSpeed, desiredTurn);
	}
	reaction = ctx->reaction;
	action = ctx->action;
	elevation = ctx->elevation;
	alert = ctx->alert;
	if (obj == ctx->attachment || ctx->attachment == 0 || elevation == 0) {
		entries = obj == ctx->attachment ? ctx->attachGroupCache : ctx->groupCache;
		found = entries & masks->reaction[reaction];
		while (found == 0 && reaction > 0) {
			reaction--;
			found = entries & masks->reaction[reaction];
		}
		entries = found;
		found = entries & masks->action[action];
		if (found == 0) {
			found = entries & masks->action[0];
		}
		entries = found;
		if (motion != 2) {
			NARROW(masks->elevation, elevation, 5, 4);
		}
		NARROW(masks->selection.search, motion, 5, 2);
		found = entries & masks->selection.masks.direction[direction];
		if (found != 0) {
			entries = found;
		}
		NARROW(masks->alert, alert, 4, 3);
		bestAngular = 0.0f;
		bestLinear = 0.0f;
		i = 0;
		best = -1;
		for (; entries != 0; entries >>= 1, i++) {
			if ((entries & 1) == 1) {
				animTraits_t *traits = obj->cls->entries[i]->info->traits;
				f32 scale = obj->length / obj->cls->length;
				f32 linearSpeed = traits->linearSpeed * scale;
				f32 angularSpeed = traits->angularSpeed;

				if (best < 0) {
					bestAngular = angularSpeed;
					bestLinear = linearSpeed;
					best = i;
					continue;
				}
				if (linearSpeed != bestLinear) {
					if (desiredSpeed == 0.0f) {
						if (desiredTurn != 0.0f && bestAngular == 0.0f && 0.0f < linearSpeed) {
							bestAngular = angularSpeed;
							bestLinear = linearSpeed;
							best = i;
						}
						continue;
					}
					if (MB_UseLinearAnim(desiredSpeed, bestLinear, linearSpeed)) {
						bestAngular = angularSpeed;
						bestLinear = linearSpeed;
						best = i;
					}
					continue;
				}
				if (angularSpeed != bestAngular) {
					if ((0.0f < angularSpeed * desiredTurn && bestAngular * desiredTurn <= 0.0f)
						|| (angularSpeed == 0.0f && desiredTurn == 0.0f && bestAngular != 0.0f)) {
						bestAngular = angularSpeed;
						bestLinear = linearSpeed;
						best = i;
						continue;
					}
					if (0.0f < angularSpeed * desiredTurn && (desiredTurn - angularSpeed) / (bestAngular - angularSpeed) < 0.5f) {
						bestAngular = angularSpeed;
						bestLinear = linearSpeed;
						best = i;
					}
				}
			}
		}
		return best;
	}
	entries = ctx->groupCache;
	found = entries & masks->reaction[reaction];
	while (found == 0 && reaction > 0) {
		reaction--;
		found = entries & masks->reaction[reaction];
	}
	entries = found;
	NARROW(masks->selection.search, motion, 5, 2);
	found = entries & masks->selection.masks.direction[direction];
	if (found != 0) {
		entries = found;
	}
	found = entries & masks->action[action];
	if (found == 0) {
		found = entries & masks->action[0];
	}
	entries = found;
	NARROW(masks->elevation, elevation, 5, 5);
	NARROW(masks->alert, alert, 4, 4);
	bestAngular = 0.0f;
	bestLinear = 0.0f;
	i = 0;
	best = -1;
	for (; entries != 0; entries >>= 1, i++) {
		if ((entries & 1) == 1) {
			animTraits_t *traits = obj->cls->entries[i]->info->traits;
			f32 scale = obj->length / obj->cls->length;
			f32 linearSpeed = traits->linearSpeed * scale;
			f32 angularSpeed = traits->angularSpeed;

			if (best < 0) {
				bestAngular = angularSpeed;
				bestLinear = linearSpeed;
				best = i;
				continue;
			}
			if (linearSpeed != bestLinear) {
				if (desiredSpeed == 0.0f) {
					if (desiredTurn != 0.0f && bestAngular == 0.0f && 0.0f < linearSpeed) {
						bestAngular = angularSpeed;
						bestLinear = linearSpeed;
						best = i;
					}
					continue;
				}
				if (MB_UseLinearAnim(desiredSpeed, bestLinear, linearSpeed)) {
					bestAngular = angularSpeed;
					bestLinear = linearSpeed;
					best = i;
				}
				continue;
			}
			if (angularSpeed != bestAngular) {
				if ((0.0f < angularSpeed * desiredTurn && bestAngular * desiredTurn <= 0.0f)
					|| (angularSpeed == 0.0f && desiredTurn == 0.0f && bestAngular != 0.0f)) {
					bestAngular = angularSpeed;
					bestLinear = linearSpeed;
					best = i;
					continue;
				}
				if (0.0f < angularSpeed * desiredTurn && (desiredTurn - angularSpeed) / (bestAngular - angularSpeed) < 0.5f) {
					bestAngular = angularSpeed;
					bestLinear = linearSpeed;
					best = i;
				}
			}
		}
	}
	return best;
}
