// GAME_EXTRA_FLAGS: -mvu0-use-vf0-vf6
// SPDX-License-Identifier: GPL-3.0-only
// License text in drawCamera.LICENSE
/*
 * Adapted on 2027-01-02 from OpenRAC rac4-decomp contributors.
 * https://github.com/OpenRAC/rac4-decomp/tree/edeadfc0501c3dcebb85f47b45071e6ea7ea41cd
 * src/game/particles/particle_spawn_streak.c
 * ProjectRYNO types, symbol bindings, vector helpers and boot section layout.
 */
#include "partupdVector.h"

typedef struct part029StreakKind {
	/* 0x00 */ s32 f0;
	/* 0x04 */ u8 pad4[0xc];
} part029StreakKind_t;

extern u8 *CreatePart(s32);
extern u8 *PartClassTexs[];
extern part029StreakKind_t part029_styles[];

static inline s128 one_w(s128 v)
{
	VU0_OP("vmove.w %0, vf0" : "+j"(v));
	return v;
}

/* Spawns a streak particle at a point, trailing half a unit behind it along the given direction. */
GAME_SECTION(SpawnPart_029) u8 *SpawnPart_029(s128 *position, s128 *velocity, u8 life, s32 color, u8 rotation, f32 size)
{
	u8 *particle = CreatePart(0x1d);
	s128 tail;
	s32 base_color;

	if (particle == 0) {
		return 0;
	}
	base_color = color & 0xffffff;
	*(s32 *)(particle + 4) = base_color | 0x80000000;
	*(s32 *)(particle + 0xc) = base_color | 0x60000000;
	particle[9] = 0x22;
	particle[3] = 0x48;
	particle[1] = 3;
	particle[2] = *PartClassTexs[95];
	*(s128 *)(particle + 0x30) = *velocity;
	*(s128 *)(particle + 0x30) = vu0_set_w(*(s128 *)(particle + 0x30), vu0_w_float(size));
	*(s128 *)(particle + 0x10) = *position;
	tail = vu0_resize_at((s128 *)(particle + 0x30), 0.5f);
	*(s128 *)(particle + 0x20) = vu0_sub_xyz(*position, tail);
	particle[8] = rotation;
	*(s16 *)(particle + 0xa) = ((life - 5) << 8) | life;
	*(s128 *)(particle + 0x10) = vu0_set_w(*(s128 *)(particle + 0x10), vu0_load_w(part029_styles[particle[8]].f0));
	*(s128 *)(particle + 0x20) = one_w(*(s128 *)(particle + 0x20));
	return particle;
}
