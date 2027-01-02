// GAME_EXTRA_FLAGS: -ffast-math
// SPDX-License-Identifier: GPL-3.0-only
// License text in drawCamera.LICENSE
/*
 * Adapted on 2027-01-02 from OpenRAC rac4-decomp contributors.
 * https://github.com/OpenRAC/rac4-decomp/tree/edeadfc0501c3dcebb85f47b45071e6ea7ea41cd
 * src/game/moby/moby_update_tint.c
 * ProjectRYNO types, symbol bindings, vector helpers and boot section layout.
 */
#include "mobyutilVector.h"

typedef struct mobyUpdateColorFlashTintState {
	/* 0x00 */ s16 frames;
	/* 0x02 */ s16 mode;
	/* 0x04 */ s32 color;
	/* 0x08 */ s32 saved_color;
	/* 0x0c */ s32 flags;
} mobyUpdateColorFlashTintState_t;

typedef struct mobyUpdateColorFlashMoby {
	/* 0x00 */ u8 pad00[0x23];
	/* 0x23 */ u8 f23;
} mobyUpdateColorFlashMoby_t;

extern f32 FastCos(f32);
extern u32 FastTweenColor(u32, u32, f32);
extern void SetMobyAmbientLights(void *arg0, s32 arg1, s32 arg2, s32 arg3);
extern void GetMobyAmbientLights(void *arg0, s32 *arg1, s32 *arg2, s32 *arg3);
extern void *MB_GetFlashVars(void *);
extern void MB_EndColorFlash(void *arg0, void *arg1);

static inline f32 ratio(s32 t, f32 span)
{
	return (f32)t / span;
}

static inline f32 wave(s32 t, s32 period)
{
	return FastCos((f32)(t % period) * 6.2831855f / (f32)period - 3.1415927f) * 0.5f + 0.5f;
}

/* Advances a moby's color tint by one frame: mode 0 records the current color, 1 flashes and
   fades back, 2 and 3 pulse, 4 blinks, 5 holds the target color and 6 fades over 30 frames;
   finished tints are cleared. */
GAME_SECTION(MB_UpdateColorFlash) void MB_UpdateColorFlash(mobyUpdateColorFlashMoby_t *moby, mobyUpdateColorFlashTintState_t *tint)
{
	s32 r, g, b;
	s32 a;
	s32 color;
	f32 f;
	f32 len;

	if (tint == 0) {
		tint = MB_GetFlashVars(moby);
		if (tint == 0) {
			return;
		}
	}
	switch (tint->mode) {
	case 0:
		if (!(tint->flags & 2)) {
			GetMobyAmbientLights(moby, &r, &g, &b);
			tint->saved_color = (moby->f23 << 24) | (b << 16) | (g << 8) | r;
		}
		break;
	case 1:
		if (tint->frames < 5) {
			color = FastTweenColor(tint->saved_color, tint->color, (f32)tint->frames * 0.25f);
			a = (u32)color >> 24;
			b = (color >> 16) & 0xff;
			g = (color >> 8) & 0xff;
			r = color & 0xff;
			SetMobyAmbientLights(moby, r, g, b);
			if (tint->flags & 1) {
				moby->f23 = a;
			}
		} else if (tint->frames < 0x14) {
			color = FastTweenColor(tint->color, tint->saved_color, ratio(tint->frames - 5, 14.0f));
			a = (u32)color >> 24;
			b = (color >> 16) & 0xff;
			g = (color >> 8) & 0xff;
			r = color & 0xff;
			SetMobyAmbientLights(moby, r, g, b);
			if (tint->flags & 1) {
				moby->f23 = a;
			}
		} else {
			MB_EndColorFlash(moby, tint);
		}
		break;
	case 2:
		if (tint->frames < 0x28) {
			color = FastTweenColor(tint->saved_color, tint->color, wave(tint->frames, 20));
			a = (u32)color >> 24;
			b = (color >> 16) & 0xff;
			g = (color >> 8) & 0xff;
			r = color & 0xff;
			SetMobyAmbientLights(moby, r, g, b);
			if (tint->flags & 1) {
				moby->f23 = a;
			}
		} else {
			MB_EndColorFlash(moby, tint);
		}
		break;
	case 3:
		color = FastTweenColor(tint->saved_color, tint->color, wave(tint->frames, 60));
		a = (u32)color >> 24;
		b = (color >> 16) & 0xff;
		g = (color >> 8) & 0xff;
		r = color & 0xff;
		SetMobyAmbientLights(moby, r, g, b);
		if (tint->flags & 1) {
			moby->f23 = a;
		}
		break;
	case 4:
		if (tint->frames >= 0x28) {
			MB_EndColorFlash(moby, tint);
		} else {
			if (tint->frames % 6 < 3) {
				a = (u32)tint->saved_color >> 24;
				b = (tint->saved_color >> 16) & 0xff;
				g = (tint->saved_color >> 8) & 0xff;
				r = tint->saved_color & 0xff;
			} else {
				a = (u32)tint->color >> 24;
				b = (tint->color >> 16) & 0xff;
				g = (tint->color >> 8) & 0xff;
				r = tint->color & 0xff;
			}
			SetMobyAmbientLights(moby, r, g, b);
			if (tint->flags & 1) {
				moby->f23 = a;
			}
		}
		break;
	case 5:
		a = (u32)tint->color >> 24;
		b = (tint->color >> 16) & 0xff;
		g = (tint->color >> 8) & 0xff;
		r = tint->color & 0xff;
		SetMobyAmbientLights(moby, r, g, b);
		if (tint->flags & 1) {
			moby->f23 = a;
		}
		break;
	case 6:
		len = 30.0f;
		f = (f32)tint->frames / len;
		f = (f < 1.0f) ? f : 1.0f;
		f = (f > 0.0f) ? f : 0.0f;
		color = FastTweenColor(tint->color, tint->saved_color, f);
		a = (u32)color >> 24;
		b = (color >> 16) & 0xff;
		g = (color >> 8) & 0xff;
		r = color & 0xff;
		SetMobyAmbientLights(moby, r, g, b);
		if (tint->flags & 1) {
			moby->f23 = a;
		}
		if (f >= 1.0f) {
			MB_EndColorFlash(moby, tint);
		}
		break;
	}
	tint->frames++;
}
