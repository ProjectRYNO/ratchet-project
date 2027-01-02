// GAME_EXTRA_FLAGS: -mvu0-use-vf0-vf7 -ffast-math
// SPDX-License-Identifier: GPL-3.0-only
/*
 * Adapted on 2027-01-02 from OpenRAC rac4-decomp contributors.
 * https://github.com/OpenRAC/rac4-decomp/tree/edeadfc0501c3dcebb85f47b45071e6ea7ea41cd
 * src/game/moby/moby_mover_update.c
 * ProjectRYNO types, symbol bindings, vector helpers and boot section layout. See drawCamera.LICENSE.
 */
#include "motionVector.h"

typedef struct motionMoby {
	/* 0x00 */ u8 pad00[0x10];
	/* 0x10 */ s128 pos;
	/* 0x20 */ u8 pad20[0xbc - 0x20];
	/* 0xbc */ s16 cls;
	/* 0xbe */ u8 padBE[0xf0 - 0xbe];
	/* 0xf0 */ s128 fF0;
} motionMoby_t;

typedef struct motionPlayerPad {
	/* 0x00 */ u8 pad00[0x25cc];
	/* 0x25cc */ s32 hero_state;
	/* 0x25d0 */ u8 pad25D0[4];
} motionPlayerPad_t;

typedef struct motionPlayer {
	/* 0x00 */ u8 pad00[0x2ec];
	/* 0x2ec */ motionMoby_t *f2EC;
	/* 0x2f0 */ u8 pad2F0[0x25cc - 0x2f0];
	/* 0x25cc */ s32 state;
} motionPlayer_t;

typedef struct motionMover {
	/* 0x00 */ s32 flags;
	/* 0x04 */ s32 state;
	/* 0x08 */ u16 f08;
	/* 0x0a */ u8 pad0A[2];
	/* 0x0c */ s32 changed;
	/* 0x10 */ f32 step_up_height;
	/* 0x14 */ f32 max_drop_height;
	/* 0x18 */ s32 blocked_ground_mask;
	/* 0x1c */ u8 pad1C[4];
	/* 0x20 */ s16 stuck_frames;
	/* 0x22 */ s16 path_fail_count;
	/* 0x24 */ f32 gravity;
	/* 0x28 */ f32 max_slope;
	/* 0x2c */ u8 pad2C[0x32 - 0x2c];
	/* 0x32 */ u8 jump_state;
	/* 0x33 */ u8 pad33[0x40 - 0x33];
	/* 0x40 */ void *f40;
	/* 0x44 */ s32 f44;
	/* 0x48 */ u8 pad48[0x50 - 0x48];
	/* 0x50 */ s32 f50;
	/* 0x54 */ void *platform_moby;
	/* 0x58 */ s32 f58;
	/* 0x5c */ u8 pad5C[0x70 - 0x5c];
	/* 0x70 */ s32 f70;
	/* 0x74 */ u8 pad74[4];
	/* 0x78 */ f32 f78;
	/* 0x7c */ f32 fall_speed;
	/* 0x80 */ u8 pad80[0x90 - 0x80];
	/* 0x90 */ f32 arrival_distance;
	/* 0x94 */ f32 slowdown_near_distance;
	/* 0x98 */ f32 full_speed_distance;
	/* 0x9c */ f32 approach_speed;
	/* 0xa0 */ f32 walk_max_speed;
	/* 0xa4 */ f32 sidestep_speed;
	/* 0xa8 */ f32 backward_speed;
	/* 0xac */ f32 flight_max_speed;
	/* 0xb0 */ f32 max_acceleration;
	/* 0xb4 */ u8 padB4[4];
	/* 0xb8 */ f32 wanted_speed;
	/* 0xbc */ f32 current_speed;
	/* 0xc0 */ f32 fC0;
	/* 0xc4 */ f32 turn_braking;
	/* 0xc8 */ f32 max_turn_speed;
	/* 0xcc */ f32 landing_speed;
	/* 0xd0 */ f32 move_yaw;
	/* 0xd4 */ f32 facing_yaw;
	/* 0xd8 */ f32 move_yaw_speed;
	/* 0xdc */ f32 facing_yaw_speed;
	/* 0xe0 */ f32 ground_slope;
	/* 0xe4 */ f32 ground_height;
	/* 0xe8 */ s32 ground_material;
	/* 0xec */ u8 padEC[4];
	/* 0xf0 */ s32 grounded_frames;
	/* 0xf4 */ s32 airborne_frames;
	/* 0xf8 */ u8 padF8[0x104 - 0xf8];
	/* 0x104 */ f32 speed_scale;
	/* 0x108 */ u8 pad108[0x114 - 0x108];
	/* 0x114 */ f32 target_yaw;
	/* 0x118 */ u8 pad118[8];
	/* 0x120 */ s128 velocity;
	/* 0x130 */ s128 stuck_check_position;
	/* 0x140 */ s128 ground_normal;
	/* 0x150 */ u8 pad150[0x10];
	/* 0x160 */ s128 target_position;
	/* 0x170 */ u8 pad170[0x20];
	/* 0x190 */ s128 nav_goal_position;
} motionMover_t;

typedef struct motionPath {
	/* 0x00 */ s128 pos;
} motionPath_t;

typedef struct motionVec {
	/* 0x00 */ s128 q;
} motionVec_t;

extern s32 worldUpdateTime;
extern motionPlayer_t *g_Hero[];
extern s128 CollOutputNormal;

extern motionMover_t *MB_GetMoveVars_2(void *);
extern motionPath_t *MB_GetNavigationVars(void *);
extern u8 MB_SetMoveElevation(s32, s32);
extern void MB_TrackMoby_OneFrame(void *, void *, s128, void *, s128 *, void *);
extern f32 FastArcTan(f32, f32);
extern f32 FastDiffRots(f32, f32);
extern f32 FastAddRots(f32, f32);
extern f32 FastSubRots(f32, f32);
extern f32 Lerp___dupe2(f32 a, f32 b, f32 t);
extern f32 OrganicDeltAng(f32 *pos, f32 target, f32 *vel, s32 mode, f32 step, f32 accel, f32 max_speed);
extern void NAVG_WpSetPos(u8 *, u8 *);
extern void NAVG_WpMovePos(u8 *, u8 *);
extern s32 NAVG_UpdateNavigationWpEasy(motionPath_t *, s128 *, s128 *);
extern void *MB_GetRoleVars(void *);
extern void NAVL_GetEffectorsOfType(s32 *, void *, s32, s32, s128 *, s32, s32, f32);
extern void NAVL_ProcessEffectors(s128 *, s128 *, s128 *, void *, s32, f32, f32, s32, s32);
extern s32 MVE_GetBoundArea(void *, void *);
extern s32 MB_IsPntInArea(s128, s32);
extern f32 GetGroundZ(s128, s32, void *, f32, f32);
extern s32 MVE_Collision2(void *, void *, s32);
extern void MVE_GetGroundInfo2(void *, void *, s128 *, f32);

static inline f32 len3sq(s128 v)
{
	s128 saved[1];
	s128 sum = vu0_sum_slot_xyz(vu0_square(v), vu0_ones(), &saved[0]);

	saved[0] = sum;
	return vu0_read_x(sum);
}

static inline f32 len2sq(s128 v)
{
	s128 saved[1];
	s128 sum = vu0_sum_xy(vu0_square(v));

	saved[0] = sum;
	return vu0_read_x(sum);
}

static inline f32 len3(s128 v)
{
	s128 saved[2];
	s128 root = vu0_sqrt(vu0_sum_slot_xyz(vu0_square(v), vu0_ones(), &saved[0]), saved);
	return vu0_read_x(root);
}

static inline f32 len2(s128 v)
{
	s128 saved[2];

	return vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_mul(v, v)), saved));
}

/* A vector scaled to a length; a zero vector stays zero. */
static inline s128 resize_down(s128 v, f32 length)
{
	s128 r, product, sum, scale;
	s128 saved[2];
	s32 bits;

	VU0_OP("vmaxw.xyzw %0, vf0, vf0w" : "=j"(sum));
	scale = vu0_move_x(length);
	r = vu0_copy(v);
	product = vu0_square(r);
	sum = vu0_sum_scheduled_xyz(product, sum);
	__asm__("qmfc2.ni %0, %1" : "=r"(bits) : "j"(sum));
	saved[0] = sum;
	VU0_OP("vrsqrt Q, %0x, %1x" : : "j"(scale), "j"(sum));
	if (bits) {
		VU0_OP("vwaitq\n\tvmove.xyzw %0, %1\n\tvmulq.xyz %0, %0, Q" : "=&j"(r) : "j"(v));
	} else {
		VU0_OP("vsub.xyz %0, vf0, vf0" : "=j"(r) : "0"(r));
	}
	return r;
}

static inline s128 dot_saved(s128 a, s128 b)
{
	s128 saved[1];
	s128 sum = vu0_reduce_scheduled_xyz(vu0_mul(a, b), vu0_ones());

	saved[0] = sum;
	return sum;
}

static inline s32 far2(s128 a, s128 b)
{
	s32 far = 0;

	if (fastAbs(vec_x(a) - vec_x(b)) < 0.5f && fastAbs(vec_y(a) - vec_y(b)) < 0.5f) {
	} else {
		far = 1;
	}
	return far;
}

static inline s32 less(f32 a, f32 b)
{
	return a < b;
}

static inline s128 root3(s128 v)
{
	s128 saved[2];
	s32 acc;

	v = vu0_square(v);
	v = vu0_sum_acc(v, vu0_ones(), acc);
	VU0_OP("vsqrt Q, %1x\n\tsqc2 %1, %0" : "=m"(saved[0]) : "j"(v));
	VU0_OP("vwaitq" : : );
	VU0_OP("vaddq.x %0, vf0, Q" : "+j"(v));
	saved[1] = v;
	return v;
}

static inline void clear(s32 *n)
{
	*n = 0;
}

static inline f32 yaw(s128 v)
{
	return FastArcTan(vec_x(v), vec_y(v));
}

/* Moves a walking or flying moby toward a target for one frame: path following, turning, speed,
   gravity and ground checks. Mode 0 walks on the ground; nonzero moves in three dimensions.
   Returns 1 when it ran, 0 when the moby has no mover or is not due. */
GAME_SECTION(MB_Move_2) s32 MB_Move_2(motionMoby_t *moby, s128 target, f32 speed, f32 angle, s32 mode)
{
	s128 delta;
	s128 goal;
	s32 count;
	s128 next;
	motionVec_t probe;
	s32 hit;
	s32 too_high;
	motionMover_t *mover;
	motionPath_t *path;
	f32 old_speed;
	f32 oldDC;
	f32 oldD8;
	f32 old_wanted_speed;
	f32 heading;
	f32 max_speed;
	f32 heading_error;
	f32 target_distance;
	f32 goal_distance;
	s32 i;
	s32 stuck;
	s32 leaves_area;
	s32 dir;
	s32 block;
	s32 low;
	s32 below_ground;
	s32 area_index;

	mover = MB_GetMoveVars_2(moby);
	if (mover == 0) {
		return 0;
	}
	if (mover->jump_state != 0) {
		return 0;
	}
	if (!(mover->f70 < worldUpdateTime)) {
		return 0;
	}
	if (mover->state & 0x100000) {
		return 0;
	}
	if (mover->state & 0x100) {
		return 0;
	}
	old_speed = mover->current_speed;
	oldDC = mover->facing_yaw_speed;
	oldD8 = mover->move_yaw_speed;
	old_wanted_speed = mover->wanted_speed;

	if (mode != 0) {
		MB_SetMoveElevation((s32)moby, 0);
	} else if (mover->platform_moby != 0) {
		MB_TrackMoby_OneFrame(moby, mover->platform_moby, moby->pos, &moby->fF0, &moby->pos, &moby->fF0);
	}

	if (mover->flags & 0x10000) {
		motionPlayer_t *p;

		for (i = 0, p = g_Hero[0]; i < 10; p = g_Hero[++i]) {
			motionMoby_t *o;

			if (p != 0 && p->state == 0x37 && (o = p->f2EC) != 0 && o->cls == 0x2075) {
				s128 center = *(s128 *)&o->pos;

				if (len3sq(vu0_sub_xyz(target, center)) < 9.0f) {
					target = vu0_add_xyz(center, vu0_resize_copy(vu0_sub_xyz(moby->pos, center), 3.0f));
				}
			}
		}
	}

	{
	s32 buf[32];

	mover->target_position = target;
	mover->target_yaw = angle;
	path = MB_GetNavigationVars(moby);
	if ((mover->flags & 8) && path != 0) {
		if ((worldUpdateTime & 0xf) == (((s32)moby >> 8) & 0xf)) {
			s128 *leaves_area = &mover->nav_goal_position;

			if (64.0f < len3sq(vu0_sub_xyz(*leaves_area, target))) {
				NAVG_WpSetPos((u8 *)leaves_area, (u8 *)&target);
			} else {
				NAVG_WpMovePos((u8 *)leaves_area, (u8 *)&target);
			}
		}
		if ((worldUpdateTime & 1) == (((s32)moby >> 8) & 1)) {
			if (NAVG_UpdateNavigationWpEasy(path, &moby->pos, &mover->nav_goal_position) == 2) {
				if ((mover->path_fail_count += 2) >= 8) {
					mover->state |= 0x400;
				}
			} else {
				mover->path_fail_count = 0;
				mover->state &= ~0x400;
			}
		}
		if (mover->path_fail_count == 0) {
			s128 off = vu0_sub_xyz(path->pos, target);

			if (len2sq(off) < 4.0f) {
				goal = target;
			} else {
				goal = path->pos;
			}
			if (FastDiffRots(angle, FastArcTan(vec_x(target) - vec_x(moby->pos), vec_y(target) - vec_y(moby->pos))) < 0.0174532925f) {
				angle = FastArcTan(vec_x(goal) - vec_x(moby->pos), vec_y(goal) - vec_y(moby->pos));
			}
		} else {
			goal = target;
		}
		if (mover->flags & 0x80000) {
			s128 z = vu0_float_x(vu0_lane_z(target));

			VU0_OP("vminix.z %0, %0, %1x" : "+j"(goal) : "j"(z));
		}
	} else {
		goal = target;
	}

	if (mover->flags & 0x10) {
		void **r = (void **)MB_GetRoleVars(moby);

		if (mover->f40 != 0) {
			NAVL_ProcessEffectors(&delta, &goal, &moby->pos, mover->f40, mover->f44, 0.0f, 2.0f, mover->f58, mode);
		} else if (r != 0 && *r != 0) {
			NAVL_ProcessEffectors(&delta, &goal, &moby->pos, (u8 *)*r + 0x10, *(s32 *)((u8 *)*r + 0xc), 0.0f, 2.0f, mover->f58, mode);
		} else {
			clear(&count);
			NAVL_GetEffectorsOfType(&count, buf, 0x20, mover->f08, &moby->pos, 0, 0, 16.0f);
			NAVL_ProcessEffectors(&delta, &goal, &moby->pos, buf, count, 0.0f, 2.0f, mover->f58, mode);
		}
	} else {
		delta = vu0_sub_xyz(goal, moby->pos);
		if (mode == 0) {
			delta = vu0_set_z(delta, vu0_const_x(0));
		}
	}

	}
	heading = angle;
	max_speed = speed;
	if (mode == 0) {
		max_speed = mover->walk_max_speed;
		if (((0.0f < mover->wanted_speed || (mover->state & 8)) && !(mover->state & 4)) || 0.0f < mover->current_speed) {
			if (0.0f < mover->current_speed) {
				heading = yaw(mover->velocity);
			} else {
				heading = yaw(delta);
			}
		} else if (0.0f < __builtin_fabsf(mover->move_yaw_speed) || 0.34906584f < FastDiffRots(mover->move_yaw, angle)) {
			heading = angle;
		} else {
			heading = mover->move_yaw;
		}
		heading_error = FastDiffRots(heading, angle);
		if (1.2217305f < heading_error && heading_error < 2.3561945f && (mover->state & 2)) {
			if (FastSubRots(heading, angle) < 0.0f) {
				heading = FastAddRots(heading, 1.5707964f);
			} else {
				heading = FastSubRots(heading, 1.5707964f);
			}
			max_speed = mover->sidestep_speed;
		}
		if (2.3561945f <= heading_error && (mover->state & 1)) {
			heading = FastAddRots(heading, 3.1415927f);
			max_speed = mover->backward_speed;
		}
	}

	if (moby->cls != 0x242c && moby->cls != 0x24b7) {
		f32 turn = FastDiffRots(mover->move_yaw, heading);

		if ((mover->flags & 0x100) || mode != 0 || turn < 0.08726646f) {
			mover->state &= ~8;
		} else if (1.5707964f < turn) {
			mover->state |= 8;
		}
	}

	if (mode != 0) {
		goal_distance = len3(vu0_sub_xyz(moby->pos, goal));
	} else {
		goal_distance = len2(vu0_sub_xyz(moby->pos, goal));
	}
	if (mode != 0) {
		target_distance = len3(vu0_sub_xyz(moby->pos, target));
	} else {
		target_distance = len2(vu0_sub_xyz(moby->pos, target));
	}
	if (target_distance < mover->arrival_distance) {
		mover->state = (mover->state & ~8) | 4;
	} else {
		mover->state &= ~4;
	}
	if (goal_distance < mover->arrival_distance) {
		mover->wanted_speed = 0.0f;
	} else if (mover->state & 8) {
		mover->wanted_speed = 0.0f;
		mover->state &= ~4;
	} else if (mover->full_speed_distance <= goal_distance) {
		mover->wanted_speed = mode ? mover->flight_max_speed : mover->walk_max_speed;
	} else if (mover->slowdown_near_distance <= goal_distance) {
		f32 t = (goal_distance - mover->slowdown_near_distance) / (mover->full_speed_distance - mover->slowdown_near_distance);

		mover->wanted_speed = Lerp___dupe2(mover->approach_speed, mode ? mover->flight_max_speed : mover->walk_max_speed, t);
	} else if (mover->arrival_distance <= goal_distance) {
		mover->wanted_speed = mover->approach_speed;
	}
	{
		f32 t = mover->wanted_speed > speed ? speed : mover->wanted_speed;

		t = t > max_speed ? max_speed : t;
		mover->wanted_speed = t;
		if (0.0f < t) {
			mover->state &= ~4;
		}
	}

	if (moby->cls != 0x242c && moby->cls != 0x24b7) {
		f32 opposite = FastAddRots(3.1415927f, mover->facing_yaw);
		f32 a = FastSubRots(mover->move_yaw, opposite);
		f32 b = FastSubRots(heading, opposite);

		dir = 0;
		if (a * b < 0.0f) {
			dir = 1;
			if (0.0f < FastSubRots(mover->move_yaw, mover->facing_yaw)) {
				dir = -1;
			}
		}
		if (fastAbs(OrganicDeltAng(&mover->move_yaw, heading, &mover->move_yaw_speed, dir, mover->fC0, mover->turn_braking, mover->max_turn_speed * mover->speed_scale)) < 0.0174532925f && mover->move_yaw_speed < mover->turn_braking) {
			mover->move_yaw = heading;
			mover->move_yaw_speed = 0.0f;
		}
		if (fastAbs(OrganicDeltAng(&mover->facing_yaw, angle, &mover->facing_yaw_speed, 0, mover->fC0, mover->turn_braking, mover->max_turn_speed * mover->speed_scale)) < 0.0174532925f && mover->facing_yaw_speed < mover->turn_braking) {
			mover->facing_yaw = angle;
			mover->facing_yaw_speed = 0.0f;
		}
	}

	if (mover->grounded_frames != 0 || mode != 0) {
		s128 accel;
		s128 clamped;
		f32 len = len3(delta);

		if (0.0f < len) {
			f32 k = mover->wanted_speed * mover->speed_scale / len;

			delta = vu0_scale_xyz(delta, vu0_float_x(k));
		}
		accel = vu0_copy(vu0_sub_xyz(delta, mover->velocity));
		clamped = vu0_copy(accel);
		len = len3(clamped);
		if (mover->max_acceleration < len) {
			f32 k = mover->max_acceleration / len;

			clamped = vu0_scale_xyz(vu0_copy(accel), vu0_float_x(k));
		}
		if (mode == 0 && mover->ground_slope > mover->max_slope) {
			s128 n;
			s128 down = vu0_pack(vu0_xy_zero(), vu0_zw_const(0xbf800000));
			f32 nz;

			{
				s128 *unit = &n;

				n = mover->ground_normal;
				vu0_normalize(unit);
			}
			nz = vec_z(n);
			nz = nz * nz;
			down = vu0_sub_xyz(down, vu0_scale_xyz(n, dot_saved(down, n)));
			{
				f32 g = mover->gravity * 0.00027777778f;
				f32 t = mover->fall_speed - g * (1.0f - nz);

				mover->fall_speed = t < mover->walk_max_speed ? mover->walk_max_speed : t;
			}
			clamped = vu0_add_xyz(clamped, resize_down(down, mover->fall_speed));
		}
		mover->velocity = vu0_add_xyz(mover->velocity, clamped);
		mover->current_speed = len3(mover->velocity);
		if (mode == 0 && mover->ground_slope <= mover->max_slope && mover->walk_max_speed < mover->current_speed) {
			f32 ratio = mover->walk_max_speed / mover->current_speed;

			mover->current_speed = mover->walk_max_speed;
			mover->velocity = vu0_scale_xyz(mover->velocity, vu0_float_x(ratio));
		}
	} else {
		mover->fall_speed = mover->fall_speed + mover->gravity * 0.00027777778f;
		mover->velocity = vu0_set_z(mover->velocity, vu0_float_x(-mover->fall_speed));
		{
			vu0_store_x(&mover->current_speed, root3(mover->velocity));
		}
	}

	stuck = 0;
	if (!(mover->flags & 0x400)) {
		f32 half = mover->current_speed * 0.5f;

		if (MVE_Collision2(moby, mover, 0) != 0 && mover->current_speed < half) {
			stuck = 1;
		}
	}

	if (!(mover->flags & 0x800)) {
		if (0.0f < mover->current_speed || mover->platform_moby != 0 || mover->f50 != 0 || mover->grounded_frames < 4) {
			{
				s128 step = *(s128 *)&mover->velocity;

				probe.q = vu0_add_xyz(moby->pos, step);
			}
			{
				s128 step = vu0_resize_copy(*(s128 *)&mover->velocity, mover->f78 * 0.5f);

				next = vu0_add_xyz(moby->pos, step);
			}
			MVE_GetGroundInfo2(moby, mover, &next, 0.0f);
			hit = 0;
			if (mode == 0 && mover->grounded_frames != 0 && !(mover->flags & 0x80) && mover->ground_material >= 0) {
				hit = (mover->blocked_ground_mask >> mover->ground_material) & 1;
			}
			too_high = 0;
			{
				if (mode == 0 && mover->grounded_frames != 0 && (mover->flags & 2) && mover->ground_height < vec_z(moby->pos) - mover->max_drop_height) {
					too_high = 1;
				}
				low = 0;
				if (mode == 0 && mover->grounded_frames != 0 && (mover->flags & 2) && mover->ground_slope > mover->max_slope && mover->ground_height < vec_z(moby->pos)) {
					low = 1;
				}
				block = low;
				below_ground = vu0_lane_z(moby->pos) + mover->step_up_height < mover->ground_height;
				area_index = MVE_GetBoundArea(moby, mover);
				leaves_area = 0;
				if (area_index != -1 && MB_IsPntInArea(moby->pos, area_index) != 0) {
					leaves_area = MB_IsPntInArea(probe.q, area_index) == 0;
				}
			}
			if (low) {
				s128 step = vu0_resize_copy(*(s128 *)&mover->velocity, mover->f78);
				s128 p = vu0_add_xyz(moby->pos, step);
				f32 ground = GetGroundZ(p, 0, moby, mover->step_up_height + 0.1f, 32.0f);
				s32 flag = 0;

				if (((f32 *)&moby->pos)[2] + mover->step_up_height < ground) {
					flag = 1;
				} else if (ground < ((f32 *)&moby->pos)[2] - mover->max_drop_height) {
					flag = 1;
				} else {
					if (mover->max_slope < FastArcTan(vec_z(CollOutputNormal), len2(CollOutputNormal))) {
						flag = 1;
					}
				}
				block = flag;
			}
			if (hit != 0 || too_high != 0 || below_ground != 0 || block != 0 || leaves_area != 0) {
				mover->current_speed = 0.0f;
				mover->velocity = (s128)0;
				stuck = 1;
				MVE_GetGroundInfo2(moby, mover, &moby->pos, mover->current_speed);
			} else {
				moby->pos = probe.q;
				MVE_GetGroundInfo2(moby, mover, &probe.q, 0.0f);
			}
		}
	} else {
		{
			s128 step = *(s128 *)&mover->velocity;

			moby->pos = vu0_add_xyz(moby->pos, step);
		}
	}

	{
		f32 lift = 0.05f;
		u8 landed;

		if (mode != 0) {
			lift = 0.0f;
		}
		landed = less(mover->ground_height + lift, vec_z(moby->pos));
		if (landed) {
			mover->grounded_frames = 0;
			mover->landing_speed = 0.0f;
			mover->airborne_frames++;
		} else {
			moby->pos = vu0_set_z(moby->pos, vu0_float_x(mover->ground_height));
			mover->airborne_frames = 0;
			if (++mover->grounded_frames == 1) {
				mover->landing_speed = mover->fall_speed;
			} else {
				mover->landing_speed = 0.0f;
			}
			if (mover->ground_slope < mover->max_slope) {
				mover->fall_speed = 0.0f;
			}
		}
	}

	if (mode == 0 && !(mover->state & 0xc)) {
		if ((u8)far2(mover->stuck_check_position, moby->pos)) {
			mover->stuck_check_position = moby->pos;
			mover->stuck_check_position = vu0_set_w(mover->stuck_check_position, vu0_w_bits(0x3f800000));
		} else if ((u8)far2(goal, moby->pos)) {
			s128 q = vu0_add_w(mover->stuck_check_position, vu0_const_x(0xbcb60b61));

			mover->stuck_check_position = q;
			if (vec_w(q) <= 0.0f) {
				stuck = 1;
			}
		}
	}

	if (stuck) {
		if (++mover->stuck_frames >= 8) {
			mover->state |= 0x200;
		}
	} else {
		mover->stuck_frames = 0;
		mover->state &= ~0x200;
	}
	if (mover->grounded_frames == 1) {
		mover->state |= 0x800;
	}
	if (mover->current_speed != old_speed || mover->facing_yaw_speed != oldDC || mover->move_yaw_speed != oldD8 || mover->wanted_speed != old_wanted_speed || mover->grounded_frames == 1 || mover->airborne_frames == 1) {
		mover->changed = 1;
	}
	mover->state |= 0x100000;
	return 1;
}
