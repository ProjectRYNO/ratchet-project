// GAME_EXTRA_FLAGS: -mvu0-use-vf0-vf3 -fno-gcse
// SPDX-License-Identifier: GPL-3.0-only
/*
 * Adapted on 2027-01-02 from OpenRAC rac4-decomp contributors.
 * https://github.com/OpenRAC/rac4-decomp/tree/edeadfc0501c3dcebb85f47b45071e6ea7ea41cd
 * src/game/moby/moby_motion_update.c
 * ProjectRYNO types, symbol bindings, vector helpers and boot section layout. See drawCamera.LICENSE.
 */
#include "moveVector.h"

typedef struct motionTrack {
	/* 0x00 */ u8 pad00[5];
	/* 0x05 */ u8 kind;
} motionTrack_t;

typedef struct motionSequence {
	/* 0x00 */ u8 pad00[4];
	/* 0x04 */ motionTrack_t *f04;
} motionSequence_t;

typedef struct motionLayer {
	/* 0x00 */ u8 pad00[0x18];
	/* 0x18 */ motionSequence_t *f18;
} motionLayer_t;

typedef struct motionSkeleton {
	/* 0x00 */ u8 pad00[0x48];
	/* 0x48 */ motionLayer_t *layers[1];
} motionSkeleton_t;

typedef struct motionMoby {
	/* 0x00 */ u8 pad00[0x10];
	/* 0x10 */ s128 position;
	/* 0x20 */ u8 pad20[4];
	/* 0x24 */ motionSkeleton_t *class_data;
	/* 0x28 */ u8 pad28[0x31 - 0x28];
	/* 0x31 */ u8 f31;
	/* 0x32 */ u8 pad32[2];
	/* 0x34 */ u16 flags;
	/* 0x36 */ u8 pad36[0x54 - 0x36];
	/* 0x54 */ u8 layer;
	/* 0x55 */ u8 anim_flags;
	/* 0x56 */ u8 pad56[0xc0 - 0x56];
	/* 0xc0 */ s128 basis[3];
	/* 0xf0 */ f32 angle[2];
	/* 0xf8 */ f32 yaw;
	/* 0xfc */ f32 pad;
} motionMoby_t;

typedef struct motionFlagParts {
	/* 0x00 */ s32 low;
	/* 0x04 */ s32 high;
} motionFlagParts_t;

typedef union motionFlags {
	/* 0x00 */ u64 all;
	/* 0x00 */ motionFlagParts_t part;
} motionFlags_t;

typedef struct motionAttachment {
	/* 0x00 */ motionFlags_t flags;
	/* 0x08 */ u8 pad08[4];
	/* 0x0c */ s32 anim_dirty;
	/* 0x10 */ u8 pad10[0x2c - 0x10];
	/* 0x2c */ f32 f2C;
	/* 0x30 */ u8 pad30[2];
	/* 0x32 */ u8 jump_state;
	/* 0x33 */ u8 action;
	/* 0x34 */ u8 pad34;
	/* 0x35 */ u8 f35;
	/* 0x36 */ u8 pad36[0x5c - 0x36];
	/* 0x5c */ motionMoby_t *held;
	/* 0x60 */ u8 pad60[0x70 - 0x60];
	/* 0x70 */ s32 time;
	/* 0x74 */ u8 pad74[0xac - 0x74];
	/* 0xac */ f32 flight_max_speed;
	/* 0xb0 */ u8 padB0[0xcc - 0xb0];
	/* 0xcc */ f32 landing_speed;
	/* 0xd0 */ f32 move_yaw;
	/* 0xd4 */ f32 facing_yaw;
	/* 0xd8 */ u8 padD8[0xec - 0xd8];
	/* 0xec */ s32 ground_check_frame;
	/* 0xf0 */ u8 padF0[8];
	/* 0xf8 */ f32 liquid_depth;
	/* 0xfc */ u8 padFC[0x104 - 0xfc];
	/* 0x104 */ f32 speed_scale;
	/* 0x108 */ s16 speed_scale_frames;
	/* 0x10a */ u8 pad10A[0x120 - 0x10a];
	/* 0x120 */ s128 velocity;
	/* 0x130 */ u8 pad130[0x190 - 0x130];
	/* 0x190 */ s128 nav_goal_position;
} motionAttachment_t;

extern motionAttachment_t *MB_GetMoveVars_2(motionMoby_t *);
extern void MB_MoveSystemUpdateAction(motionMoby_t *, motionAttachment_t *);
extern void MB_MoveSystemUpdateReaction(motionMoby_t *, motionAttachment_t *);
extern void MVE_GetGroundInfo2(motionMoby_t *, motionAttachment_t *, s128 *, f32);
extern void MB_UpdateMoveEffects(motionMoby_t *);
extern void MB_SetMoveAnim(motionMoby_t *, motionAttachment_t *, motionMoby_t *);
extern void MB_StopAction_2(motionMoby_t *, u8, s32);
extern s32 MB_GetMoveElevation(motionMoby_t *);
extern s128 MB_GetLocalSpaceVector(motionMoby_t *, s128, const s128 *);
extern s128 GetVectorSphere(void *, f32, f32, f32);
extern void NormalizeColumns(s128 *);
extern void MB_MoveSystemUpdateAttach(motionMoby_t *, motionAttachment_t *);
extern void *MB_GetNavigationVars(motionMoby_t *);
extern void NAVG_ResetNavigationVars(void *, s128 *);
extern void NAVG_WpSetPos(s128 *, s128 *);
extern void NAVG_UpdateNavigationWpEasy(void *, s128 *, s128 *);
extern s32 worldUpdateTime;
extern s32 D_222010[2];

static inline s128 make_row(f32 x, f32 y, f32 z)
{
	return vu0_join(vu0_quad_floats(x, y), vu0_z_and_zero(z));
}

static inline void euler_basis(motionMoby_t *part, const f32 *angle)
{
	f32 sc[2];
	s32 vf15;
	f32 sx, cx, sy, cy, sz, cz, sxsy, cxsy;

	vu0_sin_cos(angle[0], sc, vf15);
	sx = sc[0];
	cx = sc[1];
	vu0_sin_cos(angle[1], sc, vf15);
	sy = sc[0];
	cy = sc[1];
	vu0_sin_cos(angle[2], sc, vf15);
	sz = sc[0];
	cz = sc[1];
	sxsy = sx * sy;
	cxsy = cx * sy;
	part->basis[0] = make_row(cy * cz, cz * sxsy + cx * sz, -cxsy * cz + sx * sz);
	part->basis[1] = make_row(-cy * sz, cx * cz - sxsy * sz, cz * sx + cxsy * sz);
	part->basis[2] = make_row(sy, -cy * sx, cx * cy);
}

static inline motionTrack_t *layer_track(motionMoby_t *moby)
{
	return moby->class_data->layers[moby->layer]->f18->f04;
}

static inline void level_out(f32 *angle)
{
	angle[0] = 0.0f;
	angle[1] = 0.0f;
}

static inline s128 cross(const s128 *a, const s128 *b)
{
	return vu0_cross_xyz(*b, *a, *b);
}

static inline s128 cross_up(const s128 *a)
{
	s128 up[1];

	up[0] = vu0_rotated_axis();
	return vu0_cross_xyz(*a, up[0], *a);
}

/* Runs a moby's movement once per frame: its action, jump, ground check, surface effects,
   animation choice, orientation, carried moby and path. Returns 0 if it has no motion data or
   already ran this frame. */
GAME_SECTION(MB_MoveSystemUpdate) s32 MB_MoveSystemUpdate(motionMoby_t *moby)
{
	motionAttachment_t *motion = MB_GetMoveVars_2(moby);

	if (motion == 0) {
		return 0;
	}
	if (motion->time >= worldUpdateTime) {
		return 0;
	}
	if (motion->action != 0 && !(motion->flags.part.high & 0x100)) {
		MB_MoveSystemUpdateAction(moby, motion);
	}
	if ((motion->flags.part.high & 0x30) && (moby->anim_flags & 2)) {
		motion->anim_dirty = 1;
	}
	if (motion->jump_state != 0 && !(motion->flags.part.high & 0x100)) {
		MB_MoveSystemUpdateReaction(moby, motion);
	}
	if (motion->ground_check_frame < worldUpdateTime) {
		MVE_GetGroundInfo2(moby, motion, &moby->position, 0.0f);
	}
	if (motion->liquid_depth > 0.0f || motion->landing_speed > 0.0f || (motion->flags.part.high & 0x80000)) {
		MB_UpdateMoveEffects(moby);
	}
	if (motion->anim_dirty != 0 && !(motion->flags.part.high & 0x100) && motion->f35 == 0) {
		s32 kind;
		motionTrack_t *track;

		MB_SetMoveAnim(moby, motion, moby);
		kind = motion->action;
		if (kind != 0 && layer_track(moby)->kind != kind) {
			if (motion->held != 0) {
				track = layer_track(motion->held);
			} else {
				track = layer_track(moby);
			}
			if (track->kind != kind) {
				MB_StopAction_2(moby, motion->action, 1);
			}
		}
	}
	if (!(motion->flags.part.low & 0x20000)) {
		if (motion->held != 0) {
			moby->yaw = motion->move_yaw;
			motion->held->yaw = motion->facing_yaw;
		} else {
			moby->yaw = motion->facing_yaw;
		}
	}
	if (MB_GetMoveElevation(moby) == 0 && (motion->flags.all & 0x10000040000) == 0x40000 && moby->f31 != 0) {
		s128 *basis = moby->basis;
		s128 step = MB_GetLocalSpaceVector(moby, motion->velocity, 0);

		moby->basis[0] = GetVectorSphere(D_222010, 1.0f, moby->yaw, -(vec_x(step) / motion->flight_max_speed) * motion->f2C);
		moby->basis[1] = cross_up(&moby->basis[0]);
		moby->basis[2] = cross(&moby->basis[0], &moby->basis[1]);
		NormalizeColumns(basis);
	} else {
		level_out(moby->angle);
		euler_basis(moby, moby->angle);
	}
	if (moby->flags & 0x8000) {
		moby->basis[1] = vu0_scale_xyz(moby->basis[1], vu0_const_x(0xbf800000));
	}
	if (motion->held != 0) {
		MB_MoveSystemUpdateAttach(moby, motion);
	}
	if ((motion->flags.part.low & 8) && (motion->flags.all & 0xc0000000000)) {
		void *path = MB_GetNavigationVars(moby);

		if (path != 0) {
			NAVG_ResetNavigationVars(path, &moby->position);
			NAVG_WpSetPos(&motion->nav_goal_position, &motion->nav_goal_position);
			NAVG_UpdateNavigationWpEasy(path, &moby->position, &motion->nav_goal_position);
		} else {
			motion->flags.part.low &= ~8;
		}
		motion->flags.part.high &= ~0x800;
	}
	if (motion->speed_scale_frames > 0) {
		if (--motion->speed_scale_frames == 0) {
			motion->anim_dirty = 1;
			motion->speed_scale = 1.0f;
		}
	}
	motion->time = worldUpdateTime;
	motion->flags.part.high &= ~0x100000;
	if (motion->f35 != 0) {
		motion->f35--;
	}
	if (motion->liquid_depth > 0.0f) {
		motion->flags.part.high |= 0x80000;
	} else {
		motion->flags.part.high &= ~0x80000;
	}
	return 1;
}
