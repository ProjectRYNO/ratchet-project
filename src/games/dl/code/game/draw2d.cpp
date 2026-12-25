#include "common.h"
#include "game_section.h"
#include "vector.h"
#include "gameglobals.h"
#include "mathfunc_inline.h"


unsigned int Draw2DZ __asm__("D_21EC20") GAME_GP_DATA = 0xffffff;
void ResetZ() __asm__("ResetZ");
void SetZ(unsigned int) __asm__("SetZ");

void PackQuadLTRB(vec2 *, float, float, float, float) __asm__("PackQuadLTRB");
void DrawQuad(vec2 *, unsigned int *, u64) __asm__("DrawQuad");
extern qword *vu1_bufPtr __asm__("vu1_bufPtr");
extern SCRN Scrn __asm__("Scrn");
extern u128 GIFtag_PrimGSprite __asm__("GIFtag_PrimGSprite");
extern u128 GIFtag_PrimGquad2 __asm__("GIFtag_PrimGquad2");
void ScalePoints(vec2 *, int, float, float) __asm__("ScalePoints");
void TranslatePoints(vec2 *, int, float, float) __asm__("TranslatePoints");
float FastSin(float) __asm__("FastSin");
float FastCos(float) __asm__("FastCos");
void RotatePoints(vec2 *, int, float) __asm__("RotatePoints");


float FastNearestPointOnLine3(vec4 *pOut, vec4 *pPoint, vec4 *pA, vec4 *pB) __asm__("FastNearestPointOnLine3");

void FastGenerateVert(void *pOut, void *pA, void *pB, float t) __asm__("FastGenerateVert");

GAME_SECTION(SetZ) void SetZ(unsigned int iZ)
{
	Draw2DZ = iZ & 0xffffff;
}

GAME_SECTION(ResetZ) void ResetZ()
{
	Draw2DZ = 0xffffff;
}

GAME_SECTION(TranslatePoints) void TranslatePoints(vec2 *vPoints, int iCount, float fTransX, float fTransY)
{
	int i;
	for (i = iCount - 1; i >= 0; i--) {
		vPoints[i].x += fTransX;
		vPoints[i].y += fTransY;
	}
}

GAME_SECTION(ScalePoints) void ScalePoints(vec2 *vPoints, int iCount, float fScaleX, float fScaleY)
{
	int i;
	for (i = iCount - 1; i >= 0; i--) {
		vPoints[i].x *= fScaleX;
		vPoints[i].y *= fScaleY;
	}
}

GAME_SECTION(RotatePoints) void RotatePoints(vec2 *vPoints, int iCount, float fRot)
{
	float s = FastSin(fRot);
	int i = iCount - 1;
	float c = FastCos(fRot);
	for (; i >= 0; i--) {
		float x = vPoints[i].x;
		float y = vPoints[i].y;
		float nx = x * c + y * s; float ny = y * c - x * s; vPoints[i].y = ny; vPoints[i].x = nx;
	}
}

GAME_SECTION(PackQuadLTRB) void PackQuadLTRB(vec2 *vPoints, float fL, float fT, float fR, float fB)
{
	vPoints[0].x = fL;
	vPoints[0].y = fT;
	vPoints[1].x = fR;
	vPoints[1].y = fT;
	vPoints[2].x = fL;
	vPoints[2].y = fB;
	vPoints[3].x = fR;
	vPoints[3].y = fB;
}

GAME_SECTION(DrawQuad) void DrawQuad(vec2 *vPoints, unsigned int *vColors, u64 iTex0)
{
	int nqw;
	int tw, th;
	u128 *pTag;
	u64 *q;

	if (iTex0 != 0) {
		nqw = 8;
		tw = (iTex0 >> 26) & 0xf;
		th = (iTex0 >> 30) & 0xf;
		tw = 1 << tw;
		th = 1 << th;
		th <<= 20;
		tw <<= 4;
	} else {
		nqw = 6;
	}
	(*vu1_bufPtr)[0] = nqw | 0x10000000;
	(*vu1_bufPtr)[1] = 0;
	(*vu1_bufPtr)[2] = 0;
	(*vu1_bufPtr)[3] = nqw | 0x50000000;
	vu1_bufPtr++;
	if (nqw == 8) pTag = &GIFtag_PrimGSprite;
	else pTag = &GIFtag_PrimGquad2;
	*(u128 *)vu1_bufPtr = *pTag;
	q = (u64 *)vu1_bufPtr;
	vu1_bufPtr++;
	if (nqw == 8) {
		u64 c0, c1, c2, c3;
		q[2] = iTex0;
		q[3] = 0x15c;
		c0 = vColors[0];
		q[5] = 0;
		q[4] = c0;
		q[6] = (long)((int)vPoints[0].x * 16 + Scrn.ofs_x - 8) | (long)((int)vPoints[0].y * 16 + Scrn.ofs_y - 8) << 16 | (u64)Draw2DZ << 32;
		c1 = vColors[1];
		q[8] = tw;
		q[7] = c1;
		q[9] = (long)((int)vPoints[1].x * 16 + Scrn.ofs_x - 8) | (long)((int)vPoints[1].y * 16 + Scrn.ofs_y - 8) << 16 | (u64)Draw2DZ << 32;
		c2 = vColors[2];
		q[11] = th;
		q[10] = c2;
		q[12] = (long)((int)vPoints[2].x * 16 + Scrn.ofs_x - 8) | (long)((int)vPoints[2].y * 16 + Scrn.ofs_y - 8) << 16 | (u64)Draw2DZ << 32;
		c3 = vColors[3];
		q[14] = th + tw;
		q[13] = c3;
		q[15] = (long)((int)vPoints[3].x * 16 + Scrn.ofs_x - 8) | (long)((int)vPoints[3].y * 16 + Scrn.ofs_y - 8) << 16 | (u64)Draw2DZ << 32;
		vu1_bufPtr += 7;
		return;
	}
	q[2] = 0x4c;
	q[3] = vColors[0];
	q[4] = (long)((int)vPoints[0].x * 16 + Scrn.ofs_x - 8) | (long)((int)vPoints[0].y * 16 + Scrn.ofs_y - 8) << 16 | (u64)Draw2DZ << 32;
	q[5] = vColors[1];
	q[6] = (long)((int)vPoints[1].x * 16 + Scrn.ofs_x - 8) | (long)((int)vPoints[1].y * 16 + Scrn.ofs_y - 8) << 16 | (u64)Draw2DZ << 32;
	q[7] = vColors[2];
	q[8] = (long)((int)vPoints[2].x * 16 + Scrn.ofs_x - 8) | (long)((int)vPoints[2].y * 16 + Scrn.ofs_y - 8) << 16 | (u64)Draw2DZ << 32;
	q[9] = vColors[3];
	q[10] = (long)((int)vPoints[3].x * 16 + Scrn.ofs_x - 8) | (long)((int)vPoints[3].y * 16 + Scrn.ofs_y - 8) << 16 | (u64)Draw2DZ << 32;
	q[11] = 0;
	vu1_bufPtr += 5;
}

void DrawQuad(vec2 *vPoints, unsigned int colour, u64 iTex0) __asm__("DrawQuad___dupe2");
GAME_SECTION(DrawQuad___dupe2) void DrawQuad(vec2 *vPoints, unsigned int colour, u64 iTex0)
{
	unsigned int colours[4];
	colours[0] = colour;
	colours[1] = colour;
	colours[2] = colour;
	colours[3] = colour;
	DrawQuad(vPoints, colours, iTex0);
}

void CalcMapUvs(vec4 *m, vec4 *s, vec2 *suv) __asm__("CalcMapUvs");
/* Not byte-exact yet: 73 instruction words differ from retail (register allocation/scheduling only). */
/* mA = identity with -m[0] as row 2, temp2 = inverse of the 2x2 edge basis, temp1 = mA * temp2; the
 * stack matrices are volatile because retail keeps their (dead) stores. */
GAME_SECTION(CalcMapUvs) void CalcMapUvs(vec4 *m, vec4 *s, vec2 *suv)
{
	volatile s128 mA[3];
	volatile s128 temp2[3];
	volatile s128 temp1[3];
	s128 rowZ, rowY, rowX, org, a, b, aBits, bBits, row0, row1, acc, r0, r1, r2, one;
	float ax, ay, bx, by, invDet;
	int i;

	VU0_ASM("vmr32.xyzw %0, vf0" : "=j"(rowZ));
	VU0_ASM("vmr32.xyzw %0, %1" : "=j"(rowY) : "j"(rowZ));
	org = vecLoadFree(*(s128 *)&m[0]);
	a = vecSub3Free(vecFromBitsFree(*(s128 *)&m[1]), org);
	b = vecSub3Free(vecFromBitsFree(*(s128 *)&m[2]), org);
	aBits = vecToGprFree(a);
	bBits = vecToGprFree(b);
	ay = vecXFloat(wordsYzxFree(aBits));
	by = vecXFloat(wordsYzxFree(bBits));
	bx = vecXFloat(bBits);
	ax = vecXFloat(aBits);
	VU0_OP("vmr32.xyzw %0, %1" : "=j"(rowX) : "j"(rowY));
	temp2[0] = rowX;
	temp2[1] = rowY;
	mA[0] = rowX;
	mA[1] = rowY;
	VU0_OP("vsub.xyz %0, vf0, %0" : "+j"(org));
	mA[2] = rowZ;
	VU0_OP("vmove.w %0, vf0" : "=j"(one));
	invDet = 1.0f / (ax * by - ay * bx);
	temp2[2] = rowZ;
	mA[2] = org;
	((volatile float *)&temp2[0])[0] = by * invDet;
	((volatile float *)&temp2[0])[1] = -ay * invDet;
	((volatile float *)&temp2[1])[1] = ax * invDet;
	((volatile float *)&temp2[1])[0] = -bx * invDet;
	row0 = vecLoadFree(*(s128 *)&temp2[0]);
	row1 = vecLoadFree(*(s128 *)&temp2[1]);
	acc = accMulXTokenFree(row0, rowX);
	acc = accMaddYFree(acc, row1, rowX);
	VU0_OP("vmaddz.xyzw %0, %1, %0z" : "+j"(rowX) : "j"(rowZ), "j"(acc));
	temp1[0] = rowX;
	VU0_OP("vmove.xyzw %0, %1" : "=j"(r0) : "j"(rowX));
	acc = accMulXTokenFree(row0, rowY);
	acc = accMaddYFree(acc, row1, rowY);
	VU0_OP("vmaddz.xyzw %0, %1, %0z" : "+j"(rowY) : "j"(rowZ), "j"(acc));
	temp1[1] = rowY;
	VU0_OP("vmove.xyzw %0, %1" : "=j"(r1) : "j"(rowY));
	acc = accMulXTokenFree(row0, org);
	acc = accMaddYFree(acc, row1, org);
	VU0_OP("vmaddz.xyzw %0, %0, %1z" : "+j"(rowZ) : "j"(org), "j"(acc));
	temp1[2] = rowZ;
	VU0_OP("vmove.xyzw %0, %1" : "=j"(r2) : "j"(rowZ));
	for (i = 3; i >= 0; i--) {
		s128 p = vecLoadFree(*(s128 *)s);
		s128 res = one;
		s128 bits;
		VU0_OP("vmulax.xyz ACC, %1, %2x" : "=j"(acc) : "j"(r0), "j"(p));
		VU0_OP("vmadday.xyz ACC, %1, %2y" : "+j"(acc) : "j"(r1), "j"(p));
		VU0_OP("vmaddz.xyz %0, %1, %2z" : "+j"(res) : "j"(r2), "j"(p), "j"(acc));
		s++;
		bits = vecToGprFree(res);
		suv->y = vecXFloat(wordsYzxFree(bits));
		suv->x = vecXFloat(bits);
		suv++;
	}
}

void GetScissoringScreen(int &, int &, int &, int &) __asm__("GetScissoringScreen");
void GetScreenFrustumCoords(int, int &, int &, int &, int &) __asm__("GetScreenFrustumCoords");
extern int g_ActiveDrawFrustum __asm__("g_ActiveDrawFrustum");
void DrawQuadMap(vec2 *vPoints, unsigned int *vColors, u64 iTex0) __asm__("DrawQuadMap");

/* Not byte-exact yet: 317 instruction words differ from retail (register allocation/scheduling only). */
GAME_SECTION(DrawQuadMap) void DrawQuadMap(vec2 *vPoints, unsigned int *vColors, u64 iTex0)
{
	vec2 s_uvs[4];
	vec4f m[4];
	vec4f s[4];
	int sl, sr, st, sb;
	int fx0, fy0, fx1, fy1;
	qword *pInitial;
	u64 *q;
	int sw, nStrips, x, i;
	float frac, fn, dut, dvt, dub, dvb;
	float ut, vt, ub, vb;

	GetScissoringScreen(sl, sr, st, sb);
	GetScreenFrustumCoords(g_ActiveDrawFrustum, fx0, fy0, fx1, fy1);
	sl -= fx0;
	sr -= fx0;
	st -= fy0;
	sb -= fy0;
	for (i = 0; i < 4; i++) {
		m[i].x = vPoints[i].x;
		m[i].y = vPoints[i].y;
		m[i].z = 1.0f;
		m[i].w = 0.0f;
		s[i].z = 1.0f;
		s[i].w = 0.0f;
	}
	s[0].x = sl;
	s[0].y = st;
	s[1].x = sr;
	s[1].y = st;
	s[2].x = sl;
	s[2].y = sb;
	s[3].x = sr;
	s[3].y = sb;
	CalcMapUvs((vec4 *)m, (vec4 *)s, s_uvs);
	pInitial = vu1_bufPtr;
	q = (u64 *)(pInitial + 1);
	q[0] = 0x3400000000000001;
	q[1] = 0x16;
	q[2] = iTex0;
	q[3] = vColors[0] | 0x3f80000000000000;
	q[4] = 0x54;
	q[5] = 0;
	sw = sr - sl;
	nStrips = sw >> 5;
	frac = (float)(nStrips << 5) / (float)sw;
	fn = nStrips;
	dut = (s_uvs[1].x - s_uvs[0].x) * frac / fn;
	dvt = (s_uvs[1].y - s_uvs[0].y) * frac / fn;
	dub = (s_uvs[3].x - s_uvs[2].x) * frac / fn;
	dvb = (s_uvs[3].y - s_uvs[2].y) * frac / fn;
	i = (nStrips + 1) * 2;
	if (sw & 0x1f)
		i += 2;
	q[7] = 0x52;
	q[6] = i | 0x2400000000000000;
	q += 8;
	ut = s_uvs[0].x;
	vt = s_uvs[0].y;
	ub = s_uvs[2].x;
	vb = s_uvs[2].y;
	x = sl;
	for (i = nStrips + 1; nStrips >= 0 && i != 0; i--) {
		int sx = x * 16;
		((float *)q)[0] = ut;
		((float *)q)[1] = vt;
		x += 0x20;
		q++;
		ut += dut;
		vt += dvt;
		*q++ = (long)(sx + Scrn.ofs_x - 8) | (long)(st * 16 + Scrn.ofs_y - 8) << 16 | (u64)Draw2DZ << 32;
		((float *)q)[0] = ub;
		((float *)q)[1] = vb;
		q++;
		ub += dub;
		vb += dvb;
		*q++ = (long)(sx + Scrn.ofs_x - 8) | (long)(sb * 16 + Scrn.ofs_y - 8) << 16 | (u64)Draw2DZ << 32;
	}
	if (sw & 0x1f) {
		((float *)q)[0] = s_uvs[1].x;
		((float *)q)[1] = s_uvs[1].y;
		q++;
		*q++ = (long)(sr * 16 + Scrn.ofs_x - 8) | (long)(st * 16 + Scrn.ofs_y - 8) << 16 | (u64)Draw2DZ << 32;
		((float *)q)[0] = s_uvs[3].x;
		((float *)q)[1] = s_uvs[3].y;
		q++;
		*q++ = (long)(sr * 16 + Scrn.ofs_x - 8) | (long)(sb * 16 + Scrn.ofs_y - 8) << 16 | (u64)Draw2DZ << 32;
	}
	*q++ = 0x1000000000008001;
	*q++ = 0xe;
	*q++ = 0;
	*q++ = 0x3f;
	{
		unsigned int size = ((char *)q - (char *)(pInitial + 1)) >> 4;
		(*vu1_bufPtr)[0] = size | 0x10000000;
		(*vu1_bufPtr)[1] = 0;
		(*vu1_bufPtr)[2] = 0;
		(*vu1_bufPtr)[3] = size | 0x50000000;
		vu1_bufPtr += size + 1;
	}
}

void FastIntersectVert(void) __asm__("FastIntersectVert");
GAME_SECTION(FastIntersectVert) void FastIntersectVert(void)
{
	__asm__ volatile(
		".set noreorder\n.set noat\n"
		"\tsrl $9, $7, 1\n"
		"\tlwc1 $f0, 0xc($5)\n"
		"\tsll $9, $9, 2\n"
		"\tlwc1 $f1, 0xc($6)\n"
		"\tadd $8, $5, $9\n"
		"\tlwc1 $f5, 0x10($5)\n"
		"\tsub.s $f1, $f1, $f0\n"
		"\tlw $8, 0x0($8)\n"
		"\tadd $9, $6, $9\n"
		"\tlwc1 $f4, 0x10($6)\n"
		"\tsll $7, $7, 31\n"
		"\tlw $9, 0x0($9)\n"
		"\txor $8, $8, $7\n"
		"\tsub.s $f4, $f4, $f5\n"
		"\tmtc1 $8, $f2\n"
		"\txor $9, $9, $7\n"
		"\tmtc1 $9, $f3\n"
		"\tnop\n"
		"\tsub.s $f0, $f2, $f0\n"
		"\tlw $9, 0x18($5)\n"
		"\tsub.s $f3, $f2, $f3\n"
		"\tnop\n"
		"\tpextlb $9, $0, $9\n"
		"\tlw $8, 0x18($6)\n"
		"\tpextlh $9, $0, $9\n"
		"\tlwc1 $f2, 0x14($5)\n"
		"\tpextlb $8, $0, $8\n"
		"\tqmtc2.ni $9, $vf3\n"
		"\tadd.s $f1, $f1, $f3\n"
		"\tnop\n"
		"\tpextlh $8, $0, $8\n"
		"\tbnez $0, FastIntersectVert\n"
		"\tnop\n"
		"\tnop\n"
		"\tvitof0.xyzw $vf3, $vf3\n"
		"\tnop\n"
		"\tdiv.s $f0, $f0, $f1\n"
		"\tqmtc2.ni $8, $vf4\n"
		"\tlwc1 $f3, 0x14($6)\n"
		"\tnop\n"
		"\tnop\n"
		"\tnop\n"
		"\tnop\n"
		"\tnop\n"
		"\tvitof0.xyzw $vf4, $vf4\n"
		"\tnop\n"
		"\tnop\n"
		"\tnop\n"
		"\tsub.s $f3, $f3, $f2\n"
		"\tlqc2 $vf2, 0x0($6)\n"
		"\tmul.s $f4, $f4, $f0\n"
		"\tlqc2 $vf1, 0x0($5)\n"
		"\tmfc1 $8, $f0\n"
		"\tnop\n"
		"\tnop\n"
		"\tnop\n"
		"\tqmtc2.ni $8, $vf5\n"
		"\tmul.s $f3, $f3, $f0\n"
		"\tvmulaw.xyzw ACC, $vf3, $vf0w\n"
		"\tnop\n"
		"\tvmaddax.xyzw ACC, $vf4, $vf5x\n"
		"\tnop\n"
		"\tvmsubx.xyzw $vf3, $vf3, $vf5x\n"
		"\tnop\n"
		"\tvmulaw.xyzw ACC, $vf1, $vf0w\n"
		"\tnop\n"
		"\tvmaddax.xyzw ACC, $vf2, $vf5x\n"
		"\tnop\n"
		"\tadd.s $f4, $f4, $f5\n"
		"\tnop\n"
		"\tvftoi4.xyzw $vf3, $vf3\n"
		"\tnop\n"
		"\tadd.s $f3, $f3, $f2\n"
		"\tnop\n"
		"\tvmsubx.xyzw $vf2, $vf1, $vf5x\n"
		"\tnop\n"
		"\tnop\n"
		"\tnop\n"
		"\tswc1 $f4, 0x10($4)\n"
		"\tnop\n"
		"\tqmfc2.ni $9, $vf3\n"
		"\tori $8, $0, 0x2\n"
		"\tswc1 $f3, 0x14($4)\n"
		"\tpcpyh $8, $8\n"
		"\tppach $9, $0, $9\n"
		"\tsqc2 $vf2, 0x0($4)\n"
		"\tbnez $0, FastIntersectVert\n"
		"\tpaddh $9, $9, $8\n"
		"\tbnez $0, FastIntersectVert\n"
		"\tpsrlh $9, $9, 4\n"
		"\tbnez $0, FastIntersectVert\n"
		"\tppacb $9, $0, $9\n"
		"\tjr $31\n"
		"\tsw $9, 0x18($4)\n"
		".set at\n.set reorder\n" GAME_ASM_TAIL(FastIntersectVert) : : : "memory");
}

GAME_SECTION(FastGenerateVert) void FastGenerateVert(void *pOut, void *pA, void *pB, float t)
{
	__asm__ volatile(
		".set noreorder\n.set noat\n"
		"\tlw $8, 0x18($5)\n"
		"\tnop\n"
		"\tmfc1 $10, $f12\n"
		"\tnop\n"
		"\tpextlb $8, $0, $8\n"
		"\tlw $9, 0x18($6)\n"
		"\tpextlh $8, $0, $8\n"
		"\tqmtc2.ni $10, $vf1\n"
		"\tqmtc2.ni $8, $vf5\n"
		"\tpextlb $9, $0, $9\n"
		"\tpextlh $9, $0, $9\n"
		"\tbnez $0, FastGenerateVert\n"
		"\tqmtc2.ni $9, $vf3\n"
		"\tnop\n"
		"\tvitof0.xyzw $vf5, $vf5\n"
		"\tvsubx.w $vf6, $vf0, $vf1x\n"
		"\tvitof0.xyzw $vf3, $vf3\n"
		"\tnop\n"
		"\tnop\n"
		"\tnop\n"
		"\tlqc2 $vf2, 0x0($5)\n"
		"\tnop\n"
		"\tvmulaw.xyzw ACC, $vf5, $vf6w\n"
		"\tvmaddx.xyzw $vf5, $vf3, $vf1x\n"
		"\tlqc2 $vf3, 0x0($6)\n"
		"\tnop\n"
		"\tvmulaw.xyzw ACC, $vf2, $vf6w\n"
		"\tvmaddx.xyzw $vf2, $vf3, $vf1x\n"
		"\tvftoi4.xyzw $vf5, $vf5\n"
		"\tnop\n"
		"\tlqc2 $vf3, 0x10($5)\n"
		"\tnop\n"
		"\tlqc2 $vf4, 0x10($6)\n"
		"\tnop\n"
		"\tvmulaw.xy ACC, $vf3, $vf6w\n"
		"\tori $8, $0, 0x2\n"
		"\tvmaddx.xy $vf3, $vf4, $vf1x\n"
		"\tnop\n"
		"\tpcpyh $8, $8\n"
		"\tqmfc2.ni $9, $vf5\n"
		"\tppach $9, $0, $9\n"
		"\tpaddh $9, $9, $8\n"
		"\tpsrlh $9, $9, 4\n"
		"\tsqc2 $vf3, 0x10($4)\n"
		"\tppacb $9, $0, $9\n"
		"\tsqc2 $vf2, 0x0($4)\n"
		"\tjr $31\n"
		"\tsw $9, 0x18($4)\n"
		".set at\n.set reorder\n" GAME_ASM_TAIL(FastGenerateVert) : : : "memory");
}

GAME_SECTION(FastNearestPointOnLine3) float FastNearestPointOnLine3(vec4 *pOut, vec4 *pPoint, vec4 *pA, vec4 *pB)
{
	__asm__ volatile(
		".set noreorder\n.set noat\n"
		"	vaddw.xyz $vf24, $vf0, $vf0w\n"
		"	lqc2 $vf1, 0x0($5)\n"
		"	lqc2 $vf2, 0x0($6)\n"
		"	lqc2 $vf3, 0x0($7)\n"
		"	vsub.xyz $vf4, $vf2, $vf1\n"
		"	vsub.xyz $vf5, $vf3, $vf1\n"
		"	vmul.xyz $vf6, $vf4, $vf4\n"
		"	vmul.xyz $vf7, $vf4, $vf5\n"
		"	vadday.x ACC, $vf6, $vf6y\n"
		"	vmaddz.x $vf6, $vf24, $vf6z\n"
		"	vadday.x ACC, $vf7, $vf7y\n"
		"	vmaddz.x $vf7, $vf24, $vf7z\n"
		"	vdiv Q, $vf7x, $vf6x\n"
		"	vwaitq\n"
		"	vaddq.x $vf8, $vf0, Q\n"
		"	vminiw.x $vf7, $vf8, $vf0w\n"
		"	qmfc2.ni $8, $vf8\n"
		"	nop\n"
		"	vmaxx.x $vf7, $vf7, $vf0x\n"
		"	mtc1 $8, $f0\n"
		"	vmulax.xyz ACC, $vf4, $vf7x\n"
		"	vmaddw.xyz $vf1, $vf1, $vf0w\n"
		"	jr $31\n"
		"	sqc2 $vf1, 0x0($4)\n"
		".set at\n.set reorder\n" GAME_ASM_TAIL(FastNearestPointOnLine3) : : : "memory");
}

void FastDrawQuadReal(void) __asm__("FastDrawQuadReal");
GAME_SECTION(FastDrawQuadReal) void FastDrawQuadReal(void)
{
	__asm__ volatile(
		".set noreorder\n.set noat\n"
		"\tlqc2 $vf10, 0x0($4)\n"
		"\tpcpyld $16, $16, $0\n"
		"\tlqc2 $vf11, 0x10($4)\n"
		"\tlui $24, %%hi(D_0022597F + 0x4101)\n"
		"\taddiu $24, $24, %%lo(D_0022597F + 0x4101)\n"
		"\tlqc2 $vf12, 0x20($4)\n"
		"\tlqc2 $vf13, 0x30($4)\n"
		"\tlui $16, %%hi(VC)\n"
		"\taddiu $16, $16, %%lo(VC)\n"
		"\tlqc2 $vf25, 0x140($24)\n"
		"\tbeq $0, $5, .L0044C028\n"
		"\tlqc2 $vf30, -0x56df($28)\n" /* RenderConsts0 */
		"\tlqc2 $vf1, 0x0($5)\n"
		"\tlqc2 $vf2, 0x10($5)\n"
		"\tlqc2 $vf3, 0x20($5)\n"
		"\tlqc2 $vf4, 0x30($5)\n"
		"\tvmulax.xyzw ACC, $vf1, $vf10x\n"
		"\tvmadday.xyzw ACC, $vf2, $vf10y\n"
		"\tvmaddaz.xyzw ACC, $vf3, $vf10z\n"
		"\tvmaddw.xyzw $vf10, $vf4, $vf10w\n"
		"\tvmulax.xyzw ACC, $vf1, $vf11x\n"
		"\tvmadday.xyzw ACC, $vf2, $vf11y\n"
		"\tvmaddaz.xyzw ACC, $vf3, $vf11z\n"
		"\tvmaddw.xyzw $vf11, $vf4, $vf11w\n"
		"\tvmulax.xyzw ACC, $vf1, $vf12x\n"
		"\tvmadday.xyzw ACC, $vf2, $vf12y\n"
		"\tvmaddaz.xyzw ACC, $vf3, $vf12z\n"
		"\tvmaddw.xyzw $vf12, $vf4, $vf12w\n"
		"\tvmulax.xyzw ACC, $vf1, $vf13x\n"
		"\tvmadday.xyzw ACC, $vf2, $vf13y\n"
		"\tvmaddaz.xyzw ACC, $vf3, $vf13z\n"
		"\tvmaddw.xyzw $vf13, $vf4, $vf13w\n"
		".L0044C028:\n"
		"\tvsub.xyz $vf10, $vf10, $vf25\n"
		"\tvsub.xyz $vf11, $vf11, $vf25\n"
		"\tvsub.xyz $vf12, $vf12, $vf25\n"
		"\tvsub.xyz $vf13, $vf13, $vf25\n"
		"\tvmulz.xyz $vf10, $vf10, $vf30z\n"
		"\tvmulz.xyz $vf11, $vf11, $vf30z\n"
		"\tvmulz.xyz $vf12, $vf12, $vf30z\n"
		"\tvmulz.xyz $vf13, $vf13, $vf30z\n"
		"\tlqc2 $vf1, 0x40($24)\n"
		"\tpcpyld $17, $17, $0\n"
		"\tlqc2 $vf2, 0x50($24)\n"
		"\tpcpyld $18, $18, $4\n"
		"\tlqc2 $vf3, 0x60($24)\n"
		"\tpcpyld $19, $19, $0\n"
		"\tlqc2 $vf4, 0x70($24)\n"
		"\tpcpyld $23, $31, $23\n"
		"\tlqc2 $vf26, 0x180($16)\n"
		"\tnop\n"
		"\tvmulax.xyzw ACC, $vf1, $vf13x\n"
		"\tvmadday.xyzw ACC, $vf2, $vf13y\n"
		"\tvmaddaz.xyzw ACC, $vf3, $vf13z\n"
		"\tvmaddw.xyzw $vf13, $vf4, $vf0w\n"
		"\tvmuly.xy $vf19, $vf26, $vf30y\n"
		"\tvmove.zw $vf19, $vf26\n"
		"\tvmulax.xyzw ACC, $vf1, $vf12x\n"
		"\tvmadday.xyzw ACC, $vf2, $vf12y\n"
		"\tvmaddaz.xyzw ACC, $vf3, $vf12z\n"
		"\tvmaddw.xyzw $vf12, $vf4, $vf0w\n"
		"\tvmulax.xyzw ACC, $vf1, $vf11x\n"
		"\tvmadday.xyzw ACC, $vf2, $vf11y\n"
		"\tvmaddaz.xyzw ACC, $vf3, $vf11z\n"
		"\tvmaddw.xyzw $vf11, $vf4, $vf0w\n"
		"\tvmulax.xyzw ACC, $vf1, $vf10x\n"
		"\tvmadday.xyzw ACC, $vf2, $vf10y\n"
		"\tvmaddaz.xyzw ACC, $vf3, $vf10z\n"
		"\tvmaddw.xyzw $vf10, $vf4, $vf0w\n"
		"\tvmul.xyzw $vf14, $vf10, $vf19\n"
		"\tvmul.xyzw $vf15, $vf11, $vf19\n"
		"\tvmul.xyzw $vf16, $vf12, $vf19\n"
		"\tvmul.xyzw $vf17, $vf13, $vf19\n"
		"\tvclipw.xyz $vf17, $vf17w\n"
		"\tvclipw.xyz $vf16, $vf16w\n"
		"\tvclipw.xyz $vf15, $vf15w\n"
		"\tvclipw.xyz $vf14, $vf14w\n"
		"\tqmfc2.ni $8, $vf14\n"
		"\tlui $14, (0x410410 >> 16)\n"
		"\tqmfc2.ni $9, $vf15\n"
		"\tori $14, $14, (0x410410 & 0xffff)\n"
		"\tqmfc2.ni $10, $vf16\n"
		"\tpcpyud $8, $8, $0\n"
		"\tqmfc2.ni $11, $vf17\n"
		"\tpcpyud $9, $9, $0\n"
		"\tcfc2.ni $25, $vi18\n"
		"\tpcpyud $10, $10, $0\n"
		"\tbgez $8, .L0044C130\n"
		"\tpcpyud $11, $11, $0\n"
		"\tori $12, $25, 0x3\n"
		"\tori $13, $25, 0xc\n"
		"\tbnez $12, .L0044C120\n"
		"\tnop\n"
		"\tori $25, $25, 0x3\n"
		"\tnop\n"
		".L0044C120:\n"
		"\tbnez $13, .L0044C130\n"
		"\tnop\n"
		"\tori $25, $25, 0xc\n"
		"\tnop\n"
		".L0044C130:\n"
		"\tand $14, $14, $25\n"
		"\tandi $15, $25, 0x3f\n"
		"\tbnez $14, .L0044C1F0\n"
		"\tsrl $25, $25, 6\n"
		"\tbeqz $15, .L0044C208\n"
		"\tandi $12, $25, 0x3\n"
		"\tbgez $9, .L0044C170\n"
		"\tnop\n"
		"\tbnez $12, .L0044C160\n"
		"\tandi $13, $25, 0xc\n"
		"\tori $25, $25, 0x3\n"
		"\tnop\n"
		".L0044C160:\n"
		"\tbnez $13, .L0044C170\n"
		"\tnop\n"
		"\tori $25, $25, 0xc\n"
		"\tnop\n"
		".L0044C170:\n"
		"\tand $15, $15, $25\n"
		"\tsrl $25, $25, 6\n"
		"\tbeqz $15, .L0044C208\n"
		"\tandi $12, $25, 0x3\n"
		"\tbgez $10, .L0044C1A8\n"
		"\tnop\n"
		"\tbnez $12, .L0044C198\n"
		"\tandi $13, $25, 0xc\n"
		"\tori $25, $25, 0x3\n"
		"\tnop\n"
		".L0044C198:\n"
		"\tbnez $13, .L0044C1A8\n"
		"\tnop\n"
		"\tori $25, $25, 0xc\n"
		"\tnop\n"
		".L0044C1A8:\n"
		"\tand $15, $15, $25\n"
		"\tsrl $25, $25, 6\n"
		"\tbeqz $15, .L0044C208\n"
		"\tandi $12, $25, 0x3\n"
		"\tbgez $11, .L0044C1E0\n"
		"\tnop\n"
		"\tbnez $12, .L0044C1D0\n"
		"\tandi $13, $25, 0xc\n"
		"\tori $25, $25, 0x3\n"
		"\tnop\n"
		".L0044C1D0:\n"
		"\tbnez $13, .L0044C1E0\n"
		"\tnop\n"
		"\tori $25, $25, 0xc\n"
		"\tnop\n"
		".L0044C1E0:\n"
		"\tand $15, $15, $25\n"
		"\tnop\n"
		"\tbeqz $15, .L0044C208\n"
		"\tnop\n"
		".L0044C1F0:\n"
		"\tpcpyud $16, $16, $0\n"
		"\tpcpyud $31, $23, $0\n"
		"\tpcpyud $17, $17, $0\n"
		"\tpcpyud $18, $18, $0\n"
		"\tjr $31\n"
		"\tpcpyud $19, $19, $0\n"
		".L0044C208:\n"
		"\tvmul.xyzw $vf14, $vf10, $vf26\n"
		"\tvaddaz.z ACC, $vf14, $vf15z\n"
		"\tvmaddaw.z ACC, $vf16, $vf0w\n"
		"\tvmaddw.z $vf1, $vf17, $vf0w\n"
		"\tvmul.xyzw $vf15, $vf11, $vf26\n"
		"\tvmul.xyzw $vf16, $vf12, $vf26\n"
		"\tvmul.xyzw $vf17, $vf13, $vf26\n"
		"\tvftoi0.xyzw $vf1, $vf1\n"
		"\tvclipw.xyz $vf14, $vf14w\n"
		"\tvclipw.xyz $vf15, $vf15w\n"
		"\tvclipw.xyz $vf16, $vf16w\n"
		"\tvclipw.xyz $vf17, $vf17w\n"
		"\tqmfc2.ni $8, $vf1\n"
		"\tori $9, $0, 0x3ff\n"
		"\tlqc2 $vf31, -0x56cf($28)\n" /* D_2202B0 */
		"\taddi $4, $0, 0xc\n"
		"\tpexew $8, $8\n"
		"\tlqc2 $vf27, 0x190($16)\n"
		"\tsra $8, $8, 5\n"
		"\tvdiv Q, $vf31x, $vf10w\n"
		"\tcfc2.ni $2, $vi18\n"
		"\tpminw $8, $8, $9\n"
		"\tlqc2 $vf28, 0x1a0($16)\n"
		"\tpmaxw $8, $8, $0\n"
		"\tbnez $2, .L0044C488\n"
		"\tsll $19, $8, 1\n"
		"\tjal writeGSHeader\n"
		"\tlqc2 $vf14, 0x50($18)\n"
		"\tlui $8, (0x20000000 >> 16)\n"
		"\tori $9, $0, 0xee\n"
		"\tdsll32 $8, $8, 0\n"
		"\tld $10, 0x80($18)\n"
		"\tori $8, $8, 0x1\n"
		"\tori $11, $0, 0x14\n"
		"\tvmulaw.xyzw ACC, $vf28, $vf0w\n"
		"\tvmaddq.xyzw $vf10, $vf10, Q\n"
		"\tvmulq.xy $vf14, $vf14, Q\n"
		"\tvmulq.w $vf1, $vf0, Q\n"
		"\tpcpyud $16, $16, $0\n"
		"\tvftoi4.xyzw $vf10, $vf10\n"
		"\tpcpyld $12, $9, $8\n"
		"\tpcpyld $13, $11, $10\n"
		"\tvdiv Q, $vf31x, $vf11w\n"
		"\tqmfc2.ni $8, $vf14\n"
		"\tqmfc2.ni $9, $vf10\n"
		"\tsd $8, 0x58($1)\n"
		"\tppach $10, $9, $9\n"
		"\tsq $12, 0x0($1)\n"
		"\tpcpyud $9, $9, $0\n"
		"\tsq $13, 0x10($1)\n"
		"\tpsraw $9, $9, 4\n"
		"\tsw $10, 0x68($1)\n"
		"\tsw $9, 0x6c($1)\n"
		"\tdsra32 $9, $9, 0\n"
		"\taddi $11, $0, 0xff\n"
		"\tpminw $9, $9, $11\n"
		"\tpmaxw $9, $9, $0\n"
		"\tsb $9, 0x6f($1)\n"
		"\tlui $8, (0xf4000000 >> 16)\n"
		"\tlui $9, (0x4124124 >> 16)\n"
		"\tdsll32 $8, $8, 0\n"
		"\tori $9, $9, (0x4124124 & 0xffff)\n"
		"\tori $8, $8, 0x8001\n"
		"\tlui $10, (0x12412068 >> 16)\n"
		"\tori $10, $10, (0x12412068 & 0xffff)\n"
		"\tsd $0, 0xb8($1)\n"
		"\tpextlw $9, $9, $10\n"
		"\tpcpyld $8, $9, $8\n"
		"\tsq $8, 0x30($1)\n"
		"\tvmr32.xyzw $vf1, $vf1\n"
		"\tvmaddq.xyzw $vf11, $vf11, Q\n"
		"\tvmulq.zw $vf14, $vf14, Q\n"
		"\tvmulq.w $vf1, $vf0, Q\n"
		"\tvdiv Q, $vf31x, $vf12w\n"
		"\tvftoi4.xyzw $vf11, $vf11\n"
		"\tqmfc2.ni $8, $vf14\n"
		"\tqmfc2.ni $9, $vf11\n"
		"\tsd $8, 0x70($1)\n"
		"\tppach $10, $9, $9\n"
		"\tpcpyud $9, $9, $0\n"
		"\tpsraw $9, $9, 4\n"
		"\tsw $10, 0x80($1)\n"
		"\tsw $9, 0x84($1)\n"
		"\tdsra32 $9, $9, 0\n"
		"\taddi $11, $0, 0xff\n"
		"\tpminw $9, $9, $11\n"
		"\tpmaxw $9, $9, $0\n"
		"\tsb $9, 0x87($1)\n"
		"\tqmfc2.ni $9, $vf14\n"
		"\tsd $9, 0x58($1)\n"
		"\tpcpyud $9, $9, $9\n"
		"\tsd $9, 0x70($1)\n"
		"\tlqc2 $vf15, 0x60($18)\n"
		"\tvmr32.xyzw $vf1, $vf1\n"
		"\tvmaddq.xyzw $vf12, $vf12, Q\n"
		"\tvmulq.xy $vf15, $vf15, Q\n"
		"\tvmulq.w $vf1, $vf0, Q\n"
		"\tvdiv Q, $vf31x, $vf13w\n"
		"\tvftoi4.xyzw $vf12, $vf12\n"
		"\tqmfc2.ni $8, $vf14\n"
		"\tqmfc2.ni $9, $vf12\n"
		"\tsd $8, 0x88($1)\n"
		"\tppach $10, $9, $9\n"
		"\tpcpyud $9, $9, $0\n"
		"\tpsraw $9, $9, 4\n"
		"\tsw $10, 0x98($1)\n"
		"\tsw $9, 0x9c($1)\n"
		"\tdsra32 $9, $9, 0\n"
		"\taddi $11, $0, 0xff\n"
		"\tpminw $9, $9, $11\n"
		"\tpmaxw $9, $9, $0\n"
		"\tsb $9, 0x9f($1)\n"
		"\tld $8, 0x88($18)\n"
		"\tori $9, $0, 0x42\n"
		"\tld $10, 0x70($18)\n"
		"\tori $11, $0, 0x7c\n"
		"\tpcpyld $8, $9, $8\n"
		"\tsd $11, 0x50($1)\n"
		"\tld $11, 0x78($18)\n"
		"\tsq $8, 0x20($1)\n"
		"\tpcpyld $10, $11, $10\n"
		"\tsq $10, 0x40($1)\n"
		"\tvmr32.xyzw $vf1, $vf1\n"
		"\tnop\n"
		"\tvmaddq.xyzw $vf13, $vf13, Q\n"
		"\tvmulq.zw $vf15, $vf15, Q\n"
		"\tvmulq.w $vf1, $vf0, Q\n"
		"\tvftoi4.xyzw $vf13, $vf13\n"
		"\tqmfc2.ni $8, $vf14\n"
		"\tqmfc2.ni $9, $vf13\n"
		"\tsd $8, 0xa0($1)\n"
		"\tppach $10, $9, $9\n"
		"\tpcpyud $9, $9, $0\n"
		"\tpsraw $9, $9, 4\n"
		"\tsw $10, 0xb0($1)\n"
		"\tsw $9, 0xb4($1)\n"
		"\tdsra32 $9, $9, 0\n"
		"\taddi $11, $0, 0xff\n"
		"\tpminw $9, $9, $11\n"
		"\tpmaxw $9, $9, $0\n"
		"\tsb $9, 0xb7($1)\n"
		"\tqmfc2.ni $9, $vf15\n"
		"\tsd $9, 0x88($1)\n"
		"\tpcpyud $9, $9, $9\n"
		"\tsd $9, 0xa0($1)\n"
		"\tpcpyud $31, $23, $0\n"
		"\tqmfc2.ni $8, $vf1\n"
		"\tpcpyud $17, $17, $0\n"
		"\tlq $9, 0x40($18)\n"
		"\tpextlw $10, $8, $9\n"
		"\tsd $10, 0x60($1)\n"
		"\tpcpyud $10, $10, $10\n"
		"\tsd $10, 0x78($1)\n"
		"\tpextuw $10, $8, $9\n"
		"\tsd $10, 0x90($1)\n"
		"\tpcpyud $10, $10, $10\n"
		"\tsd $10, 0xa8($1)\n"
		"\tpcpyud $18, $18, $0\n"
		"\tjr $31\n"
		"\tpcpyud $19, $19, $0\n"
		".L0044C488:\n"
		"\tbnez $17, .L0044C498\n"
		"\tlqc2 $vf29, 0x1b0($16)\n"
		"\tjal writeSetupBlock\n"
		"\tnop\n"
		".L0044C498:\n"
		"\tlq $11, 0x40($18)\n"
		"\tlui $24, (0x70001c40 >> 16)\n"
		"\tlq $8, 0x50($18)\n"
		"\tori $24, $24, (0x70001c40 & 0xffff)\n"
		"\tld $9, 0x60($18)\n"
		"\tpextlw $10, $0, $11\n"
		"\tsqc2 $vf14, 0x0($24)\n"
		"\tpextuw $11, $0, $11\n"
		"\tsqc2 $vf14, 0x60($24)\n"
		"\tpcpyld $12, $10, $8\n"
		"\tsq $12, 0x10($24)\n"
		"\taddi $25, $24, 0x120\n"
		"\tsq $12, 0x70($24)\n"
		"\tpcpyld $24, $25, $24\n"
		"\tsqc2 $vf15, 0x20($24)\n"
		"\tpcpyud $12, $8, $10\n"
		"\tsq $12, 0x30($24)\n"
		"\tvmul.xyzw $vf23, $vf14, $vf29\n"
		"\tsqc2 $vf16, 0x40($24)\n"
		"\tpcpyld $12, $11, $9\n"
		"\tjal ScisAndRender\n"
		"\tsq $12, 0x50($24)\n"
		"\tlq $11, 0x40($18)\n"
		"\tlq $8, 0x50($18)\n"
		"\tlq $9, 0x60($18)\n"
		"\tpextlw $10, $0, $11\n"
		"\tsqc2 $vf15, 0x0($24)\n"
		"\tpextuw $11, $0, $11\n"
		"\tsqc2 $vf15, 0x60($24)\n"
		"\tpcpyud $12, $8, $10\n"
		"\tsq $12, 0x10($24)\n"
		"\tsq $12, 0x70($24)\n"
		"\tsqc2 $vf16, 0x20($24)\n"
		"\tpcpyld $12, $11, $9\n"
		"\tsq $12, 0x30($24)\n"
		"\tvmul.xyzw $vf23, $vf15, $vf29\n"
		"\tsqc2 $vf17, 0x40($24)\n"
		"\tpcpyud $12, $9, $11\n"
		"\tjal ScisAndRender\n"
		"\tsq $12, 0x50($24)\n"
		"\tbeqz $17, .L0044C548\n"
		"\tpcpyud $16, $16, $0\n"
		"\tjal writeSetupBlock\n"
		"\tnop\n"
		".L0044C548:\n"
		"\tpcpyud $31, $23, $0\n"
		"\tpcpyud $17, $17, $0\n"
		"\tnop\n"
		"\tnop\n"
		"\tbnez $0, .L0044C548\n"
		"\tpcpyud $18, $18, $0\n"
		"\tjr $31\n"
		"\tpcpyud $19, $19, $0\n"
		".set at\n.set reorder\n" GAME_ASM_TAIL(FastDrawQuadReal) : : : "memory");
}

void writeSetupBlock(void) __asm__("writeSetupBlock");
GAME_SECTION(writeSetupBlock) void writeSetupBlock(void)
{
	__asm__ volatile(
		".set noreorder\n.set noat\n"
		"\tpexew $31, $31\n"
		"\tqmfc2.ni $0, $vf0\n"
		"\tjal writeGSHeader\n"
		"\taddi $4, $0, 0x5\n"
		"\tlui $8, (0x24000000 >> 16)\n"
		"\tld $10, 0x70($18)\n"
		"\tdsll32 $8, $8, 0\n"
		"\tld $11, 0x78($18)\n"
		"\tori $8, $8, 0x1\n"
		"\tori $9, $0, 0x68\n"
		"\tpcpyld $10, $11, $10\n"
		"\tld $12, 0x80($18)\n"
		"\tpcpyld $8, $9, $8\n"
		"\tsq $10, 0x10($1)\n"
		"\tsq $8, 0x0($1)\n"
		"\tori $11, $0, 0x14\n"
		"\tpcpyld $12, $11, $12\n"
		"\tld $10, 0x88($18)\n"
		"\tlui $8, (0x20000000 >> 16)\n"
		"\tori $9, $0, 0xee\n"
		"\tdsll32 $8, $8, 0\n"
		"\tori $11, $0, 0x42\n"
		"\tori $8, $8, 0x8001\n"
		"\tnop\n"
		"\tpcpyld $8, $9, $8\n"
		"\tsq $12, 0x30($1)\n"
		"\tpcpyld $10, $11, $10\n"
		"\tsq $8, 0x20($1)\n"
		"\tpexew $31, $31\n"
		"\tqmfc2.ni $0, $vf0\n"
		"\tjr $31\n"
		"\tsq $10, 0x40($1)\n"
		".set at\n.set reorder\n" GAME_ASM_TAIL(writeSetupBlock) : : : "memory");
}

void writeGSHeader(void) __asm__("writeGSHeader");
GAME_SECTION(writeGSHeader) void writeGSHeader(void)
{
	__asm__ volatile(
		".set noreorder\n.set noat\n"
		"\tsll $25, $4, 4\n"
		"\tnop\n"
		"\tlw $1, -0x3b5f($28)\n" /* vu1_bufPtr */
		"\tlui $8, (0x10000000 >> 16)\n"
		"\taddi $25, $25, 0x10\n"
		"\tor $8, $8, $4\n"
		"\tsq $0, 0x0($1)\n"
		"\tlui $9, (0x40000000 >> 16)\n"
		"\tsw $8, 0x0($1)\n"
		"\tor $8, $8, $9\n"
		"\tsw $8, 0xc($1)\n"
		"\tadd $10, $1, $25\n"
		"\taddi $1, $1, 0x10\n"
		"\tnop\n"
		"\tjr $31\n"
		"\tsw $10, -0x3b5f($28)\n" /* vu1_bufPtr */
		".set at\n.set reorder\n" GAME_ASM_TAIL(writeGSHeader) : : : "memory");
}

void ScisAndRender(void) __asm__("ScisAndRender");
GAME_SECTION(ScisAndRender) void ScisAndRender(void)
{
	__asm__ volatile(
		".set noreorder\n.set noat\n"
		"\taddi $25, $0, 0x5\n"
		"\tpexew $31, $31\n"
		"\taddi $15, $0, 0x3\n"
		"\tvaddw.xyz $vf24, $vf0, $vf0w\n"
		".L0044C638:\n"
		"\tor $14, $0, $0\n"
		"\tpexew $11, $24\n"
		".L0044C640:\n"
		"\tsll $12, $14, 5\n"
		"\taddi $13, $14, 0x1\n"
		"\tadd $12, $12, $24\n"
		"\tsll $13, $13, 5\n"
		"\tlqc2 $vf1, 0x0($12)\n"
		"\tadd $13, $13, $24\n"
		"\tlqc2 $vf3, 0x0($13)\n"
		"\tnop\n"
		"\tvclipw.xyz $vf1, $vf1w\n"
		"\tvclipw.xyz $vf3, $vf3w\n"
		"\tlqc2 $vf2, 0x10($12)\n"
		"\tsqc2 $vf1, 0x0($11)\n"
		"\tsqc2 $vf2, 0x10($11)\n"
		"\tvnop\n"
		"\tcfc2.ni $8, $vi18\n"
		"\tnop\n"
		"\tnop\n"
		"\tnop\n"
		"\tsrlv $8, $8, $25\n"
		"\tnop\n"
		"\tandi $9, $8, 0x40\n"
		"\tsll $10, $8, 6\n"
		"\tbeql $9, $0, .L0044C6A0\n"
		"\taddi $11, $11, 0x20\n"
		".L0044C6A0:\n"
		"\txor $8, $9, $10\n"
		"\taddi $14, $14, 0x1\n"
		"\tandi $8, $8, 0x40\n"
		"\tnop\n"
		"\tbeqz $8, .L0044C6D0\n"
		"\tdaddu $4, $11, $0\n"
		"\tdaddu $5, $12, $0\n"
		"\tdaddu $6, $13, $0\n"
		"\tjal FastIntersectVert\n"
		"\tdaddu $7, $25, $0\n"
		"\taddi $11, $11, 0x20\n"
		"\tnop\n"
		".L0044C6D0:\n"
		"\tbne $14, $15, .L0044C640\n"
		"\tnop\n"
		"\tpexew $24, $24\n"
		"\tqmfc2.ni $0, $vf0\n"
		"\tlq $8, 0x0($24)\n"
		"\tlq $9, 0x10($24)\n"
		"\tsq $8, 0x0($11)\n"
		"\tsq $9, 0x10($11)\n"
		"\tsub $15, $11, $24\n"
		"\tnop\n"
		"\tbeqz $15, .L0044CC14\n"
		"\tsrl $15, $15, 5\n"
		"\tbnez $25, .L0044C638\n"
		"\taddi $25, $25, -0x1\n"
		"\taddi $25, $15, -0x3\n"
		"\tnop\n"
		"\tblez $25, .L0044CB40\n"
		"\tnop\n"
		"\tlqc2 $vf9, 0x100($24)\n"
		"\tori $25, $0, 0x9\n"
		"\tlqc2 $vf8, 0xe0($24)\n"
		"\tsub $25, $25, $15\n"
		"\tlqc2 $vf7, 0xc0($24)\n"
		"\tsll $25, $25, 2\n"
		"\tlqc2 $vf6, 0xa0($24)\n"
		"\tlui $8, %%hi(D_0044C760)\n"
		"\taddiu $8, $8, %%lo(D_0044C760)\n"
		"\tlqc2 $vf5, 0x80($24)\n"
		"\tlqc2 $vf4, 0x60($24)\n"
		"\tadd $9, $8, $25\n"
		"\tlqc2 $vf3, 0x40($24)\n"
		"\tsll $14, $25, 1\n"
		"\tlqc2 $vf2, 0x20($24)\n"
		"\tlui $13, (0x70001ea0 >> 16)\n"
		"\tjr $9\n"
		"\tlqc2 $vf1, 0x0($24)\n"
		".globl D_0044C760\nD_0044C760:\n"
		"\tvmul.xyz $vf9, $vf9, $vf29\n"
		"\tvmul.xyz $vf8, $vf8, $vf29\n"
		"\tvmul.xyz $vf7, $vf7, $vf29\n"
		"\tvmul.xyz $vf6, $vf6, $vf29\n"
		"\tvmul.xyz $vf5, $vf5, $vf29\n"
		"\tori $13, $13, (0x70001ea0 & 0xffff)\n"
		"\tvmul.xyz $vf4, $vf4, $vf29\n"
		"\tlui $8, %%hi(D_0044C79C)\n"
		"\taddiu $8, $8, %%lo(D_0044C79C)\n"
		"\tvmul.xyz $vf3, $vf3, $vf29\n"
		"\tvmul.xyz $vf2, $vf2, $vf29\n"
		"\tadd $9, $8, $14\n"
		"\tjr $9\n"
		"\tvmul.xyz $vf1, $vf1, $vf29\n"
		"\tnop\n"
		".globl D_0044C79C\nD_0044C79C:\n"
		"\tsqc2 $vf9, 0x100($13)\n"
		"\tvsub.xyz $vf9, $vf9, $vf23\n"
		"\tsqc2 $vf8, 0xe0($13)\n"
		"\tvsub.xyz $vf8, $vf8, $vf23\n"
		"\tsqc2 $vf7, 0xc0($13)\n"
		"\tvsub.xyz $vf7, $vf7, $vf23\n"
		"\tsqc2 $vf6, 0xa0($13)\n"
		"\tvsub.xyz $vf6, $vf6, $vf23\n"
		"\tsqc2 $vf5, 0x80($13)\n"
		"\tvsub.xyz $vf5, $vf5, $vf23\n"
		"\tsqc2 $vf4, 0x60($13)\n"
		"\tsll $8, $15, 5\n"
		"\tsqc2 $vf3, 0x40($13)\n"
		"\tadd $8, $8, $13\n"
		"\tsqc2 $vf2, 0x20($13)\n"
		"\tnop\n"
		"\tsqc2 $vf1, 0x0($13)\n"
		"\tsqc2 $vf1, 0x0($8)\n"
		"\tvsub.xyz $vf4, $vf4, $vf23\n"
		"\tlui $8, %%hi(D_0044C804)\n"
		"\taddiu $8, $8, %%lo(D_0044C804)\n"
		"\tvsub.xyz $vf3, $vf3, $vf23\n"
		"\tadd $9, $8, $25\n"
		"\tvsub.xyz $vf2, $vf2, $vf23\n"
		"\tjr $9\n"
		"\tvsub.xyz $vf1, $vf1, $vf23\n"
		".globl D_0044C804\nD_0044C804:\n"
		"\tvmul.xyz $vf9, $vf9, $vf9\n"
		"\tvmul.xyz $vf8, $vf8, $vf8\n"
		"\tvmul.xyz $vf7, $vf7, $vf7\n"
		"\tvmul.xyz $vf6, $vf6, $vf6\n"
		"\tvmul.xyz $vf5, $vf5, $vf5\n"
		"\tsll $25, $25, 1\n"
		"\tvmul.xyz $vf4, $vf4, $vf4\n"
		"\tlui $8, %%hi(D_0044C83C)\n"
		"\taddiu $8, $8, %%lo(D_0044C83C)\n"
		"\tvmul.xyz $vf3, $vf3, $vf3\n"
		"\tvmul.xyz $vf2, $vf2, $vf2\n"
		"\tadd $9, $8, $25\n"
		"\tjr $9\n"
		"\tvmul.xyz $vf1, $vf1, $vf1\n"
		".globl D_0044C83C\nD_0044C83C:\n"
		"\tvaddax.y ACC, $vf9, $vf9x\n"
		"\tvmaddz.y $vf9, $vf24, $vf9z\n"
		"\tvaddax.y ACC, $vf8, $vf8x\n"
		"\tvmaddz.y $vf8, $vf24, $vf8z\n"
		"\tvaddax.y ACC, $vf7, $vf7x\n"
		"\tvmaddz.y $vf7, $vf24, $vf7z\n"
		"\tvaddax.y ACC, $vf6, $vf6x\n"
		"\tvmaddz.y $vf6, $vf24, $vf6z\n"
		"\tvaddax.y ACC, $vf5, $vf5x\n"
		"\tvmaddz.y $vf5, $vf24, $vf5z\n"
		"\tvaddax.y ACC, $vf4, $vf4x\n"
		"\tvmaddz.y $vf4, $vf24, $vf4z\n"
		"\tvaddax.y ACC, $vf3, $vf3x\n"
		"\tvmaddz.y $vf3, $vf24, $vf3z\n"
		"\tvaddax.y ACC, $vf2, $vf2x\n"
		"\tvmaddz.y $vf2, $vf24, $vf2z\n"
		"\tvaddax.y ACC, $vf1, $vf1x\n"
		"\tvmaddz.y $vf1, $vf24, $vf1z\n"
		"\tadd $9, $25, $25\n"
		"\tlui $8, %%hi(D_0044C8A4)\n"
		"\taddiu $8, $8, %%lo(D_0044C8A4)\n"
		"\tadd $25, $25, $9\n"
		"\tadd $8, $8, $25\n"
		"\tvmove.xyzw $vf10, $vf1\n"
		"\tjr $8\n"
		"\tdaddu $25, $0, $0\n"
		".globl D_0044C8A4\nD_0044C8A4:\n"
		"\tvsub.y $vf11, $vf9, $vf10\n"
		"\tqmfc2.ni $8, $vf11\n"
		"\tbgez $8, .L0044C8BC\n"
		"\tnop\n"
		"\tori $25, $0, 0x8\n"
		"\tvmove.xyzw $vf10, $vf9\n"
		".L0044C8BC:\n"
		"\tvsub.y $vf11, $vf8, $vf10\n"
		"\tqmfc2.ni $8, $vf11\n"
		"\tbgez $8, .L0044C8D4\n"
		"\tnop\n"
		"\tori $25, $0, 0x7\n"
		"\tvmove.xyzw $vf10, $vf8\n"
		".L0044C8D4:\n"
		"\tvsub.y $vf11, $vf7, $vf10\n"
		"\tqmfc2.ni $8, $vf11\n"
		"\tbgez $8, .L0044C8EC\n"
		"\tnop\n"
		"\tori $25, $0, 0x6\n"
		"\tvmove.xyzw $vf10, $vf7\n"
		".L0044C8EC:\n"
		"\tvsub.y $vf11, $vf6, $vf10\n"
		"\tqmfc2.ni $8, $vf11\n"
		"\tbgez $8, .L0044C904\n"
		"\tnop\n"
		"\tori $25, $0, 0x5\n"
		"\tvmove.xyzw $vf10, $vf6\n"
		".L0044C904:\n"
		"\tvsub.y $vf11, $vf5, $vf10\n"
		"\tqmfc2.ni $8, $vf11\n"
		"\tbgez $8, .L0044C91C\n"
		"\tnop\n"
		"\tori $25, $0, 0x4\n"
		"\tvmove.xyzw $vf10, $vf5\n"
		".L0044C91C:\n"
		"\tvsub.y $vf11, $vf4, $vf10\n"
		"\tqmfc2.ni $8, $vf11\n"
		"\tbgez $8, .L0044C934\n"
		"\tnop\n"
		"\tori $25, $0, 0x3\n"
		"\tvmove.xyzw $vf10, $vf4\n"
		".L0044C934:\n"
		"\tvsub.y $vf11, $vf3, $vf10\n"
		"\tqmfc2.ni $8, $vf11\n"
		"\tbgez $8, .L0044C94C\n"
		"\tnop\n"
		"\tori $25, $0, 0x2\n"
		"\tvmove.xyzw $vf10, $vf3\n"
		".L0044C94C:\n"
		"\tvsub.y $vf11, $vf2, $vf10\n"
		"\tqmfc2.ni $8, $vf11\n"
		"\tbgez $8, .L0044C964\n"
		"\tnop\n"
		"\tori $25, $0, 0x1\n"
		"\tvmove.xyzw $vf10, $vf2\n"
		".L0044C964:\n"
		"\tlui $4, (0x70001fe0 >> 16)\n"
		"\tori $4, $4, (0x70001fe0 & 0xffff)\n"
		"\tsll $5, $25, 5\n"
		"\tadd $5, $5, $13\n"
		"\taddi $6, $5, 0x20\n"
		"\taddi $7, $13, -0x20\n"
		"\tjal FastNearestPointOnLine3\n"
		"\tsqc2 $vf23, -0x20($13)\n"
		"\tbnez $25, .L0044C998\n"
		"\taddi $6, $6, -0x40\n"
		"\taddi $6, $15, -0x1\n"
		"\tsll $6, $6, 5\n"
		"\tadd $6, $6, $13\n"
		".L0044C998:\n"
		"\tlqc2 $vf21, 0x0($4)\n"
		"\taddi $4, $4, 0x10\n"
		"\tmov.s $f1, $f0\n"
		"\tvaddx.y $vf8, $vf0, $vf8x\n"
		"\tjal FastNearestPointOnLine3\n"
		"\tnop\n"
		"\tlqc2 $vf22, 0x0($4)\n"
		"\tvsub.xyz $vf21, $vf21, $vf23\n"
		"\tvmul.xyz $vf21, $vf21, $vf21\n"
		"\tvadday.x ACC, $vf21, $vf21y\n"
		"\tvmaddz.x $vf21, $vf24, $vf21z\n"
		"\tvsqrt Q, $vf21x\n"
		"\tvwaitq\n"
		"\tvaddq.y $vf21, $vf0, Q\n"
		"\tvsub.xyz $vf22, $vf22, $vf23\n"
		"\tvmul.xyz $vf22, $vf22, $vf22\n"
		"\tvadday.x ACC, $vf22, $vf22y\n"
		"\tvmaddz.x $vf22, $vf24, $vf22z\n"
		"\tvsqrt Q, $vf22x\n"
		"\tvsubx.xy $vf7, $vf8, $vf30x\n"
		"\tvsubw.xy $vf6, $vf8, $vf0w\n"
		"\tqmfc2.ni $9, $vf8\n"
		"\tqmfc2.ni $12, $vf7\n"
		"\tqmfc2.ni $11, $vf6\n"
		"\tvwaitq\n"
		"\tvsubq.y $vf22, $vf21, Q\n"
		"\tbgtz $12, .L0044CA20\n"
		"\tqmfc2.ni $13, $vf22\n"
		"\tdsll32 $8, $12, 0\n"
		"\tdaddu $6, $15, $0\n"
		"\tbgtz $8, .L0044CA20\n"
		"\tpexew $4, $24\n"
		"\tj func_0044CAF8\n"
		"\tdaddu $5, $25, $0\n"
		".L0044CA20:\n"
		"\tbgtz $13, .L0044CA40\n"
		"\taddi $5, $25, 0x1\n"
		"\tbltz $11, .L0044CA40\n"
		"\tpexew $4, $24\n"
		"\tbne $5, $15, func_0044CAF8\n"
		"\tdaddu $6, $15, $0\n"
		"\tj func_0044CAF8\n"
		"\tdaddu $5, $0, $0\n"
		".L0044CA40:\n"
		"\tbltz $13, .L0044CA68\n"
		"\tdsll32 $8, $11, 0\n"
		"\tbltz $8, .L0044CA68\n"
		"\tpexew $4, $24\n"
		"\tbnez $25, func_0044CAF8\n"
		"\taddi $5, $25, -0x1\n"
		"\tdaddu $6, $15, $0\n"
		"\tnop\n"
		"\tj func_0044CAF8\n"
		"\taddi $5, $15, -0x1\n"
		".L0044CA68:\n"
		"\tbgtz $13, .L0044CAA8\n"
		"\tpexew $4, $24\n"
		"\tblez $9, .L0044CAA8\n"
		"\tsll $5, $25, 5\n"
		"\tadd $5, $5, $24\n"
		"\tmov.s $f12, $f1\n"
		"\tjal FastGenerateVert\n"
		"\taddi $6, $5, 0x20\n"
		"\taddi $4, $4, 0x20\n"
		"\taddi $5, $25, 0x1\n"
		"\tbeql $5, $15, .L0044CA98\n"
		"\tdaddu $5, $0, $0\n"
		".L0044CA98:\n"
		"\tdaddu $6, $15, $0\n"
		"\taddi $15, $15, 0x1\n"
		"\tj func_0044CAF8\n"
		"\tnop\n"
		".L0044CAA8:\n"
		"\tbltz $13, .L0044CB40\n"
		"\tpexew $4, $24\n"
		"\tdsll32 $8, $9, 0\n"
		"\tnop\n"
		"\tblez $8, .L0044CB40\n"
		"\tsll $5, $25, 5\n"
		"\tmov.s $f12, $f0\n"
		"\tadd $5, $5, $24\n"
		"\tbnez $25, .L0044CAE0\n"
		"\taddi $6, $5, -0x20\n"
		"\taddi $6, $15, -0x1\n"
		"\tsll $6, $6, 5\n"
		"\tadd $6, $6, $24\n"
		"\tnop\n"
		".L0044CAE0:\n"
		"\tjal FastGenerateVert\n"
		"\taddi $15, $15, 0x1\n"
		"\taddi $6, $15, -0x1\n"
		"\taddi $4, $4, 0x20\n"
		"\tj func_0044CAF8\n"
		"\tdaddu $5, $25, $0\n"
		".globl func_0044CAF8\nfunc_0044CAF8:\n"
		"\tdaddu $25, $6, $0\n"
		"\tsll $9, $5, 5\n"
		"\tadd $9, $9, $24\n"
		"\tdaddu $10, $4, $0\n"
		".globl func_0044CB08\nfunc_0044CB08:\n"
		"\tlq $11, 0x0($9)\n"
		"\tlq $12, 0x10($9)\n"
		"\tsq $11, 0x0($10)\n"
		"\tsq $12, 0x10($10)\n"
		"\taddi $9, $9, 0x20\n"
		"\taddi $10, $10, 0x20\n"
		"\taddi $25, $25, -0x1\n"
		"\tnop\n"
		"\tbeql $25, $0, .L0044CB40\n"
		"\tpexew $24, $24\n"
		"\tbne $25, $5, func_0044CB08\n"
		"\tnop\n"
		"\tj func_0044CB08\n"
		"\tdaddu $9, $24, $0\n"
		".L0044CB40:\n"
		"\tadd $4, $15, $15\n"
		"\tadd $4, $4, $15\n"
		"\tsrl $4, $4, 1\n"
		"\tjal writeGSHeader\n"
		"\taddi $4, $4, 0x3\n"
		"\tlui $8, (0x44000000 >> 16)\n"
		"\tori $9, $0, 0x1\n"
		"\tsw $8, 0x4($1)\n"
		"\tori $10, $0, 0x4120\n"
		"\tsw $9, 0x0($1)\n"
		"\tori $8, $0, 0x7d\n"
		"\tsd $10, 0x8($1)\n"
		"\tori $9, $0, 0x412\n"
		"\tsd $8, 0x10($1)\n"
		"\tlui $10, (0x34000000 >> 16)\n"
		"\tsd $9, 0x38($1)\n"
		"\tori $8, $15, 0x8000\n"
		"\tsw $10, 0x34($1)\n"
		"\taddi $8, $8, -0x1\n"
		"\tsw $8, 0x30($1)\n"
		"\taddi $1, $1, 0x18\n"
		"\taddi $25, $0, 0x28\n"
		"\tdaddu $12, $24, $0\n"
		".L0044CB9C:\n"
		"\tlqc2 $vf1, 0x0($12)\n"
		"\tvmul.xyzw $vf1, $vf1, $vf27\n"
		"\tvdiv Q, $vf31x, $vf1w\n"
		"\tlqc2 $vf2, 0x10($12)\n"
		"\tvmulw.w $vf2, $vf0, $vf0w\n"
		"\taddi $12, $12, 0x20\n"
		"\tvwaitq\n"
		"\tvmulq.xyzw $vf1, $vf1, Q\n"
		"\tvmulq.xyw $vf2, $vf2, Q\n"
		"\tvadd.xyzw $vf1, $vf1, $vf28\n"
		"\tvftoi4.xyzw $vf1, $vf1\n"
		"\tqmfc2.ni $8, $vf2\n"
		"\tsd $8, 0x0($1)\n"
		"\tpcpyud $9, $8, $0\n"
		"\tsd $9, 0x8($1)\n"
		"\tqmfc2.ni $9, $vf1\n"
		"\tppach $10, $9, $9\n"
		"\tpcpyud $9, $9, $0\n"
		"\tpsraw $9, $9, 4\n"
		"\tsw $10, 0x10($1)\n"
		"\tsw $9, 0x14($1)\n"
		"\tdsra32 $9, $9, 0\n"
		"\taddi $11, $0, 0xff\n"
		"\tpminw $9, $9, $11\n"
		"\tpmaxw $9, $9, $0\n"
		"\tsb $9, 0x17($1)\n"
		"\tadd $1, $1, $25\n"
		"\taddi $15, $15, -0x1\n"
		"\tbnez $15, .L0044CB9C\n"
		"\taddi $25, $0, 0x18\n"
		".L0044CC14:\n"
		"\tpexew $31, $31\n"
		"\tqmfc2.ni $0, $vf0\n"
		".set at\n.set reorder" : : : "memory");
}

void FastDrawStrip(void) __asm__("FastDrawStrip");
GAME_SECTION(FastDrawStrip) void FastDrawStrip(void)
{
	__asm__ volatile(
		".set noreorder\n.set noat\n"
		"\tandi $8, $8, 0x1\n"
		"\tnop\n"
		"\tsll $8, $8, 1\n"
		"\taddiu $10, $28, -0x3b5f\n" /* vu1_bufPtr */
		"\taddiu $8, $8, 0xc\n"
		"\tlw $10, 0x0($10)\n"
		"\tlui $13, (0x70000000 >> 16)\n"
		"\tdaddu $1, $10, $0\n"
		"\tsll $15, $4, 16\n"
		"\tlui $11, %%hi(stripvif_head)\n"
		"\taddiu $11, $11, %%lo(stripvif_head)\n"
		"\taddiu $3, $0, 0x5\n"
		"\tnop\n"
		".L0044CC5C:\n"
		"\tlq $2, 0x0($11)\n"
		"\taddi $3, $3, -0x1\n"
		"\tsq $2, 0x0($1)\n"
		"\taddiu $11, $11, 0x10\n"
		"\tbnez $3, .L0044CC5C\n"
		"\taddiu $1, $1, 0x10\n"
		"\tlw $2, -0x40($1)\n"
		"\tor $2, $2, $4\n"
		"\tsw $2, -0x40($1)\n"
		"\tnop\n"
		"\taddiu $11, $28, -0x539f\n" /* stripvif_SThead */
		"\tlq $2, 0x0($11)\n"
		"\tnop\n"
		"\tsq $2, 0x0($1)\n"
		"\taddiu $1, $1, 0x10\n"
		"\tlw $2, -0x4($1)\n"
		"\tor $2, $2, $15\n"
		"\tsw $2, -0x4($1)\n"
		"\tnop\n"
		"\tdaddu $11, $7, $0\n"
		"\tdaddu $3, $4, $0\n"
		".L0044CCB0:\n"
		"\tld $2, 0x0($11)\n"
		"\taddi $3, $3, -0x1\n"
		"\tsd $2, 0x0($1)\n"
		"\taddiu $11, $11, 0x8\n"
		"\tbnez $3, .L0044CCB0\n"
		"\taddiu $1, $1, 0x8\n"
		".L0044CCC8:\n"
		"\tandi $3, $1, 0xf\n"
		"\tnop\n"
		"\tbeqz $3, .L0044CCE8\n"
		"\tnop\n"
		"\tsw $0, 0x0($1)\n"
		"\taddiu $1, $1, 0x4\n"
		"\tb .L0044CCC8\n"
		"\tnop\n"
		".L0044CCE8:\n"
		"\taddiu $11, $28, -0x537f\n" /* stripvif_RGBAhead */
		"\tlq $2, 0x0($11)\n"
		"\tsq $2, 0x0($1)\n"
		"\taddiu $1, $1, 0x10\n"
		"\tlw $2, -0x4($1)\n"
		"\tor $2, $2, $15\n"
		"\tsw $2, -0x4($1)\n"
		"\tnop\n"
		"\tdaddu $11, $6, $0\n"
		"\tdaddu $3, $4, $0\n"
		".L0044CD10:\n"
		"\tlw $2, 0x0($11)\n"
		"\taddi $3, $3, -0x1\n"
		"\tsw $2, 0x0($1)\n"
		"\taddiu $11, $11, 0x4\n"
		"\tbnez $3, .L0044CD10\n"
		"\taddiu $1, $1, 0x4\n"
		".L0044CD28:\n"
		"\tandi $3, $1, 0xf\n"
		"\tnop\n"
		"\tbeqz $3, .L0044CD48\n"
		"\tnop\n"
		"\tsw $0, 0x0($1)\n"
		"\taddiu $1, $1, 0x4\n"
		"\tb .L0044CD28\n"
		"\tnop\n"
		".L0044CD48:\n"
		"\tdaddu $25, $1, $0\n"
		"\tlui $11, %%hi(stripvif_XYZhead)\n"
		"\taddiu $11, $11, %%lo(stripvif_XYZhead)\n"
		"\tlq $2, 0x0($11)\n"
		"\tsq $2, 0x0($1)\n"
		"\taddiu $1, $1, 0x10\n"
		"\tlw $2, -0x4($1)\n"
		"\tor $2, $2, $15\n"
		"\tsw $2, -0x4($1)\n"
		"\tnop\n"
		"\tdaddu $11, $5, $0\n"
		"\tdaddu $3, $4, $0\n"
		".L0044CD78:\n"
		"\tlw $2, 0x0($11)\n"
		"\taddi $3, $3, -0x1\n"
		"\tsw $2, 0x0($1)\n"
		"\tlw $2, 0x4($11)\n"
		"\tsw $2, 0x4($1)\n"
		"\tlw $2, 0x8($11)\n"
		"\tsw $2, 0x8($1)\n"
		"\taddiu $11, $11, 0xc\n"
		"\tbnez $3, .L0044CD78\n"
		"\taddiu $1, $1, 0xc\n"
		".L0044CDA0:\n"
		"\tandi $3, $1, 0xf\n"
		"\tnop\n"
		"\tbeqz $3, .L0044CDC0\n"
		"\tnop\n"
		"\tsw $0, 0x0($1)\n"
		"\taddiu $1, $1, 0x4\n"
		"\tb .L0044CDA0\n"
		"\tnop\n"
		".L0044CDC0:\n"
		"\tlui $2, (0x15000000 >> 16)\n"
		"\tor $2, $2, $8\n"
		"\tsw $2, 0x0($1)\n"
		"\tlui $2, (0x11000000 >> 16)\n"
		"\tsw $2, 0x4($1)\n"
		"\tsd $0, 0x8($1)\n"
		"\taddiu $1, $1, 0x10\n"
		"\tsub $2, $1, $10\n"
		"\tsrl $2, $2, 4\n"
		"\taddi $2, $2, -0x1\n"
		"\tlw $3, 0x0($10)\n"
		"\tor $3, $3, $2\n"
		"\tsw $3, 0x0($10)\n"
		"\taddiu $2, $28, -0x3b5f\n" /* vu1_bufPtr */
		"\tdaddu $10, $1, $0\n"
		"\tsw $10, 0x0($2)\n"
		".set at\n.set reorder" : : : "memory");
}

void FasterDrawStrip(void) __asm__("FasterDrawStrip");
GAME_SECTION(FasterDrawStrip) void FasterDrawStrip(void)
{
	__asm__ volatile(
		".set noreorder\n.set noat\n"
		"\tpcpyld $31, $31, $0\n"
		"\tlw $10, -0x3b5f($28)\n" /* vu1_bufPtr */
		"\taddiu $13, $8, 0xd\n"
		"\tlui $25, (0x15000000 >> 16)\n"
		"\tdaddu $1, $10, $0\n"
		"\tsll $24, $9, 3\n"
		"\tlui $11, %%hi(stripvif_head)\n"
		"\taddiu $3, $0, 0x50\n"
		"\tjal FUN_0044cfa8\n"
		"\taddiu $11, $11, %%lo(stripvif_head)\n"
		"\tori $2, $24, 0x3036\n"
		"\tandi $13, $13, 0xe\n"
		"\tsh $2, -0x3a($1)\n"
		"\tsh $2, -0x26($1)\n"
		"\tlq $2, -0x539f($28)\n" /* stripvif_SThead */
		"\tdaddu $11, $7, $0\n"
		"\tsb $4, -0x40($1)\n"
		"\tsll $3, $4, 3\n"
		"\tsq $2, 0x0($1)\n"
		"\taddiu $1, $1, 0x10\n"
		"\tjal FUN_0044cec8\n"
		"\tsb $4, -0x2($1)\n"
		"\tlq $2, -0x537f($28)\n" /* stripvif_RGBAhead */
		"\tor $13, $25, $13\n"
		"\tdaddu $11, $6, $0\n"
		"\tsll $3, $4, 2\n"
		"\tsq $2, 0x0($1)\n"
		"\taddiu $1, $1, 0x10\n"
		"\tjal FUN_0044cec8\n"
		"\tsb $4, -0x2($1)\n"
		"\tlq $2, -0x533f($28)\n" /* stripvif_XYZWhead */
		"\tlui $25, (0x11000000 >> 16)\n"
		"\tdaddu $11, $5, $0\n"
		"\tsll $3, $4, 4\n"
		"\tsq $2, 0x0($1)\n"
		"\taddiu $1, $1, 0x10\n"
		"\tjal FUN_0044cfa8\n"
		"\tsb $4, -0x2($1)\n"
		"\tsw $13, 0x0($1)\n"
		"\tsub $2, $1, $10\n"
		"\tsw $25, 0x4($1)\n"
		"\tsrl $2, $2, 4\n"
		"\tsd $0, 0x8($1)\n"
		"\taddiu $1, $1, 0x10\n"
		"\tpcpyud $31, $31, $0\n"
		"\tsh $2, 0x0($10)\n"
		"\tjr $31\n"
		"\tsw $1, -0x3b5f($28)\n" /* vu1_bufPtr */
		".set at\n.set reorder\n" GAME_ASM_TAIL(FasterDrawStrip) : : : "memory");
}
