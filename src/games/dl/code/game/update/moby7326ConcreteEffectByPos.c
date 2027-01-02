// GAME_EXTRA_FLAGS: -mvu0-use-vf0-vf4
// SPDX-License-Identifier: GPL-3.0-only
// License text in ../drawCamera.LICENSE
/*
 * Adapted on 2027-01-02 from OpenRAC rac4-decomp contributors.
 * https://github.com/OpenRAC/rac4-decomp/tree/edeadfc0501c3dcebb85f47b45071e6ea7ea41cd
 * src/game/effects/eruption_sparks_spawn.c
 * ProjectRYNO types, symbol bindings, vector helpers and boot section layout.
 */
#include "updateVector.h"

s32 M7326_CONCRETE_EFFECT_COLOR1 GAME_GP_DATA = 0x273538;
s32 M7326_CONCRETE_EFFECT_COLOR2 GAME_GP_DATA = 0x263438;
extern s32 Level;
extern u8 *PartClassTexs[];
extern void MB_randVector(void *, f32, f32);
extern f32 MB_randRange(f32, f32);
extern s32 MB_rand(s32);
extern s32 MB_randRangeInt(s32, s32);
extern u8 *SpawnPart_097(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);

/* Spawns two sprites flying upward from a point, coloured per level. */
GAME_SECTION(M7326_ConcreteEffectByPos) void M7326_ConcreteEffectByPos(u8 *moby, void *position)
{
	s128 velocity;
	s32 i;
	s32 color;
	f32 size, rotation;
	u8 *particle;
	u8 *vars = *(u8 **)(moby + 0xac);

	for (i = 1; i >= 0; i--) {
		MB_randVector(&velocity, 0.016666668f, 0.041666668f);
		if (vars[0xbe] == 0) {
			f32 z = fastAbs(vu0_lane_z(velocity)) + MB_randRange(*(f32 *)(vars + 0xa4) * 3.5f, *(f32 *)(vars + 0xa4) * 5.25f) * 0.016666668f;

			velocity = vu0_set_z(velocity, vu0_float_x(z));
		} else {
			f32 speed = MB_randRange(*(f32 *)(vars + 0xa4) * 3.5f, *(f32 *)(vars + 0xa4) * 5.25f) * 0.016666668f;

			velocity = vu0_add_xyz(vu0_scale_xyz(*(s128 *)vars, vu0_float_x(speed)), velocity);
		}
		rotation = 15.6f;
		size = MB_randRange(0.06f, 0.22f);
		color = MB_rand(3) ? M7326_CONCRETE_EFFECT_COLOR2 : M7326_CONCRETE_EFFECT_COLOR1;
		switch (Level) {
		case 32:
			color = MB_rand(3) ? 0x364e4e : 0x688383;
			rotation = *(f32 *)(vars + 0xa8);
			break;
		case 41:
			color = MB_rand(3) ? 0x605129 : 0x5a523e;
			break;
		case 42:
			color = MB_rand(3) ? 0x263438 : 0x273538;
			break;
		}
		particle = SpawnPart_097(position, &velocity, MB_randRangeInt(90, 150), color, -2, 127, 127, size * 210000.0f, size * 210000.0f, rotation * 0.000277777785f, 0);
		if (particle) {
			particle[2] = PartClassTexs[0x61][MB_rand(3) + 10];
			particle[3] = 68;
		}
	}
}
