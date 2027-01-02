// GAME_EXTRA_FLAGS: -mvu0-use-vf0-vf5 -G16 -fno-gcse
// SPDX-License-Identifier: GPL-3.0-only
// License text in ../drawCamera.LICENSE
/*
 * Adapted on 2027-01-02 from OpenRAC rac4-decomp contributors.
 * https://github.com/OpenRAC/rac4-decomp/tree/edeadfc0501c3dcebb85f47b45071e6ea7ea41cd
 * src/game/effects/homing_device_emit_shot_sparks.c
 * ProjectRYNO types, symbol bindings, vector helpers and boot section layout.
 */
#include "updateVector.h"

typedef struct {
	/* 0x00 */ u8 pad0[4];
	/* 0x04 */ void *f4;
} Ride;

typedef struct {
	/* 0x00 */ u8 pad0[0x270];
	/* 0x270 */ s128 down;
	/* 0x280 */ u8 pad280[0x25cc - 0x280];
	/* 0x25cc */ s32 state;
	/* 0x25d0 */ u8 pad25D0[0x2f28 - 0x25d0];
	/* 0x2f28 */ Ride *net_player;
} Hero;

typedef struct {
	/* 0x00 */ u8 f;
} Flag;

typedef struct {
	/* 0x00 */ s128 velocity;
	/* 0x10 */ u8 pad10[4];
	/* 0x14 */ s16 age_frames;
	/* 0x16 */ u8 owner_index;
} HomingShotVars;

typedef struct {
	/* 0x00 */ u8 pad0[0x10];
	/* 0x10 */ s128 position;
	/* 0x20 */ u8 pad20[0xac - 0x20];
	/* 0xac */ HomingShotVars *pvars;
} Moby;

typedef struct {
	/* 0x00 */ u8 pad0[2];
	/* 0x02 */ u8 texture;
	/* 0x03 */ u8 blend_mode;
	/* 0x04 */ u8 pad4[0x20 - 4];
	/* 0x20 */ s128 f20;
} Particle;

typedef struct {
	/* 0x00 */ u8 pad0[0x5c];
	/* 0x5c */ u8 *f5C;
	/* 0x60 */ u8 pad60[0xd4 - 0x60];
	/* 0xd4 */ u8 *fD4;
} ParticleTextureLists;

extern ParticleTextureLists PartClassTexs;

extern Hero *GB_GetHeroFromPlayerIndex(s32);
extern Hero *GB_GetLocalHeroFromSlot(s32);
extern s32 rand(void);
extern f32 MB_randRange2(f32, f32);
extern f32 MB_randRange(f32, f32);
extern s32 MB_randRangeInt(s32, s32);
extern s32 MB_rand(s32);
extern s128 MB_RandomizeVector(f32);
extern Particle *SpawnPart_044(s128 *, s128 *, s32, s32, s32, s32, f32, f32, f32, f32, f32);
extern Particle *SpawnPart_015(s128 *, s128 *, s32, s32, s32, s32, s32, s32, f32, s32);

/* The length of v. */
static inline f32 length_of(s128 v)
{
	s128 saved[2];
	s32 acc;

	return vu0_read_x(vu0_sqrt(vu0_sum_acc(vu0_square(v), vu0_ones(), acc), saved));
}

/* Whether a pointer is set. */
static inline s32 is_set(void *p)
{
	return p != 0;
}

/* Whether the hero rides something. */
static inline s32 is_riding(Hero *hero)
{
	Flag r;

	r.f = 0;
	if (hero != 0 && hero->state != 0x9b && hero->net_player != 0) {
		r.f = is_set(hero->net_player->f4);
	}
	return r.f;
}

/* Adds to a vector's height. */
static inline void raise(s128 *v, s128 amount)
{
	*v = vu0_add_z(*v, amount);
}

/* How a particle of this strength is blended. */
static inline u8 look_of(s32 alpha)
{
	if (alpha == 0x40) {
		return 0x48;
	}
	return 0x44;
}

/* v with a length; a zero vector stays zero. */
static inline s128 resized(s128 v, f32 length)
{
	s128 saved[2];
	s32 acc, q;
	s128 sum = vu0_sum_acc(vu0_mul(v, v), vu0_ones(), acc);
	s128 r = v;
	s128 out;

	saved[0] = sum;
	if (vu0_resize_test(length, sum, q)) {
		vu0_resize_product(out, r, q);
	} else {
		out = vu0_clear_xyz(v);
	}
	return out;
}

/* Emits the sparks of a flying shot: embers every 0.1 units between its old place and its new one and, for its first second,
 * now and then a puff of fire. */
GAME_SECTION(M4265_DrawParticleTrail) void M4265_DrawParticleTrail(Moby *moby, s128 current_pos, s128 previous_pos)
{
	HomingShotVars *vars = moby->pvars;
	s128 from, to, place, step;
	Hero *hero;
	f32 travelled;
	s32 steps, i;
	Particle *particle;

	to = current_pos;
	from = previous_pos;
	hero = GB_GetHeroFromPlayerIndex(vars->owner_index);
	if (!is_riding(hero)) {
		hero = GB_GetLocalHeroFromSlot(0);
	}
	travelled = length_of(vars->velocity);
	steps = travelled / 0.1f;
	place = from;
	step = resized(vu0_sub_xyz(to, from), travelled / steps);
	for (i = 0; i < steps; i++) {
		s128 drift;
		Particle *spark;
		f32 speed;
		s32 spin, life, alpha, colour;

		spin = MB_randRange2(1.0f, 3.0f);
		speed = MB_randRange(0.1f, 0.2f) * 0.016666668f;
		drift = vu0_scale_xyz(hero->down, vu0_float_x(-speed));
		life = MB_randRangeInt(3, 6);
		if (rand() & 2) {
			alpha = 0x40;
			colour = 0xff7f40;
		} else {
			alpha = 0x60;
			colour = 0xff4040;
		}
		spark = SpawnPart_044(&place, &drift, life, alpha, colour, spin, 63000.004f, 10000.0f, 1.0f, 0.0f, 0.0f);
		place = vu0_add_xyz(place, step);
		if (spark != 0) {
			spark->texture = PartClassTexs.f5C[0];
			spark->blend_mode = look_of(alpha);
		}
	}
	if (vars->age_frames < 60) {
		if (MB_rand(2)) {
			s128 velocity, jitter;
			s32 colour;

			velocity = vu0_scale_xyz(vars->velocity, vu0_const_x(0xbd088889));
			jitter = MB_RandomizeVector(0.10000001f);
			velocity = vu0_add_xyz(velocity, jitter);
			raise(&velocity, vu0_const_x(0x3d4cccce));
			colour = 0x7f80dfff;
			if (MB_rand(2)) {
				colour = 0x7f407fff;
			}
			particle = SpawnPart_015(&moby->position, &velocity, colour, 0xff, MB_randRangeInt(10, 20), 0, -1, -1, 94500.0f, 0);
			if (particle != 0) {
				particle->f20 = vu0_set_w(particle->f20, vu0_w_bits(0x3ada740e));
				particle->texture = PartClassTexs.fD4[0];
			}
		}
	}
}
