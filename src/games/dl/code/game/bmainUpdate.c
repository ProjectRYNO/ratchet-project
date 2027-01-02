// SPDX-License-Identifier: GPL-3.0-only
/* Adapted for ProjectRYNO on 2027-01-02 from OpenRAC rac4-decomp contributors,
 * https://github.com/OpenRAC/rac4-decomp/tree/edeadfc0501c3dcebb85f47b45071e6ea7ea41cd
 * src/game/ui/hud/intro_banner_update.c. Local types, symbols and sections.
 * See drawCamera.LICENSE for license terms. */
#include "common.h"
#include "types.h"
#include "game_section.h"
/* Adapted from VP's public PAL src/pal/game/ui/hud/intro_banner_update.c at 6b1ce1f0; US references verified separately. */

typedef struct bootCardJob {
	/* 0x000 */ u8 pad0[8];
	/* 0x008 */ s32 card_type;
	/* 0x00c */ s32 free_kb;
	/* 0x010 */ s32 card_status;
	/* 0x014 */ s32 formatted;
	/* 0x018 */ s16 save_slot;
	/* 0x01a */ u8 pad1a[0x1c4 - 0x1a];
	/* 0x1c4 */ s32 state;
	/* 0x1c8 */ s32 pad1c8;
	/* 0x1cc */ s32 queued_state;
	/* 0x1d0 */ s32 queued_port;
} bootCardJob_t;

typedef struct bootPadState {
	/* 0x000 */ u8 pad0[0x1a4];
	/* 0x1a4 */ u32 pressed_buttons;
} bootPadState_t;

/* Only the prefix of MovieQueue in globals.h is needed here. */
typedef struct bootMovieQueue {
	/* 0x00 */ int intro;
	/* 0x04 */ short *pIntro;
	/* 0x08 */ int items[10][2];
} bootMovieQueue_t;

s32 in_boot_state[1] GAME_GP_DATA = {0};
s32 boot_state __asm__("D_21E1F0") GAME_GP_DATA = {0};
s32 state_timer __asm__("D_21E1F4") GAME_GP_DATA = {0};
s32 bootAbort __asm__("D_21E30C") GAME_GP_DATA = {0};
f32 bootTextSize __asm__("D_21E318") GAME_GP_DATA = {0};
extern bootCardJob_t g_memcard __asm__("D_171948");
extern u8 widescreen_enabled[] __asm__("bootSettings+0xb3");
extern bootPadState_t *pPad0;
extern s32 g_easyAbort;
extern char misc_text_buffer[];
extern char bootTextFormat[] __asm__("D_21E310");
extern bootMovieQueue_t gMovieQueue;

extern void FontSet(s32);
extern const char *msg_string(s32);
extern s32 sprintf(char *arg0, const char *arg1, ...);
extern void SetFontWindow(void *, int, int, int, int, int, int, int, int);
extern void FontPrintWindow(void *, u64, const char *, s32, f32, f32, u64);
extern void QueueMovie(bootMovieQueue_t *q, int value);
extern int PlayNextQueuedMovie(bootMovieQueue_t *p);

static inline void func_00438688_stop(void)
{
	g_memcard.card_status = 0;
	if (g_memcard.queued_state < 0) {
		g_memcard.queued_port = 0;
		g_memcard.queued_state = 7;
	}
}

static inline void func_00438688_next(s32 state)
{
	state_timer = 0;
	boot_state = state;
}

/* Fades a banner in and out and steps a small state machine kept in `boot_state`. */
GAME_SECTION(UpdateBoot) void UpdateBoot(void)
{
	u8 buf[0x20];
	s32 color;

	if (state_timer < 0x96) {
		color = (state_timer - 15) * 0xe0 / 60;
	} else {
		color = (0x11d - state_timer) * 0xe0 / 60;
	}
	if (color < 0) {
		color = 0;
	}
	state_timer++;
	if (color > 0xe0) {
		color = 0xe0;
	}
	color = 0x80000000 | (color << 16) | (color << 8) | color;
	FontSet(1);

	switch (boot_state) {
	case 0:
		in_boot_state[0] = 1;
		if (g_memcard.state != 2 || g_memcard.queued_state >= 0) {
			boot_state = 1;
		}
		break;
	case 1:
	case 2:
	case 3:
		in_boot_state[0] = 1;
		if (g_memcard.state == 2 && g_memcard.queued_state < 0) {
			if (g_memcard.card_type != 2
				|| (g_memcard.formatted != 0 && g_memcard.save_slot < -1 && g_memcard.free_kb < 400)) {
				if (g_memcard.card_type != 2) {
					boot_state = 2;
				} else if (g_memcard.save_slot != -4) {
					boot_state = 3;
				}
				func_00438688_stop();
			} else {
				func_00438688_stop();
				func_00438688_next(4);
			}
		}
		if (state_timer >= 0x5b && (pPad0->pressed_buttons & 0xffff0fff)) {
			func_00438688_stop();
			func_00438688_next(4);
		}
		if (boot_state == 2) {
			FontSet(0);
			sprintf(misc_text_buffer, bootTextFormat, msg_string(0x19d), msg_string(0x24f));
			SetFontWindow(buf, 0, 0x1e0, 0x2c, 0x1d4, 0x100, 0xc8, 0x10, 3);
			FontPrintWindow(buf, 0x80b0b0b0LL, misc_text_buffer, -1, 1.0f, 1.0f, 0x80000000LL);
		} else if (boot_state == 3) {
			FontSet(0);
			sprintf(misc_text_buffer, bootTextFormat, msg_string(0x198), msg_string(0x24f));
			SetFontWindow(buf, 0, 0x1e0, 0x2c, 0x1d4, 0x100, 0xc8, 0x10, 3);
			FontPrintWindow(buf, 0x80b0b0b0LL, misc_text_buffer, -1, 1.0f, 1.0f, 0x80000000LL);
		}
		break;
	case 4:
		in_boot_state[0] = 1;
		FontSet(0);
		SetFontWindow(buf, 0, 0x1e0, 0x2c, 0x1d4, 0x100, 0x168, 0x10, 3);
		FontPrintWindow(buf, color, msg_string(0x242), -1, 1.0f, 1.0f, 0x80000000LL);
		FontSet(2);
		SetFontWindow(buf, 0, 0x1e0, 0xc, 0x1f4, 0x100, 0xc8, 0x10, 3);
		FontPrintWindow(buf, color, msg_string(0x1827), -1, bootTextSize, bootTextSize, 0x80000000LL);
		FontSet(0);
		if (g_memcard.save_slot == -1 && (pPad0->pressed_buttons & 0xffff0fff)) {
			bootAbort = 1;
		}
		if (state_timer >= 0x12d) {
			if (bootAbort != 0) {
				func_00438688_next(8);
			} else {
				func_00438688_next(6);
			}
		}
		break;
	case 6:
		in_boot_state[0] = 1;
		FontSet(2);
		SetFontWindow(buf, 0, 0x1e0, 0x20, 0x1e0, 0x100, 0xc8, 0x15, 3);
		FontPrintWindow(buf, color, msg_string(0x1b75), -1, 1.0f, 1.0f, 0x80000000LL);
		FontSet(0);
		if (g_memcard.save_slot == -1 && (pPad0->pressed_buttons & 0xffff0fff)) {
			func_00438688_next(7);
			in_boot_state[0] = 0;
			break;
		}
		if (state_timer >= 0x12d) {
			if (g_memcard.save_slot == -1) {
				g_easyAbort = 0;
			} else {
				g_easyAbort = 0x80;
			}
			gMovieQueue.intro = 1;
			if (widescreen_enabled[0]) {
				QueueMovie(&gMovieQueue, 0x17);
			} else {
				QueueMovie(&gMovieQueue, 0x18);
			}
			PlayNextQueuedMovie(&gMovieQueue);
			func_00438688_next(7);
			in_boot_state[0] = 0;
		}
		break;
	case 7:
		func_00438688_next(8);
		break;
	case 8:
		in_boot_state[0] = 0;
		if (g_memcard.state == 2 && g_memcard.queued_state < 0) {
			g_memcard.queued_port = 0;
			g_memcard.queued_state = 0x18;
		}
		break;
	}
}
