#ifndef UPDATE_SPHERE_DAMAGE_H
#define UPDATE_SPHERE_DAMAGE_H

#include "common.h"
#include "game_section.h"
#include "game_vu0.h"
#include "mathfunc_inline.h"
#include "collDamIn.h"

/* Identical initStruct8076 and initStruct9532 layouts in the prototype. */
typedef struct sphereInit { // 0x80
	/* 0x00 */ vec4 pos;
	/* 0x10 */ vec4 pillarDir;
	/* 0x20 */ vec4 normal;
	/* 0x30 */ float gravity;
	/* 0x34 */ float pillarSpeed;
	/* 0x38 */ float scale;
	/* 0x3c */ s16 sphereFireMax;
	/* 0x3e */ s16 sphereFireMin;
	/* 0x40 */ s16 partTimerMax;
	/* 0x42 */ s16 partTimerMin;
	/* 0x44 */ s16 sphereChunkMax;
	/* 0x46 */ s16 sphereChunkMin;
	/* 0x48 */ s16 sphereChunkTimerMax;
	/* 0x4a */ s16 sphereChunkTimerMin;
	/* 0x4c */ float sphereChunkScalar;
	/* 0x50 */ float sphereRadius;
	/* 0x54 */ float damageHp;
	/* 0x58 */ float damageRadius;
	/* 0x5c */ int damageFlags;
	/* 0x60 */ int sphereFireColor;
	/* 0x64 */ int sphereChunkColor;
	/* 0x68 */ int pillarFireColor;
	/* 0x6c */ s16 alphaBlendedSphereFreq;
	/* 0x6e */ s16 alphaBlendedPillarFreq;
	/* 0x70 */ s16 pillarSpawnWait;
	/* 0x74 */ float pillarFireDensity;
} sphereInit_t;

extern vec4 ZeroVec __asm__("ZeroVec") __attribute__((section(".sbss")));
int CollMobysSphere_Fix(vec4 &pos, float radius, int collFlags, moby *ignore, collDamIn_t *damage) __asm__("CollMobysSphere_Fix");

static inline s128 sphereSum(s128 sq)
{
	s32 acc;
	VU0_OP("vadday.x ACC, %1, %1y" : "=l"(acc) : "j"(sq));
	s128 len;
	VU0_OP("vmaddz.x %0, %1, %2z" : "=j"(len) : "j"(vecOneFree()), "j"(sq), "l"(acc));
	return len;
}

static inline s128 sphereNormalize(s128 v)
{
	s128 saved[2];
	s128 *p = &v;
	s128 sq = vecProductFree(v, v);
	s128 len = sphereSum(sq);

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

static inline s128 sphereMomentum(s128 momentum)
{
	s32 wsrc;
	u64 zw;
	MMI_OP("li %0, %2\n\tdsll32 %1, %0, 0" : "=r"(wsrc), "=r"(zw) : "i"(0x45afdf66));
	s128 w;
	MMI_OP("pcpyld %0,%1,$0" : "=r"(w) : "r"(zw));
	return vecCopyWFree(momentum, w);
}

static inline void applySphereDamage(moby *pMoby, sphereInit_t *pst)
{
	collDamIn_t hit;
	hit.pMoby = pMoby;
	hit.momentum.v = ZeroVec.v;
	hit.damageFlags = pst->damageFlags;
	hit.damageHp = pst->damageHp;
	hit.flags = 1;
	hit.momentum.v = sphereNormalize(hit.momentum.v);
	hit.momentum.v = sphereMomentum(hit.momentum.v);
	hit.damageClass = 3;
	hit.damageStrength = 2;
	hit.damageIndex = pMoby->oClass;
	CollMobysSphere_Fix(pMoby->pos, pst->damageRadius, 0, 0, &hit);
}

#endif
