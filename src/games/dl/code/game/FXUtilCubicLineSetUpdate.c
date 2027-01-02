// GAME_EXTRA_FLAGS: -mvu0-use-vf0-vf0
// SPDX-License-Identifier: GPL-3.0-only
// License text in drawCamera.LICENSE
/*
 * Adapted on 2027-01-02 from OpenRAC rac4-decomp contributors.
 * https://github.com/OpenRAC/rac4-decomp/tree/edeadfc0501c3dcebb85f47b45071e6ea7ea41cd
 * src/game/effects/ribbon_group_restart_ribbons.c
 * ProjectRYNO types, symbol bindings, vector helpers and boot section layout.
 */
#include "effectsCommonVector.h"

typedef struct fxCubicLineSetUpdateType1Segment {
	/* 0x00 */ s32 value;
	/* 0x04 */ u8 pad04[0x3c];
} fxCubicLineSetUpdateType1Segment_t;

typedef struct fxCubicLineSetUpdateRibbon {
	/* 0x00 */ u8 pad00[9];
	/* 0x09 */ u8 kind;
	/* 0x0a */ u8 point_count;
	/* 0x0b */ u8 finished;
	/* 0x0c */ fxCubicLineSetUpdateType1Segment_t points[1];
} fxCubicLineSetUpdateRibbon_t;

typedef struct fxCubicLineSetUpdateRibbonGroup fxCubicLineSetUpdateRibbonGroup_t;
struct fxCubicLineSetUpdateRibbonGroup {
	/* 0x00 */ s32 period;
	/* 0x04 */ s32 phase;
	/* 0x08 */ u8 pad08[4];
	/* 0x0c */ s32 (*restart_callback)(fxCubicLineSetUpdateRibbonGroup_t *state, s32 index);
	/* 0x10 */ fxCubicLineSetUpdateRibbon_t *entries[37];
	/* 0xa4 */ s32 count;
	/* 0xa8 */ s32 startTime;
	/* 0xac */ s32 fAC;
	/* 0xb0 */ s32 fB0;
	/* 0xb4 */ s32 fB4;
	/* 0xb8 */ s32 fB8;
	/* 0xbc */ s32 fBC;
};

extern s32 worldUpdateTime;
extern void CubicLine_Init(s32, fxCubicLineSetUpdateRibbon_t *, s32, s32, s32);
extern s32 MB_randRangeInt(s32 a0, s32 a1);
extern void CubicLine_Update(s32, fxCubicLineSetUpdateRibbon_t *, s32);

/* Start each entry whose phase slot comes round, then call `CubicLine_Update` on entries whose done byte is clear. */
GAME_SECTION(CubicLineSet_Update) void CubicLineSet_Update(s32 arg0, fxCubicLineSetUpdateRibbonGroup_t *state, s32 arg2)
{
	s32 i;
	s32 step;
	s32 now;
	s32 phase;
	fxCubicLineSetUpdateRibbon_t *entry;
	s32 fire;

	step = state->period / state->count;
	for (i = 0; i < state->count; i++) {
		now = worldUpdateTime;
		entry = state->entries[i];
		phase = (now + state->phase + i * step) % state->period;
		if (state->fAC != 0) {
			if (entry->finished != 0) {
				continue;
			}
			if (phase == 0) {
				entry->finished = 1;
			}
		} else if (phase == 0 || entry->finished != 0) {
			fire = 1;
			if (now < state->startTime + state->period && phase != 0) {
				fire = 0;
			}
			if (fire) {
				CubicLine_Init(arg0, entry, entry->point_count, arg2, entry->kind);
				if (state->fB0 != 0 || state->fB4 != 0) {
					entry->points[0].value = MB_randRangeInt(state->fB0, state->fB4);
				}
				if (state->fB8 != 0 || state->fBC != 0) {
					(entry->points + entry->point_count - 1)->value = MB_randRangeInt(state->fB8, state->fBC);
				}
				if (state->restart_callback != NULL && state->restart_callback(state, i) == 0) {
					entry->finished = 1;
				}
			}
		}
		if (entry->finished == 0) {
			CubicLine_Update(arg0, entry, 0);
		}
	}
}
