// GAME_EXTRA_FLAGS: -mvu0-use-vf0-vf5
// SPDX-License-Identifier: GPL-3.0-only
// License text in drawCamera.LICENSE
/*
 * Adapted on 2027-01-02 from OpenRAC rac4-decomp contributors.
 * https://github.com/OpenRAC/rac4-decomp/tree/edeadfc0501c3dcebb85f47b45071e6ea7ea41cd
 * src/game/particles/particle_spawn_random_velocity.c
 * ProjectRYNO types, symbol bindings, vector helpers and boot section layout.
 */
#include "partupdVector.h"

typedef struct part011Vars {
	/* 0x00 */ s128 velocity;
	/* 0x10 */ s32 rgba_start;
	/* 0x14 */ s32 rgba_end;
	/* 0x18 */ u8 b18;
	/* 0x19 */ u8 b19;
	/* 0x1a */ u8 b1A;
	/* 0x1b */ u8 b1B;
	/* 0x1c */ f32 size_start;
} part011Vars_t;

extern f32 gs_usage;
extern f32 cpu_usage;
extern u8 *PartClassTexs[];
extern u8 *CreatePart(s32);
extern s32 MB_rand(s32);
extern s32 rand(void);
extern f32 MB_randRange(f32, f32);

/* Spawns a particle with a random velocity of the given length added to the direction. */
GAME_SECTION(SpawnPart_011) u8 *SpawnPart_011(s128 *position, s128 *velocity, s32 rgba, s32 rgba_end, s32 life, s32 b18, s32 b1A, s32 b19, f32 size, f32 length)
{
	u8 *particle;
	part011Vars_t *vars;
	f32 x, y, z;
	s128 offset;

	if (life == 0) {
		return 0;
	}
	if (0.85f < gs_usage || 0.85f < cpu_usage) {
		if (MB_rand(3) == 0) {
			return 0;
		}
	}
	if (0.9f < gs_usage || 0.9f < cpu_usage) {
		if (MB_rand(2) == 0) {
			return 0;
		}
	}
	if (1.0f < gs_usage || 1.0f < cpu_usage) {
		if (MB_rand(1) == 0) {
			return 0;
		}
	}

	particle = CreatePart(0xb);
	if (particle != 0) {
		*(s128 *)(particle + 0x10) = *position;
		*(s32 *)(particle + 4) = rgba;
		particle[9] = 0xa4;
		particle[3] = MB_rand(0x64) < 0x14 ? 0x44 : 0x48;
		particle[1] = 0;
		vars = (part011Vars_t *)(particle + 0x20);
		*(s32 *)(particle + 0xc) = 0;
		particle[8] = rand();
		particle[2] = *PartClassTexs[11];
		x = MB_randRange(-1.0f, 1.0f);
		y = MB_randRange(-1.0f, 1.0f);
		z = MB_randRange(-1.0f, 1.0f);
		offset = WORDS_JOIN_XY_ZW(floatsJoinXy(x, y), floatsJoinZ0(z));
		offset = vu0_resize_at(&offset, length);
		vars->velocity = vu0_add_xyz(*velocity, offset);
		vars->velocity = vu0_set_w(vars->velocity, vu0_w_float(length * 0.75f));
		*(s16 *)(particle + 0xa) = life;
		vars->b1B = life;
		vars->b18 = b18;
		vars->size_start = size;
		vars->rgba_start = rgba;
		vars->rgba_end = rgba_end;
		vars->b1A = b1A;
		vars->b19 = b19;
	}
	return particle;
}
