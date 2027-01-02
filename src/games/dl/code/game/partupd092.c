// GAME_EXTRA_FLAGS: -mvu0-use-vf0-vf5
// SPDX-License-Identifier: GPL-3.0-only
// License text in drawCamera.LICENSE
/*
 * Adapted on 2027-01-02 from OpenRAC rac4-decomp contributors.
 * https://github.com/OpenRAC/rac4-decomp/tree/edeadfc0501c3dcebb85f47b45071e6ea7ea41cd
 * src/game/particles/particle_spawn_shrinking_spark.c
 * ProjectRYNO types, symbol bindings, vector helpers and boot section layout.
 */
#include "partupdVector.h"
GAME_SAVE_GPR128_PRIMER(partupdPrimer092);

typedef struct part092Motion {
	/* 0x00 */ f32 start_size;
	/* 0x04 */ f32 end_size;
	/* 0x08 */ s16 total_life;
	/* 0x0a */ u8 fA;
	/* 0x0b */ u8 alpha;
	/* 0x0c */ f32 velocity[3];
	/* 0x18 */ s32 f18;
	/* 0x1c */ s16 f1C;
	/* 0x1e */ s16 f1E;
} part092Motion_t;

typedef struct part092Particle {
	/* 0x00 */ u8 type;
	/* 0x01 */ u8 flags;
	/* 0x02 */ u8 texture;
	/* 0x03 */ u8 blend_mode;
	/* 0x04 */ s32 color;
	/* 0x08 */ u8 angle;
	/* 0x09 */ u8 f9;
	/* 0x0a */ s16 life;
	/* 0x0c */ f32 size;
	/* 0x10 */ s128 position;
	/* 0x20 */ part092Motion_t f20;
} part092Particle_t;

extern part092Particle_t *CreatePart(s32);
extern s32 MB_rand(s32);
extern u8 *PartClassTexs[];
extern s128 Camera;

part092Particle_t *SpawnPart_092(s128 *pos, s32 life, s32 color, s32 mode, f32 start_size, f32 end_size, s32 kind, s128 *velocity,
						s32 f18, s32 texture, s16 f1E, s32 range) GAME_SAVE_GPR128;

/* Spawns a spark at pos (range in its w lane) that shrinks from start_size to end_size and starts a little nearer to the camera; returns it, or 0. */
GAME_SECTION(SpawnPart_092) part092Particle_t *SpawnPart_092(s128 *pos, s32 life, s32 color, s32 mode, f32 start_size, f32 end_size, s32 kind, s128 *velocity,
						s32 f18, s32 texture, s16 f1E, s32 range)
{
	part092Particle_t *particle = CreatePart(0x5c);

	if (particle != 0) {
		part092Motion_t *motion;
		f32 *speed;
		s128 heading, offset;

		particle->position = *pos;
		particle->position = vu0_set_w(particle->position, vu0_w_float((f32)range));
		motion = &particle->f20;
		particle->blend_mode = 0x48;
		particle->f9 = 0x20;
		particle->color = color;
		particle->flags = 0;
		particle->texture = PartClassTexs[92][texture];
		particle->size = start_size * 210000.0f;
		particle->life = life;
		if (mode == 0) {
			particle->angle = 0x40;
		} else if (mode == 1) {
			particle->angle = 0x5a;
		} else if (mode == 2) {
			particle->angle = MB_rand(0xff);
		}
		motion->start_size = particle->size;
		motion->end_size = end_size * 210000.0f;
		motion->total_life = life;
		motion->fA = kind;
		motion->alpha = color >> 24;
		motion->f18 = f18;
		motion->f1E = f1E;
		heading = *velocity;
		speed = motion->velocity;
		speed[0] = vec_x(heading);
		speed[1] = vec_y(heading);
		speed[2] = vec_z(heading);
		offset = vu0_resize_own(vu0_sub_xyz(Camera, particle->position), 0.9f);
		particle->position = vu0_add_xyz(particle->position, offset);
	}
	return particle;
}
