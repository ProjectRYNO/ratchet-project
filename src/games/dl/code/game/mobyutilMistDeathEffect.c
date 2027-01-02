// GAME_EXTRA_FLAGS: -mvu0-use-vf0-vf3
// SPDX-License-Identifier: GPL-3.0-only
// License text in drawCamera.LICENSE
/*
 * Adapted on 2027-01-02 from OpenRAC rac4-decomp contributors.
 * https://github.com/OpenRAC/rac4-decomp/tree/edeadfc0501c3dcebb85f47b45071e6ea7ea41cd
 * src/game/particles/moby_spray_particles.c
 * ProjectRYNO types, symbol bindings, vector helpers and boot section layout.
 */
#include "mobyutilVector.h"

GAME_SAVE_GPR128_PRIMER(mobyutilMB_MistDeathEffectPrimer);

typedef struct mistLanes {
	/* 0x00 */ f32 x;
	/* 0x04 */ f32 y;
	/* 0x08 */ f32 z;
	/* 0x0c */ f32 w;
} mistLanes_t;

typedef union mobyMistDeathEffectPoint {
	/* 0x00 */ s128 quad;
	/* 0x00 */ mistLanes_t f;
} mobyMistDeathEffectPoint_t;

typedef struct mobyMistDeathEffectVolume {
	/* 0x00 */ mobyMistDeathEffectPoint_t a;
	/* 0x10 */ s128 b;
} mobyMistDeathEffectVolume_t;

extern s32 GetMobyShadowVolumes(void *, void *);
extern f32 MB_randRange(f32, f32);
extern f32 MB_randRot(void);
extern s32 MB_randRangeInt(s32, s32);
extern s32 MB_rand(s32);
extern s128 GetVectorSphere(void *, f32, f32, f32);
extern void MB_randSphere(s128 *, f32, f32);
extern s32 MB_randPrimPoints(void *, s32, void *, void *, f32);
extern u8 *SpawnPart_097(s128 *, s128 *, s32, s32, s32, s32, s32, s32, f32, f32, f32);
extern s32 D_222010;
extern u8 *PartClassTexs[];

/* A vector with 1 in w. */
static inline s128 with_w_one(s128 v)
{
	return vu0_set_w(v, vu0_unit_r());
}

/* Puts 1 into w of a vector. */
static inline void set_w_one(s128 *v)
{
	*v = vu0_set_w(*v, vu0_unit_r());
}

static inline s128 add_velocity(s128 velocity, const s128 *drift)
{
	return vu0_add_xyz(velocity, *drift);
}

static inline s128 spray_velocity(f32 speed)
{
	f32 r1 = MB_randRot();
	f32 r2 = MB_randRot();

	return GetVectorSphere(&D_222010, speed, r1, r2);
}

void MB_MistDeathEffect(void *moby, s128 drift, void *mask, s32 colour, s32 min_life, s32 max_life, s32 list, f32 strength,
				   s32 slot, s32 type) GAME_SAVE_GPR128;

/* Sprays textured particles from a moby's volumes, or from random points inside it when it has none. */
GAME_SECTION(MB_MistDeathEffect) void MB_MistDeathEffect(void *moby, s128 drift, void *mask, s32 colour, s32 min_life, s32 max_life, s32 list, f32 strength,
				   s32 slot, s32 type)
{
	s128 points[8];
	s128 a;
	s128 b;
	s128 c;
	s128 c2;
	s128 d;
	s128 a2;
	mobyMistDeathEffectVolume_t *volume;
	s32 count;
	s32 n;
	s32 i, k;
	f32 r1, r2;
	u8 *particle;

	count = GetMobyShadowVolumes(moby, 0);
	if (count) {
		volume = (mobyMistDeathEffectVolume_t *)0x70000000;
		for (n = 0; n < count; n++, volume++) {
			if (vec_w(volume->b) == 0.0f) {
				a = volume->a.quad;
				set_w_one(&a);
				MB_randSphere(&b, 0.0f, vu0_load_f(&volume->a.f.w));
				a = vu0_add_xyz(a, b);
				r1 = MB_randRot();
				r2 = MB_randRot();
				{
					s128 tmp = GetVectorSphere(&D_222010, strength * 0.016666668f, r1, r2);

					c = tmp;
				}
				c = add_velocity(c, &drift);
				c = vu0_add_z_lit(c, 0.0033333336f);
				particle = SpawnPart_097(&a, &c, MB_randRangeInt(min_life, max_life), colour, 1, 0x2f, 0, 1, 84000.0f, 168000.0f, 0.0f);
				if (particle) {
					particle[3] = type ? type : (MB_rand(2) ? 0x48 : 0x44);
					particle[2] = PartClassTexs[list][slot];
				}
			} else {
				s128 q = with_w_one(volume->b);
				s128 p = volume->a.quad;
				f32 t = MB_randRange(0.0f, 1.0f);
				f32 r, x, y, z;

				c2 = vu0_lerp_xyz(with_w_one(p), q, vu0_float_x(t));
				r = vu0_load_f(&volume->a.f.w) * 0.4f;
				x = MB_randRange(-r, r);
				y = MB_randRange(-r, r);
				z = MB_randRange(-r, r);
				c2 = vu0_add_xyz(c2, vu0_join(vu0_quad_floats(x, y), vu0_z_and_zero(z)));
				r1 = MB_randRot();
				r2 = MB_randRot();
				{
					s128 tmp = GetVectorSphere(&D_222010, strength * 0.016666668f, r1, r2);

					d = tmp;
				}
				d = add_velocity(d, &drift);
				d = vu0_add_z_lit(d, 0.0033333336f);
				particle = SpawnPart_097(&c2, &d, MB_randRangeInt(min_life, max_life), colour, 1, 0x2f, 0, 1, 63000.00390625f, 126000.0078125f, 0.0f);
				if (particle) {
					particle[3] = type ? type : (MB_rand(3) ? 0x48 : 0x44);
					particle[2] = PartClassTexs[list][slot];
				}
			}
		}
	} else {
		for (k = 7; k != -1; k--) {
		}
		count = MB_randPrimPoints(moby, 8, points, mask, 6.0f);
		if (count) {
			for (i = 0; i < count; i++) {
				a2 = spray_velocity(0.030000001f);
				a2 = add_velocity(a2, &drift);
				a2 = vu0_add_z_lit(a2, 0.0066666672f);
				particle = SpawnPart_097(&points[i], &a2, MB_randRangeInt(12, 18), colour, 1, 0x2f, 0, 1, 84000.0f, 168000.0f, 0.0f);
				if (particle) {
					particle[3] = type ? type : (MB_rand(2) ? 0x48 : 0x44);
					particle[2] = PartClassTexs[list][slot];
				}
			}
		}
	}
}
