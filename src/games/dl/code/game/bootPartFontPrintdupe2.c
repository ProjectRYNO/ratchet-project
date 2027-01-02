// GAME_EXTRA_FLAGS: -mvu0-use-vf0-vf15
// SPDX-License-Identifier: GPL-3.0-only
/*
 * Adapted on 2027-01-02 from OpenRAC rac4-decomp contributors.
 * https://github.com/OpenRAC/rac4-decomp/tree/edeadfc0501c3dcebb85f47b45071e6ea7ea41cd
 * src/game/text/font_draw_string_gradient.c
 * ProjectRYNO types, symbol bindings, vector helpers and boot section layout. See drawCamera.LICENSE.
 */
#include "bootPartVector.h"

typedef struct bootGlyph {
	/* 0x00 */ u32 position;
	/* 0x04 */ u32 size;
} bootGlyph_t;

typedef struct bootKern {
	/* 0x00 */ s16 glyph;
	/* 0x02 */ s8 adjust;
	/* 0x03 */ u8 last;
} bootKern_t;

typedef struct bootPageSize {
	/* 0x00 */ s16 width;
	/* 0x02 */ s16 height;
} bootPageSize_t;

typedef struct bootFont {
	/* 0x00 */ u8 pad00[0x10];
	/* 0x10 */ u8 pages[16][2];
	/* 0x30 */ u8 pad30[0x10];
	/* 0x40 */ u8 formats[16];
	/* 0x50 */ bootPageSize_t sizes[16];
} bootFont_t;

typedef struct bootColors {
	/* 0x00 */ s32 corner[4];
} bootColors_t;

extern bootFont_t *g_Font;
extern bootGlyph_t *g_FontMetrics;
extern bootKern_t *D_21DE90;
extern u128 GIFtag_FontSpriteGr;
extern s32 FXReg;
extern u8 *vu1_bufPtr;
extern u32 D_3D7D40[];
u8 D_21ECD8 GAME_GP_DATA = 0;
s32 *D_21ECE4 = 0;
s32 *D_21ECE8 = 0;
extern u8 D_21ECEC;
u8 D_21ECED GAME_GP_DATA = 0;
extern u8 D_21ECEE;
extern u64 ConstructEffectTex0(s32, s32, s32, s32, s32);
extern s32 DrawSpriteFontGouraud(f32, f32, f32, f32, s32, s32, s32, s32, u64 *, u64, s32);
extern void ZAddGSRegister(void *, s32, u64, s32);
extern void LoadFontToGS(void);
extern s32 GetCharacterIndex(const u8 *, s32, s32 *);
extern s32 FontStringHeight(const u8 *, s32, f32);
extern s32 FontStringLength(const u8 *, s32, f32);

/* Adjustment of the kerning list k for the following glyph, 0 when it has none. */
static inline s32 kerningAdjustment(bootKern_t *k, s32 glyph)
{
	s32 value = 0;

	if (k != 0) {
		s32 i = 0;
		s32 more = 1;

		while (more) {
			if (k[i].glyph == glyph) {
				value = k[i].adjust;
				more = 0;
			}
			if (k[i].last != 0) {
				more = 0;
			} else {
				i++;
			}
		}
	}
	return value;
}

/* Draws a string with a colour per corner of its glyphs, at a position with the given scales and alignment, and optionally a shadow. */
GAME_SECTION(FontPrint___dupe2) void FontPrint___dupe2(u64 *colors, const u8 *text, s32 length, s32 align, s32 shadow, u64 shadowColor,
				   f32 x, f32 y, f32 scaleX, f32 scaleY, f32 shadowX, f32 shadowY)
{
	bootColors_t current;
	bootColors_t base;
	u64 shadowColors[4];
	s32 glyph, next;
	s32 ok;
	s32 first;
	s32 page;
	u64 texture;
	s32 snap;
	s32 width, height;
	s32 i;
	s32 count;
	u8 *packet;
	bootGlyph_t *g;
	f32 quarterX, quarterY;
	f32 kerning;
	f32 glyphWidth, glyphHeight, step, lead, offsetY;

	quarterX = scaleX * 0.25f;
	quarterY = scaleY * 0.25f;
	base.corner[0] = colors[0];
	base.corner[1] = colors[1];
	base.corner[2] = colors[2];
	base.corner[3] = colors[3];
	current = base;
	ok = 1;
	first = 1;
	kerning = 0.0f;
	page = -1;
	texture = 0;
	shadowColors[0] = shadowColor;
	shadowColors[1] = shadowColor;
	shadowColors[2] = shadowColor;
	shadowColors[3] = shadowColor;
	snap = 0;
	if (scaleX == 1.0f && scaleY == 1.0f && D_21ECEC) {
		snap = 1;
	} else if (D_21ECD8) {
		scaleX = (f32)(s32)(scaleX * 10.0f + 0.5f) / 10.0f;
		scaleY = (f32)(s32)(scaleY * 10.0f + 0.5f) / 10.0f;
	}
	LoadFontToGS();
	ZAddGSRegister(&FXReg, 0x47, 0x33001, 0);
	if (D_21ECED == 0) {
		D_3D7D40[0] = colors[0];
	}
	switch (align) {
	case 0:
		break;
	case 1:
		x -= (f32)(FontStringLength(text, length, scaleX) >> 1);
		break;
	case 2:
		x -= (f32)FontStringLength(text, length, scaleX);
		break;
	case 3:
		y -= (f32)(FontStringHeight(text, length, scaleY) >> 1);
		break;
	case 4:
		width = FontStringLength(text, length, scaleX);
		height = FontStringHeight(text, length, scaleY);
		x -= (f32)(width >> 1);
		y -= (f32)(height >> 1);
		break;
	case 5:
		width = FontStringLength(text, length, scaleX);
		height = FontStringHeight(text, length, scaleY);
		x -= (f32)width;
		y -= (f32)(height >> 1);
		break;
	case 6:
		y -= (f32)FontStringHeight(text, length, scaleY);
		break;
	case 7:
		width = FontStringLength(text, length, scaleX);
		height = FontStringHeight(text, length, scaleY);
		y -= (f32)height;
		x -= (f32)(width >> 1);
		break;
	case 8:
		width = FontStringLength(text, length, scaleX);
		height = FontStringHeight(text, length, scaleY);
		x -= (f32)width;
		y -= (f32)height;
		break;
	}
	packet = vu1_bufPtr;
	count = 0;
	vu1_bufPtr = packet + 0x20;
	for (i = 0; ok && i != length; i++) {
		if (text[i] == 0) {
			ok = 0;
		} else if (text[i] >= 8 && text[i] < 16) {
			if (D_21ECEE) {
				s32 k;
				for (k = 0; k < 4; k++) {
					current.corner[k] = (s32)(colors[k] & 0xff000000) | (D_3D7D40[text[i] - 8] & 0xffffff);
				}
			}
		} else if (text[i] == 0x20) {
			x += (f32)(((g_FontMetrics[0x20].size >> 29) + 2) & 0xfc) * quarterX
				+ (f32)((g_FontMetrics[0x20].size >> 23) & 0x3f) * scaleX;
			kerning = 0.0f;
		} else {
			i += GetCharacterIndex(text, i, &glyph);
			g = &g_FontMetrics[glyph];
			if (g->size & 0x1f800000) {
				s32 row;
				f32 drawX, drawY;
				s32 left, top, shadowLeft, shadowTop;

				if (glyph < 0x20) {
					s32 k;
					for (k = 0; k < 4; k++) {
						s32 alpha = (u32)current.corner[k] >> 24;
						if (alpha >= 0x41) {
							colors[k] = 0x80c0c0c0;
						} else if (alpha >= 0x21) {
							alpha = (alpha - 0x20) * 3 + 0x20;
							colors[k] = (s32)((alpha << 24) | 0xc0c0c0);
						} else {
							colors[k] = (u32)((current.corner[k] & 0xff000000) | 0xc0c0c0);
						}
					}
				} else {
					s32 k;
					for (k = 0; k < 4; k++) {
						colors[k] = current.corner[k];
					}
				}
				if (((u16)g->position & 0xf) != page) {
					bootFont_t *font;
					s32 image, palette;
					page = (u16)g->position & 0xf;
					font = g_Font;
					image = font->pages[page][0];
					palette = font->pages[page][1];
					texture = ConstructEffectTex0(D_21ECE4[image], D_21ECE8[palette], font->sizes[image].width, font->sizes[image].height,
											font->formats[image]);
				}
				glyphWidth = (f32)((g->size >> 23) & 0x3f) * scaleX;
				glyphHeight = (f32)((g->size >> 17) & 0x3f) * scaleY;
				lead = (f32)(s32)(((g->position >> 25) + 2) & 0xfc) * quarterX;
				step = (kerning + (f32)(((g->size >> 29) + 2) & 0xfc)) * quarterX + (f32)((g->size >> 23) & 0x3f) * scaleX;
				row = g->size >> 9;
				row &= 0xff;
				if (row < 0x80) {
					offsetY = (f32)row * quarterY;
				} else {
					offsetY = ((f32)row - 256.0f) * quarterY;
				}
				if (first == 0) {
					x -= lead;
				} else {
					first = 0;
				}
				drawX = x + kerning * quarterX;
				drawY = y + offsetY;
				left = (s32)(drawX + 0.5f);
				top = (s32)(drawY + 0.5f);
				shadowLeft = (s32)(drawX + shadowX + 0.5f);
				shadowTop = (s32)(drawY + shadowY + 0.5f);
				if (glyph >= 0x21 && shadow) {
					if (DrawSpriteFontGouraud((f32)shadowLeft, (f32)shadowTop, glyphWidth, glyphHeight, (g->position >> 16) & 0x1ff, g->size & 0x1ff,
									  (g->size >> 23) & 0x3f, (g->size >> 17) & 0x3f, shadowColors, texture, snap)) {
						count++;
					}
				}
				x += step;
				if (DrawSpriteFontGouraud((f32)left, (f32)top, glyphWidth, glyphHeight, (g->position >> 16) & 0x1ff, g->size & 0x1ff,
								  (g->size >> 23) & 0x3f, (g->size >> 17) & 0x3f, colors, texture, snap)) {
					count++;
				}
				kerning = 0.0f;
				if ((g->position & 0xfff0) && i != length) {
					GetCharacterIndex(text, i + 1, &next);
					if (next != 0) {
						kerning = (f32)kerningAdjustment((bootKern_t *)((u32)D_21DE90 + ((g->position >> 2) & 0x3ffc)), next);
					}
				}
			}
		}
	}
	if (count != 0) {
		((u32 *)packet)[0] = (count * 8 + 1) | 0x10000000;
		((u32 *)packet)[1] = 0;
		((u32 *)packet)[2] = 0;
		((u32 *)packet)[3] = (count * 8 + 1) | 0x50000000;
		*(u128 *)(packet + 0x10) = GIFtag_FontSpriteGr;
		((u32 *)packet)[4] = count | 0x8000;
		ZAddGSRegister(&FXReg, 8, 5, 0);
	} else {
		vu1_bufPtr -= 0x20;
	}
}
