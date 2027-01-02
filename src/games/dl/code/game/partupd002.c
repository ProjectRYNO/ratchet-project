// GAME_EXTRA_FLAGS: -mvu0-use-vf0-vf5
// SPDX-License-Identifier: GPL-3.0-only
// License text in drawCamera.LICENSE
/*
 * Adapted on 2027-01-02 from OpenRAC rac4-decomp contributors.
 * https://github.com/OpenRAC/rac4-decomp/tree/edeadfc0501c3dcebb85f47b45071e6ea7ea41cd
 * src/game/particles/particle_init_blended.c
 * ProjectRYNO types, symbol bindings, vector helpers and boot section layout.
 */
#include "partupdVector.h"
GAME_SAVE_GPR128_PRIMER(partupdPrimer002);

typedef struct part002Vars {
	/* 0x00 */ s32 start;
	/* 0x04 */ s32 end;
	/* 0x08 */ s32 start_color;
	/* 0x0c */ s32 end_color;
	/* 0x10 */ s16 fade_in;
	/* 0x12 */ s16 blend;
	/* 0x14 */ s16 fade_out;
	/* 0x16 */ s16 start_size;
	/* 0x18 */ s16 end_size;
} part002Vars_t;

typedef struct part002Particle {
	/* 0x00 */ u8 type;
	/* 0x01 */ u8 flags;
	/* 0x02 */ u8 texture;
	/* 0x03 */ u8 render;
	/* 0x04 */ s32 color;
	/* 0x08 */ u8 angle;
	/* 0x09 */ u8 kind;
	/* 0x0a */ s16 life;
	/* 0x0c */ f32 size;
	/* 0x10 */ s128 position;
	/* 0x20 */ part002Vars_t vars;
} part002Particle_t;

extern u8 *PartClassTexs[];

extern f32 MB_randRange(f32, f32);
extern void MB_compressVector(s128, s32 *);
extern s128 MB_decompressVector(s32 *);

void SpawnPart_002_Main(part002Particle_t *particle, s128 *position, s128 *start, s128 *end, s32 start_color, s32 end_color, s32 fade_in, s32 blend, s32 fade_out, s32 texture) GAME_SAVE_GPR128;

/* Sets up a particle that fades in at its first velocity and size, blends velocity, size and colour to the second ones,
   then fades out. Texture -1 is the default one; bit 16 selects additive drawing. */
GAME_SECTION(SpawnPart_002_Main) void SpawnPart_002_Main(part002Particle_t *particle, s128 *position, s128 *start, s128 *end, s32 start_color, s32 end_color,
				   s32 fade_in, s32 blend, s32 fade_out, s32 texture)
{
	part002Vars_t *vars;

	particle->position = *position;
	particle->size = 0.0f;
	particle->color = start_color;
	particle->flags = 0;
	particle->kind = 0x44;
	particle->render = 0x44;
	particle->angle = (s32)MB_randRange(particle->size, 255.0f);
	if (texture == -1) {
		particle->texture = PartClassTexs[23][0];
	} else {
		particle->texture = PartClassTexs[texture & 0xffff][0];
		if (texture & 0x10000) {
			particle->render = 0x48;
		}
	}
	particle->life = fade_in;
	vars = &particle->vars;
	vars->start_size = vu0_lane_w(*start) * 210000.0f / 1000.0f;
	vars->end_size = vu0_lane_w(*end) * 210000.0f / 1000.0f;
	MB_compressVector(*start, &vars->start);
	MB_compressVector(*end, &vars->end);
	MB_decompressVector(&vars->start);
	MB_decompressVector(&vars->end);
	vars->start_color = start_color;
	vars->end_color = end_color;
	vars->fade_in = fade_in;
	vars->blend = blend;
	vars->fade_out = fade_out;
}
