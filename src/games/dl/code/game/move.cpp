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

extern COLLOUTPUT CollOutput __asm__("CollOutput");
extern int worldUpdateTime __asm__("worldUpdateTime");
int CollLine_Fix(vec4 *start, vec4 *end, int flags, moby *pIgnore, void *pOut) __asm__("CollLine_Fix");
int CollHotspot() __asm__("CollHotspot");
void MVE_GetGroundInfo2(moby *pMoby, MoveVars_V2 *pMoveVars, vec4 &pos, float checkDist) __asm__("MVE_GetGroundInfo2");

static inline s128 mveAddZ(s128 v, float f)
{
	VU0_OP("vaddx.z %0, %0, %1x" : "+j"(v) : "j"(vecFromBits(floatBits(f))));
	return v;
}

static inline s128 mveSubZ(s128 v, float f)
{
	VU0_OP("vsubx.z %0, %0, %1x" : "+j"(v) : "j"(vecFromBits(floatBits(f))));
	return v;
}

/* Angle of a surface normal above the horizontal plane. */
static inline float mveSlope(s128 n)
{
	s128 sq;
	s128 h;
	float z;
	VU0_OP("vmul.xyzw %0, %1, %1\n\tvaddy.x %0, %0, %0y" : "=&j"(sq) : "j"(n));
	qSqrt(sq);
	z = vecZFloat(n);
	qWait();
	VU0_OP("vaddq.x %0, vf0, Q" : "=j"(h));
	return FastArcTan(z, vecXFloat(h));
}

/* How deep pos sits in a pass-through surface at height z, from 0 (clear) to 1 (fully in). */
static inline float mvePassDepth(float z, vec4 &pos, float radius)
{
	return 1.0f - fastAbs(z - (((vec4f *)&pos)->z + radius)) / radius;
}

/* Casts a line down through pos to find the ground under the moby, handling pass-through surfaces
   (water and the like) on the way. */
/* Not byte-exact yet: 273 instruction words differ from retail (register allocation/scheduling only). */
GAME_SECTION(MVE_GetGroundInfo2) void MVE_GetGroundInfo2(moby *pMoby, MoveVars_V2 *pMoveVars, vec4 &pos, float checkDist)
{
	vec4 top;
	vec4 btm;
	int collFlags;
	int restore;
	int hs;
	float s;

	top.v = mveAddZ(pos.v, pMoveVars->maxStepUp + 0.1f);
	if (checkDist <= 0.0f) {
		float extra;
		if (pMoveVars->offGround > 0 || MB_GetMoveReaction(pMoby))
			extra = 16.0f;
		else
			extra = 2.0f;
		checkDist = pMoveVars->maxStepDown + extra;
	}
	btm.v = mveSubZ(pos.v, checkDist);
	collFlags = 4;
	if (pMoveVars->reaction_state < 3) {
		if (pMoveVars->flags & 0x2000)
			collFlags = 0x14;
	} else if (pMoveVars->flags & 0x4000) {
		collFlags = 0x14;
	}
	if (pMoveVars->flags & 0x200)
		collFlags |= 2;
	restore = 0;
	if (pMoveVars->pAttach)
		restore = pMoveVars->pAttach->collData != 0;
	if (restore)
		pMoveVars->pAttach->collData = 0;
	pMoveVars->pGroundMoby = 0;
	pMoveVars->groundHotspot = -1;
	pMoveVars->passThruSurface = 0.0f;
	pMoveVars->numColl++;
	if (!CollLine_Fix(&top, &btm, collFlags, pMoby, 0)) {
		pMoveVars->passThruSurfaceType = -1;
		pMoveVars->groundNormal.v = 0;
		pMoveVars->groundZ = 0.0f;
		pMoveVars->pGroundMoby = 0;
		pMoveVars->groundHotspot = -1;
		pMoveVars->groundSlope = 0.0f;
	} else {
		hs = CollHotspot();
		pMoveVars->groundHotspot = hs;
		if ((pMoveVars->flags & 0x1000) && hs >= 0 && ((pMoveVars->passThruHotspots >> hs) & 1)) {
			pMoveVars->passThruSurfaceType = hs;
			s = mvePassDepth(((vec4f *)&CollOutput.ip)->z, pos, pMoveVars->collRadius);
			pMoveVars->passThruSurface = s;
			pMoveVars->passThruNormal = CollOutput.normal;
			pMoveVars->passThruPoint = CollOutput.ip;
			pMoveVars->passThruSurface = (s <? 1.0f) >? 0.0f;
			pMoveVars->numColl++;
			if (CollLine_Fix(&top, &btm, collFlags | 0x20 | hs << 8, pMoby, 0)) {
				pMoveVars->groundZ = ((vec4f *)&CollOutput.ip)->z;
				pMoveVars->pGroundMoby = CollOutput.pMoby;
				pMoveVars->groundSlope = mveSlope(CollOutput.normal.v);
				pMoveVars->groundNormal = CollOutput.normal;
			} else {
				s128 up;
				VU0_OP("vmr32.xyzw %0, vf0" : "=j"(up));
				pMoveVars->groundSlope = 0.0f;
				pMoveVars->groundNormal.v = up;
				pMoveVars->pGroundMoby = 0;
				pMoveVars->groundZ = ((vec4f *)&pMoveVars->passThruPoint)->z - 0.2f;
			}
			goto done;
		}
		pMoveVars->groundZ = ((vec4f *)&CollOutput.ip)->z;
		pMoveVars->pGroundMoby = CollOutput.pMoby;
		pMoveVars->groundSlope = mveSlope(CollOutput.normal.v);
		if (pMoveVars->groundHotspot == 14) {
			pMoveVars->groundNormal = CollOutput.normal;
			pMoveVars->passThruSurfaceType = pMoveVars->groundHotspot;
			s = mvePassDepth(pMoveVars->groundZ + 0.2f, pos, pMoveVars->collRadius);
			pMoveVars->passThruSurface = s;
			pMoveVars->passThruNormal = CollOutput.normal;
			pMoveVars->passThruSurface = (s <? 1.0f) >? 0.0f;
			pMoveVars->passThruPoint.v = CollOutput.ip.v;
			pMoveVars->passThruPoint.v = mveAddZ(CollOutput.ip.v, 0.2f);
			goto done;
		}
		pMoveVars->groundNormal = CollOutput.normal;
		pMoveVars->passThruSurfaceType = -1;
	}
	pMoveVars->passThruSurface = 0.0f;
done:
	if (restore)
		pMoveVars->pAttach->collData = (int *)pMoveVars->pAttach->pClass->collision;
	pMoveVars->groundCheckFrame = worldUpdateTime;
}

int CollSphere_Fix(vec4 *pos, int flags, moby *pSkip, float radius) __asm__("CollSphere_Fix");
void MB_HeroOnlyCollOn() __asm__("MB_HeroOnlyCollOn");
void MB_HeroOnlyCollOff() __asm__("MB_HeroOnlyCollOff");
bool MVE_Collision2(moby *pMoby, MoveVars_V2 *pMoveVars, bool bounce) __asm__("MVE_Collision2");

/* x = dot3(a, b); the other lanes keep one. */
static inline s128 mvcDot(s128 a, s128 b, s128 one)
{
	s128 sq;
	VU0_OP("vmul.xyzw %0, %1, %2\n\tvadday.x ACC, %0, %0y\n\tvmaddz.x %0, %3, %0z" : "=&j"(sq) : "j"(a), "j"(b), "j"(one));
	return sq;
}

/* n scaled by num / |n|, or zero when n has no length. */
static inline s128 mvcScaleTo(s128 n, float num, s128 one)
{
	s128 sq = mvcDot(n, n, one);
	qRsqrt(vecFromBits(floatBits(num)), sq);
	if (vecBits(sq)) {
		qWait();
		return qScale3Free(n);
	}
	return vecZero3Free();
}

/* Sweeps the moby's collision sphere along its velocity (up to four passes), pushing it out of what it
   hits or bouncing off it, and noting pass-through surfaces. Returns whether it was pushed. */
/* Not byte-exact yet: 345 instruction words differ from retail (register allocation/scheduling only). */
GAME_SECTION(MVE_Collision2) bool MVE_Collision2(moby *pMoby, MoveVars_V2 *pMoveVars, bool bounce)
{
	vec4 spherePos;
	int collFlags;
	int coll;
	int hit;
	int i;
	int hs;
	s128 one;
	moby *pIgnore;

	pMoveVars->pBumpMoby = 0;
	if (pMoveVars->flags & 4)
		MB_HeroOnlyCollOn();
	if (pMoveVars->pAttach)
		pMoveVars->pAttach->collData = 0;
	pIgnore = pMoveVars->pIgnoreCollMoby;
	if (pIgnore) {
		if (pIgnore->state == 0xfe || pIgnore->state == 0xfd)
			pMoveVars->pIgnoreCollMoby = 0;
		else
			pIgnore->collData = 0;
	}
	collFlags = 4;
	if (pMoveVars->reaction_state < 3) {
		if (pMoveVars->flags & 0x2000)
			collFlags = 0x14;
	} else if (pMoveVars->flags & 0x4000) {
		collFlags = 0x14;
	}
	one = vecOneFree();
	if (pMoveVars->flags & 1)
		collFlags |= 2;
	coll = 0;
	for (i = 0; i < 4; i++) {
		hit = 0;
		spherePos.v = vecAdd3(pMoveVars->vel.v, pMoby->pos.v);
		VU0_OP("vaddx.z %0, %0, %1x" : "+j"(spherePos.v) : "j"(vecFromBits(floatBits(pMoveVars->collRadius + pMoveVars->maxStepUp))));
		pMoveVars->numColl++;
		if (!CollSphere_Fix(&spherePos, collFlags, pMoby, pMoveVars->collRadius))
			break;
		hs = CollHotspot();
		if ((pMoveVars->flags & 0x1000) && !(collFlags & 0x20) && hs >= 0 && ((pMoveVars->passThruHotspots >> hs) & 1)) {
			s128 d;
			s128 nn;
			s128 len;
			float s;
			pMoveVars->passThruSurfaceType = hs;
			d = mvcDot(vecSub3(spherePos.v, CollOutput.ip.v), CollOutput.normal.v, one);
			nn = mvcDot(CollOutput.normal.v, CollOutput.normal.v, one);
			qSqrt(nn);
			qWait();
			VU0_OP("vaddq.x %0, vf0, Q" : "=j"(len));
			s = 1.0f - vecXFloat(d) / vecXFloat(len) / pMoveVars->collRadius;
			collFlags |= 0x20 | hs << 8;
			pMoveVars->passThruSurface = s;
			pMoveVars->passThruNormal = CollOutput.normal;
			pMoveVars->passThruSurface = (s <? 1.0f) >? 0.0f;
			pMoveVars->passThruPoint = CollOutput.ip;
		} else if (bounce) {
			s128 n = CollOutput.normal.v;
			s128 sq = mvcDot(n, n, one);
			s128 vel;
			float dot;
			qInvSqrt(sq);
			if (vecBits(sq)) {
				qWait();
				n = qScale3Free(n);
			} else {
				n = vecZero3Free();
			}
			vel = pMoveVars->vel.v;
			dot = vecXFloat(mvcDot(vel, n, one));
			if (dot < 0.0f) {
				if (vecZFloat(n) >= 0.707f) {
					pMoveVars->hitGroundSpeed = vecZFloat(vel) * 1.5f;
					pMoveVars->vel.v = vecSub3(pMoveVars->vel.v, mvcScaleTo(n, dot, one));
				} else {
					ReactVars *pRVars = MB_getReactVars(pMoby);
					float k = dot * -(pRVars->bounceDamp + 1.0f);
					pMoveVars->vel.v = vecAdd3(pMoveVars->vel.v, mvcScaleTo(n, k, one));
				}
			}
		} else {
			pMoveVars->passThruSurface = 0.0f;
			pMoveVars->passThruSurfaceType = -1;
			pMoveVars->pBumpMoby = CollOutput.pMoby;
			if (CollOutput.pMoby && CollOutput.poly < 0) {
				s128 push = CollOutput.push.v;
				VU0_OP("vminix.z %0, %0, %1x" : "+j"(push) : "j"(vecFromBits(floatBits(((vec4f *)&spherePos)->z))));
				CollOutput.push.v = push;
			}
			pMoveVars->vel.v = vecAdd3(pMoveVars->vel.v, vecSub3(CollOutput.push.v, spherePos.v));
			hit = 1;
		}
		coll |= hit;
	}
	if (coll) {
		s128 sq;
		s128 h;
		float speed;
		VU0_OP("vmul.xyzw %0, %1, %1\n\tvaddy.x %0, %0, %0y" : "=&j"(sq) : "j"(pMoveVars->vel.v));
		qSqrt(sq);
		qWait();
		VU0_OP("vaddq.x %0, vf0, Q" : "=j"(h));
		speed = vecXFloat(h);
		if (pMoveVars->linearSpeed < speed) {
			float f = pMoveVars->linearSpeed / speed;
			VU0_OP("vmulx.xyz %0, %0, %1x" : "+j"(pMoveVars->vel.v) : "j"(vecFromBits(floatBits(f))));
		} else {
			pMoveVars->linearSpeed = speed;
		}
	}
	if (pMoveVars->pIgnoreCollMoby)
		pMoveVars->pIgnoreCollMoby->collData = (int *)pMoveVars->pIgnoreCollMoby->pClass->collision;
	if (pMoveVars->pAttach && pMoby->collData)
		pMoveVars->pAttach->collData = (int *)pMoveVars->pAttach->pClass->collision;
	if (pMoveVars->flags & 4)
		MB_HeroOnlyCollOff();
	return coll;
}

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

static inline s128 deathFloatX(float value)
{
	s128 x;
	__asm__("move %0, %1" : "=r"(x) : "r"(value));
	return x;
}

#define DEATH_CONST_X(word) __extension__({ s128 x_; __asm__("li %0, %1" : "=r"(x_) : "i"(word)); x_; })
/* a constant float word as the x lane of a quadword */

static inline s128 deathSetX(s128 v, s128 x) { __asm__("vaddx.x %0, $vf0, %1x" : "+j"(v) : "j"(x)); return v; }
static inline s128 deathSetY(s128 v, s128 y) { __asm__("vaddx.y %0, $vf0, %1x" : "+j"(v) : "j"(y)); return v; }
static inline s128 deathSetZ(s128 v, s128 z) { __asm__("vaddx.z %0, $vf0, %1x" : "+j"(v) : "j"(z)); return v; }
static inline s128 deathAddX(s128 v, s128 x) { __asm__("vaddx.x %0, %0, %1x" : "+j"(v) : "j"(x)); return v; }
static inline s128 deathAddY(s128 v, s128 y) { __asm__("vaddx.y %0, %0, %1x" : "+j"(v) : "j"(y)); return v; }
static inline s128 deathAddZ(s128 v, s128 z) { __asm__("vaddx.z %0, %0, %1x" : "+j"(v) : "j"(z)); return v; }
static inline s128 deathScaleXyz(s128 v, s128 s) { __asm__("vmulx.xyz %0, %0, %1x" : "+j"(v) : "j"(s)); return v; }

static inline float deathLarger(float a, float b)
{
	return a >? b;
}

/* the middle of a moby, or of it and its attached one, and the larger radius */
static inline float deathBounds(moby *pMoby, moby *pOther, vec4 *pos)
{
	float scale;

	pos->v = deathSetX(pos->v, deathFloatX(pMoby->bSphere.x * 0.0009765625f));
	pos->v = deathSetY(pos->v, deathFloatX(pMoby->bSphere.y * 0.0009765625f));
	pos->v = deathSetZ(pos->v, deathFloatX(pMoby->bSphere.z * 0.0009765625f));
	scale = pMoby->bSphere.rad * 0.0009765625f;
	if (pOther != 0) {
		pos->v = deathAddX(pos->v, deathFloatX(pOther->bSphere.x * 0.0009765625f));
		pos->v = deathAddY(pos->v, deathFloatX(pOther->bSphere.y * 0.0009765625f));
		pos->v = deathAddZ(pos->v, deathFloatX(pOther->bSphere.z * 0.0009765625f));
		scale = deathLarger(scale, pOther->bSphere.rad * 0.0009765625f);
		pos->v = deathScaleXyz(pos->v, DEATH_CONST_X(0x3f000000));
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

extern int Level __asm__("Level");
s128 MB_RandomizeVectorRange(float mn, float mx) __asm__("MB_RandomizeVectorRange");
int MB_randRangeInt(int, int) __asm__("MB_randRangeInt");
float MB_randRange(float, float) __asm__("MB_randRange");
float MB_randRot() __asm__("MB_randRot");
void *SpawnPart_045(vec4 &pos, float size, float *zHeight, int useNewRGBA, float expandSpeed) __asm__("SpawnPart_045");
void *SpawnPart_002(vec4 &pos, vec4 &initVel, vec4 &finalVel, int initRGBA, int finalRGBA, int shootTimer, int slowTimer, int fadeTimer, int textureType) __asm__("SpawnPart_002");
moby *SpawnMoby_775_V2(vec4 &pos, vec4f &rot, float radius, float size, int rgba) __asm__("SpawnMoby_775_V2");

/* Ripple rings, splash columns and spray drops where the moby meets a pass-through surface (water). */
/* Not byte-exact yet: 368 instruction words differ from retail (register allocation/scheduling only). */
GAME_SECTION(MVE_SpawnWaterSplash) void MVE_SpawnWaterSplash(moby *pMoby, MoveVars_V2 *pMoveVars)
{
	vec4 pos;
	vec4f rot;
	vec4 vel0;
	vec4 rPos;
	vec4 vel1;
	int ringClr;
	int drops = 0;
	float vz;
	s128 sq;
	s128 h;

	ringClr = Level == 4 ? 0x18204030 : 0x18808080;
	pos.v = pMoveVars->passThruPoint.v;
	VU0_OP("vaddx.z %0, %0, %1x" : "+j"(pos.v) : "j"(vecFromBits(floatBits(0.04f))));
	if ((worldUpdateTime & 0xf) == (((int)pMoby >> 8) & 0xf)) {
		MB_RandomizeVectorRange(-pMoveVars->collRadius * 0.5f, pMoveVars->collRadius * 0.5f);
		SpawnPart_045(pos, pMoveVars->collRadius * MB_randRange(0.4f, 0.6f), 0, ringClr, 5250.0f);
	}
	vz = fastAbs(((vec4f *)&pMoveVars->vel)->z);
	if (vz > 0.016666668f) {
		if (!(pMoveVars->internalFlags & 0x80000)) {
			float size = pMoveVars->collRadius * 40.0f * vz;
			if (pMoveVars->passThruSurfaceType == 14)
				size *= 0.5f;
			if (pMoveVars->collRadius < size) {
				do {
					int clr = Level == 4 ? 0x80204030 : 0x80462828;
					*(s128 *)&rot = 0;
					SpawnMoby_775_V2(pos, rot, pMoveVars->collRadius, size, clr);
					size -= 2.0f;
					SpawnPart_045(pos, pMoveVars->collRadius, 0, ringClr, (size - pMoveVars->collRadius) * 210000.0f * 0.0333333f);
					drops += (int)(fastAbs(((vec4f *)&pMoveVars->vel)->z) * 30.0f * pMoveVars->collRadius);
				} while (pMoveVars->collRadius < size);
			}
		}
		SpawnPart_045(pos, pMoveVars->collRadius, 0, ringClr, MB_randRange(10500.0f, 21000.0f));
		drops += (int)(fastAbs(((vec4f *)&pMoveVars->vel)->z) * 30.0f * pMoveVars->collRadius);
	}
	VU0_OP("vmul.xyzw %0, %1, %1\n\tvaddy.x %0, %0, %0y" : "=&j"(sq) : "j"(pMoveVars->vel.v));
	qSqrt(sq);
	qWait();
	VU0_OP("vaddq.x %0, vf0, Q" : "=j"(h));
	if (vecXFloat(h) > 0.016666668f) {
		if ((worldUpdateTime & 1) == (((int)pMoby >> 8) & 1)) {
			MB_RandomizeVectorRange(-pMoveVars->collRadius * 0.5f, pMoveVars->collRadius * 0.5f);
			SpawnPart_045(pos, pMoveVars->collRadius, 0, ringClr, 10500.0f);
		}
		drops += (int)(pMoveVars->passThruSurface * 4.0f * pMoveVars->collRadius);
	}
	for (; drops > 0; drops--) {
		float ang = MB_randRot();
		float spd = MB_randRange(0.0f, pMoveVars->linearSpeed * 0.5f + 0.033333335f);
		s128 sc = vecSinCos(vecFromBits(floatBits(ang)));
		float s = vecXFloat(sc);
		float c = vecYFloat(sc);
		float up = MB_randRange(0.0f, fastAbs(((vec4f *)&pMoveVars->vel)->z) * 0.8f) + 0.033333335f;
		float w = MB_randRange(0.1f, 0.3f);
		int slow;
		int fade;
		int c0;
		int c1;
		{
			s128 xy = wordsMergeLowNew(floatBits(s * spd), floatBits(c * spd));
			s128 zw = wordsMergeLowNew(floatBits(w), floatBits(up));
			vel0.v = wordsJoinLow(zw, xy);
		}
		rPos = pos;
		VU0_OP("vaddx.x %0, %0, %1x" : "+j"(rPos.v) : "j"(vecFromBits(floatBits(MB_randRange(0.0f, c * pMoveVars->collRadius * 0.5f)))));
		VU0_OP("vaddx.y %0, %0, %1x" : "+j"(rPos.v) : "j"(vecFromBits(floatBits(MB_randRange(0.0f, s * pMoveVars->collRadius * 0.5f)))));
		slow = MB_randRangeInt(40, 80);
		fade = MB_randRangeInt(10, 30);
		vel1.v = vecScale3(vel0.v, vecFromBits(0x3e800000));
		VU0_OP("vaddx.z %0, %0, %1x" : "+j"(vel1.v) : "j"(vecFromBits(floatBits(-(pMoveVars->gravity * 0.00027777778f) * (float)(slow + 1)))));
		if (pMoveVars->passThruSurfaceType == 14) {
			c0 = 0x80688040;
			c1 = 0x80688040;
		} else {
			c0 = 0x80806060;
			c1 = 0x60808080;
		}
		if (Level == 4) {
			c0 = 0x80204030;
			c1 = 0x80204030;
		}
		SpawnPart_002(rPos, vel0, vel1, c0, c1, 1, slow, fade, 0x23);
	}
}

GAME_SECTION(MVE_SpawnLavaSplash) void MVE_SpawnLavaSplash(moby *pMoby, MoveVars_V2 *pMoveVars)
{
}

int Lerp(int, int, float) __asm__("Lerp");
int MB_randRangeInt(int, int) __asm__("MB_randRangeInt");
float MB_randRange(float, float) __asm__("MB_randRange");
float MB_randRange2(float, float) __asm__("MB_randRange2");
float MB_randRot() __asm__("MB_randRot");
void *SpawnPart_002(vec4 &pos, vec4 &initVel, vec4 &finalVel, int initRGBA, int finalRGBA, int shootTimer, int slowTimer, int fadeTimer, int textureType) __asm__("SpawnPart_002") GAME_SAVE_GPR128;
extern int MVE_HG_MinPartTime[4] __asm__("MVE_HG_MinPartTime");
extern int MVE_HG_MaxPartTime[3] __asm__("MVE_HG_MaxPartTime");
extern int MVE_HG_Texture __asm__("MVE_HG_Texture");

/* (cos, sin, 0, 0) * len, built in GPRs as the inlined vec4 constructor does; sc receives (sin, cos). */
static inline s128 mveRadial(float ang, float len, vec2 *sc)
{
	s128 v = vecSinCos(vecFromBits(vecFromFloatFree(ang)));
	float s = vecXFloat(v);
	float c = vecXFloat(wordsYzxFree(v));
	sc->x = s;
	sc->y = c;
	return wordsJoinLowFree(wordsMergeLowFree(0, 0), wordsMergeLowFree(floatBits(s * len), floatBits(c * len)));
}

/* v.z = value. */
static inline s128 mveSetZ(s128 v, float value)
{
	s128 b = vecFromBits(floatBits(value));
	VU0_ASM("vaddx.z %0, vf0, %1x" : "+j"(v) : "j"(b));
	return v;
}

/* v.w = value. */
static inline s128 mveSetW(s128 v, float value)
{
	int bits = floatBits(value);
	long hi;
	s128 w;
	s128 b;
	__asm__("dsll32 %0, %1, 0" : "=r"(hi) : "r"(bits));
	MMI_OP("pcpyld %0, %1, $0" : "=r"(w) : "r"(hi));
	b = vecFromBits(w);
	VU0_ASM("vmove.w %0, %1" : "+j"(v) : "j"(b));
	return v;
}

/* Not byte-exact yet: 207 instruction words differ from retail (register allocation/scheduling only). */
GAME_SECTION(MVE_SpawnHitGroundDust) void MVE_SpawnHitGroundDust(moby *pMoby, MoveVars_V2 *pMoveVars)
{
	vec2 sc;
	vec4 pos;
	vec4 vel0;
	vec4 vel1;
	float speed;
	float intensity;
	int numParts;

	speed = pMoveVars->hitGroundSpeed;
	speed = speed <? 0.41666669f;
	speed = speed >? 0.10000001f;
	pMoveVars->hitGroundSpeed = speed;
	intensity = (speed - 0.10000001f) * 60.0f * pMoveVars->collRadius;
	numParts = Lerp(0, 6, intensity);
	if (numParts <= 0)
		return;
	do {
		int shoot;
		int slow;
		int fade;
		float angle;
		float dist;
		float vspeed;
		s128 v;
		numParts--;
		shoot = MB_randRangeInt(MVE_HG_MinPartTime[0], MVE_HG_MaxPartTime[0]);
		slow = MB_randRangeInt(MVE_HG_MinPartTime[1], MVE_HG_MaxPartTime[1]);
		fade = MB_randRangeInt(MVE_HG_MinPartTime[2], MVE_HG_MaxPartTime[2]);
		angle = MB_randRot();
		dist = MB_randRange(0.0f, pMoveVars->collRadius * 0.5f);
		v = mveRadial(angle, dist, &sc);
		{
			s128 p = pos.v;
			s128 mp = pMoby->pos.v;
			VU0_ASM("vmove.xyz %0, %1" : "+j"(p) : "j"(v));
			VU0_ASM("vadd.xyz %0, %0, %1" : "+j"(p) : "j"(mp));
			pos.v = p;
		}
		pos.v = mveSetZ(pos.v, pMoveVars->groundZ);
		vspeed = (MB_randRange2(-0.15f, 0.15f) + 0.5f) * (1.0f / 60.0f) * intensity;
		v = mveRadial(angle, vspeed, &sc);
		{
			s128 p = vel0.v;
			VU0_ASM("vmove.xyz %0, %1" : "+j"(p) : "j"(v));
			vel0.v = p;
		}
		vel0.v = mveSetZ(vel0.v, MB_randRange(0.0f, pMoveVars->hitGroundSpeed * 0.1f));
		vel0.v = mveSetW(vel0.v, MB_randRange(-0.05f, 0.05f) + 0.1f);
		{
			s128 p = vel0.v;
			s128 k = vecFromBits(floatBits(0.1f));
			VU0_ASM("vmulx.xyz %0, %0, %1x" : "+j"(p) : "j"(k));
			vel1.v = p;
		}
		vel1.v = mveSetZ(vel1.v, 0.0f);
		vel1.v = mveSetW(vel1.v, MB_randRange(-0.05f, 0.05f) + 0.35f);
		SpawnPart_002(pos, vel0, vel1, 0x80505860, 0x20708080, shoot, slow, fade, MVE_HG_Texture);
	} while (numParts);
}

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

/* Action id of the animation pMoby is playing. */
static inline unsigned char mmsuSeqAction(moby *pMoby)
{
	MobySeq *pSeq = pMoby->pClass->seqs[pMoby->animSeqId];
	return ((unsigned char *)((void **)pSeq->animInfo)[1])[5];
}

/* (x, y, z, 0) built in GPRs. */
static inline s128 mmsuRow(float x, float y, float z)
{
	s128 xy = wordsMergeLowNew(floatBits(y), floatBits(x));
	s128 zw = wordsMergeLowNew(0, floatBits(z));
	return wordsJoinLow(zw, xy);
}

/* Once-a-frame move system step: actions, reactions, ground info, animation, facing and orientation,
   attachment and navigation upkeep. Returns 0 when there is nothing to update this frame. */
/* Not byte-exact yet: 316 instruction words differ from retail (register allocation/scheduling only). */
GAME_SECTION(MB_MoveSystemUpdate) int MB_MoveSystemUpdate(moby *pMoby)
{
	MoveVars_V2 *pMoveVars = (MoveVars_V2 *)MB_GetMoveVars_2(pMoby);

	if (!pMoveVars)
		return 0;
	if (!(pMoveVars->lastUpdateFrame < worldUpdateTime))
		return 0;
	if (pMoveVars->action_state && !(pMoveVars->internalFlags & 0x100))
		MB_MoveSystemUpdateAction(pMoby, pMoveVars);
	if ((pMoveVars->internalFlags & 0x30) && (pMoby->animFlags & 2))
		pMoveVars->dirty = 1;
	if (pMoveVars->reaction_state && !(pMoveVars->internalFlags & 0x100))
		MB_MoveSystemUpdateReaction(pMoby);
	if (pMoveVars->groundCheckFrame < worldUpdateTime)
		MVE_GetGroundInfo2(pMoby, pMoveVars, pMoby->pos, 0.0f);
	if (pMoveVars->passThruSurface > 0.0f || pMoveVars->hitGroundSpeed > 0.0f || (pMoveVars->internalFlags & 0x80000))
		MB_UpdateMoveEffects(pMoby);
	if (pMoveVars->dirty && !(pMoveVars->internalFlags & 0x100) && !pMoveVars->lockAnim) {
		unsigned char action;
		MB_SetMoveAnim(pMoby, pMoveVars, pMoby);
		action = pMoveVars->action_state;
		if (action) {
			unsigned char cur = mmsuSeqAction(pMoby);
			if (cur != action) {
				if (pMoveVars->pAttach)
					cur = mmsuSeqAction(pMoveVars->pAttach);
				if (cur != action)
					MB_StopAction_2(pMoby, pMoveVars->action_state, 1);
			}
		}
	}
	if (!(pMoveVars->flags & 0x20000)) {
		if (pMoveVars->pAttach) {
			pMoby->rot.z = pMoveVars->legFacing;
			pMoveVars->pAttach->rot.z = pMoveVars->bodyFacing;
		} else {
			pMoby->rot.z = pMoveVars->bodyFacing;
		}
	}
	if (!MB_GetMoveElevation(pMoby) && (pMoveVars->flags & 0x40000) && !(pMoveVars->internalFlags & 0x100) && pMoby->drawn) {
		s128 lv = MB_GetLocalSpaceVector(pMoby, pMoveVars->vel.v, 0);
		float pitch = -(vecXFloat(lv) / pMoveVars->flySpeed) * pMoveVars->maxFlightAngle;
		s128 fwd = MU.GetVectorSphere(1.0f, pMoby->rot.z, pitch);
		s128 up;
		s128 left;
		s128 top;
		VU0_OP("vmr32.xyzw %0, vf0" : "=j"(up));
		VU0_OP("vopmula.xyz ACC, %1, %2\n\tvopmsub.xyz %0, %2, %1" : "=j"(left) : "j"(up), "j"(fwd));
		pMoby->rMtx.m_v0.v = fwd;
		pMoby->rMtx.m_v1.v = left;
		VU0_OP("vopmula.xyz ACC, %1, %2\n\tvopmsub.xyz %0, %2, %1" : "=j"(top) : "j"(fwd), "j"(left));
		pMoby->rMtx.m_v2.v = top;
		NormalizeColumns(&pMoby->rMtx);
	} else {
		s128 sc;
		float sx, cx, sy, cy, sz, cz;
		pMoby->rot.x = 0.0f;
		pMoby->rot.y = 0.0f;
		sc = vecSinCos(vecFromBits(floatBits(pMoby->rot.x)));
		sx = vecXFloat(sc);
		cx = vecYFloat(sc);
		sc = vecSinCos(vecFromBits(floatBits(pMoby->rot.y)));
		sy = vecXFloat(sc);
		cy = vecYFloat(sc);
		sc = vecSinCos(vecFromBits(floatBits(pMoby->rot.z)));
		sz = vecXFloat(sc);
		cz = vecYFloat(sc);
		pMoby->rMtx.m_v2.v = mmsuRow(sy, -cy * sx, cx * cy);
		pMoby->rMtx.m_v0.v = mmsuRow(cy * cz, cz * (sx * sy) + cx * sz, -(cx * sy) * cz + sx * sz);
		pMoby->rMtx.m_v1.v = mmsuRow(-cy * sz, cx * cz - sx * sy * sz, cz * sx + cx * sy * sz);
	}
	if (pMoby->modeBits & 0x8000)
		VU0_OP("vmulx.xyz %0, %0, %1x" : "+j"(pMoby->rMtx.m_v1.v) : "j"(vecFromBits(0xbf800000)));
	if (pMoveVars->pAttach)
		MB_MoveSystemUpdateAttach(pMoby, pMoveVars);
	if ((pMoveVars->flags & 8) && (pMoveVars->internalFlags & 0xc00)) {
		void *pNav = MB_GetNavigationVars(pMoby);
		if (pNav) {
			vec4 &wp = *(vec4 *)&pMoveVars->waypoint;
			NAVG_ResetNavigationVars(pNav, pMoby->pos);
			NAVG_WpSetPos(wp, wp);
			NAVG_UpdateNavigationWpEasy(pNav, pMoby->pos, wp);
		} else {
			pMoveVars->flags &= ~8;
		}
		pMoveVars->internalFlags &= ~0x800;
	}
	if (pMoveVars->moveDamperTimer > 0) {
		if (--pMoveVars->moveDamperTimer == 0) {
			pMoveVars->dirty = 1;
			pMoveVars->moveDamper = 1.0f;
		}
	}
	pMoveVars->internalFlags &= ~0x100000;
	pMoveVars->lastUpdateFrame = worldUpdateTime;
	if (pMoveVars->lockAnim)
		pMoveVars->lockAnim--;
	if (pMoveVars->passThruSurface > 0.0f)
		pMoveVars->internalFlags |= 0x80000;
	else
		pMoveVars->internalFlags &= ~0x80000;
	return 1;
}

/* the square root of the summed lanes in x, by Q; the sum and the root are both stored, as retail does */
static inline s128 animSqrtX(s128 sum, s128 *saved)
{
	s128 root;
	int q;
	saved[0] = sum; __asm__("vsqrt Q, %1x" : "=h"(q) : "j"(sum)); __asm__("vwaitq" : : "h"(q)); __asm__("vaddq.x %0, $vf0, Q" : "=j"(root) : "h"(q)); saved[1] = root;
	return root;
}

static inline s128 animMul(s128 a, s128 b)
{
	s128 product;
	__asm__("vmul.xyzw %0, %1, %2" : "=j"(product) : "j"(a), "j"(b));
	return product;
}

static inline s128 animSumXy(s128 v)
{
	s128 sum;
	__asm__("vaddy.x %0, %1, %1y" : "=j"(sum) : "j"(v));
	return sum;
}

static inline s128 animOnes()
{
	s128 ones;
	__asm__("vmaxw.xyzw %0, $vf0, $vf0w" : "=j"(ones));
	return ones;
}

static inline s128 animSumXyz(s128 v, s128 weight)
{
	__asm__("vadday.x ACC, %1, %1y\n\tvmaddz.x %0, %0, %1z" : "+j"(weight) : "j"(v));
	return weight;
}

static inline float animReadX(s128 v)
{
	float x;
	s128 bits;
	__asm__("qmfc2 %1, %2\n\tmtc1 %1, %0" : "=f"(x), "=&r"(bits) : "j"(v));
	return x;
}

static inline float animLengthXy(s128 v)
{
	s128 saved[2];

	return animReadX(animSqrtX(animSumXy(animMul(v, v)), saved));
}

static inline float animDot(s128 a, s128 b)
{
	s128 saved[1];

	saved[0] = animSumXyz(animMul(a, b), animOnes());
	return animReadX(saved[0]);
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
					float t = MobyMayaFrame(pBaseMoby);

					frame = animSamePart(t, pBaseMoby->pClass->seqs[pBaseMoby->animSeqId]->frameCnt, pMoby->pClass->seqs[bestAnimIndex]->frameCnt);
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
