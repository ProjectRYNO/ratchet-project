// GAME_EXTRA_FLAGS: -mvu0-use-vf0-vf4 -ffast-math
// SPDX-License-Identifier: GPL-3.0-only
/*
 * Adapted on 2027-01-02 from OpenRAC rac4-decomp contributors.
 * https://github.com/OpenRAC/rac4-decomp/tree/edeadfc0501c3dcebb85f47b45071e6ea7ea41cd
 * src/game/effects/004851A0.c
 * ProjectRYNO types, symbol bindings, vector helpers and boot section layout. See drawCamera.LICENSE.
 */
#include "motionVector.h"

/* A place in the 1/1024 units of a moby's matrix as one in the world's units. */
static inline s128 to_world(s128 place)
{
	return vu0_scale_xyz(place, vu0_const_x(0x3a800000));
}

typedef struct motionReactionFields {
	/* 0x00 */ u8 pad30[4];
	/* 0x04 */ u16 flags;
} motionReactionFields_t;

typedef union motionReactionFlags {
	/* 0x00 */ u64 f30;
	/* 0x00 */ motionReactionFields_t s;
} motionReactionFlags_t;
typedef struct motionMoby motionMoby_t;

struct motionMoby {
	/* 0x00 */ s128 bounding_sphere;
	/* 0x10 */ s128 position;
	/* 0x20 */ u8 pad20[3];
	/* 0x23 */ u8 alpha;
	/* 0x24 */ u8 pad24[0xc];
	/* 0x30 */ motionReactionFlags_t u;
	/* 0x38 */ u8 pad38[0x98 - 0x38];
	/* 0x98 */ void *collision;
};

typedef struct motionStatusEffectVars {
	/* 0x00 */ u8 pad00[0xc];
	/* 0x0c */ f32 fC;
	/* 0x10 */ u8 pad10[0x4c];
	/* 0x5c */ u16 active_effects;
	/* 0x5e */ u16 f5E;
	/* 0x60 */ u16 f60;
	/* 0x62 */ u16 f62;
	/* 0x64 */ u16 emit_frames;
	/* 0x66 */ u16 f66;
	/* 0x68 */ u16 f68;
	/* 0x6a */ u16 f6A;
	/* 0x6c */ u16 f6C;
	/* 0x6e */ u16 f6E;
} motionStatusEffectVars_t;

typedef struct motionMotionVars {
	/* 0x00 */ u8 pad00[0x32];
	/* 0x32 */ u8 f32;
	/* 0x33 */ u8 pad33[0x5c - 0x33];
	/* 0x5c */ motionMoby_t *linked_moby;
	/* 0x60 */ u8 pad60[0xc0];
	/* 0x120 */ s128 velocity;
} motionMotionVars_t;

typedef struct motionPlayer {
	/* 0x00 */ u8 pad000[0x250];
	/* 0x250 */ s128 f250;
} motionPlayer_t;

typedef struct motionHealth {
	/* 0x00 */ u8 pad00[0x18];
	/* 0x18 */ motionMoby_t *f18;
	/* 0x1c */ u8 pad1C[0x10];
	/* 0x2c */ u16 f2C;
} motionHealth_t;

typedef struct motionContact {
	/* 0x00 */ u8 pad00[0x1c];
	/* 0x1c */ u16 f1C;
} motionContact_t;

typedef struct motionEffectData {
	/* 0x00 */ u8 pad00[0x26];
	/* 0x26 */ s16 f26;
	/* 0x28 */ f32 f28;
	/* 0x2c */ f32 f2C;
	/* 0x30 */ u8 pad30[8];
} motionEffectData_t;

extern s32 worldUpdateTime;
f32 D_21F300 GAME_GP_DATA = 2.0f;
extern s32 pRegistered_PostDraws;
extern s32 FXSpawn[2];
extern s32 D_222010[2];
extern motionMoby_t *MobyTargetableList[];
extern u8 *PartClassTexs[];

extern void RegisterDrawFunction(void *, void (*)(void *), void *);
extern void Lightning_SimpleTwoPoint(void *, s128 *, s128 *, s32, s32, s32, s32, motionMoby_t *, motionMoby_t *, u32);
extern void ShadowVolume_Ice(void *, motionMoby_t *, s128, s32, f32);
extern void ShadowVolume_Electric(void *, motionMoby_t *, s128, s32, s32, s32, s32, f32);
extern void ShadowVolume_Fire(void *, motionMoby_t *, s128, s32, f32, s32, s32);
extern s32 FastDecTimer___dupe3(u16 *);
extern s32 MB_rand(s32);
extern s32 MB_randRangeInt(s32, s32);
extern f32 MB_randRange(f32, f32);
extern f32 MB_randRot(void);
extern void MB_randSphere(s128 *, f32, f32);
extern void CollDamageMobyDirect___dupe2(motionMoby_t *, motionMoby_t *, s32, f32, s128, s128);
extern motionMotionVars_t *MB_GetMoveVars_2(motionMoby_t *);
extern motionStatusEffectVars_t *MB_getReactVars(motionMoby_t *);
extern motionHealth_t *MB_getTargetVars(motionMoby_t *);
extern void MB_MistDeathEffect(motionMoby_t *, s128, s32, u32, s32, s32, s32, s32, s32, f32);
extern void MB_StartColorFlash(motionMoby_t *, s32, s32, s32);
extern void MB_EndColorFlash(motionMoby_t *, void *);
extern motionContact_t *MB_GetBogeyVars(motionMoby_t *);
extern s128 MB_GetRandomShadowSurfacePoint(motionMoby_t *, s32);
extern void MVE_DrawImpactEffect(void *);
extern f32 MB_GetMoveDamper(motionMoby_t *);
extern void SpawnPart_002(s128 *, s128 *, s128 *, u32, u32, s32, s32, s32, s32);
extern u8 *SpawnPart_097(s128 *, s128 *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
extern s128 GetVectorSphere(void *, f32, f32, f32);
extern motionPlayer_t *GB_GetVehicleForMoby(motionMoby_t *);
extern motionEffectData_t *GetModPostFXDefDirectly(s32);

/* The square of the distance between two points. */
static inline f32 distance2(s128 a, s128 b)
{
	s128 saved[1];
	s128 d = vu0_sub_xyz(a, b);

	saved[0] = vu0_reduce_xyz(vu0_mul(d, d), vu0_ones());
	return vu0_read_x(saved[0]);
}

/* A timer as a part of its longest time, from 0 to 1. */
static inline f32 part_of(f32 a, f32 b)
{
	f32 part = a / b;

	part = part > 1.0f ? 1.0f : part;
	part = part < 0.0f ? 0.0f : part;
	return part;
}

/* The point that a speed reaches from a moby. */
static inline s128 ahead(s128 speed, motionMoby_t *from)
{
	return vu0_add_xyz(vu0_scale_xyz(speed, vu0_const_x(0x41200000)), from->position);
}

/* Throws six sparks from the moby, or from what it carries. */
static inline void sparks(motionMoby_t *moby, motionMotionVars_t *mover, f32 low, f32 high, f32 low2, f32 high2, s32 color, s32 color2, f32 lift)
{
	s128 speed, place;
	motionMoby_t *from;
	u8 *spark;
	s32 i, k;

	if (mover != 0 && mover->linked_moby != 0 && MB_rand(2) != 0) {
		from = mover->linked_moby;
	} else {
		from = moby;
	}
	place = MB_GetRandomShadowSurfacePoint(from, -1);
	for (i = 0; i < 3; i++) {
		MB_randSphere(&speed, low, high);
		place = ahead(speed, from);
		spark = SpawnPart_097(&place, &speed, MB_randRangeInt(10, 30), color, MB_randRangeInt(-1, -3), 0x70, 0,
							  105000.0f, 210000.0f, lift, 0);
		if (spark != 0) {
			spark[3] = MB_rand(2) ? 0x48 : 0x44;
			spark[2] = PartClassTexs[23][0];
		}
	}
	for (k = 0; k < 3; k++) {
		MB_randSphere(&speed, low2, high2);
		place = ahead(speed, from);
		spark = SpawnPart_097(&place, &speed, MB_randRangeInt(10, 30), color2, MB_randRangeInt(-1, -3), 0x40, 0,
							  81900.0f, 58800.0f, lift, 0);
		if (spark != 0) {
			spark[3] = MB_rand(2) ? 0x48 : 0x44;
			spark[2] = PartClassTexs[105][0];
		}
	}
}

/* Throws one streak from a point. */
static inline void throw_streak(s128 *at)
{
	s128 speed, change;
	s128 weight;
	f32 rate = MB_randRange(6.0f, 12.0f) * 0.016666668f;

	speed = GetVectorSphere(D_222010, rate, MB_randRot(), MB_randRot());
	weight = vu0_w_bits(0x3e4ccccd);
	speed = vu0_set_w(speed, weight);
	change = speed;
	change = vu0_sub_z(change, vu0_const_x(0x3e2aaaab));
	change = vu0_set_w(change, weight);
	SpawnPart_002(at, &speed, &change, 0x80408080, 0x80804020, 10, 10, 10, 0x10019);
}

/* Does the damage of a jumping shock. */
static inline void jump_to(motionMoby_t *moby, motionMoby_t *from, f32 damage)
{
	register s128 zero __asm__("$0");
	CollDamageMobyDirect___dupe2(moby, from, 0x20040, damage, moby->position, zero);
}

/* Runs the effects that hits have left on a moby: burning, shock, the spark that jumps to the next one, and so on. */
GAME_SECTION(MB_UpdateReactionEffects) void MB_UpdateReactionEffects(motionMoby_t *moby)
{
	motionEffectData_t data;
	motionStatusEffectVars_t *reaction;
	motionMotionVars_t *motion;
	s128 velocity;

	if (moby == 0) {
		return;
	}
	reaction = MB_getReactVars(moby);
	if (reaction == 0 || reaction->active_effects == 0) {
		return;
	}
	velocity = 0;
	motion = MB_GetMoveVars_2(moby);
	if (motion != 0) {
		velocity = motion->velocity;
	} else {
		motionPlayer_t *player = GB_GetVehicleForMoby(moby);

		if (player != 0) {
			velocity = player->f250;
		}
	}
	if (moby->u.s.flags & 1) {
		return;
	}
	if (reaction->active_effects & 0x10) {
		if (FastDecTimer___dupe3(&reaction->f68)) {
			reaction->active_effects &= ~0x10;
		} else {
			RegisterDrawFunction(&pRegistered_PostDraws, MVE_DrawImpactEffect, moby);
		}
	}
	if (reaction->active_effects & 0x20) {
		if (FastDecTimer___dupe3(&reaction->f6A)) {
			reaction->active_effects &= ~0x20;
			MB_EndColorFlash(moby, 0);
		} else {
			f32 damage = 0.0f;

			data = *GetModPostFXDefDirectly(7);
			if (MB_getTargetVars(moby) != 0) {
				f32 length = 20.0f;

				damage = reaction->fC / (data.f26 / length - 1.0f);
			}
			MB_StartColorFlash(moby, 5, 0x80308010, 0);
			sparks(moby, motion, 0.05f, 0.075f, 0.015f, 0.06f, 0x5a182, 0x55a182, 0.0016666667f);
			if (((s32)moby + worldUpdateTime) % 20 == 0) {
				CollDamageMobyDirect___dupe2(moby, 0, 0xa01, damage, moby->position, 0);
			}
		}
	}
	if (reaction->active_effects & 0x40) {
		motionContact_t *contact;

		if (FastDecTimer___dupe3(&reaction->f6C)) {
			reaction->active_effects &= ~0x40;
			MB_EndColorFlash(moby, 0);
			contact = MB_GetBogeyVars(moby);
			if (contact != 0) {
				contact->f1C &= ~0x1000;
			}
		} else {
			contact = MB_GetBogeyVars(moby);
			if (contact != 0) {
				contact->f1C |= 0x1000;
			}
			MB_StartColorFlash(moby, 5, 0x8020cfff, 0);
			sparks(moby, motion, 0.022f, 0.045f, 0.0075f, 0.03f, 0x7080, 0x7080, -0.0016666667f);
		}
	}
	if (reaction->active_effects & 4) {
		if (FastDecTimer___dupe3(&reaction->emit_frames)) {
			reaction->active_effects &= ~4;
		} else {
			f32 part = part_of(reaction->emit_frames, 20.0f);

			ShadowVolume_Electric(FXSpawn, moby, velocity, reaction->f5E, 0x80804020, 2, 3, part);
			if (motion != 0 && motion->linked_moby != 0) {
				ShadowVolume_Electric(FXSpawn, motion->linked_moby, velocity, reaction->f5E, 0x80804020, 2, 3, part);
			}
		}
	}
	if (reaction->active_effects & 0x80) {
		if (FastDecTimer___dupe3(&reaction->f6E) || (motion != 0 && motion->f32 >= 5)) {
			motionMoby_t *next = 0;
			motionHealth_t *found = 0;
			s32 n;
			motionMoby_t *other;
			f32 best;

			reaction->f6E = 0;
			reaction->active_effects &= ~0x80;
			data = *GetModPostFXDefDirectly(8);
			best = data.f28 * data.f28;
			for (n = 0; (other = MobyTargetableList[n]) != 0; n++) {
				motionStatusEffectVars_t *others;
				motionHealth_t *health;
				f32 far;

				if (other->u.s.flags & 1) {
					continue;
				}
				if ((other->u.f30 & 0x104100000000) == 0x4100000000 && other->collision == 0) {
					continue;
				}
				if (other->collision == 0) {
					continue;
				}
				if (moby == other) {
					continue;
				}
				others = MB_getReactVars(other);
				if (others == 0 || (others->active_effects & 4)) {
					continue;
				}
				health = MB_getTargetVars(other);
				if (health == 0 || (health->f2C & 7)) {
					continue;
				}
				far = distance2(moby->position, other->position);
				if (far < best) {
					found = health;
					next = other;
					best = far;
				}
			}
			if (next != 0) {
				s128 from, to;
				s32 i, k;

				from = MB_GetRandomShadowSurfacePoint(moby, -1);
				to = MB_GetRandomShadowSurfacePoint(next, -1);
				Lightning_SimpleTwoPoint(FXSpawn, &from, &to, 30, 4, 1, 0, moby, next, 0x80804020);
				jump_to(next, found->f18, D_21F300);
				for (i = 0; i < 12; i++) {
					throw_streak(&to);
				}
				from = moby->bounding_sphere;
				from = to_world(from);
				to = next->bounding_sphere;
				to = to_world(to);
				Lightning_SimpleTwoPoint(FXSpawn, &from, &to, 30, 4, 1, 0, moby, next, 0x80804020);
				jump_to(next, found->f18, D_21F300);
				for (k = 0; k < 12; k++) {
					throw_streak(&to);
				}
			}
		} else {
			f32 part = 1.0f;

			ShadowVolume_Electric(FXSpawn, moby, velocity, reaction->f5E, 0x80408080, 3, 4, part);
			if (motion != 0 && motion->linked_moby != 0) {
				ShadowVolume_Electric(FXSpawn, motion->linked_moby, velocity, reaction->f5E, 0x80408080, 3, 4, part);
			}
		}
	}
	if (reaction->active_effects & 2) {
		if (FastDecTimer___dupe3(&reaction->f62)) {
			reaction->active_effects &= ~2;
		} else {
			f32 part = part_of(reaction->f62, 30.0f);

			ShadowVolume_Fire(FXSpawn, moby, velocity, reaction->f5E, part, 0, 0);
			if (motion != 0 && motion->linked_moby != 0) {
				ShadowVolume_Fire(FXSpawn, motion->linked_moby, velocity, reaction->f5E, part, 0, 0);
			}
		}
	}
	if (reaction->active_effects & 1) {
		if (FastDecTimer___dupe3(&reaction->f60)) {
			reaction->active_effects &= ~1;
			moby->alpha = 0x80;
			if (motion != 0 && motion->linked_moby != 0) {
				motion->linked_moby->alpha = 0x80;
			}
			MB_EndColorFlash(moby, 0);
		} else {
			s32 still = 1;
			f32 part;

			data = *GetModPostFXDefDirectly(3);
			if (!(MB_GetMoveDamper(moby) == 0.0f)) {
				still = 0;
			}
			part = 0.5f;
			MB_StartColorFlash(moby, 5, 0x80804000, 0);
			ShadowVolume_Ice(FXSpawn, moby, velocity, reaction->f5E, part);
			if (motion != 0 && motion->linked_moby != 0) {
				ShadowVolume_Ice(FXSpawn, motion->linked_moby, velocity, reaction->f5E, part);
			}
			if (still) {
				moby->alpha = 0x80;
				if (motion != 0 && motion->linked_moby != 0) {
					motion->linked_moby->alpha = 0x80;
				}
			}
		}
	}
	if (reaction->active_effects & 8) {
		if (FastDecTimer___dupe3(&reaction->f66)) {
			reaction->active_effects &= ~8;
		} else {
			f32 part = 1.2f;

			MB_MistDeathEffect(moby, velocity, reaction->f5E, 0x4f804020, 10, 16, 0x5e, 0, 0, part);
			if (motion != 0 && motion->linked_moby != 0) {
				MB_MistDeathEffect(motion->linked_moby, velocity, reaction->f5E, 0x4f804020, 10, 16, 0x5e, 0, 0, part);
			}
		}
	}
}
