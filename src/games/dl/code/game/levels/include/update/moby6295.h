#ifndef LEVELS_UPDATE_MOBY6295_H
#define LEVELS_UPDATE_MOBY6295_H

/*
 * Multiplayer moby code that the mp image keeps in its game/update/moby6295 piece
 * (code/game/levels/mp/game/update/moby6295.cpp): the update code of classes 6295, 6296
 * and 6298 (lvl.vtbl). The layouts are derived from the retail assembly and hold only the
 * fields the code reaches. The common moby declarations come from moby8244.h.
 */

#include "levels/include/update/moby8244.h"

/* An entry of the table at D_374B50 that func_0040B090 walks (D_221274 entries). */
typedef struct m6295Entry { // 0xb0
	/* 0x00 */ u8 pad00[0x30];
	/* 0x30 */ vec4 pos;
	/* 0x40 */ u8 pad40[0x5c];
	/* 0x9c */ MobyInstance *pMoby;
	/* 0xa0 */ s32 hidden;
	/* 0xa4 */ u8 padA4[0xc];
} m6295Entry_t;

float MB_randRot() __asm__("MB_randRot");
void FX_DrawCamFacingPoly(vec4 &pos, s32 fxTex, s32 rgba, s32 alphaMode, float scale, float pushForward,
	float rot) __asm__("FX_DrawCamFacingPoly");

extern m6295Entry_t D_00374B50[] __asm__("D_374B50");
/* Declared small data: retail builds their addresses afresh for each access. */
extern s32 D_002235FC __asm__("D_002235FC") __attribute__((section(".sdata")));
extern float D_00223600 __asm__("D_00223600") __attribute__((section(".sdata")));

#endif /* LEVELS_UPDATE_MOBY6295_H */
