#include "common.h"
#include "game_section.h"
#include "../move.h"
#include "../sound.h"

#include "guber/Hero.h"
#include "guber/HeroInitBodyState.h"
#include "mathfunc_inline.h"

extern Hero *g_Hero[10] __asm__("g_Hero");

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/update/moby3709", SpawnMoby_3709);

/* Prototype update3709 prefix through the looping sound handle. */
typedef struct update3709 {
	/* 0x000 */ SubVars subVars;
	/* 0x050 */ TargetVars tVars;
	/* 0x0e0 */ MoveVars_V2 mVars;
	/* 0x290 */ FlashVars fVars;
	/* 0x2a0 */ moby *pMorphed;
	/* 0x2a4 */ int lifetime;
	/* 0x2a8 */ float origScale;
	/* 0x2ac */ float morphScale;
	/* 0x2b0 */ int death;
	/* 0x2b4 */ int formerPlayerIdx;
	/* 0x2b8 */ int iSoundLoopHandle;
} update3709_t;

extern "C" {
GAME_SECTION(M3709_MakeHeroControlled)
void M3709_MakeHeroControlled(moby *pMoby, int playerIndex)
{
	update3709_t *pVar = (update3709_t *)pMoby->pVar;
	pVar->formerPlayerIdx = playerIndex;
}

SoundData *sound_GetChannelFromHandle(short);
void sound_Kill(int);
void CreateSheepDeathEvent(Hero *, bool, bool);

void GUI_SetHudPanelVisibility(int, int, int);
float CollMovingSphere(vec4, vec4, float, int, moby *);
extern vec4 CollOutputPush;
void WeaponStripMe(Hero *);
TargetVars *MB_getTargetVars(moby *);
void Warp(Hero *, vec4 &, vec4f &, int, int, int, bool, bool);
void Death(Hero *, bool);
void DeleteMoby(moby *);

/* Restore the morphed hero or enter the fall death state before deleting the temporary moby. */
GAME_SECTION(FUN_0042eb18) void FUN_0042eb18(moby *pMoby, int resurrectPlayer)
{
	update3709_t *pVar = (update3709_t *)pMoby->pVar;
	Hero *hero = g_Hero[pVar->formerPlayerIdx];
	SoundData *channel = sound_GetChannelFromHandle((short)pVar->iSoundLoopHandle);
	if (channel && pMoby == channel->pMoby && channel->status) {
		sound_Kill(pVar->iSoundLoopHandle);
		pVar->iSoundLoopHandle = -1;
	}
	if (hero) {
		if (hero->isLocal)
			GUI_SetHudPanelVisibility(((int (**)(Hero *))hero->__vtable)[19](hero), 1, 1);
		hero->pSheepMoby = 0;
		if (hero->isLocal) {
			vec4 low = pMoby->pos;
			vec4 high = pMoby->pos;
			low.v = vecSubZFree(low.v, WORDS_CONST_X(0x3f000000));
			high.v = vecAddZFree(high.v, WORDS_CONST_X(0x40000000));
			if (CollMovingSphere(high, low, hero->coll.radius, 0x10000, pMoby) < 1.0f)
				pMoby->pos = CollOutputPush;
			hero->pos = pMoby->pos;
			__builtin_memcpy(&hero->rot, &pMoby->rot, sizeof(hero->rot));
		}
		if (resurrectPlayer) {
			WeaponStripMe(hero);
			hero->hitPoints = hero->maxHP;
			TargetVars *target = MB_getTargetVars(hero->pMoby);
			if (target)
				target->morphoraySpecial = 1;
			if (hero->isLocal)
				Warp(hero, pMoby->pos, pMoby->rot, 0, 1, 1, false, true);
		} else {
			((s32 (**)(Hero *, s32, s32, bool, bool))hero->__vtable)[15](hero, HERO_STATE_DEATH_FALL, 0, true, false);
			Death(hero, false);
			if (hero->isLocal)
				hero->invisible = 1;
			else
				hero->invisible = 2;
			hero->timers.armorLevelTimer = 0;
			hero->armorLevel = 0;
			hero->timers.damageMuliplierTimer = 0;
			hero->damageMultipler = 1.0f;
		}
	}
	DeleteMoby(pMoby);
}

GAME_SECTION(M3709_HeroDie) void M3709_HeroDie(moby *pMoby)
{
	update3709_t *pVar = (update3709_t *)pMoby->pVar;
	Hero *pHero = 0;
	SoundData *channel = sound_GetChannelFromHandle((short)pVar->iSoundLoopHandle);
	if (channel && pMoby == channel->pMoby && channel->status) {
		sound_Kill(pVar->iSoundLoopHandle);
		pVar->iSoundLoopHandle = -1;
	}
	if (pVar->formerPlayerIdx >= 0)
		pHero = g_Hero[pVar->formerPlayerIdx];
	if (pHero)
		CreateSheepDeathEvent(pHero, false, false);
}
}

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/update/moby3709", M3709_SpawnPoofEffect);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/update/moby3709", M3709_SpawnFeatherEffect);

void WPN_GetUp(vec4 &pos, vec4 &up, Hero *pHero) __asm__("WPN_GetUp");
float MB_randRange2(float min, float max) __asm__("MB_randRange2");
moby *SpawnMoby_7257(vec4 &pos, vec4 &vel, int i, int upgrade, int bRocketRPG) __asm__("SpawnMoby_7257");

static inline void eggX(vec4 &vel, float value)
{
	s128 x = wordsFromFloat(value);
	VU0_OP("vaddx.x %0, vf0, %1x" : "+j"(vel.v) : "j"(x));
}

static inline void eggY(vec4 &vel, float value)
{
	vel.v = vecSetYFree(vel.v, wordsFromFloat(value));
}

static inline void eggZ(vec4 &vel, float value)
{
	vel.v = vecSetZFree(vel.v, wordsFromFloat(value));
}

extern "C" GAME_SECTION(M3709_LayEgg)
void M3709_LayEgg(moby *pMoby)
{
	vec4 pos, vel;
	WPN_GetUp(pMoby->pos, pos, 0);
	pos.v = vecScale3Free(pos.v, wordsConstX(0x3f400000));
	pos.v = vecAdd3Free(pos.v, pMoby->pos.v);

	/* The first VU instruction updates the stack vector in place. Only xyz are
	 * assigned before the spawn. Retail leaves the previous W bits intact. */
	eggX(vel, MB_randRange2(0.02f, 0.1f));
	eggY(vel, MB_randRange2(0.02f, 0.1f));
	eggZ(vel, MB_randRange2(0.02f, 0.1f));
	moby *egg = SpawnMoby_7257(pos, vel, 0, 0, 0);
	if (egg)
		egg->pParent = pMoby->pParent;
}

moby *SpawnMoby_5025(vec4 pos, float exploScale, int bCameraShake, int numMoonRock, int numSliver, int numMoltenRock,
	int numCloud, short numLines, short numPlumes, int bDistort, int bShell, int bScreenFlash1, int bScreenFlash2,
	int bGroundRing, int bRandomRing, float pointLightRadius, float damageHp, float damageRadius,
	int damageFlags, moby *pPlatform, int colorCenterCore1, int colorCenterCore2, int colorMoonRock, int colorMoonRockGlow,
	int colorSliver, int colorMoltenRock, int colorCloud, int colorShell, int colorRing,
	int bDirtyRing, moby *pDamager, moby *pIgnore, vec4 externalVel) __asm__("SpawnMoby_5025");
// D23. Use the small address form of ZeroVec as in move.cpp.
extern int ZeroVecWords[2] __asm__("ZeroVec");
extern "C" {
extern short D_171B50[];
extern int g_gameType;
void M3709_SpawnPoofEffect(moby *, bool);
void M3709_SpawnFeatherEffect(moby *, bool);
void MB_setState(moby *, int, int);

static inline void spawnMorphExplosion(moby *pMoby)
{
	SpawnMoby_5025(pMoby->pos, 0.75f, 0, 20, 20, 20, 30, 10, 4, 0, 1, 0, 0, 1, 0,
		0.0f, D_171B50[0] / 5.0f, 5.0f, 0x88800, 0,
		0x388ef7, 0x63f7, 0x407fff, 0x20ff, 0x8fff, 0x3064ff, 0x7f60a0ff, 0x280000ff,
		0x3064ff, 0, 0, 0, *(vec4 *)ZeroVecWords);
}

GAME_SECTION(M3709_SheepDeath) void M3709_SheepDeath(moby *pMoby)
{
	if (!pMoby)
		return;
	M3709_HeroDie(pMoby);
	spawnMorphExplosion(pMoby);
	M3709_SpawnPoofEffect(pMoby, true);
	int **data = &pMoby->collData;
	*data = 0;
	if (g_gameType != 1)
		DeleteMoby(pMoby);
	else
		MB_setState(pMoby, 17, -1);
}

GAME_SECTION(M3709_DuckDeath) void M3709_DuckDeath(moby *pMoby)
{
	if (!pMoby)
		return;
	M3709_HeroDie(pMoby);
	spawnMorphExplosion(pMoby);
	M3709_SpawnFeatherEffect(pMoby, true);
	int **data = &pMoby->collData;
	*data = 0;
	if (g_gameType != 1)
		DeleteMoby(pMoby);
	else
		MB_setState(pMoby, 17, -1);
}
}

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/update/moby3709", M3709_PigDeath);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/update/moby3709", M3709_PigFlames);
