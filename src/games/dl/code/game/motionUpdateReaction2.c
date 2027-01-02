// GAME_EXTRA_FLAGS: -mvu0-use-vf0-vf4 -ffast-math
// SPDX-License-Identifier: GPL-3.0-only
/*
 * Adapted on 2027-01-02 from OpenRAC rac4-decomp contributors.
 * https://github.com/OpenRAC/rac4-decomp/tree/edeadfc0501c3dcebb85f47b45071e6ea7ea41cd
 * src/game/moby/moby_step_jump.c
 * ProjectRYNO types, symbol bindings, vector helpers and boot section layout. See drawCamera.LICENSE.
 */
#include "motionVector.h"

typedef struct motionClip {
	/* 0x00 */ u8 f0;
	/* 0x01 */ u8 pad1;
	/* 0x02 */ u8 f2;
	/* 0x03 */ u8 pad3[9];
	/* 0x0c */ f32 fC;
} motionClip_t;

typedef struct motionSequence {
	/* 0x00 */ u8 pad0[0x18];
	/* 0x18 */ motionClip_t **f18;
} motionSequence_t;

typedef struct motionClass {
	/* 0x00 */ u8 pad0[0x48];
	/* 0x48 */ motionSequence_t *sequences[1];
} motionClass_t;

typedef struct motionMoby {
	/* 0x00 */ u8 pad0[0x10];
	/* 0x10 */ s128 position;
	/* 0x20 */ u8 pad20[4];
	/* 0x24 */ motionClass_t *class_data;
	/* 0x28 */ u8 pad28[0x48 - 0x28];
	/* 0x48 */ f32 anim_speed;
	/* 0x4c */ u8 pad4C[8];
	/* 0x54 */ u8 anim_id;
	/* 0x55 */ u8 anim_flags;
	/* 0x56 */ u8 pad56[0xbc - 0x56];
	/* 0xbc */ s16 class_id;
} motionMoby_t;

typedef struct motionMotion {
	/* 0x00 */ u8 pad0[0x30];
	/* 0x30 */ u8 f30;
	/* 0x31 */ u8 f31;
	/* 0x32 */ u8 f32_;
	/* 0x33 */ u8 pad33[0x5c - 0x33];
	/* 0x5c */ motionMoby_t *held_moby;
	/* 0x60 */ u8 pad60[0x78 - 0x60];
	/* 0x78 */ f32 f78;
	/* 0x7c */ u8 pad7C[0xcc - 0x7c];
	/* 0xcc */ f32 landing_speed;
	/* 0xd0 */ f32 move_yaw;
	/* 0xd4 */ f32 facing_yaw;
	/* 0xd8 */ f32 move_yaw_speed;
	/* 0xdc */ f32 facing_yaw_speed;
	/* 0xe0 */ u8 padE0[4];
	/* 0xe4 */ f32 ground_height;
	/* 0xe8 */ s32 ground_material;
	/* 0xec */ u8 padEC[4];
	/* 0xf0 */ s32 grounded_frames;
	/* 0xf4 */ s32 airborne_frames;
	/* 0xf8 */ f32 liquid_depth;
	/* 0xfc */ u8 padFC[0x120 - 0xfc];
	/* 0x120 */ s128 velocity;
} motionMotion_t;

typedef struct motionJump {
	/* 0x00 */ s32 flags;
	/* 0x04 */ u8 pad4[0xc];
	/* 0x10 */ u8 still_frames;
	/* 0x11 */ u8 pad11[3];
	/* 0x14 */ u8 phase;
	/* 0x15 */ u8 pad15[0x28 - 0x15];
	/* 0x28 */ f32 min_height;
	/* 0x2c */ f32 ground_deceleration;
	/* 0x30 */ s32 sinking_material_mask;
	/* 0x34 */ f32 rise_gravity;
	/* 0x38 */ f32 fall_gravity;
	/* 0x3c */ u8 pad3C[0x50 - 0x3c];
	/* 0x50 */ f32 apex_anim_time;
	/* 0x54 */ f32 landing_anim_time;
	/* 0x58 */ f32 air_drag;
	/* 0x5c */ u8 pad5C[4];
	/* 0x60 */ u16 f60;
} motionJump_t;

extern motionJump_t *MB_getReactVars(motionMoby_t *);
extern motionMotion_t *MB_GetMoveVars_2(motionMoby_t *);
extern f32 MobyMayaFrame(motionMoby_t *);
extern f32 MB_GetMoveDamper(motionMoby_t *);
extern f32 Delt(f32 *, f32, f32);
extern s32 MVE_Collision2(motionMoby_t *, motionMotion_t *, s32);
extern void OrganicDeltAng(f32 *, f32, f32 *, f32, f32, f32, s32);
extern void MVE_GetGroundInfo2(motionMoby_t *, motionMotion_t *, s128 *, f32);
extern s32 SolveQuad(f32 *, f32 *, f32, f32, f32);
extern f32 FastAddRots(f32, f32);
extern f32 FastArcTan(f32, f32);

static inline s128 length_xy(s128 v)
{
	s128 saved[2];
	s128 sum = vu0_sum_xy(vu0_mul(v, v));

	return vu0_sqrt_into(sum, saved, sum);
}

static inline s128 length_xyz(s128 v)
{
	s128 saved[2];
	s128 sum = vu0_sum_xyz(vu0_square(v), vu0_ones());

	return vu0_sqrt_into(sum, saved, sum);
}

static inline s128 square_xy(s128 v)
{
	s128 saved[2];

	saved[0] = vu0_sum_xy(vu0_square(v));
	return saved[0];
}

static inline f32 heading(s128 v)
{
	return FastAddRots(FastArcTan(vec_x(v), vec_y(v)), 3.1415927f);
}

/* Whether the moby has come down to the ground below it. */
static inline s32 touches(motionMoby_t *moby, motionMotion_t *motion)
{
	return vu0_lane_z(moby->position) <= motion->ground_height;
}

static inline s32 above(motionMoby_t *moby, motionMotion_t *motion)
{
	return vec_z(moby->position) - motion->f78 > motion->ground_height;
}

/* Slows the motion along the ground and stops it upwards. */
static inline void slow(motionMotion_t *motion, motionJump_t *jump)
{
	f32 speed;

	vu0_store_x(&speed, length_xy(motion->velocity));
	Delt(&speed, 0.0f, jump->ground_deceleration);
	motion->velocity = vu0_resize_xy(&motion->velocity, speed);
	motion->velocity = vu0_set_z(motion->velocity, vu0_const_x(0));
}

static inline void put_down(motionMoby_t *moby, motionMotion_t *motion)
{
	moby->position = vu0_set_z(moby->position, vu0_load_x(motion->ground_height));
}

static inline void put_on_ground(motionMoby_t *moby, motionMotion_t *motion)
{
	moby->position = vu0_set_z(moby->position, vu0_float_x(motion->ground_height));
}

static inline void move_by(motionMoby_t *moby, s128 step)
{
	moby->position = vu0_add_xyz(moby->position, step);
}

static inline s32 outside(s128 v, f32 floor)
{
	s32 out = 0;

	if (vec_z(v) < floor || vec_x(v) < 2.0f || vec_x(v) > 1021.0f || vec_y(v) < 2.0f || vec_y(v) > 1021.0f || vec_z(v) < 2.0f
		|| vec_z(v) > 1021.0f) {
		out = 1;
	}
	return out;
}

static inline s32 has(motionJump_t *jump, s32 flag)
{
	return jump->flags & flag;
}

/* Moves a jumping moby by one tick (gravity, turning, ground, animation rate) and returns bits
   saying why the jump ended: 1 destroy, 2 ended, 4 touched down or was pushed. */
GAME_SECTION(MB_UpdateReaction_2) s32 MB_UpdateReaction_2(motionMoby_t *moby)
{
	motionJump_t *reaction;
	motionMotion_t *motion;
	motionClip_t *clip;
	s32 result = 0;
	f32 time;
	f32 rate;
	f32 speed;
	f32 amount;
	f32 left;
	f32 limit;
	s128 step;

	reaction = MB_getReactVars(moby);
	if (!reaction) {
		return 2;
	}
	motion = MB_GetMoveVars_2(moby);
	if (!motion) {
		return 2;
	}
	clip = *moby->class_data->sequences[moby->anim_id]->f18;
	time = MobyMayaFrame(moby);
	if (motion->f32_ >= 5) {
		if (reaction->f60) {
			return 3;
		}
		if (!clip) {
			return 3;
		}
		if (clip->f0 < 5) {
			return 3;
		}
	}
	if (MB_GetMoveDamper(moby) == 0.0f) {
		moby->anim_speed = 0.0f;
		if (motion->held_moby) {
			motion->held_moby->anim_speed = 0.0f;
		}
		return 2;
	}
	if ((motion->f30 || motion->f32_ >= 5) && motion->f32_ >= 3) {
		f32 pull = reaction->phase == 0 ? reaction->rise_gravity : reaction->fall_gravity;

		motion->velocity = vu0_sub_z(motion->velocity, vu0_float_x(pull));
	}
	vu0_store_here(speed, length_xy(motion->velocity));
	amount = 0.016666668f;
	limit = reaction->air_drag;
	if (reaction->phase >= 2) {
		amount = 0.0f;
	}
	Delt(&speed, amount, limit);
	motion->velocity = vu0_resize_xy(&motion->velocity, speed);
	if (MVE_Collision2(moby, motion, 1)) {
		result = 4;
		motion->velocity = vu0_min_z(motion->velocity, vu0_float_x(clip->fC * 0.016666668f));
	}
	move_by(moby, motion->velocity);
	if (motion->f32_ >= 3) {
		f32 yaw;

		if (vu0_read_x(square_xy(motion->velocity)) > 0.00027777781f) {
			yaw = heading(motion->velocity);
		} else {
			yaw = motion->facing_yaw;
		}
		OrganicDeltAng(&motion->move_yaw, yaw, &motion->move_yaw_speed, 0.013962635f, 0.013962635f, 12.566371f, 0);
		OrganicDeltAng(&motion->facing_yaw, yaw, &motion->facing_yaw_speed, 0.013962635f, 0.013962635f, 12.566371f, 0);
	}
	MVE_GetGroundInfo2(moby, motion, &moby->position, 0.0f);
	rate = moby->anim_speed;
	if (reaction->apex_anim_time >= 0.0f) {
		switch (reaction->phase) {
		case 0:
			amount = fabsf(vu0_lane_z(motion->velocity) / reaction->rise_gravity);
			if (amount > 2.0f) {
				left = (reaction->apex_anim_time - time) * 2.0f;
				rate = left / amount;
			} else {
				rate = 1.0f;
			}
			if (vu0_lane_z(motion->velocity) < 0.0f) {
				reaction->phase = 1;
			}
			break;
		case 1:
			if (reaction->landing_anim_time <= time) {
				rate = 0.0f;
			} else {
				f32 first, second;
				f32 half = reaction->fall_gravity * -0.5f;
				s32 roots = SolveQuad(&first, &second, half, vu0_lane_z(motion->velocity) - half, vu0_lane_z(moby->position) - motion->ground_height);

				amount = 60.0f;
				if (roots > 0 && first > 0.0f && first < amount) {
					amount = first;
				}
				amount = amount < 0.0001f ? 0.0001f : amount;
				left = (reaction->landing_anim_time - time) * 2.0f;
				rate = left / amount;
				rate = rate > 2.0f ? 2.0f : rate;
				rate = rate < 0.0f ? 0.0f : rate;
			}
			if (motion->ground_height > 0.0f && (u8)touches(moby, motion)) {
				reaction->phase = 2;
				result |= 4;
				put_down(moby, motion);
				motion->landing_speed = vec_z(motion->velocity) * 1.5f;
				slow(motion, reaction);
			}
			if (vu0_lane_z(motion->velocity) < -0.5f) {
				result |= 2;
			}
			break;
		case 2:
			rate = 1.0f;
			if ((u8)above(moby, motion)) {
				result |= 2;
			} else {
				put_on_ground(moby, motion);
				vu0_store_x(&motion->landing_speed, length_xyz(motion->velocity));
				slow(motion, reaction);
			}
			if ((moby->anim_flags & 2) || (clip && clip->f2 && clip->f2 <= time)) {
				result |= 2;
			}
			break;
		}
	} else {
		if (motion->ground_height > 0.0f && (u8)touches(moby, motion)) {
			reaction->phase = 2;
			result |= 4;
			put_down(moby, motion);
			motion->landing_speed = vec_z(motion->velocity) * 1.5f;
			slow(motion, reaction);
		}
		if ((moby->anim_flags & 2) || (clip && clip->f2 && clip->f2 <= time)) {
			result |= 2;
		}
	}
	rate = rate > 10.0f ? 10.0f : rate;
	rate = rate < 0.0f ? 0.0f : rate;
	Delt(&moby->anim_speed, rate, 0.2f);
	if (outside(moby->position, reaction->min_height)) {
		result |= 3;
	}
	step = motion->velocity;
	if (has(reaction, 2) && (result & 4) && vec_z(step) <= 0.0f) {
		result |= 2;
	}
	if ((result & 2) && (has(reaction, 1) || has(reaction, 2))) {
		result |= 1;
	}
	if (motion->ground_material >= 0 && ((reaction->sinking_material_mask >> motion->ground_material) & 1) && motion->liquid_depth > 0.0f && moby->class_id != 0x268b) {
		result |= 3;
	}
	if (vu0_read_x(length_xy(step)) < 0.018333334f) {
		reaction->still_frames++;
		if (reaction->still_frames >= 60) {
			reaction->still_frames = 60;
			if (reaction->flags & 1) {
				result |= 3;
			} else {
				result |= 2;
			}
		}
	} else {
		reaction->still_frames = 0;
	}
	motion->grounded_frames = 0;
	motion->airborne_frames++;
	return result;
}
