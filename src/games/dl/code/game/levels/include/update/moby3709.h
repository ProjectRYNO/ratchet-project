#ifndef LEVELS_UPDATE_MOBY3709_H
#define LEVELS_UPDATE_MOBY3709_H

/*
 * Multiplayer moby code that the mp image keeps in its game/update/moby3709 piece
 * (code/game/levels/mp/game/update/moby3709_003d46a0.cpp). The prototype build has
 * none of these classes, so the layouts below are derived from the retail assembly;
 * fields are named for what the code does with them, or by offset where that is unclear.
 */

#include "types.h"
#include "vector.h"
#include "mobyutil.h"
#include "mobyfunc.h"
#include "guber/GuberEvent.h"

struct Hero;

/* pVar of moby class 0x2075. */
typedef struct update8309 { // 0x300
	/* 0x000 */ float field_0;
	/* 0x004 */ s32 pad004[2];
	/* 0x00c */ MobyInstance *pLinkA;
	/* 0x010 */ s32 pad010[4];
	/* 0x020 */ MobyInstance *pLinkB;
	/* 0x024 */ s32 pad024[3];
	/* 0x030 */ vec4 pad030[40];
	/* 0x2b0 */ s32 pad2b0[2];
	/* 0x2b8 */ s32 field_2b8;
	/* 0x2bc */ s32 field_2bc;
	/* 0x2c0 */ s32 pad2c0[4];
	/* 0x2d0 */ s32 field_2d0;
	/* 0x2d4 */ s32 field_2d4;
	/* 0x2d8 */ u8 pad2d8[5];
	/* 0x2dd */ u8 field_2dd;
	/* 0x2de */ u8 field_2de;
	/* 0x2df */ u8 field_2df;
	/* 0x2e0 */ s32 field_2e0;
	/* 0x2e4 */ u8 field_2e4;
	/* 0x2e5 */ u8 field_2e5;
	/* 0x2e6 */ u8 field_2e6;
	/* 0x2e7 */ u8 field_2e7;
	/* 0x2e8 */ s32 field_2e8;
	/* 0x2ec */ s32 index;
	/* 0x2f0 */ s32 field_2f0;
	/* 0x2f4 */ s32 field_2f4;
	/* 0x2f8 */ s32 field_2f8;
	/* 0x2fc */ s32 field_2fc;
} update8309_t;

/* Owner and timer block at 0x200 of update9559_t. */
typedef struct update9559Owner { // 0xc
	/* 0x00 */ u32 uid;
	/* 0x04 */ s32 active;
	/* 0x08 */ s32 startTime;
} update9559Owner_t;

/* pVar of moby classes 0x2557 and 0x1a27, which share their init and targeting code. */
typedef struct update9559 { // 0x250
	/* 0x000 */ float field_0;
	/* 0x004 */ s32 field_4;
	/* 0x008 */ s32 field_8;
	/* 0x00c */ s32 field_c;
	/* 0x010 */ s32 field_10;
	/* 0x014 */ s32 field_14;
	/* 0x018 */ s32 field_18;
	/* 0x01c */ s32 pad01c;
	/* 0x020 */ s32 field_20;
	/* 0x024 */ float field_24;
	/* 0x028 */ float field_28;
	/* 0x02c */ s32 field_2c;
	/* 0x030 */ float field_30;
	/* 0x034 */ s32 field_34;
	/* 0x038 */ s32 field_38;
	/* 0x03c */ s32 pad03c[2];
	/* 0x044 */ s32 field_44;
	/* 0x048 */ float field_48;
	/* 0x04c */ s32 field_4c;
	/* 0x050 */ union {
		/* 0x050 */ float field_50;
		/* 0x050 */ s32 shotTime; /* class 0x1a27 */
	};
	/* 0x054 */ union {
		/* 0x054 */ s32 field_54;
		/* 0x054 */ float spawnZ; /* written by func_003D6F20 */
	};
	/* 0x058 */ s32 pad058[106];
	/* 0x200 */ update9559Owner_t owner;
	/* 0x20c */ MobyInstance *pTarget;
	/* 0x210 */ s32 field_210;
	/* 0x214 */ s32 field_214;
	/* 0x218 */ float field_218;
	/* 0x21c */ s32 field_21c;
	/* 0x220 */ s32 pad220[2];
	/* 0x228 */ float baseYaw;
	/* 0x22c */ float turnSpeed;
	/* 0x230 */ float field_230;
	/* 0x234 */ s32 field_234;
	/* 0x238 */ s32 field_238;
	/* 0x23c */ s32 respawnDelay;
	/* 0x240 */ s32 respawnTime;
	/* 0x244 */ s32 pad244[3];
} update9559_t;

/* pVar of moby classes 0x1388 and 0x15ee. */
typedef struct update5000 { // 0x70
	/* 0x00 */ s32 field_0;
	/* 0x04 */ s32 field_4;
	/* 0x08 */ s32 used;
	/* 0x0c */ Hero *pHero;
	/* 0x10 */ s32 pad10[17];
	/* 0x54 */ s32 state;
	/* 0x58 */ s32 field_58;
	/* 0x5c */ s32 stateTime;
	/* 0x60 */ s32 field_60;
	/* 0x64 */ s32 stateParam0;
	/* 0x68 */ s32 stateParam1;
	/* 0x6c */ s32 pad6c;
} update5000_t;

/* pVar of moby class 0x1b79, spawned by func_003E2158. */
typedef struct update7033 { // 0x80
	/* 0x00 */ s128 from;
	/* 0x10 */ s32 pad10[4];
	/* 0x20 */ s128 to;
	/* 0x30 */ s32 field_30;
	/* 0x34 */ s32 field_34;
	/* 0x38 */ s32 field_38;
	/* 0x3c */ float speed;
	/* 0x40 */ s32 field_40;
	/* 0x44 */ s32 arg0;
	/* 0x48 */ s32 arg1;
	/* 0x4c */ float life;
	/* 0x50 */ s32 pad50[12];
} update7033_t;

/* Turning joint of update6755_t, driven by func_0050B228. */
typedef struct update6755Joint { // 0x80
	/* 0x00 */ s32 pad00[16];
	/* 0x40 */ float field_40;
	/* 0x44 */ s32 pad44;
	/* 0x48 */ float field_48;
	/* 0x4c */ s32 pad4c[5];
	/* 0x60 */ float angle;
	/* 0x64 */ float field_64;
	/* 0x68 */ float target;
	/* 0x6c */ s32 pad6c[5];
} update6755Joint_t;

/* pVar of moby class 0x266e: one per team flag/base slot, found by id. */
typedef struct update9838 { // 0x2a0
	/* 0x00 */ u8 id;
	/* 0x01 */ u8 team;
	/* 0x02 */ u8 pad02[14];
	/* 0x10 */ MobyInstance *pLinked;
	/* 0x14 */ s32 pad14;
	/* 0x18 */ float spin;
	/* 0x1c */ s32 pad1c;
	/* 0x20 */ update6755Joint_t joints[5];
} update9838_t;

/* pVar of the moby that update8309_t.pLinkB points at (only the field read so far). */
typedef struct update8309LinkB { // 0x10
	/* 0x00 */ s32 pad00[3];
	/* 0x0c */ float field_c;
} update8309LinkB_t;

/* pVar of the moby that update9838_t.pLinked and update8309_t.pLinkA point at. */
typedef struct update9838Link { // 0x20
	/* 0x00 */ float field_0;
	/* 0x04 */ s32 field_4;
	/* 0x08 */ s32 field_8;
	/* 0x0c */ u8 pad0c[4];
	/* 0x10 */ s16 id0;
	/* 0x12 */ s16 id1;
	/* 0x14 */ s16 field_14;
	/* 0x16 */ u8 pad16[6];
	/* 0x1c */ float dir;
} update9838Link_t;

/* pVar of moby class 0x1a63 (also 0x2555 and 0x2556). */
typedef struct update6755 { // 0x370
	/* 0x000 */ vec4 pad000[5];
	/* 0x050 */ float field_50;
	/* 0x054 */ s32 field_54;
	/* 0x058 */ s32 pad058[70];
	/* 0x170 */ update6755Joint_t joint0;
	/* 0x1f0 */ update6755Joint_t joint1;
	/* 0x270 */ update6755Joint_t joint2;
	/* 0x2f0 */ update9559Owner_t owner;
	/* 0x2fc */ float field_2fc;
	/* 0x300 */ float turretYaw;
	/* 0x304 */ float turretPitch;
	/* 0x308 */ s32 pad308[2];
	/* 0x310 */ s32 field_310;
	/* 0x314 */ s32 field_314;
	/* 0x318 */ s32 pad318;
	/* 0x31c */ s32 team;
	/* 0x320 */ s32 field_320;
	/* 0x324 */ s32 pad324[6];
	/* 0x33c */ s32 baseIndex;
	/* 0x340 */ s32 pad340;
	/* 0x344 */ float field_344;
	/* 0x348 */ MobyInstance *pChild;
	/* 0x34c */ s32 pad34c[4];
	/* 0x35c */ float baseYaw;
	/* 0x360 */ s32 respawnDelay;
	/* 0x364 */ s32 respawnTime;
	/* 0x368 */ s32 pad368[2];
} update6755_t;

/* pVar of moby class 0xcbe. */
typedef struct update3262 { // 0x20
	/* 0x00 */ s32 pad00[7];
	/* 0x1c */ s32 slot;
} update3262_t;

/* pVar of moby class 0x1a47. */
typedef struct update6727 { // 0x30
	/* 0x00 */ s32 pad00[11];
	/* 0x2c */ s32 slot;
} update6727_t;

/* Team of each base slot, reached through D_36DC58. */
typedef struct levelTeamTable { // 0xc0
	/* 0x00 */ s32 pad00[32];
	/* 0x80 */ s32 team3262[8];
	/* 0xa0 */ s32 team6727[8];
} levelTeamTable_t;

/* pVar of moby class 0x10c3. */
typedef struct update4291 { // 0xc0
	/* 0x00 */ s32 pad00[7];
	/* 0x1c */ s32 baseIndex;
	/* 0x20 */ s32 pad20[9];
	/* 0x44 */ s32 team;
	/* 0x48 */ s32 requestMask;
	/* 0x4c */ s32 pad4c[9];
	/* 0x70 */ s32 heroInside[10];
	/* 0x98 */ s32 heroBase[10];
} update4291_t;

/* pVar of moby class 0xe49 (only the fields read so far). */
typedef struct update3657 { // 0x48
	/* 0x00 */ s32 pad00[16];
	/* 0x40 */ s32 field_40;
	/* 0x44 */ s32 field_44;
} update3657_t;

/* pVar of moby class 0x1088 (only the fields read so far). */
typedef struct update4232 { // 0xf4
	/* 0x00 */ u8 pad00[242];
	/* 0xf2 */ u8 field_f2;
	/* 0xf3 */ u8 padf3;
} update4232_t;

/* pVar read by func_003E3528, the mp counterpart of boot M8299_IsAttached (boot keeps pAttachMoby at 0x70). */
typedef struct update8299 { // 0x228
	/* 0x000 */ s32 pad000[137];
	/* 0x224 */ MobyInstance *pAttachMoby;
} update8299_t;

/* Interface of moby class 0x1c2f, from MobyGetInterface(0x1c2f, 0, 8). */
typedef struct moby7215Interface { // 0x8
	/* 0x0 */ void *pad0;
	/* 0x4 */ s32 (*isHome)(MobyInstance *pMoby);
} moby7215Interface_t;

/* Interface 7 of a moby class, from MobyGetInterface(oClass, 7, 0xc). */
typedef struct levelMobyInterface7 { // 0xc
	/* 0x0 */ void *pad0;
	/* 0x4 */ void (*attach)(MobyInstance *pMoby);
	/* 0x8 */ void (*detach)(MobyInstance *pMoby);
} levelMobyInterface7_t;

/* dltypes.txt CTFGameData; GameController.h only declares it. */
struct CTFGameData { // 0x50
	/* 0x00 */ int blueFlagMoby[2];
	/* 0x08 */ int redFlagMoby[2];
	/* 0x10 */ int team3FlagMoby[2];
	/* 0x18 */ int team4FlagMoby[2];
	/* 0x20 */ int teamFlagPositions[4];
	/* 0x30 */ int pad[8];
};

/* Hero vtable slot 15 (the state change Hero.cpp calls through __vtable). */
typedef s32 (*heroChangeState_t)(Hero *, s32, s32, bool, bool);
/* Hero vtable slot 19 (Hero.cpp passes it to GUI_SetBoltMultiplier). */
typedef s32 (*heroGetIndex_t)(Hero *);

/* GuberMoby and GuberEvent entry points as the level code calls them. */
guberEvent_t *CreateEvent(MobyInstance *, s32, s32, s32) __asm__("CreateEvent__9GuberMobyP12MobyInstanceiii");
guberEvent_t *FindEvent(MobyInstance *, s32, bool) __asm__("FindEvent__9GuberMobyP12MobyInstanceib");
void CancelEvent(guberEvent_t *) __asm__("CancelEvent__10GuberEventP10GuberEvent");

void *MobyGetInterface(s32 iMobyOClass, s32 iRequestType, s32 iExpectedInterfaceSize) __asm__("MobyGetInterface___dupe2");
void MB_setState(MobyInstance *pMoby, s32 state, s32 stateType) __asm__("MB_setState");
void sound_KillByMoby(MobyInstance *pMoby, s32 bLoopingSoundsOnly) __asm__("sound_KillByMoby");
s32 sound_MobyPlay(s32, s32, MobyInstance *) __asm__("sound_MobyPlay");
Hero *GB_GetHeroFromUID(u32 UID) __asm__("GB_GetHeroFromUID");
u32 GetUID(MobyInstance *moby) __asm__("GetUID");
void M3709_MakeHeroControlled(MobyInstance *, s32) __asm__("M3709_MakeHeroControlled");

extern MobyInstance *MobyInstances __asm__("MobyInstances");
extern MobyInstance *MobyInstanceEnd __asm__("MobyInstanceEnd");
extern Hero *g_Hero[10] __asm__("g_Hero");

#endif /* LEVELS_UPDATE_MOBY3709_H */
