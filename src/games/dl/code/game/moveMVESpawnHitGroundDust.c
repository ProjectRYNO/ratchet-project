// GAME_EXTRA_FLAGS: -mvu0-use-vf0-vf3 -G16 -ffast-math
// SPDX-License-Identifier: GPL-3.0-only
/*
 * Adapted on 2027-01-02 from OpenRAC rac4-decomp contributors.
 * https://github.com/OpenRAC/rac4-decomp/tree/edeadfc0501c3dcebb85f47b45071e6ea7ea41cd
 * src/game/particles/004869E0.c
 * ProjectRYNO types, symbol bindings, vector helpers and boot section layout. See drawCamera.LICENSE.
 */
#include "moveVector.h"

typedef struct motionMoby {
	/* 0x00 */ u8 pad0[0x10];
	/* 0x10 */ s128 position;
} motionMoby_t;

typedef struct motionData {
	/* 0x00 */ u8 pad0[0x78];
	/* 0x78 */ f32 f78;
	/* 0x7c */ u8 pad7C[0xcc - 0x7c];
	/* 0xcc */ f32 landing_impact;
	/* 0xd0 */ u8 padD0[0xe4 - 0xd0];
	/* 0xe4 */ f32 ground_z;
} motionData_t;

typedef struct motionTimes {
	/* 0x00 */ s32 f0;
	/* 0x04 */ s32 f4;
	/* 0x08 */ s32 f8;
} motionTimes_t;

motionTimes_t MVE_HG_MinPartTime = { 2, 10, 2 };
motionTimes_t MVE_HG_MaxPartTime = { 8, 10, 30 };
s32 MVE_HG_Texture = 0x17;

extern s32 Lerp(s32, s32, f32);
extern s32 MB_randRangeInt(s32, s32);
extern f32 MB_randRot(void);
extern f32 MB_randRange(f32, f32);
extern f32 MB_randRange2(f32, f32);
extern void SpawnPart_002(s128 *, s128 *, s128 *, u32, u32, s32, s32, s32, s32);

static inline void flat_direction(s128 *direction, f32 angle, f32 length)
{
	f32 pair[2];
	s32 vf15;
	s128 lanes = vu0_call_c60(angle, vf15);

	pair[0] = vec_x(lanes);
	pair[1] = vec_x(__builtin_prot3w(lanes));
	*direction = vu0_set_xyz(*direction, vu0_join(vu0_quad_floats(pair[1] * length, pair[0] * length), vu0_pair_const_q(0, 0)));
}

static inline void set_z(s128 *v, s128 z)
{
	*v = vu0_set_z(*v, z);
}

static inline void set_w(s128 *v, f32 w)
{
	*v = vu0_set_w(*v, vu0_w_float(w));
}

/* Spawns particles in a ring around a moby at ground height, probably landing dust; their number
   and speed grow with the landing impact, which is clamped first. position and velocity are read
   before they are set: only the w of position is left over, and the w of velocity is set last. */
GAME_SECTION(MVE_SpawnHitGroundDust) void MVE_SpawnHitGroundDust(motionMoby_t *moby, motionData_t *motion)
{
	s128 position;
	s128 velocity;
	s128 change;
	f32 impact;
	f32 speed;
	s32 count;
	s32 i;

	motion->landing_impact = motion->landing_impact > 0.41666669f ? 0.41666669f : motion->landing_impact;
	motion->landing_impact = motion->landing_impact < 0.10000001f ? 0.10000001f : motion->landing_impact;
	impact = (motion->landing_impact - 0.10000001f) * 60.0f;
	speed = impact * motion->f78;
	count = Lerp(0, 6, speed);
	for (i = 0; i < count; i++) {
		s32 a = MB_randRangeInt(MVE_HG_MinPartTime.f0, MVE_HG_MaxPartTime.f0);
		s32 b = MB_randRangeInt(MVE_HG_MinPartTime.f4, MVE_HG_MaxPartTime.f4);
		s32 c = MB_randRangeInt(MVE_HG_MinPartTime.f8, MVE_HG_MaxPartTime.f8);
		f32 angle = MB_randRot();
		f32 rate;

		flat_direction(&position, angle, MB_randRange(0.0f, motion->f78 * 0.5f));
		position = vu0_add_xyz(position, moby->position);
		position = vu0_set_z(position, vu0_load_x(motion->ground_z));
		rate = (MB_randRange2(-0.15f, 0.15f) + 0.5f) * 0.016666668f;
		flat_direction(&velocity, angle, rate * speed);
		set_z(&velocity, vu0_float_x(MB_randRange(0.0f, motion->landing_impact * 0.1f)));
		set_w(&velocity, MB_randRange(-0.05f, 0.05f) + 0.1f);
		change = vu0_scale_xyz(velocity, vu0_lit_x(0.1f));
		set_z(&change, vu0_lit_x(0.0f));
		set_w(&change, MB_randRange(-0.05f, 0.05f) + 0.35f);
		SpawnPart_002(&position, &velocity, &change, 0x80505860, 0x20708080, a, b, c, MVE_HG_Texture);
	}
}
