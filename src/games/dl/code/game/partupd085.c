// GAME_EXTRA_FLAGS: -mvu0-use-vf0-vf2
// SPDX-License-Identifier: GPL-3.0-only
// License text in drawCamera.LICENSE
/*
 * Adapted on 2027-01-02 from OpenRAC rac4-decomp contributors.
 * https://github.com/OpenRAC/rac4-decomp/tree/edeadfc0501c3dcebb85f47b45071e6ea7ea41cd
 * src/game/particles/particle_update_flame.c
 * ProjectRYNO types, symbol bindings, vector helpers and boot section layout.
 */
#include "partupdVector.h"

typedef struct part085Motion {
	/* 0x00 */ s32 x;
	/* 0x04 */ s32 y;
	/* 0x08 */ s32 z;
	/* 0x0c */ f32 step;
	/* 0x10 */ f32 grow;
	/* 0x14 */ u8 pad14;
	/* 0x15 */ u8 spin;
	/* 0x16 */ s16 rate;
	/* 0x18 */ f32 alpha;
} part085Motion_t;

typedef struct part085Particle {
	/* 0x00 */ u8 pad0[4];
	/* 0x04 */ s32 color;
	/* 0x08 */ u8 angle;
	/* 0x09 */ u8 pad9;
	/* 0x0a */ s16 life;
	/* 0x0c */ f32 size;
	/* 0x10 */ s128 position;
	/* 0x20 */ part085Motion_t motion;
} part085Particle_t;

extern s32 FastDecTimer___dupe2(s16 *);
extern void DeletePart(part085Particle_t *);
extern void WPN_AddHeroExternal_Pos(void *, void *, s32);

/* The low halves of two quadwords as one vector. */
static inline s128 join(s128 xy, s128 zw)
{
	return WORDS_JOIN_XY_ZW(xy, zw);
}

/* Updates a flame particle: fades it in or out, moves and grows it, and frees it when its time is up. */
GAME_SECTION(UpdatePart_085) void UpdatePart_085(part085Particle_t *p)
{
	part085Motion_t *m;
	if (FastDecTimer___dupe2(&p->life)) {
		DeletePart(p);
		return;
	}
	m = (part085Motion_t *)&p->motion;
	m->alpha += m->rate * 0.00061037f;
	p->color = (p->color & 0xffffff) | ((s32)m->alpha << 24);
	{ s128 v = join(FLOATS_LOAD_PAIR(m->x, m->y), FLOATS_LOAD_PAIR(m->z, 0));
	  p->position = vu0_add_xyz(p->position, v); }
	*(f32 *)&m->z -= m->step;
	if (((f32 *)&p->position)[3] != 0.0f) {
		if (((f32 *)&p->position)[3] == 2.0f) {
			WPN_AddHeroExternal_Pos(&p->position, &p->position, 0);
		}
		p->position = vu0_set_w(p->position, vu0_w_const(0x4000));
	}
	p->angle += m->spin;
	p->size += m->grow;
}
