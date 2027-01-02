// GAME_EXTRA_FLAGS: -mvu0-use-vf0-vf6 -ffast-math
// SPDX-License-Identifier: GPL-3.0-only
// License text in ../drawCamera.LICENSE
/*
 * Adapted on 2027-01-02 from OpenRAC rac4-decomp contributors.
 * https://github.com/OpenRAC/rac4-decomp/tree/edeadfc0501c3dcebb85f47b45071e6ea7ea41cd
 * src/game/weapons/mine_explode.c
 * ProjectRYNO types, symbol bindings, vector helpers and boot section layout.
 */
#include "updateVector.h"

typedef struct Moby Moby;
typedef struct Hero Hero;

typedef struct {
	/* 0x00 */ u8 pad0[0x4c];
	/* 0x4c */ s32 (*f4C)(Hero *);
} HeroMethods;

struct Hero {
	/* 0x00 */ u8 pad0[0x14];
	/* 0x14 */ HeroMethods *methods;
	/* 0x18 */ u8 pad18[0x266d - 0x18];
	/* 0x266d */ u8 is_local;
	/* 0x266e */ u8 pad266E[0x26e4 - 0x266e];
	/* 0x26e4 */ u8 *inventory;
	/* 0x26e8 */ u8 pad26E8[0x2cd0 - 0x26e8];
	/* 0x2cd0 */ s128 view_camera_position;
	/* 0x2ce0 */ u8 pad2CE0[0x2f10 - 0x2ce0];
	/* 0x2f10 */ s32 player_index;
	/* 0x2f14 */ s32 team;
};

typedef struct {
	/* 0x00 */ u8 pad0[0x30];
	/* 0x30 */ s32 f30;
	/* 0x34 */ u8 pad34[0x40 - 0x34];
	/* 0x40 */ s128 velocity;
	/* 0x50 */ u8 pad50[0x60 - 0x50];
	/* 0x60 */ s128 up;
	/* 0x70 */ u8 pad70[4];
	/* 0x74 */ s32 f74;
	/* 0x78 */ u8 pad78[0x82 - 0x78];
	/* 0x82 */ s16 f82;
	/* 0x84 */ u8 pad84[0x94 - 0x84];
	/* 0x94 */ u8 f94;
	/* 0x95 */ u8 f95;
	/* 0x96 */ u8 pad96[0xc0 - 0x96];
	/* 0xc0 */ s16 owner_index;
	/* 0xc2 */ s16 fC2;
	/* 0xc4 */ u8 padC4;
	/* 0xc5 */ u8 fC5;
	/* 0xc6 */ s16 fC6;
	/* 0xc8 */ u8 padC8[0xd4 - 0xc8];
	/* 0xd4 */ f32 damage;
	/* 0xd8 */ f32 splash_damage;
	/* 0xdc */ u8 padDC[0xe0 - 0xdc];
	/* 0xe0 */ s32 damage_flags;
	/* 0xe4 */ u8 padE4[0x1fc - 0xe4];
	/* 0x1fc */ s32 f1FC;
	/* 0x200 */ s32 child_depth;
} MineVars;

struct Moby {
	/* 0x00 */ u8 pad0[0x10];
	/* 0x10 */ s128 position;
	/* 0x20 */ u8 f20;
	/* 0x21 */ u8 pad21[2];
	/* 0x23 */ u8 alpha;
	/* 0x24 */ u8 pad24[0x34 - 0x24];
	/* 0x34 */ u16 mode_flags;
	/* 0x36 */ u16 f36;
	/* 0x38 */ u8 pad38[0x67 - 0x38];
	/* 0x67 */ u8 f67;
	/* 0x68 */ u8 pad68[0x70 - 0x68];
	/* 0x70 */ f32 scale;
	/* 0x74 */ u8 pad74[0xac - 0x74];
	/* 0xac */ MineVars *vars;
	/* 0xb0 */ u8 padB0[0xb8 - 0xb0];
	/* 0xb8 */ Moby *parent;
	/* 0xbc */ u16 class_id;
};

typedef struct {
	/* 0x00 */ s128 direction;
	/* 0x10 */ Moby *source_moby;
	/* 0x14 */ s32 f14;
	/* 0x18 */ u8 f18;
	/* 0x19 */ u8 f19;
	/* 0x1a */ u16 f1A;
	/* 0x1c */ f32 amount;
	/* 0x20 */ s32 f20;
	/* 0x24 */ u8 pad24[4];
	/* 0x28 */ s32 f28;
} DamageRecord;

typedef struct {
	/* 0x00 */ u8 pad0[0x18];
	/* 0x18 */ f32 f18;
	/* 0x1c */ u8 pad1C[0x26 - 0x1c];
	/* 0x26 */ s16 f26;
	/* 0x28 */ f32 f28;
	/* 0x2c */ f32 f2C;
	/* 0x30 */ u8 pad30[0x38 - 0x30];
} WeaponInfo;

typedef struct {
	/* 0x00 */ u8 pad0[0x2f];
	/* 0x2f */ u8 f2F;
} LevelInfo;

typedef struct {
	/* 0x00 */ u8 pad0[0x104];
	/* 0x104 */ s32 f104[20];
	/* 0x154 */ s32 f154[20];
	/* 0x1a4 */ u8 pad1A4[0x2a0 - 0x1a4];
} Stats;

typedef struct {
	/* 0x00 */ u8 pad0[0x20];
	/* 0x20 */ f32 f20;
	/* 0x24 */ u8 pad24[4];
	/* 0x28 */ s32 f28;
	/* 0x2c */ f32 f2C;
	/* 0x30 */ u8 pad30[0x470 - 0x30];
} Camera;

typedef struct {
	/* 0x00 */ u8 pad0[8];
	/* 0x08 */ s32 f8;
	/* 0x0c */ u8 padC[0x218 - 0xc];
	/* 0x218 */ s32 f218;
	/* 0x21c */ u8 pad21C[0x258 - 0x21c];
	/* 0x258 */ s32 f258;
	/* 0x25c */ u8 pad25C[0x7f8 - 0x25c];
	/* 0x7f8 */ u8 f7F8;
} Session;

/* What the other players are told about the explosion. */
typedef struct {
	/* 0x00 */ u16 f0;
	/* 0x02 */ u16 f2;
	/* 0x04 */ u16 f4;
	/* 0x08 */ s32 f8;
	/* 0x0c */ s32 fC;
	/* 0x10 */ s32 f10;
	/* 0x14 */ s32 f14;
	/* 0x18 */ u8 f18;
} MineExplodeMessage;

typedef struct {
	/* 0x00 */ s16 indices[64];
} List;

extern Session g_nwInfo;
extern Stats ST_PlayerStatistics[];
extern s32 networkMessageIds[] __asm__("D_002120F8");
extern s32 g_gameType;
extern s32 kInvalidUID;
extern f32 D_220ED8;
extern s32 numSpawnableMobys;
extern Camera GameCamera[];
extern Moby *CollMobyList[];
extern u8 pathData[] __asm__("Paths");
#define mineLists ((List *)(pathData + 0x3f8))

extern void M4249_ImpactFX(Moby *, s128, s128);
extern void M4249_Death(Moby *);
extern void FUN_0041a4a0(s128 *, Moby *, s128 *);
extern Moby *Spawn_Moby4249_mine(Moby *, Hero *, s128 *, s128 *, s32, u32);
extern s32 M4249_GetGround(Moby *, s128 *, s128 *);
extern void M4249_WaterExplode(Moby *);
extern Moby *SpawnMoby_8374(s128, s128, s128, Hero *, s32, f32, s32);
extern void Sticky_StuckState(Moby *, MineVars *, s16, s32, s32);
extern u8 *SpawnMoby_9456(Moby *, Hero *, MineVars *, s32, s32);
extern void SpawnMoby_6295s(Moby *, s32, s128, s32, s32, s32, s32, f32, f32);
extern s32 CollMobysSphere_Fix(s128 *, f32, s32, Moby *, s32);
extern f32 MB_randRange(f32, f32);
extern void CollDamageMobyDirect(Moby *, DamageRecord *);
extern void MB_DeleteMobyFromDynamicGroup(Moby *, s16 *);
extern void MB_BlowCorn(Moby *, s32, s128, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, f32, f32, s32, s32, s32, s32);
extern s32 sound_MobyPlay(s32, s32, Moby *);
extern void WPN_TurnOnHoloShields(s32);
extern void WPN_TurnOffHoloShields(void);
extern s32 GetGadgetLevel(u8 *, s32);
extern f32 GetGadgetDamageDirectly(s32, s32, s32, s32);
extern LevelInfo *GetGadgetDef(s32, s32);
extern WeaponInfo *GetModBasicDefDirectly(s32);
extern WeaponInfo *GetModPostFXDefDirectly(s32);
extern s32 NumModActive(u8 *, s32, s32);
extern void NetSendApplicationMessage(s32, s32, s32, s32, s32, void *);

/* A vector scaled to length 1; a zero vector stays zero. */
static inline s128 unit_of(s128 v)
{
	s128 r = v;

	vu0_normalize(&r);
	return r;
}

/* The upward axis. */
static inline s128 up_axis(void)
{
	s128 r[1];

	r[0] = vu0_rotated_axis();
	return r[0];
}

/* Distance between two points. */
static inline f32 distance(s128 from, s128 to)
{
	s128 saved[2];
	s128 way = vu0_sub_xyz(to, from);
	s32 acc;

	return vu0_read_x(vu0_sqrt(vu0_sum_acc(vu0_mul(way, way), vu0_ones(), acc), saved));
}

/* Distance between two points on the ground. */
static inline f32 distance_flat(s128 from, s128 to)
{
	s128 saved[2];
	s128 way = vu0_sub_xyz(to, from);

	return vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_mul(way, way)), saved));
}

static inline void count_hit(Hero *hero, s32 weapon)
{
	s32 idx = hero->player_index;

	if (idx < 2) {
		ST_PlayerStatistics[idx].f104[weapon]++;
	}
}

static inline void count_miss(Hero *hero, s32 weapon)
{
	s32 idx = hero->player_index;

	if (idx < 2) {
		ST_PlayerStatistics[idx].f154[weapon]++;
	}
}

/* A coordinate in 1/64 of a unit, kept inside the level. */
static inline s32 packed(f32 v)
{
	u16 r[3];
	s32 n;

	v = v > 1024.0f ? 1024.0f : v;
	v = v < 0.0f ? 0.0f : v;
	n = (u16)(s32)(v * 64.0f);
	r[0] = n;
	return n;
}

/* One part of a value that is divided into equal parts. */
static inline f32 part_of(f32 whole, s32 parts)
{
	return whole / (f32)parts;
}

/* The scaled cross product of a vector and an axis. */
static inline s128 right_of(s128 v, const s128 *axis)
{
	s128 b = *axis;

	return vu0_cross_xyz(b, v, b);
}

static inline s128 over(const s128 *axis, s128 v)
{
	return vu0_cross_xyz(v, *axis, v);
}

/* The push of the explosion: mostly up, or mostly forward. */
static inline void push4(s128 *out, s128 up, s128 forward)
{
	if (g_gameType == 0) {
		up = vu0_scale_lit(up, 0.75f);
		*out = vu0_add_apart_xyz(up, vu0_scale_lit(forward, 0.25f));
	} else {
		up = vu0_scale_lit(up, 0.25f);
		*out = vu0_add_apart_xyz(up, vu0_scale_lit(forward, 1.5f));
	}
}

/* Hurts everything near the explosion, harder the closer it is to the middle. */
static inline void hurt_near(Moby *moby, Hero *hero, MineVars *vars)
{
	DamageRecord damage;
	s128 forward;
	f32 radius, power;
	s32 level, extra, count, i;

	power = vars->damage;
	if (hero) {
		level = GetGadgetDef(6, 0)->f2F;
	} else {
		power = GetGadgetDamageDirectly(6, 0, 0, 1);
		level = 0;
	}
	damage.source_moby = moby;
	damage.f14 = vars->damage_flags | 0x80801;
	damage.amount = power;
	damage.f20 = 1;
	damage.f18 = 4;
	damage.f19 = level;
	if (g_gameType == 1) {
		damage.f19 = 3;
	}
	damage.f28 = -1;
	damage.f1A = moby->class_id;
	if (vars->f82 == -1) {
		forward = vars->up;
		forward = unit_of(forward);
	} else {
		forward = up_axis();
	}
	radius = 6.0f;
	if (hero) {
		s32 wide = NumModActive(hero->inventory, 6, 5);

		if (wide > 0) {
			WeaponInfo info = *GetModBasicDefDirectly(5);

			radius += info.f18 * (f32)wide;
		}
		if (g_gameType == 1) {
			WPN_TurnOnHoloShields(hero->team);
		}
		extra = NumModActive(hero->inventory, 6, 4);
	} else {
		extra = 0;
	}
	if (extra > 0) {
		damage.f14 |= 0x20;
		damage.f19 += extra;
	}
	if (vars->fC5 != 0) {
		radius = part_of(radius, 5);
	}
	count = CollMobysSphere_Fix(&moby->position, radius, 0x1000, moby, 0);

	for (i = 0; i < count; i++) {
		s128 away, side;

		away = unit_of(vu0_sub_xyz(CollMobyList[i]->position, moby->position));
		side = unit_of(right_of(away, &forward));
		away = unit_of(over(&forward, side));
		push4(&damage.direction, away, forward);
		damage.direction = vu0_set_w(damage.direction, vu0_w_bits(0x45afdf66));
		damage.direction = vu0_scale_xyz(damage.direction, vu0_float_x((f32)extra * D_220ED8 + 1.0f));
		if (g_gameType == 1) {
			if (hero) {
				f32 from = 3.0f;
				f32 reach = radius;
				f32 far = distance(moby->position, CollMobyList[i]->position);

				reach -= from;
				far -= from;
				if (far < 0.0f) {
					far = 0.0f;
				}
				damage.amount = vars->splash_damage + (reach - far) / reach * (vars->damage - vars->splash_damage);
			} else {
				damage.amount = GetGadgetDamageDirectly(6, 0, 0, 1);
			}
		}
		if (damage.amount > 0.0f) {
			CollDamageMobyDirect(CollMobyList[i], &damage);
		}
	}
	if (g_gameType != 1 && hero) {
		if (count) {
			count_hit(hero, 6);
		} else {
			count_miss(hero, 6);
		}
	}
}

/* The camera of a hero. */
static inline Camera *camera_of(Hero *hero)
{
	return &GameCamera[hero->methods->f4C(hero)];
}

/* Shakes the camera of the hero who threw it, when he is near. */
static inline void shake(Moby *moby, Hero *hero)
{
	f32 far = distance_flat(hero->view_camera_position, moby->position);

	if (far <= 20.0f && hero->is_local) {
		camera_of(hero)->f20 = far < 8.0f ? 0.55f - far * 0.0225f : 0.100000024f;
		camera_of(hero)->f28 = 0x41;
		camera_of(hero)->f2C = 0.0f;
	}
}

/* True while messages are held back. */
static inline s32 is_held(void)
{
	return g_nwInfo.f258;
}

/* Sends a message to every other player. */
static inline void broadcast(const void *packet, s32 size)
{
	if (!is_held()) {
		NetSendApplicationMessage(g_nwInfo.f7F8 | 0x40, g_nwInfo.f8, -1, networkMessageIds[1], size, (void *)packet);
	}
}

/* Tells the other players about the explosion. */
static inline void send(Moby *moby, Hero *hero, MineVars *vars, u8 mode)
{
	MineExplodeMessage packet;
	s128 position;
	s32 x, y, z;

	packet.f18 = 0xe;
	packet.f14 = (hero->player_index << 16) | vars->fC2;
	packet.fC = 0x10;
	if (mode == 1) {
		packet.fC = 0x50;
	}
	position = moby->position;
	x = packed(vec_x(position));
	y = packed(vec_y(position));
	z = packed(vec_z(position));
	packet.f10 = kInvalidUID;
	packet.f8 = g_nwInfo.f218;
	packet.f0 = x;
	packet.f2 = y;
	packet.f4 = z;
	broadcast(&packet, 0x1c);
}

/* Blows up a thrown mine: a second one may jump out of it, everything near is hurt, then come
   the flash or the water splash, the extra shots of its kind, the camera shake and, unless mode
   is 2, the message to the other players. */
void M4249_Detonate(Moby *, Hero *, u8) __asm__("FUN_00415f40");
GAME_SECTION(FUN_00415f40) void M4249_Detonate(Moby *moby, Hero *hero, u8 mode)
{
	MineVars *vars = moby->vars;
	s128 ground, up, forward;

	if (mode == 0 && vars->f1FC != 0 && vars->child_depth < 2 && numSpawnableMobys >= 0x15) {
		s128 velocity;
		Moby *child;
		f32 x = MB_randRange(-8.0f, 8.0f) * 0.016666668f;
		f32 y = MB_randRange(-8.0f, 8.0f) * 0.016666668f;
		f32 z = MB_randRange(3.0f, 8.0f) * 0.016666668f;

		velocity = vu0_pack(vu0_xy_floats(x, y), vu0_z_float(z));
		child = Spawn_Moby4249_mine(moby->parent, hero, &moby->position, &velocity, 1, 0xffffffff);
		if (child != 0) {
			MineVars *child_vars = child->vars;

			if (vars->child_depth != 0) {
				child_vars->child_depth = vars->child_depth + 1;
			} else {
				child_vars->child_depth = 1;
			}
			child_vars->owner_index = vars->owner_index;
			child_vars->fC6 = vars->fC6;
			child->alpha = 0x30;
			child->scale *= 2.0f - (f32)vars->child_depth * 0.5f;
			child->mode_flags |= 0x200;
			child->f36 |= 8;
			child_vars->f1FC = 1;
			FUN_0041a4a0(&moby->position, child, &velocity);
		}
	}
	if (vars->f94 == 0) {
		if (vars->f30 == 0) {
			hurt_near(moby, hero, vars);
		}
	}
	if (g_gameType == 1) {
		WPN_TurnOffHoloShields();
	}
	M4249_GetGround(moby, &ground, &moby->position);
	if (vars->f94 != 0) {
		M4249_WaterExplode(moby);
	} else {
		if (vars->f82 == -1) {
			forward = unit_of(vars->up);
		}
		{
			u64 xy = vu0_pair_const(0, 0);
			u64 zw = vu0_pair_const(0x3f800000, 0);

			up = vu0_pack(xy, zw);
		}
		if (hero && vars->fC6 == 0x10) {
			WeaponInfo info = *GetModPostFXDefDirectly(4);
			s32 level = GetGadgetLevel(hero->inventory, 6);
			f32 power;

			if (level < 10) {
				power = info.f2C * (f32)(level + 1);
			} else {
				power = info.f2C * 10.0f + (f32)(level - 9) * info.f2C * 0.111111f;
			}
			SpawnMoby_6295s(moby, info.f28, 0, 0x800, info.f26 - (info.f26 >> 2), info.f26 + (info.f26 >> 2), 6, 0.16666667f, power);
		}
		if (hero && vars->fC6 == 2) {
			s32 level = GetGadgetLevel(hero->inventory, 6);
			f32 power;

			if (level < 10) {
				power = (f32)(level + 1) * 3.0f;
			} else {
				power = (f32)(level - 9) * 0.333333f + 30.0f;
			}
			if (g_gameType == 1) {
				power = 10.0f;
			}
			SpawnMoby_8374(moby->position, vars->velocity, vars->up, hero, vars->f74, power, 6);
		} else if (hero && vars->fC6 == 4) {
			Sticky_StuckState(moby, vars, -1, 0x10, 0);
			SpawnMoby_9456(moby, hero, vars, 6, vars->f30 != 0);
		} else if (__builtin_fabsf(vu0_lane_z(moby->position) - vu0_lane_z(ground)) < 2.0f) {
			M4249_ImpactFX(moby, 0, up);
		} else if (vars->f95 == 0) {
			M4249_ImpactFX(moby, 0, up);
		}
	}
	moby->f67 = 0;
	sound_MobyPlay(2, 0, moby);
	if (hero) {
		shake(moby, hero);
	}
	if (mode != 2 && hero) {
		send(moby, hero, vars, mode);
	}
	moby->scale *= 1.75f;
	MB_BlowCorn(moby, 3, 0, 3.0f, 6.0f, 3.0f, 6.0f, 0xff, -1.0f, -1.0f, 0xb4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3, 0, 0);
	if (hero) {
		MB_DeleteMobyFromDynamicGroup(moby, mineLists[hero->player_index].indices);
	} else if (vars->owner_index >= 0 && vars->owner_index < 10) {
		MB_DeleteMobyFromDynamicGroup(moby, mineLists[vars->owner_index].indices);
	}
	M4249_Death(moby);
}
