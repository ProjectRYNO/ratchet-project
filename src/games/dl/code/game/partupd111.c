// GAME_EXTRA_FLAGS: -mvu0-use-vf0-vf3
// SPDX-License-Identifier: GPL-3.0-only
// License text in drawCamera.LICENSE
/*
 * Adapted on 2027-01-02 from OpenRAC rac4-decomp contributors.
 * https://github.com/OpenRAC/rac4-decomp/tree/edeadfc0501c3dcebb85f47b45071e6ea7ea41cd
 * src/game/particle_spawn_ray.c
 * ProjectRYNO types, symbol bindings, vector helpers and boot section layout.
 */
#include "partupdVector.h"

typedef struct part111RayParticleVars {
	/* 0x00 */ s128 head;
	/* 0x10 */ s128 tail;
} part111RayParticleVars_t;

typedef struct part111Particle {
	/* 0x00 */ u8 type;
	/* 0x01 */ u8 blend;
	/* 0x02 */ u8 texture;
	/* 0x03 */ u8 render;
	/* 0x04 */ s32 color;
	/* 0x08 */ u8 angle;
	/* 0x09 */ u8 kind;
	/* 0x0a */ s16 life;
	/* 0x0c */ s32 color2;
	/* 0x10 */ s128 position;
	/* 0x20 */ part111RayParticleVars_t vars;
} part111Particle_t;

extern u8 *PartClassTexs[];
extern part111Particle_t *CreatePart(s32);

/* Sets the w lane of *v. */
static inline void vec_set_w(s128 *v, f32 w)
{
	*v = vu0_set_w(*v, vu0_w_float(w));
}

/* v with 1 in its w lane. */
static inline s128 vu0_set_w1(s128 v)
{
	VU0_OP("vmove.w %0, vf0" : "+j"(v));
	return v;
}

/* Spawns a ray from head to tail for life frames: white at scale 1, else blue, its half width in the head's w. */
GAME_SECTION(SpawnPart_111) part111Particle_t *SpawnPart_111(s128 *head, s128 *tail, s32 life, f32 scale)
{
	part111Particle_t *p = CreatePart(0x6f);

	if (p != 0) {
		if (scale != 1.0f) {
			p->color = 0x64ff2020;
		} else {
			p->color = 0x64ffffff;
		}
		p->color2 = p->color;
		p->kind = 0x22;
		p->render = 0x48;
		p->blend = 3;
		p->texture = *PartClassTexs[111];
		p->vars.tail = *tail;
		vec_set_w(&p->vars.tail, scale);
		p->position = *head;
		vec_set_w(&p->position, scale * 0.013f);
		p->life = life;
		p->vars.head = vu0_set_w1(p->vars.head);
		p->angle = (u8)p->life - 15;
	}
	return p;
}
