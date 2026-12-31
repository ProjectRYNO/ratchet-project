// GAME_EXTRA_FLAGS: @stackargs
#include "common.h"
#include "game_section.h"
#include "mobyutil.h"
#include "stack_args.h"
#include "stack_args_front.h"

typedef enum m6736Type {
	_6736_TYPE_NONSMOKING = 0,
	_6736_TYPE_SMOKING = 1,
	_6736_TYPE_COLL_SMOKING = 2,
	_6736_TYPE_RAND_SMOKING = 3,
	_6736_TYPE_SMOKE_CRAZY = 4
} m6736Type_e;

typedef struct update6736 {
	/* 0x00 */ vec4 vel;
	/* 0x10 */ float rotVelX;
	/* 0x14 */ float rotVelY;
	/* 0x18 */ short timer;
	/* 0x1a */ short lifeSpan;
	/* 0x1c */ short maxScale;
	/* 0x1e */ short gravity;
	/* 0x20 */ int smokeColors[4];
	/* 0x30 */ int type;
	/* 0x34 */ int bCollide;
	/* 0x38 */ int additiveSmoke;
	/* 0x3c */ short initSmokeScale;
	/* 0x3e */ short endSmokeScale;
} update6736_t;

extern "C" {
moby *CreateMoby(int, int);
void SetMobyAmbientLights(moby *, int, int, int);
void PostUpdateMoby(moby *);
void FastMemCopy(void *, void *, int);
int MB_rand(int);
float MB_randRange(float, float);
moby *Spawn_Moby6736(vec4 &, vec4 &, int, m6736Type_e, int, float, int, int *, int, short, short, float) STACK_ARGS;

GAME_SECTION(Spawn_Moby6736)
moby *Spawn_Moby6736(vec4 &pos, vec4 &vel, int timer, m6736Type_e type, int bCollide, float scale,
	int rockColor, int *smokeColors, int additiveSmoke, short initSmokeScale, short endSmokeScale, float gravity)
{
	moby *pMoby = CreateMoby(6736, 0x80);
	if (pMoby) {
		update6736_t *pVar = (update6736_t *)pMoby->pVar;
		pMoby->updateDist = 0xff;
		pMoby->drawDist = 0xff;
		pMoby->drawn = 1;
		pMoby->alpha = 0x80;
		pVar->bCollide = bCollide;
		pVar->additiveSmoke = additiveSmoke;
		pMoby->scale *= scale;
		pVar->initSmokeScale = initSmokeScale;
		pVar->endSmokeScale = endSmokeScale;
		if (smokeColors)
			FastMemCopy(pVar->smokeColors, smokeColors, sizeof(pVar->smokeColors));
		else {
			pVar->smokeColors[0] = 0x2fffffff;
			pVar->smokeColors[1] = 0x2f808080;
			pVar->smokeColors[2] = 0x2fc0c0c0;
			pVar->smokeColors[3] = 0x2f404040;
		}
		SetMobyAmbientLights(pMoby, 127, 127, 127);
		pMoby->pos.v = pos.v;
		pVar->vel.v = vel.v;
		pVar->rotVelX = MB_randRange(0.104719765f, 0.20943953f);
		pVar->rotVelY = MB_randRange(0.104719765f, 0.20943953f);
		pVar->timer = timer;
		pVar->lifeSpan = timer;
		pVar->type = type;
		if (type == _6736_TYPE_RAND_SMOKING)
			pVar->type = MB_rand(3);
		pVar->maxScale = (short)(pMoby->scale * 128.0f);
		pVar->gravity = (short)(gravity * 128.0f);
		pMoby->glow_rgba = rockColor;
		PostUpdateMoby(pMoby);
	}
	return pMoby;
}
}
