#include "common.h"
#include "update/stickVars.h"
#include "game_section.h"
#include "mobyutil.h"

struct Hero;

typedef struct update9456 { // 0x90
	/* 0x00 */ stickVars_t stickVars;
	/* 0x40 */ Hero *pUser;
	/* 0x44 */ int lifeTime;
	/* 0x48 */ int light;
	/* 0x4c */ char bigExplo;
	/* 0x4d */ char lightningTimer;
	/* 0x4e */ char screenInvFlash;
	/* 0x4f */ char gadgetId;
	/* 0x50 */ moby *pHits[16];
} update9456_t;

extern "C" moby *CreateMoby(int, int);

extern "C" GAME_SECTION(SpawnMoby_9456)
moby *SpawnMoby_9456(moby *pParent, Hero *pUser, stickVars_t *pSVars, int gadgetId, bool bigExplo)
{
	moby *pMoby = CreateMoby(9456, sizeof(update9456_t));
	if (pMoby) {
		pMoby->state = 1;
		pMoby->drawDist = pParent->drawDist;
		pMoby->updateDist = 255;
		pMoby->drawn = 1;
		update9456_t *pVar = (update9456_t *)pMoby->pVar;
		pMoby->pos = pParent->pos;
		pMoby->pParent = pParent->pParent ? pParent->pParent : pParent;
		__builtin_memcpy((vec4 *)&pMoby->rot, (const vec4 *)&pParent->rot, sizeof(vec4));
		pMoby->rMtx = pParent->rMtx;
		pMoby->scale = 0.1f;
		pVar->bigExplo = bigExplo;
		pVar->lifeTime = 30;
		pVar->gadgetId = gadgetId;
		pVar->stickVars = *pSVars;
		pVar->pUser = pUser;
		pVar->light = -1;
		pVar->lightningTimer = 0;
	}
	return pMoby;
}
