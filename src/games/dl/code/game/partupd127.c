// GAME_EXTRA_FLAGS: -mvu0-use-vf0-vf2
// SPDX-License-Identifier: GPL-3.0-only
// License text in drawCamera.LICENSE
/*
 * Adapted on 2027-01-02 from OpenRAC rac4-decomp contributors.
 * https://github.com/OpenRAC/rac4-decomp/tree/edeadfc0501c3dcebb85f47b45071e6ea7ea41cd
 * src/game/particle_spawn_size_color_blend.c
 * ProjectRYNO types, symbol bindings, vector helpers and boot section layout.
 */
#include "partupdVector.h"

typedef struct part127Vars {
	/* 0x00 */ s128 velocity;
	/* 0x10 */ f32 growth;
	/* 0x14 */ u8 mode;
	/* 0x15 */ u8 pad15;
	/* 0x16 */ s16 spin;
	/* 0x18 */ s32 first;
	/* 0x1c */ s32 second;
} part127Vars_t;

typedef struct part127Particle {
	/* 0x00 */ u8 type;
	/* 0x01 */ u8 blend;
	/* 0x02 */ u8 texture;
	/* 0x03 */ u8 render;
	/* 0x04 */ s32 color;
	/* 0x08 */ u8 angle;
	/* 0x09 */ u8 kind;
	/* 0x0a */ s16 life;
	/* 0x0c */ f32 size;
	/* 0x10 */ s128 position;
	/* 0x20 */ part127Vars_t vars;
} part127Particle_t;

extern u8 *PartClassTexs[];
extern part127Particle_t *CreatePart(s32);
extern s32 MB_rand(s32);

/* Sets the w lane of *v. */
static inline void vec_set_w(s128 *v, f32 w)
{
	*v = vu0_set_w(*v, vu0_w_float(w));
}

/* Spawns a particle that goes from one size to another and between two colours over its life; the inverse of the life
 * is in its velocity's w. */
GAME_SECTION(SpawnPart_127) part127Particle_t *SpawnPart_127(s128 *position, s128 *velocity, s32 life, s32 mode, s32 first, s32 second, s32 texture,
						f32 start, f32 end, f32 spin)
{
	part127Particle_t *p = CreatePart(0x7f);

	if (p != 0) {
		part127Vars_t *vars;

		p->position = *position;
		p->kind = 0x44;
		p->render = 0x48;
		p->blend = 0;
		p->size = start;
		p->angle = MB_rand(255);
		p->texture = PartClassTexs[127][texture];
		p->life = life;
		vars = &p->vars;
		vars->velocity = *velocity;
		vec_set_w(&vars->velocity, 1.0f / p->life);
		vars->growth = (end - start) / life;
		vars->first = first;
		vars->second = second;
		vars->spin = spin * 128.0f;
		vars->mode = mode;
	}
	return p;
}
