#include "common.h"
#include "game_section.h"
#include "../move.h"
#include "../sound.h"

#include "guber/Hero.h"
#include "guber/HeroInitBodyState.h"
#include "mathfunc_inline.h"

extern Hero *g_Hero[10] __asm__("g_Hero");

#include "moby3709.h"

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
GAME_SECTION(FUN_0042eb18) void FUN_0042eb18(moby *pMoby, int resurrectPlayer, s32 fall)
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

#include "mathutil.h"
#include "partfunc.h"
extern MathUtilities MU __asm__("D_222010");
float MB_randRange2(float min, float max) __asm__("MB_randRange2");
extern "C" {
float MB_randRange(float, float);
int MB_randRangeInt(int, int);
float MB_randRot();
void SpawnPart_022(vec4 &, vec4 &, int, int, float, int);
struct part *SpawnPart_099(vec4 &, vec4 &, int);

static inline void spawnMorphPuff(moby *pMoby, vec4 &pos, vec4 &vel)
{
	float radius = MB_randRange(0.0f, 0.37f);
	float angle = MB_randRot();
	float elevation = MB_randRot();
	pos.v = MU.GetVectorSphere(radius, angle, elevation);
	float lift = MB_randRange(0.35f, 0.6f);
	pos.v = vecAddZFree(pos.v, wordsFromFloat(lift));
	pos.v = vecAdd3Free(pos.v, pMoby->pos.v);
	radius = MB_randRange(0.0016666668f, 0.016666668f);
	angle = MB_randRot();
	elevation = MB_randRot();
	vel.v = MU.GetVectorSphere(radius, angle, elevation);
	SpawnPart_022(pos, vel, 0x4f20507f, 0x102f, 150000.0f, MB_randRangeInt(30, 57));
}

/* Preserve the W lane of the stack vector while setting xyz, as in LayEgg.
 * Inline functions prevent SN GCC from hoisting the per-loop constants. */
#define M3709_FRAGMENT(pMoby, place, speed, spread, length, rise) { \
	float x = ((volatile vec4f *)&(pMoby)->pos)->x; \
	x += MB_randRange2(0.0f, (spread)); \
	s128 priorx = vecLoadFree((place).v); \
	s128 axisx; \
	VU0_OP("qmtc2.ni %1, %0" : "=j"(axisx) : "r"(wordsFromFloat(x)) : "memory"); \
	register float centerY __asm__("$f21") = ((vec4f *)&(pMoby)->pos)->y; \
	VU0_OP("vaddx.x %0, vf0, %1x" : "+j"(priorx) : "j"(axisx) : "memory"); \
	(place).v = priorx; \
	float baseY = centerY; \
	float y = baseY + MB_randRange2(0.0f, (spread)); \
	s128 priory = vecLoadFree((place).v); \
	s128 axisy; \
	VU0_OP("qmtc2.ni %1, %0" : "=j"(axisy) : "r"(wordsFromFloat(y)) : "memory"); \
	float z = ((vec4f *)&(pMoby)->pos)->z; \
	VU0_OP("vaddx.y %0, vf0, %1x" : "+j"(priory) : "j"(axisy) : "memory"); \
	(place).v = priory; \
	z += MB_randRange2(0.0f, (spread)); \
	(place).v = vecSetZFree((place).v, wordsFromFloat(z)); \
	float len = MB_randRange(0.9f, 1.1f) * (length); \
	float angle = MB_randRot(); \
	(speed).v = MU.GetVectorCircle(len, angle); \
	float dz = MB_randRange(0.9f, 1.1f) * (rise); \
	(speed).v = vecSetZFree((speed).v, wordsFromFloat(dz)); \
}

GAME_SECTION(M3709_SpawnPoofEffect)
void M3709_SpawnPoofEffect(moby *pMoby, bool death)
{
	vec4 pos, vel, place, speed;
	for (int i = 0; i < (death ? 40 : 20); ++i) {
		spawnMorphPuff(pMoby, pos, vel);
	}
	for (register int j __asm__("$17") = 0; j < (death ? 50 : 30); ++j) {
		M3709_FRAGMENT(pMoby, place, speed, 0.15f, 0.13333334f, 0.15f);
		SpawnPart_099(place, speed, 300);
	}
	if (death)
		M3709_HeroDie(pMoby);
}

struct part *SpawnPart_121(vec4 &, vec4 &, int);
moby *SpawnMoby_428(moby *, vec4 &, vec4 &);

GAME_SECTION(M3709_SpawnFeatherEffect)
void M3709_SpawnFeatherEffect(moby *pMoby, bool death)
{
	int i;
	vec4 pos, vel, place, speed, fragPos, fragVel;
	for (i = 0; i < (death ? 40 : 20); ++i) {
		spawnMorphPuff(pMoby, pos, vel);
	}
	int clr = (pMoby->oClass == 0x1bc3 || pMoby->oClass == 0x10e) ? 0x7f306060 : 0x7f606060;
	for (i = 0; i < (death ? 40 : 20); ++i) {
		M3709_FRAGMENT(pMoby, place, speed, 0.15f, 0.13333334f, 0.15f);
		PartInstance *pPart = (PartInstance *)SpawnPart_121(place, speed, 300);
		if (pPart)
			pPart->rgba = clr;
	}
	if (death) {
		for (int i = 0; i < 8; ++i) {
			M3709_FRAGMENT(pMoby, fragPos, fragVel, 0.2f, 0.058333337f, 0.075f);
			SpawnMoby_428(pMoby, fragPos, fragVel);
		}
	}
	M3709_HeroDie(pMoby);
}
}
#undef M3709_FRAGMENT

void WPN_GetUp(vec4 &pos, vec4 &up, Hero *pHero) __asm__("WPN_GetUp");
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

#include "game_vu0.h"
#include "mathfunc_inline.h"
#include "fastfunc.h"
#include "camera.h"
#include "guber/RemoteHero.h"
extern "C" {
extern GAMECAMERA GameCamera[4];
float FastArcTan(float, float);
float FastAddRots(float, float);

void MB_randSphere(vec4 &,float, float);
struct part *SpawnPart_102(vec4 &,vec4 &,int);
void MB_BlowFlamingCorn(moby *,int, vec4, int, int, float, float, float, float, float, unsigned char, float, float, int, bool, moby *);

GAME_SECTION(M3709_PigDeath)
void M3709_PigDeath(moby *pMoby)
{
	if (!pMoby)
		return;
	M3709_HeroDie(pMoby);
	spawnMorphExplosion(pMoby);
	vec4 randVec, pos, vel, momentum, offset;
	offset.v = WORDS_CONST_FLOAT_X(0.75f);
	int i = 0;
	do {
		++i;
		s128 eye = GameCamera[0].pos.v;
		s128 center = pMoby->pos.v;
		float angToCam = FastArcTan(vecLowFloat(eye) - vecLowFloat(center), vecYFloat(eye) - vecYFloat(center));
		MB_randRange2(1.0f, 2.0f);
		MB_randSphere(randVec, -0.7f, 0.7f);
		pos.v = vecAdd3Free(pMoby->pos.v, randVec.v);

		s128 raised = pos.v;
		VU0_OP("vaddx.z %0,%0,%1x" : "+j"(raised) : "j"(offset.v));
		pos.v = raised;
		float angle = FastAddRots(angToCam, MB_randRange2(0, -1.5707964f));
		register s128 zw __asm__("$5");
		int lo, hi;
		WORDS_CONST_PAIR(zw, lo, hi, 0, 0);
		register s128 angleBits __asm__("$4");
		FLOAT_BITS_REG(angleBits, angle);
		register s128 arg __asm__("vf15") = vecFromBitsFree(angleBits);
		/* Only xyz are set. The particle keeps its previous w lane. */
		register s128 out __asm__("vf1") = vel.v;
		register s128 pair __asm__("$4");
		VU0_ASM("vcallms %2\n\tqmfc2.i %0,%1" : "=r"(pair), "+j"(arg) : "i"(VU0_SIN_COS));
		float sc[2];
		register int lift __asm__("$7");
		WORDS_CONST_X_ORDERED(lift, 0x3d99999a);
		register s128 y __asm__("$2");
		MMI_OP("prot3w %0,%1" : "=r"(y) : "r"(pair));
		register float sx __asm__("$f2"), sy __asm__("$f3");
		sx = vecLowFloat(pair);
		sy = vecLowFloat(y);
		register float xs __asm__("$f1") = sx * 0.06666667f, ys __asm__("$f0") = sy * 0.06666667f;
		sc[0] = sx;
		sc[1] = sy;
		register s128 xy __asm__("$2") = floatsJoinXy(ys, xs);
		register s128 rot __asm__("vf2") = vecFromBitsFree(wordsJoinLowFree(zw, xy));
		VU0_OP("vmove.xyz %0,%1" : "+j"(out) : "j"(rot));
		vel.v = out;
		register s128 liftZ __asm__("vf2");
		VU0_OP("qmtc2.ni %1,%0" : "=j"(liftZ) : "r"(lift));
		VU0_OP("vaddx.z %0, vf0,%1x" : "+j"(out) : "j"(liftZ));
		vel.v = out;
		SpawnPart_102(pos, vel, 225);
	} while (i < 25);
	s128 flashX = WORDS_CONST_FLOAT_X(0.0f);
	s128 flashY = WORDS_CONST_FLOAT_X(0.0f);
	s128 flashZ = WORDS_CONST_FLOAT_X(0.083333336f);

	register s128 m __asm__("vf1") = momentum.v;
	VU0_OP("vaddx.x %0, vf0,%1x" : "+j"(m) : "j"(flashX));
	VU0_OP("vaddx.y %0, vf0,%1x" : "+j"(m) : "j"(flashY));
	VU0_OP("vaddx.z %0, vf0,%1x" : "+j"(m) : "j"(flashZ));
	vec4 flash;
	flash.v = m;
	MB_BlowFlamingCorn(pMoby, 255, flash, 1, 30, -1, 1, 2, 1, 2, 0xff, -1, -1, 300, true, 0);
	int **data = &pMoby->collData;
	*data = 0;
	if (g_gameType != 1)
		DeleteMoby(pMoby);
	else
		MB_setState(pMoby, 17, -1);
}
}

extern "C" {
void GetMobyJointWorld(moby *, int, vec4 &);
void MB_randSphere(vec4 &, float, float);
int MB_rand(int);
PartInstance *SpawnPart_097(vec4 &, vec4 &, int, int, int, int, int, float, float, float, int);
PartInstance *SpawnPart_023(vec4 &, float, float, float, int, vec4 &, float, int, int);

GAME_SECTION(M3709_PigFlames)
void M3709_PigFlames(moby *pMoby)
{
	vec4 jpos, randVec, up, smokeUp, smokeVec;
	if (!pMoby)
		return;
	for (int i = 0; i < 8; ++i) {
		int jointID = MB_randRangeInt(0, 12);
		float minSize = 32760.0f;
		GetMobyJointWorld(pMoby, jointID, jpos);
		float maxSize = 70560.0f;
		float fireGrav = -0.0000277777781f;
		if ((u32)jointID < 2) {
			minSize = 73710.0f;
			maxSize = 158760.0f;
			fireGrav = -0.0000583333313f;
		}
		MB_randSphere(randVec, -0.02f, 0.02f);
		jpos.v = vecAdd3Free(jpos.v, randVec.v);
		WPN_GetUp(pMoby->pos, up, 0);
		float speed = MB_randRange(0.4f, 1.0f);
		register float frameTime __asm__("$f1") = 1.0f / 60.0f;
		up.v = vecScale3Free(up.v, wordsFromFloat(speed * frameTime));
		int flameColor;
		if (MB_rand(4)) {
			int channel = MB_randRangeInt(64, 100);
			register int base __asm__("$3") = 0x5f404000;
			flameColor = channel | base;
		} else {
			int channel = MB_randRangeInt(150, 100);
			register int base __asm__("$3") = 0x5f002c2c;
			flameColor = (channel << 16) | base;
		}
		int frames = MB_randRangeInt(10, 15);
		PartInstance *pPart = SpawnPart_097(jpos, up, frames, flameColor, 1, 0x4f, 0, maxSize, minSize, fireGrav, 0);
		if (pPart)
			pPart->tex = PartClassTexs[91][0];
	}
	float scale = 0.4f;
	WPN_GetUp(pMoby->pos, smokeUp, 0);
	float speed = MB_randRange(scale, 1.0f);
	smokeUp.v = vecScale3Free(smokeUp.v, wordsFromFloat(speed * (1.0f / 60.0f)));
	MB_randSphere(smokeVec, -0.02f, 0.02f);
	jpos.v = vecAdd3Free(jpos.v, smokeVec.v);
	int rotSpeed = MB_rand(5) + 1;
	float size = MB_randRange(0.25f, scale) * 210000.0f;
	int color = MB_randRangeInt(64, 80) | 0x404000;
	PartInstance *pPart = SpawnPart_023(jpos, 0.0f, 0.99f, 0.995f, rotSpeed, smokeUp, size, color, 0);
	if (pPart) {
		pPart->gs_alpha = MB_rand(2) ? 0x44 : 0x48;
		pPart->timer = 3;
	}
}
}

#include "mobyanim_c.h"

/* MoveAnimData's prototype linear_rate at 0x0c, named speed in move.cpp. */
struct MoveAnimData {
	/* 0x00 */ u8 elv;
	/* 0x01 */ u8 alert;
	/* 0x02 */ u8 unk02;
	/* 0x03 */ u8 mot;
	/* 0x04 */ u8 dir;
	/* 0x05 */ u8 act;
	/* 0x06 */ u8 react;
	/* 0x07 */ u8 grp;
	/* 0x08 */ u32 flags;
	/* 0x0c */ float speed;
	/* 0x10 */ float turnSpeed;
	/* 0x14 */ float frameTrig;
};

extern "C" {
int rand();
moby *CreateMoby(int, int);
Hero *GB_GetSingleHero();
float FastArcTan(float, float);
int MB_MoveSystemInit(moby *);
int MB_SetMoveDistanceThresholds(moby *, float, float, float, float);
int MB_SetMoveSpeedLimits(moby *, float, float, float, float, float, float, float);
int MB_SetMoveAngularSpeeds(moby *, float, float, float);
MoveVars_V2 *MB_GetMoveVars_2(moby *);
void MB_SetBogeyType(moby *, int);
void MB_SetAnimCache(moby *, MoveVarsAnimCache *, MoveVarsAnimCache *);
int MB_GetBogeyType(moby *);
int MB_GetMoveElevation(moby *);
int MB_SetMoveElevation(moby *, int);
bool GB_IsMobyAHero(moby *);
void sound_KillByMoby(moby *, int);
void PostUpdateMoby(void *);
void *memset(void *, int, u32);

#define M3709_CACHE(num) \
	extern MoveVarsAnimCache S##num##Cache; \
	int S##num##Cache_guard GAME_GP_DATA = 0
M3709_CACHE(9874);
M3709_CACHE(3709);
M3709_CACHE(270);
M3709_CACHE(7107);
#undef M3709_CACHE

static inline s128 animalLengthSquared(s128 r, s128 one)
{
	s128 prod = vecSquareFree(r);
	int acc;
	VU0_OP("vadday.x ACC, %1, %1y" : "=l"(acc) : "j"(prod));
	s128 sum;
	VU0_OP("vmaddz.x %0, %1, %2z" : "=j"(sum) : "j"(one), "j"(prod), "l"(acc));
	return sum;
}

static inline s128 animalResize(s128 input, float length)
{
	s128 saved[2];
	s128 one = vecOneFree();
	s128 v = input;
	int bitsLength;
	FLOAT_BITS_REG(bitsLength, length);
	s128 scale = vecFromBitsFree(bitsLength);
	s128 r = v;
	s128 sum = animalLengthSquared(r, one);
	int q;
	VU0_OP("vrsqrt Q, %1x, %2x" : "=h"(q) : "j"(scale), "j"(sum));
	saved[0] = sum;
	if (vecBitsFree(sum)) {
		VU0_ASM("vwaitq" : : "h"(q));
		r = qScale3Free(v);
	} else {
		r = vecClear3Free(r);
	}
	return r;
}

/* The retail cache initialization clears only the first word. */
#define M3709_INIT_CACHE(moby, cache) { \
	if (!cache##_guard) { \
		memset(&cache, 0, sizeof(int)); \
		cache##_guard = 1; \
	} \
	MB_SetAnimCache(moby, &cache, 0); \
}

GAME_SECTION(SpawnMoby_3709)
moby *SpawnMoby_3709(moby *pMorphed, int morphTime, int animalType)
{
	int oClass;
	int animalSwitch = rand() % 4;
	if ((u32)animalType <= 3)
		animalSwitch = animalType;
	switch (animalSwitch) {
	case 0: oClass = 9874; break;
	case 1: oClass = 3709; break;
	case 2: oClass = 7107; break;
	case 3: oClass = 270; break;
	}
	moby *pMoby = CreateMoby(oClass, sizeof(update3709_t));
	if (pMoby) {
		pMoby->updateDist = 0xff;
		pMoby->drawDist = 64;
		pMoby->drawn = 1;
		update3709_t *pVar = (update3709_t *)pMoby->pVar;
		pMoby->pos = pMorphed->pos;
		pMoby->bolts = pMorphed->bolts;
		if (MB_rand(2)) {
			__builtin_memcpy(&pMoby->rot, &pMorphed->rot, sizeof(pMoby->rot));
		} else {
			Hero *hero = GB_GetSingleHero();
			pMoby->rot.z = FastArcTan(vecXFloat(pMoby->pos.v) - vecXFloat(hero->pos.v),
				vecYFloat(pMoby->pos.v) - vecYFloat(hero->pos.v));
		}
		pMoby->modeBits |= 0x20;
		pMoby->scale = pMoby->pClass->gScale;
		pMoby->collData = (int *)pMoby->pClass->collision;
		pVar->formerPlayerIdx = -1;
		pVar->iSoundLoopHandle = -1;
		pVar->subVars.m2Vars = &pVar->mVars;
		pVar->subVars.tVars = &pVar->tVars;
		pVar->subVars.flashVars = &pVar->fVars;
		MB_MoveSystemInit(pMoby);
		MB_SetMoveDistanceThresholds(pMoby, 0.5f, 0.5f, 1.0f, 5.0f);
		MB_SetMoveSpeedLimits(pMoby, 0.004166667f, 0.004166667f, 0.16666667f, 0.16666667f,
			0.016666668f, 0.016666668f, 0.016666668f);
		MB_SetMoveAngularSpeeds(pMoby, 0.0034906587f, 0.0034906587f, 0.20943953f);
		pVar->mVars.flags |= 2;
		pVar->mVars.groundHotspot = -1;
		pVar->mVars.boundArea = -1;
		pVar->flameOn = 0;
		pVar->mVars.maxStepDown = pVar->mVars.maxStepUp = 0.25f;
		MoveVars_V2 *move = MB_GetMoveVars_2(pMorphed);
		if (move) {
			pVar->mVars.bodyFacing = move->bodyFacing;
			pVar->mVars.legFacing = move->legFacing;
			pVar->mVars.vel = move->vel;
		}
		pVar->tVars.lookAtMeDist = 20;
		pVar->tVars.lookAtMeZOfsIn8ths = 5;
		TargetVars *target = MB_getTargetVars(pMorphed);
		if (target) {
			pVar->tVars.maxHitPoints = target->maxHitPoints;
			pVar->tVars.hitPoints = (target->maxHitPoints >> 1) >? 1;
			pVar->tVars.damageCounter = 1;
			pVar->tVars.mobyThatHurtMeLast = target->mobyThatHurtMeLast;
		}
		pVar->tVars.damageTypes |= 0x400800;
		pVar->tVars.soundType = 1;
		pVar->tVars.targetHeight = 0.5f;
		pVar->tVars.invincTimer = 120;
		MB_SetBogeyType(pMoby, 64);
		pVar->lifetime = morphTime;
		pVar->pMorphed = pMorphed;
		pVar->origScale = pMorphed->scale / pMorphed->pClass->gScale;
		TargetVars *oldTarget = MB_getTargetVars(pMorphed);
		if (oldTarget && oldTarget->mobyThatHurtMeLast) {
			s128 delta = vecSub3Free(pMoby->pos.v, oldTarget->mobyThatHurtMeLast->pos.v);
			s128 moved = animalResize(delta, 15.0f);
			pVar->target.v = vecAdd3Free(pMoby->pos.v, moved);
			MB_setState(pMoby, 2, -1);
		} else {
			if (pMoby->oClass == 7107)
				M3709_LayEgg(pMoby);
			MB_setState(pMoby, 0, -1);
		}
		if (oClass == 9874) {
			M3709_INIT_CACHE(pMoby, S9874Cache);
			if (MB_GetBogeyType(pMorphed) == 16) {
				pMoby->scale = pMoby->pClass->gScale * 0.9f;
			} else if (!MB_GetMoveElevation(pMorphed)) {
				pMoby->scale = pMoby->pClass->gScale;
				pMoby->bangles |= 1;
				MB_SetMoveElevation(pMoby, 0);
			} else {
				pMoby->scale = pMoby->pClass->gScale * 1.05f;
				pMoby->bangles |= 2;
			}
			MoveAnimData *data = pMoby->pClass->seqs[5]->animInfo->auxData;
			if (data)
				data->speed = 0.02877f;
			MB_setState(pMoby, 6, -1);
		}
		if (oClass == 3709) {
			M3709_INIT_CACHE(pMoby, S3709Cache);
			if (MB_GetBogeyType(pMorphed) == 16)
				pMoby->scale = pMoby->pClass->gScale * 0.9f;
			else
				pMoby->scale = pMoby->pClass->gScale;
			MoveAnimData *data = pMoby->pClass->seqs[2]->animInfo->auxData;
			if (data)
				data->speed = 0.02877f;
			M3709_SpawnPoofEffect(pMoby, false);
			MB_setState(pMoby, 11, -1);
		}
		if (oClass == 270) {
			M3709_INIT_CACHE(pMoby, S270Cache);
			pMoby->scale = pMoby->pClass->gScale;
			if (*(volatile int *)&g_gameType != 1)
				M3709_SpawnFeatherEffect(pMoby, false);
			MB_setState(pMoby, 3, -1);
		}
		if (oClass == 7107) {
			M3709_INIT_CACHE(pMoby, S7107Cache);
			if (MB_GetBogeyType(pMorphed) == 16) {
				pMoby->scale = pMoby->pClass->gScale;
			} else {
				pMoby->scale = pMoby->pClass->gScale * 1.25f;
				pMoby->bangles |= 3;
			}
			if (g_gameType != 1)
				M3709_SpawnFeatherEffect(pMoby, false);
			MB_setState(pMoby, 3, -1);
		}
		if (!GB_IsMobyAHero(pVar->pMorphed)) {
			pMorphed->collData = 0;
			pMorphed->modeBits |= 0x41;
			pMorphed->modeBits &= ~0x1000;
			sound_KillByMoby(pMorphed, 1);
			pMorphed->modeBits |= 2;
		}
		MoveVars_V2 *prevMove = MB_GetMoveVars_2(pMorphed);
		if (prevMove && prevMove->pAttach) {
			prevMove->pAttach->modeBits |= 0x41;
			prevMove->pAttach->modeBits &= ~0x1000;
			prevMove->pAttach->collData = 0;
			sound_KillByMoby(prevMove->pAttach, 1);
		}
		PostUpdateMoby(pMoby);
	}
	return pMoby;
}
}

#undef M3709_INIT_CACHE
