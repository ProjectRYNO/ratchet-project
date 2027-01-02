// GAME_EXTRA_FLAGS: -mvu0-use-vf0-vf2
// SPDX-License-Identifier: GPL-3.0-only
// License text in drawCamera.LICENSE
/*
 * Adapted on 2027-01-02 from OpenRAC rac4-decomp contributors.
 * https://github.com/OpenRAC/rac4-decomp/tree/edeadfc0501c3dcebb85f47b45071e6ea7ea41cd
 * src/game/bots/squad_reset.c
 * ProjectRYNO types, symbol bindings, vector helpers and boot section layout.
 */
#include "mobyutilVector.h"
#define vecStoreZero(dst) MMI_OP("sq $0, %0" : "=m"(dst))

typedef struct mobyBotResetGlobalCommState {
	/* 0x00 */ u8 on;
	/* 0x01 */ u8 f1;
	/* 0x02 */ u8 f2;
	/* 0x03 */ u8 f3;
	/* 0x04 */ s32 f4;
	/* 0x08 */ s32 f8;
	/* 0x0c */ u8 padC[8];
	/* 0x14 */ s32 f14;
	/* 0x18 */ u8 pad18[0x18];
	/* 0x30 */ s32 f30;
	/* 0x34 */ u8 pad34[0x5c];
	/* 0x90 */ s128 step;
	/* 0xa0 */ s128 fA0;
	/* 0xb0 */ s128 points[4];
	/* 0xf0 */ u8 padF0[0xd0];
	/* 0x1c0 */ s32 f1C0[4];
	/* 0x1d0 */ s32 f1D0[4];
	/* 0x1e0 */ u8 pad1E0[0x14];
	/* 0x1f4 */ u8 open[17];
} mobyBotResetGlobalCommState_t;

typedef struct mobyBotResetGlobalCommBody {
	/* 0x00 */ u8 pad0[0xc0];
	/* 0xc0 */ s128 forward;
} mobyBotResetGlobalCommBody_t;

typedef struct mobyBotResetGlobalCommPlayer {
	/* 0x00 */ u8 pad0[0x2ef0];
	/* 0x2ef0 */ mobyBotResetGlobalCommBody_t *body;
} mobyBotResetGlobalCommPlayer_t;

extern mobyBotResetGlobalCommState_t Bot_Comm_Instance;
extern u8 BotSave[];
extern mobyBotResetGlobalCommPlayer_t *MyHero[1];
extern s32 Level;
extern s32 g_gameType;
extern s32 g_gameRules;
extern s32 mf_activeMissionIndex;
extern s32 MB_randRangeInt(s32, s32);
extern void GUI_SetHudPanelVisibility(s32, u32, s32);

/* Resets the state, points its step along the player at one unit a second, and notes which entries are open. */
GAME_SECTION(Bot_ResetGlobalComm) void Bot_ResetGlobalComm(void)
{
	s32 i, j;
	s128 *step;
	s128 forward;
	s128 moved;

	Bot_Comm_Instance.on = 1;
	Bot_Comm_Instance.f8 = 0;
	Bot_Comm_Instance.f1 = 0;
	Bot_Comm_Instance.f2 = 0;
	Bot_Comm_Instance.f4 = -1;
	step = &Bot_Comm_Instance.step;
	if (MyHero[0]->body != 0) {
		forward = MyHero[0]->body->forward;
		moved = vu0_scale_xyz(forward, vu0_const_x(0x3c888889));
	} else {
		s128 xy = vu0_xy_const(0x3f800000, 0);
		s128 zw = vu0_z_const(0);

		forward = vu0_join(xy, zw);
		moved = vu0_scale_xyz(forward, vu0_const_x(0x3c888889));
	}
	*step = moved;
	Bot_Comm_Instance.f3 = 0;
	Bot_Comm_Instance.f14 = -1000;
	Bot_Comm_Instance.f30 = MB_randRangeInt(1, 2);
	vecStoreZero(Bot_Comm_Instance.fA0);
	for (j = 0; j < 4; j++) {
		vecStoreZero(Bot_Comm_Instance.points[j]);
		Bot_Comm_Instance.f1D0[j] = 0;
		Bot_Comm_Instance.f1C0[j] = 0;
	}
	for (i = 0; i < 17; i++) {
		Bot_Comm_Instance.open[i] = BotSave[i] != 0;
	}
	if (Level == 11 && mf_activeMissionIndex == 2) {
		Bot_Comm_Instance.f2 = 1;
	}
	if (g_gameType == 0 && g_gameRules == 0) {
		GUI_SetHudPanelVisibility(0, 8, 0);
	}
}
