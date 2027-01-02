// GAME_EXTRA_FLAGS: -mvu0-use-vf0-vf5
// SPDX-License-Identifier: GPL-3.0-only
// License text in ../drawCamera.LICENSE
/*
 * Adapted on 2027-01-02 from OpenRAC rac4-decomp contributors.
 * https://github.com/OpenRAC/rac4-decomp/tree/edeadfc0501c3dcebb85f47b45071e6ea7ea41cd
 * src/game/effects/eruption_dust_place_points.c
 * ProjectRYNO types, symbol bindings, vector helpers and boot section layout.
 */
#include "updateVector.h"

/* What a cloud of dust keeps: the plane it lies on, where it blows to and its points. */
typedef struct {
	/* 0x00 */ s128 v[10];
	/* 0xa0 */ f32 radius;
	/* 0xa4 */ u8 padA4[0x1a];
	/* 0xbe */ u8 moving;
} Vars;

typedef struct {
	/* 0x00 */ u8 pad00[0x10];
	/* 0x10 */ s128 position;
	/* 0x20 */ u8 pad20[0x8c];
	/* 0xac */ Vars *vars;
} Moby;

extern s128 ZeroVec __attribute__((section(".sbss")));
extern s128 CollOutputNormal[];
extern f32 MB_randRot(void);
extern f32 MB_randRange(f32, f32);
extern f32 GetGroundZ(s128, s32, s32, f32, f32);

/* A vector scaled to length 1, by value. */
static inline s128 unit_of(s128 v)
{
	s128 r;

	r = v;
	vu0_normalize(&r);
	return r;
}

/* The quaternion of a turn about a unit axis; x has the sine and the cosine of half the angle. */
static inline void quat_to(s128 *quat, const s128 *unit, const s128 *x)
{
	*quat = vu0_sub_y_w(vu0_scale_xyz(*unit, *x), vu0_clear(), *x);
}

/* The quaternion of a turn about an axis. */
static inline void axis_quat(s128 *quat, s128 axis, f32 angle)
{
	s128 unit = unit_of(axis);
	s32 vf15;
	s128 lanes = vu0_c60_apart(angle * 0.5f, vf15);

	quat_to(quat, &unit, &lanes);
}

/* A vector turned about an axis. */
static inline void spin_to(s128 *out, const s128 *v, const s128 *quat)
{
	*out = vu0_spin_back(*v, vu0_scale_root2(*quat));
}

/* Turns a vector about an axis by an angle. */
static inline void turn_about(s128 *out, s128 in, s128 axis, f32 angle)
{
	s128 quat, v;

	axis_quat(&quat, axis, angle);
	v = in;
	spin_to(out, &v, &quat);
}

/* A point on a circle on the ground. */
static inline void polar_to(s128 *out, f32 length, f32 angle)
{
	f32 pair[2];
	s32 vf15;

	vu0_lanes_xy(vu0_call_c60(angle, vf15), pair);
	*out = vu0_set_x(*out, vu0_float_x(pair[0] * length));
	*out = vu0_set_y(*out, vu0_float_x(pair[1] * length));
}

/* The product of two vectors, as a number. */
static inline f32 dot(s128 a, s128 b)
{
	return vu0_stored_x(vu0_sum_lo_xyz(vu0_mul(a, b), vu0_ones()));
}

/* Retail saves $s4, which holds the word of the root of 2, with sq. The word is a 32-bit variable (its place in the
 * register order shows it), and GCC saves with sq only a register that an insn sets in a 128-bit mode: no C form gives both. */
void M7326_Init(Moby *moby) __attribute__((register_precision(s4, 128)));

/* Lays the eight points of a cloud of dust: around the moby on the ground, or in a fan towards the camera. */
GAME_SECTION(M7326_Init) void M7326_Init(Moby *moby)
{
	Vars *vars = moby->vars;
	s128 up;
	s128 aim;
	s128 offset;
	f32 half = vars->radius * 0.5f;
	f32 length;
	s128 *to;
	s32 i;

	if (vars->moving == 0) {
		f32 height = GetGroundZ(moby->position, 0, 0, 3.0f, 32.0f);

		up = unit_of(CollOutputNormal[0]);
		vars->v[0] = up;
		vars->v[0] = vu0_set_w(vars->v[0], vu0_w_float(height));
		for (i = 0; i < 8; i++) {
			f32 angle;

			length = i < 3 ? MB_randRange(0.0f, half) : MB_randRange(half, vars->radius);
			angle = MB_randRot();
			offset = 0;
			polar_to(&offset, length, angle);
			to = &vars->v[i];
			to[2] = vu0_add_xyz(offset, moby->position);
			to[2] = vu0_set_z(to[2], vu0_float_x(vu0_lane_w(vars->v[0])));
			to[2] = vu0_set_w(to[2], vu0_w_float(length));
		}
	} else {
		s128 position = moby->position;
		s128 camera = ZeroVec;
		s128 step;
		f32 height;

		step = vu0_sub_xyz(camera, position);
		height = dot(vars->v[0], step);
		step = vu0_scale_xyz(vars->v[0], vu0_float_x(height));
		position = vu0_add_xyz(position, step);
		step = position;
		camera = vu0_sub_xyz(camera, step);
		step = camera;
		aim = step;
		vu0_normalize(&aim);
		step = aim;
		vars->v[1] = aim;
		for (i = 0; i < 8; i++) {
			f32 angle;

			offset = 0;
			angle = MB_randRot();
			turn_about(&offset, step, vars->v[0], angle);
			length = i < 3 ? MB_randRange(0.0f, half) : MB_randRange(half, vars->radius);
			offset = vu0_scale_xyz(offset, vu0_float_x(length));
			to = &vars->v[i];
			to[2] = vu0_add_xyz(offset, moby->position);
			to[2] = vu0_set_w(to[2], vu0_w_float(length));
		}
	}
}
