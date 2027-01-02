// GAME_EXTRA_FLAGS: -mvu0-use-vf0-vf6 -ffast-math
// SPDX-License-Identifier: GPL-3.0-only
// License text in drawCamera.LICENSE
/*
 * Adapted on 2027-01-02 from OpenRAC rac4-decomp contributors.
 * https://github.com/OpenRAC/rac4-decomp/tree/edeadfc0501c3dcebb85f47b45071e6ea7ea41cd
 * src/game/effects/draw_sphere.c
 * ProjectRYNO types, symbol bindings, vector helpers and boot section layout.
 */
#include "effectsCommonVector.h"
static inline f32 fastMin(f32 a, f32 b)
{
	f32 value;
	__asm__("min.s %0, %1, %2" : "=f"(value) : "f"(a), "f"(b));
	return value;
}

typedef struct fxDrawShellEdgeFadedUv {
	/* 0x00 */ f32 u;
	/* 0x04 */ f32 v;
} fxDrawShellEdgeFadedUv_t;

extern s128 *FXReg;
typedef struct fxDrawShellEdgeFadedD_221274 {
	/* 0x00 */ s32 *colors;
	/* 0x04 */ fxDrawShellEdgeFadedUv_t *uvs;
} fxDrawShellEdgeFadedD_221274_t;
extern fxDrawShellEdgeFadedD_221274_t D_221274;
extern s128 Camera;
extern void SetBlendMode(void *, s32, s32, s32);
extern void SetTexture(void *, s32);
extern void DrawStrip(void *, s32, s32, s32);
extern s32 FastTweenColor(s32, s32, f32);
extern void MatAdjoint(s128 *, const s128 *);
extern void SetRotZ(s128 *, f32);

/* A vector turned by three rows. */
static inline s128 turned_by(s128 v, const s128 *m, s32 *acc)
{
	return vu0_turn_acc(v, m, *acc);
}

/* A point turned and moved by a matrix of four rows. */
static inline s128 placed(s128 v, const s128 *m, s32 *acc)
{
	s128 r[1];

	r[0] = vu0_turn4_row(v, m[0], m[1], m[2], m[3], *acc);
	return r[0];
}

/* The dot product of x, y and z. */
static inline f32 dot(s128 a, s128 b)
{
	s128 saved[1];
	s32 acc;
	s128 sum = vu0_sum_acc(vu0_mul(a, b), vu0_ones(), acc);

	saved[0] = sum;
	return vu0_read_x(sum);
}

/* A vector made one long. */
static inline s128 unit(s128 v)
{
	s128 r;
	s128 *p = &r;

	r = v;
	vu0_normalize(p);
	return r;
}

/* The same, in the vector's own slot. */
static inline s128 unit2(s128 v)
{
	vu0_normalize(&v);
	return v;
}

/* How much of the colour a point has whose normal and line of sight are given. */
static inline f32 facing(s128 normal, s128 sight, f32 start, f32 slope)
{
	return (fastAbs(dot(normal, sight)) - start) * slope;
}

/* v with x and z set to a point of the unit circle and y to 0. */
static inline s128 on_circle(s128 v, f32 angle)
{
	f32 pair[2];
	f32 x, z;
	s32 vf15;
	s128 lanes;

	lanes = vu0_call_c60(angle, vf15);
	pair[0] = vec_x(lanes);
	pair[1] = vec_x(__builtin_prot3w(lanes));
	x = pair[0];
	z = pair[1];
	return vu0_set_xyz(v, vu0_join(vu0_pair_mixed(x, 0.0f), vu0_pair_mixed(z, 0.0f)));
}

/* Stores a point turned and moved by a matrix of four rows. */
static inline void place_at(s128 *to, s128 v, const s128 *m, s32 *acc)
{
	s128 r[1];

	r[0] = vu0_turn4_row(v, m[0], m[1], m[2], m[3], *acc);
	*to = r[0];
}

/* Stores a point. */
static inline void keep(s128 *to, s128 v)
{
	const s128 *from = &v;

	*to = *from;
}

/* Draws a sphere, or a cap of one, under a matrix as strips from the pole down, up to ten rings. The colour depends on how
 * squarely a point faces the camera; a negative count draws the rings without the fade from ring to ring. */
GAME_SECTION(DrawShellEdgeFaded) void DrawShellEdgeFaded(void *context, s128 *matrix, s32 texture, f32 scroll, s32 color, s32 rings, s32 blend_mode, f32 facing_start, f32 facing_slope)
{
	s128 turned[3];
	s128 spin[3];
	s128 pos;
	s128 place;
	s128 normal;
	s128 sight;
	f32 step;
	f32 fade;
	f32 fade_step;
	f32 angle;
	s32 faded;
	s32 i;
	s32 acc;
	f32 amount;
	s32 vertex_count;
	s32 left;
	s32 whole;
	s32 tint;
	f32 one;
	f32 turn;
	s128 level;

	vertex_count = 22;
	MatAdjoint(turned, matrix);
	vu0_transpose3(turned, turned);
	step = 0.31415927f;
	SetTexture(&FXReg, texture);
	SetBlendMode(&FXReg, blend_mode, 1, 1);
	switch (blend_mode) {
	case 0:
	case 1:
	case 5:
	case 9:
		faded = color & ~0xffffff;
		break;
	default:
		faded = color & 0xffffff;
		break;
	}
	whole = (s32)scroll;
	scroll = scroll - (f32)whole + 7.0f;

	pos = vu0_pack(vu0_pair_const(0, 0), vu0_pair_const(0x3f800000, 0x3f800000));
	{
		s32 shade;

		place = vu0_to_quad(placed(pos, matrix, &acc));
		normal = turned_by(pos, turned, &acc);
		level = unit(normal);
		sight = vu0_sub_xyz(vu0_from_quad(place), Camera);
		sight = unit(sight);
		amount = facing(level, sight, facing_start, facing_slope);
		amount = fastMin(amount, 1.0f);
		amount = amount < 0.0f ? 0.0f : amount;
		shade = FastTweenColor(faded, color, amount);
		for (i = 0; i < vertex_count; i++) {
			D_221274.uvs[i].u = (f32)((i / 2) & 1);
			if ((i ^ 1) & 1) {
				keep(&FXReg[i], place);
				D_221274.colors[i] = shade;
				D_221274.uvs[i].v = scroll;
			}
		}
	}
	SetRotZ(spin, 0.62831855f);
	if (rings < 0) {
		fade_step = 0.0f;
		rings = -rings;
	} else {
		fade_step = 1.0f / (f32)rings;
	}
	fade = 0.0f;
	if (rings > 10) {
		rings = 10;
	}
	i = rings;
	angle = fade;
	while (i != 0) {
		{
			left = i - 1;
			angle += step;
			fade += fade_step;
			pos = on_circle(pos, angle);
			tint = FastTweenColor(color, faded, fade);
			scroll -= 1.0f;
			for (i = 1; i < vertex_count; i += 2) {
				place_at(&FXReg[i], pos, matrix, &acc);
				one = 1.0f;
				normal = turned_by(pos, turned, &acc);
				normal = unit2(normal);
				sight = vu0_sub_xyz(FXReg[i], Camera);
				sight = unit2(sight);
				turn = fastAbs(dot(normal, sight));
				amount = (turn - facing_start) * facing_slope;
				amount = amount > one ? one : amount;
				amount = amount < 0.0f ? 0.0f : amount;
				D_221274.colors[i] = FastTweenColor(faded, tint, amount);
				D_221274.uvs[i].v = scroll;
				pos = vu0_turn_self(pos, spin);
			}
			DrawStrip(&FXReg, vertex_count, 1, 1);
			i = left;
		}
		if (i == 0) {
			break;
		}
		{
			left = i - 1;
			angle += step;
			fade += fade_step;
			pos = on_circle(pos, angle);
			tint = FastTweenColor(color, faded, fade);
			scroll -= 1.0f;
			for (i = 0; i < vertex_count; i += 2) {
				place_at(&FXReg[i], pos, matrix, &acc);
				one = 1.0f;
				normal = turned_by(pos, turned, &acc);
				normal = unit2(normal);
				sight = vu0_sub_xyz(FXReg[i], Camera);
				sight = unit2(sight);
				turn = fastAbs(dot(normal, sight));
				amount = (turn - facing_start) * facing_slope;
				amount = amount > one ? one : amount;
				amount = amount < 0.0f ? 0.0f : amount;
				D_221274.colors[i] = FastTweenColor(faded, tint, amount);
				D_221274.uvs[i].v = scroll;
				pos = vu0_turn_self(pos, spin);
			}
			DrawStrip(&FXReg, vertex_count, 1, 1);
			i = left;
		}
	}
}
