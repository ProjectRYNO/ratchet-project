// GAME_EXTRA_FLAGS: -mvu0-use-vf0-vf9 -ffast-math -G16
// SPDX-License-Identifier: GPL-3.0-only
/* Adapted 2027-01-02 from OpenRAC/rac4-decomp contributors.
 * https://github.com/OpenRAC/rac4-decomp/tree/edeadfc0501c3dcebb85f47b45071e6ea7ea41cd
 * src/game/ui/hud/overlay_camera_turn_to_focus.c
 * ProjectRYNO types, names and boot object bindings. See drawCamera.LICENSE.
 */
#include "pathVu.h"

extern s128 SphericalCenter[1];
extern s128 Camera[];
/* Keep the camera axes as a distinct address expression for SN scheduling. */
extern s128 camera_view_axes[] __asm__("Camera+32");
f32 *D_21ED80 GAME_GP_DATA = 0;
extern void OrganicDeltSpeed(f32 *, f32, f32, f32, f32);

/* The vector scaled to length 1. */
static inline s128 unit_of(s128 v)
{
	s128 r = v;

	vu0_normalize(&r);
	return r;
}

/* A row of a matrix. */
static inline s128 row_of(f32 x, f32 y, f32 z)
{
	return vu0_join(vu0_quad_floats(x, y), vu0_z_and_zero(z));
}

/* The matrix of three turns, about x, y and z. */
static inline void angles_matrix(s128 *m, const f32 *angles)
{
	f32 pair[2];
	f32 sxsy, cxsy, sx, cx, sy, cy, sz, cz;
	s32 vf15;
	s128 lanes;

	lanes = vu0_call_c60(angles[0], vf15);
	sx = vec_x(lanes);
	cx = vec_x(__builtin_prot3w(lanes));
	pair[0] = sx;
	pair[1] = cx;
	lanes = vu0_call_c60(angles[1], vf15);
	sy = vec_x(lanes);
	cy = vec_x(__builtin_prot3w(lanes));
	pair[0] = sy;
	pair[1] = cy;
	lanes = vu0_call_c60(angles[2], vf15);
	sz = vec_x(lanes);
	cz = vec_x(__builtin_prot3w(lanes));
	pair[0] = sz;
	pair[1] = cz;
	sxsy = sx * sy;
	cxsy = cx * sy;
	m[0] = row_of(cy * cz, cy * sz, -sy);
	m[1] = row_of(cz * sxsy - cx * sz, cx * cz + sxsy * sz, cy * sx);
	m[2] = row_of(cxsy * cz + sx * sz, -cz * sx + cxsy * sz, cx * cy);
}

/*
 * Makes turn, the vector of an axis, the quaternion of a turn about it, given the sine of half the angle. It works on the
 * function's variables: turn, row (the axis as it was), length and acc.
 */
#define quat_of_sine(sine) \
	{ \
		f32 sine_ = (sine); \
		s128 sum_, w_; \
		row = turn; \
		turn = vu0_mul(row, row); \
		sum_ = vu0_sum4_own(turn, acc); \
		w_ = vu0_w_float(sqrt_asm(1.0f - sine_ * sine_)); \
		length = vu0_move_x(sine_); \
		turn = vu0_resize4_by(row, length, sum_); \
		turn = vu0_set_w(turn, vu0_w_float(vec_w_r(w_))); \
	}

/*
 * Turns the camera's axes until the first one, tilted by three set angles, looks at the target: at once, or by a turn that
 * speeds up and slows down.
 */
GAME_SECTION(Freeze_SphereMap_OrientDown) void Freeze_SphereMap_OrientDown(f32 *speed, s32 at_once)
{
	s128 rows[3];
	s128 wanted[3];
	s128 angles[3];
	s128 x, y, z;
	s128 view, turn, row, length;
	s32 acc;
	f32 half;

	view = vu0_sub_xyz(Camera[0], SphericalCenter[0]);
	view = unit_of(view);
	angles_matrix(angles, D_21ED80);
	x = camera_view_axes[0];
	y = camera_view_axes[1];
	z = camera_view_axes[2];
	wanted[0] = vu0_turn_row(angles[0], x, y, z, acc);
	wanted[1] = vu0_turn_row(angles[1], x, y, z, acc);
	wanted[2] = vu0_turn_row(angles[2], x, y, z, acc);
	turn = vu0_cross_acc(wanted[0], view, wanted[0], acc);
	half = sqrt_asm(vec_x(vu0_to_quad(vu0_sum4_own(vu0_square(turn), acc)))) * 0.5f;
	if (at_once) {
		quat_of_sine(-half);
	} else {
		OrganicDeltSpeed(speed, half, 0.00058177643f, 0.00058177643f, 0.052359883f);
		quat_of_sine(-*speed);
	}
	{
		s128 x, y, z;

		vu0_quat_rows_held(rows, turn, acc);
		x = camera_view_axes[0];
		y = camera_view_axes[1];
		z = camera_view_axes[2];
		row = vu0_turn_row(x, rows[0], rows[1], rows[2], acc);
		camera_view_axes[0] = row;
		camera_view_axes[1] = vu0_turn_row(y, rows[0], rows[1], rows[2], acc);
		camera_view_axes[2] = vu0_turn_row(z, rows[0], rows[1], rows[2], acc);
	}
}
