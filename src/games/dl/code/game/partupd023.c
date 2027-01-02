// GAME_EXTRA_FLAGS: -mvu0-use-vf0-vf2
// SPDX-License-Identifier: GPL-3.0-only
// License text in drawCamera.LICENSE
/*
 * Adapted on 2027-01-02 from OpenRAC rac4-decomp contributors.
 * https://github.com/OpenRAC/rac4-decomp/tree/edeadfc0501c3dcebb85f47b45071e6ea7ea41cd
 * src/game/particles/particle_spawn_drifting_smoke.c
 * ProjectRYNO types, symbol bindings, vector helpers and boot section layout.
 */
#include "partupdVector.h"

typedef struct part023Vars {
	/* 0x00 */ u32 color;
	/* 0x04 */ s32 age;
	/* 0x08 */ s16 spin_rate;
	/* 0x0c */ f32 growth;
	/* 0x10 */ s128 drift;
} part023Vars_t;

typedef struct part023Particle {
	/* 0x00 */ u8 type;
	/* 0x01 */ u8 blend;
	/* 0x02 */ u8 texture;
	/* 0x03 */ u8 render;
	/* 0x04 */ u32 color;
	/* 0x08 */ u8 angle;
	/* 0x09 */ u8 kind;
	/* 0x0a */ s16 life;
	/* 0x0c */ f32 size;
	/* 0x10 */ s128 position;
	/* 0x20 */ part023Vars_t vars;
} part023Particle_t;

extern u8 *PartClassTexs[];
extern part023Particle_t *CreatePart(s32);
extern s32 MB_rand(s32);
extern f32 MB_randRange(f32, f32);
extern f32 MB_randRange2(f32, f32);

/* Spawns a puff of smoke somewhere near position: it turns one way or the other, grows at a random rate and drifts
 * along drift. */
GAME_SECTION(SpawnPart_023) part023Particle_t *SpawnPart_023(s128 *position, s32 spin_rate, s128 *drift, u32 color, f32 spread, f32 slowest,
						f32 fastest, f32 size, s32 fade_start)
{
	part023Particle_t *p = CreatePart(0x17);

	if (p != 0) {
		part023Vars_t *vars;
		f32 x, y, z;

		p->position = *position;
		p->blend = 0;
		p->kind = 0x74;
		p->render = 0x48;
		p->color = color | 0x20000000;
		vars = &p->vars;
		p->size = size;
		p->angle = 0;
		p->texture = *PartClassTexs[23];
		x = MB_randRange2(0.0f, spread);
		y = MB_randRange2(0.0f, spread);
		z = MB_randRange2(0.0f, spread);
		p->position = vu0_add_xyz(p->position, vu0_pack(vu0_xy_floats(x, y), vu0_z_float(z)));
		p->position = vu0_set_w(p->position, vu0_w_float(fade_start));
		p->life = 10;
		vars->age = 0;
		vars->color = color;
		if (MB_rand(2)) {
			vars->spin_rate = spin_rate;
		} else {
			vars->spin_rate = -spin_rate;
		}
		vars->growth = MB_randRange(slowest, fastest);
		vars->drift = *drift;
		vars->drift = vu0_set_w(vars->drift, vu0_w_bits(0x41f00000));
	}
	return p;
}
