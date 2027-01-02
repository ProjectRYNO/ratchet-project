// GAME_EXTRA_FLAGS: -mvu0-use-vf0-vf4
// SPDX-License-Identifier: GPL-3.0-only
// License text in drawCamera.LICENSE
/*
 * Adapted on 2027-01-02 from OpenRAC rac4-decomp contributors.
 * https://github.com/OpenRAC/rac4-decomp/tree/edeadfc0501c3dcebb85f47b45071e6ea7ea41cd
 * src/game/weapons/projectile_trace_hit.c
 * ProjectRYNO types, symbol bindings, vector helpers and boot section layout.
 */
#include "weaponsVector.h"

GAME_SAVE_GPR128_PRIMER(weaponsTrajectoryPrimer);

typedef struct wpnMoby {
	/* 0x00 */ u8 pad0[0x10];
	/* 0x10 */ s128 position;
	/* 0x20 */ u8 pad20[0xe0];
} wpnMoby_t;

typedef struct wpnHero {
	/* 0x00 */ u8 pad0[0x2f8];
	/* 0x2f8 */ s16 f2F8;
	/* 0x2fa */ u8 pad2FA[0x22d2];
	/* 0x25cc */ s32 state;
	/* 0x25d0 */ u8 pad25D0[0x940];
	/* 0x2f10 */ s32 player_index;
} wpnHero_t;

typedef struct wpnCollisionHit {
	/* 0x00 */ u8 pad0[0x18];
	/* 0x18 */ s32 f18;
	/* 0x1c */ s32 f1C;
	/* 0x20 */ s128 point;
	/* 0x30 */ s128 f30;
	/* 0x40 */ s128 normal;
} wpnCollisionHit_t;

typedef union wpnVector {
	/* 0x00 */ s128 q;
	/* 0x00 */ f32 f[4];
} wpnVector_t;

extern s32 gameMode;
extern s32 SphericalWorld, SphericalCageMatch;
extern wpnCollisionHit_t CollOutput;
extern s128 D_327B40[][15];
extern s32 D_3DB540[];

extern wpnHero_t *GB_GetLocalHeroFromSlot(s32);
extern s32 WPN_AttachVelOrientExternal(wpnMoby_t *, s128 *, void *, f32, f32, f32);
extern void WPN_VelOrientExternal(s32, s128 *, s32, s32);
extern void WPN_RemoveVelOrientExternal(s32);
extern void WPN_AddGravity(s128 *, s128 *, f32);
extern s32 FastDecTimer(s32 *);
extern s32 CollLine_Fix(s128 *, s128 *, s32, void *, s32);
extern s32 CollHotspot(void);

static inline void scale(s128 *out, const s128 *in, s128 by)
{
	*out = vu0_scale_xyz(*in, by);
}

static inline void add_to(s128 *out, const s128 *a, const s128 *b)
{
	*out = vu0_add_xyz(*a, *b);
}

static inline f32 distance(const f32 *a, const f32 *b)
{
	return fastAbs(*a - *b);
}

/* Scales v to length 1; a zero vector stays zero. */
static inline void normalize(s128 *v, s128 *saved)
{
	s32 acc;

	vu0_normalize_sum_in(v, saved, vu0_sum_acc(vu0_mul(*v, *v), vu0_ones(), acc));
}

/* in scaled to length 1; a zero vector stays zero. */
static inline void unit_to(s128 *out, const s128 *in, s128 *saved)
{
	s32 acc;

	*out = *in;
	vu0_normalize_sum_in(out, saved, vu0_sum_acc(vu0_mul(*out, *out), vu0_ones(), acc));
}

s32 WPN_CalculateTrajectory(wpnVector_t *from, s128 *dir, f32 step, s128 *out, s128 *normal, void *ignore, s32 *out_field, s32 *out_material,
				  wpnHero_t *hero, s128 *normals, s32 size, s32 *count) GAME_SAVE_GPR128;

/* Flies a projectile from a start along dir and tests its path for a hit, ten steps at a time. On a hit it returns 1, with the point,
 * a little in front of the surface, in out, and the surface's direction in normal. The last size directions go round in normals (the
 * hero's own list of 15 when the caller gives none), and normal gets their average. */
GAME_SECTION(WPN_CalculateTrajectory) s32 WPN_CalculateTrajectory(wpnVector_t *from, s128 *dir, f32 step, s128 *out, s128 *normal, void *ignore, s32 *out_field, s32 *out_material,
				  wpnHero_t *hero, s128 *normals, s32 size, s32 *count)
{
	wpnMoby_t owner;
	s128 saved[2];
	wpnVector_t velocity;
	wpnVector_t position;
	wpnVector_t start;
	s32 timer;
	s128 facing;
	s128 average;
	s128 sum;
	s32 result;
	s32 path;
	s32 slot;
	s32 j, k;
	s128 next, offset;

	if (hero == 0) {
		hero = GB_GetLocalHeroFromSlot(0);
	}
	result = 0;
	if (hero->state == 0x71 || gameMode != 0) {
		return 0;
	}
	owner.position = from->q;
	path = WPN_AttachVelOrientExternal(&owner, 0, 0, 1.0f, 1.0f, 1.0f);
	velocity.q = *dir;
	start.q = from->q;
	position.q = start.q;
	timer = 300;
	while (FastDecTimer(&timer) == 0) {
		start.q = position.q;
		for (j = 0; j < 10; j++) {
			WPN_VelOrientExternal(path, &velocity.q, 0, 0);
			add_to(&next, &position.q, &velocity.q);
			position.q = next;
			owner.position = position.q;
			WPN_AddGravity(&position.q, &velocity.q, step);
		}
		if (CollLine_Fix(&start.q, &position.q, 0x1002, ignore, 0) != 0) {
			s32 material = CollHotspot();

			if (CollOutput.f1C > 0 || material != -1) {
				if (out_material != 0) {
					*out_material = material;
				}
				*out = CollOutput.point;
				goto done;
			}
		}
		if (SphericalWorld == 0 && SphericalCageMatch == 0 && hero->f2F8 == 0) {
			f32 high = vu0_lane_z(from->q);
			f32 low = vu0_lane_z(position.q);

			if (distance(&high, &low) > 20.0f) {
				timer = 0;
				break;
			}
		}
	}
done:
	if (timer != 0) {
		scale(&facing, &CollOutput.normal, WORDS_CONST_X(0x3a800000));
		normalize(&facing, saved);
		*normal = facing;
		if (out_field != 0) {
			*out_field = CollOutput.f18;
		}
		result = 1;
		scale(&offset, normal, WORDS_CONST_X(0x3e4ccccd));
		add_to(out, out, &offset);
	}
	slot = hero->player_index;
	if (normals == 0) {
		normals = D_327B40[slot];
	}
	if (size == 0) {
		size = 15;
	}
	if (count == 0) {
		count = &D_3DB540[slot];
	}
	++*count;
	normals[*count % size] = *normal;
	sum = vu0_zero_r();
	for (k = 0; k < size; k++) {
		sum = vu0_add_xyz(sum, normals[k]);
	}
	unit_to(&average, &sum, saved);
	*normal = average;
	WPN_RemoveVelOrientExternal(path);
	return result;
}
