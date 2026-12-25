#include "common.h"
#include "game_section.h"
#include "quad.h"
#include "mathfunc_inline.h"

void QuadScaleQuad(QuadDef *quad_t, float scale) __asm__("QuadScaleQuad");

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/quad", QuadResetQuad);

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
