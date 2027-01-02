// GAME_EXTRA_FLAGS: -mvu0-use-vf0-vf0
// SPDX-License-Identifier: GPL-3.0-only
/*
 * Adapted on 2027-01-02 from OpenRAC rac4-decomp contributors.
 * https://github.com/OpenRAC/rac4-decomp/tree/edeadfc0501c3dcebb85f47b45071e6ea7ea41cd
 * src/game/ui/menus/bonus_goal_try_award.c
 * ProjectRYNO types, symbol bindings, vector helpers and boot section layout. See drawCamera.LICENSE.
 */
#include "bootPartVector.h"

typedef struct bootPlayer {
	/* 0x00 */ u8 pad0[0x26e4];
	/* 0x26e4 */ u8 *inventory;
} bootPlayer_t;

extern s32 gameMode;
extern s32 worldUpdateTime;
extern u8 D_21DE1C[8];
extern s32 pendingGameMode;
extern s32 D_171B4C[];
extern s16 D_171B50[];
extern s32 ST_ExterminatorCardOClasses[];
extern bootPlayer_t *g_Hero[];
extern s32 IsGameInChallengeMode(void);
extern void Freeze_DisplayMessage(s32, s32, void *);
extern s32 ST_AcquiredAllSkillPoints(void);
extern s32 ST_GetNumDifficultyStars(void);
extern bootPlayer_t *GB_GetLocalHeroFromSlot(s32);
extern s32 GetGadgetLevel(u8 *, s32);
extern s32 HasGadget(u8 *, s32);
extern s32 HasMod(u8 *, s32);

/* Awards one of six goals once its condition holds and shows its message; 1 if the player has it. `known` skips the
   test when it points to a flag that is set; `waiting` is set where the condition does not hold yet. */
GAME_SECTION(ST_CalculateExterminatorCardVisibility) s32 ST_CalculateExterminatorCardVisibility(s32 goal, s32 *known, s32 *waiting)
{
	s32 slot;
	s32 i;
	s32 weapons;
	s32 count;

	if (IsGameInChallengeMode() == 0 || worldUpdateTime < 5 || pendingGameMode == 2 || pendingGameMode == 1 || gameMode == 2 ||
		gameMode == 1) {
		return 0;
	}
	for (slot = 0; slot < 6; slot++) {
		if (goal == ST_ExterminatorCardOClasses[slot] && ((D_21DE1C[4] >> slot) & 1)) {
			return 1;
		}
	}
	if (known != NULL && *known != 0) {
		return 1;
	}
	if (waiting != NULL && *waiting != 0) {
		return 0;
	}
	switch (goal) {
	case 0x26fa:
		weapons = 0;
		for (i = 2; i < 11; i++) {
			if (HasGadget(GB_GetLocalHeroFromSlot(0)->inventory, i)) {
				weapons++;
			}
		}
		count = 0;
		if (HasGadget(GB_GetLocalHeroFromSlot(0)->inventory, 15)) {
			weapons++;
		}
		for (i = 1; i < 9; i++) {
			if (HasMod(GB_GetLocalHeroFromSlot(0)->inventory, i)) {
				count++;
			}
		}
		if (weapons < 10 || count < 8) {
			return 0;
		}
		D_21DE1C[4] |= 1;
		Freeze_DisplayMessage(0x352a, 2, NULL);
		return 1;
	case 0x26fb:
		count = 0;
		for (i = 2; i < 11; i++) {
			if (GetGadgetLevel(g_Hero[0]->inventory, i) >= 10) {
				count++;
			}
		}
		if (GetGadgetLevel(GB_GetLocalHeroFromSlot(0)->inventory, 15) >= 10) {
			count++;
		}
		if (count < 10) {
			return 0;
		}
		D_21DE1C[4] |= 2;
		Freeze_DisplayMessage(0x352b, 2, NULL);
		return 1;
	case 0x26fc:
		if (D_171B50[0] > 100) {
			D_21DE1C[4] |= 4;
			Freeze_DisplayMessage(0x352c, 2, NULL);
			return 1;
		}
		if (waiting != NULL) {
			*waiting = 1;
		}
		return 0;
	case 0x26fd:
		if (D_171B4C[0] >= 400000) {
			D_21DE1C[4] |= 8;
			Freeze_DisplayMessage(0x352d, 2, NULL);
			return 1;
		}
		if (waiting != NULL) {
			*waiting = 1;
		}
		return 0;
	case 0x26fe:
		if (ST_AcquiredAllSkillPoints()) {
			D_21DE1C[4] |= 0x10;
			Freeze_DisplayMessage(0x352e, 2, NULL);
			return 1;
		}
		if (waiting != NULL) {
			*waiting = 1;
		}
		return 0;
	case 0x2716:
		if (ST_GetNumDifficultyStars() >= 445) {
			D_21DE1C[4] |= 0x20;
			Freeze_DisplayMessage(0x352f, 2, NULL);
			return 1;
		}
		if (waiting != NULL) {
			*waiting = 1;
		}
		return 0;
	}
	return 0;
}
