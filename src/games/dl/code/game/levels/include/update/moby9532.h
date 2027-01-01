#ifndef LEVELS_UPDATE_MOBY9532_H
#define LEVELS_UPDATE_MOBY9532_H

/*
 * Multiplayer moby code that the mp image keeps in its game/update/moby9532 piece
 * (code/game/levels/mp/game/update/moby9532.cpp). The prototype build has none of these
 * classes, so the layouts below are derived from the retail assembly. The piece holds the
 * classes 0x2604, 0x261e, 0x261f, 0x2628, 0x262b, 0x265b, 0x276e, 0x277e and 0x1981
 * (lvl.vtbl), in that order.
 */

#include "types.h"
#include "mobyutil.h"
#include "mobyfunc.h"
#include "sound.h"
#include "guber/GuberEvent.h"
#include "guber/Guber.h"
#include "guber/LocalHero.h"
#include "guber/Vehicle.h"
#include "network/nw.h"
#include "mathfunc_inline.h"
#include "levels/include/update/moby8244.h"

/* pVar of moby class 0x2604; D_00221960 points at its one instance. */
typedef struct update9732 { // 0x88
	/* 0x00 */ u8 pad00[0x58];
	/* 0x58 */ s32 area;
	/* 0x5c */ u8 pad5c[0x8];
	/* 0x64 */ float fade;
	/* 0x68 */ s32 value;
	/* 0x6c */ u8 pad6c[0xc];
	/* 0x78 */ float radius;
	/* 0x7c */ s16 team;
	/* 0x7e */ u8 pad7e[0x2];
	/* 0x80 */ s32 index;
	/* 0x84 */ u32 usedMask;
} update9732_t;

/* pVar of moby class 0x261e (CreateMoby size 0x80): sixteen slots, -1 when free. */
typedef struct update9758 { // 0x80
	/* 0x00 */ s32 slots[16];
	/* 0x40 */ s32 owner;
	/* 0x44 */ float radius;
	/* 0x48 */ u8 pad48[0x38];
} update9758_t;

/* A key and the value it maps to, in the tables the getters below search. */
typedef struct mpKeyValue { // 0x8
	/* 0x00 */ s32 key;
	/* 0x04 */ s32 value;
} mpKeyValue_t;

/* Interface of moby class 0x265b (MobyGetInterface(0x265b, 0, 0x14)). */
typedef struct m9819Interface { // 0x14
	/* 0x00 */ void *unk00;
	/* 0x04 */ void (*activate)(MobyInstance *);
	/* 0x08 */ u8 pad08[0xc];
} m9819Interface_t;

/* Interface of moby class 0x261f (9759): MobyGetInterface(0x261f, 0, 0x18), table D_386088. */
typedef struct m9759Interface { // 0x18
	/* 0x00 */ s32 (*spawn)(Guber *pParent, vec4 *pos, s32 a, s32 b, s32 c, s32 d);
	/* 0x04 */ void (*setMode)(MobyInstance *pMoby, s32 mode);
	/* 0x08 */ void (*setPair)(MobyInstance *pMoby, s32 a, s32 b);
	/* 0x0c */ void (*setTeam)(MobyInstance *pMoby, s32 team);
	/* 0x10 */ void (*hideAll)(MobyInstance *pMoby);
	/* 0x14 */ void (*showAll)(MobyInstance *pMoby);
} m9759Interface_t;

/* Interface of moby class 0x2628 (9768): MobyGetInterface(0x2628, 0, 0x20), table D_386170. */
typedef struct m9768Interface { // 0x20
	/* 0x00 */ s32 (*spawn)(Guber *pParent, vec4 *pos, s32 count, float a, float b);
	/* 0x04 */ void (*setCount)(MobyInstance *pMoby, s32 count);
	/* 0x08 */ s32 (*getCount)(MobyInstance *pMoby);
	/* 0x0c */ void (*stop)(MobyInstance *pMoby);
	/* 0x10 */ void (*reset)(MobyInstance *pMoby);
	/* 0x14 */ void (*enableChildCollision)(MobyInstance *pMoby);
	/* 0x18 */ void (*disableChildCollision)(MobyInstance *pMoby);
	/* 0x1c */ void (*ensureEvent0)(MobyInstance *pMoby);
} m9768Interface_t;

guberEvent_t *CreateEvent(MobyInstance *, s32, s32, s32) __asm__("CreateEvent__9GuberMobyP12MobyInstanceiii");
guberEvent_t *FindEvent(MobyInstance *, s32, bool) __asm__("FindEvent__9GuberMobyP12MobyInstanceib");
void *MobyGetInterface(s32 oClass, s32 type, s32 size) __asm__("MobyGetInterface___dupe2");
void DeleteMoby(MobyInstance *) __asm__("DeleteMoby");
void MB_setState(MobyInstance *, s32, s32) __asm__("MB_setState");
MobyInstance *CreateMoby(s32 mClass, s32 varSize) __asm__("CreateMoby");
SoundData *sound_GetChannelFromHandle(s16) __asm__("sound_GetChannelFromHandle");
void sound_KillByMoby(MobyInstance *pMoby, s32 bLoopingSoundsOnly) __asm__("sound_KillByMoby");
float MB_randRange(float, float) __asm__("MB_randRange");
s32 CreateSpawned(s16 oClass, s16 pvarSize, guberEvent_t **ppSpawnEvent, Guber *pParent) __asm__("CreateSpawned");
s32 FastDecTimer(float &) __asm__("FastDecTimer___dupe5");
float GetGroundZ(s128 pos, s32 flags, float up, MobyInstance *pIgnore, float down) __asm__("GetGroundZ");
s32 Lerp(s32, s32, float) __asm__("Lerp");

/* Functions of this piece that other functions call. */
void m9759DeleteChildren(MobyInstance *) __asm__("func_004489F0");
bool m9768HasEvent0(MobyInstance *) __asm__("func_004490C8");
void m9768CreateEvent0(MobyInstance *) __asm__("func_004490F0");
void m9768Init(MobyInstance *) __asm__("func_00448CA0");
void func_00449E18(MobyInstance *, float, float) __asm__("func_00449E18");
s32 m9758AddSlot(MobyInstance *, s32) __asm__("func_00445DA0");
/* IsDrawOK in the image (SAME_AS_BOOT); -1 when the sphere is not drawn. */
s32 IsDrawOK(FXUtilsInterface *self, vec4 *pos, float drawDist, float radius) __asm__("func_004D4480");
void func_0042E9F0(void *, void *, s32, u32, float, float, float, float, float, float) __asm__("func_0042E9F0");
void func_0044D0B0(MobyInstance *, float) __asm__("func_0044D0B0");
void func_0044DFC8(MobyInstance *, float) __asm__("func_0044DFC8");
void func_0044D3E8(MobyInstance *, float, float) __asm__("func_0044D3E8");
void m9758ClearSlots(MobyInstance *) __asm__("func_00445D70");
void func_0044E300(MobyInstance *, float, float) __asm__("func_0044E300");
s32 m9758Emit(MobyInstance *, s32) __asm__("func_00445E10");
void m9732SetValueColor(MobyInstance *pMoby) __asm__("func_00444F00");
s32 func_004443E8(MobyInstance *pMoby, update9732_t *pVar) __asm__("func_004443E8");
void func_00444890(MobyInstance *pMoby) __asm__("func_00444890");
void func_00444F20(MobyInstance *pMoby) __asm__("func_00444F20");
void func_005145D8(MobyInstance *pMoby, s32 a, s32 b) __asm__("func_005145D8");
bool Help_QueueMessageRepeat(s16 textID, s16 voiceID, u32 delay, s32 priority) __asm__("Help_QueueMessageRepeat__FssUii");
void Help_QueueMessage(s32 textID, s32 voiceID, s32 priority, s32 flags, float a, float b, float c, float d) __asm__("Help_QueueMessage");
void func_005401C8(s32 player, s32 textID, s32 count) __asm__("func_005401C8");
s32 m9759IsTeamOne(Hero *hero) __asm__("func_004464B8");

/* The hero's player index (Hero vtable slot 19). */
static inline s32 m9759HeroIndex(Hero *hero)
{
	return ((s32 (**)(Hero *))hero->__vtable)[19](hero);
}
s32 CollMobysSphere_Fix(vec4 &pos, float radius, s32 collFlags, MobyInstance *pMoby, void *pDamIn) __asm__("CollMobysSphere_Fix");
bool GB_IsMobyAHero(MobyInstance *pMoby) __asm__("GB_IsMobyAHero");
void DecHitPoints(Hero *hero, float hp) __asm__("DecHitPoints");
void GB_VehicleSendMessage(VehicleBase *pVehicle, u32 uid, u16 flags, s32 client) __asm__("GB_VehicleSendMessage");
/* Boot pairs this address with GB_GetVehicleFromUID, but it searches gVehicleBase by the moby at 0x2b0. */
VehicleBase *GB_GetVehicleFromMoby(MobyInstance *pMoby) __asm__("func_00616C98");

extern s32 g_gameType __asm__("g_gameType");
extern s32 Level __asm__("Level");
extern guberMoby_t *pNetMobyClassEventHandler __asm__("pNetMobyClassEventHandler");
extern MobyInstance *MobyInstances __asm__("MobyInstances");
extern MobyInstance *MobyInstanceEnd __asm__("MobyInstanceEnd");
extern MobyInstance *CollMobyList[] __asm__("CollMobyList");
extern u32 kGidObjectTypeMask __asm__("kGidObjectTypeMask");
extern u32 kGidObjectTypeShift __asm__("kGidObjectTypeShift");
extern LocalHero g_LocalHero[] __asm__("g_LocalHero");
extern s32 *gNumLocalHeroes __asm__("gNumLocalHeroes");
extern u32 D_00172170 __asm__("D_00172170");
extern u32 D_001F5F08 __asm__("D_001F5F08");
extern u32 D_001F5F14 __asm__("D_001F5F14");
/* bootSettings viewed as bytes (the per-player flags at 0xa8 + mpIndex). */
extern u8 bootSettingsBytes[] __asm__("bootSettings");

/* Image data (no names yet). */
extern s32 D_003980C0[0x40] __asm__("D_003980C0");
extern s32 D_00379F60[0x40] __asm__("D_00379F60");
extern mpKeyValue_t D_3860A0[17] __asm__("D_3860A0");
extern mpKeyValue_t D_3980C8[0x20] __asm__("D_3980C8");
extern const u32 D_2204B0 __asm__("D_2204B0");
/* Two float ranges for m9532UpdateFlicker; 8 bytes each so [0] can be reached through $gp. */
extern float D_00221940[2] __asm__("D_00221940");
extern float D_00221948[2] __asm__("D_00221948");
extern char D_386050[] __asm__("D_386050");
extern char D_386070[] __asm__("D_386070");
extern char D_386088[] __asm__("D_386088");
extern char D_386170[] __asm__("D_386170");
extern s32 D_386128[] __asm__("D_386128");
extern char D_3863F8[] __asm__("D_3863F8");

#endif /* LEVELS_UPDATE_MOBY9532_H */
