// GAME_EXTRA_FLAGS: -mvu0-use-vf0-vf5
// SPDX-License-Identifier: GPL-3.0-only
// License text in ../drawCamera.LICENSE
/*
 * Adapted on 2027-01-02 from OpenRAC rac4-decomp contributors.
 * https://github.com/OpenRAC/rac4-decomp/tree/edeadfc0501c3dcebb85f47b45071e6ea7ea41cd
 * src/game/effects/eruption_smoke_spawn.c
 * ProjectRYNO types, symbol bindings, vector helpers and boot section layout.
 */
#include "updateVector.h"

extern void M7326_SetColorsByType(const u32 *, u32 *, u32 *, s32 *);
extern s32 MB_rand(s32);
extern s32 MB_randRangeInt(s32, s32);
extern f32 MB_randRange(f32, f32);
extern void *SpawnPart_127(s128 *, s128 *, s32, s32, u32, u32, f32, f32, f32, s32);
extern u8 *PartClassTexs[];

/* Spawns count spinning sprites of color kind mode at a position, moving along a direction with random extra speed; about one in three is a smaller, faint one. */
GAME_SECTION(M7326_SpawnSmoke) void M7326_SpawnSmoke(u8 *moby, s128 *position, s32 life, s32 count, s32 mode, s128 *direction, f32 speed, f32 start_size, f32 end_size, f32 gravity, f32 spread)
{
	s128 velocity;
	s128 axis;
	u32 color1, color2;
	s32 flag;
	s32 alpha = 127;
	s32 smoky;
	s32 color;
	u8 *vars = *(u8 **)(moby + 0xac);
	s32 mask = vars[0xbd];

	smoky = MB_rand(3) == 0;
	if (smoky) {
		mode = 4;
		start_size *= 0.7f;
		end_size *= 0.7f;
		alpha = 48;
	}
	M7326_SetColorsByType((const u32 *)&mode, &color1, &color2, &flag);
	if (vars[0xbe] == 0) {
		velocity = vu0_resize_copy(*direction, speed * 0.016666668f);
	} else {
		gravity = 0.0f;
		velocity = 0;
	}
	axis = vu0_pack(vu0_pair_const(0x3f800000, 0), vu0_pair_const(0, 0));
	if (count > 0) {
		do {
			u8 *particle;
			if (vars[0xbe] == 0) {
				s128 temp = vu0_scale_xyz(axis, vu0_float_x(MB_randRange(0.2f, spread) * 0.016666668f));
				velocity = vu0_add_xyz(temp, velocity);
			}
			color = MB_rand(2) ? color2 : color1;
			if (smoky) {
				color |= alpha << 24;
			} else {
				color |= vars[0xbc] << 24;
			}
			if (moby[0x20] == 2) {
				mask = 0;
			}
			particle = SpawnPart_127(position, &velocity, life, MB_randRangeInt(-2, 2), color, color & ((mask << 24) | 0xffffff),
									 start_size * *(f32 *)(vars + 0xb8) * 210000.0f, end_size * *(f32 *)(vars + 0xb8) * 210000.0f, gravity, 0);
			if (particle) {
				particle[2] = smoky ? PartClassTexs[0x61][4] : PartClassTexs[4][0];
				particle[3] = 68;
			}
			--count;
		} while (count);
	}
}
