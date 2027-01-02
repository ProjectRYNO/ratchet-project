// GAME_EXTRA_FLAGS: -mvu0-use-vf0-vf5 -ffast-math
// SPDX-License-Identifier: GPL-3.0-only
// License text in ../drawCamera.LICENSE
/*
 * Adapted on 2027-01-02 from OpenRAC rac4-decomp contributors.
 * https://github.com/OpenRAC/rac4-decomp/tree/edeadfc0501c3dcebb85f47b45071e6ea7ea41cd
 * src/game/weapons/mine_update.c
 * ProjectRYNO types, symbol bindings, vector helpers and boot section layout.
 */
#include "updateVector.h"

typedef struct {
	/* 0x00 */ f32 x;
	/* 0x04 */ f32 y;
	/* 0x08 */ f32 z;
	/* 0x0c */ f32 w;
} __attribute__((aligned(16))) Vector;

typedef struct {
	/* 0x00 */ u8 pad0[0x10];
	/* 0x10 */ s32 collision;
	/* 0x14 */ u8 pad14[0x10];
	/* 0x24 */ f32 scale;
	/* 0x28 */ u8 pad28[0x46 - 0x28];
	/* 0x46 */ u8 kind;
} Class;

struct MineVars;

typedef struct Moby {
	/* 0x00 */ u8 pad0[0xc];
	/* 0x0c */ f32 bounding_radius;
	/* 0x10 */ s128 pos;
	/* 0x20 */ u8 state;
	/* 0x21 */ u8 pad21[2];
	/* 0x23 */ u8 alpha;
	/* 0x24 */ Class *cls;
	/* 0x28 */ u8 pad28[4];
	/* 0x2c */ u8 hit_slot;
	/* 0x2d */ u8 pad2D[3];
	/* 0x30 */ u8 f30;
	/* 0x31 */ u8 pad31[3];
	/* 0x34 */ u16 flags;
	/* 0x36 */ u8 pad36[0x60 - 0x36];
	/* 0x60 */ s32 color;
	/* 0x64 */ u8 pad64[3];
	/* 0x67 */ u8 f67;
	/* 0x68 */ u8 pad68[8];
	/* 0x70 */ f32 scale;
	/* 0x74 */ u8 pad74[0x98 - 0x74];
	/* 0x98 */ s32 collision;
	/* 0x9c */ s32 f9C;
	/* 0xa0 */ u8 padA0[0xac - 0xa0];
	/* 0xac */ struct MineVars *vars;
	/* 0xb0 */ u8 padB0[8];
	/* 0xb8 */ struct Moby *parent;
	/* 0xbc */ s16 type;
	/* 0xbe */ u8 padBE[0xf0 - 0xbe];
	/* 0xf0 */ f32 rot[3];
} Moby;

typedef struct MineVars {
	/* 0x00 */ u8 pad0[0x30];
	/* 0x30 */ Moby *attached_moby;
	/* 0x34 */ u8 pad34[0xc];
	/* 0x40 */ s128 velocity;
	/* 0x50 */ u8 pad50[0x10];
	/* 0x60 */ s128 f60;
	/* 0x70 */ u8 pad70[0x10];
	/* 0x80 */ s16 f80;
	/* 0x82 */ s16 f82;
	/* 0x84 */ f32 f84;
	/* 0x88 */ u8 pad88[4];
	/* 0x8c */ Moby *f8C;
	/* 0x90 */ f32 f90;
	/* 0x94 */ u8 f94;
	/* 0x96 */ s16 f96;
	/* 0x98 */ Moby *f98;
	/* 0x9c */ s16 f9C;
	/* 0x9e */ s16 f9E;
	/* 0xa0 */ s32 fA0;
	/* 0xa4 */ f32 fA4;
	/* 0xa8 */ f32 fA8;
	/* 0xac */ s32 sound_handle;
	/* 0xb0 */ f32 fB0;
	/* 0xb4 */ f32 fB4;
	/* 0xb8 */ s32 fB8;
	/* 0xbc */ u8 padBC[4];
	/* 0xc0 */ u16 owner_index;
	/* 0xc2 */ s16 fC2;
	/* 0xc4 */ u8 fC4;
	/* 0xc5 */ u8 fC5;
	/* 0xc6 */ s16 fC6;
	/* 0xc8 */ u8 padC8[0xc];
	/* 0xd4 */ f32 damage;
	/* 0xd8 */ f32 splash_damage;
	/* 0xdc */ s32 fuse_timer;
	/* 0xe0 */ s32 damage_flags;
	/* 0xe4 */ u8 padE4[0x110 - 0xe4];
	/* 0x110 */ s128 f110;
	/* 0x120 */ u8 pad120[0x30];
	/* 0x150 */ s128 f150;
	/* 0x160 */ u8 pad160[0x1f0 - 0x160];
	/* 0x1f0 */ u8 f1F0;
	/* 0x1f4 */ Moby *f1F4;
	/* 0x1f8 */ s32 f1F8;
	/* 0x1fc */ s32 f1FC;
	/* 0x200 */ s32 f200;
} MineVars;

typedef struct {
	/* 0x00 */ u8 pad0[0xf0];
	/* 0xf0 */ s128 fF0;
	/* 0x100 */ u8 pad100[0x404 - 0x100];
	/* 0x404 */ s16 f404;
	/* 0x406 */ u8 pad406[4];
	/* 0x40a */ s16 damage_boost_timer;
	/* 0x40c */ u8 pad40C[0x22f0 - 0x40c];
	/* 0x22f0 */ Moby *weapon_moby;
	/* 0x22f4 */ u8 pad22F4[0x2663 - 0x22f4];
	/* 0x2663 */ u8 weapons_disabled;
	/* 0x2664 */ u8 pad2664[0x26e4 - 0x2664];
	/* 0x26e4 */ s32 inventory;
	/* 0x26e8 */ u8 pad26E8[0x2e20 - 0x26e8];
	/* 0x2e20 */ f32 health;
	/* 0x2e24 */ u8 pad2E24[0x2ef0 - 0x2e24];
	/* 0x2ef0 */ Moby *moby;
	/* 0x2ef4 */ u8 pad2EF4[0x2f10 - 0x2ef4];
	/* 0x2f10 */ s32 player_index;
	/* 0x2f14 */ s32 team;
	/* 0x2f18 */ u8 pad2F18[0x2fb0 - 0x2f18];
	/* 0x2fb0 */ f32 damage_multiplier;
} Hero;

struct Unit;

typedef struct {
	/* 0x00 */ u8 pad0[0x1c];
	/* 0x1c */ s32 (*f1C)(struct Unit *, s32);
} Methods;

typedef struct Unit {
	/* 0x00 */ u32 id;
	/* 0x04 */ u8 pad4[0x10];
	/* 0x14 */ Methods *methods;
	/* 0x18 */ u8 pad18[0x2b8 - 0x18];
	/* 0x2b8 */ struct Unit *f2B8;
	/* 0x2bc */ u8 pad2BC[0x25cc - 0x2bc];
	/* 0x25cc */ s32 f25CC;
	/* 0x25d0 */ u8 pad25D0[4];
	/* 0x25d4 */ s32 f25D4;
	/* 0x25d8 */ u8 pad25D8[0x2659 - 0x25d8];
	/* 0x2659 */ u8 f2659;
	/* 0x265a */ u8 pad265A[0x266d - 0x265a];
	/* 0x266d */ u8 f266D;
	/* 0x266e */ u8 pad266E[0x2df0 - 0x266e];
	/* 0x2df0 */ s32 f2DF0;
} Unit;

typedef struct {
	/* 0x00 */ u8 pad0[0x18];
	/* 0x18 */ Moby *hit;
	/* 0x1c */ s32 count;
	/* 0x20 */ Vector pos;
	/* 0x30 */ Vector f30;
	/* 0x40 */ Vector normal;
} Contact;

typedef struct {
	/* 0x00 */ s128 v;
	/* 0x10 */ Moby *f10;
	/* 0x14 */ s32 f14;
	/* 0x18 */ u8 f18;
	/* 0x19 */ u8 f19;
	/* 0x1a */ s16 f1A;
	/* 0x1c */ f32 f1C;
	/* 0x20 */ s32 f20;
	/* 0x24 */ s32 pad24[3];
} DamageRecord;

typedef struct {
	/* 0x00 */ u8 pad0[0x20];
	/* 0x20 */ Moby *f20;
} Hit;

typedef struct {
	/* 0x00 */ u8 pad0[0x3c];
	/* 0x3c */ Moby *moby;
} HitSlot;

typedef struct {
	/* 0x00 */ s32 pad0;
	/* 0x04 */ s32 f4;
	/* 0x08 */ u8 pad8[0x54];
	/* 0x5c */ Moby *f5C;
} Link;

typedef struct {
	/* 0x00 */ s32 pad0[9];
	/* 0x24 */ s16 pad24;
	/* 0x26 */ s16 f26;
	/* 0x28 */ s32 pad28[4];
} Item;

typedef struct {
	/* 0x00 */ u8 pad0[0x10];
	/* 0x10 */ u8 f10;
	/* 0x11 */ u8 pad11[0xb];
	/* 0x1c */ Moby *f1C;
} SoundInstance;

typedef struct {
	/* 0x00 */ u8 pad0[0x14];
	/* 0x14 */ f32 f14;
} Body;

typedef struct {
	/* 0x00 */ u8 pad0[0x2e8];
	/* 0x2e8 */ f32 f2E8;
} Health;

typedef struct {
	/* 0x00 */ u16 pos[3];
	/* 0x08 */ s32 f8;
	/* 0x0c */ s32 fC;
	/* 0x10 */ s32 f10;
	/* 0x14 */ s32 f14;
	/* 0x18 */ u8 f18;
} MineMessage;

typedef struct {
	/* 0x00 */ u8 pad0[8];
	/* 0x08 */ s32 f8;
	/* 0x0c */ u8 padC[0x218 - 0xc];
	/* 0x218 */ s32 f218;
	/* 0x21c */ u8 pad21C[0x258 - 0x21c];
	/* 0x258 */ s32 f258;
	/* 0x25c */ u8 pad25C[0x7f8 - 0x25c];
	/* 0x7f8 */ u8 f7F8;
} Net;

typedef struct {
	/* 0x00 */ s16 indices[64];
} List;

extern s32 g_gameType;
extern s32 worldUpdateTime;
extern f32 D_220ED8;
extern s32 kGidObjectTypeMask;
extern s32 kGidObjectTypeShift;
extern s32 FXSpawn[2];
extern void *pRegistered_PostDraws;
extern s32 WaterTiles;
extern s32 WaterTileCnt;
extern Contact CollOutput;
extern HitSlot CollDamage[];
extern Moby *CollMobyList[];
extern s32 D_3CFB38[];
extern Moby *MobyTargetableList[];
extern u8 pathData[] __asm__("Paths");
#define mineLists ((List *)(pathData + 0x3f8))
extern s32 networkMessageIds[] __asm__("D_002120F8");
extern s32 Level;
extern Net g_nwInfo;

extern void MB_GhostMe(Moby *);
extern s32 MB_Level99ColorTimeBased(s32);
extern void DeleteMoby(Moby *);
extern Hero *GB_GetHeroFromPlayerIndex(s16);
extern f32 GetGadgetDamage(s32, s32, s32, s32);
extern f32 GetGadgetDamageDirectly(s32, s32, s32, s32);
extern s16 GetActivePostFXMod(s32, s32);
extern s32 NumModActive(s32, s32, s32);
extern s32 FastDecTimer(s32 *);
extern s32 FastDecTimer___dupe2(s16 *);
extern void ShadowVolume_Fire(void *, Moby *, s128, s32, f32, s32, s32);
extern Hit *_MB_damage(Moby *, s32, s32);
extern Unit *GB_GetDamager(Moby *);
extern void M4249_SetStateDetonate(Moby *, Hero *, Moby *);
extern Link *MB_GetMoveVars_2(Moby *);
extern void MB_setState(Moby *, u8, s32);
extern Item *GetModPostFXDefDirectly(s32);
extern Item *GetModBasicDefDirectly(s32);
extern void Sticky_StickingState(Moby *, MineVars *, s16, s32, s32, s32, s32);
extern void Sticky_StuckState(Moby *, MineVars *, s16, s32, s32);
extern s32 WPN_MP_AddGravity(s128 *, s128 *, s128 *, s32, f32);
extern s32 MB_rand(s32);
extern s32 MB_randRangeInt(s32, s32);
extern f32 CollWaterHeight(s128, s128 *);
extern f32 MB_randRange(f32, f32);
extern f32 MB_randRot(void);
extern void SpawnPart_034(s128 *, s128 *, u32, f32, f32);
extern u8 *GetGadgetDef(s32, s32);
extern f32 FastSin(f32);
extern f32 FastAddRots(f32, f32);
extern void WPN_TurnOnHoloShields(s32);
extern void WPN_TurnOffHoloShields(void);
extern s32 CollLine_Fix(s128 *, s128 *, s32, Moby *, s32);
extern s32 M4249_IsMobyAnEnemy(s32, Moby *, s32);
extern void CollDamageMobyDirect(Moby *, DamageRecord *);
extern s32 CollHotspot(void);
extern void WaterTile_PutDrop(s32, s32, s32, f32, f32, f32, f32);
extern Moby *SpawnMoby_775(void *, u8, u8, f32, f32);
extern void SpawnPart_035(s128 *, s128 *, s32, s32);
extern Unit *GetObject___dupe3(Moby *);
extern f32 GetGroundZ(s128, s32, s32, f32, f32);
extern f32 GetGroundZNoWater(s128);
extern s128 VecReflect3(s128, s128);
extern s128 MB_RandomizeVector(f32);
extern f32 FastArcTan(f32, f32);
extern f32 mpFlockRotateAngTowardAng(f32, f32, f32);
extern void M4249_FX_InitLightning(Moby *);
extern s32 MB_getTrackVars(Moby *);
extern void M4249_GetGround(Moby *, s128 *, s128 *);
extern void M4249_AddRelativeZ(Moby *, s128 *, f32);
extern f32 M4249_RelativeZ(Moby *, s128 *);
extern void M4249_KillRelativeZVel(Moby *);
extern s32 CollMobysSphere_Fix(s128 *, s32, Moby *, DamageRecord *, f32);
extern s32 CollSphere_Fix(s128 *, s32, Moby *, f32);
extern void Delt(f32 *, f32, f32);
extern void MB_TrackMoby_OneFrame(Moby *, Moby *, s128, f32 *, s128 *, f32 *);
extern SoundInstance *sound_GetChannelFromHandle(s16);
extern void sound_Kill(s32);
extern Health *GB_GetVehicleForMoby(Moby *);
extern s32 GetJuggSafeTeam(Hero *);
extern s32 FastTweenColor(s32, s32, f32);
extern s32 IsMobyPlayingSound(Moby *, s16);
extern s32 sound_MobyPlay(s32, s32, Moby *);
extern s16 GetGadgetLevel(s32, s32);
extern void SetCollDamIn(DamageRecord *, Moby *, s32, f32, s128);
extern void MB_SwingMotion(Moby *, f32 *, f32 *, f32, f32, f32);
extern s32 M4249_IgnoreMoby(Moby *);
extern f32 MB_WrapRot(f32);
extern Body *MB_getTargetVars(Moby *);
extern void AddGravity(f32, Unit *, s128 *, s128 *);
extern void NetSendApplicationMessage(s32, s32, s32, s32, s32, MineMessage *);
extern void MB_genericExplosion(Moby *, s128, s32, f32, f32);
extern void MB_DeleteMobyFromDynamicGroup(Moby *, List *);
extern void M4249_Death(Moby *);
extern void M4249_Detonate(Moby *, Hero *, u8) __asm__("FUN_00415f40");
extern void M4249_PostFX_Draw(Moby *);
extern void RegisterDrawFunction(void *, void (*)(Moby *), Moby *);
extern void MB_RegisterLameShadow(Moby *, f32, f32);

/* The collision flags of a mine. */
s32 M4249_LEVEL_COLL_FLAGS GAME_GP_DATA = 2;

static inline f32 dot(s128 a, s128 b)
{
	s128 saved[1];
	s128 sum = vu0_sum_lo_xyz(vu0_mul(a, b), vu0_ones());

	saved[0] = sum;
	return vu0_read_x(sum);
}

static inline f32 length(s128 v)
{
	s128 saved[2];

	return vu0_read_x(vu0_sqrt(vu0_sum_lo_xyz(vu0_mul(v, v), vu0_ones()), saved));
}

/* The length of the x and y part of v. */
static inline f32 length_xy(s128 v)
{
	s128 saved[2];

	return vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_mul(v, v)), saved));
}

/* Whether a and b are more than limit and a margin apart. */
static inline s32 is_farther(s128 a, s128 b, f32 limit)
{
	return length(vu0_sub_xyz(a, b)) > limit + 4.0f;
}

/* v with a length of one; a zero vector stays zero. */
static inline s128 unit(s128 v)
{
	s128 r;
	s128 *at = &r;

	r = v;
	vu0_normalize(at);
	return r;
}

static inline void normalize(s128 *v)
{
	*v = unit(*v);
}

static inline void add_z(s128 *p, s128 z)
{
	*p = vu0_add_z(*p, z);
}

static inline s32 has(u64 bits, s32 mask)
{
	return (bits & mask) != 0;
}

static inline void place_z(s128 *p, f32 z)
{
	*p = vu0_set_z(*p, vu0_float_x(z));
}

static inline void advance(f32 *p, f32 step)
{
	*p = FastAddRots(*p, step);
}

static inline void add_to(s128 *p, s128 v)
{
	*p = vu0_add_xyz(*p, v);
}

/* The z axis. */
static inline s128 axis(void)
{
	s128 saved[1];

	saved[0] = vu0_rotated_axis();
	return saved[0];
}

static inline s128 ones(void)
{
	s128 saved[1];

	saved[0] = vu0_ones_here();
	return saved[0];
}

static inline void store_ones(s128 *p)
{
	*p = ones();
}

static inline s128 load(const s128 *v)
{
	return *v;
}

/* v turned about the z axis into the frame at an angle. */
static inline s128 turn(s128 out, s128 v, f32 angle)
{
	f32 sc[2];
	f32 x, y, z;
	s32 vf15;
	s128 r;

	r = vu0_call_c60(angle, vf15);
	sc[0] = vec_x(r);
	sc[1] = vec_x(__builtin_prot3w(r));
	x = vec_x(v);
	y = vec_y(v);
	z = vec_z(v);
	return vu0_set_xyz(out, vu0_join(vu0_quad_floats(x * sc[1] + y * sc[0], y * sc[1] - x * sc[0]), vu0_z_and_zero(z)));
}

/* Tilts the object towards a surface with this normal. */
static inline void tilt(Moby *moby, s128 r, f32 step)
{
	f32 x = vec_x(r);
	f32 y = vec_y(r);
	f32 z = vec_z(r);

	moby->rot[0] = mpFlockRotateAngTowardAng(moby->rot[0], -FastArcTan(__builtin_sqrtf(x * x + z * z), y), step);
	moby->rot[1] = mpFlockRotateAngTowardAng(moby->rot[1], FastArcTan(z, x), step);
}

/* The last hit on the object, if it is in the mask. */
static inline Hit *last_hit(Moby *moby, s32 mask, s32 kind)
{
	if (moby->hit_slot == 0xff || (&CollDamage[0] + moby->hit_slot)->moby != moby) {
		return 0;
	}
	return _MB_damage(moby, mask, kind);
}

/* The unit of an object when it is a player, else 0. */
static inline Unit *player_of(Moby *moby)
{
	Unit *unit = GetObject___dupe3(moby);
	Unit *player = 0;

	if (unit != 0) {
		player = ((unit->id & kGidObjectTypeMask) >> kGidObjectTypeShift) ? 0 : unit;
	}
	return player;
}

/* Moves a player's position down to its body. */
static inline void lower(Moby *moby, Body *body, s128 *out, s128 *pos)
{
	Unit *player = player_of(moby);

	if (player != 0) {
		AddGravity(-body->f14, player, out, pos);
	}
}

static inline s32 sound_playing(Moby *moby, s32 id)
{
	s32 playing = 0;
	SoundInstance *sound = sound_GetChannelFromHandle(id);

	if (sound != 0 && moby == sound->f1C) {
		playing = sound->f10 != 0;
	}
	return playing;
}

static inline void stop_sound(Moby *moby, MineVars *vars)
{
	SoundInstance *sound = sound_GetChannelFromHandle(vars->sound_handle);

	if (sound != 0 && moby == sound->f1C && sound->f10 != 0) {
		sound_Kill(vars->sound_handle);
		vars->sound_handle = -1;
	}
}

/* Back to the colour of the mine's owner. */
static inline void reset_color(Moby *moby, MineVars *vars)
{
	moby->color = vars->f1F8;
	if (vars->f1FC == 2) {
		moby->color = MB_Level99ColorTimeBased(0x80);
	}
}

static inline void set_vec(s128 *p, s128 v)
{
	*p = v;
}

/* A direction at an angle, with a random speed upwards. */
static inline s128 spray(f32 angle, f32 size)
{
	f32 sc[2];
	f32 x, y;
	s32 vf15;
	s128 lanes;

	lanes = vu0_call_c60(angle, vf15);
	sc[0] = vec_x(lanes);
	sc[1] = vec_x(__builtin_prot3w(lanes));
	y = sc[0] * size;
	x = sc[1] * size;
	return vu0_join(vu0_quad_xy(x, y), vu0_z_float(MB_randRange(0.0500000045f, 0.10833334f)));
}

static inline void copy_vec(s128 *to, const s128 *from)
{
	*to = *from;
}

static inline void set_angle(f32 *p, f32 angle)
{
	*p = angle;
}

/* Raises the homing speed up to a limit. */
static inline void speed_up(MineVars *vars, f32 gain, f32 limit)
{
	vars->f84 += gain;
	if (vars->f84 > limit) {
		vars->f84 = limit;
	}
}

/* The hero's damage upgrades. */
static inline s32 upgrades(Hero *hero)
{
	return hero != 0 ? NumModActive(hero->inventory, 6, 4) : 0;
}

/* Whether a surface material keeps nothing on it. */
static inline s32 is_loose(s32 material)
{
	switch (material) {
	case 0:
	case 1:
	case 3:
	case 4:
	case 5:
	case 6:
	case 8:
	case 11:
	case 12:
	case 13:
		return 1;
	}
	return 0;
}

/* How much of a time span has passed, from 0 to 1. */
static inline void fade(f32 *t, s32 time, f32 length)
{
	*t = (f32)time / length;
	*t = *t < 1.0f ? *t : 1.0f;
	*t = *t > 0.0f ? *t : 0.0f;
}

/* A coordinate as a 10.6 fixed point number. */
static inline void pack_to(u16 *word, f32 x)
{
	u16 fixed;

	x = x < 1024.0f ? x : 1024.0f;
	x = x > 0.0f ? x : 0.0f;
	fixed = (s32)(x * 64.0f);
	*word = fixed;
}

static inline u16 pack_coordinate(f32 x)
{
	u16 word;

	pack_to(&word, x);
	return word;
}

static inline void pack_position(u16 *out, s128 v)
{
	out[0] = pack_coordinate(vec_x(v));
	out[1] = pack_coordinate(vec_y(v));
	out[2] = pack_coordinate(vec_z(v));
}

/*
 * Updates a thrown mine: flight, water, landing or sticking to a surface, arming, homing on the nearest target and going off.
 * The disc reads three slots before anything is written to them, and so does this:
 * - facing_up, whose w lane turn() keeps, in the bounce off another mine (0x250(sp), read at 41852C) and in the landing
 *   (0x270(sp), read at 418E2C);
 * - part, compared with the hit object also when the target has no part (0x2b0(sp), read at 41A05C).
 */
void UpdateMoby_4249_mine(Moby *) __asm__("FUN_00417038");
GAME_SECTION(FUN_00417038) void UpdateMoby_4249_mine(Moby *moby)
{
	MineVars *vars = moby->vars;
	Hero *hero;
	s32 moving;
	s32 line_hit;
	s128 dir, prev, hover;
	f32 f, k;

	if (vars->f1FC == 0) {
		if (g_gameType != 1 || moby->state != 0) {
			moby->alpha = 0x80;
		}
	} else {
		moby->alpha = 0x60;
		moby->flags |= 0xa00;
		MB_GhostMe(moby);
		if (vars->f1FC == 2) {
			moby->color = MB_Level99ColorTimeBased(0x80);
		}
	}
	f = 0.0f;
	moving = 0;
	if (vars->owner_index >= 10) {
		DeleteMoby(moby);
		return;
	}
	hero = GB_GetHeroFromPlayerIndex(vars->owner_index);
	if (hero == 0 || hero->moby == 0 || hero->moby->state == 0xfe || hero->moby->state == 0xfd ||
		moby->parent->type != hero->moby->type || moby->parent != hero->moby) {
		M4249_Detonate(moby, hero, 0);
		return;
	}
	if (moby->state == 0) {
		vars->fuse_timer = hero->damage_boost_timer;
		vars->damage = GetGadgetDamage(hero->inventory, 6, 0, (s32)hero->damage_multiplier);
		if (vars->damage == 0.0f) {
			vars->damage = GetGadgetDamageDirectly(6, 0, 0, 1);
		}
		vars->splash_damage = GetGadgetDamage(hero->inventory, 6, 1, (s32)hero->damage_multiplier);
		if (vars->splash_damage == 0.0f) {
			vars->splash_damage = GetGadgetDamageDirectly(6, 0, 1, 1);
		}
		vars->damage_flags = 0;
		if (GetActivePostFXMod(hero->inventory, 6) == 3) {
			vars->damage_flags |= 0x800000;
		}
		if (GetActivePostFXMod(hero->inventory, 6) == 7) {
			vars->damage_flags |= 0x80;
		}
		if (GetActivePostFXMod(hero->inventory, 6) == 8) {
			vars->damage_flags |= 0x40;
		}
		if (GetActivePostFXMod(hero->inventory, 6) == 6) {
			vars->damage_flags |= 0x100;
		}
		if (GetActivePostFXMod(hero->inventory, 6) == 5) {
			vars->damage_flags |= 0x400;
		}
		vars->fC6 = 0;
		if (GetActivePostFXMod(hero->inventory, 6) == 1) {
			vars->fC6 = 2;
		}
		if (GetActivePostFXMod(hero->inventory, 6) == 4) {
			vars->fC6 = 0x10;
		}
		if (GetActivePostFXMod(hero->inventory, 6) == 2) {
			vars->fC6 = 4;
		}
		if (g_gameType == 1) {
			moby->collision = 0;
		}
	} else {
		if (g_gameType == 1) {
			moby->collision = moby->cls->collision;
		}
		if ((f32)vars->fuse_timer > 0.0f && FastDecTimer(&vars->fuse_timer) == 2) {
			vars->damage *= 0.25f;
			vars->splash_damage *= 0.25f;
		}
	}
	if ((f32)vars->fuse_timer > 0.0f) {
		ShadowVolume_Fire(FXSpawn, moby, wordsJoinXyZwOrZero(vu0_z_const(0), 0), 0xffff, 0.6f, moby->color, 0);
	}
	{
		Hit *hit = last_hit(moby, 0x0fffffff, 0);

		if (hit != 0 && (hit->f20 == 0 || (hit->f20->type != 0x268b && hit->f20->type != 0x1099)) && moby->state != 0) {
			s32 ok = 1;

			if (hit->f20 != 0) {
				Unit *unit = GB_GetDamager(hit->f20);

				if (unit != 0 && hit->f20->type != 0x23fa && unit->methods->f1C(unit, hero->team)) {
					ok = 0;
				}
			}
			if (ok) {
				if (g_gameType == 1) {
					vars->fC5 = 1;
				}
				M4249_SetStateDetonate(moby, hero, 0);
			}
		}
	}
	moby->hit_slot = 0xff;
	if (moby->state == 0x20) {
		if (vars->attached_moby == 0 || vars->attached_moby->state == 0xfe || vars->attached_moby->state == 0xfd || MB_GetMoveVars_2(vars->attached_moby) == 0 ||
			(MB_GetMoveVars_2(vars->attached_moby)->f4 & 0x100)) {
			MB_setState(moby, 0x80, -1);
		} else {
			Item item = *GetModPostFXDefDirectly(2);

			Sticky_StickingState(moby, vars, item.f26, 0x10, 0x40, 0x80, 1);
		}
		if (moby->state == 0x80) {
			M4249_Detonate(moby, hero, 0);
		}
		return;
	}
	if (moby != 0 && hero != 0 && moby->state == 0x40) {
		if (vars->attached_moby == 0 || vars->attached_moby->state == 0xfe || vars->attached_moby->state == 0xfd || MB_GetMoveVars_2(vars->attached_moby) == 0 ||
			(MB_GetMoveVars_2(vars->attached_moby)->f4 & 0x100) || (vars->attached_moby->flags & 1)) {
			MB_setState(moby, 0x80, -1);
		} else {
			Item item;

			item = *GetModPostFXDefDirectly(2);
			Sticky_StuckState(moby, vars, item.f26, 0x80, 1);
		}
		if (moby->state == 0x80) {
			M4249_Detonate(moby, hero, 0);
		}
		return;
	}
	dir = unit(vars->f60);
	if (hero != 0 && moby->state == 0 &&
		(hero->weapons_disabled != 0 || hero->moby->alpha < 0x40 || hero->health <= 0.0f || (f32)hero->f404 > 0.0f)) {
		moby->flags |= 0x41;
	} else {
		moby->flags &= ~0x41;
	}
	if (hero == 0 ||
		(!(hero->weapon_moby != 0 && (hero->weapon_moby->type == 0x1098 || hero->weapon_moby->type == 0x2094)) && moby->state == 0)) {
		M4249_Death(moby);
		return;
	}
	if (moby->state == 0) {
		if (hero->weapon_moby == 0 || (hero->weapon_moby->type != 0x1098 && hero->weapon_moby->type != 0x2094)) {
			M4249_Death(moby);
		}
		return;
	}
	moby->flags &= ~0x100;
	prev = load(&moby->pos);
	if (!(moby->state & 4)) {
		if (vars->f94 == 0) {
			if (WPN_MP_AddGravity(&vars->f60, &moby->pos, &vars->velocity, vars->f82 == -1, 0.0032777779f)) {
				vars->f82 = -1;
			} else {
				vars->f82 = 1;
			}
			{
				s128 at = moby->pos;

				moby->pos = vu0_add_xyz(vars->velocity, at);
			}
		} else {
			vars->velocity = vu0_sub_z(vars->velocity, vu0_const_x(0x398eb90d));
			if (MB_rand(5) == 0) {
				s128 up;
				f32 height = CollWaterHeight(moby->pos, &up);

				up = vu0_scale_xyz(vars->velocity, vu0_const_x(0x3e800000));
				SpawnPart_034(&moby->pos, &up, 0x88a0a0a0, MB_randRange(0.05f, 0.1f) * 210000.0f, height);
			}
		}
	}
	{
		DamageRecord damage;
		s32 extra;
		s128 up, side;

		damage.f10 = moby;
		damage.f14 = vars->damage_flags | 0x81801;
		damage.f1C = vars->damage;
		damage.f20 = 1;
		damage.v = vars->velocity;
		if (vars->f82 == -1) {
			up = vars->f60;
			up = unit(up);
		} else {
			up = axis();
		}
		unit(damage.v);
		side = unit(vu0_cross_xyz(up, damage.v, up));
		damage.v = unit(vu0_cross_xyz(side, up, side));
		damage.v = vu0_add_xyz(damage.v, up);
		damage.v = vu0_set_w(damage.v, vu0_w_bits(0x45afdf66));
		damage.f18 = 2;
		damage.f19 = GetGadgetDef(6, 0)[0x2f];
		if (g_gameType == 1) {
			damage.f19 = 3;
		}
		damage.f1A = moby->type;
		extra = upgrades(hero);
		if (extra > 0) {
			damage.f14 |= 0x20;
			damage.f19 += extra;
			damage.v = vu0_scale_xyz(damage.v, vu0_float_x(extra * D_220ED8 + 1.0f));
		}

		if ((moby->state & 4) || vars->f80 < 0xd2) {
			s128 lift, moved;

			if (vars->f82 == -1) {
				hover = vars->f60;
			} else {
				hover = axis();
			}
			moved = vu0_resize_own(hover, 0.7f);
			set_vec(&lift, moved);
			hover = moved;
			fade(&f, worldUpdateTime - vars->fB8, 6.0f);
			moved = vu0_resize_own(hover, vars->fB0 * FastSin(vars->fB4) * f);
			hover = moved;
			hover = vu0_add_xyz(lift, hover);
			moby->pos = vu0_sub_xyz(moby->pos, hover);
		} else {
			hover = vu0_zero_r();
		}
		line_hit = 0;
		if (g_gameType == 1) {
			WPN_TurnOnHoloShields(hero->team);
		}
		if (!(moby->state & 4)) {
			line_hit = CollLine_Fix(&prev, &moby->pos, 0, moby, 0);
			if (!(CollOutput.hit != 0 &&
				  ((CollOutput.hit->type == moby->type && CollOutput.hit != vars->f1F4) ||
				   M4249_IsMobyAnEnemy(hero->team, CollOutput.hit, 0)))) {
				line_hit = CollLine_Fix(&prev, &moby->pos, M4249_LEVEL_COLL_FLAGS, moby, 0);
			}
			if (line_hit) {
				moby->flags |= 0x4000;
			}
			moby->pos = vu0_add_xyz(moby->pos, hover);
		}
		if (g_gameType == 1) {
			WPN_TurnOffHoloShields();
		}
		if (!(moby->state & 4)) {
			if (line_hit) {
				s32 can;
				s128 vel;
				f32 vz;

				can = M4249_IsMobyAnEnemy(hero->team, CollOutput.hit, 0) != 0;
				if (can) {
					f32 far = length(vu0_sub_xyz(CollOutput.hit->pos, moby->pos));
					f32 reach = 6.0f;

					damage.f1C = vars->splash_damage + (reach - far) / reach * (vars->damage - vars->splash_damage);
					if (damage.f1C > 0.0f && GetActivePostFXMod(hero->inventory, 6) != 2) {
						CollDamageMobyDirect(CollOutput.hit, &damage);
					}
				}
				vel = vars->velocity;
				if (CollHotspot() == 2) {
					vz = dot(vars->velocity, unit(*(s128 *)&CollOutput.normal));
				} else {
					vz = vec_z(vel);
				}
				if (vars->f94 == 0 && CollHotspot() == 0 && vz < 0.0f) {
					s128 splash;
					s128 drop;
					Moby *ring;
					s32 i;

					WaterTile_PutDrop(WaterTiles, WaterTileCnt, 1, vec_x(moby->pos), vec_y(moby->pos), 0.5f, -0.35f);
					vars->velocity = vu0_zero();
					vars->f94 = 1;
					vars->velocity = vu0_set_z(vars->velocity, vu0_const_x(0xbcccccce));
					splash = moby->pos;
					splash = vu0_copy_z(splash, *(s128 *)&CollOutput.pos);
					ring = SpawnMoby_775(&splash, 3, 0, 2.0f, 1.025f);
					if (ring != 0) {
						ring->alpha = 0x70;
					}
					for (i = 0; i < 16; i++) {
						f32 angle = MB_randRot();
						f32 size = MB_randRange(0.0f, 0.0500000045f);
						s32 life;

						drop = spray(angle, size);
						life = MB_randRangeInt(0x5a, 0x78);
						SpawnPart_035(&splash, &drop, MB_rand(2), life);
					}
				} else if (vars->f94 != 0 || CollHotspot() != 0) {
					if (CollOutput.hit != 0 && can && CollOutput.hit->type != moby->type && hero != 0 &&
						CollOutput.hit != hero->moby) {
						M4249_SetStateDetonate(moby, hero, CollOutput.hit);
						if (moby->state != 1) {
							Unit *player;

							moby->pos = *(s128 *)&CollOutput.pos;
							player = player_of(moby);
							if (player == 0 || player->f2659 == 0) {
								place_z(&moby->pos, GetGroundZ(moby->pos, 0, 0, 0.5f, 32.0f));
							}
							moby->pos = vu0_add_xyz(moby->pos, hover);
						}
					} else if (CollOutput.hit != 0 && CollOutput.hit->type == moby->type) {
						s128 facing_up;

						*(s128 *)&CollOutput.normal = vu0_sub_xyz(moby->pos, CollOutput.hit->pos);
						if (g_gameType != 1 && vars->f1F0 != 0 && vars->f1F4 != 0 && vars->f1F4->type == moby->type &&
							vars->f1F4->state != 0xfe && vars->f1F4->state != 0xfd) {
							s128 away;

							normalize((s128 *)&CollOutput.normal);
							vars->velocity = VecReflect3(vars->velocity, *(s128 *)&CollOutput.normal);
							vars->velocity = vu0_scale_xyz(vars->velocity, vu0_const_x(0x3ecccccd));
							away = MB_RandomizeVector(1.0f);
							away = vu0_set_z(away, vu0_float_x(MB_randRange(0.3f, 0.5f)));
							away = vu0_resize_own(away, MB_randRange(0.0500000045f, 0.083333336f));
							vars->velocity = vu0_add_xyz(vars->velocity, away);
						} else {
							normalize((s128 *)&CollOutput.normal);
							vars->velocity = VecReflect3(vars->velocity, *(s128 *)&CollOutput.normal);
							vars->velocity = vu0_scale_xyz(vars->velocity, vu0_const_x(0x3ecccccd));
						}
						k = 0.05235988f;
						facing_up = turn(facing_up, *(s128 *)&CollOutput.normal, moby->rot[2]);
						tilt(moby, facing_up, k);
						moby->pos = prev;
						M4249_FX_InitLightning(moby);
						vars->f1F4 = CollOutput.hit;
						vars->f1F0 = MB_randRangeInt(10, 25);
					} else if ((CollOutput.hit != 0 && hero != 0 && CollOutput.hit != hero->moby) || CollOutput.count > 0) {
						s32 loose = is_loose(CollHotspot());

						if (vars->f94 != 0 || loose) {
							M4249_SetStateDetonate(moby, hero, CollOutput.hit);
							moby->pos = *(s128 *)&CollOutput.pos;
							moby->pos = vu0_add_xyz(moby->pos, hover);
							vu0_resize_copy(VecReflect3(vars->velocity, *(s128 *)&CollOutput.normal), 0.033333335f);
							dir = unit(*(s128 *)&CollOutput.normal);
						} else {
							s128 facing_up, land, push, normal, moved;
							f32 facing, fall;
							s32 stick;

							land = *(s128 *)&CollOutput.pos;
							if (CollOutput.hit != 0) {
								moving = MB_getTrackVars(CollOutput.hit);
							}
							moby->pos = *(s128 *)&CollOutput.pos;
							moved = vu0_resize_at((s128 *)&CollOutput.normal, 0.0026944445f);
							push = moved;
							add_to(&moby->pos, moved);
							vars->velocity = VecReflect3(vars->velocity, *(s128 *)&CollOutput.normal);
							vars->velocity = vu0_scale_xyz(vars->velocity, vu0_const_x(0x3f19999a));
							normal = unit(*(s128 *)&CollOutput.normal);
							facing = dot(normal, dir);
							if (CollHotspot() == 2) {
								set_vec(&vars->f60, vu0_resize_at((s128 *)&CollOutput.normal, 0.0032777779f));
								fall = dot(vars->velocity, normal) * 0.5f;
								moved = vu0_resize_own_ones((s128 *)&CollOutput.normal, -fall);
								add_to(&vars->velocity, moved);
								if (vars->fB0 == 0.0f) {
									vars->fB0 = fall * 4.0f;
									vars->fB4 = vz > 0.0f ? 0.7853982f : -2.3561945f;
									vars->fB8 = worldUpdateTime;
								}
							} else {
								vars->velocity = vu0_scale_z(vars->velocity, vu0_const_x(0x3f000000));
								if (vars->fB0 == 0.0f) {
									f32 angle;

									vars->fB0 = fastAbs(vec_z(vel)) * 2.0f;
									angle = -2.3561945f;
									if (vec_z(vel) > 0.0f) {
										angle = 0.7853982f;
									}
									set_angle(&vars->fB4, angle);
									vars->fB8 = worldUpdateTime;
								}
							}
							stick = 0;
							if (facing > 0.70700002f && vz < 0.0f) {
								if (CollHotspot() == 2) {
									s128 ground;

									M4249_GetGround(moby, &ground, &moby->pos);
									if (dot(vu0_sub_xyz(ground, moby->pos), normal) > 0.0f) {
										moby->pos = ground;
									}
									moved = vu0_resize_at((s128 *)&CollOutput.normal, dot(vars->velocity, normal) * -2.0f);
									add_to(&vars->velocity, moved);
									stick = 1;
								} else {
									f32 z = GetGroundZ(moby->pos, 0, 0, 0.5f, 32.0f);

									if (Level == 0x30) {
										z = GetGroundZNoWater(moby->pos);
									}
									moby->pos = vu0_max_z(moby->pos, vu0_float_x(z));
									vars->velocity = vu0_scale_z(vars->velocity, vu0_const_x(0xbf800000));
								}
								if (length(vars->velocity) < 0.008333334f || moving != 0) {
									s32 n;
									s32 i;

									vars->velocity = vu0_zero_r();
									moby->f30 = 0x40;
									moby->state |= 4;
									n = CollMobysSphere_Fix(&moby->pos, M4249_LEVEL_COLL_FLAGS, moby, 0, 0.35f);
									for (i = 0; i < n; i++) {
										if (player_of(CollMobyList[i]) != 0) {
											M4249_Detonate(moby, hero, 0);
											return;
										}
									}
									moby->collision = moby->cls->collision;
									moby->f9C = 0;
									if (CollOutput.hit != 0 && moving != 0) {
										vars->f8C = CollOutput.hit;
									}
									if (stick) {
										vars->f82 = -1;
									}
								} else {
									moby->pos = vu0_add_xyz(moby->pos, hover);
								}
							} else {
								moby->pos = vu0_add_xyz(moby->pos, hover);
							}
							normal = vu0_add_xyz(vu0_resize_at(&push, 0.01f), land);
							if (CollLine_Fix(&normal, &moby->pos, M4249_LEVEL_COLL_FLAGS, 0, 0)) {
								moby->pos = *(s128 *)&CollOutput.pos;
							}
							k = 0.05235988f;
							facing_up = turn(facing_up, *(s128 *)&CollOutput.normal, moby->rot[2]);
							tilt(moby, facing_up, k);
						}
					}
				}
			}
		} else {
			s128 ground;

			if (vars->f1FC == 0) {
				Delt(&moby->scale, moby->cls->scale * 1.85f, moby->cls->scale * 0.05f);
			}
			M4249_GetGround(moby, &ground, &moby->pos);
			if (vars->f8C != 0) {
				/* The usual test for an object that is gone; the null check repeats the one above. */
				if (vars->f8C == 0 || vars->f8C->state == 0xfe || vars->f8C->state == 0xfd) {
					moby->f67 = 1;
					vars->f8C = 0;
				} else if (CollOutput.hit != 0) {
					moving = MB_getTrackVars(CollOutput.hit);
					if (moving != 0) {
						MB_TrackMoby_OneFrame(moby, vars->f8C, moby->pos, moby->rot, &moby->pos, moby->rot);
					}
					if (length(vu0_sub_xyz(moby->pos, ground)) < 0.2f) {
						moby->pos = ground;
						vars->f80 = 0;
						if (CollOutput.hit != 0) {
							moving = MB_getTrackVars(CollOutput.hit);
							if (moving != 0) {
								vars->f8C = CollOutput.hit;
							}
						}
					}
				}
				if (moving == 0) {
					moby->state = 1;
					stop_sound(moby, vars);
					M4249_KillRelativeZVel(moby);
					vars->f8C = 0;
					vars->f80 = 0xdc;
				}
			} else if (!(moby->state & 0x10)) {
				if (length(vu0_sub_xyz(moby->pos, ground)) < 0.2f) {
					moby->pos = ground;
					vars->f80 = 0;
					if (CollOutput.hit != 0 && MB_getTrackVars(CollOutput.hit) != 0) {
						vars->f8C = CollOutput.hit;
					}
				} else {
					moby->state = 1;
					stop_sound(moby, vars);
					reset_color(moby, vars);
					M4249_KillRelativeZVel(moby);
					vars->f80 = 0xdc;
				}
			}
			{
				s32 lost = 0;

				if (vars->f98 != 0) {
					Unit *player = player_of(vars->f98);
					Health *health;

					if (player != 0 && (player->f25D4 == 0x14 || player->f25CC == 0x7a || player->f2DF0 != 0)) {
						lost = 1;
					}
					health = GB_GetVehicleForMoby(vars->f98);
					if (health != 0 && health->f2E8 <= 0.0f) {
						lost = 1;
					}
				}
				if (!(vars->f98 != 0 && vars->f98->state != 0xfe && vars->f98->state != 0xfd && lost == 0 &&
					  (vars->f98->flags & 0x1000))) {
					if (moby->state & 0x10) {
						moby->state = 1;
						stop_sound(moby, vars);
						reset_color(moby, vars);
						M4249_KillRelativeZVel(moby);
						vars->f98 = 0;
						vars->f80 = 0xdc;
						store_ones(&vars->f110);
						store_ones(&vars->f150);
						vars->fC4 = 0;
						if (g_gameType == 1) {
							moby->f67 = 1;
						}
					}
				}
			}
			if (vars->f98 != 0 && (moby->state & 0x10)) {
				DamageRecord touch;
				s32 extra;
				s128 step, point;
				f32 power;

				advance(&vars->f90, 0.31997705f);
				if (g_gameType == 1) {
					moby->color = FastTweenColor(D_3CFB38[GetJuggSafeTeam(hero)], 0x80ffffff, FastSin(vars->f90) * 0.5f + 0.5f);
				} else if (vars->f1FC == 2) {
					moby->color = MB_Level99ColorTimeBased(0x80);
				} else {
					moby->color = FastTweenColor(0x8000ffff, 0x800000ff, FastSin(vars->f90) * 0.5f + 0.5f);
				}
				if (IsMobyPlayingSound(moby, vars->sound_handle) == 0) {
					vars->sound_handle = sound_MobyPlay(1, 4, moby);
				}
				if (g_gameType == 1) {
					if (GetGadgetLevel(hero->inventory, 6) == 0) {
						speed_up(vars, 0.0022222223f, 0.13333334f);
					} else {
						speed_up(vars, 0.006666667f, 0.20000002f);
					}
				} else {
					speed_up(vars, 0.0111111114f, 0.40000004f);
				}
				if (vars->f96 == 1) {
					M4249_AddRelativeZ(moby, &moby->pos, 0.05f);
					if (FastDecTimer___dupe2(&vars->f9E)) {
						vars->f9E = 7;
						vars->f96 = 2;
					}
				} else if (vars->f96 == 2) {
					M4249_AddRelativeZ(moby, &moby->pos, -0.05f);
					if (FastDecTimer___dupe2(&vars->f9E)) {
						vars->f96 = 0;
					}
				}
				step = vu0_sub_xyz(vars->f98->pos, moby->pos);
				{
					s128 moved = vu0_resize_own(step, vars->f84);

					copy_vec(&step, &moved);
				}
				moby->pos = vu0_add_xyz(moby->pos, step);
				touch.f19 = 3;
				power = hero != 0 ? GetGadgetDamage(hero->inventory, 6, 0, (s32)hero->damage_multiplier) : GetGadgetDamageDirectly(6, 0, 0, 1);
				SetCollDamIn(&touch, moby, 0x801, power, step);
				touch.f19 = GetGadgetDef(6, 0)[0x2f];
				if (g_gameType == 1) {
					touch.f19 = 3;
				}
				touch.f14 = vars->damage_flags;
				extra = upgrades(hero);
				if (extra > 0) {
					touch.f14 |= 0x20;
					touch.f19 += extra;
					touch.v = vu0_scale_xyz(touch.v, vu0_float_x(extra * D_220ED8 + 1.0f));
				}
				point = moby->pos;
				M4249_AddRelativeZ(moby, &point, 0.35f);
				if (NumModActive(hero->inventory, 6, 5) > 0) {
					/* Read and not used: the copy is on the disc (4196EC, 0x90(sp)). */
					Item item = *GetModBasicDefDirectly(5);
				}
				if (g_gameType == 1) {
					WPN_TurnOnHoloShields(hero->team);
				}
				if (CollMobysSphere_Fix(&point, 0x1000, moby, &touch, 0.55f)) {
					Moby *hit = CollOutput.hit;

					if (hit != 0 && (hit->flags & 0x1000) && hit->type != 0x363 && hit->type != 0x1099 &&
						hit->type != 0x458 && hit->type != 0x365 && hit->type != 0x367) {
						moby->f67 = 1;
					}
				}
				if (g_gameType == 1) {
					WPN_TurnOffHoloShields();
				}
				point = moby->pos;
				M4249_AddRelativeZ(moby, &point, 0.45f);
				if (g_gameType == 1) {
					WPN_TurnOnHoloShields(hero->team);
				}
				if (CollSphere_Fix(&point, M4249_LEVEL_COLL_FLAGS, moby, 0.45f)) {
					moby->pos = vu0_add_xyz(moby->pos, vu0_sub_xyz(*(s128 *)&CollOutput.f30, point));
				}
				if (g_gameType == 1) {
					WPN_TurnOffHoloShields();
				}
				if (FastDecTimer___dupe2(&vars->f9C)) {
					moby->f67 = 1;
				}
			}
			{
				MB_SwingMotion(moby, &vars->fA4, &vars->fA8, 0.5235988f, 0.008726647f, 0.0049451f);
				if (moby->state & 4) {
					vars->velocity = vu0_sub_xyz(moby->pos, prev);
				}
			}
		}
		if (vars->f1FC != 0 && vars->f200 > 0 && vars->f80 > 0) {
			ShadowVolume_Fire(FXSpawn, moby, 0, 0xffff, 1.0f, -1, 0);
		}
		if (!(moby->state & 2) && FastDecTimer___dupe2(&vars->f80)) {
			moby->state |= 2;
			vars->f98 = 0;
		}
		{
			Hit *hit = last_hit(moby, 0x81800, 0);

			if (hit != 0 && M4249_IgnoreMoby(hit->f20) == 0 && hit->f20->type != moby->type) {
				s32 ok = 1;
				Unit *unit = GB_GetDamager(hit->f20);

				if (unit != 0) {
					unit->methods->f1C(unit, hero->team);
					ok = 0;
				}
				if (ok) {
					moby->f67 = 1;
				}
			}
		}
		moby->hit_slot = 0xff;
		if (moby->state & 4) {
			if (vars->fB0 > 0.05f) {
				vars->fB0 *= 0.988f;
				if (vars->fB0 < 0.05f) {
					vars->fB0 = 0.05f;
				}
			}
			fade(&f, worldUpdateTime - vars->fB8, 6.0f);
			vars->fB4 = FastAddRots(vars->fB4, 0.104719765f);
			if (vars->f82 == -1) {
				s128 lift;

				lift = vu0_resize_own(vars->f60, 0.7f);
				moby->pos = vu0_add_xyz(moby->pos, lift);
				lift = vu0_resize_own(lift, vars->fB0 * FastSin(vars->fB4) * f);
				moby->pos = vu0_add_xyz(moby->pos, lift);
			} else {
				add_z(&moby->pos, vu0_float_x(vars->fB0 * FastSin(vars->fB4) * f));
				add_z(&moby->pos, vu0_const_x(0x3f333333));
			}
		}
		if (moby->state & 2) {
			moby->rot[0] = MB_WrapRot(moby->rot[0] + 0.1f);
			moby->rot[2] = MB_WrapRot(moby->rot[2] + 0.1f);
			if (!(moby->state & 4)) {
				moby->f67 = 1;
				goto done;
			}
			{
				s32 near = 0;

				if (hero != 0 && length_xy(vu0_sub_xyz(hero->fF0, moby->pos)) < 1.4f &&
					fastAbs(M4249_RelativeZ(moby, &hero->fF0)) < 0.9f) {
					near = has(moby->state, 0x10);
				}
				if ((u8)near) {
					moby->f67 = 1;
					goto done;
				}
			}
			if ((worldUpdateTime & 3) == (((s32)moby >> 8) & 3)) {
				s128 point;
				Moby *target;
				s32 i;
				Moby *best = 0;
				f32 best_distance = 0.0f;
				f32 range = 12.0f;

				for (i = 0, target = MobyTargetableList[0]; target != 0; target = MobyTargetableList[++i]) {
					Body *body;
					Health *health;
					f32 distance;

					if (target->collision == 0) {
						continue;
					}
					if (target->cls->kind != 5 && target->cls->kind != 0xd && target->cls->kind != 1 && target->cls->kind != 0x10) {
						continue;
					}
					if (target->type == 0x20d7) {
						continue;
					}
					body = MB_getTargetVars(target);
					if (body != 0) {
						point = target->pos;
						lower(target, body, &point, &target->pos);
					} else {
						point = target->pos;
					}
					if ((u8)is_farther(moby->pos, point, range)) {
						continue;
					}
					if (M4249_IsMobyAnEnemy(hero->team, target, 0) == 0) {
						continue;
					}
					if (length(vu0_sub_xyz(moby->pos, point)) < 2.0f) {
						M4249_SetStateDetonate(moby, hero, target);
						break;
					}
					{
						s128 delta = vu0_sub(moby->pos, point);

						delta = vu0_set_z(delta, vu0_float_x(vec_z(delta) * 0.5f));
						distance = length(delta);
					}
					health = GB_GetVehicleForMoby(target);
					if (health != 0 && health->f2E8 <= 0.0f) {
						continue;
					}
					if (distance < range && fastAbs(M4249_RelativeZ(moby, &point)) - target->bounding_radius * 0.5f < 3.0f &&
						(vars->f98 == 0 || vars->f98->state == 0xfe || vars->f98->state == 0xfd || vars->fC4 == 0) &&
						(best == 0 || distance < best_distance)) {
						best = target;
						best_distance = distance;
					}
				}
				if (best != 0) {
					s128 from, to;
					Link *link;
					Moby *part;

					from = moby->pos;
					M4249_AddRelativeZ(moby, &from, 1.0f);
					to = best->pos;
					M4249_AddRelativeZ(moby, &to, 2.0f);
					link = MB_GetMoveVars_2(best);
					if (link != 0 && link->f5C != 0) {
						part = link->f5C;
					}
					if (CollLine_Fix(&from, &to, M4249_LEVEL_COLL_FLAGS, moby, 0) == 0 || CollOutput.hit == best || CollOutput.hit == part) {
						Unit *unit;

						moby->state |= 0x10;
						if (vars->sound_handle != -1) {
							if (sound_playing(moby, 3)) {
								stop_sound(moby, vars);
							}
							vars->sound_handle = -1;
						}
						sound_MobyPlay(0, 0, moby);
						vars->f98 = best;
						vars->f84 = 0.0f;
						vars->f9C = 600;
						vars->f96 = 1;
						vars->f9E = 7;
						set_vec(&vars->f110, vu0_scale_xyz(ones(), vu0_const_x(0x3fe00000)));
						set_vec(&vars->f150, vu0_scale_xyz(ones(), vu0_const_x(0x3f400000)));
						vars->fC4 = 1;
						if (g_gameType == 1) {
							moby->color = D_3CFB38[GetJuggSafeTeam(hero)];
						} else if (vars->f1FC == 2) {
							moby->color = MB_Level99ColorTimeBased(0x80);
						} else {
							moby->color = 0x8000ffff;
						}
						unit = GetObject___dupe3(best);
						if (unit != 0) {
							s32 kind = (unit->id & kGidObjectTypeMask) >> kGidObjectTypeShift;

							if (kind == 0 || kind == 2) {
								s32 ok = 0;

								if (kind == 0) {
									ok = unit->f266D != 0;
								} else if (kind == 2 && unit->f2B8 != 0) {
									ok = unit->f2B8->f266D != 0;
								}
								if (ok) {
									MineMessage message;

									message.f18 = 0xe;
									message.f14 = (hero->player_index << 16) | vars->fC2;
									message.fC = 0x20;
									message.f10 = unit->id;
									message.f8 = g_nwInfo.f218;
									pack_position(message.pos, best->pos);
									if (g_nwInfo.f258 == 0) {
										NetSendApplicationMessage(g_nwInfo.f7F8 | 0x40, g_nwInfo.f8, -1, networkMessageIds[1], 0x1c, &message);
									}
								}
							}
						}
					}
				}
			}
		}
done:
		if (vars->fA0 < 0) {
			MB_genericExplosion(moby, moby->pos, -1, 0.33f, 0.0f);
			MB_DeleteMobyFromDynamicGroup(moby, &mineLists[hero->player_index]);
			M4249_Death(moby);
			return;
		}
		if (CollLine_Fix(&prev, &moby->pos, M4249_LEVEL_COLL_FLAGS, moby, 0)) {
			moby->pos = prev;
			if (CollOutput.hit == 0 || M4249_IgnoreMoby(CollOutput.hit) == 0) {
				moby->f67 = 1;
			}
		}
		if (moby->f67 != 0 && hero != 0 && !(moby->state & 0x20)) {
			M4249_Detonate(moby, hero, 0);
			return;
		}
		RegisterDrawFunction(&pRegistered_PostDraws, M4249_PostFX_Draw, moby);
		MB_RegisterLameShadow(moby, 0.25f, 0.0f);
	}
}
