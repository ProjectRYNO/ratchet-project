#include "common.h"
#include "game_section.h"
#include "mobyutil.h"

typedef struct sparkleEmitter { // 0x30
	/* 0x00 */ vec4 pos;
	/* 0x10 */ float theta;
	/* 0x14 */ float thetaSpeed;
	/* 0x18 */ int life;
	/* 0x1c */ MobyInstance *pParent;
	/* 0x20 */ float perpDist;
	/* 0x24 */ int pad[3];
} sparkleEmitter_t;

typedef struct sparkleParticle { // 0x50
	/* 0x00 */ vec4 pos;
	/* 0x10 */ vec4 vel;
	/* 0x20 */ float in_size;
	/* 0x24 */ float out_size;
	/* 0x28 */ float rotSpeed;
	/* 0x2c */ float rot;
	/* 0x30 */ int startAlpha;
	/* 0x34 */ int alpha;
	/* 0x38 */ int color;
	/* 0x3c */ int life;
	/* 0x40 */ int maxLife;
	/* 0x44 */ MobyInstance *pParent;
	/* 0x48 */ int pad[2];
} sparkleParticle_t;

typedef struct update9454 { // 0x20
	/* 0x00 */ int partReferences_0;
	/* 0x04 */ int timer;
	/* 0x08 */ MobyInstance *pShineA;
	/* 0x0c */ MobyInstance *pShineB;
	/* 0x10 */ int pointLight;
	/* 0x14 */ int gadgetOClass;
	/* 0x18 */ moby *pGadget;
	/* 0x1c */ char *pNoWeaponSwitching;
} update9454_t;

extern "C" {
extern sparkleEmitter_t M9454_SparkleEmitters[12];
extern sparkleParticle_t M9454_Sparkles[128];
moby *CreateMoby(int, int);
void MB_setState(moby *, int, int);
int CreatePointLight(vec4 &, float, float, float, float, float);

GAME_SECTION(SpawnMoby_9454) void SpawnMoby_9454(moby *pGadget, char *pNoWeaponSwitching)
{
	moby *pMoby = CreateMoby(9454, 0x80);
	if (!pMoby || !pGadget || !pNoWeaponSwitching)
		return;

	pMoby->updateDist = 255;
	pMoby->drawDist = 255;
	update9454_t *pVar = (update9454_t *)pMoby->pVar;
	MB_setState(pMoby, 0, -1);
	for (int i = 11; i >= 0; --i)
		M9454_SparkleEmitters[i].pParent = 0;
	for (int j = 127; j >= 0; --j)
		M9454_Sparkles[j].pParent = 0;
	pVar->pointLight = CreatePointLight(pMoby->pos, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
	pVar->pGadget = pGadget;
	pVar->gadgetOClass = pGadget->oClass;
	pVar->pNoWeaponSwitching = pNoWeaponSwitching;
}
}
