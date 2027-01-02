// GAME_EXTRA_FLAGS: -mvu0-use-vf0-vf4
// SPDX-License-Identifier: GPL-3.0-only
// License text in drawCamera.LICENSE
/*
 * Adapted on 2027-01-02 from OpenRAC rac4-decomp contributors.
 * https://github.com/OpenRAC/rac4-decomp/tree/edeadfc0501c3dcebb85f47b45071e6ea7ea41cd
 * src/game/collision/collision_sweep_sphere.c
 * ProjectRYNO types, symbol bindings, vector helpers and boot section layout.
 */
#include "mobyutilVector.h"

typedef struct mobyCollMovingSphereCollisionHit {
	/* 0x00 */ s32 f0;
	/* 0x04 */ u8 p4[0x14];
	/* 0x18 */ s32 moby;
	/* 0x1c */ u8 p1C[4];
	/* 0x20 */ s128 point;
	/* 0x30 */ s128 f30;
	/* 0x40 */ s128 normal;
} mobyCollMovingSphereCollisionHit_t;

extern mobyCollMovingSphereCollisionHit_t CollOutput;
extern s32 CollPolyList;
extern s32 vu1_DmaBuffers[];
extern s32 vu1_bufPtr[2];
extern s32 vu1_bufSize[2];
extern s32 vu1_bufId[2];
extern void VU1_syncChain(s32);
extern s32 CollSphere_Fix(s128 *, s32, s32, f32);
extern s32 CollHeroSphere(s128 *, s32, f32);
extern s32 CollCameraSphere(s128 *, s32, f32);
extern s32 CollLineTriListOfs(s128 *, s128 *, f32, s32);
extern s32 CollMovingSphereVsTri(s128 *, s128 *, f32, f32, s32);

/* The distance between two points. */
static inline f32 distance(s128 a, s128 b)
{
	s128 saved[2];
	s128 v = vu0_sub_xyz(a, b);

	return vu0_read_x(vu0_sqrt(vu0_sum_lo_xyz(vu0_mul(v, v), vu0_ones()), saved));
}

/* The square root of a sum of squares. */
static inline f32 length_of(s128 sum)
{
	s128 saved[2];

	return vu0_read_x(vu0_sqrt(sum, saved));
}

static inline f32 distance_at(const s128 *a, s128 b)
{
	return distance(*a, b);
}

/* Sweeps a sphere from one point to another and returns the fraction of the way to the first contact, 1 if there is none. */
GAME_SECTION(CollMovingSphere) f32 CollMovingSphere(s128 from, s128 to, s32 flags, s32 skip, f32 radius)
{
	s32 acc;
	s128 away = vu0_sub_xyz(from, to);
	s128 middle = vu0_lerp_acc(from, to, vu0_const_x(0x3f000000), acc);
	s32 second = (flags >> 17) & 1;
	s32 first = (flags >> 16) & 1;
	f32 length = length_of(vu0_sum_acc(vu0_mul(away, away), vu0_ones(), acc));
	f32 fraction = 1.0f;
	f32 reach = radius + length * 0.5f;
	s32 count, i, piece;

	CollPolyList = vu1_DmaBuffers[vu1_bufId[0]] + vu1_bufSize[0] - 0x8000;
	if (CollPolyList < vu1_bufPtr[0] + 0x1000) {
		VU1_syncChain(1);
		CollPolyList = vu1_DmaBuffers[1 - vu1_bufId[0]] + vu1_bufSize[0] - 0x8000;
	}
	flags &= 0x2fb7;
	flags |= 0x1040;
	count = CollSphere_Fix(&middle, flags, skip, reach);
	if (first) {
		s32 n = CollHeroSphere(&middle, CollPolyList, reach);
		count += n;
		CollPolyList -= n << 6;
	}
	if (second) {
		s32 n = CollCameraSphere(&middle, CollPolyList, reach);
		count += n;
		CollPolyList -= n << 6;
	}
	if (count) {
		s128 *normal = &CollOutput.normal;

		*normal = 0;
		if (CollLineTriListOfs(&from, &to, radius, count)) {
			fraction = distance(CollOutput.point, from) / length;
			vu0_normalize(&CollOutput.normal);
		}
		piece = CollPolyList;
		for (i = 0; i < count; i++) {
			if (CollMovingSphereVsTri(&from, &to, radius, fraction, piece)) {
				fraction = distance_at(&CollOutput.point, from) / length;
				vu0_normalize(&CollOutput.normal);
			}
			piece += 0x40;
		}
	}
	if (fraction < 1.0f) {
		s128 *q = &CollOutput.f30, *p = &CollOutput.point;

		*q = *p;
		*p = vu0_scale_xyz(q[1], vu0_float_x(-radius));
		*p = vu0_add_xyz(*p, *q);
		if (CollOutput.moby == CollOutput.f0) {
			CollOutput.moby = 0;
		}
	}
	return fraction;
}
