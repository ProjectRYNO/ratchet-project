// GAME_EXTRA_FLAGS: -mvu0-use-vf0-vf7
// SPDX-License-Identifier: GPL-3.0-only
/*
 * Adapted on 2027-01-02 from OpenRAC rac4-decomp contributors.
 * https://github.com/OpenRAC/rac4-decomp/tree/edeadfc0501c3dcebb85f47b45071e6ea7ea41cd
 * src/game/effects/moby_draw_hit_flash.c
 * ProjectRYNO types, symbol bindings, vector helpers and boot section layout. See drawCamera.LICENSE.
 */
#include "motionVector.h"

typedef struct motionMoby {
	/* 0x00 */ u8 pad0[0x10];
	/* 0x10 */ s128 position;
} motionMoby_t;

typedef struct motionOwner {
	/* 0x00 */ u8 pad0[0x120];
	/* 0x120 */ s128 direction;
} motionOwner_t;

typedef struct motionTimer {
	/* 0x00 */ u8 pad0[0x68];
	/* 0x68 */ u16 frames;
} motionTimer_t;

typedef struct motionClass {
	/* 0x00 */ u8 pad0[0x14];
	/* 0x14 */ f32 height;
} motionClass_t;

extern motionOwner_t *MB_GetMoveVars_2(motionMoby_t *);
extern motionTimer_t *MB_getReactVars(motionMoby_t *);
extern motionClass_t *MB_getTargetVars(motionMoby_t *);
extern void DrawPinchDistort(void *, s128 *, s32, f32, f32, u32, u32, u32, u32, s32, s32);
extern s32 D_221288;

/* Copies a vector. */
static inline void set_to(s128 *out, s128 v)
{
	*out = v;
}

/* A vector scaled to length 1; a zero vector stays zero. */
static inline s128 unit_of(s128 v)
{
	s128 r;

	set_to(&r, v);
	vu0_normalize(&r);
	return r;
}

/* Builds a matrix from a direction, the turned axis and a position. */
static inline void look_along(s128 *m, s128 direction, s128 position)
{
	s128 forward = unit_of(direction);
	s128 side = unit_of(vu0_cross_xyz(forward, vu0_rotated_axis(), forward));

	m[0] = forward;
	m[1] = side;
	m[2] = vu0_cross_xyz(side, forward, side);
	m[3] = position;
}

/* Draws the flash with its matrix. */
static inline void draw(s128 *m, f32 part)
{
	DrawPinchDistort(&D_221288, m, 8, part, 0.0f, 0x7f808080, 0x7f808080, 0x80808080, 0x80808080, 0x4d, -1);
}

/* Draws the flash behind an object, smaller and further on in its picture for each frame of its timer. The turned axis is also
 * stored behind the matrix, as on the disc; nothing reads it there. */
GAME_SECTION(MVE_DrawImpactEffect) void MVE_DrawImpactEffect(motionMoby_t *moby)
{
	s128 m[4];
	s128 up[1];
	motionOwner_t *owner = MB_GetMoveVars_2(moby);
	motionTimer_t *timer = MB_getReactVars(moby);
	motionClass_t *cls = MB_getTargetVars(moby);

	if (timer != 0 && owner != 0 && cls != 0) {
		s128 at, position, target, size, away, back, height;
		f32 part, scale;

		at = moby->position;
		away = vu0_sub_xyz(at, owner->direction);
		part = timer->frames / 6.0f;
		height = vu0_load_x(cls->height);
		up[0] = vu0_rotated_axis();
		back = vu0_scale_xyz(owner->direction, vu0_const_x(0x41200000));
		position = vu0_sub_xyz(vu0_add_z(at, height), back);
		target = vu0_sub_xyz(at, away);
		scale = (1.0f - part) * 3.0f;
		look_along(m, target, position);
		size = vu0_float_x(scale);
		m[0] = vu0_scale_xyz(m[0], size);
		m[1] = vu0_scale_xyz(m[1], size);
		m[2] = vu0_scale_xyz(m[2], size);
		draw(m, part);
	}
}
