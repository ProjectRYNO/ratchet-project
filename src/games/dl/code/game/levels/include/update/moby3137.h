#ifndef LEVELS_UPDATE_MOBY3137_H
#define LEVELS_UPDATE_MOBY3137_H

/*
 * Multiplayer moby code that the mp image keeps in its game/update/moby3137 piece
 * (code/game/levels/mp/game/update/moby3137.cpp). The prototype build has none of these
 * classes, so the layouts below are derived from the retail assembly. Own classes of the
 * piece (lvl.vtbl): 0xceb, 0xcec, 0x1af3, 0x106a and 0x10c2; 0x1094 (UpdateMoby_4244)
 * has its interface getter here too.
 */

#include "types.h"
#include "mobyutil.h"
#include "mobyfunc.h"
#include "sound.h"
#include "mathfunc_inline.h"
#include "levels/include/update/moby8244.h"
#include "guber/RemoteHero.h"
#include "network/nwObjects.h"
#include "network/nw.h"
#include "guber/GameController.h"

/* Entry handed to the 0x10c2 sort callback: the moby it stands for is at 0x20. */
typedef struct m4290SortEntry { // 0x24
	/* 0x00 */ u8 pad00[0x20];
	/* 0x20 */ MobyInstance *pMoby;
} m4290SortEntry_t;

/* Interface of moby class 0x2075 (MobyGetInterface(0x2075, 0, 0x24)); only the two slots used here are known. */
typedef struct m8309Interface { // 0x24
	/* 0x00 */ u8 pad00[0xc];
	/* 0x0c */ s32 (*getCount)();
	/* 0x10 */ void (*onEmpty)();
	/* 0x14 */ u8 pad14[0x10];
} m8309Interface_t;

int MB_FastBsphereCheck(vec4 bSphere, float draw_dist, float *closestDistSqr) __asm__("MB_FastBsphereCheck");
extern void *pRegistered_PostDraws __asm__("pRegistered_PostDraws");
void RegisterDrawFunction(void *&, void (*)(moby *), MobyInstance *) __asm__("RegisterDrawFunction");
void m3137Draw(moby *) __asm__("func_003B2B38");
void m3137DrawB(moby *) __asm__("func_003B2E88");
void MB_setState(MobyInstance *, s32, s32) __asm__("MB_setState");
MobyInstance *CreateMoby(s32 mClass, s32 varSize) __asm__("CreateMoby");
void DeleteMoby(MobyInstance *) __asm__("DeleteMoby");
struct part;
void DeletePart(part *) __asm__("DeletePart");
void GetMobyJointWorld(MobyInstance *pMoby, s32 index, vec4 &jpos) __asm__("GetMobyJointWorld");
void *func_003EBF40(MobyInstance *, s32, vec4 *, s32, s32, s32, s32, float) __asm__("func_003EBF40");
MobyInstance *SpawnMoby_639(M639_paramInit *params, vec4 &pos, MobyInstance *parent, vec4 *offset) __asm__("SpawnMoby_639");
s32 IsMobyPlayingSound(MobyInstance *pMoby, s16 handle) __asm__("IsMobyPlayingSound");
void SOUND_PLAY_LOOP(s32 &handle, MobyInstance *pMoby, s32 index) __asm__("SOUND_PLAY_LOOP");
void sound_Kill(s32 handle) __asm__("sound_Kill");
SoundData *sound_GetChannelFromHandle(s16 handle) __asm__("sound_GetChannelFromHandle");
void func_00509D90(void *a, vec4 b, vec4 *c, vec4 *d) __asm__("func_00509D90");
void m4290UpdateTurn(MobyInstance *pMoby) __asm__("func_003BF128");
s32 actuator_dbgplaywave(u32 wave, PAD *pPad) __asm__("actuator_dbgplaywave");
extern GAMECAMERA GameCamera[4] __asm__("GameCamera");
float FastDiffRots(float a, float b) __asm__("FastDiffRots");
float DeltAng(float &ang, float target, float speed, s32 dir) __asm__("DeltAng");
float AccelDeltAng(float &ang, float target, float &speed, float gain, float damp, float limit, s32 dir) __asm__("AccelDeltAng");
void GB_InitGameController(s32 timeLimit, LocalPlayerYourBaseGameData *pBase, CTFGameData *pCtf, DeathMatchGameData *pDm) __asm__("GB_InitGameController__FiP27LocalPlayerYourBaseGameDataP11CTFGameDataP18DeathMatchGameData");
void GB_Update() __asm__("GB_Update__Fv");
void *MobyGetInterface(s32 oClass, s32 type, s32 size) __asm__("MobyGetInterface___dupe2");
extern GameData g_GameControllerData __asm__("g_GameControllerData");
extern MobyInstance *MobyInstances __asm__("MobyInstances");
extern MobyInstance *MobyInstancePermEnd __asm__("MobyInstancePermEnd");

/* The hero's player index (Hero vtable slot 19). */
static inline s32 m4290HeroIndex(Hero *hero)
{
	return ((s32 (**)(Hero *))hero->__vtable)[19](hero);
}

/* Image data (no names yet). */
extern char D_37FD10[] __asm__("D_37FD10");
extern vec4 D_00372CB0[0x40] __asm__("D_00372CB0");
extern M639_paramInit D_38DBA0 __asm__("D_38DBA0");
extern MobyInstance *D_00223588 __asm__("D_00223588");

#endif /* LEVELS_UPDATE_MOBY3137_H */
