// GAME_EXTRA_FLAGS: -mvu0-use-vf0-vf9
// SPDX-License-Identifier: GPL-3.0-only
// License text in ../drawCamera.LICENSE
/*
 * Adapted on 2027-01-02 from OpenRAC rac4-decomp contributors.
 * https://github.com/OpenRAC/rac4-decomp/tree/edeadfc0501c3dcebb85f47b45071e6ea7ea41cd
 * src/game/effects/homing_device_draw_sheets.c
 * ProjectRYNO types, symbol bindings, vector helpers and boot section layout.
 */
#include "updateVector.h"

static inline void scaleSheetAxisTo(s128 *out, const s128 *a, const s128 *b)
{
	*out = vu0_scale_xyz(*a, *b);
}

static inline s128 scaleSheetAxis(s128 a, s128 b)
{
	s128 r;
	scaleSheetAxisTo(&r, &a, &b);
	return r;
}

/* What the object keeps for itself. */
typedef struct {
	/* 0x00 */ u8 pad00[0x2c];
	/* 0x2c */ s16 changing;
	/* 0x2e */ u8 pad2E[0x30 - 0x2e];
	/* 0x30 */ s16 timer;
	/* 0x32 */ u8 pad32;
	/* 0x33 */ u8 kind;
	/* 0x34 */ f32 angles[2];
} Vars;

/* An object. */
typedef struct {
	/* 0x00 */ u8 pad00[0x10];
	/* 0x10 */ s128 position;
	/* 0x20 */ u8 pad20[0xac - 0x20];
	/* 0xac */ Vars *vars;
	/* 0xb0 */ u8 padB0[0xc0 - 0xb0];
	/* 0xc0 */ s128 normal;
} Moby;

/* The colour of every kind. */
extern s32 D_3CFEE8[];

/* The quad that is being drawn: its corners, then their colours and texture coordinates. */
extern s128 *FXReg;
extern struct {
	/* 0x00 */ s32 *colors;
	/* 0x04 */ void *texcoords;
} D_221274;

/* The corners of a unit square. */
extern s128 D_3CFFF0[4];

/* The table of texture coordinates, 0x20 bytes an entry. */
extern u8 D_3D0030[];

/* Sets the blend mode of a quad. */
extern void SetBlendMode(void *, s32, s32, s32);

/* Sets the texture of a quad. */
extern void SetTexture(void *, s32);

/* Draws a quad. */
extern void DrawQuad___dupe3(void *, s32);

/* Copies bytes. */
extern void FastMemCopy(void *, const void *, u32);

/* A colour between two others. */
extern s32 FastTweenColor(s32, s32, f32);

/* A number between two others. */
extern f32 Lerp___dupe2(f32, f32, f32);

/* A colour that changes with time. */
extern s32 MB_Level99ColorTimeBased(s32);

/* One number over another. */
static inline f32 ratio(f32 a, f32 b)
{
	return a / b;
}

/* Two pairs of words as a quadword. */
static inline s128 join(s128 xy, s128 zw)
{
	return wordsJoinXyZwOrZero(xy, zw);
}

/* Entry i of a table of texture coordinates. */
static inline const u8 *entry(const u8 *table, s32 i)
{
	return table + i * 0x20;
}

/* Three axes with the first along a direction; the second is square to it and to another one. */
static inline void axes_from(s128 *axes, s128 front, s128 up)
{
	s32 acc;

	axes[0] = front;
	axes[1] = vu0_cross_acc(front, up, front, acc);
	axes[2] = vu0_cross_acc(axes[1], front, axes[1], acc);
}

/* The first three rows of a matrix. */
static inline void set_rows(s128 *m, s128 x, s128 y, s128 z)
{
	m[0] = x;
	m[1] = y;
	m[2] = z;
}

/* A corner of the sheet, turned and moved by a matrix. */
static inline void put_corner(s128 *out, s32 i, s128 *point, const s128 *matrix)
{
	*point = vu0_turn4(D_3CFFF0[i], matrix);
	out[i] = *point;
}

/* The four corners' colour. */
static inline void set_colors(s32 color)
{
	D_221274.colors[0] = color;
	D_221274.colors[1] = color;
	D_221274.colors[2] = color;
	D_221274.colors[3] = color;
}

/* v turned by a unit quaternion. */
#define TURN(v, quat, acc) \
	vu0_spin_acc(v, vu0_scale(quat, vu0_root2_q()), acc)

/* Draws a square sheet that faces a direction, turned about it by an angle. */
static inline void draw_sheet(const s128 *place, const s128 *normal, f32 size, f32 angle, s32 color)
{
	s128 up[1];
	s128 matrix[4];
	s128 front, quat, scale, side, x, y, z;
	s32 i, acc;

	up[0] = vu0_rotated_axis();
	front = *normal;
	quat = vu0_axis_quat(front, angle * 0.5f);
	if (fastAbs(vec_z(front)) < 0.9f) {
		axes_from(matrix, front, up[0]);
	} else {
		axes_from(matrix, front, join(vu0_xy_const(0xbf800000, 0), vu0_z_const(0)));
	}
	side = matrix[1];
	scale = vu0_float_x(size);
	matrix[1] = vu0_scale_xyz(side, scale);
	matrix[2] = scaleSheetAxis(matrix[2], scale);
	x = matrix[0];
	x = TURN(x, quat, acc);
	y = matrix[1];
	y = TURN(y, quat, acc);
	z = matrix[2];
	z = TURN(z, quat, acc);
	matrix[3] = vu0_set_w(*place, vu0_w_const(0x3f80));
	set_rows(matrix, x, y, z);
	for (i = 0; i < 4; i++) {
		put_corner(FXReg, i, up, matrix);
	}
	FastMemCopy(D_221274.texcoords, entry(D_3D0030, 3), 0x20);
	set_colors(color);
	SetTexture(&FXReg, 0x48);
	SetBlendMode(&FXReg, 1, 1, 1);
	DrawQuad___dupe3(&FXReg, 1);
}

/* Draws two sheets under an object, square to its normal: both turn, the second is half as large and paler. */
GAME_SECTION(M4265_PostFX_HitLayer01) void M4265_PostFX_HitLayer01(Moby *moby)
{
	Vars *vars = moby->vars;
	s128 normal;
	s32 color = D_3CFEE8[vars->kind];
	f32 from, part, size, half, edge;

	if (vars->changing != 0) {
		color = MB_Level99ColorTimeBased(0x80);
	}
	color = (FastTweenColor(color, -1, 0.2f) & 0xffffff) | 0xb0000000;
	normal = moby->normal;
	part = vars->timer;
	edge = 8.0f;
	if (part > edge) {
		from = 0.7f;
		edge = 40.0f;
		part = fastAbs(ratio(part - edge, -32.0f));
	} else {
		from = 0.2f;
		part = ratio(part, edge);
	}
	size = Lerp___dupe2(from, 2.0f, part);
	draw_sheet(&moby->position, &normal, size, vars->angles[0], color);
	half = size * 0.5f;
	draw_sheet(&moby->position, &normal, half, vars->angles[1], FastTweenColor(color, -1, 0.8f));
}
