// GAME_EXTRA_FLAGS: -mvu0-use-vf0-vf0 -G16
// SPDX-License-Identifier: GPL-3.0-only
/*
 * Adapted on 2027-01-02 from OpenRAC rac4-decomp contributors.
 * https://github.com/OpenRAC/rac4-decomp/tree/edeadfc0501c3dcebb85f47b45071e6ea7ea41cd
 * src/game/text/font_select.c
 * ProjectRYNO types, symbol bindings, vector helpers and boot section layout. See drawCamera.LICENSE.
 */
#include "bootPartVector.h"

typedef struct bootFontSize16 {
	/* 0x00 */ s16 x;
	/* 0x02 */ s16 y;
} bootFontSize16_t;

typedef struct bootFontData {
	/* 0x00 */ u8 count0;
	/* 0x01 */ u8 count1;
	/* 0x02 */ u8 pad02[0x2e];
	/* 0x30 */ u8 f30[0x10];
	/* 0x40 */ u8 f40[0x10];
	/* 0x50 */ bootFontSize16_t f50[0x10];
	/* 0x90 */ s32 f90[0x10];
	/* 0xd0 */ s32 fD0[0x10];
} bootFontData_t;

typedef struct bootFontGlyph {
	/* 0x00 */ u32 first;
	/* 0x04 */ u32 metrics;
} bootFontGlyph_t;

typedef struct bootFontKern {
	/* 0x00 */ s16 glyph;
	/* 0x02 */ s8 adjust;
	/* 0x03 */ u8 last;
} bootFontKern_t;

extern s32 Level;
extern u8 InFrontEnd;
extern bootFontData_t *g_Font;
extern bootFontGlyph_t *g_FontMetrics;
extern bootFontKern_t *D_21DE90;
extern bootFontData_t *D_21DE98[3];
extern bootFontGlyph_t *D_21DEA8[3];
extern bootFontKern_t *D_21DEB8[3];
extern s32 g_CurrentFontName;
extern s32 *D_21ECE4;
extern s32 *D_21ECE8;
extern s32 D_3D7C80[];
extern s32 D_3D7BC0[];

void FontSet(s32 font);
s32 D_454C38(f32 *width, f32 *height, s32 mode);
s32 D_454E18(const u8 *text, s32 length, f32 scale);
s32 D_454F98(const u8 *text, s32 length, f32 scale);

s32 *D_21ECE4 = 0;
s32 *D_21ECE8 = 0;
extern u32 D_2212CC;

extern int LoadPalToGs(int a1, int a2);
extern s32 M7326_SetColorsByType(s32, s32, s32, s32);

/* Select the font, its glyphs and kerning data, and the two handle rows.
 * Leave the current selection unchanged when the third font is disabled. */
GAME_SECTION(FontSet) void FontSet(s32 font)
{
	if (Level >= 0 && InFrontEnd == 0 && font == 2) {
		return;
	}
	g_CurrentFontName = font;
	g_Font = D_21DE98[font];
	g_FontMetrics = D_21DEA8[font];
	D_21DE90 = D_21DEB8[font];
	D_21ECE4 = &D_3D7BC0[font * 16];
	D_21ECE8 = &D_3D7C80[font * 16];
}
