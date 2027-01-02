// GAME_EXTRA_FLAGS: -mvu0-use-vf0-vf5
// SPDX-License-Identifier: GPL-3.0-only
// License text in drawCamera.LICENSE
/*
 * Adapted on 2027-01-02 from OpenRAC rac4-decomp contributors.
 * https://github.com/OpenRAC/rac4-decomp/tree/edeadfc0501c3dcebb85f47b45071e6ea7ea41cd
 * src/game/particle_update_falling_smoke.c
 * ProjectRYNO types, symbol bindings, vector helpers and boot section layout.
 */
#include "partupdVector.h"

typedef struct part097Vars {
	/* 0x00 */ f32 x;
	/* 0x04 */ f32 y;
	/* 0x08 */ f32 z;
	/* 0x0c */ f32 gravity;
	/* 0x10 */ f32 growth;
	/* 0x14 */ u8 fade;
	/* 0x15 */ u8 spin;
} part097Vars_t;

typedef struct part097Particle {
	/* 0x00 */ u8 pad0[4];
	/* 0x04 */ s32 color;
	/* 0x08 */ u8 angle;
	/* 0x09 */ u8 pad9;
	/* 0x0a */ s16 life;
	/* 0x0c */ f32 size;
	/* 0x10 */ s128 position;
	/* 0x20 */ part097Vars_t vars;
} part097Particle_t;

extern s32 SphericalWorld;
extern s32 FastDecTimer___dupe2(s16 *);
extern void DeletePart(part097Particle_t *);
extern void WPN_MP_GetUp(s32, s128 *, s128 *);
extern void WPN_AddHeroExternal_Pos(s128 *, s128 *, s32);

/* The low halves of two quadwords as one vector. */
static inline s128 join(s128 xy, s128 zw)
{
	return WORDS_JOIN_XY_ZW(xy, zw);
}

/* Drifts while it falls along the local down direction, brightens, turns and grows; frees itself at the end. */
GAME_SECTION(UpdatePart_097) void UpdatePart_097(part097Particle_t *p)
{
	s128 down;

	if (FastDecTimer___dupe2(&p->life)) {
		DeletePart(p);
	} else {
		part097Vars_t *vars = &p->vars;

		p->color = (p->color & 0xffffff) | (((p->color >> 24) + vars->fade) << 24);
		p->position = vu0_add_xyz(p->position, join(FLOATS_LOAD_PAIR(vars->x, vars->y), FLOATS_LOAD_PAIR(vars->z, 0)));
		WPN_AddHeroExternal_Pos(&p->position, &p->position, 0);
		if (SphericalWorld == 0) {
			vars->z -= vars->gravity;
		} else {
			WPN_MP_GetUp(0, &p->position, &down);
			down = vu0_resize_copy(down, -vars->gravity);
			p->position = vu0_add_xyz(p->position, down);
		}
		p->angle += vars->spin;
		p->size += vars->growth;
	}
}
