// GAME_EXTRA_FLAGS: -mvu0-use-vf0-vf0
// SPDX-License-Identifier: GPL-3.0-only
/*
 * Adapted on 2027-01-02 from OpenRAC rac4-decomp contributors.
 * https://github.com/OpenRAC/rac4-decomp/tree/edeadfc0501c3dcebb85f47b45071e6ea7ea41cd
 * src/game/system/game_state_request_previous.c
 * ProjectRYNO types, symbol bindings, vector helpers and boot section layout. See drawCamera.LICENSE.
 */
#include "bootPartVector.h"

typedef struct bootGameStateEntry {
	/* 0x00 */ s32 state;
	/* 0x04 */ s32 f4;
	/* 0x08 */ s32 f8;
} bootGameStateEntry_t;

extern s32 pendingGameMode;
extern s32 g_gameType;
extern s32 g_gameRules;
extern s32 InTheEndOfGameSequence;
extern u8 *g_Hero[];
extern bootGameStateEntry_t modeStack[];

s32 gameMode __attribute__((weak)) = 0;
s32 rmc_arg0 __attribute__((weak)) = 0;
s32 rmc_arg1 __attribute__((weak)) = 0;
s32 rmc_callback_flag __attribute__((weak)) = 0;
s32 modeStackIndex __attribute__((weak)) = 0;

/* Requests a return to the previous game state from the history stack: returns 0 on success, 1
   when a request is pending or the history is empty, and -1 when a hero is not ready. */
GAME_SECTION(mode_pop) s32 mode_pop(s32 param_a, s32 param_b)
{
	s32 result;
	s32 i;
	u8 *player;

	result = 0;
	if (pendingGameMode != -2) {
		result = 1;
	}
	if (modeStackIndex == 0) {
		result = 1;
	}
	for (i = 0, player = g_Hero[0]; i < 10; player = g_Hero[++i]) {
		if (player != NULL) {
			if (gameMode == 4 || gameMode == -1) {
				continue;
			}
			if (*(f32 *)(player + 0x2e20) != 0.0f) {
				continue;
			}
			if (gameMode == 3) {
				continue;
			}
			if (g_gameType == 0 && g_gameRules == 1 && InTheEndOfGameSequence != 0) {
				continue;
			}
			result = -1;
		}
	}
	if (result == 0) {
		s32 top = modeStackIndex - 1;
		rmc_arg0 = param_a;
		rmc_arg1 = param_b;
		modeStackIndex = top;
		rmc_callback_flag = 0;
		pendingGameMode = *(s32 *)((u8 *)modeStack + top * 12);
	}
	return result;
}
