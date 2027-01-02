// GAME_EXTRA_FLAGS: -mvu0-use-vf0-vf5
// SPDX-License-Identifier: GPL-3.0-only
// License text in ../drawCamera.LICENSE
/*
 * Adapted on 2027-01-02 from OpenRAC rac4-decomp contributors.
 * https://github.com/OpenRAC/rac4-decomp/tree/edeadfc0501c3dcebb85f47b45071e6ea7ea41cd
 * src/game/effects/effect_ricochet_spawn.c
 * ProjectRYNO types, symbol bindings, vector helpers and boot section layout.
 */
#include "updateVector.h"

typedef struct {
	/* 0x00 */ u8 pad0[0x2ef0];
	/* 0x2ef0 */ void *moby;
} Hero;

typedef struct {
	/* 0x00 */ s128 direction;
	/* 0x10 */ s128 velocity;
	/* 0x20 */ u8 pad20[4];
	/* 0x24 */ s32 f24;
	/* 0x28 */ s32 f28;
	/* 0x2c */ Hero *hero;
	/* 0x30 */ f32 f30;
} RicochetVars;

typedef struct {
	/* 0x00 */ u8 pad0[0x10];
	/* 0x10 */ s128 position;
	/* 0x20 */ u8 pad20[0x10];
	/* 0x30 */ u8 f30;
	/* 0x31 */ u8 f31;
	/* 0x32 */ s16 f32;
	/* 0x34 */ u16 mode_flags;
	/* 0x36 */ u8 pad36[0x76];
	/* 0xac */ RicochetVars *vars;
	/* 0xb0 */ u8 padB0[8];
	/* 0xb8 */ void *parent;
} Moby;

extern Moby *CreateMoby(s32, s32);
extern void MB_setState(Moby *, s32, s32);
u8 M8374_BlobInitialized GAME_GP_DATA = 0;
extern s32 blobTable0[] __asm__("misc_text_buffer+0x240");
extern s32 blobTable1[] __asm__("misc_text_buffer+0x2a8");

/* A vector scaled to length 1; a zero vector stays zero. */
static inline s128 unit_of(s128 v)
{
	s128 r = v;

	vu0_normalize(&r);
	return r;
}

/* The scalar product of two vectors, in the x lane. */
static inline s128 dot_x(s128 a, s128 b)
{
	s128 saved[1];
	s128 sum = vu0_sum_lo_xyz(vu0_mul(a, b), vu0_ones());

	saved[0] = sum;
	return sum;
}

/* The length of a vector. */
static inline f32 length_of(s128 v)
{
	s128 saved[2];
	s128 root = vu0_sqrt_slot_x(vu0_sum_lo_xyz(vu0_square(v), vu0_ones()), saved);

	saved[1] = root;
	return vu0_read_x(root);
}

/* A velocity mirrored at a surface. */
static inline s128 mirrored(const s128 *velocity, s128 normal, s128 along)
{
	return vu0_add_xyz(vu0_scale_xyz(vu0_scale_xyz(normal, along), vu0_const_x(0xc0000000)), *velocity);
}

/* Spawns an object of class 0x20b6 that bounces off a surface: its velocity is the given one mirrored at the
   normal, at most a sixth of a unit long. Clears the two tables of the effect the first time. */
GAME_SECTION(SpawnMoby_8374) Moby *SpawnMoby_8374(s128 position, s128 velocity, s128 normal, Hero *hero, s32 a, f32 c, s32 b)
{
	Moby *moby = CreateMoby(0x20b6, 0x40);
	RicochetVars *vars;
	s128 along;
	s32 i;

	if (moby == 0) {
		return 0;
	}
	moby->parent = hero->moby;
	moby->f30 = 0xff;
	moby->f32 = 0xff;
	moby->mode_flags |= 1;
	moby->f31 = 0;
	vars = moby->vars;
	MB_setState(moby, 0, -1);
	moby->position = position;
	vars->f24 = a;
	vars->f28 = b;
	vars->direction = unit_of(normal);
	along = dot_x(velocity, vars->direction);
	vars->f30 = c;
	vars->hero = hero;
	vars->velocity = mirrored(&velocity, vars->direction, along);
	if (length_of(vars->velocity) > 0.16666667f) {
		vars->velocity = vu0_resize_at(&vars->velocity, 0.16666667f);
	}
	if (M8374_BlobInitialized == 0) {
		M8374_BlobInitialized = 1;
		for (i = 0; i < 25; i++) {
			blobTable0[i] = 0;
			blobTable1[i] = 0;
		}
	}
	return moby;
}
