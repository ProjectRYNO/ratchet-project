// GAME_EXTRA_FLAGS: -mvu0-use-vf0-vf6 -G16
// SPDX-License-Identifier: GPL-3.0-only
// License text in drawCamera.LICENSE
/*
 * Adapted on 2027-01-02 from OpenRAC rac4-decomp contributors.
 * https://github.com/OpenRAC/rac4-decomp/tree/edeadfc0501c3dcebb85f47b45071e6ea7ea41cd
 * src/game/effects/ribbon_draw.c
 * ProjectRYNO types, symbol bindings, vector helpers and boot section layout.
 */
#include "effectsCommonVector.h"

typedef struct fxCubicLineDrawLayer {
	/* 0x00 */ s32 blend;
	/* 0x04 */ s32 texture;
	/* 0x08 */ f32 uv_step;
	/* 0x0c */ f32 offset;
	/* 0x10 */ s32 period;
} fxCubicLineDrawLayer_t;

typedef struct fxCubicLineDrawRibbonStyle {
	/* 0x00 */ s32 steps;
	/* 0x04 */ fxCubicLineDrawLayer_t layers[2];
	/* 0x2c */ u8 pad2C[0x40 - 0x2c];
	/* 0x40 */ f32 width[2];
	/* 0x48 */ f32 ratio[2];
	/* 0x50 */ f32 fade[2];
} fxCubicLineDrawRibbonStyle_t;

typedef struct fxCubicLineDrawRibbonPoint {
	/* 0x00 */ s32 color[2];
	/* 0x08 */ u8 end;
	/* 0x09 */ u8 style;
	/* 0x0a */ u8 count;
	/* 0x0b */ u8 hidden;
	/* 0x0c */ s32 gap;
	/* 0x10 */ s128 position;
	/* 0x20 */ s128 handle;
	/* 0x30 */ s128 spin;
} fxCubicLineDrawRibbonPoint_t;

typedef struct fxCubicLineDrawPair {
	/* 0x00 */ f32 u0;
	/* 0x04 */ f32 v0;
	/* 0x08 */ f32 u1;
	/* 0x0c */ f32 v1;
} fxCubicLineDrawPair_t;

extern fxCubicLineDrawRibbonStyle_t D_003D03C8;
extern fxCubicLineDrawRibbonStyle_t D_003D0428;
typedef struct fxCubicLineDrawFXReg {
	/* 0x00 */ s128 *out;
	/* 0x04 */ s32 *colors;
	/* 0x08 */ fxCubicLineDrawPair_t *uv;
	/* 0x0c */ s128 *spots;
} fxCubicLineDrawFXReg_t;
extern fxCubicLineDrawFXReg_t FXReg;
extern s32 *D_221274;
extern fxCubicLineDrawPair_t *D_221278;
extern s128 Camera[];
s32 worldUpdateTime GAME_GP_DATA = 0;
fxCubicLineDrawRibbonStyle_t *D_21EC58[3] GAME_GP_DATA = {0};
extern s32 FXU_BuildCubicLineGeometry(s128 *, fxCubicLineDrawRibbonPoint_t *, s32, fxCubicLineDrawRibbonStyle_t *);
extern f32 MB_randRange(f32, f32);
extern s32 FastTweenColor(s32, s32, f32);
extern void SetBlendMode(void *, s32, s32, s32);
extern void SetTexture(void *, s32);
extern void DrawStrip(void *, s32, s32, s32);
extern void DrawStrip___dupe2(void *, s32, const void *, const void *, const void *, s32, s32);

/* Whether a blend mode fades by its colour (1) or by its alpha (0). */
static inline s32 fades_colour(s32 blend)
{
	switch (blend) {
	case 0:
	case 1:
	case 5:
	case 6:
	case 7:
	case 9:
		return 1;
	case 2:
	case 3:
	case 4:
	case 8:
	case 10:
		return 0;
	}
	return 0;
}

/* Where the picture of a layer starts: it scrolls with the clock. */
#define START_OF(u, step, period) \
	u = -7.0f; \
	if (step < 0.0f) { \
		u = 7.0f; \
	} \
	if (period < 0) { \
		u -= (f32)(worldUpdateTime % -period) / (f32)-period; \
	} else if (period > 0) { \
		u += (f32)(worldUpdateTime % period) / (f32)period; \
	}

/* The place of the picture at two points, then a step on; it turns round at 8. */
#define NEXT_PAIR(out, u, step) \
	out->u0 = u; \
	out->u1 = u; \
	u += step; \
	if (u <= -8.0f || u >= 8.0f) { \
		step = 0.0f - step; \
		u += step + step; \
	} \
	out->v0 = 0.0f; \
	out->v1 = 1.0f

/* Steps of a vector: a worker over addresses and a front over values. */
static inline void take_from(s128 *r, const s128 *a, const s128 *b)
{
	*r = vu0_sub_xyz(*a, *b);
}

static inline s128 less(s128 a, s128 b)
{
	s128 r;

	take_from(&r, &a, &b);
	return r;
}

static inline void add_to(s128 *r, const s128 *a, const s128 *b)
{
	*r = vu0_add_xyz(*a, *b);
}

static inline s128 plus(s128 a, s128 b)
{
	s128 r;

	add_to(&r, &a, &b);
	return r;
}

static inline void scale_to(s128 *r, const s128 *v, const s128 *s)
{
	*r = vu0_scale_xyz(*v, *s);
}

static inline s128 times(s128 v, s128 s)
{
	s128 r;

	scale_to(&r, &v, &s);
	return r;
}

/* The two edges of the ribbon beside a place. */
static inline void put_pair(s128 *out, const s128 *at, s128 side)
{
	out[0] = plus(*at, side);
	out[1] = less(*at, side);
}

/* The length of the way between two places. */
static inline f32 distance(s128 a, s128 b)
{
	s128 saved[2];
	s128 d = less(b, a);

	return vu0_read_x(vu0_sqrt(vu0_sum_lo_xyz(vu0_mul(d, d), vu0_ones()), saved));
}

/* A vector times a number. */
#define scaled(v, scale) times(v, vu0_load_x_spilled(scale))

/* A vector at another length. */
static inline s128 resized(s128 v, f32 length)
{
	s128 saved[2];

	return vu0_resize_in(v, length, saved);
}

/* A colour between its masked part and itself. */
static inline s32 faded(s32 color, s32 mask, f32 amount)
{
	return FastTweenColor(color & mask, color, amount);
}

/* Draws a ribbon through a row of points, in one or two layers. */
GAME_SECTION(CubicLine_Draw) void CubicLine_Draw(void *unused, fxCubicLineDrawRibbonPoint_t *points, s32 count, fxCubicLineDrawRibbonStyle_t *style, f32 fade_scale)
{
	s32 total;
	s128 *spots;
	f32 step, step2, u, u2;
	f32 fade, width;
	s32 mode, mode2;
	f32 ratio;
	s128 *out, *out2;
	s32 *colors, *colors2;
	fxCubicLineDrawPair_t *uv, *uv2;
	fxCubicLineDrawRibbonPoint_t *point;
	fxCubicLineDrawRibbonStyle_t *current;
	s128 along, view, side;

	if (points->hidden != 0) {
		return;
	}
	if (fade_scale < 0.01f) {
		return;
	}
	if (count == 0) {
		count = points->count;
	}
	spots = FXReg.spots;
	total = FXU_BuildCubicLineGeometry(spots, points, count, style);
	if (total < 2) {
		return;
	}
	if (total > 0x40) {
		return;
	}
	if (points->style != 0) {
		style = D_21EC58[points->style];
	}
	out = FXReg.out;
	colors = D_221274;
	out2 = out + 0x80;
	colors2 = colors + 0x80;
	uv = D_221278;
	uv2 = uv + 0x40;
	mode = fades_colour(style->layers[0].blend);
	mode2 = fades_colour(style->layers[1].blend);
	step = style->layers[0].uv_step;
	START_OF(u, step, style->layers[0].period);
	u += style->layers[0].offset;
	step2 = style->layers[1].uv_step;
	START_OF(u2, step2, style->layers[1].period);
	u2 += style->layers[1].offset;
	point = points;
	current = style;
	fade = MB_randRange(style->fade[0], style->fade[1]) * fade_scale;
	width = MB_randRange(style->width[0], style->width[1]);
	ratio = MB_randRange(style->ratio[0], style->ratio[1]);
	if (mode != 0) {
		if (point->end != 0) {
			colors[0] = point->color[0] & 0xff000000;
		} else {
			colors[0] = faded(point->color[0], 0xff000000, fade);
		}
	} else {
		if (point->end != 0) {
			colors[0] = point->color[0] & 0xffffff;
		} else {
			colors[0] = faded(point->color[0], 0xffffff, fade);
		}
	}
	colors[1] = colors[0];
	NEXT_PAIR(uv, u, step);
	{
		s128 v;

		take_from(&along, spots + 1, spots);
		view = vu0_sub_xyz(spots[0], Camera[0]);
		along = vu0_cross_xyz(along, view, along);
		v = along;
		v = resized(v, width);
		uv++;
		side = v;
		colors += 2;
		along = side;
		v = plus(*spots, along);
		out[0] = v;
		/* The header's own step here, not less(): with the worker and its front gcse counts four insns more and its table grows. */
		v = vu0_sub_xyz(*spots, along);
		out[1] = v;
	}
	out += 2;
	if (style->layers[1].texture != 0x7c) {
		if (mode2 != 0) {
			if (points->end != 0) {
				colors2[0] = points->color[1] & 0xff000000;
			} else {
				colors2[0] = faded(points->color[1], 0xff000000, fade);
			}
		} else {
			if (points->end != 0) {
				colors2[0] = points->color[1] & 0xffffff;
			} else {
				colors2[0] = faded(points->color[1], 0xffffff, fade);
			}
		}
		colors2[1] = colors2[0];
		NEXT_PAIR(uv2, u2, step2);
		along = scaled(side, ratio);
		uv2++;
		colors2 += 2;
		put_pair(out2, spots, along);
		out2 += 2;
	}
	{
	s32 i;
	s128 *at = spots + 1;

	for (i = 0; i < count - 1; i++) {
		s32 ends[2], ends2[2];
		s32 steps, first, stop, j;
		f32 part;
		s128 cross, v;

		if (point->style != 0) {
			fxCubicLineDrawRibbonStyle_t *next = D_21EC58[point->style];

			if (current != next) {
				current = next;
				fade = MB_randRange(current->fade[0], current->fade[1]) * fade_scale;
				width = MB_randRange(current->width[0], current->width[1]);
				ratio = MB_randRange(current->ratio[0], current->ratio[1]);
			}
		}
		if (mode != 0) {
			ends[0] = FastTweenColor(point[0].color[0] & 0xff000000, point[0].color[0], fade);
			ends[1] = FastTweenColor(point[1].color[0] & 0xff000000, point[1].color[0], fade);
		} else {
			ends[0] = FastTweenColor(point[0].color[0] & 0xffffff, point[0].color[0], fade);
			ends[1] = FastTweenColor(point[1].color[0] & 0xffffff, point[1].color[0], fade);
		}
		if (style->layers[1].texture != 0x7c) {
			if (mode2 != 0) {
				ends2[0] = FastTweenColor(point[0].color[1] & 0xff000000, point[0].color[1], fade);
				ends2[1] = FastTweenColor(point[1].color[1] & 0xff000000, point[1].color[1], fade);
			} else {
				ends2[0] = FastTweenColor(point[0].color[1] & 0xffffff, point[0].color[1], fade);
				ends2[1] = FastTweenColor(point[1].color[1] & 0xffffff, point[1].color[1], fade);
			}
		}
		if (current->steps < 0) {
			f32 gap = (f32)current->steps * -0.1f;

			steps = (s32)(distance(point[0].position, point[1].position) / gap);
			if (steps > 0x40) {
				steps = 0x40;
			}
			if (steps < 3) {
				steps = 3;
			}
		} else {
			steps = current->steps;
		}
		first = point[0].gap ? point[0].gap + 1 : 1;
		stop = point[1].gap ? steps - point[1].gap : steps;
		part = 1.0f / (f32)(stop - first);
		for (j = first; j < stop; j++) {
			s32 color = FastTweenColor(ends[0], ends[1], (f32)(j - first + 1) * part);

			colors[0] = color;
			colors[1] = color;
			NEXT_PAIR(uv, u, step);
			along = at[1];
			view = at[0];
			along = vu0_sub_xyz(along, at[-1]);
			view = vu0_sub_xyz(view, Camera[0]);
			along = vu0_cross_at_once(view, along);
			v = along;
			v = resized(v, width);
			colors += 2;
			cross = v;
			uv++;
			along = cross;
			v = plus(*at, along);
			out[0] = v;
			v = less(*at, along);
			out[1] = v;
			out += 2;
			if (style->layers[1].texture != 0x7c) {
				color = FastTweenColor(ends2[0], ends2[1], (f32)(j - first + 1) * part);
				colors2[0] = color;
				colors2[1] = color;
				NEXT_PAIR(uv2, u2, step2);
				along = scaled(cross, ratio);
				put_pair(out2, at, along);
				out2 += 2;
				colors2 += 2;
				uv2++;
			}
			at++;
		}
		if (point[1].end != 0) {
			if (mode != 0) {
				colors[-2] = point[1].color[0] & 0xff000000;
				colors[-1] = point[1].color[0] & 0xff000000;
			} else {
				colors[-2] = point[1].color[0] & 0xffffff;
				colors[-1] = point[1].color[0] & 0xffffff;
			}
			if (style->layers[1].texture != 0x7c) {
				if (mode2 != 0) {
					colors2[-2] = point[1].color[1] & 0xff000000;
					colors2[-1] = point[1].color[1] & 0xff000000;
				} else {
					colors2[-2] = point[1].color[1] & 0xffffff;
					colors2[-1] = point[1].color[1] & 0xffffff;
				}
			}
		}
		point++;
	}
	}
	SetBlendMode(&FXReg, style->layers[0].blend, 1, 1);
	SetTexture(&FXReg, style->layers[0].texture);
	DrawStrip(&FXReg, total * 2, 1, 1);
	if (style->layers[1].texture != 0x7c) {
		SetBlendMode(&FXReg, style->layers[1].blend, 1, 1);
		SetTexture(&FXReg, style->layers[1].texture);
		DrawStrip___dupe2(&FXReg, total * 2, FXReg.out + 0x80, D_221274 + 0x80, D_221278 + 0x40, 1, 1);
	}
}
