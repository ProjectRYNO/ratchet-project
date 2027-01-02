// GAME_EXTRA_FLAGS: -mvu0-use-vf0-vf0
// SPDX-License-Identifier: GPL-3.0-only
/*
 * Adapted on 2027-01-02 from OpenRAC rac4-decomp contributors.
 * https://github.com/OpenRAC/rac4-decomp/tree/edeadfc0501c3dcebb85f47b45071e6ea7ea41cd
 * src/game/system/transition_scene_draw_track_name.c
 * ProjectRYNO types, symbol bindings, vector helpers and boot section layout. See drawCamera.LICENSE.
 */
#include "bootPartVector.h"

typedef struct bootLevelLoadState {
	/* 0x00 */ u8 pad0[0x74];
	/* 0x74 */ s32 elapsed_frames;
} bootLevelLoadState_t;

typedef struct bootMessageScreen {
	/* 0x00 */ u8 pad0[0x10];
	/* 0x10 */ char title[0x40];
	/* 0x50 */ u8 advance_done;
	/* 0x51 */ u8 is_ending;
} bootMessageScreen_t;

extern s32 D_1D3F44[];
extern s32 g_CurrentFontName;
extern bootLevelLoadState_t Scene;
extern bootMessageScreen_t g_TransitionData_Space;
extern void SetupGifPaging(s32);
extern void DoGifPaging(void);
extern void DrawTextShadow(s32, s32, s32, s32, s32, s32);
extern void FontSet(s32);
extern s32 FontStringLength(const char *, s32, f32);
extern void FontPrint(f32, f32, f32, f32, u64, const char *, s32, s32, s32, u64, f32, f32);
extern void VU1_addGSregister(s32, u64, s32);
extern void Transition_DefaultDraw(void);

/* Draws the name of the current track in a dark box at the lower left; both fade in from the thirtieth frame on. */
GAME_SECTION(TransitionDraw_Space) void TransitionDraw_Space(void)
{
	s32 font;
	s32 width;
	s32 bottom;
	s32 alpha;
	s32 shade;
	u64 color;
	s32 left;

	Transition_DefaultDraw();
	if (g_TransitionData_Space.is_ending != 0 && Scene.elapsed_frames > 30) {
		font = g_CurrentFontName;
		FontSet(0);
		width = FontStringLength(g_TransitionData_Space.title, -1, 1.2f);
		bottom = D_1D3F44[0];
		left = bottom - 0x5a;
		SetupGifPaging(1);
		alpha = Scene.elapsed_frames - 30;
		alpha <<= 1;
		if (alpha > 160) {
			alpha = 160;
		}
		color = (alpha << 24) | 0xc37a33;
		shade = alpha > 64 ? 64 : alpha;
		VU1_addGSregister(0x42, 0x8000000044UL, 0);
		VU1_addGSregister(0x47, 0x33001, 0);
		DrawTextShadow(bottom - 0x5c, bottom - 0x45, 0x56, width + 0x5e, shade, 0);
		FontPrint(90.0f, left, 1.2f, 1.2f, color, g_TransitionData_Space.title, -1, 0, 0, 0x80000000UL, 0.0f, 0.0f);
		FontSet(font);
		DoGifPaging();
	}
}
