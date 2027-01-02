// GAME_EXTRA_FLAGS: -mvu0-use-vf0-vf6
// SPDX-License-Identifier: GPL-3.0-only
/* Adapted for ProjectRYNO on 2027-01-02 from OpenRAC rac4-decomp contributors,
 * https://github.com/OpenRAC/rac4-decomp/tree/edeadfc0501c3dcebb85f47b45071e6ea7ea41cd
 * src/game/hero/hero_handle_hit.c and include/vu0.h.
 * Local types, symbols and sections.
 * See ../drawCamera.LICENSE for license terms. */
#include "common.h"
#include "types.h"
#include "game_section.h"
static inline s128 pextlw_asm(u64 a, u64 b)
{
	s128 r;
	__asm__("pextlw %0, %z1, %z2" : "=r"(r) : "rJ"(a), "rJ"(b));
	return r;
}

static inline s128 pcpyld_asm(s128 hi, s128 lo)
{
	s128 r;
	__asm__("pcpyld %0, %z1, %z2" : "=r"(r) : "rJ"(hi), "rJ"(lo));
	return r;
}
static inline s128 vu0_add_xyz(s128 a, s128 b)
{
	__asm__("vadd.xyz %0, %0, %1" : "+j"(a) : "j"(b));
	return a;
}
static inline s128 vu0_sub_xyz(s128 a, s128 b)
{
	__asm__("vsub.xyz %0, %0, %1" : "+j"(a) : "j"(b));
	return a;
}
#define vu0_pair_const_q(lo_word, hi_word)                               \
	__extension__({                                                      \
		s128 pair_;                                                     \
		s32 hi_, lo_;                                                    \
		__asm__("li %0, %3\n\tli %1, %4\n\tpextlw %2, %0, %1"            \
				: "=r"(hi_), "=r"(lo_), "=r"(pair_)                      \
				: "i"(hi_word), "i"(lo_word));                           \
		pair_;                                                           \
	})

static inline s128 vu0_turn4(s128 v, const s128 *m)
{
	s128 r;
	s32 acc;
	__asm__("vmulax.xyzw ACC, %1, %2x" : "=l"(acc) : "j"(m[0]), "j"(v));
	__asm__("vmadday.xyzw ACC, %2, %3y" : "=l"(acc) : "0"(acc), "j"(m[1]), "j"(v));
	__asm__("vmaddaz.xyzw ACC, %2, %3z" : "=l"(acc) : "0"(acc), "j"(m[2]), "j"(v));
	__asm__("vmaddw.xyzw %0, %2, %3w" : "=j"(r) : "l"(acc), "j"(m[3]), "j"(v));
	return r;
}
static inline f32 vu0_load_f(const f32 *p)
{
	f32 r;
	__asm__("lwc1 %0, %1" : "=f"(r) : "m"(*p));
	return r;
}

typedef union vec {
	/* 0x00 */ s128 q;
	/* 0x00 */ f32 f[4];
} vec_t;

typedef struct hero hero_t;
typedef struct moby moby_t;

typedef struct heroMethods {
	/* 0x00 */ u8 pad0[0x3c];
	/* 0x3c */ s32 (*set_state)(hero_t *, s32, s32, s32, s32);
	/* 0x40 */ void (*f40)(hero_t *, s128 *, s32, s32, s32);
	/* 0x44 */ u8 pad44[8];
	/* 0x4c */ s32 (*player_index)(hero_t *);
} heroMethods_t;

typedef struct mobyVars {
	/* 0x00 */ u8 pad0[0x49];
	/* 0x49 */ u8 f49;
} mobyVars_t;

struct moby {
	/* 0x00 */ u8 pad0[0x10];
	/* 0x10 */ s128 pos;
	/* 0x20 */ u8 pad20[0x2c - 0x20];
	/* 0x2c */ u8 hit;
	/* 0x2d */ u8 pad2D;
	/* 0x2e */ s16 f2E;
	/* 0x30 */ u8 pad30[4];
	/* 0x34 */ u16 flags;
	/* 0x36 */ u8 pad36[0x68 - 0x36];
	/* 0x68 */ s8 team;
	/* 0x69 */ u8 pad69[0xac - 0x69];
	/* 0xac */ mobyVars_t *vars;
	/* 0xb0 */ u8 padB0[8];
	/* 0xb8 */ moby_t *parent;
	/* 0xbc */ s16 classId;
};

typedef struct hit {
	/* 0x00 */ u8 pad0[0x10];
	/* 0x10 */ vec_t pos;
	/* 0x20 */ moby_t *source;
	/* 0x24 */ s32 flags;
	/* 0x28 */ u8 type;
	/* 0x29 */ u8 damage_type;
	/* 0x2a */ u8 pad2A[2];
	/* 0x2c */ f32 damage;
	/* 0x30 */ s32 flags2;
	/* 0x34 */ u8 pad34[8];
	/* 0x3c */ moby_t *target;
} hit_t;

typedef struct weaponData {
	/* 0x00 */ u8 pad0[0x26];
	/* 0x26 */ s16 f26;
	/* 0x28 */ u8 pad28[0x38 - 0x28];
} weaponData_t;

typedef struct vehicle {
	/* 0x00 */ s32 f0;
	/* 0x04 */ u8 pad4[0x2dc - 4];
	/* 0x2dc */ s16 kind;
} vehicle_t;

typedef struct otherHero {
	/* 0x00 */ u8 pad0[0x2f10];
	/* 0x2f10 */ s32 index;
} otherHero_t;

typedef struct owner {
	/* 0x00 */ s32 mask;
	/* 0x04 */ u8 pad4[0x266d - 4];
	/* 0x266d */ u8 local;
} owner_t;

typedef struct camera {
	/* 0x00 */ u8 pad0[0x3c];
	/* 0x3c */ s32 f3C;
} camera_t;

typedef struct playerProgress {
	/* 0x00 */ u8 pad0[0x1e];
	/* 0x1e */ u8 multiplier_level;
	/* 0x1f */ u8 f1F;
} playerProgress_t;

typedef struct counts {
	/* 0x00 */ u8 pad0[0x2c4];
	/* 0x2c4 */ u16 count[8][9];
} counts_t;

typedef struct playerStat {
	/* 0x00 */ u8 pad0[4];
	/* 0x04 */ s32 damage;
	/* 0x08 */ u8 pad8[0x2a0 - 8];
} playerStat_t;

struct hero {
	/* 0x00 */ u8 pad0[0x14];
	/* 0x14 */ heroMethods_t *ops;
	/* 0x18 */ u8 pad18[8];
	/* 0x20 */ s128 m[4];
	/* 0x60 */ u8 pad60[0xa0 - 0x60];
	/* 0xa0 */ s128 pos;
	/* 0xb0 */ u8 padB0[0x130 - 0xb0];
	/* 0x130 */ vec_t vel;
	/* 0x140 */ u8 pad140[0x150 - 0x140];
	/* 0x150 */ vec_t vel2;
	/* 0x160 */ u8 pad160[0x39c - 0x160];
	/* 0x39c */ s16 invulnerable_timer;
	/* 0x39e */ u8 pad39E[0x3ba - 0x39e];
	/* 0x3ba */ s16 input_lock_timer;
	/* 0x3bc */ u8 pad3BC[0x3da - 0x3bc];
	/* 0x3da */ s16 hit_pause_timer;
	/* 0x3dc */ u8 pad3DC[0x410 - 0x3dc];
	/* 0x410 */ s16 reveal_timer;
	/* 0x412 */ u8 pad412[2];
	/* 0x414 */ s16 poison_timer;
	/* 0x416 */ s16 slow_timer;
	/* 0x418 */ u8 pad418[2];
	/* 0x41a */ s16 spark_timer;
	/* 0x41c */ u8 pad41C[4];
	/* 0x420 */ s16 h420;
	/* 0x422 */ s16 hit_immunity_timer;
	/* 0x424 */ u8 pad424[0x437 - 0x424];
	/* 0x437 */ u8 b437;
	/* 0x438 */ u8 pad438[0x4fe - 0x438];
	/* 0x4fe */ s16 rail_hit_pending;
	/* 0x500 */ u8 pad500[0x534 - 0x500];
	/* 0x534 */ hit_t *rail_pending_hit;
	/* 0x538 */ u8 pad538[0x25c4 - 0x538];
	/* 0x25c4 */ f32 scale;
	/* 0x25c8 */ u8 pad25C8[4];
	/* 0x25cc */ s32 state;
	/* 0x25d0 */ u8 pad25D0[4];
	/* 0x25d4 */ s32 type;
	/* 0x25d8 */ u8 pad25D8[0x266d - 0x25d8];
	/* 0x266d */ u8 local;
	/* 0x266e */ u8 pad266E[0x2df4 - 0x266e];
	/* 0x2df4 */ moby_t *attacker;
	/* 0x2df8 */ otherHero_t *killer;
	/* 0x2dfc */ moby_t *poison_source;
	/* 0x2e00 */ s32 poison_weapon;
	/* 0x2e04 */ u8 poison_hit_pending;
	/* 0x2e05 */ u8 b2E05;
	/* 0x2e06 */ u8 pad2E06[0x2e20 - 0x2e06];
	/* 0x2e20 */ f32 health;
	/* 0x2e24 */ u8 pad2E24[0x2e78 - 0x2e24];
	/* 0x2e78 */ s32 attacker_uid;
	/* 0x2e7c */ s32 hit_weapon;
	/* 0x2e80 */ f32 protected_damage;
	/* 0x2e84 */ u8 pad2E84[0x2ebc - 0x2e84];
	/* 0x2ebc */ s32 f2EBC;
	/* 0x2ec0 */ u8 pad2EC0[0x2ed5 - 0x2ec0];
	/* 0x2ed5 */ s8 attacker_team;
	/* 0x2ed6 */ u8 pad2ED6[0x2ef0 - 0x2ed6];
	/* 0x2ef0 */ moby_t *moby;
	/* 0x2ef4 */ vehicle_t *vehicle;
	/* 0x2ef8 */ u8 pad2EF8[4];
	/* 0x2efc */ s128 *view_camera;
	/* 0x2f00 */ void *pad2F00;
	/* 0x2f04 */ u8 pad2F04[0x2f10 - 0x2f04];
	/* 0x2f10 */ s32 index;
	/* 0x2f14 */ u8 pad2F14[4];
	/* 0x2f18 */ s32 seat_state;
	/* 0x2f1c */ u8 pad2F1C[0x2fb4 - 0x2f1c];
	/* 0x2fb4 */ s32 f2FB4;
};

extern s32 gameMode;
extern s32 g_gameType;
extern s32 g_gameRules;
typedef struct rate {
	/* 0x00 */ f32 rate;
} rate_t;

extern rate_t NtscPalSpeedPerSecAdjuster;
/* Shared with Hero.cpp. A weak small-data definition keeps both translation units GP-relative. */
s32 D_220BB8 GAME_GP_DATA __attribute__((weak)) = 0;
extern s32 kGidObjectTypeShift;
extern u32 kGidObjectTypeMask;
extern hit_t CollDamage[];
extern playerProgress_t HeroSave;
extern playerStat_t ST_PlayerStatistics[];
extern counts_t g_GameControllerData;

extern void UpdateReactionEffects(hero_t *);
extern void ResetWhoHitMe(hero_t *);
extern moby_t *MB_getTargetVars(moby_t *);
extern s32 IsGameInChallengeMode(void);
extern void GUI_SetBoltMultiplier(s32, s32);
extern s32 WhoHitMe(hero_t *, moby_t *, s32);
extern owner_t *GetObject___dupe2(s32);
extern s32 GB_GadgetIdToIndex(u32);
extern weaponData_t *GetModPostFXDefDirectly(s32);
extern s32 rand(void);
extern void *FindEvent(hero_t *, s32, s32);
extern void *CreateEvent(hero_t *, s32, s32, s32);
extern void write___dupe2(void *, void *, s32);
extern void DecHitPoints(hero_t *, f32);
extern void KillLoopingSounds(hero_t *);
extern hit_t *_MB_damage(moby_t *, s32, s32);
extern void actuator_dbgplaywave(s32, void *);
extern void PlaySound(hero_t *, s32, s32);
extern void Camera_StartShake(s32, s128, s32, f32, f32, f32);
extern void ScaleGetHitMomentum(hero_t *, s128 *, f32, f32, s32);
extern void MulScalarRelativeZ(hero_t *, s128 *, s128 *, f32);
extern s128 VecLimitLen3(s128, f32);
extern void MB_initMobyColorFlash(moby_t *, s32 *);

/* The product of a per-frame rate, a value and the hero's scale. */
static inline f32 scaled(f32 rate, f32 value, f32 step)
{
	return rate * value * step;
}

/* The queued hit of a moby, or 0 when it has none. */
static inline hit_t *hit_of(moby_t *moby)
{
	hit_t *hit = 0;
	if (moby->hit != 0xff)
		hit = &CollDamage[moby->hit];
	return hit;
}

/* The hit returned by `_MB_damage` for the mask, only when the moby's queued hit is aimed at
   it. */
static inline hit_t *queued_hit(moby_t *moby, s32 mask, s32 preserve)
{
	if (moby->hit == 0xff || CollDamage[moby->hit].target != moby)
		return 0;
	return _MB_damage(moby, mask, preserve);
}

/* Whether none of the mask's bits is set in flags. */
static inline s32 lacks(s32 flags, s32 mask)
{
	return (flags & mask) == 0;
}

/* Appends one byte to a guber event. */
static inline void put_byte(void *event, u8 value)
{
	u8 b = value;
	write___dupe2(event, &b, 1);
}

/* The direction (-1, 0, 0) of the hero in world space. */
static inline void push_back(hero_t *hero, s128 *out)
{
	s128 p[1];

	s128 xy = vu0_pair_const_q(0xbf800000, 0);
	s128 zw = vu0_pair_const_q(0, 0);

	*out = pcpyld_asm(zw, xy);
	p[0] = vu0_turn4(*out, hero->m);
	*out = p[0];
}

/* The last moby up the chain of parents, eight steps at most. */
static inline moby_t *root_of(moby_t *m)
{
	moby_t *p1, *p2, *p3, *p4, *p5, *p6, *p7, *p8;

	return (p1 = m->parent) == 0 ? m
		 : (p2 = p1->parent) == 0 ? p1
		 : (p3 = p2->parent) == 0 ? p2
		 : (p4 = p3->parent) == 0 ? p3
		 : (p5 = p4->parent) == 0 ? p4
		 : (p6 = p5->parent) == 0 ? p5
		 : (p7 = p6->parent) == 0 ? p6
		 : (p8 = p7->parent) == 0 ? p7 : p8;
}

/* Whether a moby is of class 0x1097 and has byte 0x49 of its pvars set. */
static inline s32 carried_by_vehicle(moby_t *moby)
{
	return moby != 0 && moby->classId == 0x1097 && moby->vars != 0 && moby->vars->f49 != 0;
}

/* Creates a death event of the given kind with the killer's player index, or 0xff for none, and
   a second byte of 0x2d or 0xf, then forgets the killer. */
static inline void send_death(hero_t *hero, s32 kind)
{
	void *msg = CreateEvent(hero, kind, 0, 0);

	if (hero->killer != 0)
		put_byte(msg, hero->killer->index);
	else
		put_byte(msg, 0xff);
	if (hero->b2E05 != 0)
		put_byte(msg, 0x2d);
	else
		put_byte(msg, 0xf);
	hero->killer = 0;
}

/* Handles the hit pending on the hero's moby; returns 1 when the hit counts. */
s32 HandleDamage(hero_t *hero, s32 apply) __asm__("FUN_005185d0");
GAME_SECTION(FUN_005185d0) s32 HandleDamage(hero_t *hero, s32 apply)
{
	hit_t *hit;
	moby_t *source;
	moby_t *source_root;
	moby_t *record;
	moby_t *root_vars;
	s32 forced;
	s32 overflow;
	s32 light;
	f32 full_damage;
	s32 special;
	s32 held;
	s32 team;
	s32 big;
	s128 push;

	if (hero->h420 != 0)
		return 0;
	if (hero->type == 0x14)
		return 0;
	if (hero->state == 0x7a)
		return 0;
	if (hero->state == 0x71)
		return 0;
	if (gameMode != 0)
		return 0;
	if (hero->hit_immunity_timer != 0)
		return 0;
	UpdateReactionEffects(hero);
	if (hero->state == 0x31)
		return 0;
	if (hero->invulnerable_timer == 0 && 0.0f < hero->health && hero->state != 6 && hero->state != 0x16
		&& hero->state != 0x98 && hero->state != 0x8e)
		ResetWhoHitMe(hero);
	team = -1;
	if (hero->moby->hit == 0xff)
		return 0;
	hit = hit_of(hero->moby);
	source = hit->source;
	if (source == 0)
		return 0;
	if (hit->target != hero->moby)
		return 0;
	if (!(hit->flags & 9))
		return 0;
	forced = (hit->flags >> 3) & 1;
	overflow = 0;
	full_damage = 0.0f;

	if (!forced) {
		if (!(source->classId == 0x1099 || source->classId == 0x1095
			  || (source->classId == 0x23fa && hero->hit_weapon == 1))) {
			if ((hero->type == 7 || hero->invulnerable_timer != 0) && !(hit->flags2 & 0x200)) {
				if (!(hit->damage > hero->protected_damage))
					return 0;
				full_damage = hit->damage;
				overflow = 1;
				hit->damage = full_damage - hero->protected_damage;
			}
		}
	}
	if (g_gameType == 0 && g_gameRules == 0) {
		if (!forced) {
			if (!(source != 0 && (source->classId == 0x1099 || (source->classId == 0x23fa && hero->hit_weapon == 1)))) {
				if (hero->type == 7 || hero->invulnerable_timer != 0) {
					if (!(hit->damage > hero->protected_damage))
						return 0;
					full_damage = hit->damage;
					overflow = 1;
					hit->damage = full_damage - hero->protected_damage;
				}
			}
		}
	}
	if (!forced && source != 0 && source->classId == 0x23fa && hero->hit_weapon == 1) {
		if (hero->invulnerable_timer >= 0x29)
			return 0;
		if (hit != 0 && hit->damage_type == 3 && hero->protected_damage == hit->damage)
			return 0;
	}
	if (g_gameType == 0 && g_gameRules == 1) {
		source_root = source;
		while (source_root->parent != 0)
			source_root = source_root->parent;
		root_vars = MB_getTargetVars(source_root);
		if (root_vars != 0) {
			moby_t *own_vars = MB_getTargetVars(hero->moby);
			if (source_root->classId == 0x23f7 && root_vars->f2E == own_vars->f2E)
				return 0;
		}
	}
	if (hit->damage != 0.0f && IsGameInChallengeMode()) {
		HeroSave.multiplier_level = 0;
		HeroSave.f1F = 0;
		GUI_SetBoltMultiplier(hero->ops->player_index(hero), HeroSave.multiplier_level + 1);
		if (g_gameType == 0 && g_gameRules == 1) {
			GUI_SetBoltMultiplier(0, HeroSave.multiplier_level + 1);
			GUI_SetBoltMultiplier(1, HeroSave.multiplier_level + 1);
		}
	}
	if (hit->damage != 0.0f) {
		s32 damage = hit->damage;

		if (hero->index < 2)
			ST_PlayerStatistics[hero->index].damage += damage;
	}
	if (D_220BB8 != 0 && !WhoHitMe(hero, source, forced) && !forced)
		return 0;
	if (hero->poison_hit_pending && (hit->flags & 0x200)) {
		hero->poison_hit_pending = 0;
		hero->hit_weapon = hero->poison_weapon;
	}
	{
		moby_t *src = hit->source;
		s32 ok = 1;
		u32 weapon;

		hero->attacker = src;
		if (hero->local) {
			ok = 0;
		} else if (hero->hit_weapon == 5 && !(hit->flags & 0x80000)) {
			s32 carried = carried_by_vehicle(src);

			if (!hero->local && carried)
				ok = 0;
		}
		hero->attacker_team = -1;
		if (hero->hit_weapon == 4 && hero->attacker != 0 && hero->attacker->classId == 0x108c) {
			owner_t *owner;

			team = hero->attacker->team;
			owner = GetObject___dupe2(hero->attacker_uid);
			if (owner != 0 && !((owner->mask & kGidObjectTypeMask) >> kGidObjectTypeShift) && owner->local)
				hero->attacker_team = team;
		}
		weapon = hero->hit_weapon;
		if (weapon < 0x14) {
			u32 kind = GB_GadgetIdToIndex(weapon);
			if (kind < 9)
				g_GameControllerData.count[hero->index][kind]++;
		}
		hero->reveal_timer = 0xb4;

		if (hit != 0 && (hit->flags & 0x80)) {
			weaponData_t data = *GetModPostFXDefDirectly(7);
			s32 time;

			time = hero->poison_timer;
			if (time < data.f26 + 0x12)
				time = data.f26 + 0x12;
			hero->poison_timer = time;
			hero->poison_source = root_of(hit->source);
			hero->poison_weapon = hero->hit_weapon;
		}
		if (hit != 0 && (hit->flags & 0x20000)) {
			hero->spark_timer = hero->spark_timer < 0x3c ? 0x3c : hero->spark_timer;
		}
		if (hit != 0 && (hit->flags & 0x800000)) {
			hero->slow_timer = hero->slow_timer < 0x168 ? 0x168 : hero->slow_timer;
		}
		if (!forced && ok)
			return 0;
	}
	record = MB_getTargetVars(hero->moby);
	if (hit != 0 && (hit->flags & 0x400) && hit->damage >= hero->health) {
		if (hero->local) {
			if (hero->seat_state == 0 || (hero->seat_state == 5 && hero->vehicle != 0 && hero->vehicle->kind == 2)) {
				hero->invulnerable_timer = 0x2f;
				switch (rand() % 4) {
				case 0:
					if (FindEvent(hero, 5, 0) || FindEvent(hero, 7, 0) || FindEvent(hero, 8, 0)
						|| FindEvent(hero, 9, 0))
						goto done;
					send_death(hero, 5);
					break;
				case 1:
					if (FindEvent(hero, 5, 0) || FindEvent(hero, 7, 0) || FindEvent(hero, 8, 0)
						|| FindEvent(hero, 9, 0))
						goto done;
					send_death(hero, 7);
					break;
				case 2:
					if (FindEvent(hero, 5, 0) || FindEvent(hero, 7, 0) || FindEvent(hero, 8, 0)
						|| FindEvent(hero, 9, 0))
						goto done;
					send_death(hero, 8);
					break;
				case 3:
					if (FindEvent(hero, 5, 0) || FindEvent(hero, 7, 0) || FindEvent(hero, 8, 0)
						|| FindEvent(hero, 9, 0))
						goto done;
					send_death(hero, 9);
					break;
				}
			}
		}
	done:
		record->pad36[0x3c - 0x36] = 1;
		return 0;
	}
	if (!forced && overflow) {
		DecHitPoints(hero, hit->damage);
		hero->protected_damage = full_damage;
		return 0;
	}
	special = 0;
	if (hero->hit_weapon == 5)
		special = lacks(hit->flags, 0x80000);
	if (hero->type == 0xf) {
		hero->rail_pending_hit = hit;
		hero->rail_hit_pending = 1;
		return 0;
	}
	if (!apply)
		return 1;
	KillLoopingSounds(hero);
	light = 0;
	big = 0;
	held = 0;
	if (hit->flags2 & 1) {
		push = hit->pos.q;
		if (vu0_load_f(&hit->pos.f[3]) == 5627.9248f)
			big = 1;
	} else if (hit->source != 0) {
		push = vu0_sub_xyz(hero->pos, hit->source->pos);
	} else {
		push_back(hero, &push);
	}
	if (hero->state == 0x37)
		hero->moby->flags &= 0x7fff;
	if (hero->state == 0x98 && !(hit->flags & 8)) {
		hit_t *q = queued_hit(hero->moby, 1, 0);
		if (q != 0) {
			DecHitPoints(hero, q->damage);
			actuator_dbgplaywave(0x12, hero->pad2F00);
		}
		if (hero->health == 0.0f)
			hero->ops->set_state(hero, 0x16, 1, 0, 1);
		hero->invulnerable_timer = 0x2f;
		if (hero->hit_pause_timer == 0)
			hero->hit_pause_timer = 0x12;
		PlaySound(hero, 0x14, 0);
		return 0;
	}
	if (hero->type == 0x12) {
		hit_t *q = queued_hit(hero->moby, 1, 1);
		if (!((hero->hit_weapon == 3 && (q == 0 || (s32)q->damage < 2))
			  || (!hero->local && special && hero->state == 0x7d))) {
			hero->ops->set_state(hero, 0x74, 1, 0, 1);
		} else {
			light = 1;
			DecHitPoints(hero, q->damage);
			actuator_dbgplaywave(0x12, hero->pad2F00);
			hero->moby->hit = 0xff;
		}
	} else if (hero->type == 0x11) {
		hit_t *q = queued_hit(hero->moby, 1, 1);
		if (!((hero->hit_weapon == 3 && (q == 0 || (s32)q->damage < 2))
			  || (!hero->local && special && hero->state == 0x7d))) {
			hero->ops->set_state(hero, 0x75, 1, 0, 1);
		} else {
			light = 1;
			DecHitPoints(hero, q->damage);
			actuator_dbgplaywave(0x12, hero->pad2F00);
			hero->moby->hit = 0xff;
		}
	} else if (hit->flags & 8) {
		hero->ops->set_state(hero, 0x8e, 1, 0, 1);
		hero->input_lock_timer = 0xc8;
	} else {
		hit_t *q = queued_hit(hero->moby, 1, 1);
		if (!((hero->hit_weapon == 3 && (q == 0 || (s32)q->damage < 2))
			  || (!hero->local && special && hero->state == 0x7d))) {
			if ((hero->state != 0x37 && g_gameType == 1 && source != 0 && source->classId == 0x1095)
				|| (source != 0 && source->classId == 0x23fa && 0.0f < (f32)hero->invulnerable_timer)
				|| (hit->flags & 0x200)) {
				if (hero->state == 0x1d && hero->local)
					Camera_StartShake(0x1e, *hero->view_camera, 0, 0.5f, 1.0f, 1.0f);
				DecHitPoints(hero, q->damage);
				light = 1;
				hero->moby->hit = 0xff;
				push = (s128)0;
				if (!(hit->flags & 0x200)) {
					hero->invulnerable_timer = 0x2f;
					actuator_dbgplaywave(0x12, hero->pad2F00);
				} else {
					actuator_dbgplaywave(3, hero->pad2F00);
				}
			} else if (hero->state != 0x91 && (f32)hero->invulnerable_timer <= 0.0f) {
				hero->ops->set_state(hero, 0x16, 1, 0, 1);
			} else {
				moby_t *t;

				DecHitPoints(hero, q->damage);
				t = q->source;
				if (t != 0 && t->classId == 0x1095)
					hero->invulnerable_timer = 0x2f;
				else
					hero->invulnerable_timer = 0xa;
			}
		} else {
			light = 1;
			DecHitPoints(hero, q->damage);
			actuator_dbgplaywave(0x12, hero->pad2F00);
			hero->moby->hit = 0xff;
		}
	}
	if (hero->state == 0x8e) {
		push = (s128)0;
		held = 1;
	} else {
		f32 gravity = NtscPalSpeedPerSecAdjuster.rate;
		f32 side = gravity * 3.3f * hero->scale;
		f32 up = gravity * 1.7f * hero->scale;

		if (hero->b437)
			side = 0.0f;
		ScaleGetHitMomentum(hero, &push, side, up, big);
		if (big && hit->type == 4 && hero->f2FB4 == 0)
			MulScalarRelativeZ(hero, &push, &push, 2.0f);
	}
	if (light)
		push = (s128)0;
	if (g_gameType == 0) {
		hero->vel.q = push;
		hero->vel2.q = push;
		hero->vel.q = VecLimitLen3(hero->vel.q, scaled(NtscPalSpeedPerSecAdjuster.rate, 3.3f, hero->scale));
		hero->vel2.q = VecLimitLen3(hero->vel2.q, scaled(NtscPalSpeedPerSecAdjuster.rate, 3.3f, hero->scale));
	} else if (0.0f < hero->health) {
		hero->vel.q = vu0_add_xyz(hero->vel.q, push);
		hero->vel2.q = vu0_add_xyz(hero->vel2.q, push);
		if (!light) {
			hero->vel.q = VecLimitLen3(hero->vel.q, scaled(NtscPalSpeedPerSecAdjuster.rate, 3.3f, hero->scale));
			hero->vel2.q = VecLimitLen3(hero->vel2.q, scaled(NtscPalSpeedPerSecAdjuster.rate, 3.3f, hero->scale));
		}
	}
	if (hero->local && !special)
		hero->ops->f40(hero, &push, held, team, light);
	MB_initMobyColorFlash(hero->moby, &hero->f2EBC);
	return 1;
}
