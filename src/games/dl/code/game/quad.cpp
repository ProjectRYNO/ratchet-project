#include "common.h"
#include "game_section.h"
#include "quad.h"
#include "mathfunc_inline.h"
#include "camera.h"

void QuadScaleQuad(QuadDef *quad_t, float scale) __asm__("QuadScaleQuad");

void QuadResetQuad(QuadDef *quad) __asm__("QuadResetQuad");
GAME_SECTION(QuadResetQuad) void QuadResetQuad(QuadDef *quad)
{
	s128 xyN, zwN, xyP, zwP;

	int lxyN, hxyN;
	WORDS_CONST_PAIR(xyN, lxyN, hxyN, 0, 0xbf800000);
	int lzwN, hzwN;
	WORDS_CONST_PAIR(zwN, lzwN, hzwN, 0xbf800000, 0x3f800000);
	int lzwP, hzwP;
	WORDS_CONST_PAIR(zwP, lzwP, hzwP, 0x3f800000, 0x3f800000);
	int lxyP, hxyP;
	WORDS_CONST_PAIR(xyP, lxyP, hxyP, 0, 0x3f800000);
	quad->clamp = 0;
	quad->st[0][0] = 0.0f;
	quad->st[0][1] = 0.0f;
	quad->st[1][0] = 1.0f;
	quad->st[1][1] = 0.0f;
	quad->st[2][0] = 0.0f;
	quad->st[2][1] = 1.0f;
	quad->st[3][0] = 1.0f;
	quad->tex1 = 0xff9000000260;
	quad->st[3][1] = 1.0f;
	quad->xyzw[0].v = WORDS_JOIN_XY_ZW(xyN, zwN);
	quad->xyzw[1].v = WORDS_JOIN_XY_ZW(xyN, zwP);
	quad->xyzw[2].v = WORDS_JOIN_XY_ZW(xyP, zwN);
	quad->xyzw[3].v = WORDS_JOIN_XY_ZW(xyP, zwP);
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

u64 GetEffectTex(int, int) __asm__("GetEffectTex");
float FastArcTan(float, float) __asm__("FastArcTan");
void DrawQuad___dupe4(void *self, QuadDef *quad_t, mtx4 *pMat, int iSort) __asm__("DrawQuad___dupe4");
void QuadDrawBillboard(vec4 pos, float size, int color, int alpha, float rot, int texID, int mode, float pushToCamera) __asm__("QuadDrawBillboard");
extern int FXReg __asm__("FXReg");

/* Draws a camera-facing quad at pos, rolled by rot and pushed pushToCamera toward the camera. */
/* QuadDrawBillboard is built from quadDrawBillboard.c. */
