// GAME_EXTRA_FLAGS: -mvu0-use-vf0-vf6
#include "water.h"
#include "guber/Vehicle.h"
#include "update/sphereDamage.h"
#include "common.h"
#include "globals.h"
#include "sound.h"
#include "game_section.h"
#include "game_vu0.h"
#include "../mathfunc_inline.h"
#include "../mobyutil.h"
#include "../mobyfunc.h"
#include "../FXSpawn.h"
#include "../fastfunc.h"

#include "update/mineVars.h"
#include "move.h"
#include "guber/Hero.h"
#include "guber/Guber.h"
#include "guber/GadgetBox.h"
#include "guber/RemoteHero.h"
#include "stats.h"
#include "network/nw.h"
#include "update/moby4249.h"

struct mineArcStyle;
extern mineArcStyle M4249_MineGunGroundArcStyle __asm__("D_3CD4C0");
int coreColors[2] __asm__("M4249_iGunCoreColor") GAME_GP_DATA = { (int)0x80805040, 0x40007eff };
int glowColors[2] __asm__("M4249_iGunGlowColor") GAME_GP_DATA = { 0x40803020, 0x20000080 };
extern moby *MobyInstances __asm__("MobyInstances");
extern u8 pathData[] __asm__("Paths");

extern "C" {
int GetActivePostFXMod(GadgetBox *, int);
MoveVars_V2 *MB_GetMoveVars_2(moby *);
void MB_setState(moby *, int, int);
void CubicLine_Init(void *, FXU_CubicPoint *, int, void *, int);
void CubicLine_Draw(void *, FXU_CubicPoint *, int, void *, float);
int FastDecTimer___dupe4(u8 *);
void DetachManipulator(moby *, Manipulator *);
void DeleteMoby(moby *);
void M4249_AddRelativeZ(moby *pMoby, vec4 &vec, float dz);

float FastSubRots(float, float) __asm__("FastSubRots");
float FastAddRots(float, float) __asm__("FastAddRots");

extern "C" GAME_SECTION(mpFlockRotateAngTowardAng)
float mpFlockRotateAngTowardAng(float ang, float ideal, float rotSpeed)
{
	float diff = FastSubRots(ideal, ang);
	float step = diff > 0.0f ? rotSpeed : -rotSpeed;
	float limit = __builtin_fabsf(diff);
	step = step <? limit;
	step = step >? -limit;
	return FastAddRots(ang, step);
}

JUNK_ASM(func_00415800,
	"\taddiu $29, $29, 0x60\n"
	"\tnop\n");

extern int g_gameType;
extern int g_gameRules;
TargetVars *MB_getTargetVars(moby *);
bool GB_IsMobyAHero(moby *);
int MB_isCrate(moby *);
void *MobyGetInterface(int, int, int) __asm__("MobyGetInterface___dupe2");
typedef int (*mineTeamTest_t)(Guber *, int);
typedef int (*mineTeamQuery_t)(Guber *);

/* Retail tests up to eight parent links, as in GuberFunc.cpp. */
#define MINE_ROOT(p) ((p)->pParent ? \
	((p)->pParent->pParent ? \
	((p)->pParent->pParent->pParent ? \
	((p)->pParent->pParent->pParent->pParent ? \
	((p)->pParent->pParent->pParent->pParent->pParent ? \
	((p)->pParent->pParent->pParent->pParent->pParent->pParent ? \
	((p)->pParent->pParent->pParent->pParent->pParent->pParent->pParent ? \
	((p)->pParent->pParent->pParent->pParent->pParent->pParent->pParent->pParent ? \
	(p)->pParent->pParent->pParent->pParent->pParent->pParent->pParent->pParent \
	: (p)->pParent->pParent->pParent->pParent->pParent->pParent->pParent) \
	: (p)->pParent->pParent->pParent->pParent->pParent->pParent) \
	: (p)->pParent->pParent->pParent->pParent->pParent) \
	: (p)->pParent->pParent->pParent->pParent) \
	: (p)->pParent->pParent->pParent) \
	: (p)->pParent->pParent) \
	: (p)->pParent) \
	: (p))

GAME_SECTION(M4249_IsMobyAnEnemy)
int M4249_IsMobyAnEnemy(int team, moby *p, Guber *obj)
{
	if (!p)
		return 0;
	if (g_gameType == 0) {
		TargetVars *target = MB_getTargetVars(p);
		if (target && (target->bogeyType & 0x78))
			return 1;
		if (g_gameType == 0 && g_gameRules == 1 && GB_IsMobyAHero(p))
			return 0;
		if (p->oClass == 0x2722)
			return 1;
		if (p->oClass == 0x2736 && p->pParent && p->pParent->state != 0xfe && p->pParent->state != 0xfd)
			return 1;
		if (p->oClass == 0x2738 && p->pParent && p->pParent->state != 0xfe && p->pParent->state != 0xfd)
			return 1;
		if (p->oClass == 0x2737 &&
			MINE_ROOT(p) && MINE_ROOT(p)->state != 0xfe && MINE_ROOT(p)->state != 0xfd)
			return 1;
		if (MobyGetInterface(p->oClass, 6, 0xd0))
			return 0;
	}
	if (p->oClass == 0x2077)
		return 0;
	if (!obj)
		obj = GetObject(p);
	if (!obj) {
		if (g_gameType == 1) {
			if (team == 0 && (p->triggers & 8))
				return 1;
			if (team != 1)
				return 0;
			if (!(p->triggers & 0x10))
				goto ignore;
			return 1;
		}
		if (p && p->pClass && p->pClass->type == 5)
			return 1;
		return 0;
	}
	if (((mineTeamTest_t *)obj->__vtable)[7](obj, team))
		return 0;
	if (MB_isCrate(p)) {
ignore:
		return 0;
	}
	if (MobyGetInterface(p->oClass, 6, 0xd0) && ((mineTeamQuery_t *)obj->__vtable)[8](obj) == 10)
		return 0;
	return 1;
}
#undef MINE_ROOT

extern sphereInit_t defaultInit9532;
moby *SpawnMoby_9532(sphereInit_t *, int, vec4 *);
moby *Spawn_Moby122(vec4 &, vec4 &, int, int, int, int);
float MB_randRange(float, float);
int MB_randRangeInt(int, int);
int MB_rand(int);

GAME_SECTION(M4249_ImpactFX) void M4249_ImpactFX(moby *pMoby, vec4 dir, vec4 vUp)
{
	s128 up = vUp.v;
	sphereInit_t usest;
	vec4 fragVel;
	update4249_t *pVar = (update4249_t *)pMoby->pVar;

	usest = defaultInit9532;
	usest.scale = MB_randRange(0.4f, 1.0f);
	if (pVar->smallExplode)
		usest.scale /= 5.0f;
	usest.pillarSpeed = 1.0f;
	usest.pillarFireDensity = 1.4f;
	usest.gravity = 6.0f;
	usest.partTimerMin = 35;
	usest.partTimerMax = 45;
	usest.pillarSpawnWait = 2;
	usest.sphereChunkScalar = 0.45f;
	usest.normal.v = up;
	if (pVar->smallExplode)
		usest.sphereChunkScalar /= 5.0f;
	usest.sphereChunkTimerMax = 40;
	usest.sphereFireMin = 10;
	usest.sphereChunkTimerMin = 15;
	usest.sphereFireMax = 15;
	usest.sphereRadius = 2.0f;
	usest.pos = pMoby->pos;
	SpawnMoby_9532(&usest, 5, 0);
	int numPlumes = MB_randRangeInt(3, 7);
	for (int i = 0; i < numPlumes; ++i) {
		/* Retail overwrites each velocity in turn. Keep both random draws. */
		u32 basis = (u32)&pMoby->rMtx;
		fragVel.v = vecScale3Free(dir.v, WORDS_CONST_FLOAT_X(0.002777778f));
		s128 axis = ((mtx3 *)basis)->m_v2.v;
		fragVel.v = vecScale3Free(axis, wordsFromFloat(MB_randRange(3.0f, 7.0f) * (1.0f / 60.0f)));
		s128 axis2 = ((mtx3 *)basis)->m_v1.v;
		fragVel.v = vecScale3Free(axis2, wordsFromFloat(MB_randRange(5.0f, -5.0f) * (1.0f / 60.0f)));
		fragVel.v = vecScale3Free(up, WORDS_CONST_FLOAT_X(5.0f / 60.0f));
		int type = MB_rand(3) ? 0 : 2;
		moby *chunkie = Spawn_Moby122(pMoby->pos, fragVel, MB_randRangeInt(120, 150), type, 0, 1);
		if (chunkie) {
			chunkie->scale *= MB_randRange(0.75f, 1.25f);
			if (pVar->smallExplode)
				chunkie->scale /= 5.0f;
		}
	}
}

GAME_SECTION(M4249_IgnoreMoby) bool M4249_IgnoreMoby(moby *pTarget)
{
	return !pTarget || pTarget->state == 0xfe || pTarget->state == 0xfd ||
		pTarget->oClass == 9867 || pTarget->oClass == 4249;
}

GAME_SECTION(M4249_Death) void M4249_Death(moby *pMoby)
{
	update4249_t *pVar = (update4249_t *)pMoby->pVar;
	for (int i = 0; i < 2; i++) {
		if (pVar->blobManip[i].state)
			DetachManipulator(pMoby, &pVar->blobManip[i]);
	}
	DeleteMoby(pMoby);
}


GAME_SECTION(M4249_SetStateDetonate)
void M4249_SetStateDetonate(moby *pMoby, Hero *pPlayer, moby *pTarget)
{
	update4249_t *pVar = (update4249_t *)pMoby->pVar;
	if (pTarget && pMoby->state != 0x80 && GetActivePostFXMod(pPlayer->pGadgetBox, 6) == 2) {
		MoveVars_V2 *mv = MB_GetMoveVars_2(pTarget);
		if (!mv && pTarget->pParent) {
			mv = MB_GetMoveVars_2(pTarget->pParent);
			if (mv)
				pTarget = pTarget->pParent;
		}
		if (mv && (mv->flags & 0x8000))
			mv = 0;
		if (mv || pTarget->pClass->type == 13) {
			if (!mv) {
				pVar->stickVars.pTarget = pTarget;
				pVar->stickVars.pTarget2 = 0;
			} else if (mv->pAttach == pTarget) {
				pVar->stickVars.pTarget = pTarget->pParent;
				pVar->stickVars.pTarget2 = pTarget;
			} else {
				pVar->stickVars.pTarget = pTarget;
				pVar->stickVars.pTarget2 = mv->pAttach;
			}
			MB_setState(pMoby, 32, -1);
		} else {
			pMoby->subState = 1;
		}
	}
	if (!pTarget || !M4249_IgnoreMoby(pTarget))
		pMoby->subState = 1;
}

JUNK_ASM(func_00416EC0,
	"\taddiu $29, $29, 0x40\n"
	"\tnop\n");

GAME_SECTION(M4249_FX_InitStrand) void M4249_FX_InitStrand(FXU_CubicPoint *endPoints, int *coreColor, int *glowColor)
{
	CubicLine_Init((char *)&FXSpawn + 8, endPoints, 2, &M4249_MineGunGroundArcStyle, 1);
	for (int iPoint = 0; iPoint < 2; iPoint++) {
		endPoints[iPoint].bFadeEnd = 0;
		endPoints[iPoint].iNumSkipPoints = 0;
		endPoints[iPoint].iCoreRGBA = coreColor[iPoint];
		endPoints[iPoint].iGlowRGBA = glowColor[iPoint];
	}
}

JUNK_ASM(func_00416F58,
	"\taddiu $29, $29, 0x60\n"
	"\tnop\n");

GAME_SECTION(M4249_FX_InitLightning) void M4249_FX_InitLightning(moby *pMoby)
{
	update4249_t *pVar = (update4249_t *)pMoby->pVar;
	M4249_FX_InitStrand(pVar->mineArcEndPoints, coreColors, glowColors);
}

GAME_SECTION(M4249_PostFX_Draw) void M4249_PostFX_Draw(moby *pMoby)
{
	update4249_t *pVar = (update4249_t *)pMoby->pVar;
	if (!FastDecTimer___dupe4(&pVar->mineArcTimer) && pVar->pMineArcMoby &&
		pVar->pMineArcMoby->oClass == pMoby->oClass &&
		pVar->pMineArcMoby->state != 0xfe && pVar->pMineArcMoby->state != 0xfd) {
		pVar->mineArcEndPoints[0].pos = pMoby->pos;
		pVar->mineArcEndPoints[1].pos = pVar->pMineArcMoby->pos;
		CubicLine_Draw((char *)&FXSpawn + 8, pVar->mineArcEndPoints, 2, &M4249_MineGunGroundArcStyle, 1.0f);
	} else {
		pVar->pMineArcMoby = 0;
	}
}

JUNK_ASM(func_0041A498,
	"\taddiu $29, $29, 0x60\n"
	"\tnop\n");

Hero *GB_GetHeroFromPlayerIndex(int);
vec4 MB_RandomizeVector(float);
SoundData *sound_GetChannelFromHandle(s16);
s16 sound_MobyPlay(u32, u32, moby *);
struct TrackVars;
TrackVars *MB_getTrackVars(moby *);
void WPN_MP_GetUp(Hero *, vec4 &, vec4 &);
extern COLLOUTPUT CollOutput;
int CollLine_Fix(vec4 *, vec4 *, int, moby *, void *);
extern vec4 CollOutputNormal;
s128 VecReflect3(s128, s128);

static inline s128 mineLengthSquared(s128 r, s128 one)
{
	s128 prod = vecSquareFree(r);
	int acc;
	VU0_OP("vadday.x ACC, %1, %1y" : "=l"(acc) : "j"(prod));
	s128 sum;
	VU0_OP("vmaddz.x %0, %1, %2z" : "=j"(sum) : "j"(one), "j"(prod), "l"(acc));
	return sum;
}

static inline s128 mineResize(const s128 &input, float length)
{
	s128 saved[2];
	s128 one = vecOneFree();
	s128 v = input;
	int bitsLength;
	FLOAT_BITS_REG(bitsLength, length);
	s128 scale = vecFromBitsFree(bitsLength);
	s128 r = v;
	s128 sum = mineLengthSquared(r, one);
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

static inline s128 mineSpread(const s128 &input, float length)
{
	s128 saved[2];
	s128 one = vecOneFree();
	register s128 v __asm__("vf4") = input;
	int bitsLength;
	FLOAT_BITS_REG(bitsLength, length);
	s128 scale;
	register s128 r __asm__("vf2") = v;
	s128 sum = mineLengthSquared(r, one);
	int q;
	/* One source line keeps the SN assembler division padding at one nop. */
	VU0_OP("qmtc2.ni %1, %0" : "=j"(scale) : "r"(bitsLength)); VU0_OP("vrsqrt Q, %1x, %2x" : "=h"(q) : "j"(scale), "j"(sum));
	saved[0] = sum;
	if (vecBitsFree(sum)) {
		VU0_ASM("vwaitq" : : "h"(q));
		r = qScale3Free(v);
	} else {
		r = vecClear3Free(input);
	}
	return r;
}

GAME_SECTION(FUN_0041a4a0) void FUN_0041a4a0(vec4 &pos, moby *pMoby, vec4 &vel)
{
	Hero *pHero = 0;
	update4249_t *pVar = (update4249_t *)pMoby->pVar;
	vec4 aim, spread;
	if ((u16)pVar->pUserIdx < 10)
		pHero = GB_GetHeroFromPlayerIndex(pVar->pUserIdx);
	if (!pHero)
		return;
	spread = MB_RandomizeVector(1.0f);
	pMoby->state = 1;
	int playing = 0;
	SoundData *ch = sound_GetChannelFromHandle(3);
	if (ch && pMoby == ch->pMoby)
		playing = ch->status != 0;
	if (!playing)
		pVar->soundChannel = sound_MobyPlay(3, 4, pMoby);
	spread.v = mineSpread(spread.v, MB_randRange(0.00016666666f, 0.0016666668f));
	pVar->vel.v = vecAdd3Free(spread.v, vel.v);
	if (pHero->ground.pMoby && MB_getTrackVars(pHero->ground.pMoby)) {
		s128 push = pHero->move.actual.v;
		pVar->vel.v = vecAdd3Free(pVar->vel.v, push);
	}
	pVar->timer = 220;
	pMoby->pos = pos;
	pVar->reticuleFlags = pHero && pHero->ground.magnetic ? -1 : 1;
	WPN_MP_GetUp(pHero, pMoby->pos, pVar->reticuleNormal);
	pVar->reticuleNormal.v = mineResize(pVar->reticuleNormal.v, 0.003277778f);
	vec4 *pAim = &aim;
	aim = pHero->pMoby->pos;
	VU0_OP("vmove.z %0,%1" : "+j"(pAim->v) : "j"(pos.v));
	if (!pVar->step && CollLine_Fix(pAim, &pos, 0x82, pHero->pMoby, 0)) {
		pMoby->pos = CollOutput.ip;
		s128 away = mineResize(CollOutput.normal.v, 0.0026944445f);
		pMoby->pos.v = vecAdd3Free(pMoby->pos.v, away);
		pVar->vel.v = VecReflect3(pVar->vel.v, CollOutputNormal.v);
		pVar->vel.v = vecScale3Free(pVar->vel.v, wordsConstX(0x3f19999a));
	}
}

extern int mineTeamColors[] __asm__("D_3CFB38");
extern int mineFrameTime[1] __asm__("worldUpdateTime");
moby *CreateMoby(int, int);
void FastMemZero(void *, int);
int GetJuggSafeTeam(Hero *);
int MB_Level99ColorTimeBased(int);
float GetGadgetDamage(GadgetBox *, int, int, int);
float GetGadgetDamageDirectly(int, int, int, int);
void AttachManipulator(moby *, int, Manipulator *);
void Sticky_Init(stickVars_t &);
void PostUpdateMoby(void *);

static inline float mineDistanceSq(const vec4 &from, const vec4 &to)
{
	s128 origin = from.v;
	s128 delta = vecSub3Free(to.v, origin);
	s128 sum = vecSum3SelfFree(vecSquareSelfFree(delta), vecOneFree());
	s128 saved[1];
	saved[0] = sum;
	return vecXFloatVu(saved[0]);
}

GAME_SECTION(Spawn_Moby4249_mine)
moby *Spawn_Moby4249_mine(moby *pParent, Hero *pHero, vec4 &pos, vec4 &vel, int seed, u32 shotUID)
{
	moby *pMoby = CreateMoby(4249, sizeof(update4249_t));
	if (!pMoby)
		return 0;
	update4249_t *pVar = (update4249_t *)pMoby->pVar;
	FastMemZero(pVar, sizeof(update4249_t));
	pMoby->updateDist = 0xff;
	pMoby->drawDist = 64;
	pMoby->drawn = 1;
	pMoby->state = 0;
	pMoby->pParent = pHero->pMoby;
	pVar->randSeed = seed;
	pVar->reticuleFlags = 0;
	pVar->pMineArcMoby = 0;
	pVar->mineArcTimer = 0;
	pVar->landTime = 0;
	pVar->bomber = 0;
	vecStoreZero(pVar->vel.v);
	pVar->pUserIdx = pHero->mpIndex;
	pMoby->netObject = (void *)pHero->UID;
	int *colors = mineTeamColors;
	int team_rgba = colors[GetJuggSafeTeam(pHero)];
	pMoby->glow_rgba = team_rgba;
	if (pVar->level10 == 2) {
		team_rgba = MB_Level99ColorTimeBased(0x80);
		pMoby->glow_rgba = team_rgba;
	}
	pMoby->modeBits = (pMoby->modeBits & 0xbfff) | 0x1010;
	pVar->original_glow_rgba = team_rgba;
	pMoby->pos = pos;
	pVar->angVelX = MB_randRange(1.0471976f * (1.0f / 60.0f), 3.1415927f * (1.0f / 60.0f));
	pVar->angVelY = MB_randRange(1.0471976f * (1.0f / 60.0f), 3.1415927f * (1.0f / 60.0f));
	float zero = 0.0f;
	pVar->swingAng2 = zero;
	pVar->swingAng1 = zero;
	pVar->bobAng = zero;
	pVar->bobAmp = zero;
	pVar->fGlowOsc = zero;
	pVar->spawnTime = mineFrameTime[0];
	pVar->soundChannel = -1;
	pVar->fQuadTimer = pHero->timers.damageMuliplierTimer;
	if (pHero && pHero->hideWeapon)
		pMoby->modeBits |= 0x41;

	moby *pMineToExplode = 0;
	int numNearMines = 0;
	int mineToExplode = MB_rand(10);
	pVar->damageFlags = 0;
	pVar->fPrimaryDamage = 0;
	pVar->fSecondaryDamage = 0;
	pVar->smallExplode = 0;
	if (pHero) {
		pVar->fPrimaryDamage = GetGadgetDamage(pHero->pGadgetBox, 6, 0, (int)pHero->damageMultipler);
		if (pVar->fPrimaryDamage == 0.0f)
			pVar->fPrimaryDamage = GetGadgetDamageDirectly(6, 0, 0, 1);
		pVar->fSecondaryDamage = GetGadgetDamage(pHero->pGadgetBox, 6, 1, (int)pHero->damageMultipler);
		if (pVar->fSecondaryDamage == 0.0f)
			pVar->fSecondaryDamage = GetGadgetDamageDirectly(6, 0, 1, 1);
		if (GetActivePostFXMod(pHero->pGadgetBox, 6) == 3)
			pVar->damageFlags |= 0x800000;
		if (GetActivePostFXMod(pHero->pGadgetBox, 6) == 7)
			pVar->damageFlags |= 0x80;
		if (GetActivePostFXMod(pHero->pGadgetBox, 6) == 8)
			pVar->damageFlags |= 0x40;
		if (GetActivePostFXMod(pHero->pGadgetBox, 6) == 6)
			pVar->damageFlags |= 0x100;
		if (GetActivePostFXMod(pHero->pGadgetBox, 6) == 5)
			pVar->damageFlags |= 0x400;
	} else {
		pVar->fPrimaryDamage = GetGadgetDamageDirectly(6, 0, 0, 1);
	}

	for (int i = 0; i < 10; ++i) {
		for (int j = 1; j <= ((mineList_t *)(pathData + 0x3f8))[i].indices[0]; ++j) {
			u32 entry = j * sizeof(short);
			u32 row = i * sizeof(mineList_t);
			moby *pNearMine = &MobyInstances[*(short *)(pathData + 0x3f8 + (entry + row))];
			if (pNearMine && pNearMine->state != 0xfe && pNearMine->state != 0xfd &&
				!pNearMine->subState && pNearMine != pMoby) {
				if (mineDistanceSq(pMoby->pos, pNearMine->pos) < 900.0f) {
					if (numNearMines == mineToExplode)
						pMineToExplode = pNearMine;
					++numNearMines;
				}
			}
		}
	}
	if (numNearMines > 10 && pMineToExplode) {
		((update4249_t *)pMineToExplode->pVar)->spawnTime = -1;
		pMineToExplode->updateDist = 0xff;
	}
	for (int joint = 3; joint < 5; ++joint) {
		if (!pVar->blobManip[joint - 3].state)
			AttachManipulator(pMoby, joint, &pVar->blobManip[joint - 3]);
	}
	Sticky_Init(pVar->stickVars);
	PostUpdateMoby(pMoby);
	return pMoby;
}

GAME_SECTION(M4249_FindMineMoby) moby *M4249_FindMineMoby(int mineOwner, int mineId)
{
	mineList_t *mines = (mineList_t *)(pathData + 0x3f8);
	for (int i = 1; i <= mines[mineOwner].indices[0]; i++) {
		u32 entry = i * sizeof(short);
		u32 row = mineOwner * sizeof(mineList_t);
		u32 offset = entry + row;
		moby *testMineMoby = &MobyInstances[*(short *)(offset + (u32)mines)];
		update4249_t *pVar = (update4249_t *)testMineMoby->pVar;
		if (pVar && pVar->mineId == mineId)
			return testMineMoby;
	}
	return 0;
}

JUNK_ASM(func_0041ACE8,
	"\taddiu $29, $29, 0x40\n"
	"\tnop\n");

int M4249_LEVEL_COLL_FLAGS GAME_GP_DATA = 2;

GAME_SECTION(M4249_GetGround) int M4249_GetGround(moby *pMoby, vec4 &ret, vec4 &pos)
{
	update4249_t *pVar = (update4249_t *)pMoby->pVar;
	typedef struct groundWork {
		/* 0x00 */ vec4 lengthSq;
		/* 0x10 */ vec4 zero;
		/* 0x20 */ vec4 normal;
	} groundWork_t;
	groundWork_t work;
	vec4 high, low;
	s128 one = vecOneFree();
	vec4 *dir = &work.normal;
	register s128 v __asm__("vf1");
	VU0_OP("lqc2 %0, %1" : "=j"(v) : "m"(pVar->reticuleNormal.v));
	s128 sq = vecSquareFree(v);
	accSum2(sq);
	s128 len = accAddZ(one, sq);
	vecStore(work.normal.v, v);
	int nonzero = vecBits(len);
	vecStore(work.lengthSq.v, len);
	qInvSqrt(len);
	if (nonzero) {
		qWait();
		s128 temp = vecLoad(dir->v);
		dir->v = qScale3(temp);
	} else {
		s128 zero = vecZero3();
		work.normal.v = zero;
		vecStore(work.zero.v, zero);
	}
	register s128 normal __asm__("vf3");
	VU0_ASM("lqc2 %0,%1" : "=j"(normal) : "m"(work.normal.v));
	register int neg __asm__("$3") = 0xc1f00000;
	register s128 down __asm__("vf1");
	VU0_ASM("qmtc2.ni %1,%0" : "=j"(down) : "r"(neg));
	int posScale = 0x40000000;
	s128 base = vecLoad(pos.v);
	register moby *target __asm__("$7") = pMoby;
	s128 normCopy = vecCopyFree(normal);
	register int flags __asm__("$6") = M4249_LEVEL_COLL_FLAGS;
	s128 off = vecScale3(normCopy, down);
	vec4 *top = &high;
	s128 scale = vecFromBits(posScale);
	vec4 *bottom = &low;
	s128 up = vecScale3(normal, scale);
	register void *ignore __asm__("$8") = 0;
	low.v = vecAdd3Free(vecCopy(base), off);
	high.v = vecAdd3Free(base, up);
	if (CollLine_Fix(top, bottom, flags, target, ignore)) {
		ret = CollOutput.ip;
		return 1;
	}
	ret = pos;
	return 0;
}

GAME_SECTION(M4249_AddRelativeZ) void M4249_AddRelativeZ(moby *pMoby, vec4 &vec, float dz)
{
	update4249_t *pVar = (update4249_t *)pMoby->pVar;
	if (pVar->reticuleFlags != -1) {
		register int bits __asm__("$3");
		FLOAT_BITS_ORDERED(bits, dz);
		s128 z = vecFromBitsV0Free(bits);
		s128 p = vec.v;
		VU0_OP("vaddx.z %0, %0, %1x" : "+j"(p) : "j"(z));
		vec.v = p;
	} else {
		vec4 source = pVar->reticuleNormal;
		int b;
		FLOAT_BITS_REG(b, dz);
		s128 one = vecOne();
		s128 scale = vecFromBits(b);
		register s128 delta __asm__("vf4");
		VU0_OP("vmove.xyzw %0, %1" : "=j"(delta) : "j"(source.v));
		s128 sq = vecSquareNewFree(delta);
		accSum2(sq);
		s128 len = accAddZ(one, sq);
		qRsqrt(scale, len);
		int nonzero = vecBits(len);
		/* Retail set-length scratch occupies two quadwords. Only the first is written. */
		s128 lenSq[2];
		lenSq[0] = len;
		if (nonzero) {
			qWait();
			delta = qScale3(vecCopyFree(source.v));
		} else {
			delta = vecZero3();
		}
		vec.v = vecAdd3Free(vec.v, delta);
	}
}

GAME_SECTION(M4249_RelativeZ) float M4249_RelativeZ(moby *pMoby, vec4 &pos)
{
	update4249_t *pVar = (update4249_t *)pMoby->pVar;
	struct {
		/* 0x00 */ vec4 lengthSq;
		/* 0x10 */ vec4 zero;
		/* 0x20 */ vec4 normal;
	} work;
	s128 one = vecOneFree();
	s128 unit;
	VU0_OP("vmove.xyzw %0, %1" : "=j"(unit) : "j"(one) : "memory");
	vec4 *dir = &work.normal;
	register s128 v __asm__("vf1") = pVar->reticuleNormal.v;
	s128 sq = vecSquareFree(v);
	s128 origin = vecLoad(pMoby->pos.v);
	accSum2(sq);
	s128 target = pos.v;
	s128 len = accAddZ(one, sq);
	s128 delta = vecSub3Free(target, origin);
	work.normal.v = v;
	int nonzero = vecBits(len);
	vecStore(work.lengthSq.v, len);
	qInvSqrt(len);
	if (nonzero) {
		qWait();
		s128 temp = vecLoad(dir->v);
		dir->v = qScale3(temp);
	} else {
		s128 zero = vecZero3();
		work.normal.v = zero;
		vecStore(work.zero.v, zero);
	}
	s128 prod = vecProductFree(delta, work.normal.v);
	s128 dot = vecSum3SelfFree(prod, unit);
	float dz = vecXFloatVu(dot);
	vecStore(work.lengthSq.v, dot);
	return dz;
}

GAME_SECTION(M4249_KillRelativeZVel) void M4249_KillRelativeZVel(moby *pMoby)
{
	update4249_t *pVar = (update4249_t *)pMoby->pVar;
	struct {
		/* 0x00 */ vec4 lengthSq;
		/* 0x10 */ vec4 zero;
		/* 0x20 */ vec4 normal;
	} work;
	s128 one = vecOneFree();
	s128 unit = vecCopyFree(one);
	vec4 *dir = &work.normal;
	register s128 v __asm__("vf1");
	VU0_OP("lqc2 %0, %1" : "=j"(v) : "m"(pVar->reticuleNormal.v));
	s128 sq = vecSquareFree(v);
	accSum2(sq);
	s128 len = accAddZ(one, sq);
	vecStore(work.normal.v, v);
	int nonzero = vecBits(len);
	vecStore(work.lengthSq.v, len);
	qInvSqrt(len);
	if (nonzero) {
		qWait();
		s128 temp;
		VU0_ASM("lqc2 %0, 0(%1)" : "=j"(temp) : "r"(dir), "m"(dir->v));
		dir->v = qScale3(temp);
	} else {
		s128 zero = vecZero3();
		work.normal.v = zero;
		vecStore(work.zero.v, zero);
	}
	s128 prod = vecProductFree(pVar->vel.v, work.normal.v);
	s128 dot = vecSum3SelfFree(prod, unit);
	float dz = vecXFloatVu(dot);
	VU0_OP("sqc2 %1, %0" : "=m"(work.lengthSq.v) : "j"(dot));
	M4249_AddRelativeZ(pMoby, pVar->vel, -dz);
}

#include "../partfunc.h"
extern "C" {
struct part;
float GetGroundZ(vec4, int, float, moby *, float);
int MB_FastBsphereCheck(vec4, float, float *);
int ReorderRGB___dupe2(int, int);
int TweenColor(int, int, float);
float MB_randRot();
part *SpawnPart_015(vec4 &, vec4 &, int, int, float, int, int, int, int, int);
part *SpawnPart_064(vec4 &, vec4 &, int, float, float, int, int, int, float);
}

/* As in retail, replace only XYZ and preserve the destination W lane. */
static inline void mineSetXYZ(s128 &dst, s128 xyz)
{
	VU0_OP("vmove.xyz %0, %1" : "+j"(dst) : "j"(xyz));
}

static inline void mineDropVelocity(s128 *v, float x, float y, float z)
{
	*v = wordsJoinXyZw(floatsJoinXy(x, y), floatsJoinZ0(z));
}

static inline void minePuffVelocity(s128 *v, float x, float y, float z)
{
	s128 value = wordsJoinXyZw(floatsJoinXy(x, y), floatsJoinZ0(z));
	mineSetXYZ(*v, value);
}

static inline void minePutZ(s128 *v, float z)
{
	*v = vecSetZFree(*v, wordsFromFloat(z));
}

static inline float mineStep(float a, float b)
{
	return MB_randRange(a, b) * 0.016666668f;
}

static inline float mineSize()
{
	return MB_randRange(31500.002f, 52500.0f);
}

GAME_SECTION(M4249_WaterExplode)
void M4249_WaterExplode(moby *pMoby)
{
	float sc[2];
	/* Two-vector scratch for the normalized velocity, as in the original frame. */
	vec4 saved[2];
	float closestCam;
	vec4 vel, pos, puffVel, puffPos;
	vec4 probe;

	probe.v = vecAddZFree(pMoby->pos.v, WORDS_CONST_FLOAT_X(3.5f));
	float water = GetGroundZ(probe, 0, 0.5f, 0, 32.0f);
	vec4 sphere;
	sphere.v = pMoby->pos.v;
	VU0_OP("vmove.w %0, vf0" : "+j"(sphere.v));
	if (MB_FastBsphereCheck(sphere, 64.0f, &closestCam) < 0)
		return;

	int drops = 100, puffs = 20;
	if (1024.0f <= closestCam) {
		drops = 50;
		puffs = 5;
	}
	int cr = 0x60, cg = 0x60, cb = 0x7f;
	for (int i = 0; i < drops; ++i) {
		float x = MB_randRange(-0.012500001f, 0.012500001f);
		float y = MB_randRange(-0.012500001f, 0.012500001f);
		float z = MB_randRange(0.06666667f, 0.26666668f);
		mineDropVelocity(&vel.v, x, y, z);
		float radius = MB_randRange(0.0f, 0.35f);
		float angle = MB_randRot();
		s128 raw;
		FLOAT_BITS_REG(raw, angle);
		register s128 arg __asm__("vf15") = vecFromBitsFree(raw);
		VU0_OP("vcallms %2\n\tqmfc2.i %0, %1" : "=r"(raw), "+j"(arg) : "i"(VU0_SIN_COS));
		sc[0] = vecLowFloat(raw);
		sc[1] = vecLowFloat(wordsYzxFree(raw));
		s128 zw;
		int lo, hi;
		WORDS_CONST_PAIR(zw, lo, hi, 0, 0);
		s128 xyz = wordsJoinXyZw(floatsJoinXy(sc[1] * radius, sc[0] * radius), zw);
		mineSetXYZ(pos.v, xyz);
		pos.v = vecAdd3Free(pos.v, pMoby->pos.v);
		pos.v = vecSetZFree(pos.v, wordsFromFloat(water + 0.5f));
		vel.v = vecSubZFree(vel.v, wordsFromFloat(radius * 0.016666668f * 8.0f));
		SpawnPart_064(pos, vel, 0, MB_randRange(0.35f, 1.25f), water,
			(0x16 << 24) | (cb << 16) | (cg << 8) | cr, (cb << 16) | (cg << 8) | cr, 1, 0.0055555557f);
	}

	for (int j = 0; j < puffs; ++j) {
		int begin = TweenColor(0x7f000000, (0x7f << 24) | (cb << 16) | (cg << 8) | cr, MB_randRange(0.25f, 1.0f));
		int end = TweenColor(0, ((cb / 2) << 16) | ((cg / 2) << 8) | (cr / 2), MB_randRange(0.5f, 1.0f));
		float lo = -3.0f;
		float hi = 3.0f;
		float x = MB_randRange(lo, hi);
		float y = MB_randRange(lo, hi);
		float z = MB_randRange(0.06666667f, 0.23333335f);
		minePuffVelocity(&puffVel.v, x, y, z);
		float speed = mineStep(1.5f, 3.0f);
		s128 v = puffVel.v;
		s128 weight = vecOneFree();
		int word;
		FLOAT_BITS_REG(word, speed);
		s128 scale = vecFromBitsFree(word);
		s128 dir = v;
		s128 product = vecSquareFree(dir);
		s128 sum = vecSum3SelfFree(product, weight);
		int q;
		VU0_OP("vrsqrt Q, %1x, %2x" : "=h"(q) : "j"(scale), "j"(sum));
		saved[0].v = sum;
		if (vecBitsFree(sum)) {
			VU0_ASM("vwaitq" : : "h"(q));
			dir = qScale3Free(v);
		} else {
			VU0_OP("vsub.xyz %0, vf0, vf0" : "+j"(dir));
		}
		puffVel.v = dir;
		z = mineStep(3.0f, 6.0f);
		puffPos = pMoby->pos;
		minePutZ(&puffVel.v, z);
		minePutZ(&puffPos.v, water);
		begin = ReorderRGB___dupe2(begin, 0);
		end = ReorderRGB___dupe2(end, 0);
		float size = mineSize();
		int frames = MB_randRangeInt(90, 150);
		SpawnPart_015(puffPos, puffVel, begin, end, size, frames,
			1, PartClassTexs[11][0], -1, 0);
	}
}

extern int numSpawnableMobys;
extern moby *CollMobyList[];
extern float mineImpactScale __asm__("D_220ED8"); /* 0.4f per impact mod */
extern GAMECAMERA GameCamera[];
extern u32 g_NetMessageIdAll[19] __asm__("D_002120F8");
extern u32 kInvalidUID;
int GetGadgetLevel(GadgetBox *, int);
int NumModActive(GadgetBox *, int, int);
modPostFXDef_t &GetModPostFXDefDirectly(int);
void WPN_TurnOnHoloShields(int);
void WPN_TurnOffHoloShields();
void CollDamageMobyDirect(moby *, collDamIn_t &);
void MB_DeleteMobyFromDynamicGroup(moby *, s16 *);
void MB_BlowCorn(moby *, int, vec4, float, float, float, float, u8, float, float, int, bool, int, int, float,
				 int, int, float, moby *, int);
s32 NetSendApplicationMessage(u8, HDME, s32, u32, s32, const void *);
void SpawnMoby_6295s(moby *, int, vec4, float, float, int, int, int, int);
moby *SpawnMoby_8374(vec4, vec4, vec4, Hero *, int, float, int);
void Sticky_StuckState(moby *, stickVars_t &, short, int, bool);
moby *SpawnMoby_9456(moby *, Hero *, stickVars_t *, int, bool);

static inline void mineNormalize(s128 *unit)
{
	s128 saved[2], prod, sum;
	int q, acc;
	prod = vecProductFree(*unit, *unit);
	VU0_OP("vadday.x ACC,%1,%1y" : "=l"(acc) : "j"(prod));
	VU0_OP("vmaddz.x %0,%1,%2z" : "=j"(sum) : "j"(vecOneFree()), "j"(prod), "l"(acc));
	saved[0] = sum;
	VU0_OP("vrsqrt Q,vf0w,%1x" : "=h"(q) : "j"(sum));
	if (vecBitsFree(saved[0])) {
		VU0_ASM("vwaitq" : : "h"(q));
		s128 r = *unit;
		VU0_OP("vmulq.xyz %0,%0,Q" : "+j"(r), "=h"(q) : "1"(q));
		*unit = r;
	} else {
		*unit = saved[1] = vecZero3Free();
	}
}

static inline s128 mineUnit(s128 v)
{
	s128 r = v;
	mineNormalize(&r);
	return r;
}

static inline float mineLength(s128 v)
{
	s128 saved[2];
	return vecXFloatVu(vecSqrtXSaved(mineLengthSquared(v, vecOneFree()), saved));
}

static inline float mineFlatLength(s128 v)
{
	s128 saved[2];
	return vecXFloatVu(vecSqrtXSaved(vecSumXyNew(vecSquareFree(v)), saved));
}

/* Blend the outward push with the surface normal. */
static inline void mineImpulse(s128 *out, s128 up, const s128 &src)
{
	if (!g_gameType) {
		up = vecScale3Free(up, WORDS_CONST_FLOAT_X(0.75f));
		register s128 normal __asm__("vf1") = src;
		s128 fwd = vecScale3Free(normal, WORDS_CONST_FLOAT_X(0.25f));
		s128 push;
		VU0_OP("vadd.xyz %0,%0,%1" : "=j"(push) : "j"(fwd), "0"(up));
		*out = push;
	} else {
		up = vecScale3Free(up, WORDS_CONST_FLOAT_X(0.25f));
		register s128 normal __asm__("vf1") = src;
		s128 fwd = vecScale3Free(normal, WORDS_CONST_FLOAT_X(1.5f));
		s128 push;
		VU0_OP("vadd.xyz %0,%0,%1" : "=j"(push) : "j"(fwd), "0"(up));
		*out = push;
	}
}

static inline s128 mineUp()
{
	s128 v[1];
	s128 tmp;
	VU0_OP("vmr32.xyzw %0,vf0" : "=j"(tmp));
	v[0] = tmp;
	return v[0];
}

static inline s128 mineCross(s128 a, s128 b)
{
	int acc;
	s128 out;
	VU0_OP("vopmula.xyz ACC,%1,%2" : "=l"(acc) : "j"(a), "j"(b));
	VU0_OP("vopmsub.xyz %0,%2,%3" : "=j"(out) : "l"(acc), "j"(b), "j"(a), "0"(b));
	return out;
}

static inline void mineHitStats(Hero *pHero, int weapon)
{
	int idx = pHero->mpIndex;
	if (idx < 2)
		ST_PlayerStatistics[idx].shotsThatHit[weapon]++;
}

static inline void mineMissStats(Hero *pHero, int weapon)
{
	int idx = pHero->mpIndex;
	if (idx < 2)
		ST_PlayerStatistics[idx].shotsThatMiss[weapon]++;
}

static inline s128 mineRight(s128 v, const s128 *a)
{
	s128 b = *a;
	return mineCross(v, b);
}

static inline s128 mineOver(const s128 *a, s128 v)
{
	return mineCross(*a, v);
}

/* Apply the mine damage and record one hit or miss per detonation. */
static inline void mineDamage(moby *pMoby, Hero *pHero, update4249_t *pVar)
{
	collDamIn_t damIn;
	float dam = pVar->fPrimaryDamage;
	int damStrength;
	if (pHero)
		damStrength = GadgetBox::GetGadgetDef(6, 0).knockback;
	else {
		dam = GetGadgetDamageDirectly(6, 0, 0, 1);
		damStrength = 0;
	}
	damIn.pMoby = pMoby;
	damIn.damageFlags = pVar->damageFlags | 0x80801;
	damIn.damageHp = dam;
	damIn.flags = 1;
	damIn.damageClass = 4;
	damIn.damageStrength = damStrength;
	if (g_gameType == 1)
		damIn.damageStrength = 3;
	damIn.shotUID = -1;
	damIn.damageIndex = pMoby->oClass;
	s128 fwd;
	if (pVar->reticuleFlags == -1) {
		fwd = pVar->reticuleNormal.v;
		fwd = mineUnit(fwd);
	} else
		fwd = mineUp();
	float fDmgRadius = 6.0f;
	register int numImpact __asm__("$22");
	if (pHero) {
		int areaMods = NumModActive(pHero->pGadgetBox, 6, MOD_BSC_AREA);
		if (areaMods > 0) {
			ModBasicDef def = GadgetBox::GetModBasicDefDirectly(MOD_BSC_AREA);
			fDmgRadius += def.fModifier * areaMods;
		}
		if (g_gameType == 1)
			WPN_TurnOnHoloShields(pHero->mpTeam);
		numImpact = NumModActive(pHero->pGadgetBox, 6, MOD_BSC_IMPACT);
	} else
		numImpact = 0;
	if (numImpact > 0) {
		damIn.damageFlags |= 0x20;
		damIn.damageStrength += numImpact;
	}
	if (pVar->smallExplode)
		fDmgRadius /= 5.0f;
	int numHit = CollMobysSphere_Fix(pMoby->pos, fDmgRadius, 0x1000, pMoby, 0);

	for (int i = 0; i < numHit; i++) {
		s128 v = mineUnit(vecSub3Free(CollMobyList[i]->pos.v, pMoby->pos.v));
		s128 side = mineUnit(mineRight(v, &fwd));
		v = mineUnit(mineOver(&fwd, side));
		mineImpulse(&damIn.momentum.v, v, fwd);
		register float mult __asm__("$f0") = numImpact;
		register float bias __asm__("$f2") = 1.0f;
		/* Preserve the retail momentum W component when scaling XYZ. */
		register s128 raw __asm__("$3");
		WORDS_CONST_X_ORDERED(raw, 0x45afdf66);
		register u64 zw __asm__("$2") = (u64)raw << 32;
		s128 w;
		MMI_OP("pcpyld %0,%1,$0" : "=r"(w) : "r"(zw));
		register s128 impulse __asm__("vf1") = damIn.momentum.v;
		VU0_OP("vmove.w %0,%1" : "+j"(impulse) : "j"(w));
		damIn.momentum.v = impulse;
		register int bits __asm__("$5") = floatBits(mult * mineImpactScale + bias);
		damIn.momentum.v = vecScale3Free(damIn.momentum.v, vecFromBitsV0Free(bits));
		if (g_gameType == 1) {
			if (pHero) {
				float from = 3.0f;
				float range = fDmgRadius;
				float d = mineLength(vecSub3Free(CollMobyList[i]->pos.v, pMoby->pos.v));
				range -= from;
				d -= from;
				if (d < 0.0f)
					d = 0.0f;
				damIn.damageHp = pVar->fSecondaryDamage +
								 (range - d) / range * (pVar->fPrimaryDamage - pVar->fSecondaryDamage);
			} else
				damIn.damageHp = GetGadgetDamageDirectly(6, 0, 0, 1);
		}
		if (damIn.damageHp > 0.0f)
			CollDamageMobyDirect(CollMobyList[i], damIn);
	}
	if (g_gameType != 1 && pHero) {
		if (numHit)
			mineHitStats(pHero, 6);
		else
			mineMissStats(pHero, 6);
	}
}

static inline GAMECAMERA *mineGetCamera(Hero *hero)
{
	typedef int (*mineCameraQuery_t)(Hero *);
	return &GameCamera[((mineCameraQuery_t *)hero->__vtable)[19](hero)];
}

/* The shot message stores coordinates in 1/64 world units. */
static inline int minePackPos(float p)
{
	p = p <? 1024.0f;
	p = p >? 0.0f;
	/* Retail stages each component at the start of a packed XYZ temporary. */
	u16 packed[3];
	int n = (u16)(int)(p * 64.0f);
	return packed[0] = n;
}

static inline int mineLocalOnly()
{
	return g_nwInfo.onlyLocalPlayers;
}

static inline void mineBroadcast(void *out, int len)
{
	if (!mineLocalOnly())
		NetSendApplicationMessage(g_nwInfo.m_RussiaHouseTransportFlagHack | 0x40, g_nwInfo.MyConnectionIndex,
								  -1, g_NetMessageIdAll[1], len, out);
}

static inline void mineSend(moby *pMoby, Hero *pHero, update4249_t *pVar, u8 mode)
{
	tNW_ShotSpawnMessage msg;
	msg.type = 0xe;
	msg.shotUID = (pHero->mpIndex << 16) | pVar->mineId;
	msg.sourceUID = 0x10;
	if (mode == 1)
		msg.sourceUID = 0x50;
	s128 p = pMoby->pos.v;
	int x = minePackPos(vecXFloat(p));
	int y = minePackPos(vecYFloat(p));
	int z = minePackPos(vecZFloat(p));
	msg.targetUID = kInvalidUID;
	msg.timeStamp = g_nwInfo.NetFrameTime;
	msg.targetPosX = x;
	msg.targetPosY = y;
	msg.targetPosZ = z;
	mineBroadcast(&msg, sizeof(msg));
}

void M4249_Detonate(moby *, Hero *, u8) __asm__("FUN_00415f40");
/* Not byte-exact yet: 18 instruction words differ (register allocation, stack addressing and scheduling). */
GAME_SECTION(FUN_00415f40)
void M4249_Detonate(moby *pMoby, Hero *pHero, u8 InLauncher)
{
	update4249_t *pVar = (update4249_t *)pMoby->pVar;
	vec4 groundHeight;
	if (InLauncher == 0 && pVar->level10 && pVar->step < 2 && numSpawnableMobys > 20) {
		vec4 vel;
		register float high __asm__("$f22") = 8.0f;
		register float low __asm__("$f20") = -8.0f;
		register float dt __asm__("$f23") = 0.016666668f;
		float x = MB_randRange(low, high) * dt;
		float y = MB_randRange(low, high) * dt;
		float z = MB_randRange(3, high) * dt;
		u64 xy = floatsJoinXFirst(x, y);
		s128 zw;
		MMI_OP("pextlw %0,$0,%1" : "=r"(zw) : "r"(z));
		vel.v = WORDS_JOIN_XY_ZW(xy, zw);
		moby *mine = Spawn_Moby4249_mine(pMoby->pParent, pHero, pMoby->pos, vel, 1, 0xffffffff);
		if (mine) {
			update4249_t *pMineVar = (update4249_t *)mine->pVar;
			if (pVar->step)
				pMineVar->step = pVar->step + 1;
			else
				pMineVar->step = 1;
			pMineVar->pUserIdx = pVar->pUserIdx;
			pMineVar->postFXflags = pVar->postFXflags;
			mine->alpha = 0x30;
			mine->scale *= 2.0f - pVar->step * 0.5f;
			mine->modeBits |= 0x200;
			mine->modeBits2 |= 8;
			pMineVar->level10 = 1;
			FUN_0041a4a0(pMoby->pos, mine, vel);
		}
	}
	if (!pVar->inWater && !pVar->stickVars.pTarget)
		mineDamage(pMoby, pHero, pVar);
	if (g_gameType == 1)
		WPN_TurnOffHoloShields();
	M4249_GetGround(pMoby, groundHeight, pMoby->pos);
	if (pVar->inWater)
		M4249_WaterExplode(pMoby);
	else {
		/* Retail also normalizes the impact normal here before building world up. */
		if (pVar->reticuleFlags == -1)
			mineUnit(pVar->reticuleNormal.v);
		vec4 up;
		s128 xy = wordsZeroPair();
		s128 zw;
		int a, b;
		WORDS_CONST_PAIR(zw, a, b, 0x3f800000, 0);
		up.v = wordsJoinXyZw(xy, zw);
		if (pHero && pVar->postFXflags == 0x10) {
			modPostFXDef_t def = GetModPostFXDefDirectly(MOD_PFX_BOMBLETS);
			int level = GetGadgetLevel(pHero->pGadgetBox, 6);
			float power;
			if (level < 10)
				power = def.fDamage * (level + 1);
			else
				power = def.fDamage * 10.0f + (level - 9) * def.fDamage * 0.111111f;
			vec4 rootVel;
			rootVel.v = 0;
			SpawnMoby_6295s(pMoby, (int)def.fModifier, rootVel, 0.16666667f, power, 0x800,
							def.sFXtimer - (def.sFXtimer >> 2), def.sFXtimer + (def.sFXtimer >> 2), 6);
		}
		if (pHero && pVar->postFXflags == 2) {
			int level = GetGadgetLevel(pHero->pGadgetBox, 6);
			float power;
			if (level < 10)
				power = (level + 1) * 3.0f;
			else
				power = (level - 9) * 0.333333f + 30.0f;
			if (g_gameType == 1)
				power = 10.0f;
			SpawnMoby_8374(pMoby->pos, pVar->vel, pVar->reticuleNormal, pHero, pVar->randSeed, power, 6);
		} else if (pHero && pVar->postFXflags == 4) {
			Sticky_StuckState(pMoby, pVar->stickVars, -1, 0x10, false);
			SpawnMoby_9456(pMoby, pHero, &pVar->stickVars, 6, pVar->stickVars.pTarget != 0);
		} else {
			vec4 zero;
			zero.v = 0;
			if (__builtin_fabsf(((volatile vec4f *)&pMoby->pos)->z - ((volatile vec4f *)&groundHeight)->z) <
				2.0f)
				M4249_ImpactFX(pMoby, zero, up);
			else if (!pVar->bomber)
				M4249_ImpactFX(pMoby, zero, up);
		}
	}
	pMoby->subState = 0;
	sound_MobyPlay(2, 0, pMoby);
	if (pHero) {
		s128 cameraPos = pHero->camPos.v;
		float d = mineFlatLength(vecSub3Free(pMoby->pos.v, cameraPos));
		if (d <= 20.0f && pHero->isLocal) {
			mineGetCamera(pHero)->shake.strength = d < 8.0f ? 0.55f - d * 0.0225f : 0.100000024f;
			mineGetCamera(pHero)->shake.time = 0x41;
			mineGetCamera(pHero)->shake.div = 0;
		}
	}
	if (InLauncher != 2 && pHero)
		mineSend(pMoby, pHero, pVar, InLauncher);
	pMoby->scale *= 1.75f;
	vec4 momentum;
	momentum.v = 0;
	MB_BlowCorn(pMoby, 3, momentum, 3.0f, 6.0f, 3.0f, 6.0f, 0xff, -1.0f, -1.0f, 0xb4, false, 0, 0x23, 1.0f, 0,
				3, 1.0f, 0, 0);

	if (pHero)
		MB_DeleteMobyFromDynamicGroup(pMoby, ((mineList_t *)(pathData + 0x3f8))[pHero->mpIndex].indices);
	else if ((u16)pVar->pUserIdx < 10)
		MB_DeleteMobyFromDynamicGroup(pMoby, ((mineList_t *)(pathData + 0x3f8))[pVar->pUserIdx].indices);
	M4249_Death(pMoby);
}

static inline void mineSurfaceNormalize(s128 *unit)
{
	s128 saved[2];
	register s128 prod __asm__("vf2"), sum __asm__("vf2");
	register s128 one __asm__("vf1");
	int q, acc;
	register s128 input __asm__("vf1") = *unit;
	VU0_OP("vmul.xyzw %0,%1,%1" : "=j"(prod) : "j"(input));
	VU0_OP("vadday.x ACC,%1,%1y" : "=l"(acc) : "j"(prod));
	one = vecOneFree();
	VU0_OP("vmaddz.x %0,%1,%2z" : "=j"(sum) : "j"(one), "j"(prod), "l"(acc));
	saved[0] = sum;
	VU0_OP("vrsqrt Q,vf0w,%1x" : "=h"(q) : "j"(sum));
	if (vecBitsFree(saved[0])) {
		VU0_ASM("vwaitq" : : "h"(q));
		s128 r = *unit;
		VU0_OP("vmulq.xyz %0,%0,Q" : "+j"(r), "=h"(q) : "1"(q));
		*unit = r;
	} else {
		*unit = saved[1] = vecZero3Free();
	}
}

static inline s128 mineSurfaceUnit(s128 v)
{
	s128 r = v;
	mineSurfaceNormalize(&r);
	return r;
}

static inline void mineUpNormalize(s128 *unit)
{
	s128 saved[2];
	register s128 prod __asm__("vf1"), sum __asm__("vf1");
	register s128 one __asm__("vf4");
	int q, acc;
	register s128 input __asm__("vf4") = *unit;
	VU0_OP("vmul.xyzw %0,%1,%1" : "=j"(prod) : "j"(input));
	VU0_OP("vadday.x ACC,%1,%1y" : "=l"(acc) : "j"(prod));
	one = vecOneFree();
	VU0_OP("vmaddz.x %0,%1,%2z" : "=j"(sum) : "j"(one), "j"(prod), "l"(acc));
	saved[0] = sum;
	VU0_OP("vrsqrt Q,vf0w,%1x" : "=h"(q) : "j"(sum));
	if (vecBitsFree(saved[0])) {
		VU0_ASM("vwaitq" : : "h"(q));
		s128 r = *unit;
		VU0_OP("vmulq.xyz %0,%0,Q" : "+j"(r), "=h"(q) : "1"(q));
		*unit = r;
	} else {
		*unit = saved[1] = vecZero3Free();
	}
}

static inline s128 mineUpUnit(s128 v)
{
	s128 r = v;
	mineUpNormalize(&r);
	return r;
}

static inline s128 mineFall(const s128 &input, float length, s128 one)
{
	s128 saved[2];

	register s128 v __asm__("vf5") = input;
	int bitsLength;
	FLOAT_BITS_REG(bitsLength, length);
	s128 scale;
	register s128 r __asm__("vf4") = v;
	s128 sum = mineLengthSquared(r, one);
	int q;
	/* One source line keeps the SN assembler division padding at one nop. */
	VU0_OP("qmtc2.ni %1, %0" : "=j"(scale) : "r"(bitsLength)); VU0_OP("vrsqrt Q, %1x, %2x" : "=h"(q) : "j"(scale), "j"(sum));
	saved[0] = sum;
	if (vecBitsFree(sum)) {
		VU0_ASM("vwaitq" : : "h"(q));
		r = qScale3Free(v);
	} else {
		r = vecClear3Free(input);
	}
	return r;
}

static inline s128 mineResizeStep(s128 input, float length)
{
	s128 saved[2];
	s128 one = vecOneFree();
	s128 v;
	int bitsLength;
	FLOAT_BITS_REG(bitsLength, length);
	s128 scale;
	s128 r = input;
	s128 sum = mineLengthSquared(r, one);
	int q;
	VU0_OP("qmtc2.ni %1, %0" : "=j"(scale) : "r"(bitsLength)); VU0_OP("vmove.xyzw %0,%1" : "=j"(v) : "j"(r)); VU0_OP("vrsqrt Q, %1x, %2x" : "=h"(q) : "j"(scale), "j"(sum));
	saved[0] = sum;
	if (vecBitsFree(sum)) {
		VU0_ASM("vwaitq" : : "h"(q));
		register s128 res __asm__("vf1") = v;
		VU0_OP("vmulq.xyz %0,%0,Q" : "+j"(res) : "h"(q));
		return res;
	} else {
		register s128 res __asm__("vf1") = r;
		VU0_OP("vsub.xyz %0,vf0,vf0" : "+j"(res));
		return res;
	}
	return r;
}

static inline s128 mineBobLift(const s128 &input, float length)
{
	s128 saved[2];
	s128 other = input;
	s128 one = vecOneFree();
	register s128 v __asm__("vf3") = input;
	int bitsLength;
	FLOAT_BITS_REG(bitsLength, length);
	s128 scale;
	register s128 r __asm__("vf1") = v;
	int acc;
	s128 prod = vecProductFree(v, other);
	VU0_OP("vadday.x ACC,%1,%1y" : "=l"(acc) : "j"(prod));
	s128 sum;
	VU0_OP("vmaddz.x %0,%1,%2z" : "=j"(sum) : "j"(one), "j"(prod), "l"(acc));
	int q;
	/* One source line keeps the SN assembler division padding at one nop. */
	VU0_OP("qmtc2.ni %1, %0" : "=j"(scale) : "r"(bitsLength)); VU0_OP("vrsqrt Q, %1x, %2x" : "=h"(q) : "j"(scale), "j"(sum));
	saved[0] = sum;
	if (vecBitsFree(sum)) {
		VU0_ASM("vwaitq" : : "h"(q));
		r = qScale3Free(v);
	} else {
		r = vecClear3Free(input);
	}
	return r;
}

static inline s128 mineStepLift(const s128 &input, float length)
{
	s128 saved[2];
	s128 one = vecOneFree();
	register s128 v __asm__("vf1") = input;
	int bitsLength;
	FLOAT_BITS_REG(bitsLength, length);
	s128 scale;
	register s128 r __asm__("vf1") = v;
	s128 sum = mineLengthSquared(r, one);
	int q;
	/* One source line keeps the SN assembler division padding at one nop. */
	VU0_OP("qmtc2.ni %1, %0" : "=j"(scale) : "r"(bitsLength)); VU0_OP("vrsqrt Q, %1x, %2x" : "=h"(q) : "j"(scale), "j"(sum));
	saved[0] = sum;
	if (vecBitsFree(sum)) {
		VU0_ASM("vwaitq" : : "h"(q));
		r = qScale3Free(v);
	} else {
		r = vecClear3Free(input);
	}
	return r;
}

extern vec4 CollOutputIP;
extern vec4 CollOutputPush;
static inline void mineStartNormalize(s128 *unit, s128 *saved)
{
	s128 prod, sum;
	int q, acc;
	prod = vecProductFree(*unit, *unit);
	VU0_OP("vadday.x ACC,%1,%1y" : "=l"(acc) : "j"(prod));
	VU0_OP("vmaddz.x %0,%1,%2z" : "=j"(sum) : "j"(vecOneFree()), "j"(prod), "l"(acc));
	saved[0] = sum;
	VU0_OP("vrsqrt Q,vf0w,%1x" : "=h"(q) : "j"(sum));
	if (vecBitsFree(saved[0])) {
		VU0_ASM("vwaitq" : : "h"(q));
		s128 r = *unit;
		VU0_OP("vmulq.xyz %0,%0,Q" : "+j"(r), "=h"(q) : "1"(q));
		*unit = r;
	} else {
		*unit = saved[1] = vecZero3Free();
	}
}

static inline s128 mineStartUnit(s128 v, s128 *saved)
{
	s128 r = v;
	mineStartNormalize(&r, saved);
	return r;
}

extern tNW_Info g_nwInfo;
extern int Level;
extern int worldUpdateTime;
extern int kGidObjectTypeMask;
extern int kGidObjectTypeShift;
extern moby *MobyTargetableList[];
extern moby *CollMobyList[];
extern COLL_DAM_OUT CollDamage[];
extern void *pRegistered_PostDraws;
void MB_GhostMe(moby *);
int NumModActive(GadgetBox *, int, int);
int GetGadgetLevel(GadgetBox *, int);
int FastDecTimer(int &);
int FastDecTimer___dupe2(short &);
float FastSin(float);
float FastArcTan(float, float);
int FastTweenColor(int, int, float);
void ShadowVolume_Fire(fxSpawningInterface_t *, moby *, vec4, int, float, int, int);
COLL_DAM_OUT *_MB_damage(moby *, int, int);
Guber *GB_GetDamager(moby *);
modPostFXDef_t &GetModPostFXDefDirectly(int);
void Sticky_StickingState(moby *, stickVars_t &, short, int, int, int, bool);
void Sticky_StuckState(moby *, stickVars_t &, short, int, bool);
bool WPN_MP_AddGravity(vec4 &, vec4 &, vec4 &, float, bool);
float CollWaterHeight(vec4, vec4 *);
part *SpawnPart_034(vec4 &, vec4 &, float, float, int);
part *SpawnPart_035(vec4 &, vec4 &, int, int);
void WPN_TurnOnHoloShields(int);
void WPN_TurnOffHoloShields();
void CollDamageMobyDirect(moby *, collDamIn_t &);
int CollHotspot();
void WaterTile_PutDrop(WaterTile *, int, float, float, float, float, int);
moby *SpawnMoby_775(vec4 &, float, float, char, char);
float GetGroundZNoWater(vec4);
int CollSphere_Fix(vec4 *, int, moby *, float);
float Delt(float &, float, float);
int MB_TrackMoby_OneFrame(moby *, moby *, vec4, vec4f &, vec4 &, vec4f &);
void sound_Kill(int);
int IsMobyPlayingSound(moby *, short);
void SetCollDamIn(collDamIn_t &, moby *, int, float, vec4);
void MB_SwingMotion(moby *, float &, float &, float, float, float);
float MB_WrapRot(float);
void AddGravity(Hero *, vec4 &, vec4 &, float);
int NetSendApplicationMessage(u8, HDME, int, u32, int, const void *);
void MB_DeleteMobyFromDynamicGroup(moby *, short *);
void RegisterDrawFunction(void *&, void (*)(moby *), moby *);
void MB_RegisterLameShadow(moby *, float, float);

static inline float mineDot(s128 a, s128 b)
{
	s128 saved[1];
	s128 v = vecProductFree(a, b);
	int acc;
	VU0_OP("vadday.x ACC, %1, %1y" : "=l"(acc) : "j"(v));
	s128 sum;
	VU0_OP("vmaddz.x %0, %1, %2z" : "=j"(sum) : "j"(vecOneFree()), "j"(v), "l"(acc));
	saved[0] = sum;
	return vecXFloatVu(saved[0]);
}

static inline float mineSqrt(s128 sum)
{
	s128 saved[2];
	saved[0] = sum;
	int q;
	VU0_OP("vsqrt Q, %1x" : "=h"(q) : "j"(sum));
	VU0_ASM("vwaitq" : : "h"(q));
	VU0_OP("vaddq.x %0, vf0, Q" : "=j"(saved[1]) : "h"(q));
	return vecXFloatVu(saved[1]);
}

static inline float mineXYLength(s128 a)
{
	s128 prod = vecSquareFree(a);
	VU0_OP("vaddy.x %0, %0, %0y" : "+j"(prod));
	return mineSqrt(prod);
}

static inline s128 mineUpdateCross(s128 dst, s128 a, s128 b)
{
	int acc;
	VU0_OP("vopmula.xyz ACC, %1, %2" : "=l"(acc) : "j"(a), "j"(b));
	VU0_OP("vopmsub.xyz %0, %2, %3" : "+j"(dst) : "l"(acc), "j"(b), "j"(a));
	return dst;
}

static inline s128 mineAxis()
{
	s128 saved[1];
	saved[0] = vecUnitX();
	return saved[0];
}

static inline s128 mineSinCos(float angle)
{
	s128 result;
	FLOAT_BITS_REG(result, angle);
	register s128 arg __asm__("vf15") = vecFromBitsFree(result);
	VU0_OP("vcallms %2\n\tqmfc2.i %0, %1" : "=r"(result), "+j"(arg) : "i"(VU0_SIN_COS));
	return result;
}

static inline void mineTilt(moby *m, s128 normal, float step, s128 up)
{
	float sc[2];
	s128 pair = mineSinCos(m->rot.z);
	sc[0] = vecLowFloat(pair);
	sc[1] = vecLowFloat(wordsYzxFree(pair));
	float x = vecXFloat(normal);
	float y = vecYFloat(normal);
	float z = vecZFloat(normal);
	mineSetXYZ(up, wordsJoinXyZw(floatsJoinXy(x * sc[1] + y * sc[0], y * sc[1] - x * sc[0]), floatsJoinZ0(z)));
	x = vecXFloat(up);
	y = vecYFloat(up);
	z = vecZFloat(up);
	m->rot.x = mpFlockRotateAngTowardAng(m->rot.x, -FastArcTan(fastSqrt(x * x + z * z), y), step);
	m->rot.y = mpFlockRotateAngTowardAng(m->rot.y, FastArcTan(z, x), step);
}

static inline COLL_DAM_OUT *mineHit(moby *m, int mask)
{
	if (m->collDamage == 0xff || CollDamage[m->collDamage].pMoby != m)
		return 0;
	return _MB_damage(m, mask, 0);
}

static inline Hero *mineHero(moby *m)
{
	Guber *obj = GetObject(m);
	if (obj && ((obj->UID & kGidObjectTypeMask) >> kGidObjectTypeShift) == 0)
		return (Hero *)obj;
	return 0;
}

static inline void mineKillSound(moby *m, update4249_t *p)
{
	SoundData *s = sound_GetChannelFromHandle(p->soundChannel);
	if (s && m == s->pMoby && s->status) {
		sound_Kill(p->soundChannel);
		p->soundChannel = -1;
	}
}

static inline void mineResetColor(moby *m, update4249_t *p)
{
	m->glow_rgba = p->original_glow_rgba;
	if (p->level10 == 2)
		m->glow_rgba = MB_Level99ColorTimeBased(0x80);
}

static inline void mineRaiseSpeed(update4249_t *p, float rate, float limit)
{
	p->speed += rate;
	if (p->speed > limit)
		p->speed = limit;
}

static inline int mineLoose(int mat)
{
	switch (mat) {
	case 0:
	case 1:
	case 3:
	case 4:
	case 5:
	case 6:
	case 8:
	case 11:
	case 12:
	case 13:
		return 1;
	}
	return 0;
}

static inline int mineAttackable(moby *m, Hero *h) { return M4249_IsMobyAnEnemy(h->mpTeam, m, 0); }

static inline void mineApplyMods(collDamIn_t &damage, Hero *h)
{
	int mods = h ? NumModActive(h->pGadgetBox, 6, 4) : 0;
	if (mods > 0) {
		damage.damageFlags |= 0x20;
		damage.damageStrength += mods;
		damage.momentum.v = vecScale3Free(damage.momentum.v, wordsFromFloat(mods * mineImpactScale + 1.0f));
	}
}

void UpdateMoby_4249_mine(moby *) __asm__("FUN_00417038");
/* Not byte-exact yet: 62 instruction words differ (scheduling, register allocation and equivalent branches). */
GAME_SECTION(FUN_00417038)
void UpdateMoby_4249_mine(moby *pMoby)
{
	update4249_t *p = (update4249_t *)pMoby->pVar;
	Hero *h;
	TrackVars *moving;
	int lineHit;
	vec4 dir, previous, hover;
	float tiltStep;
	float fade;

	if (!p->level10) {
		if (g_gameType != 1 || pMoby->state)
			pMoby->alpha = 0x80;
	} else {
		pMoby->alpha = 0x60;
		pMoby->modeBits |= 0xa00;
		MB_GhostMe(pMoby);
		if (p->level10 == 2)
			pMoby->glow_rgba = MB_Level99ColorTimeBased(0x80);
	}
	fade = 0.0f;
	moving = 0;
	if ((u16)p->pUserIdx >= 10) {
		DeleteMoby(pMoby);
		return;
	}
	h = GB_GetHeroFromPlayerIndex(p->pUserIdx);
	if (!h || !h->pMoby || h->pMoby->state == 0xfe || h->pMoby->state == 0xfd ||
		pMoby->pParent->oClass != h->pMoby->oClass || pMoby->pParent != h->pMoby) {
		M4249_Detonate(pMoby, h, 0);
		return;
	}

	if (!pMoby->state) {
		p->fQuadTimer = h->timers.damageMuliplierTimer;
		p->fPrimaryDamage = GetGadgetDamage(h->pGadgetBox, 6, 0, (int)h->damageMultipler);
		if (p->fPrimaryDamage == 0.0f)
			p->fPrimaryDamage = GetGadgetDamageDirectly(6, 0, 0, 1);
		p->fSecondaryDamage = GetGadgetDamage(h->pGadgetBox, 6, 1, (int)h->damageMultipler);
		if (p->fSecondaryDamage == 0.0f)
			p->fSecondaryDamage = GetGadgetDamageDirectly(6, 0, 1, 1);
		p->damageFlags = 0;
		if (GetActivePostFXMod(h->pGadgetBox, 6) == 3)
			p->damageFlags |= 0x800000;
		if (GetActivePostFXMod(h->pGadgetBox, 6) == 7)
			p->damageFlags |= 0x80;
		if (GetActivePostFXMod(h->pGadgetBox, 6) == 8)
			p->damageFlags |= 0x40;
		if (GetActivePostFXMod(h->pGadgetBox, 6) == 6)
			p->damageFlags |= 0x100;
		if (GetActivePostFXMod(h->pGadgetBox, 6) == 5)
			p->damageFlags |= 0x400;
		p->postFXflags = 0;
		if (GetActivePostFXMod(h->pGadgetBox, 6) == 1)
			p->postFXflags = 2;
		if (GetActivePostFXMod(h->pGadgetBox, 6) == 4)
			p->postFXflags = 0x10;
		if (GetActivePostFXMod(h->pGadgetBox, 6) == 2)
			p->postFXflags = 4;
		if (g_gameType == 1)
			pMoby->collData = 0;
	} else {
		if (g_gameType == 1)
			pMoby->collData = (int *)pMoby->pClass->collision;
		if ((float)p->fQuadTimer > 0.0f && FastDecTimer(p->fQuadTimer) == 2) {
			p->fPrimaryDamage *= 0.25f;
			p->fSecondaryDamage *= 0.25f;
		}
	}
	if ((float)p->fQuadTimer > 0.0f) {
		vec4 kick;
		s128 xy;
		int x;
		MMI_OP("li %1, 0\n\tpextlw %0, $0, %1" : "=r"(xy), "=&r"(x));
		kick.v = wordsJoinXyZwOrZero(xy, 0);
		ShadowVolume_Fire(&FXSpawn, pMoby, kick, 0xffff, 0.6f, pMoby->glow_rgba, 0);
	}

	COLL_DAM_OUT *hit = mineHit(pMoby, 0xfffffff);
	if (hit && (!hit->pDamager || (hit->pDamager->oClass != 0x268b && hit->pDamager->oClass != 0x1099)) &&
		pMoby->state) {
		bool detonate = true;
		if (hit->pDamager) {
			Guber *obj = GB_GetDamager(hit->pDamager);
			if (obj && hit->pDamager->oClass != 0x23fa && ((mineTeamTest_t *)obj->__vtable)[7](obj, h->mpTeam))
				detonate = 0;
		}
		if (detonate) {
			if (g_gameType == 1)
				p->smallExplode = 1;
			M4249_SetStateDetonate(pMoby, h, 0);
		}
	}
	pMoby->collDamage = 0xff;
	typedef union minePhase {
		/* 0x00 */ s128 saved[2];
		/* 0x00 */ modPostFXDef_t mod;
		/* 0x00 */ collDamIn_t damage;
	} minePhase_t;
	minePhase_t phase;
	if (pMoby->state == 0x20) {
		moby *attached = p->stickVars.pTarget;
		if (!attached || attached->state == 0xfe || attached->state == 0xfd || !MB_GetMoveVars_2(attached) ||
			(MB_GetMoveVars_2(p->stickVars.pTarget)->internalFlags & 0x100)) {
			MB_setState(pMoby, 0x80, -1);
		} else {
			phase.mod = GetModPostFXDefDirectly(2);
			Sticky_StickingState(pMoby, p->stickVars, phase.mod.sFXtimer, 0x10, 0x40, 0x80, true);
		}
		if (pMoby->state == 0x80)
			M4249_Detonate(pMoby, h, 0);
		return;
	}
	if (pMoby && h && pMoby->state == 0x40) {
		moby *attached = p->stickVars.pTarget;
		if (!attached || attached->state == 0xfe || attached->state == 0xfd || !MB_GetMoveVars_2(attached) ||
			(MB_GetMoveVars_2(p->stickVars.pTarget)->internalFlags & 0x100) ||
			(p->stickVars.pTarget->modeBits & 1)) {
			MB_setState(pMoby, 0x80, -1);
		} else {
			phase.mod = GetModPostFXDefDirectly(2);
			Sticky_StuckState(pMoby, p->stickVars, phase.mod.sFXtimer, 0x80, true);
		}
		if (pMoby->state == 0x80)
			M4249_Detonate(pMoby, h, 0);
		return;
	}

	{
		register s128 start __asm__("vf2") = p->reticuleNormal.v;
		dir.v = mineStartUnit(start, phase.saved);
	}
	if (h && !pMoby->state &&
		(h->hideWeapon || h->pMoby->alpha < 0x40 || h->hitPoints <= 0.0f ||
		 (float)h->timers.postTeleportTimer > 0.0f))
		pMoby->modeBits |= 0x41;
	else
		pMoby->modeBits &= ~0x41;
	if (!h || (!(h->gadgets[0].pMoby &&
				 (h->gadgets[0].pMoby->oClass == 0x1098 || h->gadgets[0].pMoby->oClass == 0x2094)) &&
			   !pMoby->state)) {
		M4249_Death(pMoby);
		return;
	}
	if (!pMoby->state) {
		if (!h->gadgets[0].pMoby ||
			(h->gadgets[0].pMoby->oClass != 0x1098 && h->gadgets[0].pMoby->oClass != 0x2094))
			M4249_Death(pMoby);
		return;
	}

	vec4 *position = &pMoby->pos;
	pMoby->modeBits &= ~0x100;
	previous = pMoby->pos;
	if (!(pMoby->state & 4)) {
		if (!p->inWater) {
			if (WPN_MP_AddGravity(p->reticuleNormal, *position, p->vel, 0.0032777779f, p->reticuleFlags == -1))
				p->reticuleFlags = -1;
			else
				p->reticuleFlags = 1;
			{
				s128 before = pMoby->pos.v;
				pMoby->pos.v = vecAdd3Free(p->vel.v, before);
			}
		} else {
			p->vel.v = vecSubZFree(p->vel.v, WORDS_CONST_X(0x398eb90d));
			if (!MB_rand(5)) {
				vec4 up;
				float height = CollWaterHeight(pMoby->pos, &up);
				up.v = vecScale3Free(p->vel.v, WORDS_CONST_FLOAT_X(0.25f));
				SpawnPart_034(*position, up, MB_randRange(0.05f, 0.1f) * 210000.0f, height, 0x88a0a0a0);
			}
		}
	}

	vec4 up, side;
	vec4 *currentPosition = &pMoby->pos;
	phase.damage.pMoby = pMoby;
	phase.damage.damageFlags = p->damageFlags | 0x81801;
	phase.damage.damageHp = p->fPrimaryDamage;
	phase.damage.flags = 1;
	phase.damage.momentum = p->vel;
	if (p->reticuleFlags == -1) {
		register s128 init __asm__("vf4") = p->reticuleNormal.v;
		up.v = mineUpUnit(init);
	} else
		up.v = mineAxis();
	mineUnit(phase.damage.momentum.v);
	side.v = mineUnit(mineUpdateCross(up.v, phase.damage.momentum.v, up.v));
	phase.damage.momentum.v = mineUnit(mineUpdateCross(side.v, up.v, side.v));
	phase.damage.momentum.v = vecAdd3Free(phase.damage.momentum.v, up.v);
	register s128 raw __asm__("$3");
	raw = WORDS_CONST_X(0x45afdf66);
	register u64 zw __asm__("$2") = (u64)raw << 32;
	s128 w;
	MMI_OP("pcpyld %0,%1,$0" : "=r"(w) : "r"(zw));
	phase.damage.momentum.v = vecCopyWFree(phase.damage.momentum.v, w);
	phase.damage.damageClass = 2;
	phase.damage.damageStrength = GadgetBox::GetGadgetDef(6, 0).knockback;
	if (g_gameType == 1)
		phase.damage.damageStrength = 3;
	phase.damage.damageIndex = pMoby->oClass;
	{
		int mods = h ? NumModActive(h->pGadgetBox, 6, 4) : 0;
		if (mods > 0) {
			phase.damage.damageFlags |= 0x20;
			phase.damage.damageStrength += mods;
			phase.damage.momentum.v =
				vecScale3Free(phase.damage.momentum.v, wordsFromFloat(mods * mineImpactScale + 1.0f));
		}
	}

	if ((pMoby->state & 4) || p->timer < 210) {
		vec4 lift;
		if (p->reticuleFlags == -1)
			hover = p->reticuleNormal;
		else
			hover.v = mineAxis();
		lift.v = mineStepLift(hover.v, 0.7f);
		hover = lift;
		{
			register float duration __asm__("$f3") = 6.0f;
			register float elapsed __asm__("$f1") = (float)(mineFrameTime[0] - (int)p->landTime);
			register float t __asm__("$f20") = elapsed / duration;
			t = t <? 1.0f;
			fade = t >? 0.0f;
		}
		hover.v = mineBobLift(hover.v, p->bobAmp * FastSin(p->bobAng) * fade);
		hover.v = vecAdd3Free(lift.v, hover.v);
		pMoby->pos.v = vecSub3Free(pMoby->pos.v, hover.v);
	} else {
		vecStoreZero(hover.v);
	}
	lineHit = 0;
	if (g_gameType == 1)
		WPN_TurnOnHoloShields(h->mpTeam);
	if (!(pMoby->state & 4)) {
		lineHit = CollLine_Fix(&previous, currentPosition, 0, pMoby, 0);
		if (!(CollOutput.pMoby &&
			  ((CollOutput.pMoby->oClass == pMoby->oClass && CollOutput.pMoby != p->pMineArcMoby) ||
			   mineAttackable(CollOutput.pMoby, h))))
			lineHit = CollLine_Fix(&previous, currentPosition, M4249_LEVEL_COLL_FLAGS, pMoby, 0);
		if (lineHit)
			pMoby->modeBits |= 0x4000;
		pMoby->pos.v = vecAdd3Free(pMoby->pos.v, hover.v);
	}
	if (g_gameType == 1)
		WPN_TurnOffHoloShields();

	if (!(pMoby->state & 4)) {
		if (lineHit) {
			int canDamage = mineAttackable(CollOutput.pMoby, h) != 0;
			if (canDamage) {
				float distance = mineLength(vecSub3Free(CollOutput.pMoby->pos.v, pMoby->pos.v));
				float range = 6.0f;
				phase.damage.damageHp =
					p->fSecondaryDamage +
					(range - distance) / range * (p->fPrimaryDamage - p->fSecondaryDamage);
				if (phase.damage.damageHp > 0.0f && GetActivePostFXMod(h->pGadgetBox, 6) != 2)
					CollDamageMobyDirect(CollOutput.pMoby, phase.damage);
			}
			vec4 incoming = p->vel;
			float vz;
			if (CollHotspot() == 2)
				vz = mineDot(p->vel.v, mineUnit(CollOutputNormal.v));
			else
				vz = vecZFloat(incoming.v);

			if (!p->inWater && CollHotspot() == 0 && vz < 0.0f) {
				vec4 splash, drop;
				WaterTile_PutDrop(WaterTiles, WaterTileCnt, vecXFloat(pMoby->pos.v), vecYFloat(pMoby->pos.v),
								  0.5f, -0.35f, 1);
				s128 stopped;
				VU0_OP("qmtc2.ni $0, %0" : "=j"(stopped));
				p->vel.v = stopped;
				p->inWater = 1;
				p->vel.v = vecSetZFree(p->vel.v, WORDS_CONST_X(0xbcccccce));
				splash = pMoby->pos;
				splash.v = vecCopyZFree(splash.v, CollOutputIP.v);
				moby *ring = SpawnMoby_775(splash, 2.0f, 1.025f, 3, 0);
				if (ring)
					ring->alpha = 0x70;
				for (int i = 0; i < 16; ++i) {
					float angle = MB_randRot();
					float speed = MB_randRange(0.0f, 0.0500000045f);
					s128 sc = mineSinCos(angle);

					float pair[2];
					pair[0] = vecLowFloat(sc);
					pair[1] = vecLowFloat(wordsYzxFree(sc));
					float y = pair[0] * speed;
					float x = pair[1] * speed;

					float vz = MB_randRange(0.0500000045f, 0.10833334f);
					u64 xy = floatsJoinXFirst(x, y);
					s128 zw;
					MMI_OP("pextlw %0,$0,%1" : "=r"(zw) : "r"(vz));
					drop.v = WORDS_JOIN_XY_ZW(xy, zw);
					int life = MB_randRangeInt(90, 120);
					SpawnPart_035(splash, drop, MB_rand(2), life);
				}
			} else if (p->inWater || CollHotspot() != 0) {
				if (CollOutput.pMoby && canDamage && CollOutput.pMoby->oClass != pMoby->oClass && h &&
					CollOutput.pMoby != h->pMoby) {
					M4249_SetStateDetonate(pMoby, h, CollOutput.pMoby);
					if (pMoby->state != 1) {
						pMoby->pos = CollOutput.ip;
						Hero *player = mineHero(pMoby);
						if (!player || !player->gravityType)
							minePutZ(&pMoby->pos.v, GetGroundZ(pMoby->pos, 0, 0.5f, 0, 32.0f));
						pMoby->pos.v = vecAdd3Free(pMoby->pos.v, hover.v);
					}
				} else if (CollOutput.pMoby && CollOutput.pMoby->oClass == pMoby->oClass) {
					/* The tilt calculation replaces XYZ and never consumes the scratch W lane. */
					s128 arcTilt;
					register vec4 *bounce __asm__("$6") = &CollOutput.normal;
					CollOutput.normal.v = vecSub3Free(pMoby->pos.v, CollOutput.pMoby->pos.v);
					if (g_gameType != 1 && p->mineArcTimer && p->pMineArcMoby &&
						p->pMineArcMoby->oClass == pMoby->oClass && p->pMineArcMoby->state != 0xfe &&
						p->pMineArcMoby->state != 0xfd) {
						bounce->v = mineUnit(CollOutput.normal.v);
						p->vel.v = VecReflect3(p->vel.v, CollOutputNormal.v);
						p->vel.v = vecScale3Free(p->vel.v, WORDS_CONST_FLOAT_X(0.4f));
						vec4 away = MB_RandomizeVector(1.0f);
						away.v = vecSetZFree(away.v, wordsFromFloat(MB_randRange(0.3f, 0.5f)));
						float speed = MB_randRange(0.0500000045f, 0.083333336f);
						away.v = mineSpread(away.v, speed);
						p->vel.v = vecAdd3Free(p->vel.v, away.v);
					} else {
						register s128 nv __asm__("vf1") = CollOutputNormal.v;
						bounce->v = mineSurfaceUnit(nv);
						p->vel.v = VecReflect3(p->vel.v, CollOutputNormal.v);
						p->vel.v = vecScale3Free(p->vel.v, WORDS_CONST_FLOAT_X(0.4f));
					}
					vec4 *norm = &CollOutputNormal;
					tiltStep = 0.05235988f;
					mineTilt(pMoby, norm->v, tiltStep, arcTilt);
					pMoby->pos = previous;
					M4249_FX_InitLightning(pMoby);
					p->pMineArcMoby =
						((COLLOUTPUT *)((u8 *)norm - ((u8 *)&CollOutput.normal - (u8 *)&CollOutput)))->pMoby;
					p->mineArcTimer = MB_randRangeInt(10, 25);
				} else if ((CollOutput.pMoby && h && CollOutput.pMoby != h->pMoby) || CollOutput.poly > 0) {
					int loose = mineLoose(CollHotspot());
					if (p->inWater || loose) {
						M4249_SetStateDetonate(pMoby, h, CollOutput.pMoby);
						pMoby->pos = CollOutput.ip;
						pMoby->pos.v = vecAdd3Free(pMoby->pos.v, hover.v);
						mineSpread(VecReflect3(p->vel.v, CollOutput.normal.v), 0.033333335f);
						dir.v = mineUnit(CollOutputNormal.v);
					} else {
						s128 groundTilt;
						vec4 ground, push, normal, moved;
						ground = CollOutput.ip;
						if (CollOutput.pMoby)
							moving = MB_getTrackVars(CollOutput.pMoby);
						pMoby->pos = CollOutput.ip;
						moved.v = mineResize(CollOutput.normal.v, 0.0026944445f);
						push = moved;
						pMoby->pos.v = vecAdd3Free(pMoby->pos.v, moved.v);
						{
							register s128 velocity __asm__("vf2") = VecReflect3(p->vel.v, CollOutputNormal.v);
							p->vel.v = velocity;
							register s128 scale __asm__("vf1") = WORDS_CONST_FLOAT_X(0.6f);
							VU0_OP("vmulx.xyz %0, %0, %1x" : "+j"(velocity) : "j"(scale));
							p->vel.v = velocity;
						}
						register s128 normalIn __asm__("vf1") = CollOutputNormal.v;
						normal.v = mineUnit(normalIn);
						float facing = mineDot(normal.v, dir.v);
						if (CollHotspot() == 2) {
							p->reticuleNormal.v = mineResize(CollOutputNormal.v, 0.0032777779f);
							s128 one;
							VU0_OP("vmaxw.xyzw %0, vf0, vf0w" : "=j"(one));
							float fall = mineDot(p->vel.v, normal.v) * 0.5f;
							moved.v = mineFall(CollOutputNormal.v, -fall, one);
							p->vel.v = vecAdd3Free(p->vel.v, moved.v);
							if (p->bobAmp == 0.0f) {
								p->bobAmp = fall * 4.0f;
								p->bobAng = vz > 0.0f ? 0.7853982f : -2.3561945f;
								p->landTime = mineFrameTime[0];
							}
						} else {
							p->vel.v = vecMulZFree(p->vel.v, WORDS_CONST_FLOAT_X(0.5f));
							if (p->bobAmp == 0.0f) {
								p->bobAmp = __builtin_fabsf(vecZFloat(incoming.v)) * 2.0f;
								float angle = -2.3561945f;
								if (vecZFloat(incoming.v) > 0.0f)
									angle = 0.7853982f;
								p->bobAng = angle;
								p->landTime = mineFrameTime[0];
							}
						}
						register int sticking __asm__("$21") = 0;
						if (facing > 0.70700002f && vz < 0.0f) {
							if (CollHotspot() == 2) {
								vec4 landing;
								M4249_GetGround(pMoby, landing, *currentPosition);
								if (mineDot(vecSub3Free(landing.v, pMoby->pos.v), normal.v) > 0.0f)
									pMoby->pos = landing;
								moved.v = mineResize(CollOutputNormal.v, mineDot(p->vel.v, normal.v) * -2.0f);
								p->vel.v = vecAdd3Free(p->vel.v, moved.v);
								sticking = 1;
							} else {
								float z = GetGroundZ(pMoby->pos, 0, 0.5f, 0, 32.0f);
								if (Level == 0x30)
									z = GetGroundZNoWater(pMoby->pos);

								register s128 point __asm__("vf2") = pMoby->pos.v;
								register float zBits __asm__("$3") = z;
								register s128 height __asm__("vf1");
								VU0_OP("qmtc2.ni %1,%0" : "=j"(height) : "r"(wordsFromFloat(zBits)));
								register s128 flip __asm__("$3");
								WORDS_CONST_X_ORDERED(flip, 0xbf800000);
								VU0_ASM("vmaxx.z %0,%0,%1x" : "+j"(point) : "j"(height));
								pMoby->pos.v = point;
								register s128 dir __asm__("vf2");
								VU0_OP("qmtc2.ni %1,%0" : "=j"(dir) : "r"(flip));
								s128 vel = p->vel.v;
								VU0_OP("vmulx.z %0,%0,%1x" : "+j"(vel) : "j"(dir));
								p->vel.v = vel;
							}
							if (mineLength(p->vel.v) < 0.008333334f || moving) {
								vecStoreZero(p->vel.v);
								pMoby->updateDist = 0x40;
								pMoby->state |= 4;
								int count = CollMobysSphere_Fix(*currentPosition, 0.35f, M4249_LEVEL_COLL_FLAGS,
																pMoby, 0);
								for (int i = 0; i < count; ++i) {
									if (mineHero(CollMobyList[i])) {
										M4249_Detonate(pMoby, h, 0);
										return;
									}
								}
								pMoby->collData = (int *)pMoby->pClass->collision;
								pMoby->collActive = 0;
								if (CollOutput.pMoby && moving)
									p->pGround = CollOutput.pMoby;
								if (sticking)
									p->reticuleFlags = -1;
							} else {
								pMoby->pos.v = vecAdd3Free(pMoby->pos.v, hover.v);
							}
						} else {
							pMoby->pos.v = vecAdd3Free(pMoby->pos.v, hover.v);
						}
						register s128 pushDir __asm__("vf4") = push.v;
						normal.v = vecAdd3Free(mineResize(pushDir, 0.01f), ground.v);
						if (CollLine_Fix(&normal, currentPosition, M4249_LEVEL_COLL_FLAGS, 0, 0))
							pMoby->pos = CollOutput.ip;
						tiltStep = 0.05235988f;
						mineTilt(pMoby, CollOutputNormal.v, tiltStep, groundTilt);
					}
				}
			}
		}
	} else {
		vec4 ground;
		vec4 *pos;
		if (!p->level10) {
			Delt(pMoby->scale, pMoby->pClass->gScale * 1.85f, pMoby->pClass->gScale * 0.05f);
			pos = currentPosition;
		} else
			pos = currentPosition;
		M4249_GetGround(pMoby, ground, *pos);
		if (p->pGround) {
			if (!p->pGround || p->pGround->state == 0xfe || p->pGround->state == 0xfd) {
				pMoby->subState = 1;
				p->pGround = 0;
			} else if (CollOutput.pMoby) {
				moving = MB_getTrackVars(CollOutput.pMoby);
				if (moving)
					MB_TrackMoby_OneFrame(pMoby, p->pGround, pMoby->pos, pMoby->rot, *currentPosition,
										  pMoby->rot);
				if (mineLength(vecSub3Free(pMoby->pos.v, ground.v)) < 0.2f) {
					pMoby->pos = ground;
					p->timer = 0;
					if (CollOutput.pMoby) {
						moving = MB_getTrackVars(CollOutput.pMoby);
						if (moving)
							p->pGround = CollOutput.pMoby;
					}
				}
			}
			if (!moving) {
				pMoby->state = 1;
				mineKillSound(pMoby, p);
				M4249_KillRelativeZVel(pMoby);
				p->pGround = 0;
				p->timer = 220;
			}
		} else if (!(pMoby->state & 0x10)) {
			if (mineLength(vecSub3Free(pMoby->pos.v, ground.v)) < 0.2f) {
				pMoby->pos = ground;
				p->timer = 0;
				if (CollOutput.pMoby && MB_getTrackVars(CollOutput.pMoby))
					p->pGround = CollOutput.pMoby;
			} else {
				pMoby->state = 1;
				mineKillSound(pMoby, p);
				mineResetColor(pMoby, p);
				M4249_KillRelativeZVel(pMoby);
				p->timer = 220;
			}
		}

		int lost = 0;
		if (p->pTarget) {
			Hero *targetHero = mineHero(p->pTarget);
			if (targetHero &&
				(targetHero->stateType == 0x14 || targetHero->state == 0x7a || targetHero->pSheepMoby))
				lost = 1;
			VehicleBase *vehicle = GB_GetVehicleForMoby(p->pTarget);
			if (vehicle && vehicle->hitPoints <= 0.0f)
				lost = 1;
		}
		if (!(p->pTarget && p->pTarget->state != 0xfe && p->pTarget->state != 0xfd && !lost &&
			  (p->pTarget->modeBits & 0x1000))) {
			if (pMoby->state & 0x10) {
				pMoby->state = 1;
				mineKillSound(pMoby, p);
				mineResetColor(pMoby, p);
				M4249_KillRelativeZVel(pMoby);
				{
					register int lifetime = 220;
					s128 saved[1];
					register s128 unit __asm__("vf1") = vecOne();
					p->timer = lifetime;
					p->pTarget = 0;
					saved[0] = unit;
					p->blobManip[0].scale.v = saved[0];
					saved[0] = unit;
					*(volatile s128 *)&p->blobManip[1].scale.v = saved[0];
				}
				p->expanded = 0;
				if (g_gameType == 1)
					pMoby->subState = 1;
			}
		}
		if (p->pTarget && (pMoby->state & 0x10)) {
			collDamIn_t touch;
			vec4 step, point;
			p->fGlowOsc = FastAddRots(p->fGlowOsc, 0.31997705f);
			if (*(volatile int *)&g_gameType == 1) {
				pMoby->glow_rgba = FastTweenColor(mineTeamColors[GetJuggSafeTeam(h)], 0x80ffffff,
												  FastSin(p->fGlowOsc) * 0.5f + 0.5f);
			} else if (p->level10 == 2) {
				pMoby->glow_rgba = MB_Level99ColorTimeBased(0x80);
			} else {
				pMoby->glow_rgba = FastTweenColor(0x8000ffff, 0x800000ff, FastSin(p->fGlowOsc) * 0.5f + 0.5f);
			}
			if (!IsMobyPlayingSound(pMoby, p->soundChannel))
				p->soundChannel = sound_MobyPlay(1, 4, pMoby);
			if (g_gameType == 1) {
				if (!GetGadgetLevel(h->pGadgetBox, 6))
					mineRaiseSpeed(p, 0.0022222223f, 0.13333334f);
				else
					mineRaiseSpeed(p, 0.006666667f, 0.20000002f);
			} else {
				mineRaiseSpeed(p, 0.0111111114f, 0.40000004f);
			}
			if (p->hopState == 1) {
				M4249_AddRelativeZ(pMoby, *currentPosition, 0.05f);
				if (FastDecTimer___dupe2(p->hop_timer)) {
					p->hop_timer = 7;
					p->hopState = 2;
				}
			} else if (p->hopState == 2) {
				M4249_AddRelativeZ(pMoby, *currentPosition, -0.05f);
				if (FastDecTimer___dupe2(p->hop_timer))
					p->hopState = 0;
			}
			step.v = vecSub3Free(p->pTarget->pos.v, pMoby->pos.v);
			step.v = mineResizeStep(step.v, p->speed);
			register int strength __asm__("$2") = 3;
			pMoby->pos.v = vecAdd3(pMoby->pos.v, step.v);
			touch.damageStrength = strength;
			float power = h ? GetGadgetDamage(h->pGadgetBox, 6, 0, (int)h->damageMultipler)
							: GetGadgetDamageDirectly(6, 0, 0, 1);
			SetCollDamIn(touch, pMoby, 0x801, power, step);
			touch.damageStrength = GadgetBox::GetGadgetDef(6, 0).knockback;
			if (g_gameType == 1)
				touch.damageStrength = 3;
			touch.damageFlags = p->damageFlags;
			mineApplyMods(touch, h);
			point = pMoby->pos;
			M4249_AddRelativeZ(pMoby, point, 0.35f);
			if (NumModActive(h->pGadgetBox, 6, 5) > 0) {
				ModBasicDef mod = GadgetBox::GetModBasicDefDirectly(5);
			}
			if (g_gameType == 1)
				WPN_TurnOnHoloShields(h->mpTeam);
			if (CollMobysSphere_Fix(point, 0.55f, 0x1000, pMoby, &touch)) {
				moby *other = CollOutput.pMoby;
				if (other && (other->modeBits & 0x1000) && other->oClass != 0x363 && other->oClass != 0x1099 &&
					other->oClass != 0x458 && other->oClass != 0x365 && other->oClass != 0x367)
					pMoby->subState = 1;
			}
			if (g_gameType == 1)
				WPN_TurnOffHoloShields();
			point = pMoby->pos;
			M4249_AddRelativeZ(pMoby, point, 0.45f);
			if (g_gameType == 1)
				WPN_TurnOnHoloShields(h->mpTeam);
			if (CollSphere_Fix(&point, M4249_LEVEL_COLL_FLAGS, pMoby, 0.45f))
				pMoby->pos.v = vecAdd3Free(pMoby->pos.v, vecSub3Free(CollOutputPush.v, point.v));
			if (g_gameType == 1)
				WPN_TurnOffHoloShields();
			if (FastDecTimer___dupe2(p->trackingTimer))
				pMoby->subState = 1;
		}
		MB_SwingMotion(pMoby, p->swingAng1, p->swingAng2, 0.5235988f, 0.008726647f, 0.0049451f);
		if (pMoby->state & 4)
			p->vel.v = vecSub3Free(pMoby->pos.v, previous.v);
	}

	if (p->level10 && p->step > 0 && p->timer > 0) {
		vec4 kick;
		kick.v = 0;
		ShadowVolume_Fire(&FXSpawn, pMoby, kick, 0xffff, 1.0f, -1, 0);
	}
	if (!(pMoby->state & 2) && FastDecTimer___dupe2(p->timer)) {
		pMoby->state |= 2;
		p->pTarget = 0;
	}
	hit = mineHit(pMoby, 0x81800);
	if (hit && !M4249_IgnoreMoby(hit->pDamager) && hit->pDamager->oClass != pMoby->oClass) {
		int ok = 1;
		Guber *obj = GB_GetDamager(hit->pDamager);
		if (obj) {
			((mineTeamTest_t *)obj->__vtable)[7](obj, h->mpTeam);
			ok = 0;
		}
		if (ok)
			pMoby->subState = 1;
	}
	pMoby->collDamage = 0xff;
	if (pMoby->state & 4) {
		if (p->bobAmp > 0.05f) {
			p->bobAmp *= 0.988f;
			if (p->bobAmp < 0.05f)
				p->bobAmp = 0.05f;
		}
		{
			register float duration __asm__("$f3") = 6.0f;
			register float elapsed __asm__("$f2") = (float)(mineFrameTime[0] - (int)p->landTime);
			register float t __asm__("$f20") = elapsed / duration;
			register float top __asm__("$f1") = 1.0f;
			register float low __asm__("$f0") = 0.0f;
			t = t <? top;
			fade = t >? low;
		}
		p->bobAng = FastAddRots(p->bobAng, 0.104719765f);
		if (p->reticuleFlags == -1) {
			vec4 lift;
			{
				const s128 &input = p->reticuleNormal.v;
				float length = 0.7f;
				s128 saved[2];
				register s128 one __asm__("vf5") = vecOneFree();
				s128 v = input;
				int bitsLength;
				FLOAT_BITS_ORDERED(bitsLength, length);
				register s128 scale __asm__("vf2") = vecFromBitsFree(bitsLength);
				s128 r;
				register s128 sum __asm__("vf1") = mineLengthSquared(v, one);
				int q;
				VU0_OP("vmove.xyzw %0,%1" : "=j"(r) : "j"(v)); VU0_OP("vrsqrt Q, %1x, %2x" : "=h"(q) : "j"(scale), "j"(sum));
				saved[0] = sum;
				if (vecBitsFree(sum)) {
					VU0_ASM("vwaitq" : : "h"(q));
					register s128 res __asm__("vf1") = r;
					VU0_OP("vmulq.xyz %0,%0,Q" : "+j"(res) : "h"(q));
					lift.v = res;
				} else {
					register s128 res __asm__("vf1") = v;
					VU0_OP("vsub.xyz %0,vf0,vf0" : "+j"(res));
					lift.v = res;
				}
			}
			pMoby->pos.v = vecAdd3Free(pMoby->pos.v, lift.v);
			lift.v = mineSpread(lift.v, p->bobAmp * FastSin(p->bobAng) * fade);
			pMoby->pos.v = vecAdd3Free(pMoby->pos.v, lift.v);
		} else {
			float offset = p->bobAmp * FastSin(p->bobAng) * fade;
			pMoby->pos.v = vecAddZFree(pMoby->pos.v, wordsFromFloat(offset));
			pMoby->pos.v = vecAddZFree(pMoby->pos.v, WORDS_CONST_FLOAT_X(0.7f));
		}
	}

	if (pMoby->state & 2) {
		pMoby->rot.x = MB_WrapRot(pMoby->rot.x + 0.1f);
		pMoby->rot.z = MB_WrapRot(pMoby->rot.z + 0.1f);
		if (!(pMoby->state & 4)) {
			pMoby->subState = 1;
			goto done;
		}
		int near = 0;
		if (h && mineXYLength(vecSub3Free(h->cg.v, pMoby->pos.v)) < 1.4f &&
			__extension__({
				float r;
				FAST_ABS_REG(r, M4249_RelativeZ(pMoby, h->cg));
				r;
			}) < 0.9f)
			near = ((u64)pMoby->state >> 4) & 1;
		if ((u8)near) {
			pMoby->subState = 1;
			goto done;
		}
		if ((worldUpdateTime & 3) == (((s32)pMoby >> 8) & 3)) {

			vec4 point;
			moby *target, *best = 0;
			float bestDistance = 0.0f;
			float range = 12.0f;
			for (moby **it = MobyTargetableList; (target = *it) != 0; ++it) {
				if (!target->collData)
					continue;
				if (target->pClass->type != 5 && target->pClass->type != 13 && target->pClass->type != 1 &&
					target->pClass->type != 16)
					continue;
				if (target->oClass == 0x20d7)
					continue;
				TargetVars *vars = MB_getTargetVars(target);
				if (vars) {
					point = target->pos;
					register vec4 *out __asm__("$21") = &point;
					register vec4 *in __asm__("$20") = &target->pos;
					Hero *heroTarget = mineHero(target);
					if (heroTarget)
						AddGravity(heroTarget, *out, *in, -vars->targetHeight);
				} else {
					point = target->pos;
				}
				int outside = mineLength(vecSub3Free(pMoby->pos.v, point.v)) > range + 4.0f;
				if ((u8)outside)
					continue;
				if (!mineAttackable(target, h))
					continue;
				if (mineLength(vecSub3Free(pMoby->pos.v, point.v)) < 2.0f) {
					M4249_SetStateDetonate(pMoby, h, target);
					break;
				}
				s128 delta;
				VU0_OP("vsub.xyzw %0, %1, %2" : "=j"(delta) : "j"(pMoby->pos.v), "j"(point.v));
				delta = vecSetZFree(delta, wordsFromFloat(vecZFloat(delta) * 0.5f));
				float distance = mineLength(delta);
				VehicleBase *vehicle = GB_GetVehicleForMoby(target);
				if (vehicle && vehicle->hitPoints <= 0.0f)
					continue;
				if (distance < range &&
					__builtin_fabsf(M4249_RelativeZ(pMoby, point)) - target->bSphere.rad * 0.5f < 3.0f &&
					(!p->pTarget || p->pTarget->state == 0xfe || p->pTarget->state == 0xfd || !p->expanded) &&
					(!best || distance < bestDistance)) {
					best = target;
					bestDistance = distance;
				}
			}
			if (best) {
				vec4 moby_cg, target_cg;
				moby_cg = pMoby->pos;
				M4249_AddRelativeZ(pMoby, moby_cg, 1.0f);
				target_cg = best->pos;
				M4249_AddRelativeZ(pMoby, target_cg, 2.0f);
				MoveVars_V2 *mVars2 = MB_GetMoveVars_2(best);
				/* Retail leaves pBody at sp+0x2b0 untouched unless mVars2 has an attachment. */
				moby *pBody;
				if (mVars2 && mVars2->pAttach)
					pBody = mVars2->pAttach;
				if (!CollLine_Fix(&moby_cg, &target_cg, M4249_LEVEL_COLL_FLAGS, pMoby, 0) ||
					CollOutput.pMoby == best || CollOutput.pMoby == pBody) {
					pMoby->state |= 0x10;
					if (p->soundChannel != -1) {

						int playing = 0;
						SoundData *sound = sound_GetChannelFromHandle(3);
						if (sound && pMoby == sound->pMoby)
							playing = sound->status != 0;
						if (playing)
							mineKillSound(pMoby, p);
						p->soundChannel = -1;
					}
					sound_MobyPlay(0, 0, pMoby);
					{
						s128 saved[1];
						register int chase __asm__("$2") = 600;
						register s128 ones __asm__("vf2") = vecOne();
						p->trackingTimer = chase;
						p->pTarget = best;
						p->speed = 0.0f;

						p->hopState = 1;
						register int hop __asm__("$3") = 7;
						p->hop_timer = hop;
						saved[0] = ones;
						register int teamMode __asm__("$3") = 1;
						p->blobManip[0].scale.v = vecScale3Free(saved[0], WORDS_CONST_FLOAT_X(1.75f));
						saved[0] = ones;
						p->blobManip[1].scale.v = vecScale3(saved[0], WORDS_CONST_FLOAT_X(0.75f));
						p->expanded = 1;
						if (g_gameType == teamMode)
							pMoby->glow_rgba = mineTeamColors[GetJuggSafeTeam(h)];
						else if (p->level10 == 2)
							pMoby->glow_rgba = MB_Level99ColorTimeBased(0x80);
						else
							pMoby->glow_rgba = 0x8000ffff;
					}
					Guber *obj = GetObject(best);
					if (obj) {
						int kind = (obj->UID & kGidObjectTypeMask) >> kGidObjectTypeShift;
						if (kind == 0 || kind == 2) {
							int local = 0;
							if (kind == 0)
								local = ((Hero *)obj)->isLocal != 0;
							else if (kind == 2 && ((VehicleBase *)obj)->pDriver)
								local = ((VehicleBase *)obj)->pDriver->isLocal != 0;
							if (local) {
								tNW_ShotSpawnMessage msg;
								msg.type = 14;
								msg.shotUID = (h->mpIndex << 16) | p->mineId;
								msg.sourceUID = 0x20;
								msg.targetUID = obj->UID;
								msg.timeStamp = g_nwInfo.NetFrameTime;
								s128 pos = best->pos.v;
								msg.targetPosX = minePackPos(vecXFloat(pos));
								msg.targetPosY = minePackPos(vecYFloat(pos));
								msg.targetPosZ = minePackPos(vecZFloat(pos));
								mineBroadcast(&msg, sizeof(msg));
							}
						}
					}
				}
			}
		}
	}
done:
	if (p->spawnTime < 0) {
		MB_genericExplosion(pMoby, pMoby->pos, 0.33f, -1, 0.0f);
		MB_DeleteMobyFromDynamicGroup(pMoby, ((mineList_t *)(pathData + 0x3f8))[h->mpIndex].indices);
		M4249_Death(pMoby);
		return;
	}
	register int flags __asm__("$6") = M4249_LEVEL_COLL_FLAGS;
	if (CollLine_Fix(&previous, currentPosition, flags, pMoby, 0)) {
		pMoby->pos = previous;
		if (!CollOutput.pMoby || !M4249_IgnoreMoby(CollOutput.pMoby))
			pMoby->subState = 1;
	}
	if (pMoby->subState && h && !(pMoby->state & 0x20)) {
		M4249_Detonate(pMoby, h, 0);
		return;
	}
	RegisterDrawFunction(pRegistered_PostDraws, M4249_PostFX_Draw, pMoby);
	MB_RegisterLameShadow(pMoby, 0.25f, 0.0f);
}
}
