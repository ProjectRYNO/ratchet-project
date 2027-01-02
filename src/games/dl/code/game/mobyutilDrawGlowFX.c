// GAME_EXTRA_FLAGS: -mvu0-use-vf0-vf8
// SPDX-License-Identifier: GPL-3.0-only
// License text in drawCamera.LICENSE
/*
 * Adapted on 2027-01-02 from OpenRAC rac4-decomp contributors.
 * https://github.com/OpenRAC/rac4-decomp/tree/edeadfc0501c3dcebb85f47b45071e6ea7ea41cd
 * src/game/draw_camera_facing_square.c
 * ProjectRYNO types, symbol bindings, vector helpers and boot section layout.
 */
#include "mobyutilVector.h"

extern s32 FXReg;
extern s32 *D_221274;
extern void *D_221278;
extern s128 D_229BE0[];
extern s128 D_3CFFF0[];
extern u8 D_3D0030[];
extern void SetBlendMode(void *, s32, s32, s32);
extern void DrawQuad___dupe3(void *, s32);
extern void FastMemCopy(void *, const void *, s32);

/* Turns a point by a matrix. */
static inline void place(s128 *out, s128 point, const s128 *m)
{
	s128 turned[1];

	turned[0] = vu0_turn4(point, m);
	*out = turned[0];
}

/* Makes a matrix that faces the camera, with its place moved along the view by a distance. */
static inline void face_camera(const s128 *position, s128 *m, f32 size, f32 distance)
{
	s128 ahead = D_229BE0[0];
	s128 side = D_229BE0[1];
	s128 up = D_229BE0[2];
	s128 at;

	side = vu0_scale_xyz(side, vu0_float_x(size));
	up = vu0_scale_xyz(up, vu0_float_x(size));
	at = vu0_resize_at(&ahead, -distance);
	at = vu0_add_xyz(at, *position);
	at = vu0_set_w(at, vu0_w_bits(0x3f800000));
	m[0] = ahead;
	m[1] = side;
	m[2] = up;
	m[3] = at;
}

/* The texture corners of the n-th kind of square. */
static inline const void *corners(s32 n)
{
	return D_3D0030 + n * 0x20;
}

/* Draws a square that faces the camera: at a position moved towards it by a distance, in one color. */
GAME_SECTION(MB_DrawGlowFX) void MB_DrawGlowFX(s128 position, s32 color, f32 size, f32 distance)
{
	s128 m[4];
	s32 i;

	SetBlendMode(&FXReg, 0, 1, 1);
	FastMemCopy(D_221278, corners(3), 0x20);
	D_221274[0] = color;
	D_221274[1] = color;
	D_221274[2] = color;
	D_221274[3] = color;
	face_camera(&position, m, size, distance);
	for (i = 0; i < 4; i++) {
		place((s128 *)FXReg + i, D_3CFFF0[i], m);
	}
	DrawQuad___dupe3(&FXReg, 1);
}
