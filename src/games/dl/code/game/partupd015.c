// GAME_EXTRA_FLAGS: -mvu0-use-vf0-vf2
// SPDX-License-Identifier: GPL-3.0-only
// License text in drawCamera.LICENSE
/*
 * Adapted on 2027-01-02 from OpenRAC rac4-decomp contributors.
 * https://github.com/OpenRAC/rac4-decomp/tree/edeadfc0501c3dcebb85f47b45071e6ea7ea41cd
 * src/game/particles/particle_spawn_falling_spark.c
 * ProjectRYNO types, symbol bindings, vector helpers and boot section layout.
 */
#include "partupdVector.h"
GAME_SAVE_GPR128_PRIMER(partupdPrimer015);

typedef struct part015Spark {
	/* 0x00 */ s128 speed;
	/* 0x10 */ s32 color_start;
	/* 0x14 */ s32 color_end;
	/* 0x18 */ s16 max_timer;
	/* 0x1a */ s16 has_trail;
	/* 0x1c */ f32 base_size;
} part015Spark_t;

typedef struct part015Particle {
	/* 0x00 */ u8 type;
	/* 0x01 */ u8 flags;
	/* 0x02 */ u8 texture;
	/* 0x03 */ u8 blend_mode;
	/* 0x04 */ s32 color;
	/* 0x08 */ u8 spin;
	/* 0x09 */ u8 f9;
	/* 0x0a */ s16 timer;
	/* 0x0c */ f32 size;
	/* 0x10 */ s128 pos;
	/* 0x20 */ part015Spark_t f20;
} part015Particle_t;

extern part015Particle_t *CreatePart(s32);
extern s32 rand(void);
extern u8 *PartClassTexs[];

void *SpawnPart_015(s128 *pos, s128 *vel, s32 color_start, s32 color_end, s32 life, s32 has_trail, s32 texture, s32 blend, f32 size, s32 range) GAME_SAVE_GPR128;

/* Spawns a falling spark particle at pos moving with vel. */
GAME_SECTION(SpawnPart_015) void *SpawnPart_015(s128 *pos, s128 *vel, s32 color_start, s32 color_end, s32 life, s32 has_trail, s32 texture,
					s32 blend, f32 size, s32 range)
{
	part015Particle_t *part;
	part015Spark_t *data;
	s128 v, speed;
	if (life == 0) {
		return 0;
	}
	part = CreatePart(0xf);
	if (part != 0) {
		v = *pos;
		part->color = color_start;
		part->pos = v;
		v = vu0_set_w(v, vu0_w_float((f32)range));
		part->f9 = 0xa4;
		part->pos = v;
		if (blend != -1) {
			part->blend_mode = blend;
		} else {
			part->blend_mode = 0x48;
		}
		part->flags = 0;
		part->size = size;
		part->spin = rand();
		if (texture == -1) {
			part->texture = *PartClassTexs[15];
		} else {
			part->texture = texture;
		}
		data = &part->f20;
		part->timer = life;
		data->max_timer = life;
		data->base_size = size;
		data->color_start = color_start;
		data->color_end = color_end;
		data->has_trail = has_trail;
		speed = *vel;
		data->speed = speed;
		data->speed = vu0_set_w(speed, vu0_w_bits(0x3b84e478));
	}
	return part;
}
