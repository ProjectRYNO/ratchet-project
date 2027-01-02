// GAME_EXTRA_FLAGS: -mvu0-use-vf0-vf5 -ffast-math
// SPDX-License-Identifier: GPL-3.0-only
/*
 * Adapted on 2027-01-02 from OpenRAC rac4-decomp contributors.
 * https://github.com/OpenRAC/rac4-decomp/tree/edeadfc0501c3dcebb85f47b45071e6ea7ea41cd
 * src/game/collision/moby_motion_collide.c
 * ProjectRYNO types, symbol bindings, vector helpers and boot section layout. See drawCamera.LICENSE.
 */
#include "moveVector.h"

typedef struct motionClass {
	/* 0x00 */ u8 pad0[0x10];
	/* 0x10 */ s32 collision;
} motionClass_t;

typedef struct motionMoby {
	/* 0x00 */ u8 pad0[0x10];
	/* 0x10 */ s128 position;
	/* 0x20 */ u8 state;
	/* 0x21 */ u8 pad21[3];
	/* 0x24 */ motionClass_t *moby_class;
	/* 0x28 */ u8 pad28[0x98 - 0x28];
	/* 0x98 */ s32 collision;
} motionMoby_t;

typedef struct motionMobyMotion {
	/* 0x00 */ s32 flags;
	/* 0x04 */ u8 pad4[0xc];
	/* 0x10 */ f32 f10;
	/* 0x14 */ u8 pad14[8];
	/* 0x1c */ s32 f1C;
	/* 0x20 */ u8 pad20[0x12];
	/* 0x32 */ u8 f32;
	/* 0x33 */ u8 pad33[3];
	/* 0x36 */ u16 f36;
	/* 0x38 */ u8 pad38[0x4c - 0x38];
	/* 0x4c */ motionMoby_t *f4C;
	/* 0x50 */ motionMoby_t *hit_moby;
	/* 0x54 */ u8 pad54[8];
	/* 0x5c */ motionMoby_t *f5C;
	/* 0x60 */ u8 pad60[0x78 - 0x60];
	/* 0x78 */ f32 radius;
	/* 0x7c */ u8 pad7C[0xbc - 0x7c];
	/* 0xbc */ f32 fBC;
	/* 0xc0 */ u8 padC0[0xc];
	/* 0xcc */ f32 fCC;
	/* 0xd0 */ u8 padD0[0xf8 - 0xd0];
	/* 0xf8 */ f32 fF8;
	/* 0xfc */ s32 fFC;
	/* 0x100 */ u8 pad100[0x20];
	/* 0x120 */ s128 velocity;
	/* 0x130 */ u8 pad130[0x40];
	/* 0x170 */ s128 hit_point;
	/* 0x180 */ s128 hit_normal;
} motionMobyMotion_t;

typedef struct motionCollisionHit {
	/* 0x00 */ u8 pad0[0x18];
	/* 0x18 */ motionMoby_t *moby;
	/* 0x1c */ s32 f1C;
	/* 0x20 */ s128 point;
	/* 0x30 */ s128 f30;
	/* 0x40 */ s128 normal;
} motionCollisionHit_t;

typedef struct motionMobyReactionVars {
	/* 0x00 */ u8 pad0[0x2c];
	/* 0x2c */ f32 f2C;
} motionMobyReactionVars_t;

extern motionCollisionHit_t CollOutput;
extern s32 CollSphere_Fix(s128 *, f32, s32, motionMoby_t *);
extern s32 CollHotspot(void);
extern motionMobyReactionVars_t *MB_getReactVars(motionMoby_t *);
extern void MB_HeroOnlyCollOff(void);
extern void MB_HeroOnlyCollOn(void);

static inline f32 length(s128 v, s32 *acc)
{
	s128 saved[2];
	s128 root = vu0_sqrt(vu0_sum_acc(vu0_mul(v, v), vu0_ones(), *acc), saved);
	return vu0_read_x(root);
}

static inline f32 length_xy(s128 v)
{
	s128 saved[2];
	s128 root = vu0_sqrt(vu0_sum_xy(vu0_mul(v, v)), saved);
	return vu0_read_x(root);
}

static inline f32 dot(s128 a, s128 b, s32 *acc)
{
	s128 saved[1];
	saved[0] = vu0_sum_acc(vu0_mul(a, b), vu0_ones(), *acc);
	return vu0_read_x(saved[0]);
}

static inline s128 *hit_point(void)
{
	return &CollOutput.point;
}

static inline s128 *hit_place(void)
{
	return &CollOutput.f30;
}

static inline s128 *hit_normal(void)
{
	return &CollOutput.normal;
}

static inline f32 clamp(f32 x, f32 low, f32 high)
{
	x = x > high ? high : x;
	return x < low ? low : x;
}

/* A collision mask with a kind of surface in its second byte. */
static inline s32 pick(s32 mask, s32 kind)
{
	return mask | (kind << 8);
}

/* Keeps the last hit and how deep a ball around the point lies in its surface: 1 at its centre, 0 at its edge. */
static inline void set_depth(motionMobyMotion_t *b, s128 *at)
{
	s128 saved[3];
	s128 sum, root;
	f32 depth;
	s32 acc;

	sum = vu0_sum_acc(vu0_mul(vu0_sub_xyz(*at, *hit_point()), *hit_normal()), vu0_ones(), acc);
	saved[0] = sum;
	depth = vu0_read_x(sum);
	sum = vu0_sum_acc(vu0_mul(*hit_normal(), *hit_normal()), vu0_ones(), acc);
	root = vu0_sqrt(sum, saved + 1);
	b->fF8 = 1.0f - depth / vu0_read_x(root) / b->radius;
	b->hit_normal = *hit_normal();
	b->hit_point = *hit_point();
	b->fF8 = clamp(b->fF8, 0.0f, 1.0f);
}

/* A vector scaled to a length. */
static inline s128 resized(s128 v, f32 length)
{
	s128 saved[2];

	return vu0_resize_in(v, length, saved);
}

/* Moves a vector by another. */
static inline void add_to(s128 *v, s128 by)
{
	*v = vu0_add_xyz(*v, by);
}

/* Takes a vector from another. */
static inline void take_from(s128 *v, s128 by)
{
	*v = vu0_sub_xyz(*v, by);
}

/* The z of a vector in memory. */
static inline f32 z_of(const s128 *v)
{
	return vec_z(*v);
}

/* A vector in memory scaled to a length. */
static inline s128 resized_at(const s128 *v, f32 length)
{
	return vu0_resize_copy(vu0_from_quad(*v), length);
}

/* Moves a body by its velocity against what stands around it: slides along it, or is pushed out of it. Returns 1 if it was pushed. */
GAME_SECTION(MVE_Collision2) s32 MVE_Collision2(motionMoby_t *moby, motionMobyMotion_t *motion, s32 slide)
{
	s128 at;
	s32 mask;
	s32 result;
	s32 pushed;
	s32 i;

	motion->hit_moby = 0;
	if (motion->flags & 4) {
		MB_HeroOnlyCollOn();
	}
	if (motion->f5C != 0) {
		motion->f5C->collision = 0;
	}
	if (motion->f4C != 0) {
		if (motion->f4C->state == 0xfe) {
			motion->f4C = 0;
		} else if (motion->f4C->state == 0xfd) {
			motion->f4C = 0;
		} else {
			motion->f4C->collision = 0;
		}
	}
	mask = 4;
	if (motion->f32 >= 3) {
		if (motion->flags & 0x4000) {
			mask |= 0x10;
		}
	} else if (motion->flags & 0x2000) {
		mask |= 0x10;
	}
	if (motion->flags & 1) {
		mask |= 2;
	}
	result = 0;
	for (i = 0; i < 4; i++) {
		s32 kind;

		pushed = 0;
		at = vu0_add_xyz(motion->velocity, moby->position);
		at = vu0_add_z(at, vu0_float_x(motion->radius + motion->f10));
		motion->f36++;
		if (!CollSphere_Fix(&at, motion->radius, mask, moby)) {
			break;
		}
		kind = CollHotspot();
		if ((motion->flags & 0x1000) && !(mask & 0x20) && kind >= 0 && ((motion->f1C >> kind) & 1)) {
			motion->fFC = kind;
			set_depth(motion, &at);
			mask = pick(mask | 0x20, kind);
		} else if (slide) {
			s128 way = *hit_normal();
			s128 line, velocity, unit;
			f32 speed, reach;
			s32 acc;

			vu0_normalize(&way);
			line = way;
			velocity = motion->velocity;
			speed = dot(velocity, line, &acc);
			unit = line;
			reach = speed;
			if (reach < 0.0f) {
				if (z_of(&line) >= 0.707f) {
					motion->fCC = vec_z(velocity) * 1.5f;
					take_from(&motion->velocity, resized(line, reach));
				} else {
					reach = speed * -(MB_getReactVars(moby)->f2C + 1.0f);
					add_to(&motion->velocity, resized_at(&unit, reach));
				}
			}
		} else {
			motion->fF8 = 0.0f;
			motion->fFC = -1;
			motion->hit_moby = CollOutput.moby;
			if (CollOutput.moby != 0 && CollOutput.f1C < 0) {
				*hit_place() = vu0_min_z(*hit_place(), vu0_float_x(vu0_lane_z(at)));
			}
			motion->velocity = vu0_add_apart_xyz(motion->velocity, vu0_sub_xyz(*hit_place(), at));
			pushed = 1;
		}
		result |= pushed;
	}
	if (result) {
		f32 speed = length_xy(motion->velocity);

		if (speed > motion->fBC) {
			motion->velocity = vu0_scale_xyz(motion->velocity, vu0_float_x(motion->fBC / speed));
		} else {
			motion->fBC = speed;
		}
	}
	if (motion->f4C != 0) {
		motion->f4C->collision = motion->f4C->moby_class->collision;
	}
	if (motion->f5C != 0 && moby->collision != 0) {
		motion->f5C->collision = motion->f5C->moby_class->collision;
	}
	if (motion->flags & 4) {
		MB_HeroOnlyCollOff();
	}
	return result;
}
