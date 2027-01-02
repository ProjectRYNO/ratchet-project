// GAME_EXTRA_FLAGS: -mvu0-use-vf0-vf2 -ffast-math
// SPDX-License-Identifier: GPL-3.0-only
/*
 * Adapted on 2027-01-02 from OpenRAC rac4-decomp contributors.
 * https://github.com/OpenRAC/rac4-decomp/tree/edeadfc0501c3dcebb85f47b45071e6ea7ea41cd
 * src/game/collision/moby_motion_find_ground.c
 * ProjectRYNO types, symbol bindings, vector helpers and boot section layout. See drawCamera.LICENSE.
 */
#include "moveVector.h"

typedef struct motionClass {
	/* 0x00 */ u8 pad0[0x10];
	/* 0x10 */ s32 collision;
} motionClass_t;

typedef struct motionMoby {
	/* 0x00 */ u8 pad0[0x24];
	/* 0x24 */ motionClass_t *f24;
	/* 0x28 */ u8 pad28[0x98 - 0x28];
	/* 0x98 */ s32 collision;
} motionMoby_t;

typedef struct motionMobyMotion {
	/* 0x00 */ s32 flags;
	/* 0x04 */ u8 pad4[0xc];
	/* 0x10 */ f32 f10;
	/* 0x14 */ f32 f14;
	/* 0x18 */ u8 pad18[4];
	/* 0x1c */ s32 f1C;
	/* 0x20 */ u8 pad20[0x12];
	/* 0x32 */ u8 f32;
	/* 0x33 */ u8 pad33[3];
	/* 0x36 */ u16 f36;
	/* 0x38 */ u8 pad38[0x54 - 0x38];
	/* 0x54 */ motionMoby_t *ground_moby;
	/* 0x58 */ u8 pad58[4];
	/* 0x5c */ motionMoby_t *f5C;
	/* 0x60 */ u8 pad60[0x78 - 0x60];
	/* 0x78 */ f32 radius;
	/* 0x7c */ u8 pad7C[0xe0 - 0x7c];
	/* 0xe0 */ f32 ground_slope;
	/* 0xe4 */ f32 ground_height;
	/* 0xe8 */ s32 ground_surface;
	/* 0xec */ s32 ground_frame;
	/* 0xf0 */ u8 padF0[4];
	/* 0xf4 */ s32 fF4;
	/* 0xf8 */ f32 fF8;
	/* 0xfc */ s32 fFC;
	/* 0x100 */ u8 pad100[0x40];
	/* 0x140 */ s128 ground_normal;
	/* 0x150 */ u8 pad150[0x20];
	/* 0x170 */ s128 hit_point;
	/* 0x180 */ s128 hit_normal;
} motionMobyMotion_t;

typedef struct motionCollisionHit {
	/* 0x00 */ u8 pad0[0x18];
	/* 0x18 */ motionMoby_t *moby;
	/* 0x1c */ u8 pad1C[4];
	/* 0x20 */ s128 point;
	/* 0x30 */ u8 pad30[0x10];
	/* 0x40 */ s128 normal;
} motionCollisionHit_t;

extern motionCollisionHit_t CollOutput;
extern s32 worldUpdateTime;
extern s32 MB_GetMoveReaction(void *);
extern s32 CollLine_Fix(s128 *, s128 *, s32, void *, s32);
extern s32 CollHotspot(void);
extern f32 FastArcTan(f32, f32);

static inline f32 length_xy(s128 v)
{
	s128 saved[2];
	s128 root = vu0_sqrt(vu0_sum_xy(vu0_mul(v, v)), saved);
	return vu0_read_x(root);
}

static inline f32 slope(s128 normal)
{
	return FastArcTan(vec_z(normal), length_xy(normal));
}

static inline s128 *hit_point(void)
{
	return &CollOutput.point;
}

static inline s128 *hit_normal(void)
{
	return &CollOutput.normal;
}

static inline motionMoby_t *hit_object(void)
{
	return CollOutput.moby;
}

static inline s128 up_axis(void)
{
	s128 axis[1];

	axis[0] = vu0_rotated_axis();
	return axis[0];
}

/* Keeps the height, object and slope of the last hit. */
static inline void set_ground(motionMobyMotion_t *m)
{
	m->ground_height = vu0_lane_z(*hit_point());
	m->ground_moby = hit_object();
	m->ground_slope = slope(*hit_normal());
	m->ground_normal = *hit_normal();
}

static inline f32 clamp(f32 x, f32 low, f32 high)
{
	x = x > high ? high : x;
	return x < low ? low : x;
}

/* Keeps the last hit and how deep it lies in the reach around the point: 1 at its centre, 0 at its edge. */
static inline void set_depth(motionMobyMotion_t *m, f32 z, s128 *pos)
{
	m->fF8 = 1.0f - fastAbs(z - (vu0_lane_z(*pos) + m->radius)) / m->radius;
	m->hit_normal = *hit_normal();
	m->hit_point = *hit_point();
	m->fF8 = clamp(m->fF8, 0.0f, 1.0f);
}

/* A collision mask with a kind of surface in its second byte. */
static inline s32 pick(s32 mask, s32 kind)
{
	return mask | (kind << 8);
}

/* Finds the ground, or the liquid over it, below a point and stores its height, slope and object. */
GAME_SECTION(MVE_GetGroundInfo2) void MVE_GetGroundInfo2(void *moby, motionMobyMotion_t *motion, s128 *pos, f32 height)
{
	s128 start, end;
	s32 mask;
	s32 solid;

	start = *pos;
	start = vu0_add_z(start, vu0_float_x(motion->f10 + 0.1f));
	if (height <= 0.0f) {
		if (motion->fF4 > 0 || MB_GetMoveReaction(moby)) {
			height = motion->f14 + 16.0f;
		} else {
			height = motion->f14 + 2.0f;
		}
	}
	end = *pos;
	end = vu0_sub_z(end, vu0_float_x(height));
	mask = 4;
	if (motion->f32 >= 3) {
		if (motion->flags & 0x4000) {
			mask |= 0x10;
		}
	} else if (motion->flags & 0x2000) {
		mask |= 0x10;
	}
	if (motion->flags & 0x200) {
		mask |= 2;
	}
	solid = 0;
	if (motion->f5C != 0) {
		solid = motion->f5C->collision != 0;
	}
	if (solid) {
		motion->f5C->collision = 0;
	}
	motion->f36++;
	motion->ground_moby = 0;
	motion->ground_surface = -1;
	motion->fF8 = 0.0f;
	if (CollLine_Fix(&start, &end, mask, moby, 0)) {
		s32 kind = CollHotspot();

		motion->ground_surface = kind;
		if ((motion->flags & 0x1000) && kind >= 0 && ((motion->f1C >> kind) & 1)) {
			motion->fFC = kind;
			set_depth(motion, vu0_lane_z(*hit_point()), pos);
			motion->f36++;
			if (CollLine_Fix(&start, &end, pick(mask | 0x20, kind), moby, 0)) {
				set_ground(motion);
			} else {
				motion->ground_moby = 0;
				motion->ground_slope = 0.0f;
				motion->ground_height = vu0_load_f((f32 *)&motion->hit_point + 2) - 0.2f;
				motion->ground_normal = up_axis();
			}
		} else if (motion->ground_surface == 14) {
			set_ground(motion);
			motion->fFC = motion->ground_surface;
			set_depth(motion, motion->ground_height + 0.2f, pos);
			motion->hit_point = vu0_add_z(motion->hit_point, vu0_const_x(0x3e4ccccd));
		} else {
			set_ground(motion);
			motion->fFC = -1;
			motion->fF8 = 0.0f;
		}
	} else {
		motion->ground_normal = 0;
		motion->ground_height = 0.0f;
		motion->ground_moby = 0;
		motion->ground_surface = -1;
		motion->fFC = -1;
		motion->ground_slope = 0.0f;
		motion->fF8 = 0.0f;
	}
	if (solid) {
		motion->f5C->collision = motion->f5C->f24->collision;
	}
	motion->ground_frame = worldUpdateTime;
}
