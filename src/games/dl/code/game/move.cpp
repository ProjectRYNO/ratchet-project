#include "common.h"
#include "game_section.h"
#include "game_vu0.h"
#include "mathfunc_inline.h"
#include "mobyutil.h"
#include "mobyfunc.h"
#include "mobyanim_c.h"
#include "move.h"
#include "FXSpawn.h"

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

struct ReactVars {
	/* 0x00 */ char unk00[0x15];
	/* 0x15 */ unsigned char deathState;
	/* 0x16 */ unsigned char deathEffectState;
	/* 0x17 */ unsigned char deathStateType;
	/* 0x18 */ char unk18[0x48 - 0x18];
	/* 0x48 */ int deathType;
	/* 0x4c */ char unk4c[0x60 - 0x4c];
	/* 0x60 */ unsigned short effectTimers[1];
};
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

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/move", MB_Move_2);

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

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/move", MB_ProcessDamage_2___dupe2);

GAME_SECTION(MB_ProcessDamage_2) void MB_ProcessDamage_2(moby *pMoby, float &hpDamage, COLL_DAM_OUT *cdo)
{
	char hitPart;
	float friendDamage;
	vec4 hitPos;
	MB_ProcessDamage_2___dupe2(pMoby, hpDamage, &friendDamage, &hitPos, &hitPart, cdo);
}

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/move", MB_UpdateReaction_2);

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

TargetVars *MB_getTargetVars(moby *) __asm__("MB_getTargetVars");
/* FXUtilsInterface::DrawPinchDistort; the interface object sits 8 bytes into FXSpawn. */
void FXU_DrawPinchDistort(void *pFX, mtx4 *matrix, int iSectors, float fPinchFactor, float fRot, int iEdgeRGBA, int iCenterRGBA, int iMaskEdgeRGBA, int iMaskCenterRGBA, int maskTex, int bufferTex) __asm__("DrawPinchDistort");
/* (0, 0, 1, 0). */
static inline s128 mveUnitZ()
{
	s128 res;
	VU0_ASM("vmr32.xyzw %0, vf0" : "=j"(res));
	return res;
}
/* Normalize *p in memory, as retail's inlined vec4 normalize does. The first call keeps
   the squared length in a copy of one and stores it after starting the rsqrt; the second
   sums into the squares and stores it first. */
static inline void mveNormalize(vec4 *p, s128 v, s128 one, s128 *tmp, int first)
{
	s128 prod = vecSquareFree(v);
	s128 sum;
	register s64 len __asm__("$2");
	accSum2(prod);
	if (first) {
		sum = accAddZ(one, prod);
		len = vecBits(sum);
		qInvSqrt(sum);
		tmp[0] = sum;
	} else {
		sum = prod;
		VU0_ASM("vmaddz.x %0, %1, %0z" : "+j"(sum) : "j"(one));
		len = vecBits(sum);
		tmp[0] = sum;
		qInvSqrt(sum);
	}
	if (len) {
		qWait();
		v = p->v;
		v = qScale3Free(v);
		p->v = v;
	} else {
		v = vecZero3Free();
		p->v = v;
		tmp[1] = v;
	}
}
void MVE_DrawImpactEffect(moby *pMoby) __asm__("MVE_DrawImpactEffect");
/* Not byte-exact yet: 123 instruction words differ from retail (scheduling: retail interleaves the target-height and velocity offset of the matrix origin with the first normalize, and VU register assignment differs). */
GAME_SECTION(MVE_DrawImpactEffect) void MVE_DrawImpactEffect(moby *pMoby)
{
	MoveVars_V2 *pMVars = MB_GetMoveVars(pMoby);
	ReactVars *pRVars = MB_getReactVars(pMoby);
	TargetVars *pTVars = MB_getTargetVars(pMoby);
	if (pRVars && pMVars && pTVars) {
		mtx4 mtx;
		/* A one-element array, so up gets its stack slot ahead of the normalize temporaries. */
		vec4 up[1];
		{
		s128 tmp[2];
		vec4 fwd;
		vec4 side;
		mtx4 *pMtx = &mtx;
		float fPinchFactor = (float)pRVars->effectTimers[4] / 6.0f;
		s128 pos = pMoby->pos.v;
		s128 upv = mveUnitZ();
		s128 back = vecSub3(vecCopy(pos), pMVars->vel.v);
		s128 dir = vecSub3(vecCopy(pos), back);
		up[0].v = upv;
		s128 one = vecOneFree();
		s128 upc = vecCopy(upv);
		pos = vecAddZ(pos, vecFromBits(pTVars->targetHeight));
		pos = vecSub3(pos, vecScale3(pMVars->vel.v, vecFromBits(0x41200000)));
		fwd.v = dir;
		mveNormalize(&fwd, dir, one, tmp, 1);
		{
			s128 f = fwd.v;
			s128 s = vecCopy(f);
			VU0_OP("vopmula.xyz ACC, %0, %1" : : "j"(upc), "j"(f));
			VU0_OP("vopmsub.xyz %0, %0, %1" : "+j"(s) : "j"(upc));
			side.v = s;
			mveNormalize(&side, s, one, tmp, 0);
			s = side.v;
			{
				float scale = (1.0f - fPinchFactor) * 3.0f;
				VU0_OP("vopmula.xyz ACC, %0, %1" : : "j"(f), "j"(s));
				pMtx->m_v3.v = pos;
				pMtx->m_v0.v = f;
				pMtx->m_v1.v = s;
				VU0_OP("vopmsub.xyz %0, %0, %1" : "+j"(s) : "j"(f));
				pMtx->m_v2.v = s;
				{
					s128 k = vecFromBits(vecFromFloatFree(scale));
					mtx.m_v0.v = vecScale3Free(mtx.m_v0.v, k);
					mtx.m_v1.v = vecScale3Free(mtx.m_v1.v, k);
					mtx.m_v2.v = vecScale3Free(mtx.m_v2.v, k);
				}
			}
		}
		FXU_DrawPinchDistort((char *)&FXSpawn + 8, pMtx, 8, fPinchFactor, 0.0f, 0x7f808080, 0x7f808080, 0x80808080, 0x80808080, 0x4d, -1);
		}
	}
}

JUNK_ASM(func_00483648,
	"\taddiu $29, $29, 0x170\n"
	"\tnop\n");

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/move", MVE_GetGroundInfo2);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/move", MVE_Collision2);

void MB_snapAnim(MobyInstance *, int, float) __asm__("MB_snapAnim");
int MB_MoveSystemInit(moby *) __asm__("MB_MoveSystemInit");
/* Not byte-exact yet: 108 instruction words differ from retail (retail hoists 60.0f into $f20 but rematerializes the other loop constants; the goto loop keeps them all in the loop). */
GAME_SECTION(MB_MoveSystemInit) int MB_MoveSystemInit(moby *pMoby)
{
	MoveVars_V2 *pMoveVars = MB_GetMoveVars(pMoby);
	if (!pMoveVars) return 0;
	pMoby->modeBits |= 0x100;
	pMoveVars->effectorFlags = 0x3f;
	pMoveVars->elv_state = 1;
	pMoveVars->flags = 0x3278;
	pMoveVars->internalFlags = 0x800;
	pMoveVars->moveDamper = 1.0f;
	pMoveVars->bodyAngularSpeed = 0.0f;
	pMoveVars->linearSpeed = 0.0f;
	pMoveVars->linearLimit = 0.0f;
	pMoveVars->pAttach = 0;
	pMoveVars->attachJoint = -1;
	pMoveVars->arrestedTimer = 0;
	pMoveVars->lostTimer = 0;
	pMoveVars->moveDamperTimer = 0;
	float facing = pMoby->rot.z;
	pMoveVars->legFacing = facing;
	pMoveVars->blend = 10;
	pMoveVars->attachGroupCache = -1;
	pMoveVars->passThruSurfaceType = -1;
	pMoveVars->avoidHotspots = 0x395b;
	pMoveVars->passThruHotspots = 0x2003;
	pMoveVars->slopeLimit = 1.0471976f;
	pMoveVars->gravity = 20.0f;
	pMoveVars->bodyFacing = facing;
	pMoveVars->groupCache = -1;
	pMoveVars->effectorOverrideList = 0;
	pMoveVars->effectorOverrideCount = 0;
	pMoveVars->passThruSurface = 0.0f;
	vecStoreZero(pMoveVars->arrestedPos.v);
	vecStoreZero(pMoveVars->vel.v);
	vecStoreZero(pMoveVars->jumpVel.v);
	vecStoreZero(pMoveVars->groundNormal.v);
	int i;
	MoveAnimData *pAnim;
	i = 0;
	if (((MoveMobyClass *)pMoby->pClass)->seqCnt <= 0) return 1;
loop:
	pAnim = ((MoveMobyClass *)pMoby->pClass)->seqs[i]->pInfo->pData;
	if (pAnim) {
		if (!MB_GetAnimData(pMoby)) MB_snapAnim(pMoby, i, 0.0f);
		if (!(pAnim->flags & 0x80000000)) {
			pAnim->flags |= 0x80000000;
			pAnim->speed = fabsf(pAnim->speed / 60.0f);
			pAnim->turnSpeed = pAnim->turnSpeed / 60.0f;
		}
		if ((*(unsigned int *)pAnim & 0xff0000ff) == 0x1000000) pMoveVars->internalFlags |= 0x10000;
		if (pAnim->dir == 1) pMoveVars->internalFlags |= 1;
		else if ((unsigned char)(pAnim->dir - 2) < 2) pMoveVars->internalFlags |= 2;
		if (pAnim->react == 2) pMoveVars->internalFlags |= 0x2000;
		else if (pAnim->react == 3) pMoveVars->internalFlags |= 0x4000;
		else if (pAnim->react == 4) pMoveVars->internalFlags |= 0x8000;
	}
	if (++i < ((MoveMobyClass *)pMoby->pClass)->seqCnt) goto loop;
	return 1;
}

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

/* Not byte-exact yet: 12 instruction words differ from retail (register allocation/scheduling only). */
GAME_SECTION(MB_IncomingMayaFrameTrigger) int MB_IncomingMayaFrameTrigger(moby *pMoby, float frameTrig)
{
	float frameCurr = MB_IncomingAnimationMayaFrame(pMoby);
	int iframeTrig = (int)(frameTrig * 4096.0f + 0.5f);
	int iframeCurr = (int)(frameCurr * 4096.0f + 0.5f);
	int iframePrev = (int)((frameCurr - pMoby->animSpeed * 0.5f) * 4096.0f + 0.5f);
	int b;
	if (pMoby->animSpeed < 0.0f) {
		if (iframeTrig < iframeCurr) return 0;
		b = iframeTrig < iframePrev;
	} else {
		if (iframeCurr < iframeTrig) return 0;
		b = iframePrev < iframeTrig;
	}
	return b != 0;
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

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/move", MB_HandleDeath);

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

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/move", MB_UpdateReactionEffects);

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
void GetMobyAmbientLights(moby *pMoby, int *r, int *g, int *b) __asm__("GetMobyAmbientLights");
void SetMobyAmbientLights(moby *pMoby, int r, int g, int b) __asm__("SetMobyAmbientLights");

void MB_MoveSystemUpdateAttach(MobyInstance *pMoby, MoveVars_V2 *pMoveVars) __asm__("MB_MoveSystemUpdateAttach");
/* Not byte-exact yet: 79 instruction words differ from retail (stack slots of axis and q are swapped, and register allocation of the quaternion rotation). */
GAME_SECTION(MB_MoveSystemUpdateAttach) void MB_MoveSystemUpdateAttach(MobyInstance *pMoby, MoveVars_V2 *pMoveVars)
{
	mtx4 rMtx;
	s128 tmp[2];
	vec4 q;
	vec4 axis;
	float bodyAngDiff;
	int r;
	int g;
	int b;
	bodyAngDiff = FastSubRots(pMoveVars->bodyFacing, pMoveVars->legFacing);
	GetMobyJointMatrix(pMoby, pMoveVars->attachJoint, rMtx);
	{
		vec4 *p = &axis;
		s128 one = vecOneFree();
		register s128 v __asm__("vf2") = rMtx.m_v2.v;
		s128 prod;
		register s128 sum __asm__("vf1");
		register s64 len __asm__("$2");
		s128 row0;
		prod = vecSquareFree(v);
		accSum2(prod);
		sum = accAddZAny(one, prod);
		row0 = rMtx.m_v0.v;
		len = vecBits(sum);
		axis.v = v;
		qInvSqrt(sum);
		tmp[0] = sum;
		if (len) {
			qWait();
			v = p->v;
			v = qScale3Free(v);
			p->v = v;
		} else {
			v = vecZero3Free();
			tmp[1] = v;
			axis.v = v;
		}
		{
			s128 a = axis.v;
			s128 sqrt2 = vecFromBitsFree(0x3fb504f3);
			s128 zero;
			s128 sc;
			register s128 ang __asm__("vf15");
			int scBits;
			s128 qv;
			s128 t;
			VU0_OP("vsub.xyzw %0, vf0, vf0" : "=j"(zero));
			ang = vecFromBitsFree(floatBits(bodyAngDiff * 0.5f));
			VU0_OP("vcallms %2\n\tqmfc2.i %0, %1" : "=r"(scBits), "+j"(ang) : "i"(VU0_SIN_COS));
			sc = vecFromBitsFree(scBits);
			VU0_OP("vmulx.xyz %0, %0, %1x" : "+j"(a) : "j"(sc));
			VU0_OP("vsuby.w %0, %1, %2y" : "+j"(a) : "j"(zero), "j"(sc));
			vecStore(q.v, a);
			qv = vecLoad(q.v);
			VU0_OP("vmulx.xyzw %0, %0, %1x" : "+j"(qv) : "j"(sqrt2));
			VU0_OP("vopmula.xyz ACC, %1, %2" : "=j"(t) : "j"(qv), "j"(row0));
			VU0_OP("vmsubaw.xyz ACC, %1, %2w" : "+j"(t) : "j"(row0), "j"(qv));
			VU0_OP("vopmsub.xyz %0, %1, %2" : "+j"(t) : "j"(row0), "j"(qv));
			VU0_OP("vopmula.xyz ACC, %1, %2" : "=j"(sc) : "j"(qv), "j"(t));
			VU0_OP("vmaddaw.xyz ACC, %1, vf0w" : "+j"(sc) : "j"(row0));
			VU0_OP("vopmsub.xyz %0, %1, %2" : "+j"(row0) : "j"(t), "j"(qv), "j"(sc));
			rMtx.m_v0.v = row0;
		}
	}
	{
		s128 r2 = vecLoad(rMtx.m_v2.v);
		s128 r0 = vecLoad(rMtx.m_v0.v);
		s128 acc;
		VU0_OP("vopmula.xyz ACC, %1, %2" : "=j"(acc) : "j"(r2), "j"(r0));
		VU0_OP("vopmsub.xyz %0, %0, %1" : "+j"(r0) : "j"(r2), "j"(acc));
		rMtx.m_v1.v = r0;
		if (pMoveVars->pAttach->modeBits & 0x8000) {
			s128 neg = vecFromBitsFree(0xbf800000);
			VU0_OP("vmulx.xyz %0, %0, %1x" : "+j"(r0) : "j"(neg));
			rMtx.m_v1.v = r0;
		}
	}
	pMoveVars->pAttach->pos = rMtx.m_v3;
	pMoveVars->pAttach->rMtx.m_v0 = rMtx.m_v0;
	pMoveVars->pAttach->rMtx.m_v1 = rMtx.m_v1;
	pMoveVars->pAttach->rMtx.m_v2 = rMtx.m_v2;
	pMoveVars->pAttach->scale = pMoveVars->pAttach->pClass->gScale * (pMoby->scale / pMoby->pClass->gScale);
	if (pMoby->modeBits & 1)
		pMoveVars->pAttach->modeBits |= 1;
	else
		pMoveVars->pAttach->modeBits &= ~1;
	GetMobyAmbientLights(pMoby, &r, &g, &b);
	SetMobyAmbientLights(pMoveVars->pAttach, r, g, b);
	if (pMoveVars->reaction_state)
		pMoveVars->pAttach->animSpeed = pMoby->animSpeed;
}

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/move", MVE_SpawnWaterSplash);

GAME_SECTION(MVE_SpawnLavaSplash) void MVE_SpawnLavaSplash(moby *pMoby, MoveVars_V2 *pMoveVars)
{
}

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/move", MVE_SpawnHitGroundDust);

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

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/move", MB_MoveSystemUpdate);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/move", MB_SetMoveAnim);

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
int MB_GetBestAnimFast(moby *pMoby, MoveVars_V2 *pMoveVars, int desired_mot, int desired_mot_dir, float desired_speed, float desired_turn) __asm__("MB_GetBestAnimFast");

/* cache[index], widened to the neighbouring entries (clamped to 0..max) until it overlaps animSelect or range steps are done. */
static inline AnimCacheBitField gbaWiden(unsigned long *cache, int index, int max, int range, AnimCacheBitField animSelect)
{
	AnimCacheBitField bits = cache[index];
	int i;
	if (!(bits & animSelect)) {
		i = 0;
		do {
			int hi;
			int lo;
			i++;
			hi = index + i;
			lo = index - i;
			if (hi > max)
				hi = max;
			if (lo < 0)
				lo = 0;
			bits |= cache[hi] | cache[lo];
		} while (!(bits & animSelect) && i < range);
	}
	return bits;
}

/* Walks the selected animations and keeps the one whose speeds best fit the request. */
static inline int gbaPick(moby *pMoby, AnimCacheBitField animSelect, float desired_speed, float desired_turn)
{
	float bestLinSpeed = 0.0f;
	float bestAngSpeed = 0.0f;
	int bestIndex = -1;
	int animIndex = 0;
	for (; animSelect; animSelect >>= 1, animIndex++) {
		if (animSelect & 1) {
			float *pAnim = *(float **)((char *)pMoby->pClass->seqs[animIndex]->animInfo + 4);
			float linearSpeed = pAnim[3] * (pMoby->scale / pMoby->pClass->gScale);
			float angularSpeed = pAnim[4];
			if (bestIndex < 0)
				goto take;
			if (linearSpeed == bestLinSpeed) {
				if (angularSpeed != bestAngSpeed) {
					if ((angularSpeed * desired_turn > 0.0f && bestAngSpeed * desired_turn <= 0.0f) ||
						(angularSpeed == 0.0f && desired_turn == 0.0f && bestAngSpeed != 0.0f))
						goto take;
					if (angularSpeed * desired_turn > 0.0f && (desired_turn - angularSpeed) / (bestAngSpeed - angularSpeed) < 0.5f)
						goto take;
				}
			} else if (desired_speed == 0.0f) {
				if (desired_turn != 0.0f && bestAngSpeed == 0.0f && 0.0f < linearSpeed)
					goto take;
			} else if (MB_UseLinearAnim(desired_speed, bestLinSpeed, linearSpeed)) {
			take:
				bestAngSpeed = angularSpeed;
				bestLinSpeed = linearSpeed;
				bestIndex = animIndex;
			}
		}
	}
	return bestIndex;
}

/* Not byte-exact yet: 504 instruction words differ from retail (retail inlines the pick loop into both cache paths; ours shares one). */
GAME_SECTION(MB_GetBestAnimFast) int MB_GetBestAnimFast(moby *pMoby, MoveVars_V2 *pMoveVars, int desired_mot, int desired_mot_dir, float desired_speed, float desired_turn)
{
	MoveVarsAnimCache *pCache;
	int desired_react;
	int desired_act;
	int desired_elv;
	int desired_alert;
	AnimCacheBitField animSelect;
	AnimCacheBitField newAnimSelect;
	AnimCacheBitField bits;
	unsigned long *pReact;

	if (pMoby == pMoveVars->pAttach)
		pCache = pMoveVars->pAttachAnimCache;
	else
		pCache = pMoveVars->pAnimCache;
	if (!pCache)
		return MB_GetBestAnimSlow(pMoby, pMoveVars, desired_mot, desired_mot_dir, desired_speed, desired_turn);
	desired_react = pMoveVars->reaction_state;
	desired_act = pMoveVars->action_state;
	desired_elv = pMoveVars->elv_state;
	desired_alert = pMoveVars->alert_state;
	if (pMoby == pMoveVars->pAttach) {
		animSelect = pMoveVars->attachGroupCache;
	} else if (!pMoveVars->pAttach || !desired_elv) {
		animSelect = pMoveVars->groupCache;
	} else {
		animSelect = pMoveVars->groupCache;
		pReact = &pCache->reactCache[desired_react];
		newAnimSelect = animSelect & *pReact;
		if (!newAnimSelect && desired_react > 0) {
			do {
				pReact--;
				newAnimSelect = animSelect & *pReact;
				desired_react--;
				if (newAnimSelect)
					break;
			} while (desired_react > 0);
		}
		animSelect = newAnimSelect;
		bits = gbaWiden(pCache->motCache, desired_mot, 4, 2, animSelect);
		animSelect &= bits;
		newAnimSelect = animSelect & pCache->dirCache[desired_mot_dir];
		if (newAnimSelect)
			animSelect = newAnimSelect;
		newAnimSelect = animSelect & pCache->actCache[desired_act];
		if (!newAnimSelect)
			newAnimSelect = animSelect & pCache->actCache[0];
		animSelect = newAnimSelect;
		bits = gbaWiden(pCache->elvCache, desired_elv, 4, 5, animSelect);
		animSelect &= bits;
		bits = gbaWiden(pCache->alertCache, desired_alert, 3, 4, animSelect);
		animSelect &= bits;
		goto pick;
	}
	pReact = &pCache->reactCache[desired_react];
	newAnimSelect = animSelect & *pReact;
	if (!newAnimSelect && desired_react > 0) {
		do {
			pReact--;
			newAnimSelect = animSelect & *pReact;
			desired_react--;
			if (newAnimSelect)
				break;
		} while (desired_react > 0);
	}
	animSelect = newAnimSelect;
	newAnimSelect = animSelect & pCache->actCache[desired_act];
	if (!newAnimSelect)
		newAnimSelect = animSelect & pCache->actCache[0];
	animSelect = newAnimSelect;
	if (desired_mot != 2) {
		bits = gbaWiden(pCache->elvCache, desired_elv, 4, 4, animSelect);
		animSelect &= bits;
	}
	bits = gbaWiden(pCache->motCache, desired_mot, 4, 2, animSelect);
	animSelect &= bits;
	newAnimSelect = animSelect & pCache->dirCache[desired_mot_dir];
	if (newAnimSelect)
		animSelect = newAnimSelect;
	bits = gbaWiden(pCache->alertCache, desired_alert, 3, 3, animSelect);
	animSelect &= bits;
pick:
	return gbaPick(pMoby, animSelect, desired_speed, desired_turn);
}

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
