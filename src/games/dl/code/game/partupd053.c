// GAME_EXTRA_FLAGS: -mvu0-use-vf0-vf3
// SPDX-License-Identifier: GPL-3.0-only
// License text in drawCamera.LICENSE
/*
 * Adapted on 2027-01-02 from OpenRAC rac4-decomp contributors.
 * https://github.com/OpenRAC/rac4-decomp/tree/edeadfc0501c3dcebb85f47b45071e6ea7ea41cd
 * src/game/particles/particle_spawn_flat_ring.c
 * ProjectRYNO types, symbol bindings, vector helpers and boot section layout.
 */
#include "partupdVector.h"

typedef struct part053Vars {
	/* 0x00 */ f32 start_size;
	/* 0x04 */ f32 end_size;
	/* 0x08 */ s16 life;
	/* 0x0a */ u8 mode;
	/* 0x0b */ u8 alpha;
	/* 0x0c */ f32 velocity[3];
	/* 0x18 */ f32 spin;
} part053Vars_t;

typedef struct part053Particle {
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
	/* 0x20 */ part053Vars_t vars;
} part053Particle_t;

extern u8 *PartClassTexs[];
extern part053Particle_t *CreatePart(s32);
extern s32 MB_rand(s32);

/* Sets the w lane of *v. */
static inline void vec_set_w(s128 *v, f32 w)
{
	*v = vu0_set_w(*v, vu0_w_float(w));
}

/* Spawns a flat ring a little above position that grows from one size to another, turned by turn_mode; count is in its
 * position's w. */
GAME_SECTION(SpawnPart_053) part053Particle_t *SpawnPart_053(s128 *position, s32 life, s32 color, s32 turn_mode, s32 mode, s128 velocity, s32 count,
						f32 start_size, f32 end_size, f32 spin)
{
	part053Particle_t *p = CreatePart(0x35);

	if (p != 0) {
		part053Vars_t *vars = &p->vars;

		p->position = *position;
		p->color = color;
		p->position = vu0_add_z(p->position, WORDS_CONST_X(0x3d4ccccd));
		vec_set_w(&p->position, (f32)count);
		p->render = 0x48;
		p->kind = 0x20;
		p->blend = 0;
		p->texture = *PartClassTexs[53];
		p->life = life;
		p->size = start_size * 210000.0f;
		if (turn_mode == 0) {
			p->angle = 0;
		} else if (turn_mode == 1) {
			p->angle = 0x20;
		} else {
			p->angle = MB_rand(255);
		}
		vars->start_size = p->size;
		vars->life = life;
		vars->end_size = end_size * 210000.0f;
		vars->mode = mode;
		vars->alpha = color >> 24;
		vars->spin = spin;
		vec_unpack(vars->velocity, velocity);
	}
	return p;
}
