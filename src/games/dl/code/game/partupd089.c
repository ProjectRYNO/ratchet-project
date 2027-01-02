// GAME_EXTRA_FLAGS: -mvu0-use-vf0-vf6
// SPDX-License-Identifier: GPL-3.0-only
// License text in drawCamera.LICENSE
/*
 * Adapted on 2027-01-02 from OpenRAC rac4-decomp contributors.
 * https://github.com/OpenRAC/rac4-decomp/tree/edeadfc0501c3dcebb85f47b45071e6ea7ea41cd
 * src/game/particles/particle_update_attached.c
 * ProjectRYNO types, symbol bindings, vector helpers and boot section layout.
 */
#include "partupdVector.h"

typedef struct part089Moby {
	/* 0x00 */ u8 p0[0x10];
	/* 0x10 */ s128 position;
	/* 0x20 */ s8 state;
	/* 0x21 */ u8 p21[0xc0 - 0x21];
	/* 0xc0 */ s128 basis[3];
} part089Moby_t;

typedef struct part089Vars {
	/* 0x00 */ part089Moby_t *moby;
	/* 0x04 */ s32 joint;
	/* 0x08 */ f32 camera_pull;
	/* 0x0c */ u8 fade_axis;
	/* 0x0d */ u8 fD;
	/* 0x0e */ u8 fE;
	/* 0x0f */ u8 fF;
	/* 0x10 */ s128 offset;
} part089Vars_t;

typedef struct part089Particle {
	/* 0x00 */ s32 f0;
	/* 0x04 */ s32 color;
	/* 0x08 */ u8 angle;
	/* 0x09 */ u8 f9;
	/* 0x0a */ s16 life;
	/* 0x0c */ f32 size;
	/* 0x10 */ s128 position;
	/* 0x20 */ part089Vars_t vars;
} part089Particle_t;

typedef struct part089CameraBasis {
	/* 0x00 */ s128 f0[3];
} part089CameraBasis_t;

extern part089CameraBasis_t Camera;
extern s32 screenMode;
extern s32 FastDecTimer___dupe2(s16 *);
extern void DeletePart(part089Particle_t *);
extern void GetMobyJointMatrix(part089Moby_t *, s32, s128 *);

static inline f32 dot(s128 a, s128 b)
{
	s128 saved[1];
	saved[0] = vu0_sum_lo_xyz(vu0_mul(a, b), vu0_ones());
	return vu0_read_x(saved[0]);
}

static inline void attach(part089Particle_t *p, part089Vars_t *vars, part089Moby_t *moby)
{
	s128 m[4];

	GetMobyJointMatrix(moby, vars->joint, m);
	p->position = vu0_turn(vars->offset, m);
	p->position = vu0_add_xyz(p->position, m[3]);
	p->position = vu0_set_w(p->position, vu0_w_bits(0));
}

/* Updates a particle that hangs on an object: keeps it at a joint or an offset, fades it by how far its axis faces the camera, and moves it toward the camera.
   For a kind outside the six the axis is read before it is set, as on the disc (the saved vector register of the first call). */
GAME_SECTION(UpdatePart_089) void UpdatePart_089(part089Particle_t *p)
{
	part089Vars_t *vars = &p->vars;
	s128 axis;
	f32 facing;

	if (p->life >= 0 && FastDecTimer___dupe2(&p->life) != 0) {
		DeletePart(p);
		return;
	}
	if (vars->moby != 0) {
		part089Moby_t *moby = vars->moby;
		if (moby->state < 0) {
			DeletePart(p);
			return;
		}
		if (vars->joint >= 0) {
			attach(p, vars, moby);
		} else {
			s128 *basis;
			s128 pos, *m;
			do { /* Keep the row address in $2 before copying it to $5. */
				pos = moby->position;
				m = moby->basis;
			} while (0);
			__asm__(""); /* Schedule the $5 copy before the position store. */
			p->position = pos;
			p->position = pos = vu0_add_xyz(p->position, vu0_turn(vars->offset, m));
			if (vars->fE != 0) {
				p->angle = (s32)(dot(vu0_sub_xyz(p->position, Camera.f0[0]), Camera.f0[2]) * 6.0f);
			}
			if (vars->fade_axis != 0) {
				s128 away, view;
				basis = moby->basis;
				switch (vars->fade_axis) {
				case 1:
					axis = vu0_sub_xyz(p->position, moby->position);
					away = axis;
					vu0_normalize(&away);
					axis = away;
					break;
				case 2:
					axis = moby->basis[0];
					break;
				case 3:
					axis = vu0_neg_xyz(moby->basis[0]);
					break;
				case 4:
					axis = basis[1];
					break;
				case 5:
					axis = vu0_neg_xyz(basis[1]);
					break;
				case 6:
					axis = basis[2];
					break;
				case 7:
					axis = vu0_neg_xyz(basis[2]);
					break;
				}
				{
					s128 look = vu0_sub_xyz(p->position, Camera.f0[0]);
					view = look;
					vu0_normalize(&view);
					look = view;
					facing = -dot(look, axis);
				}
				facing = facing * 1.25f + 0.05f;
				if (facing < 0.0f) {
					p->color = p->color & 0x05ffffff;
					goto tail;
				}
				if (1.0f < facing) {
					facing = 1.0f;
				}
				if (vars->fF != 0) {
					s32 alpha = (s32)((f32)((u32)(p->color & 0xff000000) >> 24) * facing) << 24;
					p->color = (p->color & 0xffffff) | alpha;
				} else {
					register s32 alpha __asm__("$3") = (s32)(facing * 255.0f) << 24;
					p->color = (p->color & 0xffffff) | alpha;
				}
			}
		}
	} else {
		p->position = vars->offset;
	}
tail:
	p->size *= vu0_load_f(&((f32 *)&vars->offset)[3]);
	p->angle = p->angle + vars->fD;
	if (screenMode == 0) {
		s128 step = vu0_sub_xyz(Camera.f0[0], p->position);
		step = vu0_resize_at(&step, vars->camera_pull);
		p->position = vu0_add_xyz(p->position, step);
	}
}
