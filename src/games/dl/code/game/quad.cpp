#include "common.h"
#include "game_section.h"
#include "quad.h"
#include "mathfunc_inline.h"

void QuadScaleQuad(QuadDef *quad_t, float scale) __asm__("QuadScaleQuad");

void QuadResetQuad(QuadDef *quad) __asm__("QuadResetQuad");
/* Not byte-exact yet: 36 instruction words differ from retail (retail rematerializes each float constant in a GPR; ours shares them, so the function is 4 words shorter). */
GAME_SECTION(QuadResetQuad) void QuadResetQuad(QuadDef *quad)
{
	/* word pairs for (0, -1), (-1, 1), (0, 1) and (1, 1) */
	s128 xyN = wordsMergeLowNewFree(0xbf800000, 0);
	s128 zwN = wordsMergeLowNewFree(0x3f800000, 0xbf800000);
	s128 xyP = wordsMergeLowNewFree(0x3f800000, 0);
	s128 zwP = wordsMergeLowNewFree(0x3f800000, 0x3f800000);
	quad->xyzw[3].v = wordsJoinLowFree(zwP, xyP);
	quad->clamp = 0;
	quad->tex1 = 0xff9000000260;
	quad->xyzw[0].v = wordsJoinLowFree(zwN, xyN);
	quad->xyzw[1].v = wordsJoinLowFree(zwP, xyN);
	quad->xyzw[2].v = wordsJoinLowFree(zwN, xyP);
	quad->st[0][0] = 0.0f;
	quad->st[0][1] = 0.0f;
	quad->st[1][0] = 1.0f;
	quad->st[1][1] = 0.0f;
	quad->st[2][0] = 0.0f;
	quad->st[2][1] = 1.0f;
	quad->st[3][0] = 1.0f;
	quad->st[3][1] = 1.0f;
}

GAME_SECTION(QuadScaleQuad) void QuadScaleQuad(QuadDef *quad_t, float scale)
{
	s128 s;
	// The EE zero register supplies the 64-bit zero for the scalar transfer.
	register long zero __asm__("$0");
	register s32 raw __asm__("$2");
	raw = floatBits(scale);
	register long bits __asm__("$2") = raw + zero;
	register s128 first __asm__("vf3");
	VU0_ASM("lqc2 %0, %1" : "=j"(first) : "m"(quad_t->xyzw[0].v));
	VU0_ASM("qmtc2.ni %1, %0" : "=j"(s) : "e"(bits));
	quad_t->xyzw[0].v = vecScale3Free(first, s);
	quad_t->xyzw[1].v = vecScale3Free(quad_t->xyzw[1].v, s);
	quad_t->xyzw[2].v = vecScale3Free(quad_t->xyzw[2].v, s);
	quad_t->xyzw[3].v = vecScale3Free(quad_t->xyzw[3].v, s);
}

JUNK_ASM(func_004FBA50,
	"\taddiu $29, $29, 0x170\n"
	"\tnop\n");

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/quad", QuadDrawBillboard);
