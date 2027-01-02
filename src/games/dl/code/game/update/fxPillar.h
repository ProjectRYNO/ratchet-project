#ifndef GAME_UPDATE_FX_PILLAR_H
#define GAME_UPDATE_FX_PILLAR_H

#include "mathfunc_inline.h"

typedef struct fxPillarInfo { // 0x30
	/* 0x00 */ char isActive;
	/* 0x01 */ char cpad[3];
	/* 0x04 */ float fpad[1];
	/* 0x08 */ float distTravelled;
	/* 0x0c */ float distPerFrame;
	/* 0x10 */ vec4 pillarPos;
	/* 0x20 */ vec4 pillarVel;
} fxPillarInfo_t;

static inline float pillarDot(s128 v, s128 normal)
{
	s128 saved[1];
	s128 sum = vecSum3SelfFree(vecProductFree(v, normal), vecOneFree());
	saved[0] = sum;
	return vecXFloatVu(saved[0]);
}

static inline s128 pillarLength(s128 v)
{
	s128 saved[2];
	s128 sum = vecSum3SelfFree(vecSquareFree(v), vecOneFree());
	qSqrt(sum);
	saved[0] = sum;
	qWait();
	VU0_OP("vaddq.x %0, vf0, Q" : "+j"(sum));
	saved[1] = sum;
	return saved[1];
}

static inline s128 burstVelocity(const vec4 &dir, float speed)
{
	s128 saved[2];
	s128 r = dir.v;
	s128 scale = vecFromBitsFree(floatBits(speed));
	s128 out = r;
	s128 sq = vecProductFree(out, out);
	s32 acc;
	VU0_OP("vadday.x ACC, %1, %1y" : "=l"(acc) : "j"(sq));
	s128 sum;
	VU0_OP("vmaddz.x %0, %1, %2z" : "=j"(sum) : "j"(vecOneFree()), "j"(sq), "l"(acc));
	int q;
	VU0_OP("vrsqrt Q, %1x, %2x" : "=h"(q) : "j"(scale), "j"(sum));
	saved[0] = sum;
	if (vecBitsFree(sum)) {
		VU0_ASM("vwaitq" : : "h"(q));
		VU0_OP("vmulq.xyz %0, %0, Q" : "=j"(out), "=h"(q) : "0"(r));
	} else {
		VU0_OP("vsub.xyz %0, vf0, vf0" : "+j"(out));
	}
	return out;
}

#endif
