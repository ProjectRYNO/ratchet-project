// GAME_EXTRA_FLAGS: -mvu0-use-vf0-vf7
#include "common.h"
#include "game_section.h"
#include "update/fxuEuler.h"

struct part;
typedef struct update6298 {
	/* 0x00 */ vec4 vParentPos;
	/* 0x10 */ int targettedHeroIndex;
	/* 0x14 */ int light;
	/* 0x18 */ int hpToGive;
	/* 0x1c */ char reachedHero;
	/* 0x1d */ char bigHealth;
	/* 0x1e */ char done;
	/* 0x1f */ char cNumTracers;
	/* 0x20 */ short lifeTime;
	/* 0x22 */ short spad[1];
	/* 0x24 */ int ipad[3];
	/* 0x30 */ float velZ;
	/* 0x34 */ float attractSpeed;
	/* 0x38 */ float heroEffectT;
	/* 0x3c */ moby *pPlatform;
	/* 0x40 */ part *pStar[8];
	/* 0x60 */ vec4 platOfs;
	/* 0x70 */ vec4 center;
} update6298_t;

extern "C" moby *CreateMoby(int, int);

extern "C" GAME_SECTION(M6298_SpawnMobyWithoutParent)
moby *M6298_SpawnMobyWithoutParent(vec4 pos, int numTracers, int bigHealth)
{
	moby *pMoby = CreateMoby(6298, 0x80);
	if (pMoby) {
		update6298_t *pVar = (update6298_t *)pMoby->pVar;
		pMoby->updateDist = 0x40;
		pMoby->state = 0;
		pMoby->pParent = pMoby;
		pVar->bigHealth = bigHealth;
		vecStoreZero(*(s128 *)&pMoby->rot);
		pMoby->pos = pos;
		pMoby->collData = 0;
		pMoby->modeBits |= 0x41;
		fxuEulerRows(pMoby, pMoby->rot);
		pVar->vParentPos = pos;
		pVar->cNumTracers = numTracers;
		pVar->lifeTime = 1000;
	}
	return pMoby;
}
