// GAME_EXTRA_FLAGS: -mvu0-use-vf0-vf5
// SPDX-License-Identifier: GPL-3.0-only
/*
 * Adapted on 2027-01-02 from OpenRAC rac4-decomp contributors.
 * https://github.com/OpenRAC/rac4-decomp/tree/edeadfc0501c3dcebb85f47b45071e6ea7ea41cd
 * src/game/moby/moby_update_held_moby.c
 * ProjectRYNO types, symbol bindings, vector helpers and boot section layout. See drawCamera.LICENSE.
 */
#include "motionVector.h"

typedef struct motionModel {
	/* 0x00 */ u8 pad0[0x24];
	/* 0x24 */ f32 scale;
} motionModel_t;

typedef struct motionMoby {
	/* 0x00 */ u8 pad0[0x10];
	/* 0x10 */ s128 position;
	/* 0x20 */ u8 pad20[4];
	/* 0x24 */ motionModel_t *class_data;
	/* 0x28 */ u8 pad28[0xc];
	/* 0x34 */ u16 mode_flags;
	/* 0x36 */ u8 pad36[0x12];
	/* 0x48 */ f32 anim_speed;
	/* 0x4c */ u8 pad4C[0x24];
	/* 0x70 */ f32 scale;
	/* 0x74 */ u8 pad74[0x4c];
	/* 0xc0 */ s128 basis[3];
} motionMoby_t;

typedef struct motionAttachment {
	/* 0x00 */ u8 pad0[0x32];
	/* 0x32 */ u8 jump_state;
	/* 0x33 */ u8 pad33[0x29];
	/* 0x5c */ motionMoby_t *held_moby;
	/* 0x60 */ s32 held_joint;
	/* 0x64 */ u8 pad64[0x6c];
	/* 0xd0 */ f32 move_yaw;
	/* 0xd4 */ f32 facing_yaw;
} motionAttachment_t;

extern f32 FastSubRots(f32, f32);
extern void GetMobyJointMatrix(motionMoby_t *, s32, s128 *);
extern void GetMobyAmbientLights(motionMoby_t *, s32 *, s32 *, s32 *);
extern void SetMobyAmbientLights(motionMoby_t *, s32, s32, s32);

/* A vector scaled to length 1; a zero vector stays zero. */
static inline s128 unit_of(s128 v)
{
	s128 r = v;

	vu0_normalize(&r);
	return r;
}

/* The quaternion of a turn around an axis. */
static inline void axis_quat(s128 *quat, s128 axis, f32 angle)
{
	s128 unit = unit_of(axis);
	s32 vf15;
	s128 lanes = vu0_c60_apart(angle * 0.5f, vf15);
	*quat = vu0_sub_y_w(vu0_scale_xyz(unit, lanes), vu0_clear(), lanes);
}

/* A vector turned around an axis. */
static inline void turn_about(s128 *out, s128 in, s128 axis, f32 angle)
{
	s128 quat;
	axis_quat(&quat, axis, angle);
	*out = vu0_spin_back(in, vu0_scale(quat, vu0_root2_x()));
}

/* Cross product, up x side. */
static inline s128 cross(s128 up, s128 side)
{
	return vu0_cross_xyz(side, up, side);
}

/* Places the carried object at a joint of its owner, turned by an angle, and gives it the owner's scale and colour. */
GAME_SECTION(MB_MoveSystemUpdateAttach) void MB_MoveSystemUpdateAttach(motionMoby_t *owner, motionAttachment_t *motion)
{
	s128 m[4];
	s32 r, g, b;
	f32 angle;

	angle = FastSubRots(motion->facing_yaw, motion->move_yaw);
	GetMobyJointMatrix(owner, motion->held_joint, m);
	turn_about(&m[0], m[0], m[2], angle);
	m[1] = cross(m[2], m[0]);
	if (motion->held_moby->mode_flags & 0x8000) {
		m[1] = vu0_scale_xyz(m[1], vu0_const_x(0xbf800000));
	}
	motion->held_moby->position = m[3];
	{
		s128 *rows = motion->held_moby->basis;
		rows[0] = m[0];
		rows[1] = m[1];
		rows[2] = m[2];
	}
	motion->held_moby->scale = motion->held_moby->class_data->scale * (owner->scale / owner->class_data->scale);
	if (owner->mode_flags & 1) {
		motion->held_moby->mode_flags |= 1;
	} else {
		motion->held_moby->mode_flags &= 0xfffe;
	}
	GetMobyAmbientLights(owner, &r, &g, &b);
	SetMobyAmbientLights(motion->held_moby, r, g, b);
	if (motion->jump_state != 0) {
		motion->held_moby->anim_speed = owner->anim_speed;
	}
}
