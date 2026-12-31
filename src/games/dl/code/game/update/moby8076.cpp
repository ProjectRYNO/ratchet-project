// GAME_EXTRA_FLAGS: -mvu0-use-vf0-vf5
#include "common.h"
#include "game_section.h"
#include "game_vu0.h"
#include "mathfunc_inline.h"
#include "mobyutil.h"
#include "update/sphereDamage.h"

typedef struct fxPillarInfo { // 0x30
	/* 0x00 */ char isActive;
	/* 0x01 */ char cpad[3];
	/* 0x04 */ float fpad[1];
	/* 0x08 */ float distTravelled;
	/* 0x0c */ float distPerFrame;
	/* 0x10 */ vec4 pillarPos;
	/* 0x20 */ vec4 pillarVel;
} fxPillarInfo_t;

typedef struct update8076 { // 0x70
	/* 0x00 */ vec4 normal;
	/* 0x10 */ s16 partTimerMin;
	/* 0x12 */ s16 partTimerMax;
	/* 0x14 */ float gravity;
	/* 0x18 */ u8 numPillars;
	/* 0x19 */ u8 numActive;
	/* 0x1a */ char cpad[2];
	/* 0x1c */ int pillarFireColor;
	/* 0x20 */ float useScale;
	/* 0x24 */ s16 alphaBlendedSphereFreq;
	/* 0x26 */ s16 alphaBlendedPillarFreq;
	/* 0x28 */ float pillarLength;
	/* 0x2c */ float pillarSaveParticle;
	/* 0x30 */ float pillarFireDensity;
	/* 0x34 */ float fpad[3];
	/* 0x40 */ fxPillarInfo_t pillars[1];
} update8076_t;


void MB_SpawnInit(moby *, int) __asm__("MB_SpawnInit");
void MB_randSphere(vec4 *, float, float) __asm__("MB_randSphere");
float MB_randRange(float, float) __asm__("MB_randRange");
void M8076_Init(moby *pMoby, sphereInit_t *pst, int numPillars) __asm__("M8076_Init");

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/update/moby8076", M8076_Init);

JUNK_ASM(func_004329D0,
	"\taddiu $29, $29, 0x10\n");

#include "partfunc.h"

moby *CreateMoby(int, int) __asm__("CreateMoby");
int MB_randRangeInt(int, int) __asm__("MB_randRangeInt");
int MB_rand(int) __asm__("MB_rand");
float MB_randRange2(float, float) __asm__("MB_randRange2");
void MB_AddVectorSphere(vec4 &, s128, float, float, float) __asm__("MB_AddVectorSphere");
void MB_setState(moby *, int, int) __asm__("MB_setState");
void M8076_DamageSphere(moby *, sphereInit_t *) __asm__("M8076_DamageSphere");
PartInstance *SpawnPart_127(vec4 &, vec4 &, int, int, int, int, float, float, float, int) __asm__("SpawnPart_127");
PartInstance *SpawnPart_097(vec4 &, vec4 &, int, int, int, int, int, float, float, float, int) __asm__("SpawnPart_097");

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

moby *SpawnMoby_8076(sphereInit_t *pst, int numPillars) __asm__("SpawnMoby_8076");
GAME_SECTION(SpawnMoby_8076)
moby *SpawnMoby_8076(sphereInit_t *pst, int numPillars)
{
	vec4 pos, dir;
	PartInstance *part;
	if (numPillars <= 0)
		return 0;
	moby *pMoby = CreateMoby(8076, 0x40 + numPillars * sizeof(fxPillarInfo_t));
	if (!pst || !pMoby)
		return 0;
	M8076_Init(pMoby, pst, numPillars);
	int count = MB_randRangeInt(pst->sphereFireMin, pst->sphereFireMax);
	float speed = pst->scale * MB_randRange(0.0f, 0.015f);
	for (int i = 0; i < count; ++i) {
		int frames = MB_randRangeInt(pst->partTimerMin, pst->partTimerMax);
		float size = pst->scale * MB_randRange(0.9f, 1.5f);
		float distance = pst->scale * pst->sphereRadius;
		vec4 start = pMoby->pos;
		pos = start;
		float endSize = size + size;
		float yaw = MB_randRange(-3.1415927f, 3.1415927f);
		MB_AddVectorSphere(pos, start.v, distance, yaw, MB_randRange(-3.1415927f, 3.1415927f));
		dir.v = vecSub3Free(pos.v, pMoby->pos.v);
		dir.v = burstVelocity(dir, speed);
		part = SpawnPart_127(pos, dir, frames, MB_randRangeInt(-1, 1), pst->sphereFireColor,
			0, size * 210000.0f, endSize * 210000.0f, 0.0f, 0);
		if (part) {
			part->draw_dist = 0xf2;
			part->tex = PartClassTexs[97][3];
			if (pst->alphaBlendedSphereFreq > 0 && !MB_rand(pst->alphaBlendedSphereFreq))
				part->gs_alpha = 0x44;
		}
	}

	count = MB_randRangeInt(pst->sphereChunkMin, pst->sphereChunkMax);
	for (int j = 0; j < count; ++j) {
		vec4 start = pMoby->pos;
		pos = start;
		float distance = pst->scale * pst->sphereRadius;
		float yaw = MB_randRange(-3.1415927f, 3.1415927f);
		MB_AddVectorSphere(pos, start.v, distance, yaw, MB_randRange(-3.1415927f, 3.1415927f));
		dir.v = vecSub3Free(pos.v, pMoby->pos.v);
		dir.v = burstVelocity(dir, pst->scale * MB_randRange(0.15f, 0.3f));
		int fade = MB_randRange2(2.0f, 5.0f);
		int frames = MB_randRangeInt(pst->sphereChunkTimerMin, pst->sphereChunkTimerMin);
		part = SpawnPart_097(pos, dir, frames, pst->sphereChunkColor, fade, 0x7f, 0x7f,
			pst->scale * (MB_randRange(pst->sphereChunkScalar * 0.5f, pst->sphereChunkScalar) * 210000.0f), 0.0f, 0.0f, 1);
		if (part)
			part->draw_dist = 0xf2;
	}
	if (pst->damageHp > 0.0f)
		M8076_DamageSphere(pMoby, pst);
	if (pst->pillarSpawnWait <= 0) {
		MB_setState(pMoby, 2, -1);
	} else {
		MB_setState(pMoby, 1, -1);
		pMoby->stateTimer = pst->pillarSpawnWait;
	}
	return pMoby;
}
