// GAME_EXTRA_FLAGS: -mvu0-use-vf0-vf9 -G16
// SPDX-License-Identifier: GPL-3.0-only
/*
 * Adapted on 2027-01-02 from OpenRAC rac4-decomp contributors.
 * https://github.com/OpenRAC/rac4-decomp/tree/edeadfc0501c3dcebb85f47b45071e6ea7ea41cd
 * src/game/effects/draw_billboard.c
 * ProjectRYNO types, symbol bindings, vector helpers and boot section layout. See drawCamera.LICENSE.
 */
#include "bootPartVector.h"

typedef struct bootDrawContext {
	/* 0x00 */ s128 *verts;
	/* 0x04 */ u32 *colors;
	/* 0x08 */ void *texcoords;
} bootDrawContext_t;

typedef struct bootView {
	/* 0x00 */ s128 position;
	/* 0x10 */ u8 pad10[0x290 - 0x10];
	/* 0x290 */ s128 rows[4];
	/* 0x2d0 */ u8 pad2D0[0x470 - 0x2d0];
} bootView_t;

typedef struct bootAxes {
	/* 0x00 */ s128 rows[4];
	/* 0x40 */ u8 pad40[0x470 - 0x40];
} bootAxes_t;

extern bootDrawContext_t FXReg;
extern bootView_t Camera[];
extern bootAxes_t D_229E50[];
extern s32 gCurrentCameraIndex;
extern s32 FX_AlphaFlagsToBlendMode[];
extern u8 D_3D0030[];
extern s128 D_3CFFF0[];

extern void SetBlendMode(void *, s32, s32, s32);
extern void SetTexture(void *, s32);
extern void FastMemCopy(void *, const void *, u32);
extern void DrawQuad___dupe3(void *, s32);

/* A sprite kind's texture coordinates in the table. */
static inline const u8 *entry(const u8 *table, s32 index)
{
	return table + index * 0x20;
}

/* v with w = 1. */
static inline s128 set_w1(s128 v)
{
	VU0_OP("vmove.w %0, vf0" : "+j"(v));
	return v;
}

/* Cross product of a and b with the caller's ACC variable; w comes from old. */
static inline s128 cross(s128 old, s128 a, s128 b, s32 *acc)
{
	old = vu0_cross_acc(old, a, b, *acc);
	return old;
}

/* v turned by a unit quaternion. */
static inline s128 turn(s128 v, s128 quat, s32 *acc)
{
	return vu0_spin_acc(v, vu0_scale(quat, vu0_root2_x()), *acc);
}

/* The four rows of a matrix. */
static inline void set_rows(s128 *m, s128 x, s128 y, s128 z, s128 w)
{
	m[0] = x;
	m[1] = y;
	m[2] = z;
	m[3] = w;
}

/* The point at v turned and moved by m. */
static inline void put_at(s128 *out, const s128 *v, const s128 *m)
{
	s128 r[1];

	r[0] = vu0_turn4(*v, m);
	*out = r[0];
}

/* Puts the four corners of a sprite, turned about the line of sight. */
static inline void place_turned(const s128 *at, f32 size, f32 depth, f32 angle)
{
	s128 m[4];
	s128 view, side, up, quat, right;
	s32 i, acc;

	view = vu0_sub_xyz(Camera[0].position, *at);
	vu0_normalize(&view);
	side = cross(view, D_229E50[gCurrentCameraIndex].rows[0], view, &acc);
	up = cross(side, view, side, &acc);
	quat = vu0_axis_quat(view, angle * 0.5f);
	view = turn(view, quat, &acc);
	side = turn(side, quat, &acc);
	up = turn(up, quat, &acc);
	side = vu0_resize_at_acc(&side, size, &acc);
	right = side;
	side = vu0_resize_at_acc(&up, size, &acc);
	up = side;
	side = vu0_resize_at_acc(&view, depth, &acc);
	side = set_w1(vu0_add_xyz(side, *at));
	set_rows(m, view, right, up, side);
	for (i = 0; i < 4; i++) {
		put_at(&FXReg.verts[i], &D_3CFFF0[i], m);
	}
}

/* Makes the matrix of a sprite that faces the camera: axes and centre. eye is the line of sight, then the centre. */
static inline void place(const s128 *at, f32 size, f32 depth, s128 *m)
{
	s128 eye, row, view, side, up, right, high, base;
	s32 acc;

	eye = vu0_sub_xyz(Camera[0].position, *at);
	row = D_229E50[gCurrentCameraIndex].rows[0];
	view = eye;
	side = cross(view, row, view, &acc);
	up = cross(side, view, side, &acc);
	right = vu0_resize_at_acc(&side, size, &acc);
	high = vu0_resize_at_acc(&up, size, &acc);
	vu0_resize_into(base, eye, depth);
	eye = vu0_add_xyz(base, *at);
	base = eye;
	base = vu0_set_w(base, vu0_w_const(0x3f80));
	set_rows(m, view, right, high, base);
}

/* Draws a sprite that faces the camera, moved towards it by a depth and turned by an angle. */
GAME_SECTION(FX_DrawCamFacingPoly) void FX_DrawCamFacingPoly(const s128 *position, s32 texture, u32 color, s32 blend_index, f32 size, f32 depth, f32 rotation)
{
	SetTexture(&FXReg, texture);
	SetBlendMode(&FXReg, FX_AlphaFlagsToBlendMode[blend_index], 1, 1);
	FXReg.colors[0] = color;
	FXReg.colors[1] = color;
	FXReg.colors[2] = color;
	FXReg.colors[3] = color;
	FastMemCopy(FXReg.texcoords, entry(D_3D0030, 3), 0x20);
	if (rotation != 0.0f) {
		place_turned(position, size, depth, rotation);
	} else {
		s128 m[4];
		s32 i;

		place(position, size, depth, m);
	for (i = 0; i < 4; i++) {
		put_at(&FXReg.verts[i], &D_3CFFF0[i], m);
	}
	}
	DrawQuad___dupe3(&FXReg, 1);
}
