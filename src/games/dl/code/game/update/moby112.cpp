#include "common.h"
#include "game_section.h"
#include "mobyutil.h"
#include "game_vu0.h"

typedef struct update112 {
	/* 0x00 */ vec4 vel;
	/* 0x10 */ moby *pParent;
	/* 0x14 */ int lifeSpan;
	/* 0x18 */ float maxScale;
	/* 0x1c */ s16 timer;
	/* 0x1e */ s16 maxAlpha;
} update112_t;

extern "C" {
moby *CreateMoby(int, int);
void SetMobyAmbientLights(moby *, int, int, int);
void PostUpdateMoby(moby *);
float MB_randRange(float, float);

GAME_SECTION(Spawn_Moby112)
moby *Spawn_Moby112(moby *pParent, vec4 &pos, vec4 &vel, float scale, int lifeSpan, char red, char green, char blue, char alpha)
{
	u8 r = red, g = green, b = blue, a = alpha;
	moby *pMoby = CreateMoby(112, 0x80);
	if (pMoby) {
		update112_t *pVar = (update112_t *)pMoby->pVar;
		float x = MB_randRange(-3.1415927f, 3.1415927f);
		float y = MB_randRange(-3.1415927f, 3.1415927f);
		float z = MB_randRange(-3.1415927f, 3.1415927f);
		s128 rot = wordsJoinXyZw(floatsJoinXy(x, y), floatsJoinZ0(z));
		pMoby->state = 0;
		pMoby->alpha = a;
		pMoby->updateDist = 0xff;
		pMoby->drawDist = 0x1ff;
		pMoby->drawn = 1;
		SetMobyAmbientLights(pMoby, r, g, b);
		pVar->maxScale = pMoby->scale * scale;
		pMoby->scale = 0.0f;
		pVar->pParent = pParent;
		pMoby->pos = pos;
		pVar->vel = vel;
		__builtin_memcpy(&pMoby->rot, &rot, sizeof(rot));
		pVar->lifeSpan = lifeSpan;
		pVar->timer = pVar->lifeSpan - 4;
		pMoby->scale = (lifeSpan - pVar->timer) * pVar->maxScale / lifeSpan;
		pVar->maxAlpha = a;
		PostUpdateMoby(pMoby);
	}
	return pMoby;
}
}
