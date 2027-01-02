// SPDX-License-Identifier: GPL-3.0-only
/* Adapted 2027-01-02 from OpenRAC/rac4-decomp contributors.
 * https://github.com/OpenRAC/rac4-decomp/tree/edeadfc0501c3dcebb85f47b45071e6ea7ea41cd
 * src/game/ui/hud/map_overlay_update.c
 * ProjectRYNO types, names and boot object bindings. See drawCamera.LICENSE.
 */
#include "../guiVu.h"

typedef struct hudMapPad {
	/* 0x00 */ u8 pad0[0x140];
	/* 0x140 */ f32 f140;
	/* 0x144 */ f32 f144;
	/* 0x148 */ u8 pad148[0x5c];
	/* 0x1a4 */ s32 held;
	/* 0x1a8 */ u8 pad1A8[0xc];
	/* 0x1b4 */ s32 f1B4;
} hudMapPad_t;

typedef struct hudMapPlayer {
	/* 0x00 */ u8 pad0[0x3ba];
	/* 0x3ba */ s16 input_lock_timer;
	/* 0x3bc */ u8 pad3BC[0x2210];
	/* 0x25cc */ s32 state;
	/* 0x25d0 */ u8 pad25D0[0x850];
	/* 0x2e20 */ f32 health;
	/* 0x2e24 */ u8 pad2E24[0xdc];
	/* 0x2f00 */ hudMapPad_t *pad;
	/* 0x2f04 */ u8 pad2F04[0xe6];
	/* 0x2fea */ u8 net_slot;
} hudMapPlayer_t;

typedef struct hudMapState {
	/* 0x00 */ s32 state;
	/* 0x04 */ u8 pad4[8];
	/* 0x0c */ f32 fade;
	/* 0x10 */ f32 slide;
	/* 0x14 */ f32 text_alpha;
	/* 0x18 */ u8 pad18[0x134];
	/* 0x14c */ s32 flags;
	/* 0x150 */ u8 pad150[8];
	/* 0x158 */ s32 selection_kind;
	/* 0x15c */ u8 pad15C[8];
	/* 0x164 */ s32 f164;
	/* 0x168 */ s32 f168;
	/* 0x16c */ s32 f16C;
} hudMapState_t;

typedef struct hudMapProfile {
	/* 0x00 */ u8 pad0[0x3d];
	/* 0x3d */ u8 button_layout;
	/* 0x3e */ u8 pad3E[0x1a2];
} hudMapProfile_t;

typedef struct hudMapProgress {
	/* 0x00 */ u8 pad0[0x24c8];
	/* 0x24c8 */ s32 shown_level_mask;
} hudMapProgress_t;

typedef struct hudMapItem {
	/* 0x00 */ u8 pad0[0x10];
	/* 0x10 */ s32 text_id;
} hudMapItem_t;

extern hudMapState_t D_00308B80[];
extern hudMapProfile_t D_001DFD70[];
extern s32 mpProfileUsed[2];
extern s32 Level;
extern s32 g_gameType;
extern hudMapProgress_t HelpDataMessages;
extern s32 D_172378[];

extern s32 Help_QueueMessageOnce(s32, s32, s32);
extern s32 msg_string(s32);
extern void HudState_SetState(void *, s32);
extern f32 GuiMain_TransTo(void *, s32);
extern void GuiMain_NoInput(s32, s32, s32);
extern s32 GuiMain_TakesInput(s32, s32);
extern void GuiMain_SetModeBits(s32, s32);
extern void GuiMain_ClearModeBits(s32, s32);
extern void GuiMain_PlaySound(s32);
extern s32 GuiHud_Lerp(f32 *, f32);
extern void HudRadar_UpdateOpen(void);
extern void HudRadar_StopSelect(s32);
extern s32 HudRadar_ValidSelection(s32);
extern void HudRadar_UpdateCursor(void);
extern s32 HudRadar_MoveCursor(s32);
extern void HudRadar_SelectResponse(s32);
extern void HudRadar_UpdateMap(s32);
extern void HudRadar_UpdateImage(void);
extern void HudRadar_UpdateBlips(void);
extern void HudRadar_UpdateNearest(void);
extern void HudRadar_UpdateTransition(void);
extern void ExitState(s32);
extern s32 SetText(s32, s32);
extern s32 SetAlpha(s32, f32);
extern s32 GetCurrentCanvas(void);
extern hudMapPlayer_t *GB_GetLocalHeroFromSlot(s32);
extern s32 GB_VehicleIsHeroInDeadVehicle(void *);
extern hudMapItem_t *GetCurrentMissionDef(void);

/* Whether a bit of a word is set. */
static inline s32 has(s32 word, s32 bit)
{
	return word & bit;
}

/* Moves a fade towards its end; 0 once it is there. */
static inline u8 fade(f32 *value, f32 target)
{
	return GuiHud_Lerp(value, target);
}

/* Moves a value towards an end and returns what is left. */
static inline f32 slide(f32 *value, s32 target)
{
	return GuiMain_TransTo(value, target);
}

/* The button layout in the profile of a seat. */
static inline u8 style_of(s32 seat)
{
	hudMapProfile_t *profile = &D_001DFD70[mpProfileUsed[seat]];

	return profile->button_layout;
}

/* Runs the full-screen panel of the current player: its fades in and out, the buttons, and the parts that its flags ask to draw. */
GAME_SECTION(Update___dupe68) void Update___dupe68(s32 arg0)
{
	s32 index = GetCurrentCanvas();
	hudMapPlayer_t *player = GB_GetLocalHeroFromSlot(index);
	s32 button;

	if (player == 0 || player->pad == 0) {
		return;
	}
	button = 0x500;
	D_00308B80[index].flags |= 0xe;
	if (g_gameType == 1) {
		switch (style_of(player->net_slot)) {
		case 0:
			button = 0x100;
			break;
		case 1:
			button = 0x400;
			break;
		case 2:
			break;
		}
	}
	if (g_gameType == 1 && style_of(player->net_slot) == 1 &&
		!has(HelpDataMessages.shown_level_mask, 1 << ((Level - 1) % 20)) && D_172378[0] > 60000) {
		Help_QueueMessageOnce(0x2999, 0x310, 2);
	}
	switch (D_00308B80[index].state) {
	case 0:
		if (!fade(&D_00308B80[index].fade, 1.0f)) {
			HudState_SetState(&D_00308B80[index], 2);
		}
		HudRadar_UpdateOpen();
		break;
	case 1:
		if (!fade(&D_00308B80[index].fade, 0.0f)) {
			ExitState(arg0);
		}
		HudRadar_UpdateOpen();
		break;
	case 2:
		if ((player->pad->held & button) && GuiMain_TakesInput(index, 3) && !(player->health <= 0.0f)) {
			s32 kind = player->state;

			if (kind != 0x39 && kind != 0x68 && kind != 0x6a && kind != 0x76 && kind != 0x7a && kind != 0x7b &&
				kind != 0x7e && kind != 0x7f && kind != 0x94 && kind != 0x99 && GB_VehicleIsHeroInDeadVehicle(player) == 0) {
				if (((player->pad->held & 0x100) && (button & 0x100)) ||
					(fabs_asm(player->pad->f144) <= 0.0f && fabs_asm(player->pad->f140) <= 0.0f)) {
					HudState_SetState(&D_00308B80[index], 3);
					if (g_gameType == 1 && style_of(player->net_slot) == 1) {
						HelpDataMessages.shown_level_mask |= 1 << ((Level - 1) % 20);
					}
				}
			}
		}
		break;
	case 3:
		GuiMain_PlaySound(5);
		GuiMain_SetModeBits(index, 8);
		if (D_00308B80[index].selection_kind != -1) {
			GuiMain_SetModeBits(index, 0x10);
		}
		HudState_SetState(&D_00308B80[index], 4);
	case 4:
		D_00308B80[index].flags |= 1;
		if (slide(&D_00308B80[index].slide, 1) == 0.0f) {
			if (g_gameType != 1) {
				hudMapItem_t *item = GetCurrentMissionDef();

				if (item != 0 && item->text_id != 0) {
					SetText(0x70011, msg_string(item->text_id));
				} else {
					SetText(0x70011, 0);
				}
				D_00308B80[index].text_alpha = 0.0f;
				SetAlpha(0x70011, D_00308B80[index].text_alpha);
			}
			if (D_00308B80[index].selection_kind != -1) {
				HudState_SetState(&D_00308B80[index], 6);
			} else {
				HudState_SetState(&D_00308B80[index], 5);
			}
		}
		break;
	case 6:
		player->input_lock_timer = 30;
		GuiMain_NoInput(index, 30, 3);
		D_00308B80[index].flags |= 0x10;
		if (HudRadar_ValidSelection(D_00308B80[index].f16C) == 0 && HudRadar_MoveCursor(0x2000) == 0 && HudRadar_MoveCursor(0x4000) == 0 &&
			HudRadar_MoveCursor(0x8000) == 0 && HudRadar_MoveCursor(0x1000) == 0) {
			D_00308B80[index].f16C = -1;
		}
		if (GuiMain_TakesInput(index, 3)) {
			if (player->pad->f1B4 & 0x10) {
				if (!(D_00308B80[index].f164 & 1)) {
					HudRadar_StopSelect(index);
				}
			} else if (player->pad->f1B4 & 0x20) {
				if (!(D_00308B80[index].f164 & 2)) {
					HudRadar_SelectResponse(-1);
				}
			} else if (player->pad->f1B4 & 0x40) {
				if (D_00308B80[index].f16C >= 0) {
					HudRadar_SelectResponse(D_00308B80[index].f16C);
				}
			} else if (player->pad->held & 0xf000) {
				if (HudRadar_MoveCursor(player->pad->held & 0xf000)) {
					GuiMain_PlaySound(0);
				}
			}
		}
		break;
	case 5:
		if (g_gameType != 1) {
			Help_QueueMessageOnce(0x30ad, 0x6e7, 2);
			if (D_00308B80[index].text_alpha < 1.0f) {
				D_00308B80[index].text_alpha = fmin_asm(D_00308B80[index].text_alpha + 0.15f, 1.0f);
				SetAlpha(0x70011, D_00308B80[index].text_alpha);
			}
		}
		if ((player->pad->held & button) && GuiMain_TakesInput(index, 3)) {
			if (((player->pad->held & 0x100) && (button & 0x100)) ||
				(fabs_asm(player->pad->f144) <= 0.0f && fabs_asm(player->pad->f140) <= 0.0f)) {
				HudState_SetState(&D_00308B80[index], 7);
			}
		}
		break;
	case 7:
		GuiMain_PlaySound(6);
		GuiMain_ClearModeBits(index, 0x18);
		HudState_SetState(&D_00308B80[index], 8);
	case 8:
		D_00308B80[index].flags |= 1;
		if (g_gameType != 1 && D_00308B80[index].text_alpha > 0.0f) {
			D_00308B80[index].text_alpha = fmax_asm(D_00308B80[index].text_alpha - 0.15f, 0.0f);
			SetAlpha(0x70011, D_00308B80[index].text_alpha);
		}
		if (slide(&D_00308B80[index].slide, 0) == 0.0f) {
			HudState_SetState(&D_00308B80[index], 2);
		}
		break;
	}
	if (D_00308B80[index].flags & 0x20) {
		HudRadar_UpdateNearest();
	}
	if (D_00308B80[index].flags & 1) {
		HudRadar_UpdateTransition();
	}
	if (D_00308B80[index].flags & 2) {
		HudRadar_UpdateMap(0);
	}
	if (D_00308B80[index].flags & 4) {
		HudRadar_UpdateImage();
	}
	if (D_00308B80[index].flags & 8) {
		HudRadar_UpdateBlips();
	}
	if (D_00308B80[index].flags & 0x10) {
		HudRadar_UpdateCursor();
	}
	D_00308B80[index].flags = 0;
}
