#include "common.h"
#include "game_section.h"
#include "quad.h"
#include "mathfunc_inline.h"
#include "camera.h"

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

u64 GetEffectTex(int, int) __asm__("GetEffectTex");
float FastArcTan(float, float) __asm__("FastArcTan");
void DrawQuad___dupe4(void *self, QuadDef *quad_t, mtx4 *pMat, int iSort) __asm__("DrawQuad___dupe4");
void QuadDrawBillboard(vec4 pos, float size, int color, int alpha, float rot, int texID, int mode, float pushToCamera) __asm__("QuadDrawBillboard");
extern int FXReg __asm__("FXReg");

/* Draws a camera-facing quad at pos, rolled by rot and pushed pushToCamera toward the camera. */
/* Not byte-exact yet: 212 instruction words differ from retail (register allocation/scheduling only). */
GAME_SECTION(QuadDrawBillboard) void QuadDrawBillboard(vec4 pos, float size, int color, int alpha, float rot, int texID, int mode, float pushToCamera)
{
	QuadDef quad_t;
	mtx4 mtx;
	vec4f axisrot;
	s128 one = vecOneFree();
	s128 center = pos.v;
	s128 ofs;
	s128 lenSq;
	s128 sinCos;
	float hDist;
	float elev;
	float azim;
	float sinRot;
	float cosRot;
	float sinElev;
	float cosElev;
	float sinAzim;
	float cosAzim;
	int rgba;

	QuadResetQuad(&quad_t);
	quad_t.tex0 = GetEffectTex(texID, 1);
	ofs = vecSub3(center, Camera.pos.v);
	quad_t.alpha = ((u64)mode << 2) | 0x8000000040;
	rgba = color + (alpha << 24);
	VU0_OP("vmul.xyzw %0, %1, %1\n\tvaddy.x %0, %0, %0y" : "=&j"(lenSq) : "j"(ofs));
	qSqrt(lenSq);
	ofs = vecSub3(Camera.pos.v, center);
	quad_t.tex1 = 0xff9000000260;
	quad_t.rgba[0] = rgba;
	quad_t.rgba[3] = rgba;
	quad_t.rgba[2] = rgba;
	quad_t.rgba[1] = rgba;
	quad_t.clamp = 0;
	hDist = vecXFloat(vecToGprFree(qWaitRead()));
	elev = -FastArcTan(hDist, vecZFloat(ofs));
	azim = FastArcTan(vecXFloat(ofs), vecYFloat(ofs));
	sinCos = vecSinCos(vecFromBits(floatBits(rot)));
	sinRot = vecXFloat(sinCos);
	cosRot = vecYFloat(sinCos);
	sinCos = vecSinCos(vecFromBits(floatBits(elev)));
	sinElev = vecXFloat(sinCos);
	cosElev = vecYFloat(sinCos);
	sinCos = vecSinCos(vecFromBits(floatBits(azim)));
	sinAzim = vecXFloat(sinCos);
	cosAzim = vecYFloat(sinCos);
	mtx.m_v0.v = vecRowXyz0(cosElev * cosAzim, cosElev * sinAzim, -sinElev);
	mtx.m_v1.v = vecRowXyz0(cosAzim * (sinRot * sinElev) - cosRot * sinAzim, cosRot * cosAzim + sinRot * sinElev * sinAzim, cosElev * sinRot);
	mtx.m_v2.v = vecRowXyz0(cosRot * sinElev * cosAzim + sinRot * sinAzim, -cosAzim * sinRot + cosRot * sinElev * sinAzim, cosRot * cosElev);
	axisrot.x = rot;
	axisrot.y = elev;
	axisrot.z = azim;
	axisrot.w = 0.0f;
	ofs = vecSub3(Camera.pos.v, center);
	VU0_OP("vmul.xyzw %0, %1, %1\n\tvadday.x ACC, %0, %0y\n\tvmaddz.x %0, %2, %0z" : "=&j"(lenSq) : "j"(ofs), "j"(one));
	qRsqrt(vecFromBits(floatBits(pushToCamera)), lenSq);
	if (vecBits(lenSq)) {
		qWait();
		ofs = qScale3Free(ofs);
	} else {
		ofs = vecZero3Free();
	}
	mtx.m_v3.v = vecAdd3(center, ofs);
	((vec4f *)&mtx.m_v3)->w = 1.0f;
	QuadScaleQuad(&quad_t, size);
	DrawQuad___dupe4(&FXReg, &quad_t, &mtx, 0);
}
