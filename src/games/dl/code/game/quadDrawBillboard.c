// GAME_EXTRA_FLAGS: -mvu0-use-vf0-vf4
// SPDX-License-Identifier: GPL-3.0-only
// License text in drawCamera.LICENSE
/*
 * Adapted on 2027-01-02 from OpenRAC rac4-decomp contributors.
 * https://github.com/OpenRAC/rac4-decomp/tree/edeadfc0501c3dcebb85f47b45071e6ea7ea41cd
 * src/game/effects/draw_camera_facing_sprite.c
 * ProjectRYNO types, symbol bindings, vector helpers and boot section layout.
 */
#include "effectsCommonVector.h"

typedef struct quadDrawBillboardQuad {
	/* 0x00 */ s128 v[4];
	/* 0x40 */ s32 color[4];
	/* 0x50 */ f32 uv[8];
	/* 0x70 */ u64 regs[4];
} quadDrawBillboardQuad_t;

extern s128 Camera;
extern s32 FXReg;

extern u64 GetEffectTex(s32, s32);
extern f32 FastArcTan(f32, f32);
extern void QuadResetQuad(quadDrawBillboardQuad_t *);
extern void QuadScaleQuad(s128 *, f32);
extern void DrawQuad___dupe4(void *, quadDrawBillboardQuad_t *, s128 *, s32);

/* The length of v's x and y. */
static inline f32 length_xy(s128 v)
{
	s128 saved[2];

	return vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_square(v)), saved));
}

/* The rotation matrix of three angles. */
static inline void euler_rows(s128 *rows, const f32 *angle)
{
	s128 lanes, xy;
	f32 sc[2];
	s32 vf15;
	f32 sx, cx, sy, cy, sz, cz, sxsy, cxsy;

	lanes = vu0_call_c60(angle[0], vf15);
	sc[0] = vec_x(lanes);
	sc[1] = vec_x(__builtin_prot3w(lanes));
	sx = sc[0];
	cx = sc[1];
	lanes = vu0_call_c60(angle[1], vf15);
	sc[0] = vec_x(lanes);
	sc[1] = vec_x(__builtin_prot3w(lanes));
	sy = sc[0];
	cy = sc[1];
	lanes = vu0_call_c60(angle[2], vf15);
	sc[0] = vec_x(lanes);
	sc[1] = vec_x(__builtin_prot3w(lanes));
	sz = sc[0];
	cz = sc[1];
	sxsy = sx * sy;
	cxsy = cx * sy;
	rows[0] = vu0_join(vu0_quad_floats(cy * cz, cy * sz), vu0_z_and_zero(-sy));
	rows[1] = vu0_join(vu0_quad_floats(cz * sxsy - cx * sz, cx * cz + sxsy * sz), vu0_z_and_zero(cy * sx));
	xy = vu0_quad_floats(cxsy * cz + sx * sz, -cz * sx + cxsy * sz);
	rows[2] = vu0_join(xy, vu0_z_and_zero(cx * cy));
}

/* v scaled to a length; a zero vector stays zero. */
static inline s128 resized(s128 v, f32 length)
{
	s128 r = v;

	r = vu0_resize_at_slot(&r, length);
	return r;
}

/* Draws a square picture that faces the camera at a point, moved towards the camera by a distance, in one colour with its own
 * opacity, size and roll. */
GAME_SECTION(QuadDrawBillboard) void QuadDrawBillboard(s128 position, s32 color, s32 opacity, s32 texture, s32 blend, f32 size, f32 roll, f32 nearer)
{
	quadDrawBillboardQuad_t quad;
	s128 rows[4];
	f32 angles[4];
	s128 way;
	f32 pitch, yaw;

	{
		s32 n;

		for (n = 3; n != -1; n--) {
		}
	}
	QuadResetQuad(&quad);
	quad.regs[1] = GetEffectTex(texture, 1);
	quad.regs[0] = 0;
	quad.regs[2] = 0xff9000000260;
	quad.regs[3] = ((s64)blend << 2) | 0x8000000040;
	quad.color[0] = quad.color[1] = quad.color[2] = quad.color[3] = color + (opacity << 24);
	way = vu0_sub_xyz(Camera, position);
	pitch = -FastArcTan(length_xy(vu0_sub_xyz(position, Camera)), vec_z(way));
	yaw = FastArcTan(vec_x(way), vec_y(way));
	angles[0] = roll;
	angles[1] = pitch;
	angles[2] = yaw;
	angles[3] = 0;
	vu0_store_unit(&rows[3]);
	euler_rows(rows, angles);
	rows[3] = vu0_add_xyz(position, resized(vu0_sub_xyz(Camera, position), nearer));
	((f32 *)&rows[3])[3] = 1.0f;
	QuadScaleQuad(quad.v, size);
	DrawQuad___dupe4(&FXReg, &quad, rows, 0);
}
