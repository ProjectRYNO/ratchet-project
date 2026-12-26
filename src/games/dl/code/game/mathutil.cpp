#include "common.h"
#include "game_section.h"
#include "game_vu0.h"
#include "mathfunc_inline.h"
#include "mathutil.h"


float FastArcSin(float) __asm__("FastArcSin");
float Lerp___dupe2(float, float, float) __asm__("Lerp___dupe2");

/* x = a.xyz . b.xyz. */
static inline s128 slDot3(s128 a, s128 b, s128 one)
{
	s128 t;
	VU0_OP("vmul.xyzw %0, %1, %2\n\tvadday.x ACC, %0, %0y\n\tvmaddz.x %0, %3, %0z" : "=&j"(t) : "j"(a), "j"(b), "j"(one));
	return t;
}

/* sqrt(v.x) as a float. */
static inline float slSqrt(s128 v)
{
	qSqrt(v);
	return vecXFloat(vecToGprFree(qWaitRead()));
}

/* v.xyz scaled to length len, or zeroed when v has no length. */
static inline s128 slScaleTo(s128 v, float len, s128 one)
{
	s128 sq = slDot3(v, v, one);
	qRsqrt(vecFromBits(floatBits(len)), sq);
	if (vecBits(sq)) {
		qWait();
		v = qScale3Free(v);
	} else {
		VU0_OP("vsub.xyz %0, vf0, vf0" : "+j"(v));
	}
	return v;
}

/* Rotates vFrom toward vTo by fInterp of the angle between them (at least fLimit when fLimit > 0); bClamp lerps the length. */
/* Not byte-exact yet: 211 instruction words differ from retail (register allocation/scheduling only). */
GAME_SECTION(VecSlerp) s128 MathUtilities::VecSlerp(vec4 vFrom, vec4 vTo, float fInterp, float fLimit, bool bNormalized, bool bClamp)
{
	s128 from = vFrom.v;
	s128 to = vTo.v;
	s128 one = vecOneFree();
	s128 perp;
	s128 sq;
	s128 sc;
	s128 q;
	s128 t;
	s128 res;
	float fDot;
	float fFromLen;
	float fToLen;
	float fAngle;
	float fRot;

	VU0_OP("vopmula.xyz ACC, %1, %2\n\tvopmsub.xyz %0, %2, %1" : "=j"(perp) : "j"(from), "j"(to));
	sq = slDot3(perp, perp, one);
	qInvSqrt(sq);
	if (vecBits(sq)) {
		qWait();
		perp = qScale3Free(perp);
	} else {
		VU0_OP("vsub.xyz %0, vf0, vf0" : "+j"(perp));
	}
	fDot = vecXFloat(vecToGprFree(slDot3(from, to, one)));
	if (!bNormalized) {
		float fDiv;
		fFromLen = slSqrt(slDot3(from, from, one));
		fToLen = slSqrt(slDot3(to, to, one));
		fDiv = fFromLen * fToLen;
		if (fDiv == 0.0f)
			return to;
		fDot = fDot / fDiv;
	} else {
		fFromLen = 1.0f;
		fToLen = 1.0f;
	}
	fAngle = 1.5707964f - FastArcSin(fDot);
	if (fLimit > 0.0f) {
		if (fAngle < fLimit) {
			if (bClamp || bNormalized)
				return to;
			return slScaleTo(to, fFromLen, one);
		}
		fRot = fAngle * fInterp;
		if (fRot < fLimit) {
			fInterp = fLimit / fAngle;
			fRot = fLimit;
		}
	} else {
		fRot = fAngle * fInterp;
	}
	sc = vecSinCos(vecFromBits(floatBits(fRot * 0.5f)));
	q = perp;
	VU0_OP("vmulx.xyz %0, %0, %1x\n\tvmuly.w %0, vf0, %1y" : "+j"(q) : "j"(sc));
	VU0_OP("vmulx.xyzw %0, %0, %1x" : "+j"(q) : "j"(vecFromBitsFree(0x3fb504f3)));
	VU0_OP("vopmula.xyz ACC, %1, %2\n\tvmaddaw.xyz ACC, %2, %1w\n\tvopmsub.xyz %0, %2, %1" : "=&j"(t) : "j"(q), "j"(from));
	res = from;
	VU0_OP("vopmula.xyz ACC, %1, %2\n\tvmaddaw.xyz ACC, %0, vf0w\n\tvopmsub.xyz %0, %2, %1" : "+j"(res) : "j"(q), "j"(t));
	if (!bClamp || bNormalized)
		return res;
	return slScaleTo(res, Lerp___dupe2(fFromLen, fToLen, fInterp), one);
}

JUNK_ASM(func_004FE840,
	"\taddiu $29, $29, 0x80\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n");

static inline s128 vec4SetT(float x, float y, float z, int w)
{
	s128 _xy;
	s128 _zw;
	int _tmp1 = *(int *)&x;
	int _tmp2 = *(int *)&y;
	int _tmp3 = *(int *)&z;
	int _tmp4 = w;
	_xy = wordsMergeLowNew(_tmp2, _tmp1);
	_zw = wordsMergeLowNew(_tmp4, _tmp3);
	return wordsJoinLow(_zw, _xy);
}
/* Not byte-exact yet: 25 instruction words differ from retail (register allocation/scheduling only). */
GAME_SECTION(GetVectorSphere) s128 MathUtilities::GetVectorSphere(float rad, float ang, float elv)
{
	float sincos[2];
	float z, r;
	register s128 be __asm__("$5");
	register s128 ba __asm__("$4");
	register s128 sce __asm__("$5");
	register s128 sca __asm__("$4");
	FLOAT_BITS_REG(be, elv);
	FLOAT_BITS_REG(ba, ang);
	{
		register s128 arg __asm__("vf15") = be;
		VU0_OP("vcallms %2\n\tqmfc2.i %0, %1" : "=r"(sce), "+j"(arg) : "i"(VU0_SIN_COS));
	}
	sincos[0] = vecLowFloat(sce);
	sincos[1] = vecLowFloat(wordsYzxFree(sce));
	z = sincos[0] * rad;
	r = sincos[1];
	{
		register s128 arg __asm__("vf15") = ba;
		VU0_OP("vcallms %2\n\tqmfc2.i %0, %1" : "=r"(sca), "+j"(arg) : "i"(VU0_SIN_COS));
	}
	sincos[0] = vecLowFloat(sca);
	sincos[1] = vecLowFloat(wordsYzxFree(sca));
	return vec4SetT(sincos[1] * rad * r, sincos[0] * rad * r, z, 0);
}

GAME_SECTION(GetVectorCircle) s128 MathUtilities::GetVectorCircle(float rad, float ang)
{
	register s128 a __asm__("vf15");
	s128 sc;
	register s128 zw __asm__("$3");
	s128 xy;
	float sincos[2];
	{
		register s128 bits __asm__("$4"); FLOAT_BITS_REG(bits, ang);
		a = bits;
	}
	MMI_OP("addiu $4, $0, 0\n\taddiu $2, $0, 0\n\tpextlw %0, $4, $2" : "=r"(zw) : : "$2", "$4");
	sc = vecSinCos(a);
	{
		s128 ry;
		register float sn __asm__("$f1");
		register float cs __asm__("$f2");
		float x;
		float y;
		sn = vecLowFloat(sc);
		ry = wordsYzx(sc);
		cs = vecLowFloat(ry);
		y = rad * sn;
		x = rad * cs;
		sincos[0] = sn;
		sincos[1] = cs;
		{
			register int by __asm__("$6") = floatBits(y);
			register int bx __asm__("$7") = floatBits(x);
			VU0_ASM("pextlw %0, %1, %2" : "=r"(xy) : "r"(by), "r"(bx));
		}
	}
	{
		s128 v;
		v = wordsJoinLowFree(zw, xy);
		return v;
	}
}

JUNK_ASM(func_004FE930,
	"\taddiu $29, $29, 0x50\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x30\n"
	"\tnop\n"
	"\tsub.s $f0, $f1, $f0\n"
	"\tnop\n");

GAME_SECTION(WrapValue) int MathUtilities::WrapValue(int value, int low, int high)
{
	int range = high - low + 1;
	while (value < low) value += range;
	while (value > high) value -= range;
	return value;
}
