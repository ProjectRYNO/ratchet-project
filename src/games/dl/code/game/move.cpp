#include "common.h"
#include "game_section.h"
#include "game_vu0.h"
#include "mathfunc_inline.h"
#include "mobyutil.h"
#include "mobyfunc.h"
#include "mobyanim_c.h"
#include "move.h"
#include "FXSpawn.h"
#include "globals.h"
#include "fastfunc.h"
#include "mathutil.h"

struct COLL_DAM_OUT;
MoveVars_V2 *MB_GetMoveVars(moby *) __asm__("MB_GetMoveVars_2");
float MobyMayaFrame(moby *) __asm__("MobyMayaFrame");
void MB_ProcessDamage_2___dupe2(moby *, float &, float *, vec4 *, char *, COLL_DAM_OUT *) __asm__("MB_ProcessDamage_2___dupe2");
int MB_Move_2(moby *, s128, float, float, int) __asm__("MB_Move_2");
void MVE_SpawnLavaSplash(moby *, MoveVars_V2 *) __asm__("MVE_SpawnLavaSplash");
float MB_IncomingAnimationMayaFrame(moby *) __asm__("MB_IncomingAnimationMayaFrame");
int MB_GetMoveAction(moby *) __asm__("MB_GetMoveAction");
int MB_GetMoveElevation(moby *) __asm__("MB_GetMoveElevation");
int MB_GetMoveReaction(moby *) __asm__("MB_GetMoveReaction");
void MB_ProcessDamage_2(moby *, float &, COLL_DAM_OUT *) __asm__("MB_ProcessDamage_2");
float MB_GetMoveDamper(moby *) __asm__("MB_GetMoveDamper");
int MB_SetMoveElevation(moby *, int) __asm__("MB_SetMoveElevation");
int MB_Stand_2(moby *) __asm__("MB_Stand_2");
int MB_StopReaction_2(moby *) __asm__("MB_StopReaction_2");

int MB_UpdateReaction(moby *) __asm__("MB_UpdateReaction_2");
void MB_HandleDeath(moby *, int, int) __asm__("MB_HandleDeath");
int MB_SetMoveDamper(moby *, float, int) __asm__("MB_SetMoveDamper");
int MB_SetMoveAngularSpeeds(moby *, float, float, float) __asm__("MB_SetMoveAngularSpeeds");
int MB_SetMoveDistanceThresholds(moby *, float, float, float, float) __asm__("MB_SetMoveDistanceThresholds");
int MB_SetMoveSpeedLimits(moby *, float, float, float, float, float, float, float) __asm__("MB_SetMoveSpeedLimits");
void MB_MoveSystemUpdateReaction(moby *) __asm__("MB_MoveSystemUpdateReaction");

struct GroupSpawnData {
	/* 0x00 */ char unk00[0x38];
	/* 0x38 */ int boundArea;
};
typedef GroupSpawnData *(*getSpawnData_t)(moby *);
getSpawnData_t *MobyGetInterface(int, int, int) __asm__("MobyGetInterface___dupe2");
ReactVars *MB_getReactVars(moby *) __asm__("MB_getReactVars");
void MB_setState(moby *, int, int) __asm__("MB_setState");
int MVE_GetBoundArea(moby *, MoveVars_V2 *) __asm__("MVE_GetBoundArea");
void MB_SwitchToDeathState(moby *) __asm__("MB_SwitchToDeathState");
/* proto globals.h: vec4 ZeroVec; through an 8-byte alias GCC loads its address as one small-data la, as retail does */
extern int ZeroVecWords[2] __asm__("ZeroVec");
void MB_standardDeath(moby *pMoby) __asm__("MB_standardDeath");
void MB_UpdateReactionEffects(moby *pMoby) __asm__("MB_UpdateReactionEffects");
void MB_RegisterOrganicDeathEffect(moby *pMoby, int type, void *FuncHook, float interp) __asm__("MB_RegisterOrganicDeathEffect");
void MB_BlowCorn(moby *pMoby, int cornMask, vec4 momentum, float minXY_mps, float maxXY_mps, float minZ_mps, float maxZ_mps, unsigned char sound, float gravity, float rotSpeed, int chunkTimer, bool ignoreCPU, int flameMode, int flamePercent, float flameScale, int lightningMode, int lightningStrands, float strandWidthScale, moby *pParent, int flags) __asm__("MB_BlowCorn");
moby *SpawnMoby_5025(vec4 pos, float exploScale, int bCameraShake, int numMoonRock, int numSliver, int numMoltenRock, int numCloud, short numLines, short numPlumes, int bDistort, int bShell, int bScreenFlash1, int bScreenFlash2, int bGroundRing, int bRandomRing, float pointLightRadius, float damageHp, float damageRadius, int damageFlags, moby *pPlatform, int colorCenterCore1, int colorCenterCore2, int colorMoonRock, int colorMoonRockGlow, int colorSliver, int colorMoltenRock, int colorCloud, int colorShell, int colorRing, int bDirtyRing, moby *pDamager, moby *pIgnore, vec4 externalVel) __asm__("SpawnMoby_5025");
s128 VecLimitLen3(s128 v, float len) __asm__("VecLimitLen3");
short sound_MobyPlay(unsigned int sound, unsigned int flags, moby *pMoby) __asm__("sound_MobyPlay");

int MB_UseLinearAnim(float, float, float) __asm__("MB_UseLinearAnim");

typedef GroupSpawnData *(*getSpawnData_t)(moby *);
struct MoveVarsAnimCache {
	/* 0x000 */ unsigned long actCache[32];
	/* 0x100 */ unsigned long reactCache[7];
	/* 0x138 */ unsigned long elvCache[5];
	/* 0x160 */ unsigned long motCache[3];
	/* 0x178 */ unsigned long dirCache[4];
	/* 0x198 */ unsigned long grpCache[33];
	/* 0x2a0 */ unsigned long alertCache[4];
};
void MB_InitCache(moby *, MoveVarsAnimCache *) __asm__("MB_InitCache");
void MB_SetAnimCache(moby *, MoveVarsAnimCache *, MoveVarsAnimCache *) __asm__("MB_SetAnimCache");
int MB_IncomingMayaFrameTrigger(moby *, float) __asm__("MB_IncomingMayaFrameTrigger");
void MB_UpdateMoveEffects(moby *) __asm__("MB_UpdateMoveEffects");
void MVE_SpawnWaterSplash(moby *, MoveVars_V2 *) __asm__("MVE_SpawnWaterSplash");
void MVE_SpawnHitGroundDust(moby *, MoveVars_V2 *) __asm__("MVE_SpawnHitGroundDust");
static inline int MB_CacheValid(MoveVarsAnimCache *pCache) { return pCache->actCache[0] != 0; }

typedef GroupSpawnData *(*getSpawnData_t)(moby *);
struct MoveAnimData {
	/* 0x00 */ unsigned char elv;
	/* 0x01 */ unsigned char alert;
	/* 0x02 */ unsigned char unk02;
	/* 0x03 */ unsigned char mot;
	/* 0x04 */ unsigned char dir;
	/* 0x05 */ unsigned char act;
	/* 0x06 */ unsigned char react;
	/* 0x07 */ unsigned char grp;
	/* 0x08 */ unsigned int flags;
	/* 0x0c */ float speed;
	/* 0x10 */ float turnSpeed;
	/* 0x14 */ float frameTrig;
};
typedef void (*ActionCallback)(moby *, int);
int MB_Action_2(moby *, int, ActionCallback, int, int, float, int) __asm__("MB_Action_2");
int MB_StopAction_2(moby *, int, int) __asm__("MB_StopAction_2");

typedef GroupSpawnData *(*getSpawnData_t)(moby *);
struct MoveAnimSeqInfo {
	/* 0x00 */ int unk00;
	/* 0x04 */ MoveAnimData *pData;
};
struct MoveAnimSeq {
	/* 0x00 */ char unk00[0x18];
	/* 0x18 */ MoveAnimSeqInfo *pInfo;
};
struct MoveMobyClass {
	/* 0x00 */ char unk00[0xc];
	/* 0x0c */ unsigned char seqCnt;
	/* 0x0d */ char unk0d[0x48 - 0xd];
	/* 0x48 */ MoveAnimSeq *seqs[1];
};
static inline MoveAnimData *MB_GetAnimData(moby *pMoby)
{
	return ((MoveMobyClass *)pMoby->pClass)->seqs[pMoby->animSeqId]->pInfo->pData;
}
void MB_MoveSystemUpdateAction(moby *, MoveVars_V2 *) __asm__("MB_MoveSystemUpdateAction");

typedef GroupSpawnData *(*getSpawnData_t)(moby *);

typedef GroupSpawnData *(*getSpawnData_t)(moby *);












int MB_Move_2(moby *pMoby, s128 targetPos, float speed) __asm__("MB_Move_2___dupe2");
float FastArcTan(float, float) __asm__("FastArcTan");

JUNK_ASM(func_00480EB8,
	"\taddiu $29, $29, 0x70\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n");

GAME_SECTION(MB_Move_2___dupe2) int MB_Move_2(moby *pMoby, s128 targetPos, float speed)
{
	s128 pos = pMoby->pos.v;
	float tx = vecLowFloat(targetPos);
	float px = vecLowFloat(pos);
	float py = vecYFloat(pos);
	float ty = vecYFloat(targetPos);
	return MB_Move_2(pMoby, targetPos, speed, FastArcTan(tx - px, ty - py), 0);
}

GAME_SECTION(MB_Stand_2) int MB_Stand_2(moby *pMoby)
{
	MoveVars_V2 *pVars = MB_GetMoveVars(pMoby);
	int ret;
	if (pVars) ret = MB_Move_2(pMoby, pMoby->pos.v, 0.0f, pVars->bodyFacing, 0);
	else ret = 0;
	return ret;
}

JUNK_ASM(func_00480F90,
	"\taddiu $29, $29, 0x30\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x90\n"
	"\tnop\n"
	"\taddiu $29, $29, 0xa0\n"
	"\tnop\n");

GAME_SECTION(MB_Action_2) int MB_Action_2(moby *pMoby, int actionId, ActionCallback pCallback, int doNotInterrupt, int customMoveOverride, float startFrame, int forceImmediate)
{
	MoveVars_V2 *pMoveVars = MB_GetMoveVars(pMoby);
	if (!pMoveVars) return 0;
	if (pMoveVars->internalFlags & 0x80) return 0;
	if (pMoveVars->action_state == actionId) return 1;
	if (!doNotInterrupt && pMoveVars->reaction_state) return 0;
	if (actionId >= 0x21) return 0;
	if (pMoveVars->action_state) MB_StopAction_2(pMoby, pMoveVars->action_state, 0);
	pMoveVars->action_state = actionId;
	pMoveVars->pActionCallback = pCallback;
	pMoveVars->actionStartFrame = startFrame;
	pMoveVars->internalFlags &= 0xfffbffff;
	pMoveVars->dirty = 1;
	if (forceImmediate) pMoveVars->lockAnim = 0;
	if (doNotInterrupt) pMoveVars->internalFlags |= 0x80;
	if (customMoveOverride) pMoveVars->internalFlags |= 0x20000;
	if (pMoveVars->pActionCallback) pMoveVars->pActionCallback(pMoby, 0);
	return 1;
}

GAME_SECTION(MB_StopAction_2) int MB_StopAction_2(moby *pMoby, int actionId, int noActEndActions)
{
	MoveVars_V2 *pMoveVars = MB_GetMoveVars(pMoby);
	if (!pMoveVars) return 0;
	if (pMoveVars->action_state != actionId) return 1;
	if (actionId <= 0) return 1;
	ActionCallback pOldCallback = pMoveVars->pActionCallback;
	pMoveVars->internalFlags = (int)pMoveVars->internalFlags & ~0x80;
	pMoveVars->internalFlags &= 0xfffdffff;
	pMoveVars->internalFlags = (int)pMoveVars->internalFlags & ~0x1000;
	pMoveVars->dirty = 1;
	pMoveVars->action_state = 0;
	pMoveVars->pActionCallback = 0;
	MoveAnimData *pData = MB_GetAnimData(pMoby);
	if (pData->act && pMoveVars->pAttach) pData = MB_GetAnimData(pMoveVars->pAttach);
	if (pData->flags & 2) pMoveVars->internalFlags |= 0x800;
	if (noActEndActions) pMoveVars->internalFlags |= 0x80;
	if (pOldCallback) pOldCallback(pMoby, 4);
	if (noActEndActions) pMoveVars->internalFlags = (int)pMoveVars->internalFlags & ~0x80;
	return 1;
}

GAME_SECTION(MB_StopReaction_2) int MB_StopReaction_2(moby *pMoby)
{
	MoveVars_V2 *pVars = MB_GetMoveVars(pMoby);
	if (!pVars) return 0;
	if (pVars->reaction_state >= 5) return 0;
	pVars->dirty = 1;
	pVars->internalFlags |= 0x800;
	pVars->reaction_state = 0;
	return 1;
}

#include "guber/LocalHero.h"
#include "guber/GadgetBox.h"
#include "guber/GuberMoby.h"
#include "guber/Vehicle.h"
#include "tuning.h"

TargetVars *MB_getTargetVars(moby *) __asm__("MB_getTargetVars");
/* MB_ProcessDamage_2___dupe2 is built from motionProcessDamage2dupe2.c. */

GAME_SECTION(MB_ProcessDamage_2) void MB_ProcessDamage_2(moby *pMoby, float &hpDamage, COLL_DAM_OUT *cdo)
{
	char hitPart;
	float friendDamage;
	vec4 hitPos;
	MB_ProcessDamage_2___dupe2(pMoby, hpDamage, &friendDamage, &hitPos, &hitPart, cdo);
}

/* MB_Move_2 is built from motionMove2.c. */

/* MB_UpdateReaction_2 is built from motionUpdateReaction2.c. */

JUNK_ASM(func_00483330,
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n");

GAME_SECTION(MB_GetMoveAction) int MB_GetMoveAction(moby *pMoby)
{
	MoveVars_V2 *pVars = MB_GetMoveVars(pMoby);
	if (!pVars) return 0;
	return pVars->action_state;
}

GAME_SECTION(MB_GetMoveReaction) int MB_GetMoveReaction(moby *pMoby)
{
	MoveVars_V2 *pVars = MB_GetMoveVars(pMoby);
	if (!pVars) return 0;
	return pVars->reaction_state;
}

JUNK_ASM(func_00483390,
	"\taddiu $29, $29, 0xe0\n"
	"\tnop\n");

GAME_SECTION(MVE_GetBoundArea) int MVE_GetBoundArea(moby *pMoby, MoveVars_V2 *pMoveVars)
{
	int area = pMoveVars->boundArea;
	int r;
	if (area != -1) return area;
	getSpawnData_t *pIface = MobyGetInterface(pMoby->oClass, 0xe, 0x1c);
	if (!pIface || !*pIface) return -1;
	GroupSpawnData *pData = (*pIface)(pMoby);
	if (pData) {
		r = pData->boundArea;
		if (r != area) return r;
	}
	return -1;
}

/* MVE_DrawImpactEffect is built from motionMVEDrawImpactEffect.c. */

JUNK_ASM(func_00483648,
	"\taddiu $29, $29, 0x170\n"
	"\tnop\n");

/* MVE_GetGroundInfo2 is built from moveMVEGetGroundInfo2.c. */

/* MVE_Collision2 is built from moveMVECollision2.c. */

/* MB_MoveSystemInit is built from moveMoveSystemInit.c. */

GAME_SECTION(MB_InitCache) void MB_InitCache(moby *pMoby, MoveVarsAnimCache *pAnimCache)
{
	int turnAnimsFound = 0;
	int slowestWalk = -1;
	float slowestWalkSpeed = 100000.0f;
	unsigned long i;
	for (i = 0; i < ((MoveMobyClass *)pMoby->pClass)->seqCnt; i++) {
		MoveAnimData *pAnim = ((MoveMobyClass *)pMoby->pClass)->seqs[(int)i]->pInfo->pData;
		if (!pAnim) continue;
		if (pAnim->turnSpeed != 0.0f) turnAnimsFound = 1;
		if (pAnim->dir == 0 && 0.0f < pAnim->speed && pAnim->speed < slowestWalkSpeed) {
			slowestWalkSpeed = pAnim->speed;
			slowestWalk = (int)i;
		}
		unsigned long bit = 1L << (int)i;
		pAnimCache->actCache[pAnim->act] |= bit;
		pAnimCache->reactCache[pAnim->react] |= bit;
		pAnimCache->elvCache[pAnim->elv] |= bit;
		pAnimCache->motCache[pAnim->mot] |= bit;
		pAnimCache->dirCache[pAnim->dir] |= bit;
		pAnimCache->grpCache[pAnim->grp] |= bit;
		pAnimCache->alertCache[pAnim->alert] |= bit;
	}
	if (!turnAnimsFound && slowestWalk != -1) pAnimCache->motCache[0] |= 1L << slowestWalk;
}

GAME_SECTION(MB_SetAnimCache) void MB_SetAnimCache(moby *pMoby, MoveVarsAnimCache *pAnimCache, MoveVarsAnimCache *pAttachAnimCache)
{
	MoveVars_V2 *pMoveVars = MB_GetMoveVars(pMoby);
	if (!pMoveVars) return;
	pMoveVars->pAttachAnimCache = pAttachAnimCache;
	pMoveVars->pAnimCache = pAnimCache;
	if (pAnimCache && !MB_CacheValid(pAnimCache)) MB_InitCache(pMoby, pAnimCache);
	if (pMoveVars->pAttach && pMoveVars->pAttachAnimCache && !MB_CacheValid(pMoveVars->pAttachAnimCache)) MB_InitCache(pMoveVars->pAttach, pMoveVars->pAttachAnimCache);
}

GAME_SECTION(MB_IncomingAnimationMayaFrame) float MB_IncomingAnimationMayaFrame(moby *pMoby)
{
	return MobyMayaFrame(pMoby);
}

GAME_SECTION(MB_IncomingMayaFrameTrigger) int MB_IncomingMayaFrameTrigger(moby *pMoby, float frameTrig)
{
	float frameCurr = MB_IncomingAnimationMayaFrame(pMoby);
	int iframeTrig = (int)(frameTrig * 4096.0f + 0.5f);
	int iframeCurr = (int)(frameCurr * 4096.0f + 0.5f);
	int iframePrev = (int)((frameCurr - pMoby->animSpeed * 0.5f) * 4096.0f + 0.5f);
	int b;
	if (pMoby->animSpeed < 0.0f) {
		if (iframeTrig < iframeCurr)
			goto fail;
		b = iframeTrig < iframePrev;
	} else {
		if (iframeCurr < iframeTrig)
			goto fail;
		b = iframePrev < iframeTrig;
	}
	if (b)
		return 1;
fail:
	return 0;
}

GAME_SECTION(MB_SwitchToDeathState) void MB_SwitchToDeathState(moby *pMoby)
{
	ReactVars *rVars = MB_getReactVars(pMoby);
	if (rVars) {
		int deathType = rVars->deathType;
		if (rVars->effectTimers[0] && deathType != 6) deathType = 3;
		int state = rVars->deathState;
		if (state == 0xff) state = pMoby->state;
		if ((unsigned int)(deathType - 5) < 2) {
			if (rVars->deathEffectState != 0xff) state = rVars->deathEffectState;
		}
		int deathStateType = rVars->deathStateType;
		if (deathStateType != 0xff) MB_setState(pMoby, state, deathStateType);
		else MB_setState(pMoby, state, -1);
	}
}

/* a constant float word as the x lane of a quadword */

static inline float deathLarger(float a, float b)
{
	return a >? b;
}

/* the middle of a moby, or of it and its attached one, and the larger radius */
static inline float deathBounds(moby *pMoby, moby *pOther, vec4 *pos)
{
	float scale;

	pos->v = vecSetXFree(pos->v, wordsFromFloat(pMoby->bSphere.x * 0.0009765625f));
	pos->v = vecSetYFree(pos->v, wordsFromFloat(pMoby->bSphere.y * 0.0009765625f));
	pos->v = vecSetZFree(pos->v, wordsFromFloat(pMoby->bSphere.z * 0.0009765625f));
	scale = pMoby->bSphere.rad * 0.0009765625f;
	if (pOther != 0) {
		pos->v = vecAddXFree(pos->v, wordsFromFloat(pOther->bSphere.x * 0.0009765625f));
		pos->v = vecAddYFree(pos->v, wordsFromFloat(pOther->bSphere.y * 0.0009765625f));
		pos->v = vecAddZFree(pos->v, wordsFromFloat(pOther->bSphere.z * 0.0009765625f));
		scale = deathLarger(scale, pOther->bSphere.rad * 0.0009765625f);
		pos->v = vecScale3Free(pos->v, WORDS_CONST_X(0x3f000000));
	}
	return scale;
}

GAME_SECTION(MB_HandleDeath) void MB_HandleDeath(moby *pMoby, int deathTypeOverride, int explode)
{
	ReactVars *rVars = MB_getReactVars(pMoby);
	MoveVars_V2 *mVars;
	int deathType;

	if (rVars == 0) {
		return;
	}
	mVars = MB_GetMoveVars(pMoby);
	if (mVars == 0) {
		return;
	}
	if (MB_getTargetVars(pMoby) == 0) {
		return;
	}
	mVars->internalFlags |= 0x100;
	deathType = rVars->deathType;
	if (deathTypeOverride >= 0) {
		deathType = deathTypeOverride;
	} else if (rVars->effectTimers[0] != 0 && deathType != 6) {
		deathType = 3;
	} else if ((rVars->effectStates & 0x100) && deathType != 6) {
		deathType = 1;
	}
	pMoby->collData = 0;
	if (mVars->pAttach != 0) {
		mVars->pAttach->collData = 0;
	}
	MB_UpdateReactionEffects(pMoby);
	switch (deathType) {
	case 1: {
		int color;

		MB_standardDeath(pMoby);
		color = rVars->effectTimers[5] != 0 ? 7 : 0;
		if (rVars->effectStates & 0x100) {
			color = 4;
		}
		MB_RegisterOrganicDeathEffect(pMoby, color, (void *)MB_SwitchToDeathState, 1.0f);
		if (mVars->pAttach != 0) {
			MB_RegisterOrganicDeathEffect(mVars->pAttach, color, (void *)MB_SwitchToDeathState, 1.0f);
		}
		break;
	}
	case 4:
		MB_standardDeath(pMoby);
		MB_RegisterOrganicDeathEffect(pMoby, 7, (void *)MB_SwitchToDeathState, 1.0f);
		if (mVars->pAttach != 0) {
			MB_RegisterOrganicDeathEffect(mVars->pAttach, 7, (void *)MB_SwitchToDeathState, 1.0f);
		}
		break;
	case 2: {
		vec4 pos;
		float scale;

		MB_standardDeath(pMoby);
		scale = deathBounds(pMoby, mVars->pAttach, &pos) * 0.3f;
		if (explode) {
			vec4 momentum;

			if (scale < 0.5f) {
				SpawnMoby_5025(pos, scale, 0, 10, 5, 10, 15, 0, 0, 0, 1, 0, 0, 0, 0, 0.0f, 0.0f, 2.0f, 0x80800, 0,
					0x388ef7, 0x63f7, 0x407fff, 0x20ff, 0x8fff, 0x3064ff, 0x7f60a0ff, 0x280000ff, 0x3064ff, 0, 0, 0, *(vec4 *)ZeroVecWords);
			} else if (scale >= 0.5f && scale <= 0.75f) {
				SpawnMoby_5025(pos, scale, 0, 15, 10, 15, 20, 5, 2, 0, 1, 0, 0, 0, 0, 0.0f, 0.0f, 2.0f, 0x80800, 0,
					0x388ef7, 0x63f7, 0x407fff, 0x20ff, 0x8fff, 0x3064ff, 0x7f60a0ff, 0x280000ff, 0x3064ff, 0, 0, 0, *(vec4 *)ZeroVecWords);
			} else {
				SpawnMoby_5025(pos, scale, 0, 25, 20, 20, 20, 20, 3, 0, 1, 0, 0, 0, 0, 0.0f, 0.0f, 2.0f, 0x80800, 0,
					0x388ef7, 0x63f7, 0x407fff, 0x20ff, 0x8fff, 0x3064ff, 0x7f60a0ff, 0x280000ff, 0x3064ff, 0, 0, 0, *(vec4 *)ZeroVecWords);
			}
			momentum.v = VecLimitLen3(mVars->vel.v, 0.06666667f);
			MB_BlowCorn(pMoby, *(unsigned short *)&rVars->deathCorn, momentum, 3.0f, 6.0f, 3.0f, 6.0f, 0xff, -1.0f, -1.0f, 0xb4, 0, 0, 0x23, 1.0f, 0, 3, 1.0f, 0, 0);
			if (mVars->pAttach != 0) {
				MB_BlowCorn(mVars->pAttach, ((short *)&rVars->deathCorn)[1], momentum, 3.0f, 6.0f, 3.0f, 6.0f, 0xff, -1.0f, -1.0f, 0xb4, 0, 0, 0x23, 1.0f, 0, 3, 1.0f, 0, 0);
			}
		}
		pMoby->modeBits |= 0x41;
		if (mVars->pAttach != 0) {
			mVars->pAttach->modeBits |= 0x41;
		}
		MB_SwitchToDeathState(pMoby);
		break;
	}
	case 3: {
		vec4 pos;
		float scale;

		MB_standardDeath(pMoby);
		scale = deathBounds(pMoby, mVars->pAttach, &pos);
		SpawnMoby_5025(pos, scale * 0.3f, 0, 10, 20, 0, 20, 0, 0, 0, 0, 0, 0, 0, 0, 0.0f, 0.0f, 0.0f, 0, 0,
			0x60806040, 0x60800000, 0x80806040, 0x80804020, 0x80806040, 0, -1, 0, 0, 0, 0, 0, *(vec4 *)ZeroVecWords);
		if (rVars->deathSound >= 0) {
			sound_MobyPlay(rVars->deathSound, 0, pMoby);
		}
		pMoby->modeBits |= 0x41;
		if (mVars->pAttach != 0) {
			mVars->pAttach->modeBits |= 0x41;
		}
		MB_SwitchToDeathState(pMoby);
		break;
	}
	case 0:
	case 5:
	case 6:
		MB_standardDeath(pMoby);
		MB_SwitchToDeathState(pMoby);
		break;
	}
	if (rVars->deathSound >= 0) {
		sound_MobyPlay(rVars->deathSound, 0, pMoby);
	}
	if (rVars->deathSound2 >= 0) {
		sound_MobyPlay(rVars->deathSound2, 0, pMoby);
	}
}

GAME_SECTION(MB_MoveSystemUpdateAction) void MB_MoveSystemUpdateAction(moby *pMoby, MoveVars_V2 *pMoveVars)
{
	MoveAnimData *pAnim = MB_GetAnimData(pMoby);
	moby *pAnimMoby = pMoby;
	if (pAnim->act != pMoveVars->action_state && pMoveVars->pAttach) {
		pAnim = MB_GetAnimData(pMoveVars->pAttach);
		pAnimMoby = pMoveVars->pAttach;
	}
	if (pAnim->act == pMoveVars->action_state) {
		if ((pAnim->flags & 2) || (pMoveVars->internalFlags & 0x20000)) {
			if (pMoveVars->pActionCallback) ((int (*)(moby *, int))pMoveVars->pActionCallback)(pMoby, 1);
		}
		if (!(pMoveVars->internalFlags & 0x40000) && pMoveVars->pActionCallback) {
			if (pAnim->frameTrig > 0.0f && MB_IncomingMayaFrameTrigger(pAnimMoby, pAnim->frameTrig)) {
				((int (*)(moby *, int))pMoveVars->pActionCallback)(pMoby, 2);
				pMoveVars->internalFlags |= 0x40000;
			}
			if (pAnimMoby == pMoby && pMoveVars->pAttach) {
				MoveAnimData *pAttachAnim = MB_GetAnimData(pMoveVars->pAttach);
				if (pAttachAnim->act == pMoveVars->action_state && pAttachAnim->frameTrig > 0.0f
					&& MB_IncomingMayaFrameTrigger(pMoveVars->pAttach, pAttachAnim->frameTrig)) {
					((int (*)(moby *, int))pMoveVars->pActionCallback)(pMoby, 2);
					pMoveVars->internalFlags |= 0x40000;
				}
			}
		}
		if (pAnimMoby->animFlags & 2) {
			if (pAnim->flags & 4) {
				if (pMoveVars->pActionCallback) ((int (*)(moby *, int))pMoveVars->pActionCallback)(pMoby, 3);
				pMoveVars->internalFlags &= ~0x40000;
			} else {
				MB_StopAction_2(pMoby, pMoveVars->action_state, 0);
			}
		}
	} else {
		pMoveVars->dirty = 1;
	}
}

JUNK_ASM(func_00485198,
	"\taddiu $29, $29, 0x150\n"
	"\tnop\n");

#include "partfunc.h"

/* MB_UpdateReactionEffects is built from motionUpdateReactionEffects.c. */

GAME_SECTION(MB_MoveSystemUpdateReaction) void MB_MoveSystemUpdateReaction(moby *pMoby)
{
	int r = MB_UpdateReaction(pMoby);
	if (r & 1) {
		if (r & 2) MB_HandleDeath(pMoby, -1, 1);
	} else if (r & 2) {
		MB_StopReaction_2(pMoby);
	}
}

float FastSubRots(float, float) __asm__("FastSubRots");
void GetMobyJointMatrix(MobyInstance *pMoby, int index, mtx4 &mtx) __asm__("GetMobyJointMatrix");
/* MB_MoveSystemUpdateAttach is built from motionMoveSystemUpdateAttach.c. */

/* MVE_SpawnWaterSplash is built from moveMVESpawnWaterSplash.c. */

GAME_SECTION(MVE_SpawnLavaSplash) void MVE_SpawnLavaSplash(moby *pMoby, MoveVars_V2 *pMoveVars)
{
}

int Lerp(int, int, float) __asm__("Lerp");
int MB_randRangeInt(int, int) __asm__("MB_randRangeInt");
float MB_randRange(float, float) __asm__("MB_randRange");
float MB_randRange2(float, float) __asm__("MB_randRange2");
float MB_randRot() __asm__("MB_randRot");
/* MVE_SpawnHitGroundDust is built from moveMVESpawnHitGroundDust.c. */

GAME_SECTION(MB_UpdateMoveEffects) void MB_UpdateMoveEffects(moby *pMoby)
{
	MoveVars_V2 *pMoveVars = MB_GetMoveVars(pMoby);
	if (!pMoveVars) return;
	if (pMoby->modeBits & 1) return;
	if (!MB_GetMoveVars(pMoby)) return;
	if (MB_GetMoveVars(pMoby)->internalFlags & 0x100) return;
	if (0.0f < pMoveVars->passThruSurface) {
		switch (pMoveVars->passThruSurfaceType) {
		case 0:
		case 13:
		case 14:
			MVE_SpawnWaterSplash(pMoby, pMoveVars);
			break;
		case 1:
			MVE_SpawnLavaSplash(pMoby, pMoveVars);
			break;
		}
	} else if (0.0f < pMoveVars->hitGroundSpeed) {
		MVE_SpawnHitGroundDust(pMoby, pMoveVars);
		pMoveVars->hitGroundSpeed = 0.0f;
	}
}

extern MathUtilities MU __asm__("D_222010");
void *MB_GetMoveVars_2(moby *) __asm__("MB_GetMoveVars_2");
int MB_SetMoveAnim(moby *pMoby, MoveVars_V2 *pMoveVars, moby *pBaseMoby) __asm__("MB_SetMoveAnim");
int MB_GetBestAnimFast(moby *pMoby, MoveVars_V2 *pMoveVars, int desired_mot, int desired_mot_dir, float desired_speed, float desired_turn) __asm__("MB_GetBestAnimFast");
float FastDiffRots(float, float) __asm__("FastDiffRots");
float FastMod(float, float) __asm__("FastMod");
int MB_rand(int) __asm__("MB_rand");
void MB_transAnim(moby *pMoby, int seq, float frm, int steps) __asm__("MB_transAnim");
s128 MB_GetLocalSpaceVector(moby *pMoby, s128 vector, mtx4 *pInvMtx) __asm__("MB_GetLocalSpaceVector");
void NormalizeColumns(mtx3 *self) __asm__("NormalizeColumns");
void *MB_GetNavigationVars(moby *) __asm__("MB_GetNavigationVars");
void NAVG_ResetNavigationVars(void *navVars, vec4 &pos) __asm__("NAVG_ResetNavigationVars");
void NAVG_WpSetPos(vec4 &wp, vec4 &iPos) __asm__("NAVG_WpSetPos");
int NAVG_UpdateNavigationWpEasy(void *navVars, vec4 &myPos, vec4 &targetWp) __asm__("NAVG_UpdateNavigationWpEasy");
int MB_MoveSystemUpdate(moby *pMoby) __asm__("MB_MoveSystemUpdate");

/* MB_MoveSystemUpdate is built from moveMoveSystemUpdate.c. */

static inline s128 animSumXyz(s128 v, s128 weight)
{
	__asm__("vadday.x ACC, %1, %1y\n\tvmaddz.x %0, %0, %1z" : "+j"(weight) : "j"(v));
	return weight;
}

static inline float animLengthXy(s128 v)
{
	s128 saved[2];

	return vecXFloatVu(vecSqrtXSaved(vecSumXyNew(vecProductFree(v, v)), saved));
}

static inline float animDot(s128 a, s128 b)
{
	s128 saved[1];

	saved[0] = animSumXyz(vecProductFree(a, b), vecOneFree());
	return vecXFloatVu(saved[0]);
}

static inline int animFacesOn(MoveVars_V2 *pMoveVars, int desired_mot, float angle)
{
	int on = 0;

	if (desired_mot == 0 || animLengthXy(pMoveVars->vel.v) <= 0.0f || angle < 1.2217305f) {
		on = 1;
	}
	return on;
}

static inline int animMotDir(moby *pMoby, MoveVars_V2 *pMoveVars, int desired_mot, float angle)
{
	if ((unsigned char)animFacesOn(pMoveVars, desired_mot, angle)) {
		return 0;
	}
	if (angle < 2.3561945f) {
		return 0.0f < animDot(pMoby->rMtx.m_v1.v, pMoveVars->vel.v) ? 2 : 3;
	}
	return 1;
}

static inline float animFacing(moby *pMoby, MoveVars_V2 *pMoveVars)
{
	if (pMoveVars->pAttach != 0 && pMoby != pMoveVars->pAttach) {
		return pMoveVars->legFacing;
	}
	return pMoveVars->desiredFacing;
}

static inline float animSamePart(float t, float from, float to)
{
	float frameFactor = t / from;

	return FastMod(frameFactor * to, to);
}

GAME_SECTION(MB_SetMoveAnim) int MB_SetMoveAnim(moby *pMoby, MoveVars_V2 *pMoveVars, moby *pBaseMoby)
{
	float desired_speed;
	float speed;
	float desired_turn;
	float desiredAnimSpeed;
	float angle;
	float velAng;
	int desired_mot;
	int bestAnimIndex;
	MoveAnimData *pBestAnim;

	if (pMoveVars == 0) {
		return -1;
	}
	speed = animLengthXy(pMoveVars->vel.v);
	desired_speed = speed;
	if (!(pMoveVars->internalFlags & 0x200)) {
		desired_speed = fastMax(speed, pMoveVars->linearLimit);
	}
	if (desired_speed < 0.0016666668f || (pMoveVars->elv_state == 0 && !(pMoveVars->internalFlags & 0x10000)) || speed < 0.00016666667f) {
		desired_speed = 0.0f;
	}
	desired_turn = pMoveVars->legAngularSpeed;
	if (fastAbs(desired_turn) < pMoveVars->angularAccel || pMoveVars->elv_state == 0) {
		desired_turn = 0.0f;
	}
	desired_mot = 0;
	if (!(pMoveVars->internalFlags & 0x1000)) {
		desired_mot = 0.0f < desired_speed;
		if (pMoveVars->elv_state != 0 && pMoveVars->offGround >= 8) {
			desired_mot = 2;
		}
	}
	velAng = FastArcTan(vecXFloat(pMoveVars->vel.v), vecYFloat(pMoveVars->vel.v));
	angle = FastDiffRots(animFacing(pMoby, pMoveVars), velAng);
	bestAnimIndex = MB_GetBestAnimFast(pMoby, pMoveVars, desired_mot, animMotDir(pMoby, pMoveVars, desired_mot, angle), desired_speed, desired_turn);
	if ((unsigned int)bestAnimIndex >= 0xff) {
		return -1;
	}
	pBestAnim = pMoby->pClass->seqs[bestAnimIndex]->animInfo->auxData;
	if (pBestAnim == 0) {
		return -1;
	}
	if (bestAnimIndex != pMoby->animSeqId) {
		MoveAnimData *pOldAnim = pMoby->pClass->seqs[pMoby->animSeqId]->animInfo->auxData;
		float frame = 0.0f;
		int blend = pMoveVars->blend;
		int flags = 0;
		MobyReactAnim *pReactData;

		/* as an int, so the mask is the signed addiu -0x31 that retail loads */
		*(int *)&pMoveVars->internalFlags &= ~0x30;
		if (pBestAnim->flags & 1) {
			frame = MB_rand(pMoby->pClass->seqs[bestAnimIndex]->frameCnt);
		}
		if (pBestAnim->flags & 8) {
			blend = 0;
		}
		if (pMoby->drawn == 0) {
			blend = 0;
		}
		pReactData = pMoby->pClass->seqs[bestAnimIndex]->animInfo->reactData;
		if (pReactData != 0 && pReactData->animType != 0) {
			frame = pReactData->startFrame;
		}
		if (pBestAnim->flags & 0x20) {
			if (pMoveVars->pAttach == pMoby) {
				MoveAnimData *pOtherAnim = pBaseMoby->pClass->seqs[pBaseMoby->animSeqId]->animInfo->auxData;

				if (pOtherAnim != 0 && (pOtherAnim->flags & 0x20)) {
					float mayaFrame = MobyMayaFrame(pBaseMoby);

					frame = animSamePart(mayaFrame, pBaseMoby->pClass->seqs[pBaseMoby->animSeqId]->frameCnt, pMoby->pClass->seqs[bestAnimIndex]->frameCnt);
					if (pBaseMoby != 0 && pBaseMoby->animLayers != 0) {
						blend = 1.0f / pBaseMoby->animLayers->blendFade;
					}
				}
			} else if (pOldAnim != 0 && (pOldAnim->flags & 0x20)) {
				frame = animSamePart(pMoby->animSeqT + 1.0f, pMoby->pClass->seqs[pMoby->animSeqId]->frameCnt, pMoby->pClass->seqs[bestAnimIndex]->frameCnt);
			} else if (desired_turn < 0.0f) {
				frame = (pMoby->pClass->seqs[bestAnimIndex]->frameCnt >> 1) + (pMoby->pClass->seqs[bestAnimIndex]->frameCnt + 1) * 0.125f;
			} else {
				frame = (pMoby->pClass->seqs[bestAnimIndex]->frameCnt + 1) * 0.125f;
			}
		}
		if (pBestAnim->act != 0 && 0.0f < pMoveVars->actionStartFrame) {
			frame = pMoveVars->actionStartFrame;
			pMoveVars->actionStartFrame = 0.0f;
		}
		if (pBestAnim->react >= 2 || (pBestAnim->act != 0 && !(pBestAnim->flags & 4))) {
			flags = 0x10;
		}
		pMoveVars->lockAnim = pMoveVars->lockAnim < blend ? blend : pMoveVars->lockAnim;
		MB_transAnim(pMoby, bestAnimIndex, frame, blend);
		pMoby->animFlags |= flags;
	}
	if (pMoveVars->reaction_state == 0) {
		if (!(pBestAnim->flags & 0x10) && pBestAnim->elv != 0) {
			if (pBestAnim->speed != 0.0f) {
				if (speed != 0.0f) {
					desiredAnimSpeed = speed / (pBestAnim->speed * (pMoby->scale / pMoby->pClass->gScale));
				} else {
					desiredAnimSpeed = fastAbs(desired_turn) * pMoveVars->walkTurnFactor / (pBestAnim->speed * (pMoby->scale / pMoby->pClass->gScale));
				}
			} else if (pBestAnim->turnSpeed != 0.0f) {
				desiredAnimSpeed = fastAbs(desired_turn / pBestAnim->turnSpeed);
			} else {
				desiredAnimSpeed = pMoveVars->moveDamper;
			}
		} else {
			desiredAnimSpeed = pMoveVars->moveDamper;
		}
		desiredAnimSpeed = desiredAnimSpeed <? 10.0f;
		desiredAnimSpeed = desiredAnimSpeed >? 0.0f;
		pMoby->animSpeed = desiredAnimSpeed;
	}
	if (pMoveVars->pAttach != 0 && pMoveVars->pAttach != pMoby) {
		MB_SetMoveAnim(pMoveVars->pAttach, pMoveVars, pMoby);
	}
	pMoveVars->dirty = 0;
	return pMoby->animSeqId;
}

void MB_GetBestAnimSlow(void) __asm__("MB_GetBestAnimSlow");
GAME_SECTION(MB_GetBestAnimSlow) void MB_GetBestAnimSlow(void)
{
	__asm__ volatile(
		".set noreorder\n.set noat\n"
		"\taddiu $29, $29, -0x10\n"
		"\tdaddu $11, $4, $0\n"
		"\tsd $16, 0x0($29)\n"
		"\tdaddu $13, $0, $0\n"
		"\tdaddu $16, $6, $0\n"
		"\taddiu $15, $0, 0xff\n"
		"\tlw $3, 0x24($11)\n"
		"\tlbu $2, 0xc($3)\n"
		"\tbeqz $2, .L00487EF4\n"
		"\tdaddu $10, $0, $0\n"
		"\tlui $1, (0x3f000000 >> 16)\n"
		"\tmtc1 $1, $f5\n"
		"\tsll $2, $10, 2\n"
		"\tnop\n"
		".L00487B38:\n"
		"\taddu $2, $3, $2\n"
		"\tlw $3, 0x48($2)\n"
		"\tlw $4, 0x18($3)\n"
		"\tlw $8, 0x4($4)\n"
		"\tbeqz $8, .L00487EDC\n"
		"\tlw $9, 0x24($11)\n"
		"\tlbu $12, 0x6($8)\n"
		"\tlbu $2, 0x32($5)\n"
		"\tsltu $2, $2, $12\n"
		"\tbnez $2, .L00487EE0\n"
		"\tdaddu $3, $9, $0\n"
		"\tlbu $2, 0x3($8)\n"
		"\tdaddu $24, $2, $0\n"
		"\tslt $2, $16, $2\n"
		"\tbnel $2, $0, .L00487EE4\n"
		"\taddiu $10, $10, 0x1\n"
		"\tlbu $3, 0x0($8)\n"
		"\tlbu $2, 0x30($5)\n"
		"\tandi $14, $3, 0xff\n"
		"\tsltu $2, $2, $14\n"
		"\tbnez $2, .L00487EDC\n"
		"\tdaddu $6, $3, $0\n"
		"\tlbu $2, 0x5($8)\n"
		"\tandi $4, $2, 0xff\n"
		"\tbeqz $4, .L00487BAC\n"
		"\tdaddu $25, $2, $0\n"
		"\tlbu $2, 0x33($5)\n"
		"\tbne $4, $2, .L00487EE0\n"
		"\tdaddu $3, $9, $0\n"
		".L00487BAC:\n"
		"\tlbu $2, 0x7($8)\n"
		"\tbeqz $2, .L00487BD0\n"
		"\tdaddu $3, $2, $0\n"
		"\tlw $2, 0x74($5)\n"
		"\taddiu $3, $3, -0x1\n"
		"\tsrav $2, $2, $3\n"
		"\tandi $2, $2, 0x1\n"
		"\tbeqz $2, .L00487EDC\n"
		"\tlw $9, 0x24($11)\n"
		".L00487BD0:\n"
		"\tbeql $13, $0, .L00487DFC\n"
		"\tdaddu $13, $8, $0\n"
		"\tlbu $2, 0x6($13)\n"
		"\tbeq $12, $2, .L00487BF4\n"
		"\tsltu $2, $2, $12\n"
		"\tbeqz $2, .L00487EDC\n"
		"\tlw $9, 0x24($11)\n"
		"\tb .L00487ED8\n"
		"\tdaddu $13, $8, $0\n"
		".L00487BF4:\n"
		"\tlw $9, 0x5c($5)\n"
		"\tbeql $11, $9, .L00487C0C\n"
		"\tlbu $2, 0x5($13)\n"
		"\tbnel $9, $0, .L00487C4C\n"
		"\tlbu $3, 0x3($8)\n"
		"\tlbu $2, 0x5($13)\n"
		".L00487C0C:\n"
		"\tbeql $4, $2, .L00487C28\n"
		"\tlbu $2, 0x0($13)\n"
		"\tlbu $2, 0x33($5)\n"
		"\tbne $4, $2, .L00487EDC\n"
		"\tlw $9, 0x24($11)\n"
		"\tb .L00487ED8\n"
		"\tdaddu $13, $8, $0\n"
		".L00487C28:\n"
		"\tbeql $14, $2, .L00487C4C\n"
		"\tlbu $3, 0x3($8)\n"
		"\tlbu $2, 0x30($5)\n"
		"\tlbu $3, 0x0($8)\n"
		"\tlbu $4, 0x0($13)\n"
		"\tsubu $3, $2, $3\n"
		"\tlw $9, 0x24($11)\n"
		"\tb .L00487EC8\n"
		"\tsubu $2, $2, $4\n"
		".L00487C4C:\n"
		"\tlbu $2, 0x3($13)\n"
		"\tbeq $3, $2, .L00487C64\n"
		"\tsubu $3, $16, $24\n"
		"\tsubu $2, $16, $2\n"
		"\tb .L00487EC8\n"
		"\tlw $9, 0x24($11)\n"
		".L00487C64:\n"
		"\tlbu $3, 0x4($8)\n"
		"\tlbu $2, 0x4($13)\n"
		"\tbeq $3, $2, .L00487C90\n"
		"\tdaddu $2, $3, $0\n"
		"\tbne $7, $2, .L00487EDC\n"
		"\tlw $9, 0x24($11)\n"
		"\tlbu $2, 0x4($13)\n"
		"\tbeq $7, $2, .L00487EE0\n"
		"\tdaddu $3, $9, $0\n"
		"\tb .L00487ED8\n"
		"\tdaddu $13, $8, $0\n"
		".L00487C90:\n"
		"\tlwc1 $f4, 0xc($8)\n"
		"\tlwc1 $f2, 0xc($13)\n"
		"\tc.eq.s $f4, $f2\n"
		"\tnop\n"
		"\tbc1tl .L00487D80\n"
		"\tlwc1 $f1, 0x10($8)\n"
		"\tlw $2, 0x24($11)\n"
		"\tlwc1 $f0, 0x70($11)\n"
		"\tlwc1 $f1, 0x24($2)\n"
		"\tmtc1 $0, $f3\n"
		"\tnop\n"
		"\tnop\n"
		"\tdiv.s $f0, $f0, $f1\n"
		"\tmul.s $f1, $f2, $f0\n"
		"\tmul.s $f2, $f4, $f0\n"
		"\tc.le.s $f2, $f3\n"
		"\tnop\n"
		"\tbc1f .L00487CFC\n"
		"\tdaddu $9, $2, $0\n"
		"\tc.le.s $f12, $f3\n"
		"\tnop\n"
		"\tbc1f .L00487CFC\n"
		"\tnop\n"
		"\tc.lt.s $f3, $f1\n"
		"\tnop\n"
		"\tbc1tl .L00487ED8\n"
		"\tdaddu $13, $8, $0\n"
		".L00487CFC:\n"
		"\tmtc1 $0, $f0\n"
		"\tnop\n"
		"\tc.lt.s $f0, $f2\n"
		"\tnop\n"
		"\tbc1f .L00487EE0\n"
		"\tdaddu $3, $9, $0\n"
		"\tc.lt.s $f0, $f12\n"
		"\tnop\n"
		"\tbc1f .L00487D38\n"
		"\tnop\n"
		"\tc.le.s $f1, $f0\n"
		"\tnop\n"
		"\tbc1tl .L00487ED8\n"
		"\tdaddu $13, $8, $0\n"
		"\tmtc1 $0, $f0\n"
		".L00487D38:\n"
		"\tnop\n"
		"\tc.lt.s $f0, $f2\n"
		"\tnop\n"
		"\tbc1f .L00487EE0\n"
		"\tdaddu $3, $9, $0\n"
		"\tc.lt.s $f0, $f12\n"
		"\tnop\n"
		"\tbc1fl .L00487EE4\n"
		"\taddiu $10, $10, 0x1\n"
		"\tsub.s $f1, $f1, $f2\n"
		"\tsub.s $f0, $f12, $f2\n"
		"\tdiv.s $f0, $f0, $f1\n"
		"\tc.lt.s $f0, $f5\n"
		"\tnop\n"
		"\tbc1fl .L00487EE4\n"
		"\taddiu $10, $10, 0x1\n"
		"\tb .L00487ED8\n"
		"\tdaddu $13, $8, $0\n"
		".L00487D80:\n"
		"\tlwc1 $f0, 0x10($13)\n"
		"\tmov.s $f2, $f1\n"
		"\tc.eq.s $f1, $f0\n"
		"\tnop\n"
		"\tbc1t .L00487E44\n"
		"\tmov.s $f3, $f0\n"
		"\tmul.s $f0, $f2, $f13\n"
		"\tmtc1 $0, $f1\n"
		"\tnop\n"
		"\tc.lt.s $f1, $f0\n"
		"\tnop\n"
		"\tbc1f .L00487DC8\n"
		"\tnop\n"
		"\tmul.s $f0, $f3, $f13\n"
		"\tc.le.s $f0, $f1\n"
		"\tnop\n"
		"\tbc1tl .L00487DFC\n"
		"\tdaddu $13, $8, $0\n"
		".L00487DC8:\n"
		"\tc.eq.s $f2, $f1\n"
		"\tnop\n"
		"\tbc1fl .L00487E08\n"
		"\tmul.s $f1, $f2, $f13\n"
		"\tc.eq.s $f13, $f1\n"
		"\tnop\n"
		"\tbc1fl .L00487E08\n"
		"\tmul.s $f1, $f2, $f13\n"
		"\tc.eq.s $f3, $f1\n"
		"\tnop\n"
		"\tbc1tl .L00487E08\n"
		"\tmul.s $f1, $f2, $f13\n"
		"\tdaddu $13, $8, $0\n"
		".L00487DFC:\n"
		"\tdaddu $15, $10, $0\n"
		"\tb .L00487EDC\n"
		"\tlw $9, 0x24($11)\n"
		".L00487E08:\n"
		"\tmtc1 $0, $f0\n"
		"\tnop\n"
		"\tc.lt.s $f0, $f1\n"
		"\tnop\n"
		"\tbc1f .L00487EDC\n"
		"\tlw $9, 0x24($11)\n"
		"\tsub.s $f1, $f3, $f2\n"
		"\tsub.s $f0, $f13, $f2\n"
		"\tdiv.s $f0, $f0, $f1\n"
		"\tc.lt.s $f0, $f5\n"
		"\tnop\n"
		"\tbc1f .L00487EE0\n"
		"\tdaddu $3, $9, $0\n"
		"\tb .L00487ED8\n"
		"\tdaddu $13, $8, $0\n"
		".L00487E44:\n"
		"\tbeql $11, $9, .L00487E9C\n"
		"\tlbu $3, 0x1($8)\n"
		"\tbeqz $9, .L00487E98\n"
		"\tandi $3, $25, 0xff\n"
		"\tlbu $2, 0x5($13)\n"
		"\tbeql $3, $2, .L00487E74\n"
		"\tlbu $2, 0x0($13)\n"
		"\tlbu $2, 0x33($5)\n"
		"\tbne $3, $2, .L00487EDC\n"
		"\tlw $9, 0x24($11)\n"
		"\tb .L00487ED8\n"
		"\tdaddu $13, $8, $0\n"
		".L00487E74:\n"
		"\tbeql $6, $2, .L00487E9C\n"
		"\tlbu $3, 0x1($8)\n"
		"\tlbu $2, 0x30($5)\n"
		"\tlbu $3, 0x0($8)\n"
		"\tlbu $4, 0x0($13)\n"
		"\tsubu $3, $2, $3\n"
		"\tlw $9, 0x24($11)\n"
		"\tb .L00487EC8\n"
		"\tsubu $2, $2, $4\n"
		".L00487E98:\n"
		"\tlbu $3, 0x1($8)\n"
		".L00487E9C:\n"
		"\tlbu $2, 0x1($13)\n"
		"\tbeq $3, $2, .L00487EDC\n"
		"\tlw $9, 0x24($11)\n"
		"\tlbu $2, 0x31($5)\n"
		"\tlbu $4, 0x1($13)\n"
		"\tsubu $3, $2, $3\n"
		"\tsubu $2, $2, $4\n"
		"\tblezl $3, .L00487EC0\n"
		"\tneg $3, $3\n"
		".L00487EC0:\n"
		"\tblezl $2, .L00487EC8\n"
		"\tneg $2, $2\n"
		".L00487EC8:\n"
		"\tslt $3, $3, $2\n"
		"\tbeqz $3, .L00487EE0\n"
		"\tdaddu $3, $9, $0\n"
		"\tdaddu $13, $8, $0\n"
		".L00487ED8:\n"
		"\tdaddu $15, $10, $0\n"
		".L00487EDC:\n"
		"\tdaddu $3, $9, $0\n"
		".L00487EE0:\n"
		"\taddiu $10, $10, 0x1\n"
		".L00487EE4:\n"
		"\tlbu $2, 0xc($3)\n"
		"\tslt $2, $10, $2\n"
		"\tbnez $2, .L00487B38\n"
		"\tsll $2, $10, 2\n"
		".L00487EF4:\n"
		"\tld $16, 0x0($29)\n"
		"\tdaddu $2, $15, $0\n"
		"\tjr $31\n"
		"\taddiu $29, $29, 0x10\n"
		".set at\n.set reorder\n" GAME_ASM_TAIL(MB_GetBestAnimSlow) : : : "memory");
}

GAME_SECTION(MB_UseLinearAnim) int MB_UseLinearAnim(float desiredSpeed, float compareSpeed, float animSpeed)
{
	int ret;
	if (desiredSpeed <= 0.0f) {
		ret = 0;
		if (animSpeed <= 0.0f && 0.0f < compareSpeed) return 1;
	} else {
		ret = 0;
		if (0.0f < animSpeed) {
			if (compareSpeed <= 0.0f) return 1;
			ret = 1;
			if (!((desiredSpeed - animSpeed) / (compareSpeed - animSpeed) < 0.5f)) ret = 0;
		}
	}
	return ret;
}

int MB_GetBestAnimSlow(moby *pMoby, MoveVars_V2 *pMoveVars, int desired_mot, int desired_mot_dir, float desired_speed, float desired_turn) __asm__("MB_GetBestAnimSlow");

/* MB_GetBestAnimFast uses the C compiler in moveAnim.c. */

JUNK_ASM(func_004887B0,
	"\taddiu $29, $29, 0x50\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x20\n"
	"\tnop\n");

GAME_SECTION(MB_SetMoveElevation) int MB_SetMoveElevation(moby *pMoby, int elev)
{
	MoveVars_V2 *pVars = MB_GetMoveVars(pMoby);
	int old;
	if (!pVars) return 0;
	old = pVars->elv_state;
	if (old != elev) {
		pVars->elv_state = elev;
		pVars->dirty = 1;
	}
	return old;
}

GAME_SECTION(MB_GetMoveElevation) int MB_GetMoveElevation(moby *pMoby)
{
	MoveVars_V2 *pVars = MB_GetMoveVars(pMoby);
	if (!pVars) return -1;
	return pVars->elv_state;
}

JUNK_ASM(func_00488850,
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x20\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n");

GAME_SECTION(MB_SetMoveDistanceThresholds) int MB_SetMoveDistanceThresholds(moby *pMoby, float collDist, float stopDist, float walkDist, float runDist)
{
	MoveVars_V2 *pMoveVars = MB_GetMoveVars(pMoby);
	if (!pMoveVars) return 0;
	pMoveVars->collRadius = collDist;
	pMoveVars->stopDist = stopDist;
	pMoveVars->walkDist = walkDist;
	pMoveVars->runDist = runDist;
	return 1;
}

GAME_SECTION(MB_SetMoveSpeedLimits) int MB_SetMoveSpeedLimits(moby *pMoby, float accel, float decel, float walkSpeed, float runSpeed, float strafeSpeed, float backSpeed, float flySpeed)
{
	MoveVars_V2 *pMoveVars = MB_GetMoveVars(pMoby);
	if (!pMoveVars) return 0;
	pMoveVars->linearAccel = accel;
	pMoveVars->linearDecel = decel;
	pMoveVars->walkSpeed = walkSpeed;
	pMoveVars->runSpeed = runSpeed;
	pMoveVars->strafeSpeed = strafeSpeed;
	pMoveVars->backSpeed = backSpeed;
	pMoveVars->flySpeed = flySpeed;
	return 1;
}

GAME_SECTION(MB_SetMoveAngularSpeeds) int MB_SetMoveAngularSpeeds(moby *pMoby, float angular_accel, float angular_decel, float angular_limit)
{
	MoveVars_V2 *pMoveVars = MB_GetMoveVars(pMoby);
	if (!pMoveVars) return 0;
	pMoveVars->angularAccel = angular_accel;
	pMoveVars->angularDecel = angular_decel;
	pMoveVars->angularLimit = angular_limit;
	return 1;
}

GAME_SECTION(MB_SetMoveDamper) int MB_SetMoveDamper(moby *pMoby, float amount, int ticks)
{
	MoveVars_V2 *pMoveVars = MB_GetMoveVars(pMoby);
	if (!pMoveVars) return 0;
	if ((pMoveVars->flags & 0x20) && ticks > 0) {
		pMoveVars->moveDamper = amount;
		pMoveVars->moveDamperTimer = ticks;
		pMoveVars->dirty = 1;
	} else {
		pMoveVars->moveDamper = 1.0f;
		pMoveVars->moveDamperTimer = 0;
	}
	return 1;
}

GAME_SECTION(MB_GetMoveDamper) float MB_GetMoveDamper(moby *pMoby)
{
	MoveVars_V2 *pVars = MB_GetMoveVars(pMoby);
	float ret = 1.0f;
	if (pVars && (pVars->flags & 0x20)) ret = pVars->moveDamper;
	return ret;
}
