// GAME_EXTRA_FLAGS: -mvu0-use-vf0-vf0
// SPDX-License-Identifier: GPL-3.0-only
/*
 * Adapted on 2027-01-02 from OpenRAC rac4-decomp contributors.
 * https://github.com/OpenRAC/rac4-decomp/tree/edeadfc0501c3dcebb85f47b45071e6ea7ea41cd
 * src/game/text/text_draw_three_lines.c
 * ProjectRYNO types, symbol bindings, vector helpers and boot section layout. See drawCamera.LICENSE.
 */
#include "bootPartVector.h"

GAME_SAVE_GPR128_PRIMER(bootPartGui_DrawDecoratedWindowPrimer);

/* A box of text: its place and the height of a line. */
typedef struct bootBox {
	/* 0x00 */ s16 f0;
	/* 0x02 */ s16 f2;
	/* 0x04 */ s16 f4;
	/* 0x06 */ s16 f6;
	/* 0x08 */ s16 f8;
	/* 0x0a */ s16 y;
	/* 0x0c */ s16 fC;
	/* 0x0e */ s16 fE;
	/* 0x10 */ s16 height;
	/* 0x12 */ s16 f12;
	/* 0x14 */ s16 f14[4];
} bootBox_t;

extern u32 strlen(const char *);
extern void FontPrintWindow(bootBox_t *, f32, f32, long, const char *, u32, u64);

void Gui_DrawDecoratedWindow(bootBox_t *place, s32 color, char *first, s32 a3, s32 a4, s32 a5, s32 a6, char *second, char *third, s32 a9) GAME_SAVE_GPR128;

/* Draws up to three texts below each other in a box: the second starts nine lines down, the third one line below that. */
GAME_SECTION(Gui_DrawDecoratedWindow) void Gui_DrawDecoratedWindow(bootBox_t *place, s32 color, char *first, s32 a3, s32 a4, s32 a5, s32 a6, char *second, char *third, s32 a9)
{
	bootBox_t box = *place;

	FontPrintWindow(&box, 1.0f, 1.0f, color, first, first != 0 ? strlen(first) : 0, 0x80000000);
	box.y += box.height * 9;
	FontPrintWindow(&box, 1.0f, 1.0f, color, second, second != 0 ? strlen(second) : 0, 0x80000000);
	box.y += box.height;
	FontPrintWindow(&box, 1.0f, 1.0f, color, third, third != 0 ? strlen(third) : 0, 0x80000000);
}
