#include "common.h"
#include "game_section.h"
#include "mobyutil.h"
#include "update/collDamIn.h"

typedef struct update6249 {
	/* 0x00 */ vec4 startPos;
	/* 0x10 */ vec4 endPos;
	/* 0x20 */ vec4 dir;
	/* 0x30 */ float frame;
	/* 0x34 */ float length;
	/* 0x38 */ float lifetime;
	/* 0x3c */ float damage;
	/* 0x40 */ float scrollTex;
	/* 0x44 */ int activePostFX;
	/* 0x48 */ int numImpactMods;
	/* 0x4c */ float pad[1];
} update6249_t;

extern "C" GAME_SECTION(M6249_UpdateDamage) void M6249_UpdateDamage(moby *pMoby, collDamIn_t *pDamIn)
{
	update6249_t *pVar = (update6249_t *)pMoby->pVar;
	switch (pVar->activePostFX) {
	case 3: pDamIn->damageFlags |= 0x800000; break;
	case 7: pDamIn->damageFlags |= 0x80; break;
	case 8: pDamIn->damageFlags |= 0x40; break;
	case 6: pDamIn->damageFlags |= 0x100; break;
	case 5: pDamIn->damageFlags |= 0x400; break;
	}

	if (pVar->numImpactMods > 0) {
		pDamIn->damageFlags |= 0x20;
		pDamIn->damageStrength += pVar->numImpactMods;
	}
}

extern "C" moby *CreateMoby(int, int);

extern "C" GAME_SECTION(SpawnMoby6249)
moby *SpawnMoby6249(moby *pParent, vec4 startPos, vec4 dir, float damage, int activePostFX, int numImpactMods)
{
	moby *pMoby = CreateMoby(6249, 0x80);
	if (pMoby) {
		pMoby->updateDist = 255;
		pMoby->drawDist = 255;
		pMoby->drawn = 1;
		pMoby->state = 0;
		pMoby->pParent = pParent;
		update6249_t *pVar = (update6249_t *)pMoby->pVar;
		pMoby->lights = pParent->lights;
		pMoby->pos = pVar->startPos;
		pVar->numImpactMods = numImpactMods;
		pVar->startPos = startPos;
		pVar->dir = dir;
		pVar->damage = damage;
		pVar->activePostFX = activePostFX;
		pVar->lifetime = 0.0f;
		pVar->length = 0.0f;
	}
	return pMoby;
}
