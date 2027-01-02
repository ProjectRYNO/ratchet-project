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

void M4249_Detonate(moby *, Hero *, u8) __asm__("FUN_00415f40");
extern vec4 CollOutputIP;
extern vec4 CollOutputPush;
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

void UpdateMoby_4249_mine(moby *) __asm__("FUN_00417038");
/* FUN_00417038 is built from moby4249Update.c. */
}
