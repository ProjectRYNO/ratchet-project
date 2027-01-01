// GAME_EXTRA_FLAGS: -mvu0-use-vf0-vf6
#include "common.h"
#include "game_section.h"

#include "mobyutil.h"
#include "mobyfunc.h"
#include "mathfunc_inline.h"
#include "mathutil.h"
struct Hero;

typedef struct update9450 {
	/* 0x00 */ vec4 vel;
	/* 0x10 */ quat rotQuat;
	/* 0x20 */ vec4 groundNormal;
	/* 0x30 */ vec4 restCenter;
	/* 0x40 */ float stateParam;
	/* 0x44 */ float swarmAng;
	/* 0x48 */ float swarmElv;
	/* 0x4c */ int value;
	/* 0x50 */ Hero *pHero;
	/* 0x54 */ char reverse;
	/* 0x55 */ char framesAirborneColliding;
} update9450_t;

extern MathUtilities MU __asm__("D_222010");
extern "C" {
moby *CreateMoby(int, int);
int MB_SetOClass(moby *, int);
void MB_SetAmbientLights(moby *, int);
float MB_randRange(float, float);
float MB_randRot();
int MB_rand(int);
void MB_setState(moby *, int, int);
int CollLine_Fix(vec4 *, vec4 *, int, moby *, void *);
float GB_GetDistSquaredToClosestPlayer3D(vec4 &, Hero **);
void PostUpdateMoby(void *);
}

static inline s128 pieceSum3(s128 sq, s128 one)
{
	s128 len;
	int acc;
	VU0_OP("vadday.x ACC, %1, %1y" : "=l"(acc) : "j"(sq));
	VU0_OP("vmaddz.x %0, %1, %2z" : "=j"(len) : "j"(one), "j"(sq), "l"(acc));
	return len;
}

static inline s128 pieceProduct(s128 a, s128 b)
{
	s128 sq;
	VU0_OP("vmul.xyzw %0,%1,%2" : "=j"(sq) : "j"(a), "j"(b));
	return sq;
}

static inline s128 pieceOffset(const s128 *v, float length, s128 one)
{
	s128 n, source, len;
	/* Retail reserves two vector slots for resizing, as in pieceNormalize. */
	s128 saved[2];
	int q;
	s128 scale;
	int bits;
	source = *v;
	FLOAT_BITS_REG(bits, length);
	VU0_OP("qmtc2.ni %1,%0" : "=j"(scale) : "r"(bits));
	n = source;
	len = pieceSum3(pieceProduct(n, n), one);
	VU0_OP("vrsqrt Q, %1x, %2x" : "=h"(q) : "j"(scale), "j"(len));
	saved[0] = len;
	if (vecBitsFree(saved[0])) {
		VU0_OP("vwaitq" : : "h"(q));
		VU0_OP("vmulq.xyz %0,%0,Q" : "=j"(n), "=h"(q) : "0"(source), "1"(q));
	} else {
		VU0_OP("vsub.xyz %0,vf0,vf0" : "+j"(n));
	}
	return n;
}

static inline void pieceNormalize(s128 *unit)
{
	s128 saved[2], prod;
	prod = pieceProduct(*unit, *unit);
	s128 sum = pieceSum3(prod, vecOneFree());
	int q;
	int bits = vecBits(sum);
	VU0_OP("vrsqrt Q,vf0w,%1x" : "=h"(q) : "j"(sum));
	saved[0] = sum;
	if (bits) {
		VU0_ASM("vwaitq" : : "h"(q));
		register s128 *ptr __asm__("$7") = unit;
		s128 r;
		VU0_OP("lqc2 %0,0(%1)" : "=j"(r) : "r"(ptr), "m"(*ptr));
		VU0_OP("vmulq.xyz %0,%0,Q" : "+j"(r), "=h"(q) : "1"(q));
		*ptr = r;
	} else {
		*unit = saved[1] = vecZero3Free();
	}
}

static inline s128 pieceUnit(s128 v)
{
	s128 r;
	VU0_OP("qmtc2 %1,%0" : "=j"(r) : "r"(v));
	pieceNormalize(&r);
	return r;
}

extern "C" GAME_SECTION(M9450_SpawnMoby)
moby *M9450_SpawnMoby(int value, int oClass, vec4 pos)
{
	moby *pMoby = CreateMoby(9450, 0x80);
	if (pMoby) {
		vec4 quatAxis, pointBelowPos;
		MB_SetOClass(pMoby, oClass);
		float half = 0.5f;
		pMoby->updateDist = 0xff;
		pMoby->drawDist = 64;
		pMoby->drawn = 1;
		pMoby->modeBits = (pMoby->modeBits & ~5) | 0x100;
		pMoby->scale = pMoby->pClass->gScale * half;
		MB_SetAmbientLights(pMoby, 0x80181010);
		update9450_t *pVar = (update9450_t *)pMoby->pVar;
		pVar->value = value;
		float speed = MB_randRange(0.016666668f, 0.050000004f);
		float angleVel = MB_randRot();
		pVar->vel.v = MU.GetVectorCircle(speed, angleVel);
		float z = MB_randRange(0.050000004f, 0.083333336f);
		pVar->vel.v = vecSetZFree(pVar->vel.v, wordsFromFloat(z));
		pMoby->pos.v = vecAdd3Free(pos.v, pieceOffset(&pVar->vel.v, half, vecOneFree()));
		register float x __asm__("$f21") = MB_randRange(0.0f, 1.0f);
		register float y __asm__("$f20") = MB_randRange(0.0f, 1.0f);
		z = MB_randRange(0.0f, 1.0f);
		register s128 xy __asm__("$3");
		register s128 zw __asm__("$2");
		register float xb __asm__("$6") = x;
		register float yb __asm__("$2") = y;
		MMI_OP("pextlw %0, %2, %1" : "=r"(xy) : "r"(xb), "r"(yb));
		zw = wordsWidenLowFree(z);
		register s128 axis __asm__("$6");
		MMI_OP("pcpyld %0,%1,%2" : "=r"(axis) : "r"(zw), "r"(xy));
		quatAxis.v = pieceUnit(axis);
		vec4 *position = &pMoby->pos;
		float angle = MB_randRange(0.052359883f, 0.20943953f);
		register s128 arg __asm__("vf15") = vecFromFloatFree(angle * 0.5f);
		s128 raw;
		VU0_OP("vcallms %2\n\tqmfc2.i %0, %1" : "=r"(raw), "+j"(arg) : "i"(VU0_SIN_COS));
		register s128 pair __asm__("vf1") = raw;
		s128 rot = vecScale3Free(quatAxis.v, pair);
		s128 zero;
		VU0_OP("vsub.xyzw %0, vf0, vf0" : "=j"(zero));
		VU0_OP("vsuby.w %0, %1, %2y" : "+j"(rot) : "j"(zero), "j"(pair));
		pVar->rotQuat.q = rot;
		pVar->reverse = MB_rand(2);
		pVar->pHero = 0;
		vec4 *below = &pointBelowPos;
		below->v = pMoby->pos.v;
		below->v = vecAddZFree(below->v, WORDS_CONST_FLOAT_X(-20.0f));
		MB_setState(pMoby, 0, 0);
		if (!CollLine_Fix(position, below, 2, 0, 0)) {
			Hero *pHero = 0;
			GB_GetDistSquaredToClosestPlayer3D(*position, &pHero);
			if (pHero) {
				pVar->pHero = pHero;
				MB_setState(pMoby, 3, 1);
			}
		}
		PostUpdateMoby(pMoby);
	}
	return pMoby;
}

// D21: stranded delay-slot instructions and padding after a return. No incoming references.
JUNK_ASM(func_0042A210,
	"\tsw $3, 0x8($5)\n"
	"\tnop\n"
	"\tsqc2 $vf2, 0xE0($4)\n"
	"\tnop\n"
	"\tdaddu $2, $4, $0\n"
	"\tnop\n");
