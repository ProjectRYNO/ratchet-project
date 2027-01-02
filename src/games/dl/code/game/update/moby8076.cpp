// GAME_EXTRA_FLAGS: -mvu0-use-vf0-vf5
#include "common.h"
#include "game_section.h"
#include "game_vu0.h"
#include "mathfunc_inline.h"
#include "mobyutil.h"
#include "update/sphereDamage.h"

#include "fxPillar.h"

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


void MB_SpawnInit(moby *, moby *) __asm__("MB_SpawnInit");
void MB_randSphere(vec4 &, float, float) __asm__("MB_randSphere");
float MB_randRange(float, float) __asm__("MB_randRange");
void M8076_Init(moby *pMoby, sphereInit_t *pst, int numPillars) __asm__("M8076_Init");

GAME_SECTION(M8076_Init)
void M8076_Init(moby *pMoby, sphereInit_t *pst, int numPillars)
{
	update8076_t *pVar = (update8076_t *)pMoby->pVar;
	MB_SpawnInit(pMoby, 0);
	pMoby->pos = pst->pos;
	pVar->normal = pst->normal;
	pVar->numPillars = numPillars;
	pVar->numActive = numPillars;
	u8 count = pVar->numPillars;
	for (int i = 0; i < count; ++i) {
		update8076_t *part = (update8076_t *)((u8 *)pVar + i * sizeof(fxPillarInfo_t));
		part->pillars[0].isActive = 1;
		part->pillars[0].pillarPos = pMoby->pos;
		part->pillars[0].distTravelled = 0.0f;
		MB_randSphere(part->pillars[0].pillarVel, pst->pillarSpeed * 0.6f, pst->pillarSpeed);
		if (pillarDot(part->pillars[0].pillarVel.v, pVar->normal.v) < 0.0f) {
			register float reverse __asm__("$2") = -1.0f;
			s128 scale;
			VU0_OP("qmtc2.ni %1, %0" : "=j"(scale) : "r"(reverse));
			part->pillars[0].pillarVel.v = vecScale3Free(part->pillars[0].pillarVel.v, scale);
		}
		s128 value = pillarLength(part->pillars[0].pillarVel.v);
		/* The velocity length is stored directly from the low word of the VU transfer. */
		register float speed __asm__("$3");
		VU0_OP("qmfc2.ni %0, %1" : "=r"(speed) : "j"(value) : "memory");
		part->pillars[0].distPerFrame = speed;
		register int activeCount __asm__("$3") = pVar->numPillars;
		count = activeCount;
	}
	pVar->alphaBlendedSphereFreq = pst->alphaBlendedSphereFreq;
	pVar->alphaBlendedPillarFreq = pst->alphaBlendedPillarFreq;
	pVar->useScale = pst->scale;
	pVar->pillarFireColor = pst->pillarFireColor;
	pVar->gravity = pst->gravity;
	pVar->partTimerMax = pst->partTimerMax;
	pVar->partTimerMin = pst->partTimerMin;
	pVar->pillarLength = pVar->useScale * MB_randRange(6.0f, 8.0f);
	if (pst->pillarFireDensity == -1.0f)
		pVar->pillarFireDensity = pst->pillarSpeed * 1.6f;
	else
		pVar->pillarFireDensity = pst->pillarFireDensity;
	pMoby->collData = 0;
}

JUNK_ASM(func_004329D0,
	"\taddiu $29, $29, 0x10\n");

#include "partfunc.h"

moby *CreateMoby(int, int) __asm__("CreateMoby");
int MB_randRangeInt(int, int) __asm__("MB_randRangeInt");
int MB_rand(int) __asm__("MB_rand");
float MB_randRange2(float, float) __asm__("MB_randRange2");
void MB_AddVectorSphere(vec4 &, vec4, float, float, float) __asm__("MB_AddVectorSphere");
void MB_setState(moby *, int, int) __asm__("MB_setState");
void M8076_DamageSphere(moby *, sphereInit_t *) __asm__("M8076_DamageSphere");
PartInstance *SpawnPart_127(vec4 &, vec4 &, int, int, int, int, float, float, float, int) __asm__("SpawnPart_127");
PartInstance *SpawnPart_097(vec4 &, vec4 &, int, int, int, int, int, float, float, float, int) __asm__("SpawnPart_097");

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
		MB_AddVectorSphere(pos, start, distance, yaw, MB_randRange(-3.1415927f, 3.1415927f));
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
		MB_AddVectorSphere(pos, start, distance, yaw, MB_randRange(-3.1415927f, 3.1415927f));
		dir.v = vecSub3Free(pos.v, pMoby->pos.v);
		dir.v = burstVelocity(dir, pst->scale * MB_randRange(0.15f, 0.3f));
		int fade = (int)MB_randRange2(2.0f, 5.0f);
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
