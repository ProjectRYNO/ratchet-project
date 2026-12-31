#include "common.h"
#include "game_section.h"
#include "mobyutil.h"

typedef struct update122 {
	/* 0x00 */ vec4 vel;
	/* 0x10 */ float rotVelX;
	/* 0x14 */ float rotVelY;
	/* 0x18 */ short timer;
	/* 0x1a */ short lifeSpan;
	/* 0x1c */ float maxScale;
	/* 0x20 */ int randSmoking;
	/* 0x24 */ int bCollide;
	/* 0x28 */ short sParticlesSpawned;
	/* 0x2a */ short spad[1];
	/* 0x2c */ int ipad[1];
} update122_t;

extern "C" {
extern int g_gameType, g_gameRules, Level, mf_activeMissionIndex;
moby *CreateMoby(int, int);
void SetMobyAmbientLights(moby *, int, int, int);
void PostUpdateMoby(moby *);
float MB_randRange(float, float);

GAME_SECTION(Spawn_Moby122)
moby *Spawn_Moby122(vec4 &pos, vec4 &vel, int timer, int type, int reorder, int bCollide)
{
	if (!g_gameType && g_gameRules == 1)
		return 0;
	if ((Level == 1 || Level == 21) && (mf_activeMissionIndex == 16 || mf_activeMissionIndex == 25))
		return 0;
	moby *pMoby = CreateMoby(122, 0x80);
	if (!pMoby)
		return 0;
	update122_t *pVar = (update122_t *)pMoby->pVar;
	pMoby->updateDist = 0xff;
	pMoby->drawDist = 0xff;
	pMoby->drawn = 1;
	pMoby->alpha = 0x80;
	pVar->bCollide = bCollide;
	SetMobyAmbientLights(pMoby, 127, 127, 127);
	pMoby->pos.v = pos.v;
	pVar->vel.v = vel.v;
	pVar->sParticlesSpawned = 0;
	pVar->rotVelX = MB_randRange(0.104719765f, 0.20943953f);
	pVar->rotVelY = MB_randRange(0.104719765f, 0.20943953f);
	pVar->timer = timer;
	pVar->lifeSpan = timer;
	if (type == 2) {
		type = 1;
		pVar->randSmoking = 1;
	}
	if (!type)
		pMoby->scale *= MB_randRange(0.5f, 0.75f);
	pVar->maxScale = pMoby->scale;
	pMoby->subState = type | (reorder << 1);
	PostUpdateMoby(pMoby);
	return pMoby;
}
}
