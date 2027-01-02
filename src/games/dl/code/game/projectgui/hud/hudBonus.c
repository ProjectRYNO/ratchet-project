// SPDX-License-Identifier: GPL-3.0-only
/* Adapted 2027-01-02 from OpenRAC/rac4-decomp contributors.
 * https://github.com/OpenRAC/rac4-decomp/tree/edeadfc0501c3dcebb85f47b45071e6ea7ea41cd
 * src/game/ui/hud/results_screen_show_bonus_rewards.c
 * ProjectRYNO types, names and boot object bindings. See drawCamera.LICENSE.
 */
#include "../guiVu.h"

typedef struct hudBonusResultsScreen {
	/* 0x00 */ s32 step;
	/* 0x04 */ u8 pad4[0x78];
	/* 0x7c */ s32 hold_frames;
	/* 0x80 */ s32 reward_index;
	/* 0x84 */ u8 pad84[0xdc];
	/* 0x160 */ u8 step_started;
	/* 0x161 */ u8 pad161[0x13];
	/* 0x174 */ s32 icon_image;
} hudBonusResultsScreen_t;

extern hudBonusResultsScreen_t HCD;
extern s32 HCP;
extern u8 rewardImages[][8] __asm__("D_001C2040+49304");

u8 D_21F7D0 GAME_GP_DATA = 0;
s32 D_21F7CC GAME_GP_DATA = 0;
typedef union floatBits {
	/* 0x00 */ f32 value;
	/* 0x00 */ u32 bits;
} floatBits_t;
floatBits_t D_221740 GAME_GP_DATA = {0.0f};

extern s32 MF_GetNewTournamentMask(void);
extern void *Element(void *, s32);
extern void GetPosition(void *, f32 *, f32 *);
extern u8 *ST_GetMissionRewardData___dupe2(s32, s32);
extern s32 msg_string(s32);
extern s32 SetText(void *, s32);
extern void SetScale(void *, f32, f32);
extern void SetTexture2(void *, s32);
extern s32 SetColor(void *, u32);
extern void SetAlpha(void *, f32);
extern void SetPosition(void *, f32, f32);
extern void PIB_DropImage(s32);
extern s32 PIB_GetImage(void *, s32);
extern void SetRectangleDataSource(void *, s32);
extern void GuiMain_PlaySound(s32);
extern f32 SlideDelt(f32 *, f32, f32, f32);
extern f32 Lerp___dupe2(f32, f32, f32);

/* Shows each reward set in the `MF_GetNewTournamentMask` mask in turn with the same slide and icon
   animation, using records of kind 7. */
GAME_SECTION(HudComplete_UpdateTournament) void HudComplete_UpdateTournament(void)
{
	s32 mask;
	f32 sp0;
	f32 sp4;
	u8 *reward;
	f32 icon_size;

	mask = MF_GetNewTournamentMask();
	if (mask == 0) {
		HCD.step += 1;
		return;
	}

	while (((mask >> HCD.reward_index) ^ 1) & 1) {
		HCD.reward_index += 1;
		if (HCD.reward_index >= 5) {
			HCD.reward_index = 0;
			D_221740.value = 0.0f;
			HCD.step += 1;
			D_21F7CC = 0;
			D_21F7D0 = 0;
			return;
		}
	}

	GetPosition(Element(&HCP, 0x2e), &sp0, &sp4);
	sp0 -= 0.5f;
	if (D_21F7D0 == 0) {
		D_21F7D0 = 1;
		reward = ST_GetMissionRewardData___dupe2(7, HCD.reward_index);
		SetText(Element(&HCP, 0x3a), msg_string(*(s32 *)(reward + 0x14)));
		SetScale(Element(&HCP, 0x35), 0.11f, 0.11f * 1.33333f);
		SetTexture2(Element(&HCP, 0x35), 0x7548);
		SetColor(Element(&HCP, 0x35), 0x80d0d0d0);
		SetAlpha(Element(&HCP, 0x35), 1.0f);
		sp0 = -0.75f;
		SetPosition(Element(&HCP, 0x2e), -0.25f, sp4);
		SetPosition(Element(&HCP, 0x36), 1.25f, sp4);
		if (HCD.icon_image != 0) {
			PIB_DropImage(HCD.icon_image);
		}
		HCD.icon_image = PIB_GetImage(rewardImages[*(s32 *)(reward + 0x10)], -1);
		SetTexture2(Element(&HCP, 0x34), 1);
		SetRectangleDataSource(Element(&HCP, 0x34), HCD.icon_image);
	}

	switch (D_21F7CC) {
		case 0:
			GuiMain_PlaySound(0x2b);
			D_21F7CC += 1;
			/* fallthrough */
		case 1:
			if (SlideDelt(&sp0, 0.0f, 0.0f, 0.05f) != 0.0f) {
				SetPosition(Element(&HCP, 0x2e), sp0 + 0.5f, sp4);
				SetPosition(Element(&HCP, 0x36), 0.5f - sp0, sp4);
				return;
			}
			GuiMain_PlaySound(0x36);
			HCD.hold_frames = 0x3c;
			D_21F7CC += 1;
			return;

		case 2:
			GuiMain_PlaySound(0x2c);
			SetTexture2(Element(&HCP, 0x35), 0x7549);
			SetColor(Element(&HCP, 0x35), 0x80d0d0d0);
			D_21F7CC += 1;
			/* fallthrough */
		case 3:
			if (SlideDelt(&D_221740.value, 1.0f, 0.0f, 0.05f) != 0.0f) {
				icon_size = Lerp___dupe2(0.11f, 0.3f, D_221740.value);
				SetScale(Element(&HCP, 0x35), icon_size, icon_size * 1.33333f);
				SetAlpha(Element(&HCP, 0x35), 1.0f - D_221740.value);
				return;
			}
			HCD.hold_frames = 0x3c;
			D_21F7CC += 1;
			return;

		case 4:
			GuiMain_PlaySound(0x2d);
			D_21F7CC += 1;
			/* fallthrough */
		case 5:
			if (SlideDelt(&sp0, 0.75f, 0.0f, 0.05f) != 0.0f) {
				SetPosition(Element(&HCP, 0x2e), sp0 + 0.5f, sp4);
				SetPosition(Element(&HCP, 0x36), 0.5f - sp0, sp4);
				return;
			}
			D_221740.value = 0.0f;
			D_21F7CC = 0;
			D_21F7D0 = 0;
			HCD.reward_index += 1;
			return;
	}
}
