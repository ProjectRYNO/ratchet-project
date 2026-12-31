#ifndef UPDATE_ROCKET_H
#define UPDATE_ROCKET_H

#include "../mobyutil.h"
#include "../mathfunc_inline.h"
#include "../guber/Hero.h"
#include "../FXUtil.h"

typedef struct update9923 { // 0x320
	/* 0x000 */ vec4 vTarget;
	/* 0x010 */ vec4 vTargetDir;
	/* 0x020 */ vec4 vLaserPos;
	/* 0x030 */ vec3 lastTargetPos;
	/* 0x03c */ char cHitTarget;
	/* 0x03d */ char cFadeTimer;
	/* 0x03e */ char cLaserTimer;
	/* 0x03f */ char cDelayTimer;
	/* 0x040 */ moby *pTarget;
	/* 0x044 */ float targetModZ;
	/* 0x048 */ float curSpeed;
	/* 0x04c */ float yRot;
	/* 0x050 */ float rotSp;
	/* 0x054 */ s16 sLifeTimer;
	/* 0x056 */ char useAutoTracking;
	/* 0x057 */ char exhaustNodeCnt;
	/* 0x058 */ float curRot;
	/* 0x05c */ int globalsIdx;
	/* 0x060 */ vec4 fwd;
	/* 0x070 */ vec4 lastCollNorm;
	/* 0x080 */ vec4 ofs;
	/* 0x090 */ int externVelOrientIndex;
	/* 0x094 */ int shotUID;
	/* 0x098 */ Hero *pUser;
	/* 0x09c */ float scale;
	/* 0x0a0 */ float target_strength;
	/* 0x0a4 */ int rocketIndex;
	/* 0x0a8 */ int firingPlayerClientIndex;
	/* 0x0ac */ char remoteState;
	/* 0x0ad */ char iAmTheTarget;
	/* 0x0ae */ char iAlreadyPassedTarget;
	/* 0x0af */ char pointBlank;
	/* 0x0b0 */ FXU_ContrailDataPoint_t trailPoints[32];
	/* 0x2b0 */ FXU_ContrailInstance_t trail;
	/* 0x300 */ u8 cTrailFadeFrames[32];
} update9923_t;

static inline s128 rocketSum(s128 sq)
{
	s32 acc;
	VU0_OP("vadday.x ACC, %1, %1y" : "=l"(acc) : "j"(sq));
	s128 len;
	VU0_OP("vmaddz.x %0, %1, %2z" : "=j"(len) : "j"(vecOneFree()), "j"(sq), "l"(acc));
	return len;
}

static inline s128 rocketNormalize(s128 v)
{
	s128 saved[2];
	s128 *p = &v;
	s128 sq = vecProductFree(v, v);
	s128 len = rocketSum(sq);

	int q;
	saved[0] = len;
	VU0_OP("vrsqrt Q, vf0w, %1x" : "=h"(q) : "j"(len));
	if (vecBitsFree(len)) {
		VU0_ASM("vwaitq" : : "h"(q));
		s128 r = *p;
		VU0_OP("vmulq.xyz %0, %0, Q" : "+j"(r), "+h"(q));
		*p = r;
	} else {
		v = saved[1] = vecZero3Free();
	}
	return v;
}

#endif
