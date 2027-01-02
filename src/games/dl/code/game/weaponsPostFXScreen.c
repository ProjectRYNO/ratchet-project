// GAME_EXTRA_FLAGS: -mvu0-use-vf0-vf6 -G16
// SPDX-License-Identifier: GPL-3.0-only
// License text in drawCamera.LICENSE
/*
 * Adapted on 2027-01-02 from OpenRAC rac4-decomp contributors.
 * https://github.com/OpenRAC/rac4-decomp/tree/edeadfc0501c3dcebb85f47b45071e6ea7ea41cd
 * src/game/ui/hud/menu_preview_draw_screen_static.c
 * ProjectRYNO types, symbol bindings, vector helpers and boot section layout.
 */
#include "weaponsVector.h"

/* The quad that is being drawn: its corners, colours and texture coordinates. */
typedef struct wpnDrawContext {
	/* 0x00 */ s128 *points;
	/* 0x04 */ s32 *colors;
	/* 0x08 */ f32 *coords;
} wpnDrawContext_t;

/* Where the camera is and its three axes. */
typedef struct wpnView {
	/* 0x00 */ s128 position;
	/* 0x10 */ u8 pad10[0x10];
	/* 0x20 */ s128 axes[3];
} wpnView_t;

typedef struct wpnOverlay {
	/* 0x00 */ s32 countdown;
	/* 0x04 */ u8 drawOverlay;
} wpnOverlay_t;
extern wpnOverlay_t upgradeScreen __asm__("WPN_UpdateCountDown");
extern s32 g_BloomFlag;
extern s32 worldUpdateTime;
extern wpnDrawContext_t FXReg;
extern wpnView_t Camera[];
extern u8 D_3D0030[];

extern void SetBlendMode(void *, s32, s32, s32);
extern void SetTexture(void *, s32);
extern void DrawQuad___dupe3(void *, s32);
extern void FastMemCopy(void *, const void *, u32);
extern s32 FastTweenColor(s32, s32, f32);
extern f32 MB_randRange(f32, f32);

/* Entry i of a table of texture coordinates. */
static inline const u8 *entry(const u8 *table, s32 i)
{
	return table + i * 0x20;
}

/* A quad in front of the camera, at a distance; size is half its width and height. */
static inline void place_quad(s128 away, s128 size)
{
	const s128 *axes = Camera[0].axes;
	s128 center, corner;
	center = vu0_add_xyz(Camera[0].position, vu0_scale_xyz(axes[0], away));
	corner = center;
	corner = vu0_add_xyz(corner, vu0_scale_xyz(axes[1], size));
	corner = vu0_sub_xyz(corner, vu0_scale_xyz(axes[2], size));
	FXReg.points[0] = corner;
	corner = center;
	corner = vu0_add_xyz(corner, vu0_scale_xyz(axes[1], size));
	corner = vu0_add_xyz(corner, vu0_scale_xyz(axes[2], size));
	FXReg.points[1] = corner;
	corner = center;
	corner = vu0_sub_xyz(corner, vu0_scale_xyz(axes[1], size));
	corner = vu0_sub_xyz(corner, vu0_scale_xyz(axes[2], size));
	FXReg.points[2] = corner;
	corner = center;
	corner = vu0_sub_xyz(corner, vu0_scale_xyz(axes[1], size));
	corner = vu0_add_xyz(corner, vu0_scale_xyz(axes[2], size));
	FXReg.points[3] = corner;
}

/* One colour for all four corners. */
static inline void set_colors(s32 color)
{
	FXReg.colors[0] = color;
	FXReg.colors[1] = color;
	FXReg.colors[2] = color;
	FXReg.colors[3] = color;
}

/* The texture coordinates of the whole texture. */
static inline void set_coords(void)
{
	FastMemCopy(FXReg.coords, entry(D_3D0030, 3), 0x20);
}

/* Draws the quad with a texture and a blend mode. */
static inline void draw_quad(s32 texture, s32 blend)
{
	SetTexture(&FXReg, texture);
	SetBlendMode(&FXReg, blend, 1, 1);
	DrawQuad___dupe3(&FXReg, 1);
}

/* Draws the quads that cover the whole screen: a dark one, a noise that slides over it and flickers, and fine lines. */
GAME_SECTION(WPN_PostFX_Screen) void WPN_PostFX_Screen(void *unused)
{
	s128 near = WORDS_CONST_X(0x3f000000);
	s128 size = WORDS_CONST_X(0x3f800000);

	if (upgradeScreen.drawOverlay) {
		place_quad(near, size);
		set_coords();
		set_colors(0);
		draw_quad(0x16, 1);
	}
	place_quad(WORDS_CONST_X(0x41200000), WORDS_CONST_X(0x40e00000));
	set_coords();
	set_colors(0x80000000);
	draw_quad(0x16, 4);
	g_BloomFlag |= 1;
	place_quad(near, size);
	set_coords();
	FXReg.coords[0] = FXReg.coords[0] * 0.5f + (f32)(worldUpdateTime % 500) / 500.0f;
	FXReg.coords[2] = FXReg.coords[2] * 0.5f + (f32)(worldUpdateTime % 500) / 500.0f;
	FXReg.coords[4] = FXReg.coords[4] * 0.5f + (f32)(worldUpdateTime % 500) / 500.0f;
	FXReg.coords[6] = FXReg.coords[6] * 0.5f + (f32)(worldUpdateTime % 500) / 500.0f;
	FXReg.coords[1] *= 0.5f;
	FXReg.coords[3] *= 0.5f;
	FXReg.coords[5] *= 0.5f;
	FXReg.coords[7] *= 0.5f;
	set_colors(FastTweenColor(0x25103940, 0, MB_randRange(0.3f, 0.4f)));
	draw_quad(0x1f, 9);
	set_coords();
	set_coords();
	FXReg.coords[0] *= 40.0f;
	FXReg.coords[2] *= 40.0f;
	FXReg.coords[4] *= 40.0f;
	FXReg.coords[6] *= 40.0f;
	FXReg.coords[1] *= 40.0f;
	FXReg.coords[3] *= 40.0f;
	FXReg.coords[5] *= 40.0f;
	FXReg.coords[7] *= 40.0f;
	set_colors(0x40000000);
	draw_quad(0x1c, 5);
}
