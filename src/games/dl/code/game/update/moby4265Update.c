// GAME_EXTRA_FLAGS: -mvu0-use-vf0-vf8
// SPDX-License-Identifier: GPL-3.0-only
// License text in ../drawCamera.LICENSE
/*
 * Adapted on 2027-01-02 from OpenRAC rac4-decomp contributors.
 * https://github.com/OpenRAC/rac4-decomp/tree/edeadfc0501c3dcebb85f47b45071e6ea7ea41cd
 * src/game/weapons/homing_device_update.c
 * ProjectRYNO types, symbol bindings, vector helpers and boot section layout.
 */
#include "updateVector.h"

typedef struct moby moby_t;
typedef struct hero hero_t;

typedef struct mobyClass {
	/* 0x00 */ u8 pad0[0x10];
	/* 0x10 */ s32 collision;
} mobyClass_t;

typedef struct homingDeviceVars {
	/* 0x00 */ s128 velocity;
	/* 0x10 */ u8 pad10[0x14 - 0x10];
	/* 0x14 */ s16 state_timer;
	/* 0x16 */ u8 owner_index;
	/* 0x17 */ u8 phase;
	/* 0x18 */ f32 width;
	/* 0x1c */ f32 height;
	/* 0x20 */ s16 sound_handle;
	/* 0x22 */ u8 x22;
	/* 0x23 */ s8 x23;
	/* 0x24 */ s32 light_handle;
	/* 0x28 */ s32 x28;
	/* 0x2c */ s16 x2C;
	/* 0x2e */ u8 pad2E[2];
	/* 0x30 */ s16 x30;
	/* 0x32 */ u8 x32;
	/* 0x33 */ u8 x33;
	/* 0x34 */ f32 x34;
	/* 0x38 */ f32 x38;
	/* 0x3c */ f32 x3C;
	/* 0x40 */ moby_t *target;
	/* 0x44 */ u8 pad44[0x4c - 0x44];
	/* 0x4c */ s32 x4C;
	/* 0x50 */ u8 pad50[0x60 - 0x50];
	/* 0x60 */ s128 x60;
	/* 0x70 */ f32 x70;
	/* 0x74 */ f32 x74;
	/* 0x78 */ f32 x78;
	/* 0x7c */ f32 x7C;
} homingDeviceVars_t;

struct moby {
	/* 0x00 */ u8 pad0[0x10];
	/* 0x10 */ s128 position;
	/* 0x20 */ u8 state;
	/* 0x21 */ u8 pad21[0x23 - 0x21];
	/* 0x23 */ u8 alpha;
	/* 0x24 */ mobyClass_t *class_data;
	/* 0x28 */ u8 pad28[0x2c - 0x28];
	/* 0x2c */ u8 hit_slot;
	/* 0x2d */ u8 pad2D[0x34 - 0x2d];
	/* 0x34 */ u16 mode_flags;
	/* 0x36 */ u8 pad36[0x70 - 0x36];
	/* 0x70 */ f32 scale;
	/* 0x74 */ u8 pad74[0x98 - 0x74];
	/* 0x98 */ s32 collision;
	/* 0x9c */ u8 pad9C[0xac - 0x9c];
	/* 0xac */ homingDeviceVars_t *pvars;
	/* 0xb0 */ u8 padB0[0xb8 - 0xb0];
	/* 0xb8 */ moby_t *parent;
	/* 0xbc */ s16 class_id;
	/* 0xbe */ u8 xBE;
	/* 0xbf */ u8 padBF;
	/* 0xc0 */ s128 basis[3];
};

typedef struct heroSub {
	/* 0x00 */ s32 pad0;
	/* 0x04 */ s32 x4;
} heroSub_t;

struct hero {
	/* 0x00 */ u8 pad0[0x40];
	/* 0x40 */ s128 x40;
	/* 0x50 */ u8 pad50[0xa0 - 0x50];
	/* 0xa0 */ s128 position;
	/* 0xb0 */ u8 padB0[0x25cc - 0xb0];
	/* 0x25cc */ s32 state;
	/* 0x25d0 */ u8 pad25D0[0x26e4 - 0x25d0];
	/* 0x26e4 */ s32 inventory;
	/* 0x26e8 */ u8 pad26E8[0x2ef0 - 0x26e8];
	/* 0x2ef0 */ moby_t *moby;
	/* 0x2ef4 */ u8 pad2EF4[0x2f14 - 0x2ef4];
	/* 0x2f14 */ s32 team;
	/* 0x2f18 */ u8 pad2F18[0x2f28 - 0x2f18];
	/* 0x2f28 */ heroSub_t *net_player;
};

typedef struct player {
	/* 0x00 */ u8 pad0[0xa0];
	/* 0xa0 */ s128 position;
	/* 0xb0 */ u8 padB0[0x2f14 - 0xb0];
	/* 0x2f14 */ s32 team;
	/* 0x2f18 */ u8 pad2F18[0x31f0 - 0x2f18];
} player_t;

typedef struct soundInstance {
	/* 0x00 */ u8 pad0[0x10];
	/* 0x10 */ u8 x10;
	/* 0x11 */ u8 pad11[0x1c - 0x11];
	/* 0x1c */ moby_t *moby;
} soundInstance_t;

typedef struct hook {
	/* 0x00 */ void (*x0)(s32);
	/* 0x04 */ u8 pad4[0x24 - 4];
	/* 0x24 */ void (*x24)(void);
} hook_t;

typedef struct target {
	/* 0x00 */ f32 x0;
	/* 0x04 */ u8 pad4[0x14 - 4];
	/* 0x14 */ f32 x14;
} target_t;

typedef struct targetClass {
	/* 0x00 */ u8 pad0[0x46];
	/* 0x46 */ u8 x46;
} targetClass_t;

typedef struct listMoby {
	/* 0x00 */ u8 pad0[0x20];
	/* 0x20 */ u8 x20;
	/* 0x21 */ u8 pad21[3];
	/* 0x24 */ targetClass_t *x24;
	/* 0x28 */ u8 pad28[0x34 - 0x28];
	/* 0x34 */ u16 x34;
} listMoby_t;

extern s32 g_gameType;
extern hero_t *MyHero;
extern s32 *gNumLocalHeroes;
extern player_t g_LocalHero[];
extern moby_t *CollMobyList[];
extern moby_t *CollOutput[];
extern s128 CollOutputIP;
extern s32 pRegistered_PostDraws[1];

extern hero_t *GB_GetHeroFromPlayerIndex(s32);
extern void M4265_AddScrollSpeed(f32 *, f32);
extern f32 FastAddRots(f32, f32);
extern void M4265_SpawnElecPart(moby_t *);
extern s32 WPN_MP_AddGravity(s128 *, s128 *, homingDeviceVars_t *, s32, f32);
extern s32 CollLine_Fix(s128 *, s128 *, s32, moby_t *, s32);
extern void M4265_GrowShield(moby_t *);
extern s32 M4265_DoneGrowing(homingDeviceVars_t *);
extern void M4265_AdjustPosVsGround(moby_t *);
extern s32 FastDecTimer___dupe2(s16 *);
extern void MB_setState(moby_t *, s32, s32);
extern void M4265_CreatePointLight(moby_t *);
extern hook_t *MobyGetInterface___dupe2(s32, s32, s32);
extern s32 MB_FastBsphereCheck(s128, f32, f32 *);
extern void RegisterDrawFunction(void *, void (*)(void), moby_t *);
extern void M4265_DrawFlyingBall(void);
extern void M4265_PostFX_Layer01(void);
extern void M4265_PostFX_HitLayer01(void);
extern void M4265_DrawParticleTrail(moby_t *, s128, s128);
extern s32 M4265_BsphereCheck(moby_t *);
extern void DeletePointLight(s32);
extern soundInstance_t *sound_GetChannelFromHandle(s16);
extern void sound_Kill(s16);
extern s32 M4265_RemoveHoloShield(moby_t *, s32);
extern void WPN_ClearCachedTargets(moby_t *);
extern void DeleteMoby(moby_t *);
extern s32 M4265_HoloShieldCacheFull(s32);
extern void M4265_AddHoloShield(moby_t *, s32);
extern s16 sound_MobyPlay(s32, s32, moby_t *);
extern void M4265_AddGadgetXP(moby_t *, s32);
extern s32 CollMobysSphere_Fix(s128 *, s32, moby_t *, s32, f32);
extern target_t *MB_getTargetVars(moby_t *);
extern s32 WPN_CheckCacheForTargetable(moby_t *, moby_t *);
extern void M4265_SpawnShotParts(moby_t *, f32);
extern void WPN_CacheTarget(moby_t *, moby_t *, s32);
extern f32 GetGadgetDamage(s32, s32, s32, s32);
extern s16 GetActivePostFXMod(s32, s32);
extern s32 NumModActive(s32, s32, s32);
extern void SpawnMoby6249(moby_t *, s128, s128, f32, s32, s32);
extern void FUN_004339c0(moby_t *);
extern s32 FUN_004332b0(u8);
extern void WPN_AddGravity(s128 *, s128 *, f32);
extern void SetMobyAmbientLights(moby_t *, s32, s32, s32);
extern s32 IsMobyPlayingSound(moby_t *, s16);
extern void WPN_UpdateCachedTargets(moby_t *);
extern s8 Lerp(s32, s32, f32);
extern void PostUpdateMoby(moby_t *);

static inline s32 entered(moby_t *m)
{
	if ((m->xBE ^ 1) & 1) {
		m->xBE |= 1;
		return 1;
	}
	return 0;
}

static inline s32 out_of_bounds(s128 p)
{
	s32 r = 0;
	if (vec_x(p) < 2.0f || vec_x(p) > 1021.0f || vec_y(p) < 2.0f || vec_y(p) > 1021.0f
		|| vec_z(p) < 2.0f || vec_z(p) > 1021.0f) {
		r = 1;
	}
	return (u8)r;
}

typedef struct flag {
	/* 0x00 */ u8 f;
} flag_t;

static inline s32 active(heroSub_t *p)
{
	return p->x4 != 0;
}

static inline u8 has_vehicle(hero_t *p)
{
	flag_t r;

	r.f = 0;
	if (p != 0 && p->state != 0x9b) {
		if (p->net_player != 0) {
			r.f = active(p->net_player);
		}
	}
	return r.f;
}

static inline moby_t *vehicle(hero_t *p)
{
	if (has_vehicle(p)) {
		return p->moby;
	}
	return 0;
}

/* Scales the vector to a length; a zero vector stays zero. */
static inline s128 resized(s128 v, f32 length)
{
	return vu0_resize_at(&v, length);
}

/* Squared distance between two points. */
static inline f32 distance2(s128 a, s128 b)
{
	s128 saved[2];
	s128 product = vu0_square(vu0_sub_xyz(a, b));
	s128 sum = vu0_sum_slot_xyz(product, vu0_ones(), &saved[1]);

	saved[0] = sum;
	return vu0_read_x(sum);
}

static inline s32 within(s128 a, s128 b, f32 limit)
{
	s32 r = 1;
	if (!(distance2(a, b) < limit)) {
		r = 0;
	}
	return (u8)r;
}

/* Frees the moby's sound handle and slot when it is destroyed. */
static inline void release(moby_t *moby, homingDeviceVars_t *q)
{
	soundInstance_t *snd;
	if (q->light_handle != -1) {
		DeletePointLight(q->light_handle);
	}
	q->light_handle = -1;
	snd = sound_GetChannelFromHandle(q->sound_handle);
	if (snd != 0 && moby == snd->moby && snd->x10 != 0) {
		sound_Kill(q->sound_handle);
		q->sound_handle = -1;
	}
	M4265_RemoveHoloShield(moby, q->owner_index);
}

static inline void destroy(moby_t *moby, homingDeviceVars_t *q)
{
	release(moby, q);
	if (q->phase >= 9) {
		WPN_ClearCachedTargets(moby);
	}
	DeleteMoby(moby);
}

/* Updates a deployed homing device: flies it, idles it, arms it and fires at a target, then removes it. */
void UpdateMoby_4265(moby_t *) __asm__("FUN_00433f30");
GAME_SECTION(FUN_00433f30) void UpdateMoby_4265(moby_t *moby)
{
	homingDeviceVars_t *pvars = moby->pvars;
	hero_t *hero = GB_GetHeroFromPlayerIndex(pvars->owner_index);
	s128 start_pos = moby->position;
	f32 full_height;
	f32 full_width;
	f32 scale;
	s128 *mtx;
	f32 size;

	if (pvars->phase >= 0x62) {
		pvars->x2C = 1;
	}
	M4265_AddScrollSpeed(&pvars->x70, 0.01f);
	M4265_AddScrollSpeed(&pvars->x7C, 0.006f);
	M4265_AddScrollSpeed(&pvars->x78, 0.005f);
	M4265_AddScrollSpeed(&pvars->x74, 0.015f);
	pvars->x34 = FastAddRots(pvars->x34, 0.0f);
	pvars->x38 = FastAddRots(pvars->x38, pvars->x3C);
	if (pvars->phase >= 9 && moby->state != 0) {
		M4265_SpawnElecPart(moby);
	}
	full_height = 1.6f;
	if (g_gameType == 1) {
		full_height = 1.2f;
	}
	full_width = 3.5f;
	if (g_gameType == 1) {
		full_width = 2.2f;
	}
	switch (moby->state) {
	case 0: {
		s128 aim;
		s128 p0, p1, p2, p3, p4, p5;
		s32 hit;

		if (entered(moby)) {
			pvars->state_timer = 0x14;
		}
		aim = vu0_resize_copy(pvars->x60, 0.2f);
		aim = vu0_add_xyz(aim, moby->position);
		pvars->x22 = WPN_MP_AddGravity(&pvars->x60, &aim, pvars, pvars->x22 != 0, (1.0f / 300.0f));
		moby->position = vu0_add_xyz(moby->position, pvars->velocity);
		if (out_of_bounds(moby->position)) {
			destroy(moby, pvars);
			return;
		}
		{
			u32 where = (u32)moby->basis;

			mtx = (s128 *)where;
		}
		{
			s128 pos = moby->position;
			s128 half = vu0_const_x(0x3f000000);
			s128 step;

			p0 = vu0_sub_xyz(pos, vu0_scale_xyz(mtx[2], half));
			step = vu0_scale_xyz(pvars->velocity, vu0_const_x(0x40400000));
			p1 = vu0_sub_xyz(vu0_add_xyz(pos, step), vu0_scale_xyz(mtx[2], half));
			p2 = vu0_sub_xyz(vu0_add_xyz(pos, mtx[1]), vu0_scale_xyz(mtx[2], half));
			p3 = vu0_sub_xyz(vu0_add_xyz(vu0_add_xyz(pos, mtx[1]), step), vu0_scale_xyz(mtx[2], half));
			p4 = vu0_sub_xyz(vu0_sub_xyz(pos, mtx[1]), vu0_scale_xyz(mtx[2], half));
			p5 = vu0_sub_xyz(vu0_add_xyz(vu0_sub_xyz(pos, mtx[1]), step), vu0_scale_xyz(mtx[2], half));
		}
		hit = 0;
		if (CollLine_Fix(&p0, &p1, 0x82, 0, 0) != 0
			|| CollLine_Fix(&p2, &p3, 0x82, 0, 0) != 0
			|| CollLine_Fix(&p4, &p5, 0x82, 0, 0) != 0) {
			hit = 2;
		}
		M4265_GrowShield(moby);
		if (M4265_DoneGrowing(pvars) == 0) {
			M4265_AdjustPosVsGround(moby);
		}
		if (hit == 0) {
			moby_t *ride = vehicle(hero);
			s32 restore = 0;
			hook_t *hook;

			if (ride != 0 && ride->collision != 0) {
				ride->collision = 0;
				restore = 1;
			}
			hook = MobyGetInterface___dupe2(0x260a, 0, 4);
			if (hook != 0) {
				hook->x0(0);
			}
			if (CollLine_Fix(&start_pos, &moby->position, 0x1000, moby->parent, 0) != 0) {
				moby_t *h = CollOutput[6];
				if (h != 0 && h->state != 0xfe && h->state != 0xfd) {
					if (h->class_id != 0x253a && h->class_id != 0x2554 && h->class_id != 0x2555 && h->class_id != 0x2556) {
						if (h->class_id != 0x2557) {
							hit = 1;
						}
					}
				} else {
					hit = 2;
				}
			}
			if (hook != 0) {
				hook->x0(1);
			}
			if (restore) {
				ride->collision = ride->class_data->collision;
			}
		}
		if (FastDecTimer___dupe2(&pvars->state_timer) != 0 || hit != 0) {
			s128 n, front;
			s128 side;
			register s128 wide __asm__("$3");
			s128 top;
			s128 move;
			s128 up;
			s128 *m;

			move = vu0_resize_copy(pvars->x60, 0.1f);
			moby->position = vu0_add_xyz(moby->position, move);
			MB_setState(moby, 1, -1);
			{
				s128 way = pvars->x60;

				vu0_normalize(&way);
				front = *(volatile s128 *)moby->basis;
				n = way;
			}
			{
				s32 acc;
				s128 ahead;
				f32 length = vu0_load_f(&pvars->width);

				ahead = vu0_from_quad(n);
				side = vu0_cross_acc(front, ahead, front, acc);
				top = vu0_cross_on_acc(ahead, side, ahead, acc);
				side = vu0_resize_self_acc(side, length, &acc);
				wide = side;
				up = vu0_resize_at_line(&n, vu0_load_f(&pvars->height), &acc);
			}
			m = moby->basis;
			m[0] = top;
			m[2] = up;
			m[1] = wide;
		}
		M4265_CreatePointLight(moby);
		if (MB_FastBsphereCheck(vu0_set_w(moby->position, vu0_w_const(0x40c0)), 96.0f, 0) >= 0) {
			RegisterDrawFunction(pRegistered_PostDraws, M4265_DrawFlyingBall, moby);
			M4265_DrawParticleTrail(moby, moby->position, start_pos);
		}
		break;
	}
	case 1:
		if (entered(moby)) {
			pvars->state_timer = 0;
		}
		if (M4265_HoloShieldCacheFull(pvars->owner_index) == 0) {
			M4265_AddHoloShield(moby, pvars->owner_index);
		}
		pvars->x4C = 0;
		pvars->x34 = 0.0f;
		pvars->x38 = 0.0f;
		pvars->target = 0;
		pvars->x23 = 0x14;
		sound_MobyPlay(1, 0, moby);
		MB_setState(moby, 2, -1);
		break;
	case 2: {
		s128 move;

		if (out_of_bounds(moby->position)) {
			release(moby, pvars);
			DeleteMoby(moby);
			return;
		}
		M4265_CreatePointLight(moby);
		M4265_GrowShield(moby);
		if (full_width <= pvars->width && full_height <= pvars->height) {
			MB_setState(moby, 7, -1);
		}
		move = vu0_resize_copy(pvars->x60, 0.01f);
		moby->position = vu0_add_xyz(moby->position, move);
		if (M4265_BsphereCheck(moby) != 0) {
			RegisterDrawFunction(pRegistered_PostDraws, M4265_PostFX_Layer01, moby);
			M4265_DrawParticleTrail(moby, moby->position, start_pos);
		}
		break;
	}
	case 4: {
		f32 t;
		s32 first = entered(moby);

		if (first) {
			pvars->x28++;
			pvars->x30 = 0x28;
			sound_MobyPlay(2, 0, moby);
			M4265_AddGadgetXP(moby, 1);
			if (pvars->phase >= 9) {
				s32 i;
				s32 count = CollMobysSphere_Fix(&moby->position, 1, MyHero->moby, 0, 16.0f);
				for (i = 0; i < count; i++) {
					moby_t *m = CollMobyList[i];
					target_t *tg = MB_getTargetVars(m);

					if (m != vehicle(hero) && m != 0 && m->state != 0xfe && m->state != 0xfd && m->class_data != 0
						&& ((targetClass_t *)m->class_data)->x46 == 5 && (m->mode_flags & 0x1000)
						&& WPN_CheckCacheForTargetable(moby, m) != 0 && tg != 0 && tg->x0 > 0.0f && !(m->mode_flags & 2)) {
						pvars->target = m;
					}
				}
			}
			if (g_gameType == 0) {
				hook_t *hook = MobyGetInterface___dupe2(0x2682, 0, 0x28);
				if (hook != 0 && hook->x24 != 0) {
					hook->x24();
				}
			}
		}
		t = (f32)pvars->x30 / 40.0f;
		if (FastDecTimer___dupe2(&pvars->x30) != 0) {
			moby->state = 3;
			pvars->x30 = 0x28;
			if (pvars->phase >= 9 && pvars->target != 0 && pvars->target->state != 0xfe && pvars->target->state != 0xfd) {
				target_t *tg = MB_getTargetVars(pvars->target);
				if (tg != 0 && tg->x0 > 0.0f && !(pvars->target->mode_flags & 2)) {
					s128 dir;
					s128 way;
					f32 range;

					dir = pvars->target->position;
					dir = vu0_add_xyz(dir, vu0_scale_xyz(hero->x40, vu0_load_x(tg->x14)));
					sound_MobyPlay(5, 0, moby);
					way = vu0_sub_xyz(dir, moby->position);
					dir = way;
					dir = resized(dir, 1.25f);
					WPN_CacheTarget(moby, pvars->target, 0x23);
					range = GetGadgetDamage(hero->inventory, 8, 0, 1);
					SpawnMoby6249(moby, moby->position, dir, range, GetActivePostFXMod(hero->inventory, 8),
								  NumModActive(hero->inventory, 8, 4));
					break;
				}
			}
			pvars->target = 0;
		} else if (pvars->phase >= 9) {
			if (pvars->target != 0 && pvars->target->state != 0xfe && pvars->target->state != 0xfd && M4265_BsphereCheck(moby) != 0) {
				RegisterDrawFunction(pRegistered_PostDraws, M4265_PostFX_HitLayer01, moby);
				M4265_SpawnShotParts(moby, t * 0.4f);
			}
		}
	}
	case 3:
	case 7: {
		hero_t *r = GB_GetHeroFromPlayerIndex(pvars->owner_index);
		s32 team;
		s32 i;
		s32 found;
		player_t *player;
		s128 *m;
		s128 *pos;
		hook_t *hook;
		s128 from;
		s128 to;

		if (r != 0) {
			team = r->team;
		} else {
			team = pvars->x33;
		}
		found = 0;
		for (i = 0, player = &g_LocalHero[0]; i < *gNumLocalHeroes; i++, player = &g_LocalHero[i]) {
			if (player->team != team && distance2(player->position, moby->position) < 25.0f) {
				found = 1;
				break;
			}
		}
		if (g_gameType != 1 || found != 0) {
			FUN_004339c0(moby);
		}
		if (moby->state == 7) {
			MB_setState(moby, 3, -1);
			if (g_gameType == 1) {
				if (pvars->phase != 0) {
					pvars->state_timer = 0x5dc;
				} else {
					pvars->state_timer = 0x384;
				}
			} else {
				pvars->state_timer = (s32)((f32)FUN_004332b0(pvars->phase) * 60.0f);
			}
		}
		pos = &moby->position;
		from = *pos;
		m = moby->basis;
		to = vu0_sub_xyz(from, vu0_scale_xyz(m[2], vu0_float_x(full_height)));
		hook = MobyGetInterface___dupe2(0x260a, 0, 4);
		if (hook != 0) {
			hook->x0(0);
		}
		if (CollLine_Fix(&from, &to, 0, 0, 0) == 0) {
			WPN_AddGravity(pos, &pvars->velocity, (1.0f / 180.0f));
			pvars->velocity = vu0_resize_copy(pvars->velocity, 0.116666675f);
			moby->position = vu0_add_xyz(moby->position, pvars->velocity);
		} else if ((g_gameType != 1 || CollLine_Fix(&from, &to, 0x2002, 0, 0) != 0) && pvars->x32 == 0
				   && within(CollOutputIP, moby->position, full_height * full_height * 0.85f)) {
			moby->position = vu0_add_xyz(moby->position, vu0_scale_xyz(m[2], vu0_const_x(0x3c888889)));
		} else {
			pvars->x32 = 1;
		}
		if (hook != 0) {
			hook->x0(1);
		}
		if (pvars->state_timer < 0xb4) {
			if (pvars->x23 > 0) {
				SetMobyAmbientLights(moby, 0xff, 0, 0);
			} else {
				SetMobyAmbientLights(moby, 0, 0, 0);
			}
			if (pvars->x23 == 0x14) {
				sound_MobyPlay(3, 0, moby);
			}
			if (--pvars->x23 < -0x13) {
				pvars->x23 = 0x14;
			}
		}
		if (FastDecTimer___dupe2(&pvars->state_timer) != 0) {
			MB_setState(moby, 5, -1);
		}
		M4265_GrowShield(moby);
		if (IsMobyPlayingSound(moby, pvars->sound_handle) == 0) {
			pvars->sound_handle = sound_MobyPlay(0, 4, moby);
		}
		if (M4265_BsphereCheck(moby) != 0) {
			RegisterDrawFunction(pRegistered_PostDraws, M4265_PostFX_Layer01, moby);
		}
		if (pvars->phase >= 9) {
			WPN_UpdateCachedTargets(moby);
		}
		break;
	}
	case 5: {
		f32 t;

		if (entered(moby)) {
			pvars->state_timer = 0x14;
		}
		t = (f32)pvars->state_timer / 20.0f;
		if (FastDecTimer___dupe2(&pvars->state_timer) != 0) {
			destroy(moby, pvars);
			return;
		}
		if (M4265_BsphereCheck(moby) != 0) {
			moby->alpha = Lerp(0, 0x32, t);
			RegisterDrawFunction(pRegistered_PostDraws, M4265_PostFX_Layer01, moby);
		}
		break;
	}
	}
	size = pvars->width;
	scale = moby->scale;
	moby->hit_slot = 0xff;
	moby->scale = size * scale;
	moby->collision = moby->class_data->collision;
	PostUpdateMoby(moby);
	moby->scale = scale;
	moby->collision = 0;
}
