#include "common.h"
#include "game_section.h"

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/update/moby167", _167_DrawMesh);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/update/moby167", _167_CreatePartFx);

// D21: stranded delay-slot instructions and padding after a return. No incoming references.
JUNK_ASM(func_00426A28,
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n");

#include "mathfunc_inline.h"
#include "mobyutil.h"
#include "guber/Hero.h"
#include "guber/HeroInitBodyState.h"
#include "pad.h"
#include "partfunc.h"

typedef struct update167 {
	/* 0x00 */ int timer;
	/* 0x04 */ int thruster;
	/* 0x08 */ moby *pPack;
	/* 0x0c */ int lastRec;
	/* 0x10 */ vec4 lastPos;
	/* 0x20 */ float scale;
	/* 0x24 */ float edgeScale;
	/* 0x28 */ float edgeScaleSm;
	/* 0x2c */ float scaleSq;
	/* 0x30 */ float scaleSub;
	/* 0x34 */ float edgeScaleSub;
	/* 0x38 */ float edgeScaleSmSub;
	/* 0x3c */ float scaleSqSub;
	/* 0x40 */ float txScroll;
	/* 0x44 */ float txEdgeScroll;
	/* 0x48 */ int pad[2];
} update167_t;

typedef struct part074Fixed {
	/* 0x00 */ int beginColor;
	/* 0x04 */ int endColor;
	/* 0x08 */ short maxScale;
	/* 0x0a */ short startScale;
	/* 0x0c */ int lifeSpan;
} part074Fixed_t;

extern "C" {
extern Hero *MyHero;
extern PAD *pPad0;
extern void *pRegistered_PostDraws;
int Pad_MappedPad(int, int);
int FastDecTimer(int &);
void GetMobyJointWorld(moby *, int, vec4 &);
s128 MB_RandomizeVector(float);
float MB_randRange(float, float);
PartInstance *SpawnPart_074(moby *, vec4 &, vec4 &, part074Fixed_t *, int);
void _167_CreatePartFx(moby *);
void _167_DrawMesh(moby *);
void RegisterDrawFunction(void *&, void (*)(moby *), moby *);

part074Fixed_t M167_P1 GAME_GP_DATA = { 0xcfff0000, 0xcf0000, -10, 40, 5 };
part074Fixed_t M167_P2 GAME_GP_DATA = { 0x6000ffff, 0x80, -10, 40, 6 };
part074Fixed_t M167_P3 GAME_GP_DATA = { 0xefff7f4f, 0xff0000, -20, 30, 4 };
}

static inline s128 thrusterW()
{
	int bits;
	u64 zw;
	s128 w;
	MMI_OP("li %0,%2\n\tdsll32 %1,%0,0" : "=r"(bits), "=r"(zw) : "i"(0));
	MMI_OP("pcpyld %0,%1,$0" : "=r"(w) : "r"(zw));
	return w;
}

static inline void scatterThruster(vec4 &jPos, vec4 &pos2, vec4 &pos3, vec4 &pos4, float range)
{
	// Retail sets W first. The random vectors replace all three positions before use.
	s128 blank;
	blank = vecCopyWFree(blank, thrusterW());
	pos2.v = blank;
	pos3.v = blank;
	pos4.v = blank;
	MB_RandomizeVector(range);
	pos2.v = MB_RandomizeVector(range);
	pos3.v = MB_RandomizeVector(range);
	pos4.v = MB_RandomizeVector(range);
	pos2.v = vecAdd3Free(jPos.v, pos2.v);
	pos3.v = vecAdd3Free(jPos.v, pos3.v);
	pos4.v = vecAdd3Free(jPos.v, pos4.v);
}

extern "C" GAME_SECTION(UpdateMoby_167) void UpdateMoby_167(moby *pMoby)
{
	update167_t *pVar = (update167_t *)pMoby->pVar;
	int rocketsOn = 0;
	vec4 jPos, pos2, pos3, pos4, vel;
	moby *pkMoby;
	s128 zw, zy;
	float kick, speedmul, spread;
	if (pMoby->state == 1 || pMoby->state == 3) {
		Hero *hero = MyHero;
		if ((u32)(hero->state - HERO_STATE_FLIP_JUMP) < 4 ||
			(hero->state == HERO_STATE_LEDGE_JUMP && hero->anim.mayaFrm >= 6.0f && hero->anim.mayaFrm <= 16.0f)) {
			if (!MyHero->jump.descend)
				rocketsOn = 1;
		}
		if (MyHero->state == HERO_STATE_JET && (pPad0->bits & Pad_MappedPad(0x40, 0)))
			rocketsOn = 1;
		if (MyHero->state == HERO_STATE_CHARGE_JUMP) {
			if (MyHero->timers.state < 44)
				rocketsOn = 1;
		}
		if (MyHero->state == HERO_STATE_ROCKET_STOMP) {
			if (MyHero->timers.state < 15 || (MyHero->timers.state >= 34 && MyHero->ground.offGood))
				rocketsOn = 1;
		}
		if (MyHero->state == HERO_STATE_GLIDE)
			rocketsOn = 1;
		if (MyHero->state == HERO_STATE_JET)
			rocketsOn = 1;
	}
	switch (pMoby->state) {
	case 0:
		pMoby->state = 1;
		pMoby->updateDist = 0xff;
		pMoby->pos.v = vecAddZFree(pMoby->pos.v, WORDS_CONST_X(0x3f000000));
		pMoby->modeBits |= 1;
		break;
	case 1:
		if (rocketsOn) {
			pMoby->state = 2;
			pVar->timer = 2;
			pVar->scaleSub = 0.00625f;
			pVar->edgeScaleSub = 0.1f;
			pVar->edgeScaleSmSub = 0.025f;
			pVar->scaleSqSub = 0.0125f;
			pVar->scale = 0.0f;
			pVar->edgeScale = 0.0f;
			pVar->edgeScaleSm = 0.0f;
			pVar->scaleSq = 0.0f;
		}
		break;
	case 2:
		pVar->scale += pVar->scaleSub;
		pVar->edgeScale += pVar->edgeScaleSub;
		pVar->edgeScaleSm += pVar->edgeScaleSmSub;
		pVar->scaleSq += pVar->scaleSqSub;
		pVar->pPack = (*(Hero *volatile *)&MyHero)->gadgets[3].pMoby;
		if (FastDecTimer(pVar->timer)) {
			pMoby->state = 3;
			pVar->scale = 0.0125f;
			pVar->edgeScale = 0.2f;
			pVar->edgeScaleSm = 0.05f;
			pVar->lastRec = 0;
			pVar->scaleSq = 0.025f;
		}
		break;
	case 3:
		pVar->pPack = pkMoby = MyHero->gadgets[3].pMoby;
		speedmul = 0.1f;
		zy = WORDS_CONST_X(0);
		zw = thrusterW();
		// The four component writes replace every lane before velocity is used.
		vel.v = vecSetXFree(vel.v, WORDS_CONST_X(0));
		vel.v = vecSetYFree(vel.v, zy);
		vel.v = vecCopyWFree(vel.v, zw);
		vel.v = vecSetZFree(vel.v, WORDS_CONST_X(0));
		if (pVar->thruster)
			GetMobyJointWorld(pkMoby, 1, jPos);
		else
			GetMobyJointWorld(pkMoby, 3, jPos);
		spread = 0.025f;
		scatterThruster(jPos, pos2, pos3, pos4, spread);
		kick = -(MB_randRange(30.0f, 40.0f) * (1.0f / 60.0f)) * speedmul;
		vel.v = vecSetZFree(vel.v, wordsFromFloat(kick));
		SpawnPart_074(pMoby, pos2, vel, &M167_P1, 1);
		kick = -(MB_randRange(30.0f, 40.0f) * (1.0f / 60.0f)) * speedmul;
		vel.v = vecSetZFree(vel.v, wordsFromFloat(kick));
		SpawnPart_074(pMoby, pos3, vel, &M167_P2, 1);
		kick = -(MB_randRange(30.0f, 40.0f) * (1.0f / 60.0f)) * speedmul;
		vel.v = vecSetZFree(vel.v, wordsFromFloat(kick));
		SpawnPart_074(pMoby, pos4, vel, &M167_P3, 1);
		if (!rocketsOn) {
			pMoby->state = 4;
			pVar->timer = 8;
			pVar->scaleSub = 0.0015625f;
			pVar->edgeScaleSub = spread;
			pVar->edgeScaleSmSub = 0.00625f;
			pVar->scaleSqSub = 0.003125f;
		} else {
			pVar->scale = 0.0125f;
			_167_CreatePartFx(pMoby);
		}
		break;
	case 4:
		if (FastDecTimer(pVar->timer)) {
			pMoby->state = 1;
		} else {
			pVar->scale -= pVar->scaleSub;
			pVar->edgeScale -= pVar->edgeScaleSub;
			pVar->edgeScaleSm -= pVar->edgeScaleSmSub;
			pVar->scaleSq -= pVar->scaleSqSub;
			pVar->pPack = (*(Hero *volatile *)&MyHero)->gadgets[3].pMoby;
			RegisterDrawFunction(pRegistered_PostDraws, _167_DrawMesh, pMoby);
		}
		break;
	}
}
