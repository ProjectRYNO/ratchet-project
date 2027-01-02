// GAME_EXTRA_FLAGS: -mvu0-use-vf0-vf2
// SPDX-License-Identifier: GPL-3.0-only
/*
 * Adapted on 2027-01-02 from OpenRAC rac4-decomp contributors.
 * https://github.com/OpenRAC/rac4-decomp/tree/edeadfc0501c3dcebb85f47b45071e6ea7ea41cd
 * src/game/effects/moby_flame_lights_and_sparks.c
 * ProjectRYNO types, symbol bindings, vector helpers and boot section layout. See drawCamera.LICENSE.
 */
#include "moveVector.h"

typedef struct motionLight {
	/* 0x00 */ s32 f0;
	/* 0x04 */ s32 flags;
	/* 0x08 */ u8 pad8[0x24 - 8];
	/* 0x24 */ f32 speed;
	/* 0x28 */ u8 pad28[0x78 - 0x28];
	/* 0x78 */ f32 size;
	/* 0x7c */ u8 pad7C[0xbc - 0x7c];
	/* 0xbc */ f32 reach;
	/* 0xc0 */ u8 padC0[0xf8 - 0xc0];
	/* 0xf8 */ f32 fF8;
	/* 0xfc */ s32 kind;
	/* 0x100 */ u8 pad100[0x120 - 0x100];
	/* 0x120 */ s128 push;
	/* 0x130 */ u8 pad130[0x170 - 0x130];
	/* 0x170 */ s128 place;
} motionLight_t;

extern s32 worldUpdateTime;
extern s32 Level;

extern u8 *SpawnMoby_775_V2(s128 *, s128 *, u32, f32, f32);
extern s32 MB_randRangeInt(s32, s32);
extern f32 MB_randRange(f32, f32);
extern f32 MB_randRot(void);
extern s128 MB_RandomizeVectorRange(f32, f32);
extern void SpawnPart_002(s128 *, s128 *, s128 *, u32, u32, s32, s32, s32, s32);
extern u8 *SpawnPart_045(s128 *, s32, s32, f32, f32);

/* The length of a vector's first two lanes. */
static inline f32 length_xy(s128 v)
{
	s128 saved[2];

	return vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_mul(v, v)), saved));
}

/* Puts four floats into a vector in memory. */
static inline void put_lanes(s128 *out, f32 x, f32 y, f32 z, f32 w)
{
	*out = vu0_join(vu0_quad_floats(x, y), vu0_quad_floats(z, w));
}

/* Adds to the z lane of a vector in memory. */
static inline void raise(s128 *p, s128 by)
{
	*p = vu0_add_z(*p, by);
}

/* A vector times a factor. */
static inline void put_scaled(s128 *out, const s128 *v, s128 factor)
{
	*out = vu0_scale_xyz(*v, factor);
}

/* Sets the w lane of a vector in memory. */
static inline void set_w(s128 *v, s128 w)
{
	*v = vu0_set_w(*v, w);
}

/* Adds to the x lane of a vector in memory. */
static inline void move_x(s128 *p, f32 by)
{
	*p = vu0_add_x(*p, vu0_float_x(by));
}

/* Adds to the y lane of a vector in memory. */
static inline void move_y(s128 *p, f32 by)
{
	*p = vu0_add_y(*p, vu0_float_x(by));
}

/* Lights and sparks of a flame: a glow, a row of flares along its reach, and as many sparks thrown out of it as it is
   strong. */
GAME_SECTION(MVE_SpawnWaterSplash) void MVE_SpawnWaterSplash(s32 seed, motionLight_t *light)
{
	s128 at;
	s128 lift = vu0_const_x(0x3d23d70a);
	s32 color = Level == 4 ? 0x18204030 : 0x18808080;
	s32 count = 0;
	s32 i;

	at = light->place;
	raise(&at, lift);
	if ((worldUpdateTime & 0xf) == ((seed >> 8) & 0xf)) {
		MB_RandomizeVectorRange(-light->size * 0.5f, light->size * 0.5f);
		SpawnPart_045(&at, 0, color, light->size * MB_randRange(0.4f, 0.6f), 5250.0f);
	}
	if (fastAbs(vu0_lane_z(light->push)) > 0.016666668f) {
		if (!(light->flags & 0x80000)) {
			f32 reach = light->size * 40.0f * fastAbs(vu0_lane_z(light->push));

			if (light->kind == 14) {
				reach *= 0.5f;
			}
			while (reach > light->size) {
				s128 none[1];
				u32 flame = Level == 4 ? 0x80204030 : 0x80462828;

				none[0] = 0;
				SpawnMoby_775_V2(&at, none, flame, light->size, reach);
				reach -= 2.0f;
				SpawnPart_045(&at, 0, color, light->size, (reach - light->size) * 210000.0f * 0.0333333f);
				count += (s32)(fastAbs(vu0_lane_z(light->push)) * 30.0f * light->size);
			}
		}
		SpawnPart_045(&at, 0, color, light->size, MB_randRange(10500.0f, 21000.0f));
		count += (s32)(fastAbs(vu0_lane_z(light->push)) * 30.0f * light->size);
	}
	if (length_xy(light->push) > 0.016666668f) {
		if ((worldUpdateTime & 1) == ((seed >> 8) & 1)) {
			MB_RandomizeVectorRange(-light->size * 0.5f, light->size * 0.5f);
			SpawnPart_045(&at, 0, color, light->size, 10500.0f);
		}
		count += (s32)(light->fF8 * 4.0f * light->size);
	}
	for (i = 0; i < count; i++) {
		s32 vf15, acc;
		f32 pair[2];
		s128 lanes, velocity, change;
		s128 from;
		f32 angle, radius, rise, x, y, a, b;
		s32 life, fade;
		u32 start, end;
		/* Retail reads the light type into v1 after computing the velocity. */
		register s32 kind __asm__("$3");

		angle = MB_randRot();
		radius = MB_randRange(0.0f, light->reach * 0.5f + 0.033333335f);
		lanes = vu0_c60_acc(angle, vf15, acc);
		pair[0] = vec_x(lanes);
		pair[1] = vec_x(__builtin_prot3w(lanes));
		a = pair[0];
		b = pair[1];
		x = b * radius;
		y = a * radius;
		rise = MB_randRange(0.0f, fastAbs(vu0_lane_z(light->push)) * 0.8f) + 0.033333335f;
		put_lanes(&velocity, x, y, rise, MB_randRange(0.1f, 0.3f));
		from = at;
		move_x(&from, MB_randRange(0.0f, b * light->size * 0.5f));
		move_y(&from, MB_randRange(0.0f, a * light->size * 0.5f));
		life = MB_randRangeInt(40, 80);
		fade = MB_randRangeInt(10, 30);
		put_scaled(&change, &velocity, vu0_lit_x_apart(0.25f));
		raise(&change, vu0_float_x(-(light->speed * 0.00027777778f) * (life + 1)));
		set_w(&change, vu0_w_bits_apart(vu0_word(vu0_lane_w_from(&velocity))));
		kind = *(volatile s32 *)&light->kind;
		start = kind == 14 ? 0x80688040 : 0x80806060;
		end = kind == 14 ? 0x80688040 : 0x60808080;
		if (Level == 4) {
			end = start = 0x80204030;
		}
		SpawnPart_002(&from, &velocity, &change, start, end, 1, life, fade, 35);
	}
}
