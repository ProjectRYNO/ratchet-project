// GAME_EXTRA_FLAGS: -O2 -G8 -fopt-stack -ffast-math -mvu0-use-vf0-vf3
// SPDX-License-Identifier: GPL-3.0-only
/* Adapted for ProjectRYNO on 2027-01-02 from OpenRAC rac4-decomp contributors,
 * https://github.com/OpenRAC/rac4-decomp/tree/edeadfc0501c3dcebb85f47b45071e6ea7ea41cd
 * src/game/camera/camera_update_blend.c and include/vu0.h.
 * Local types, symbols and sections.
 * See drawCamera.LICENSE for license terms. */
#include "common.h"
#include "types.h"
#include "game_section.h"
static inline s128 vu0_lerp_xyz(s128 a, s128 b, s128 t)
{
	s32 acc;
	__asm__("vaddax.xyz ACC, %1, $vf0x" : "=l"(acc) : "j"(a));
	__asm__("vmsubax.xyz ACC, %2, %3x" : "=l"(acc) : "0"(acc), "j"(a), "j"(t));
	__asm__("vmaddx.xyz %0, %2, %3x" : "+j"(a) : "l"(acc), "j"(b), "j"(t));
	return a;
}
static inline void vu0_store_axis(s128 *p)
{
	__asm__("sqc2 $vf0, %0" : "=m"(*p));
}
static inline s128 vu0_add_xyz(s128 a, s128 b)
{
	__asm__("vadd.xyz %0, %0, %1" : "+j"(a) : "j"(b));
	return a;
}
static inline s128 vu0_float_x(f32 value)
{
	s128 x;
	__asm__("move %0, %1" : "=r"(x) : "r"(value));
	return x;
}
static inline void vu0_quat_matrix(s128 *m, s128 q)
{
	s32 in, out;
	__asm__("vmove.xyzw $vf15, %1" : "=h"(in) : "j"(q) : "vf15");
	vu0_store_axis(&m[3]);
	__asm__("vcallms 0xd28\n\tvnop" : "=h"(out) : "h"(in) : "vf27", "vf28", "vf29");
	__asm__("sqc2 $vf28, %0" : "=m"(m[1]) : "h"(out));
	__asm__("sqc2 $vf29, %0" : "=m"(m[2]) : "m"(m[1]));
	__asm__("sqc2 $vf27, %0" : "=m"(m[0]) : "m"(m[1]));
}

typedef struct camera {
	/* 0x00 */ u8 p0[0x30];
	/* 0x30 */ s128 position;
	/* 0x40 */ u8 p40[0x54];
	/* 0x94 */ s32 player_index;
} camera_t;

typedef struct cameraStraightBlend {
	/* 0x00 */ f32 rotation_progress;
	/* 0x04 */ f32 rotation_step;
	/* 0x08 */ u8 p8[8];
	/* 0x10 */ f32 position_progress;
	/* 0x14 */ f32 position_step;
	/* 0x18 */ u8 p18[8];
	/* 0x20 */ s128 start_rotation;
	/* 0x30 */ s128 start_position;
	/* 0x40 */ s128 position;
	/* 0x50 */ s128 rotation;
} cameraStraightBlend_t;

typedef struct view {
	/* 0x00 */ s128 q0;
	/* 0x10 */ u8 p10[0x1b0];
	/* 0x1c0 */ s128 q1C0;
	/* 0x1d0 */ u8 p1D0[0x1c0];
	/* 0x390 */ s128 m[4];
	/* 0x3d0 */ u8 p3D0[0xa0];
} view_t;

extern view_t GameCamera[];
extern f32 MB_CosineInterpolate(f32, f32, f32);
extern void SetFromMat3(s128 *, camera_t *);
extern s128 QuatSlerp(s128, s128, f32);

static inline void add_to(s128 *out, s128 *a, s128 *c)
{
	*out = vu0_add_xyz(*a, *c);
}

static inline void copy_q(s128 *out, s128 *in)
{
	*out = *in;
}

static inline void matrix_store(s128 *out, s128 *m)
{
	__asm__("sqc2 $vf27, %0" : "=m"(out[0]));
	out[1] = m[1];
	out[2] = m[2];
}

/* Advances a camera transition by one frame, blending position and orientation toward the target
   camera. Returns 1 once both progress values have reached 1. */
GAME_SECTION(Camera_BlendCamsPosQuat) s32 Camera_BlendCamsPosQuat(camera_t *target_camera, cameraStraightBlend_t *blend)
{
	f32 ease;
	s128 t;

	if (blend->position_progress == 1.0f && blend->rotation_progress == 1.0f) {
		return 1;
	}
	ease = MB_CosineInterpolate(0.0f, 1.0f, blend->position_progress);
	t = vu0_float_x(ease);
	add_to(&blend->start_position, &GameCamera[target_camera->player_index].q1C0, &blend->start_position);
	blend->position = vu0_lerp_xyz(blend->start_position, target_camera->position, t);
	copy_q(&GameCamera[target_camera->player_index].q0, &blend->position);
	{
		s128 rot;

		SetFromMat3(&rot, target_camera);
		ease = MB_CosineInterpolate(0.0f, 1.0f, blend->rotation_progress);
		blend->rotation = QuatSlerp(blend->start_rotation, rot, ease);
	}
	{
		s128 m[4];

		vu0_quat_matrix(m, blend->rotation);
		matrix_store(GameCamera[target_camera->player_index].m, m);
	}
	blend->position_progress = blend->position_progress + blend->position_step < 1.0f ? blend->position_progress + blend->position_step : 1.0f;
	blend->rotation_progress = blend->rotation_progress + blend->rotation_step < 1.0f ? blend->rotation_progress + blend->rotation_step : 1.0f;
	return 0;
}
