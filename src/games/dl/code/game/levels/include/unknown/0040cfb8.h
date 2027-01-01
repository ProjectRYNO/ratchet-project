#ifndef LEVELS_INCLUDE_UNKNOWN_0040CFB8_H
#define LEVELS_INCLUDE_UNKNOWN_0040CFB8_H

/*
 * mp: types and declarations for levels/mp/unknown/0040cfb8.cpp, the multiplayer code between
 * boot's moby6298 and moby8076. Its owning modules are not known yet: the Conquest weapon upgrade
 * HUD (0x0040dc70..0x0040ef58), team weapon upgrades (0x0040f128..0x0040f7c0) and the pvars of
 * classes 6557, 6898, 6967, 7110 and 7326 (ids from the image's class table). The pickup pad
 * (class 6703) is in update/moby6703.h.
 * Layouts are derived from the assembly; the prototype has none of these.
 */

#include "types.h"
#include "vector.h"
#include "mobyutil.h"
#include "mobyfunc.h"
#include "guber/Guber.h"
#include "guber/GuberEvent.h"
#include "guber/Hero.h"
#include "guber/LocalHero.h"
#include "guber/GameController.h"
#include "network/nw.h"
#include "ige/facadeapi/facadeApi.h"
#include "ige/deserializers/deserializers.h"
#include "levels/include/update/moby6703.h"

/* Moby pvar with a position at 0x70 (func_0040D2E0). */
typedef struct mobyVarsPos {
	/* 0x00 */ char unk_00[0x70];
	/* 0x70 */ vec4 pos;
} mobyVarsPos_t;

typedef struct upgradeHudFlash { // 0xc
	/* 0x00 */ u8 active;
	/* 0x04 */ float timer;
	/* 0x08 */ float rot;
} upgradeHudFlash_t;

/* One upgrade slot of a player's HUD; four per player. */
typedef struct upgradeHudEntry { // 0x18
	/* 0x00 */ u8 active;
	/* 0x04 */ int type;
	/* 0x08 */ char *text;
	/* 0x0c */ int texture;
	/* 0x10 */ float pulse;
	/* 0x14 */ u8 pulsing;
} upgradeHudEntry_t;

/* Per-player upgrade levels of the team upgrade moby. */
typedef struct upgradeVars {
	/* 0x00 */ char unk_00[0x8];
	/* 0x08 */ u8 level1[10];
	/* 0x12 */ u8 level2[10];
	/* 0x1c */ u8 level3[10];
	/* 0x26 */ u8 has1[10];
	/* 0x30 */ u8 has2[10];
	/* 0x3a */ u8 has3[10];
} upgradeVars_t;

typedef struct update6967 {
	/* 0x00 */ char unk_00[0x30];
	/* 0x30 */ vec4 jointPos;
	/* 0x40 */ Hero *pHero;
} update6967_t;

/* Interface 0 of class 0x266e (MobyGetInterface). */
typedef struct mobyInterface266e { // 0x18
	/* 0x00 */ void *unk_00;
	/* 0x04 */ void *unk_04;
	/* 0x08 */ void *unk_08;
	/* 0x0c */ int (*query)(MobyInstance *);
	/* 0x10 */ void *unk_10;
	/* 0x14 */ void *unk_14;
} mobyInterface266e_t;

guberEvent_t *CreateEvent(MobyInstance *, s32, s32, s32) __asm__("CreateEvent__9GuberMobyP12MobyInstanceiii");
guberEvent_t *FindEvent(MobyInstance *, s32, bool) __asm__("FindEvent__9GuberMobyP12MobyInstanceib");
u32 CreateSpawned(short oClass, short pvarSize, guberEvent_t **ppSpawnEvent, Guber *pParent) __asm__("CreateSpawned");
void *MobyGetInterface(s32 oClass, s32 type, s32 size) __asm__("MobyGetInterface___dupe2");
void MB_setState(MobyInstance *, s32, s32) __asm__("MB_setState");
void DeleteMoby(MobyInstance *) __asm__("DeleteMoby");
void GetMobyJointWorld(MobyInstance *pMoby, s32 joint, vec4 &pos) __asm__("GetMobyJointWorld");
s32 FastDecTimer(float &) __asm__("FastDecTimer___dupe5");
float FastSin(float) __asm__("FastSin");
float FastAddRots(float, float) __asm__("FastAddRots");
float Lerp(float, float, float) __asm__("Lerp___dupe2");
s32 FontLenScaled(const char *s, s32 len, float scale) __asm__("FontLenScaled");
bool SetTexture2(HANDLE_ID, s32) __asm__("SetTexture2");
s32 GUI_GetPlayerScreenMode(s32) __asm__("GUI_GetPlayerScreenMode");
s32 GUI_GetMode(s32) __asm__("GUI_GetMode__Fi");
s32 GUI_GetState(s32) __asm__("GUI_GetState");
void *GetDigeRam(void) __asm__("GetDigeRam");
float WPN_IsShieldChargerActive(void) __asm__("WPN_IsShieldChargerActive__Fv");
void func_003BD528(MobyInstance *) __asm__("func_003BD528");
void sound_KillByMoby(MobyInstance *pMoby, s32 bLoopingSoundsOnly) __asm__("sound_KillByMoby");
void sound_LevelPlay(u32 sound, u32 flags, MobyInstance *pMoby, s32 arg) __asm__("sound_LevelPlay__FUiUiP12MobyInstancei");
Hero *GB_GetHeroFromUID(u32 UID) __asm__("GB_GetHeroFromUID");
s32 func_005C17C0(HANDLE_ID, u8 *) __asm__("func_005C17C0");

/* Functions of the piece that are still assembly. */
void func_00412DB8(MobyInstance *) __asm__("func_00412DB8");
s32 func_00413000(MobyInstance *, Hero *) __asm__("func_00413000");
void func_00413148(MobyInstance *, s32, s32) __asm__("func_00413148");
void func_00415C00(MobyInstance *) __asm__("func_00415C00");
void func_00415EA0(MobyInstance *) __asm__("func_00415EA0");
void func_00416380(MobyInstance *) __asm__("func_00416380");

/* Functions of the piece, declared for calls ahead of their definitions. */
s32 upgradeHudIsSlotEmpty(s32 player, s32 slot);
s32 upgradeHudIsSlotReady(s32 player, s32 slot);
void upgradeHudResetFlash(s32 player);
void upgradeHudSetFlash(s32 player, s32 on);
void upgradeHudResetPosition(s32 player);
void upgradeHudInitIcon(s32 player, s32 slot);
void upgradeHudShowText(s32 player, s32 slot);
s32 m6703HasWeapon(MobyInstance *);
s32 m6703IsRandomWeapon(MobyInstance *);
s32 m6703IsHealth(MobyInstance *);
s32 m6703IsClass1b0b(MobyInstance *);
s32 m6703IsEnabled(MobyInstance *);
void m6703ReleaseItem(MobyInstance *);
void m6703Activate(MobyInstance *, s32 arg1, s32 arg2);
s32 m6703WeaponForClass(s32 oClass);
s32 m6703IconForType(s32 type);
s32 m6967CanCharge(MobyInstance *, float charge);

extern vec4 mobyOffsets[] __asm__("D_00375650");
extern upgradeHudFlash_t upgradeHudFlashes[] __asm__("D_00375CD0");
extern upgradeHudEntry_t upgradeHudEntries[4][4] __asm__("D_00375B50");
extern s32 upgradeHudFrameIds[4] __asm__("D_381550");
extern s32 upgradeHudScreenIds[] __asm__("D_381538");
extern float upgradeHudIconScale[] __asm__("D_381568");
extern float upgradeHudTextY[] __asm__("D_381580");
extern float upgradeHudTextShownY[] __asm__("D_381598");
extern float upgradeHudTextScale[] __asm__("D_3815B0");
extern float upgradeHudFontScale __asm__("D_002203DC");
extern float upgradeHudFontWidth __asm__("D_002203FC");
/* Network time in milliseconds; unsized so the compiler splits its address like retail. */
extern s32 netTime[] __asm__("D_172378");
extern s32 *gNumLocalHeroes __asm__("gNumLocalHeroes");
extern s32 gameMode __asm__("gameMode");
extern s32 g_gameType __asm__("g_gameType");
extern nwGameOptions_t *g_NW_GameOptions __asm__("g_NW_GameOptions");
extern GameData g_GameControllerData __asm__("g_GameControllerData");
extern Hero *g_Hero[10] __asm__("g_Hero");
extern u8 MobyClassLookup[] __asm__("MobyClassLookup");
extern MobyClass *MobyClassPtrs[] __asm__("MobyClassPtrs");

/* Writes one value to a guber event from a stack copy. */
template <class T> static inline void eventWrite(guberEvent_t *ev, T v)
{
	write(ev, (char *)&v, sizeof(T));
}

#endif
