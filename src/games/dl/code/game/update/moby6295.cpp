#include "common.h"
#include "game_section.h"
#include "mobyutil.h"
#include "mobyfunc.h"

typedef struct update6295 {
	/* 0x00 */ float damage;
	/* 0x04 */ moby *pTarget;
	/* 0x08 */ short timeLeft;
	/* 0x0a */ short weaponSource;
	/* 0x0c */ int soundTimer;
	/* 0x10 */ vec4 vel;
} update6295_t;

extern int worldUpdateTime __asm__("worldUpdateTime");
int M6295_TotalActiveCount __asm__("M6295_TotalActiveCount") GAME_GP_DATA = 0;
int M6295_LastSpawnFrame __asm__("M6295_LastSpawnFrame") GAME_GP_DATA = 0;

extern "C" moby *CreateMoby(int, int);

template<int depth> static inline moby *volleyOwner(moby *m)
{
	return m->pParent ? volleyOwner<depth - 1>(m->pParent) : m;
}

template<> inline moby *volleyOwner<0>(moby *m)
{
	return m;
}

extern "C" GAME_SECTION(SpawnMoby_6295) moby *SpawnMoby_6295(moby *pParent, vec4 vel, float damage, int damageFlags, int lifetime, moby *pTarget, int weaponSource)
{
	int previous = M6295_LastSpawnFrame;
	if (worldUpdateTime < previous)
		M6295_TotalActiveCount = 0;
	moby *pMoby = CreateMoby(6295, sizeof(update6295_t));
	if (pMoby) {
		float scale = pMoby->pClass->gScale * 0.5f;
		pMoby->collData = 0;
		pMoby->updateDist = pMoby->drawDist = 0xff;
		update6295_t *pVar = (update6295_t *)pMoby->pVar;
		pMoby->scale = scale;
		// Addressed stores keep SN GCC from hoisting the global counter reads.
		*&(pMoby->pParent) = volleyOwner<8>(pParent);
		pMoby->state = 0;
		pMoby->pos = pParent->pos;
		*&(pVar->pTarget) = pTarget;
		*&(pVar->vel.v) = vel.v;
		*&(pVar->damage) = damage;
		*&(pVar->timeLeft) = lifetime;
		*&(pVar->weaponSource) = weaponSource;
		pVar->soundTimer = 0;
		int count = M6295_TotalActiveCount;
		int time = worldUpdateTime;
		int next = count + 1;
		M6295_LastSpawnFrame = time;
		M6295_TotalActiveCount = next;
	}
	return pMoby;
}

#include "mathutil.h"
#include "mathfunc_inline.h"

extern MathUtilities MU __asm__("D_222010");
extern moby *CollMobyList[] __asm__("CollMobyList");
extern "C" {
void *memset(void *, int, unsigned int);
int CollMobysSphere_Fix(vec4 &, float, int, moby *, void *);
TargetVars *MB_getTargetVars(moby *);
float MB_randRange(float, float);
float MB_randRot();
float FastArcTan(float, float);
int MB_randRangeInt(int, int);
}

extern "C" GAME_SECTION(SpawnMoby_6295s) void SpawnMoby_6295s(moby *pParent, int count, vec4 rootVel, float randSpeed, float damage, int damageFlags, int lifeTimeMin, int lifeTimeMax, int weaponSource)
{
	moby *pTargets[8];
	int shotArgs[2];
	shotArgs[0] = damageFlags;
	shotArgs[1] = lifeTimeMin;
	if (M6295_TotalActiveCount > 20)
		count = 0;
	else if (M6295_TotalActiveCount > 10) {
		if (count > 4)
			count = 4;
	} else if (M6295_TotalActiveCount > 4) {
		if (count > 5)
			count = 5;
	}
	register float speed __asm__("$f23") = 0.116666675f;
	memset(pTargets, 0, sizeof(pTargets));
	int targetIndex = 0;
	int numHit = CollMobysSphere_Fix(pParent->pos, 20.0f, 1, pParent, 0);
	for (int i = 0; i < numHit && targetIndex < 8; i++) {
		if (CollMobyList[i]) {
			TargetVars *tVars = MB_getTargetVars(CollMobyList[i]);
			if (tVars && (tVars->bogeyType & 0x38))
				pTargets[targetIndex++] = CollMobyList[i];
		}
	}

	targetIndex = 0;
	if (count > 0) do {
		moby *pTarget = 0;
		if (targetIndex < 8)
			pTarget = pTargets[targetIndex];
		targetIndex++;

		s128 vel;
		if (!pTarget) {
			float magnitude = MB_randRange(speed * 0.5f, 0.116666675f);
			vel = MU.GetVectorCircle(magnitude, MB_randRot());
		} else {
			s128 to = pTarget->pos.v;
			s128 from = pParent->pos.v;
			float dx = vecXFloat(to) - vecXFloat(from);
			float dy = vecYFloat(to) - vecYFloat(from);
			vel = MU.GetVectorCircle(0.116666675f, FastArcTan(dx, dy));
		}
		count--;
		float z = MB_randRange(0.13333334f, 0.20000002f);
		VU0_OP("vaddx.z %0, vf0, %1x" : "+j"(vel) : "j"(wordsFromFloat(z)));
		int lifetime = MB_randRangeInt(shotArgs[1], lifeTimeMax);
		vel = vecAdd3Free(vel, rootVel.v);
		vec4 velocity;
		velocity.v = vecToGprFree(vel);
		SpawnMoby_6295(pParent, velocity, damage, shotArgs[0], lifetime, pTarget, weaponSource);
	} while (count);
}

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/update/moby6295", FUN_0042bd60);
