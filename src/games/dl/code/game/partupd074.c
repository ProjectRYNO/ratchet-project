// GAME_EXTRA_FLAGS: -mvu0-use-vf0-vf2
// SPDX-License-Identifier: GPL-3.0-only
// License text in drawCamera.LICENSE
/*
 * Adapted on 2027-01-02 from OpenRAC rac4-decomp contributors.
 * https://github.com/OpenRAC/rac4-decomp/tree/edeadfc0501c3dcebb85f47b45071e6ea7ea41cd
 * src/game/particles/particle_spawn_jet_puff.c
 * ProjectRYNO types, symbol bindings, vector helpers and boot section layout.
 */
#include "partupdVector.h"

typedef struct part074Moby {
	/* 0x00 */ u8 pad00[0x10];
	/* 0x10 */ s128 position;
	/* 0x20 */ u8 pad20[0xa0];
	/* 0xc0 */ s128 basis[4];
} part074Moby_t;

typedef struct part074Vector {
	/* 0x00 */ s128 q;
} part074Vector_t;

typedef struct part074JetConfig {
	/* 0x00 */ s32 color;
	/* 0x04 */ u8 pad04[8];
	/* 0x0c */ u16 life;
} part074JetConfig_t;

typedef struct part074Vars {
	/* 0x00 */ f32 velocity[3];
	/* 0x0c */ part074Moby_t *owner;
	/* 0x10 */ f32 offset[3];
	/* 0x1c */ part074JetConfig_t *config;
} part074Vars_t;

typedef struct part074Particle {
	/* 0x00 */ u8 type;
	/* 0x01 */ u8 blend;
	/* 0x02 */ u8 texture;
	/* 0x03 */ u8 render;
	/* 0x04 */ s32 color;
	/* 0x08 */ u8 angle;
	/* 0x09 */ u8 kind;
	/* 0x0a */ s16 life;
	/* 0x0c */ s32 size;
	/* 0x10 */ s128 position;
	/* 0x20 */ part074Vars_t vars;
} part074Particle_t;

extern part074Particle_t *CreatePart(s32);
extern s32 rand(void);
extern u8 *PartClassTexs[];

static inline void set_offset(part074Vars_t *vars, s128 v)
{
	f32 *offset = vars->offset;

	vars->offset[0] = vec_x(v);
	offset[1] = vec_y(v);
	offset[2] = vec_z(v);
}
static inline void copy_rows(s128 *out, const s128 *in)
{
	out[0] = in[0];
	out[1] = in[1];
	out[2] = in[2];
	out[3] = vu0_axis_w();
}

/* Makes one puff of a jet: where it is, how it moves, and its place in the frame of the object it belongs to. */
GAME_SECTION(SpawnPart_074) part074Particle_t *SpawnPart_074(part074Moby_t *owner, s128 *position, s128 *velocity, part074JetConfig_t *config, s32 additive)
{
	part074Particle_t *p = CreatePart(0x4a);

	if (p != 0) {
		part074Vars_t *vars;

		p->kind = 0xa0;
		if (additive) {
			p->render = 0x48;
		} else {
			p->render = 0x44;
		}
		p->blend = 0;
		p->texture = PartClassTexs[74][0];
		p->angle = rand();
		vars = &p->vars;
		p->size = 0;
		p->position = *position;
		vec_unpack(vars->velocity, *velocity);
		if (owner != 0) {
			s128 inverse[4];
			s128 offset, result[1];

			offset = vu0_sub_xyz(*position, owner->position);
			inverse[0] = inverse[1] = inverse[2] = inverse[3] = vu0_zero_q();
			copy_rows(inverse, owner->basis);
			vu0_transpose(inverse, inverse);
			result[0] = vu0_turn4(offset, inverse);
			set_offset(vars, result[0]);
		}
		vars->owner = owner;
		vars->config = config;
		p->life = config->life;
		p->color = config->color;
	}
	return p;
}
