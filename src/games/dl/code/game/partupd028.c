// GAME_EXTRA_FLAGS: -mvu0-use-vf0-vf7
// SPDX-License-Identifier: GPL-3.0-only
// License text in drawCamera.LICENSE
/*
 * Adapted on 2027-01-02 from OpenRAC rac4-decomp contributors.
 * https://github.com/OpenRAC/rac4-decomp/tree/edeadfc0501c3dcebb85f47b45071e6ea7ea41cd
 * src/game/particles/particle_spawn_warm_spark.c
 * ProjectRYNO types, symbol bindings, vector helpers and boot section layout.
 */
#include "partupdVector.h"
register s128 vu0_vf0 __asm__("vf0");

typedef struct part028Vars {
	/* 0x00 */ s32 pad0;
	/* 0x04 */ f32 growth;
	/* 0x08 */ f32 age;
	/* 0x0c */ f32 alpha;
	/* 0x10 */ s128 velocity;
} part028Vars_t;

typedef struct part028Particle {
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
	/* 0x20 */ part028Vars_t vars;
} part028Particle_t;

extern u8 *PartClassTexs[];
extern s128 D_21F420;
extern part028Particle_t *CreatePart(s32);
extern s32 rand(void);
extern f32 MB_randRange(f32, f32);

/* The three rows of a frame and the last row of the unit matrix. */
static inline void copy_rows(s128 *out, const s128 *in)
{
	out[0] = in[0];
	out[1] = in[1];
	out[2] = in[2];
	out[3] = ({ s128 one = vu0_vf0; one; });
}

/* Spawns a warm spark within 0.03 of position that falls away; with a frame the offset and the velocity are turned
 * by it, without one the velocity is random (do { } while (0) keeps its order). raw is read before it is set, as on
 * the disc: only its w is left. */
GAME_SECTION(SpawnPart_028) void SpawnPart_028(s128 *position, s128 *basis, f32 spread)
{
	part028Particle_t *p = CreatePart(0x1c);

	if (p != 0) {
		part028Vars_t *vars = &p->vars;
		s128 rows[4];
		s128 turned[1];
		s128 raw[1];
		s128 offset;
		f32 x, y;
		s32 red, green, blue;
		s32 acc;

		x = MB_randRange(-0.03f, 0.03f);
		y = MB_randRange(-0.03f, 0.03f);
		offset = vu0_set_xyz(raw[0], vu0_pack(vu0_pair_floats(x, y), vu0_pair_const(0, 0)));
		if (basis != 0) {
			copy_rows(rows, basis);
			turned[0] = vu0_turn4_row(offset, rows[0], rows[1], rows[2], rows[3], acc);
			p->position = vu0_add_xyz(turned[0], *position);
		} else {
			p->position = vu0_add_xyz(offset, *position);
		}
		p->position = vu0_sub_z(p->position, WORDS_CONST_X(0x3d4ccccd));
		red = rand() % 96;
		if (red == 0) {
			red = 1;
		}
		green = rand() % red % 64;
		if (green == 0) {
			green = 1;
		}
		blue = rand() % green % 48;
		p->color = (red + 143) | ((green + 143) << 8) | ((blue + 111) << 16);
		p->kind = 0x44;
		p->render = 0x48;
		p->blend = 0;
		p->angle = 0;
		p->texture = *PartClassTexs[28];
		vars->growth = MB_randRange(0.0f, 0.0223456f) + 0.00001f;
		p->size = MB_randRange(10080.0f, 19950.0f);
		vars->age = 0.0f;
		p->life = 0xfc;
		vars->alpha = 1.0f;
		if (basis != 0) {
			s128 velocity;
			register s128 side __asm__("vf3");
			register s128 up __asm__("vf4");
			register s128 *from __asm__("$2");

			side = basis[1];
			up = basis[2];
			from = &D_21F420;
			velocity = *from;
			do {
				velocity = vu0_set_z(velocity, WORDS_CONST_X(0xbb23d70a));
				velocity = vu0_set_x(velocity, wordsFromFloat(spread));
			} while (0);
			vars->velocity = vu0_turn4_row(velocity, basis[0], side, up, vu0_vf0, acc);
		} else {
			f32 x = MB_randRange(-spread, spread);
			f32 y = MB_randRange(-spread, spread);

			vars->velocity = vu0_set_xyz(vars->velocity, vu0_pack(vu0_pair_floats(x, y), vu0_pair_const(0xbb23d70a, 0)));
		}
	}
}
