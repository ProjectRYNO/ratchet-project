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
#include "mathfunc_inline.h"
#include "levels/include/update/moby8244.h"

/* Entry handed to the 0x10c2 sort callback: the moby it stands for is at 0x20. */
typedef struct m4290SortEntry { // 0x24
	/* 0x00 */ u8 pad00[0x20];
	/* 0x20 */ MobyInstance *pMoby;
} m4290SortEntry_t;

int MB_FastBsphereCheck(vec4 bSphere, float draw_dist, float *closestDistSqr) __asm__("MB_FastBsphereCheck");
extern void *pRegistered_PostDraws __asm__("pRegistered_PostDraws");
void RegisterDrawFunction(void *&, void (*)(moby *), MobyInstance *) __asm__("RegisterDrawFunction");
void MB_setState(MobyInstance *, s32, s32) __asm__("MB_setState");
MobyInstance *CreateMoby(s32 mClass, s32 varSize) __asm__("CreateMoby");
void DeleteMoby(MobyInstance *) __asm__("DeleteMoby");
struct part;
void DeletePart(part *) __asm__("DeletePart");
void GetMobyJointWorld(MobyInstance *pMoby, s32 index, vec4 &jpos) __asm__("GetMobyJointWorld");
void *func_003EBF40(MobyInstance *, s32, vec4 *, s32, s32, s32, s32, float) __asm__("func_003EBF40");
MobyInstance *SpawnMoby_639(M639_paramInit *params, vec4 &pos, MobyInstance *parent, vec4 *offset) __asm__("SpawnMoby_639");

/* Image data (no names yet). */
extern char D_37FD10[] __asm__("D_37FD10");
extern vec4 D_00372CB0[0x40] __asm__("D_00372CB0");
extern M639_paramInit D_38DBA0 __asm__("D_38DBA0");
extern MobyInstance *D_00223588 __asm__("D_00223588");

#endif /* LEVELS_UPDATE_MOBY3137_H */
