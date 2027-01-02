// SPDX-License-Identifier: GPL-3.0-only
// License text in drawCamera.LICENSE
/*
 * Adapted on 2027-01-02 from OpenRAC rac4-decomp contributors.
 * https://github.com/OpenRAC/rac4-decomp/tree/edeadfc0501c3dcebb85f47b45071e6ea7ea41cd
 * src/game/effects/draw_ring_strip_shell.c
 * ProjectRYNO types, symbol bindings, vector helpers and boot section layout.
 */
#include "effectsCommonVector.h"

typedef struct fxDrawLayeredRingSpot {
	/* 0x00 */ f32 u;
	/* 0x04 */ f32 v;
} fxDrawLayeredRingSpot_t;

/* The texture coordinates of the strip that is being drawn. */
typedef struct fxDrawLayeredRingSpots {
	/* 0x00 */ fxDrawLayeredRingSpot_t *spots;
} fxDrawLayeredRingSpots_t;

extern s128 *FXReg;
extern fxDrawLayeredRingSpots_t D_221278;
extern void SetTexture(void *, s32);
extern void SetBlendMode(void *, s32, s32, s32);
extern void DrawStrip(void *, s32, s32, s32);
extern void FXU_SetupRingStripVerts(s32, f32, f32, const s128 *, s32, f32 *, s32);
extern f32 FastSin(f32);

/* Draws a round shape as a run of textured strips between rings of points: the size of the rings follows a sine from one end to the
 * other, and the two columns of the texture alternate between them. */
GAME_SECTION(DrawLayeredRing) void DrawLayeredRing(u8 *unused, s32 count, const s128 *matrix, s32 texture, s32 pad, f32 width, f32 low, f32 high, f32 height, s32 color, s32 mode)
{
	s32 i, k;
	s32 any = count > 0;
	s32 n;
	f32 radius;
	f32 x;
	f32 step;
	f32 half;
	f32 dx;

	n = 1;
	if (any) {
		n = count;
	}
	SetTexture(&FXReg, texture);
	SetBlendMode(&FXReg, mode, 1, 1);
	for (k = 0; k < 22; k++) {
		D_221278.spots[k].u = (k / 2) & 1;
	}
	radius = n >= 2 ? low : high;
	x = width;
	step = (high - low) * 2.0f / (f32)(n & ~1);
	dx = width * 2.0f / (f32)n;
	half = (f32)n * 0.5f;
	FXU_SetupRingStripVerts(0, radius, x, matrix, 22, &height, color);
	for (i = 1; i <= n; i++) {
		f32 t = fastAbs(half - (f32)i);

		if (t <= 0.5f) {
			radius = high;
			if (n & 1) {
				x -= dx;
			} else {
				x = 0.0f;
			}
		} else {
			t = half - t;
			if (t == 0.0f) {
				radius = low;
			} else {
				f32 angle = (step * t + low) * 1.5707964f;

				angle = angle / high;
				radius = FastSin(angle) * high;
			}
			x -= dx;
		}
		FXU_SetupRingStripVerts(i & 1, radius, x, matrix, 22, &height, color);
		DrawStrip(&FXReg, 22, 1, 1);
	}
}
