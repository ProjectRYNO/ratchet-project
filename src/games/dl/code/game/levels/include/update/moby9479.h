#ifndef LEVELS_UPDATE_MOBY9479_H
#define LEVELS_UPDATE_MOBY9479_H

/*
 * Multiplayer moby code that the mp image keeps in its game/update/moby9479 piece
 * (code/game/levels/mp/game/update/moby9479.cpp). The prototype build has none of these
 * functions, so the pVar offsets used by the piece are taken from the retail assembly.
 */

#include "types.h"
#include "mobyutil.h"
#include "mobyfunc.h"
#include "levels/include/update/moby3137.h"
#include "FXSpawn.h"

/* Retail interface tables that the GetInterface functions hand out. */
extern u8 D_386BF0[0xd0] __asm__("D_386BF0");
extern u8 D_386F20[0xd0] __asm__("D_386F20");

/* Spawn parameters that func_004957B0 copies for SpawnMoby_639. */
extern M639_paramInit D_38E6F0 __asm__("D_38E6F0");

/* Shared level function (code/game/levels/shared/game/update/moby9479.cpp). */
void func_00481B80(void *p) __asm__("func_00481B80");

/* Also declared in moby9532.h (merge later). */
void *MobyGetInterface(s32 oClass, s32 type, s32 size) __asm__("MobyGetInterface___dupe2");

/* Declared locally in game/freeze.cpp (merge later). */
void sound_CorePlay(int, int, int) __asm__("sound_CorePlay");
void sound_Update() __asm__("sound_Update");
void Freeze_KillMessage() __asm__("Freeze_KillMessage");

/* func_00492458 is shared (code/game/levels/shared/game/update/moby9479.cpp); func_00496EF8 is this piece's. */
void func_00492458(vec4 *pos, s32 a, s32 b, MobyInstance *pMoby, float angle) __asm__("func_00492458");
void func_00496EF8(MobyInstance *pMoby) __asm__("func_00496EF8");

/* Also declared in moby9532.h, moby3709.h and 0040cfb8.h (merge later). */
void sound_KillByMoby(MobyInstance *pMoby, s32 bLoopingSoundsOnly) __asm__("sound_KillByMoby");

/* Level function outside this piece. */
void func_00504058(MobyInstance *pMoby, float a, float b, float c) __asm__("func_00504058");

/* Lightning style that func_00497470 passes to Lightning_SimpleTwoPoint. */
extern u8 D_388510[] __asm__("D_388510");
extern float cpu_usage __asm__("cpu_usage");

s128 LerpVec(s128 a, s128 b, float t) __asm__("Lerp___dupe3");
void *Lightning_SimpleTwoPoint(void *self, vec4 &start, vec4 &end, s32 lifeTime, s32 numStrands, bool contactBothEnds, void *pStyle, MobyInstance *startMoby, MobyInstance *endMoby, s32 color) __asm__("Lightning_SimpleTwoPoint");

/* Also declared in 0040cfb8.h (merge later). */
extern s32 gameMode __asm__("gameMode");
s32 Camera_IsInCutsceneAny() __asm__("Camera_IsInCutsceneAny__Fv");

/* Function of this piece that is still assembly. */
void func_0046D6A8(MobyInstance *pMoby) __asm__("func_0046D6A8");

/* Functions of this piece, declared for callers that come before them. */
void m9479InitManipulators(MobyInstance *pMoby);
void m9479UpdateDoorSound(MobyInstance *pMoby);

#endif
