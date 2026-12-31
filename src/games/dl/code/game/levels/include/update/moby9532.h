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
#include "mathfunc_inline.h"
#include "levels/include/update/moby8244.h"

/* pVar of moby class 0x2604; D_00221960 points at its one instance. */
typedef struct update9732 { // 0x88
	/* 0x00 */ u8 pad00[0x64];
	/* 0x64 */ float fade;
	/* 0x68 */ s32 value;
	/* 0x6c */ u8 pad6c[0xc];
	/* 0x78 */ float radius;
	/* 0x7c */ u8 pad7c[0x4];
	/* 0x80 */ s32 index;
	/* 0x84 */ s32 next;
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

extern s32 g_gameType __asm__("g_gameType");
extern s32 Level __asm__("Level");
extern guberMoby_t *pNetMobyClassEventHandler __asm__("pNetMobyClassEventHandler");
extern MobyInstance *MobyInstances __asm__("MobyInstances");
extern MobyInstance *MobyInstanceEnd __asm__("MobyInstanceEnd");

/* Image data (no names yet). */
extern s32 D_003980C0[0x40] __asm__("D_003980C0");
extern s32 D_00379F60[0x40] __asm__("D_00379F60");
extern mpKeyValue_t D_3860A0[17] __asm__("D_3860A0");
extern mpKeyValue_t D_3980C8[0x20] __asm__("D_3980C8");
/* Two float ranges for m9532UpdateFlicker; 8 bytes each so [0] can be reached through $gp. */
extern float D_00221940[2] __asm__("D_00221940");
extern float D_00221948[2] __asm__("D_00221948");
extern char D_386050[] __asm__("D_386050");
extern char D_386070[] __asm__("D_386070");
extern char D_386088[] __asm__("D_386088");
extern char D_386170[] __asm__("D_386170");
extern char D_3863F8[] __asm__("D_3863F8");

#endif /* LEVELS_UPDATE_MOBY9532_H */
