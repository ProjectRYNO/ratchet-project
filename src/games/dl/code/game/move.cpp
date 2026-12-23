#include "common.h"
#include "game_section.h"
#include "game_vu0.h"
#include "mathfunc_inline.h"
#include "mobyutil.h"
#include "move.h"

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

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/move", MVE_DrawImpactEffect);

JUNK_ASM(func_00483648,
	"\taddiu $29, $29, 0x170\n"
	"\tnop\n");

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/move", MVE_GetGroundInfo2);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/move", MVE_Collision2);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/move", MB_MoveSystemInit);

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

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/move", MB_IncomingMayaFrameTrigger);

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

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/move", MB_MoveSystemUpdateAttach);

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

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/move", MB_GetBestAnimFast);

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
