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
// Small view keeps the retail whole-address loads under -G8 (D23).
extern int g_gameType[1];
extern int worldUpdateTime;
extern int TN_difficultyLevel;
extern TN_Data TN_difficultyTuning;
extern int DEBUG_DamageType;
extern Hero *g_Hero[10];
extern LocalHero *MyHero;
extern COLL_DAM_OUT CollDamage[];
/* Shared chain-lightning damage. Define before the first GP-relative access. */
float D_21F300 GAME_GP_DATA = 2.0f;
COLL_DAM_OUT *_MB_damage(moby *, int, int) __asm__("_MB_damage");
int FastDecTimer(short *) __asm__("FastDecTimer___dupe2");
Guber *GB_GetDamager(moby *) __asm__("GB_GetDamager");
int GetMobySkinBase(int) __asm__("GetMobySkinBase");
BogeyVars *MB_GetBogeyVars(moby *) __asm__("MB_GetBogeyVars");
int MB_GetBogeyType(moby *) __asm__("MB_GetBogeyType");
int GB_IsMobyAHero(moby *) __asm__("GB_IsMobyAHero");
int MB_MP_GadgetDamageIndex(moby *) __asm__("MB_MP_GadgetDamageIndex");
int MB_GadgetDamageIndex(moby *, int) __asm__("MB_GadgetDamageIndex");
int MB_BundleDamage(moby *, u32, float, int) __asm__("MB_BundleDamage");
modPostFXDef_t &GetModPostFXDefDirectly(int) __asm__("GetModPostFXDefDirectly");
short sound_MobyPlay(int, int, moby *, int, int) __asm__("sound_MobyPlay___dupe3");
int GetActivePostFXMod(GadgetBox *, int) __asm__("GetActivePostFXMod");
int GetGadgetLevel(GadgetBox *, int) __asm__("GetGadgetLevel");
void *damageInterface(int, int, int) __asm__("MobyGetInterface___dupe2");
void MB_UnlockBogey(moby *) __asm__("MB_UnlockBogey");
void MB_StartColorFlash(moby *, int, int, void *) __asm__("MB_StartColorFlash");
void sound_KillByMoby(moby *, int) __asm__("sound_KillByMoby");
void SpawnMoby_9479s(moby *) __asm__("SpawnMoby_9479s");
void SpawnMoby_3709(moby *, int, int) __asm__("SpawnMoby_3709");
void ST_RegisterStatKill(moby *, int) __asm__("ST_RegisterStatKill");
float MB_relativeXYComponent(moby *, vec4, mtx4 *) __asm__("MB_relativeXYComponent");
s128 MB_scaleRelativeXY(moby *, vec4, float, mtx4 *) __asm__("MB_scaleRelativeXY");

/* Retail follows at most eight parent links, as in GuberFunc.cpp. */
static inline moby *damageParent(moby *p)
{
	return (p->pParent ?
		(p->pParent->pParent ?
			(p->pParent->pParent->pParent ?
				(p->pParent->pParent->pParent->pParent ?
					(p->pParent->pParent->pParent->pParent->pParent ?
						(p->pParent->pParent->pParent->pParent->pParent->pParent ?
							(p->pParent->pParent->pParent->pParent->pParent->pParent->pParent ?
								(p->pParent->pParent->pParent->pParent->pParent->pParent->pParent->pParent ?
									p->pParent->pParent->pParent->pParent->pParent->pParent->pParent->pParent
									: p->pParent->pParent->pParent->pParent->pParent->pParent->pParent)
								: p->pParent->pParent->pParent->pParent->pParent->pParent)
							: p->pParent->pParent->pParent->pParent->pParent)
						: p->pParent->pParent->pParent->pParent)
					: p->pParent->pParent->pParent)
				: p->pParent->pParent)
			: p->pParent)
		: p);
}

static inline COLL_DAM_OUT *damageEntry(moby *p, int mask)
{
	if (p->collDamage == 255 || CollDamage[p->collDamage].pMoby != p) return 0;
	return _MB_damage(p, mask, 0);
}

static inline int damageInfects(float n, float amt)
{
	if (n >= amt) return 1;
	return 0;
}

/* Retail tests i < 10 after the load. The last word read on a miss
   is ObjectList[0][0] (0x003367e0), directly after the ten hero pointers.
   Describe the complete EE read window without indexing past g_Hero. */
extern u32 damageHeroWords[11] __asm__("g_Hero");
static inline Hero *damageHeroAt(int i)
{
	return (Hero *)damageHeroWords[i];
}

/* Resolve collision and environmental damage, then apply reactions and weapon effects. */
/* Not byte-exact yet: 21 instruction words differ. The death-height tests use different branch delay slots
   and a comparison against one. The two independent momentum loads swap. */
GAME_SECTION(MB_ProcessDamage_2___dupe2) void MB_ProcessDamage_2___dupe2(moby *pMoby, float &hpDamage, float *friendDamage, vec4 *momentum,
                                char *knockback, COLL_DAM_OUT *cdo)
{
	TargetVars *tVars = MB_getTargetVars(pMoby);
	ReactVars *rVars = MB_getReactVars(pMoby);
	MoveVars_V2 *mVars = MB_GetMoveVars(pMoby);
	hpDamage = 0;
	*friendDamage = 0;
	*knockback = 0;
	vecStoreZero(momentum->v);
	if (tVars) {
		if (tVars->hitPoints <= 0) return;

		if (tVars->mobyThatHurtMeLast) {
			if (tVars->mobyThatHurtMeLast->state == 254) {
				tVars->mobyThatHurtMeLast = 0;
				tVars->damageCounter = 0;
			} else if (tVars->mobyThatHurtMeLast->state == 253) {
				tVars->mobyThatHurtMeLast = 0;
				tVars->damageCounter = 0;
			}
		}
		if (tVars->damageCounter > 0 && tVars->damageCounter++ > 120) {
			tVars->mobyThatHurtMeLast = 0;
			tVars->damageCounter = 0;
		}
		if (tVars->hitByContinuous) tVars->hitByContinuous--;
	}
	if (!cdo) {
		cdo = damageEntry(pMoby, tVars->damageTypes);
		pMoby->collDamage = 255;
		if (mVars && mVars->pAttach) {
			COLL_DAM_OUT *cdo2 = damageEntry(mVars->pAttach, tVars->damageTypes);
			mVars->pAttach->collDamage = 255;
			if (cdo2 && (!cdo || cdo->damageHp < cdo2->damageHp)) cdo = cdo2;
		}
	}
	if (tVars && !FastDecTimer(&tVars->invincTimer) && cdo && cdo->damageHp <= tVars->lastDamage) cdo = 0;
	if (mVars && tVars && rVars) {
		if ((mVars->onGround || mVars->passThruSurface > 0) && rVars->doHotSpotChecks &&
		    rVars->deadlyHotSpots && mVars->groundHotspot >= 0 &&
		    ((rVars->deadlyHotSpots >> mVars->groundHotspot) & 1)) {
			hpDamage = tVars->maxHitPoints;
			cdo = 0;
		}
		/* Keep the fall result and its comparison in separate argument registers. */
		register u8 dead __asm__("$4") = 0;
		float z = ((vec4f *)&pMoby->pos)->z;
		register int deathFlag __asm__("$5") = 1;
		if (z < rVars->deathHeight || (mVars->elv_state && mVars->groundZ < rVars->deathHeight &&
		                               (!(mVars->gravityVel > 0) || z < ((vec4f *)&MyHero->pos)->z - 10.0f)))
			dead = 1;
		if ((u8)dead == deathFlag) {
			hpDamage = tVars->maxHitPoints;
			cdo = 0;
		}
	}
	if (cdo) {
		hpDamage = cdo->damageHp;
		*knockback = cdo->damageStrength;
		if (cdo->damageClass == 10)
			hpDamage = 0;
		else if (tVars && tVars->invincTimer)
			hpDamage = cdo->damageHp - tVars->lastDamage;
		if (cdo->damageFlags & 0x200) *knockback = 0;

		if (cdo->pDamager) {
			int friendly = 0;
			moby *target = damageParent(pMoby);
			moby *source = damageParent(cdo->pDamager);
			if (g_gameType[0] == 1) {
				int targetTeam = 10;
				Guber *targetObj = GB_GetDamager(pMoby);
				Guber *damagerObj = GB_GetDamager(cdo->pDamager);
				if (targetObj)
					targetTeam = ((int (**)(Guber *))targetObj->__vtable)[8](targetObj);
				else {
					TargetVars *parentVars = MB_getTargetVars(target);
					if (parentVars) targetTeam = parentVars->team;
				}
				if (damagerObj)
					friendly = ((int (**)(Guber *, int))damagerObj->__vtable)[7](damagerObj, targetTeam);
				else {
					int damagerTeam = 10;
					TargetVars *parentVars = MB_getTargetVars(damageParent(cdo->pDamager));
					if (parentVars) damagerTeam = parentVars->team;
					int same = 0;
					if (damagerTeam != 10) same = damagerTeam == targetTeam;
					friendly = same;
				}
			} else {
				TargetVars *targetVars = MB_getTargetVars(target);
				TargetVars *damagerVars = MB_getTargetVars(source);
				if (targetVars && damagerVars) {
					bool targetAlly = (targetVars->bogeyType & 7) != 0;
					bool damagerAlly = (damagerVars->bogeyType & 7) != 0;
					if (source->oClass == 0x243c && GB_GetVehicleForMoby(pMoby)) damagerAlly = false;
					if (targetAlly && damagerAlly) {
						int same = 1;
						if (targetVars->team != damagerVars->team) same = 0;
						friendly = same;
					}
				}
			}
			if (source->oClass == 0x268b) {
				int id = GetMobySkinBase(target->oClass);
				if (id == 0x2051 || id == 0x99c || id == 0x23ff) hpDamage = 1000.0f;
			}
			if (friendly) {
				*friendDamage = hpDamage;
				hpDamage = 0;
				*knockback = 0;
			} else {
				BogeyVars *v = MB_GetBogeyVars(source);
				if (v && (v->flags & 0x1000) && !(MB_GetBogeyType(pMoby) & 7)) hpDamage += hpDamage;
			}
			if (rVars && (worldUpdateTime - rVars->lastReactFrame <= 120 ||
			              (!GB_IsMobyAHero(source) && source->oClass != 0x268b &&
			               worldUpdateTime - rVars->lastReactFrame <= 300 && hpDamage < tVars->hitPoints)))
				*knockback = 0;
			if (tVars) {
				if (tVars->mobyThatHurtMeLast != cdo->pDamager) {
					tVars->mobyThatHurtMeLast = cdo->pDamager;
					if (g_gameType[0] == 1)
						tVars->weaponThatHurtMeLast = MB_MP_GadgetDamageIndex(cdo->pDamager);
					else
						tVars->weaponThatHurtMeLast = MB_GadgetDamageIndex(cdo->pDamager, 0);
					tVars->damageCounter = 1;
				} else if (cdo->damageClass == 9) {
					if (tVars->damageCounter < 60)
						hpDamage = 0;
					else
						tVars->damageCounter = 1;
				} else if (tVars->damageCounter < 10)
					hpDamage = 0;
				else
					tVars->damageCounter = 1;
				if (tVars->bundleDamage) {
					if ((source && source->oClass == 0x268b) || tVars->weaponThatHurtMeLast == 200)
						tVars->bundleIndex =
						    MB_BundleDamage(pMoby, MyHero->gadgets[0].id, hpDamage, tVars->bundleIndex);
					else if (tVars->weaponThatHurtMeLast < 20)
						tVars->bundleIndex =
						    MB_BundleDamage(pMoby, tVars->weaponThatHurtMeLast, hpDamage, tVars->bundleIndex);
				}
			}
		}
		if (pMoby->pClass && pMoby->pClass->type == 5)
			hpDamage *= TN_difficultyTuning.info[TN_difficultyLevel].enemyDamageFactor;
		if (rVars && rVars->damageReductionSameOClass != 0 && cdo->pDamager &&
		    pMoby->oClass == cdo->pDamager->oClass)
			hpDamage *= rVars->damageReductionSameOClass;
		if (rVars) {
			if (rVars->isShielded) hpDamage *= rVars->shieldDamageReduction;
			int resistance = rVars->knockbackRes;
			int knockbackAmount = (u8)*knockback;
			int remaining = knockbackAmount;
			knockbackAmount <?= resistance;
			remaining -= knockbackAmount;
			*knockback = remaining;
		}
		if (cdo->flags & 1)
			*momentum = cdo->momentum;
		else {
			/* The vector macros use separate low/high pairs. Preserve the retail
			   register lifetimes across the basis load and both momentum stores.
			   The final zw lanes are 1.0f and the retail bit pattern 0x45afdf66. */
			s128 xy = wordsZeroPair();
			vec4 *dst = momentum;
			register s128 basis __asm__("vf1");
			register moby *base __asm__("$2") = pMoby;
			VU0_OP("lqc2 %0,0xc0(%1)" : "=j"(basis) : "r"(base), "m"(base->rMtx.m_v0.v));
			s128 v = vecScale3Free(basis, vecFromBits(0xbf800000));
			register s128 zw __asm__("$2");
			register int z __asm__("$6"), w __asm__("$7");
			WORDS_CONST_PAIR(zw, z, w, 0x3f800000, 0x45afdf66);
			s128 packed = wordsJoinLowFree(zw, xy);
			VU0_ASM("sqc2 %0,0(%1)" : : "j"(v), "r"(dst) : "memory");
			s128 q = vecFromBitsFree(packed);
			VU0_OP("vmove.zw %0,%1" : "+j"(v) : "j"(q));
			VU0_ASM("sqc2 %0,0(%1)" : : "j"(v), "r"(dst) : "memory");
		}
		if (pMoby->oClass == 0x20b5 && cdo->pDamager && cdo->pDamager->oClass == 0x268b) hpDamage *= 0.5f;
		if ((hpDamage > 0 || (*friendDamage > 0 && (cdo->damageFlags & 0x20000))) && rVars &&
		    (!mVars || !(mVars->flags & 0x8000))) {
			cdo->damageFlags |= DEBUG_DamageType;
			cdo->damageFlags &= tVars->damageTypes;
			if (cdo->damageFlags & 0x20) {
				rVars->effectStates |= 0x10;
				rVars->effectTimers[4] = rVars->effectTimers[4] >? 6;
			}
			if (cdo->damageFlags & 0x8000) {
				rVars->effectStates |= 2;
				modPostFXDef_t def = GetModPostFXDefDirectly(1);
				rVars->effectTimers[1] = ((int)rVars->effectTimers[1] >? (int)(def.sFXtimer));
			}
			if ((cdo->damageFlags & 0x40) && !rVars->effectTimers[2]) {
				/* Keep the multiplayer value live through the timer updates. */
				int multiplayer = 1;
				rVars->effectStates |= 0x84;
				rVars->effectTimers[2] = 180;
				rVars->effectTimers[7] = rVars->effectTimers[7] >? 20;
				if (g_gameType[0] == multiplayer)
					sound_MobyPlay(64, 0, pMoby, 0, 0x251c);
				else
					sound_MobyPlay(45, 0, pMoby, 0, 0x23f7);
				float damage = D_21F300;
				if (cdo->pDamager) {
					moby *heroMoby = damageParent(cdo->pDamager);
					if (GB_IsMobyAHero(heroMoby)) {
						int i;
						Hero *hero;
						for (i = 0; hero = damageHeroAt(i), i < 10; i++)
							if (hero && hero->pMoby == heroMoby) break;
						if (hero && GetActivePostFXMod(hero->pGadgetBox, hero->gadgets[0].id) != 8) hero = 0;
						if (hero) {
							float level = GetGadgetLevel(hero->pGadgetBox, hero->gadgets[0].id);
							damage = (((level + level) <? 20.0f) >? 1.0f);
						}
					}
				}
				D_21F300 = damage;
			}
			if ((cdo->damageFlags & 0x80) &&
			    (mVars || pMoby->oClass == 0x2722 || pMoby->oClass == 0x2730 || pMoby->oClass == 0x2008 ||
			     pMoby->oClass == 0x2608 || damageInterface(pMoby->oClass, 6, 0xd0))) {
				rVars->effectStates |= 0x20;
				modPostFXDef_t def = GetModPostFXDefDirectly(7);
				rVars->effectTimers[5] = ((int)rVars->effectTimers[5] >? (int)(def.sFXtimer + 18));
				rVars->acidDamage = 12.0f;
				if (cdo->pDamager) {
					moby *heroMoby = damageParent(cdo->pDamager);
					if (GB_IsMobyAHero(heroMoby)) {
						int i;
						Hero *hero;
						for (i = 0; hero = damageHeroAt(i), i < 10; i++)
							if (hero && hero->pMoby == heroMoby) break;
						if (hero && GetActivePostFXMod(hero->pGadgetBox, hero->gadgets[0].id) != 7) hero = 0;
						if (hero) {
							int level = GetGadgetLevel(hero->pGadgetBox, hero->gadgets[0].id);
							if (level < 10)
								rVars->acidDamage = 2.0f * (level + 1) * def.sFXtimer / 60.0f;
							else
								rVars->acidDamage = ((level - 9) * 0.222222f + 20.0f) * def.sFXtimer / 60.0f;
						}
					}
				}
			}
			if ((cdo->damageFlags & 0x100) && mVars) {
				modPostFXDef_t def = GetModPostFXDefDirectly(6);
				tVars->infectDamage += hpDamage;
				if (damageInfects(tVars->infectDamage, tVars->maxHitPoints * def.fDamage)) {
					rVars->effectStates |= 0x40;
					rVars->effectTimers[6] = ((int)rVars->effectTimers[6] >? (int)(def.sFXtimer));
					BogeyVars *v = MB_GetBogeyVars(pMoby);
					if (v) {
						v->flags |= 0x1000;
						if (v->targetOverrideTimer <= 0) MB_UnlockBogey(pMoby);
					}
					typedef struct infection {
						/* 0x00 */ moby *(*spawn)(moby *, int, int);
						/* 0x04 */ void (*renew)(moby *, int);
					} infection_t;
					infection_t *iface = (infection_t *)damageInterface(0x26a9, 0, 8);
					if (iface) {
						if (!rVars->pInfectionMoby)
							rVars->pInfectionMoby =
							    iface->spawn(mVars && mVars->pAttach ? mVars->pAttach : pMoby,
							                 rVars->effectTimers[6], tVars->headJoint);
						else
							iface->renew(rVars->pInfectionMoby, rVars->effectTimers[6]);
					}
				}
			}
			if (cdo->damageFlags & 0x2000000) rVars->effectStates |= 0x100;
			if (cdo->damageFlags & 0x10000) {
				rVars->effectStates |= 8;
				rVars->effectTimers[3] = rVars->effectTimers[3] >? 60;
			}
			if (cdo->damageFlags & 0x20000) {
				rVars->effectStates |= 4;
				modPostFXDef_t def = GetModPostFXDefDirectly(2);
				rVars->effectTimers[2] = ((int)rVars->effectTimers[2] >? (int)(def.sFXtimer));
			}
			if ((cdo->damageFlags & 0x800000) && mVars) {
				rVars->effectStates |= 1;
				modPostFXDef_t def = GetModPostFXDefDirectly(3);
				rVars->effectTimers[0] = ((int)rVars->effectTimers[0] >? (int)(def.sFXtimer));
				tVars->freezeDamage += hpDamage;
				int frozen = MB_GetMoveDamper(pMoby) == 0.0f;
				int freeze = tVars->freezeDamage >= tVars->maxHitPoints * def.fDamage && rVars->deathType != 6;
				MB_StartColorFlash(pMoby, 5, 0x80804000, 0);
				if (freeze) {
					MB_SetMoveDamper(pMoby, 0, rVars->effectTimers[0]);
					sound_KillByMoby(pMoby, 0);
					if (!frozen) SpawnMoby_9479s(pMoby);
				} else
					MB_SetMoveDamper(pMoby, def.fModifier, rVars->effectTimers[0]);
			}
			if ((cdo->damageFlags & 0x400) && tVars && mVars && rVars && rVars->deathType != 6) {
				tVars->morphDamage += hpDamage;
				modPostFXDef_t def = GetModPostFXDefDirectly(5);
				if (tVars->morphDamage >= tVars->maxHitPoints * def.fDamage) {
					tVars->hitPoints = ((tVars->hitPoints - hpDamage) >? 0.1f);
					tVars->morphDamage = 0;
					hpDamage = 0;
					sound_KillByMoby(pMoby, 0);
					SpawnMoby_3709(pMoby, def.sFXtimer, -1);
					typedef void (*track)(int);
					track *iface = (track *)damageInterface(0x2682, 0, 0x28);
					if (iface && iface[7]) iface[7](pMoby->oClass);
					ST_RegisterStatKill(pMoby, 0);
				}
			}
		}
	}
	if (tVars && tVars->hitPoints <= 1.0f && hpDamage > 0) hpDamage = fastMax(hpDamage, 1.0f);
	if (tVars && cdo && (cdo->damageFlags & 0x10)) {
		tVars->hitByContinuous = 10;
		if ((cdo->pDamager && cdo->pDamager->state != 254 && cdo->pDamager->state != 253 &&
		     cdo->pDamager->oClass == 0x10a9) ||
		    cdo->damageIndex == 0x10a9)
			tVars->invincTimer = 90;
	}
	if (tVars && rVars && hpDamage > 0 && tVars->weaponThatHurtMeLast < 20 &&
	    tVars->weaponThatHurtMeLast == 1) {
		float mag = MB_relativeXYComponent(pMoby, *momentum, 0);
		momentum->v = vecSub3Free(pMoby->pos.v, g_Hero[0]->pos.v);
		momentum->v = MB_scaleRelativeXY(pMoby, *momentum, mag, 0);
	}
	if (tVars && cdo) tVars->lastDamage = cdo->damageHp;
	if (hpDamage >= tVars->hitPoints) {
		/* Retail passes this bit through v0 before the final call. */
		register int critical __asm__("$2") = cdo ? (cdo->damageFlags >> 5) & 1 : false;
		ST_RegisterStatKill(pMoby, critical);
	}
}

GAME_SECTION(MB_ProcessDamage_2) void MB_ProcessDamage_2(moby *pMoby, float &hpDamage, COLL_DAM_OUT *cdo)
{
	char hitPart;
	float friendDamage;
	vec4 hitPos;
	MB_ProcessDamage_2___dupe2(pMoby, hpDamage, &friendDamage, &hitPos, &hitPart, cdo);
}

float Delt(float &cur, float target, float maxDelt) __asm__("Delt");
float FastAddRots(float, float) __asm__("FastAddRots");
float OrganicDeltAng(float &val, float target, float &speed, float accel, float deccel, float limit,
					 int turnDir) __asm__("OrganicDeltAng");
int SolveQuad(float a, float b, float c, float &r1, float &r2) __asm__("SolveQuad");
bool MVE_Collision2(moby *pMoby, MoveVars_V2 *pMoveVars, bool bounce) __asm__("MVE_Collision2");
void MVE_GetGroundInfo2(moby *pMoby, MoveVars_V2 *pMoveVars, vec4 &pos, float checkDist) __asm__("MVE_GetGroundInfo2");

/* Transfer a scalar to the X lane through the low word of a GPR. */
static inline s128 reactFloatX(float v)
{
	register int bits __asm__("$3") = floatBits(v);
	register long transfer __asm__("$2") = bits;
	s128 x;
	VU0_OP("qmtc2.ni %1, %0" : "=j"(x) : "r"(transfer));
	return x;
}

/* z <= ground. */
static inline int reactAtOrBelow(float z, float ground)
{
	return z <= ground;
}

/* z > ground. */
static inline int reactAbove(float z, float ground)
{
	return z > ground;
}

extern vec4 CollOutputNormal __asm__("CollOutputNormal");
int MB_TrackMoby_OneFrame(moby *, moby *, s128, vec4f &, vec4 &, vec4f &) __asm__("MB_TrackMoby_OneFrame");
void *MB_GetNavigationVars(moby *) __asm__("MB_GetNavigationVars");
int NAVG_UpdateNavigationWpEasy(void *, vec4 &, vec4 &) __asm__("NAVG_UpdateNavigationWpEasy");
void NAVG_WpSetPos(vec4 &, s128 &) __asm__("NAVG_WpSetPos");
void NAVG_WpMovePos(vec4 &, s128 &) __asm__("NAVG_WpMovePos");
typedef struct moveGroup {
	/* 0x00 */ u8 repeatWaves;
	/* 0x01 */ u8 pad;
	/* 0x02 */ s16 numReclaimed;
	/* 0x04 */ int deactivationArea;
	/* 0x08 */ int reactivationArea;
	/* 0x0c */ int numEffectors;
	/* 0x10 */ moby *effectors[48];
} moveGroup_t;
moveGroup_t **MB_GetRoleVars(moby *) __asm__("MB_GetRoleVars");
moby *NAVL_GetEffectorsOfType(int &, moby **, int, int, vec4 &, float, moby **, int *) __asm__("NAVL_GetEffectorsOfType");
int NAVL_ProcessEffectors(vec4 &, vec4 &, vec4 &, moby **, int, float, float, moby *, int) __asm__("NAVL_ProcessEffectors");
float FastAddRots(float, float) __asm__("FastAddRots");
float FastSubRots(float, float) __asm__("FastSubRots");
float FastDiffRots(float, float) __asm__("FastDiffRots");
float Lerp(float, float, float) __asm__("Lerp___dupe2");
float OrganicDeltAng(float &, float, float &, float, float, float, int) __asm__("OrganicDeltAng");
bool MVE_Collision2(moby *, MoveVars_V2 *, bool) __asm__("MVE_Collision2");
void MVE_GetGroundInfo2(moby *, MoveVars_V2 *, vec4 &, float) __asm__("MVE_GetGroundInfo2");
int MB_IsPntInArea(s128, int) __asm__("MB_IsPntInArea");
float GetGroundZ(s128, int, float, moby *, float) __asm__("GetGroundZ");

#define MOVE_LENGTH(v, flat, vf, late)                                                                                      \
	({                                                                                                                      \
		s128 v_ = v;                                                                                                        \
		register s128 unit_ __asm__(vf);                                                                                    \
		if (!late) unit_ = one;                                                                                             \
		s128 sq_ = vecSquare(v_);                                                                                           \
		if (late) unit_ = one;                                                                                              \
		if (flat) sq_ = vecSum2(sq_);                                                                                       \
		else {                                                                                                              \
			VU0_ASM("vadday.x ACC,%0,%0y" : : "j"(sq_));                                                                    \
			VU0_ASM("vmaddz.x %0,%1,%0z" : "+j"(sq_) : "j"(unit_));                                                         \
		}                                                                                                                   \
		qSqrt(sq_);                                                                                                         \
		tmp[0] = sq_;                                                                                                       \
		qWait();                                                                                                            \
		register s128 root_ __asm__("vf1");                                                                                 \
		VU0_ASM("vaddq.x %0,vf0,Q" : "=j"(root_));                                                                          \
		float f_;                                                                                                           \
		if (flat) {                                                                                                         \
			tmp[1] = root_;                                                                                                 \
			register s128 bits_ __asm__("$2");                                                                              \
			VU0_ASM("qmfc2.ni %0,%1" : "=r"(bits_) : "j"(root_));                                                           \
			MMI_OP("mtc1 %1,%0" : "=f"(f_) : "r"(bits_));                                                                   \
		} else {                                                                                                            \
			tmp[1] = root_;                                                                                                 \
			register s128 bits_ __asm__("$2");                                                                              \
			VU0_OP("qmfc2.ni %1,%2\n\tmtc1 %1,%0" : "=f"(f_), "=&r"(bits_) : "j"(root_));                                   \
		}                                                                                                                   \
		f_;                                                                                                                 \
	})
static inline int moveIsDistant(vec4 &a, vec4 &b)
{
	s128 v = a.v, w = b.v;
	return !(fastAbs(vecXFloat(v) - vecXFloat(w)) < 0.5f && fastAbs(vecYFloat(v) - vecYFloat(w)) < 0.5f);
}
static inline s128 moveResetArrest(s128 x)
{
	long hi = (long)0x3f800000 << 32;
	s128 one;
	MMI_OP("pcpyld %0, %1, $0" : "=r"(one) : "r"(hi));
	register s128 pos __asm__("vf3") = vecFromBits(x);
	register s128 w __asm__("vf5") = vecFromBitsFree(one);
	VU0_OP("vmove.w %0, %1" : "+j"(pos) : "j"(w));
	return ({
		register s128 bits __asm__("$4");
		VU0_OP("qmfc2.ni %0,%1" : "=r"(bits) : "j"(pos));
		bits;
	});
}
static inline s128 moveTickArrest(s128 v)
{
	register int stepBits __asm__("$3") = (int)0xbcb60b61;
	register s128 timer __asm__("vf1") = vecFromBits(v);
	register s128 step __asm__("vf2");
	VU0_OP("qmtc2.ni %1,%0" : "=j"(step) : "r"(stepBits));
	VU0_OP("vaddx.w %0, %0, %1x" : "+j"(timer) : "j"(step));
	return ({
		register s128 result __asm__("$2");
		VU0_OP("qmfc2.ni %0,%1" : "=r"(result) : "j"(timer));
		result;
	});
}
/* Not byte-exact yet: 28 instruction words differ. Register allocation, scheduling and the hero spacing
   square's scratch slot differ from retail. */
GAME_SECTION(MB_Move_2) int MB_Move_2(moby *p, s128 input, float speed, float face, int flying)
{
	/* VU squared lengths, roots and hero spacing, all local to this frame. */
	s128 tmp[3];
	moby *list[32];

	typedef struct moveGoal {
		/* 0x00 */ vec4 target;
		/* 0x10 */ vec4 desiredVel;
		/* 0x20 */ vec4 way;
	} moveGoal_t;
	moveGoal_t goal;
	goal.target.v = input;
	MoveVars_V2 *m = MB_GetMoveVars(p);
	if (!m || m->reaction_state) return 0;
	if (m->lastUpdateFrame >= worldUpdateTime) return 0;
	if (m->internalFlags & 0x100000) return 0;
	if (m->internalFlags & 0x100) return 0;
	float oldSpeed = m->linearSpeed, oldBody = m->bodyAngularSpeed, oldLeg = m->legAngularSpeed, oldLimit = m->linearLimit;
	if (flying) MB_SetMoveElevation(p, 0);
	else if (m->pGroundMoby) MB_TrackMoby_OneFrame(p, m->pGroundMoby, p->pos.v, p->rot, p->pos, p->rot);
	int hazard, step;
	s128 one = vecOneFree();
	if (m->flags & 0x10000) {
		register s128 unit __asm__("vf6") = one;
		Hero *hero;
		for (int i = 0; hero = damageHeroAt(i), i < 10; ++i) {
			if (!hero || hero->state != 0x37) continue;
			moby *ground = hero->ground.pMoby;
			if (!ground || ground->oClass != 0x2075) continue;
			register s128 g __asm__("vf5") = ground->pos.v;
			s128 sq = vecLoad(goal.target.v);
			VU0_ASM("vsub.xyz %0,%0,%1" : "+j"(sq) : "j"(g));
			sq = vecSum3SelfFree(vecSquare(sq), unit);
			float d = vecXFloat(sq);
			tmp[0] = sq;
			if (d < 9.0f) {
				register s128 v __asm__("vf4") = vecLoad(p->pos.v);
				int bits = floatBits(3.0f);
				VU0_ASM("vsub.xyz %0,%0,%1" : "+j"(v) : "j"(g));
				register s128 u __asm__("vf7") = one;
				register s128 a __asm__("vf3") = vecCopy(v);
				register s128 f __asm__("vf2") = vecFromBits(bits);
				VU0_ASM("vmul.xyzw %0,%1,%1" : "=j"(sq) : "j"(a));
				VU0_ASM("vadday.x ACC,%0,%0y" : : "j"(sq));
				VU0_ASM("vmaddz.x %0,%1,%0z" : "+j"(sq) : "j"(u));
				qRsqrt(f, sq);
				int b = vecBits(sq);
				tmp[2] = sq;
				if (b) {
					qWait();
					a = vecCopy(v);
					a = qScale3(a);
				} else a = vecZero3();
				goal.target.v = vecAdd3(g, a);
			}
		}
	}
	m->target.v = goal.target.v;
	m->desiredFacing = face;
	vec4 *nav = (vec4 *)MB_GetNavigationVars(p);
	if ((m->flags & 8) && nav) {
		if ((worldUpdateTime & 15) == (((int)p >> 8) & 15)) {
			vec4 &wp = m->waypoint;
			s128 sq = vecSum3SelfFree(vecSquareFree(vecSub3Free(wp.v, goal.target.v)), one);
			tmp[0] = sq;
			if (vecXFloatVu(sq) > 64.0f) NAVG_WpSetPos(wp, goal.target.v);
			else NAVG_WpMovePos(wp, goal.target.v);
		}
		if ((worldUpdateTime & 1) == (((int)p >> 8) & 1)) {
			if (NAVG_UpdateNavigationWpEasy(nav, p->pos, m->waypoint) == 2) {
				m->lostTimer += 2;
				if (m->lostTimer >= 8) m->internalFlags |= 0x400;
			} else {
				m->lostTimer = 0;
				(int &)m->internalFlags &= ~0x400;
			}
		}
		if (!m->lostTimer) {
			s128 sq = vecSum2Free(vecSquareFree(vecSub3Free(nav->v, goal.target.v)));
			tmp[0] = sq;
			if (vecXFloat(sq) < 4.0f) goal.way.v = goal.target.v;
			else goal.way.v = nav->v;
			s128 t = goal.target.v, pos = p->pos.v;
			if (FastDiffRots(face, FastArcTan(vecLowFloat(t) - vecLowFloat(pos), vecYFloat(t) - vecYFloat(pos))) <
				0.0174532924f)
				face =
					FastArcTan(vecLowFloat(goal.way.v) - vecLowFloat(p->pos.v), vecYFloat(goal.way.v) - vecYFloat(p->pos.v));
		} else goal.way.v = goal.target.v;
		if (m->flags & 0x80000) {
			register s128 y __asm__("vf1") = vecLoad(goal.way.v);
			register s128 z __asm__("vf2") = reactFloatX(((vec4f &)goal.target.v).z);
			goal.way.v = vecMinZ(y, z);
		}
	} else goal.way.v = goal.target.v;
	if (m->flags & 0x10) {
		moveGroup_t **role = MB_GetRoleVars(p);
		if (m->effectorOverrideList)
			NAVL_ProcessEffectors(goal.desiredVel, goal.way, p->pos, m->effectorOverrideList, m->effectorOverrideCount, 0, 2,
								  m->pIgnoreEffector, flying);
		else if (role && *role)
			NAVL_ProcessEffectors(goal.desiredVel, goal.way, p->pos, (*role)->effectors, (*role)->numEffectors, 0, 2,
								  m->pIgnoreEffector, flying);
		else {
			int count[1] = {0};
			vec4 &agent = p->pos;
			NAVL_GetEffectorsOfType(*count, list, 32, (u16)m->effectorFlags, agent, 16, 0, 0);
			NAVL_ProcessEffectors(goal.desiredVel, goal.way, agent, list, *count, 0, 2, m->pIgnoreEffector, flying);
		}
	} else {
		s128 position = p->pos.v;
		goal.desiredVel.v = vecSub3(goal.way.v, position);
		if (!flying) {
			register s128 zero __asm__("vf3");
			VU0_ASM("qmtc2.ni %1,%0" : "=j"(zero) : "r"(fastZero()));
			register s128 vel __asm__("vf2") = goal.desiredVel.v;
			VU0_ASM("vaddx.z %0,vf0,%1x" : "+j"(vel) : "j"(zero));
			goal.desiredVel.v = vel;
		}
	}
	float leg = face, cap = speed;
	if (!flying) {
		cap = m->runSpeed;
		if (((m->linearLimit > 0 || (m->internalFlags & 8)) && !(m->internalFlags & 4)) || m->linearSpeed > 0) {
			register s128 v __asm__("$2") = m->linearSpeed > 0 ? m->vel.v : goal.desiredVel.v;
			s128 y;
			MMI_OP("prot3w %0,%1" : "=r"(y) : "r"(v));
			float x0, y0;
			MMI_ASM("mtc1 %1,%0" : "=f"(y0) : "r"(y));
			MMI_ASM("mtc1 %1,%0" : "=f"(x0) : "r"(v));
			leg = FastArcTan(x0, y0);
		} else if (fastAbs(m->legAngularSpeed) > 0 || FastDiffRots(m->legFacing, face) > 0.34906584f) leg = face;
		else leg = m->legFacing;
		float d = FastDiffRots(leg, face);
		if (d > 1.22173047f && d < 2.3561945f && (m->internalFlags & 2)) {
			if (FastSubRots(leg, face) < 0) leg = FastAddRots(leg, 1.57079637f);
			else leg = FastSubRots(leg, 1.57079637f);
			cap = m->strafeSpeed;
		}
		if (d >= 2.3561945f && (m->internalFlags & 1)) {
			leg = FastAddRots(leg, 3.14159274f);
			cap = m->backSpeed;
		}
	}
	if (p->oClass != 0x242c && p->oClass != 0x24b7) {
		float d = FastDiffRots(m->legFacing, leg);
		if ((m->flags & 0x100) || flying || d < 0.0872664601f) (int &)m->internalFlags &= ~8;
		else if (d > 1.57079637f) m->internalFlags |= 8;
	}
	float dist = flying ? MOVE_LENGTH(vecSub3(p->pos.v, goal.way.v), false, "vf5", false)
						: MOVE_LENGTH(vecSub3(p->pos.v, goal.way.v), true, "vf5", false);
	float realDist = flying ? MOVE_LENGTH(vecSub3(p->pos.v, goal.target.v), false, "vf6", false)
							: MOVE_LENGTH(vecSub3(p->pos.v, goal.target.v), true, "vf5", false);
	if (realDist < m->stopDist) (int &)m->internalFlags = ((int &)m->internalFlags & ~8) | 4;
	else (int &)m->internalFlags &= ~4;
	if (dist < m->stopDist) m->linearLimit = 0;
	else if (m->internalFlags & 8) {
		m->linearLimit = 0;
		(int &)m->internalFlags &= ~4;
	} else if (dist >= m->runDist) m->linearLimit = flying ? m->flySpeed : m->runSpeed;
	else if (dist >= m->walkDist) {
		float fraction = (dist - m->walkDist) / (m->runDist - m->walkDist);
		m->linearLimit = Lerp(m->walkSpeed, flying ? m->flySpeed : m->runSpeed, fraction);
	} else if (dist >= m->stopDist) m->linearLimit = m->walkSpeed;
	m->linearLimit = m->linearLimit <? speed <? cap;
	if (m->linearLimit > 0) (int &)m->internalFlags &= ~4;
	if (p->oClass != 0x242c && p->oClass != 0x24b7) {
		int turn = 0;
		float back = FastAddRots(3.14159274f, m->bodyFacing);
		if (FastSubRots(m->legFacing, back) * FastSubRots(leg, back) < 0)
			turn = FastSubRots(m->legFacing, m->bodyFacing) > 0 ? -1 : 1;
		if (fastAbs(OrganicDeltAng(m->legFacing, leg, m->legAngularSpeed, m->angularAccel, m->angularDecel,
								   m->angularLimit * m->moveDamper, turn)) < 0.0174532924f &&
			m->legAngularSpeed < m->angularDecel) {
			m->legFacing = leg;
			m->legAngularSpeed = 0;
		}
		if (fastAbs(OrganicDeltAng(m->bodyFacing, face, m->bodyAngularSpeed, m->angularAccel, m->angularDecel,
								   m->angularLimit * m->moveDamper, 0)) < 0.0174532924f &&
			m->bodyAngularSpeed < m->angularDecel) {
			m->bodyFacing = face;
			m->bodyAngularSpeed = 0;
		}
	}
	if (m->onGround || flying) {
		float len = MOVE_LENGTH(goal.desiredVel.v, false, "vf7", true);
		if (len > 0) {
			register s128 velocity __asm__("vf1") = goal.desiredVel.v;
			float factor = m->linearLimit * m->moveDamper / len;
			VU0_ASM("vmulx.xyz %0,%0,%1x" : "+j"(velocity) : "j"(reactFloatX(factor)));
			goal.desiredVel.v = velocity;
		}
		register s128 before __asm__("vf2") = m->vel.v;
		register s128 change __asm__("vf1") = goal.desiredVel.v;
		VU0_ASM("vsub.xyz %0,%0,%1" : "+j"(change) : "j"(before));
		register s128 diff __asm__("vf2") = vecCopyFree(change);
		register s128 delta __asm__("vf4") = vecCopyFree(diff);
		len = MOVE_LENGTH(delta, false, "vf3", false);
		if (len > m->linearAccel) {
			float factor = m->linearAccel / len;
			delta = vecCopy(diff);
			delta = vecScale3(delta, reactFloatX(factor));
		}
		if (!flying && m->groundSlope > m->slopeLimit) {
			register s128 n __asm__("vf2") = vecLoad(m->groundNormal.v);
			register int x __asm__("$4") = fastZero();
			int y;
			register s128 lo __asm__("$3");
			MMI_ASM("addiu %1, $0, 0\n\tpextlw %0,%1,%2" : "=r"(lo), "=&r"(y) : "r"(x));
			s128 square = vecSquare(n);
			register int dz __asm__("$4") = (int)0xbf800000;
			register s128 hi __asm__("$2");
			MMI_OP("pextlw %0,$0,%1" : "=r"(hi) : "r"(dz));
			VU0_ASM("vadday.x ACC,%0,%0y" : : "j"(square));
			register s128 moveUnit __asm__("vf3") = one;
			register s128 joined __asm__("$4");
			MMI_ASM("pcpyld %0,%1,%2" : "=r"(joined) : "r"(hi), "r"(lo));
			VU0_ASM("vmaddz.x %0,%1,%0z" : "+j"(square) : "j"(moveUnit));
			register s128 down __asm__("vf5");
			VU0_ASM("qmtc2.ni %1,%0" : "=j"(down) : "r"(joined));
			vec4 normal;

			register s128 *nptr __asm__("$3") = &normal.v;
			int bits = vecBits(square);
			normal.v = n;
			tmp[0] = square;
			qInvSqrt(square);
			if (bits) {
				qWait();
				s128 value;
				VU0_ASM("lqc2 %0, 0(%1)" : "=j"(value) : "r"(nptr), "m"(normal.v));
				value = qScale3(value);
				*nptr = value;
			} else {
				register s128 zero __asm__("vf1") = vecZero3();
				vecStore(normal.v, zero);
				tmp[1] = zero;
			}

			register s128 norm __asm__("vf2") = vecLoad(normal.v);
			register s128 unity __asm__("vf3") = vecOne();
			register s128 dot __asm__("vf1");
			VU0_ASM("vmul.xyzw %0,%1,%2" : "=j"(dot) : "j"(down), "j"(norm));
			register s128 slopeOne __asm__("vf6") = one;
			VU0_ASM("vadday.x ACC,%0,%0y" : : "j"(dot));
			register float dt __asm__("$f4") = 0.000277777785f;
			VU0_ASM("vmaddz.x %0,%1,%0z" : "+j"(dot) : "j"(slopeOne));
			register s128 rawN __asm__("$3");
			VU0_ASM("qmfc2.ni %0,%1" : "=r"(rawN) : "j"(norm));
			vecStore(tmp[0], dot);
			register float z __asm__("$f2") = vecZFloat(rawN);
			z = z * z;

			VU0_ASM("vmulx.xyz %0,%0,%1x" : "+j"(norm) : "j"(dot));
			register float fraction __asm__("$f3") = 1.0f;
			register float g __asm__("$f1") = m->gravity;
			down = vecSub3(down, norm);
			fraction -= z;
			register float run __asm__("$f2") = m->runSpeed;
			register float prior __asm__("$f0") = m->gravityVel;

			register s128 slide __asm__("vf2") = vecCopyFree(down);
			g *= dt;
			register s128 sq __asm__("vf1");
			VU0_ASM("vmul.xyzw %0,%1,%1" : "=j"(sq) : "j"(slide));
			g *= fraction;
			VU0_ASM("vadday.x ACC,%0,%0y" : : "j"(sq));
			VU0_ASM("vmaddz.x %0,%0,%1z" : "+j"(unity) : "j"(sq));
			int nz = vecBits(unity);

			float downhill = (prior - g) >? run;
			int downhillBits;
			FLOAT_BITS_ORDERED(downhillBits, downhill);
			m->gravityVel = downhill;
			s128 scale = vecFromBits(downhillBits);
			tmp[0] = unity;
			qRsqrt(scale, unity);
			if (nz) {
				qWait();
				slide = vecCopy(down);
				slide = qScale3(slide);
			} else slide = vecZero3();
			delta = vecAdd3(delta, slide);
		}
		register s128 sum __asm__("vf1") = vecAdd3(m->vel.v, delta);
		m->vel.v = sum;
		register s128 sq __asm__("vf2") = vecSquareNew(sum);
		VU0_ASM("vadday.x ACC,%0,%0y" : : "j"(sq));
		register s128 unit __asm__("vf7") = one;
		VU0_ASM("vmaddz.x %0,%1,%0z" : "+j"(sq) : "j"(unit));
		qSqrt(sq);
		tmp[0] = sq;
		qWait();
		register s128 root __asm__("vf1");
		VU0_ASM("vaddq.x %0,vf0,Q" : "=j"(root));
		float speedNow = vecXFloatVu(root);
		tmp[1] = root;
		m->linearSpeed = speedNow;
		if (!flying && m->groundSlope <= m->slopeLimit && m->linearSpeed > m->runSpeed) {
			float ratio = m->runSpeed / m->linearSpeed;
			register s128 velocity __asm__("vf1") = vecLoad(m->vel.v);
			m->linearSpeed = m->runSpeed;
			VU0_ASM("vmulx.xyz %0,%0,%1x" : "+j"(velocity) : "j"(reactFloatX(ratio)));
			m->vel.v = velocity;
		}
	} else {
		m->gravityVel += m->gravity * 0.000277777785f;
		register s128 fall __asm__("vf1") = reactFloatX(-m->gravityVel);
		register s128 velocity __asm__("vf2") = m->vel.v;
		VU0_ASM("vaddx.z %0,vf0,%1x" : "+j"(velocity) : "j"(fall));
		s128 sq = vecSquare(velocity);
		m->vel.v = velocity;
		VU0_ASM("vadday.x ACC,%0,%0y" : : "j"(sq));
		VU0_ASM("vmaddz.x %0,%1,%0z" : "+j"(sq) : "j"(one));
		qSqrt(sq);
		tmp[0] = sq;
		qWait();
		s128 root = qRead();
		vecStore(tmp[1], root);
		register int bits __asm__("$3");
		VU0_ASM("qmfc2.ni %0,%1" : "=r"(bits) : "j"(root));
		int out = bits;
		__builtin_memcpy(&m->linearSpeed, &out, 4);
	}
	int arrested = 0;
	if (!(m->flags & 0x400)) {
		float lim = m->linearSpeed * 0.5f;
		if (MVE_Collision2(p, m, false) && m->linearSpeed < lim) arrested = 1;
	}
	if (!(m->flags & 0x800)) {
		if (m->linearSpeed > 0 || m->pGroundMoby || m->pBumpMoby || m->onGround < 4) {
			vec4 test, dest;
			s128 velocity = m->vel.v;
			s128 destination = vecAdd3(p->pos.v, velocity);
			register float half __asm__("$f1") = 0.5f;
			dest.v = destination;
			{

				register s128 unit __asm__("vf2") = one;
				register s128 src __asm__("vf4") = vecLoad(m->vel.v);
				float radius = m->collRadius;
				register s128 offset __asm__("vf3") = vecCopy(src);
				radius *= half;
				register s128 sq __asm__("vf1");
				VU0_ASM("vmul.xyzw %0,%1,%1" : "=j"(sq) : "j"(offset));
				int b = floatBits(radius);
				VU0_ASM("vadday.x ACC,%0,%0y" : : "j"(sq));
				VU0_ASM("vmaddz.x %0,%1,%0z" : "+j"(sq) : "j"(unit));
				unit = vecFromBits(b);
				tmp[0] = sq;
				qRsqrt(unit, sq);
				if (vecBits(sq)) {
					qWait();
					offset = vecCopy(src);
					offset = qScale3(offset);
				} else offset = vecZero3();
				register s128 origin __asm__("vf1") = p->pos.v;
				VU0_OP("vadd.xyz %0,%0,%1" : "+j"(origin) : "j"(offset));
				test.v = origin;
			}
			MVE_GetGroundInfo2(p, m, test, 0);

			hazard = !flying && m->onGround && !(m->flags & 0x80) && m->groundHotspot >= 0 &&
					 (m->avoidHotspots >> m->groundHotspot & 1);
			step = 0;
			register s128 pos __asm__("$4") = p->pos.v;
			if (!flying && m->onGround && (m->flags & 2) && m->groundZ < vecZFloat(pos) - m->maxStepDown) step = 1;
			int slide;
			int slope =
				!flying && m->onGround && (m->flags & 2) && m->groundSlope > m->slopeLimit && m->groundZ < vecZFloat(pos);
			slide = slope;
			register float maxStep __asm__("$f1") = m->maxStepUp;
			float cur = ((vec4f &)p->pos).z;
			int high = cur + maxStep < m->groundZ;
			int bound = MVE_GetBoundArea(p, m);
			int outside = bound != -1 && MB_IsPntInArea(p->pos.v, bound) && !MB_IsPntInArea(dest.v, bound);
			if (slope) {
				register s128 src __asm__("vf4") = vecLoad(m->vel.v);
				int bx = floatBits(m->collRadius);
				register s128 unit __asm__("vf5") = one;
				register s128 next __asm__("vf3") = vecCopy(src);
				register s128 f __asm__("vf2") = vecFromBits(bx);
				register s128 sq __asm__("vf1");
				VU0_ASM("vmul.xyzw %0,%1,%1" : "=j"(sq) : "j"(next));
				VU0_ASM("vadday.x ACC,%0,%0y" : : "j"(sq));
				VU0_ASM("vmaddz.x %0,%1,%0z" : "+j"(sq) : "j"(unit));
				qRsqrt(f, sq);
				int flag = vecBits(sq);
				tmp[0] = sq;
				if (flag) {
					qWait();
					next = vecCopy(src);
					next = qScale3(next);
				} else next = vecZero3();
				float stepUp = m->maxStepUp;
				register int mode __asm__("$5") = 0;
				register float base __asm__("$f12") = 0.1f;
				register moby *skip __asm__("$6") = p;
				register s128 query __asm__("$4") = vecToGpr(vecAdd3(p->pos.v, next));
				float h = GetGroundZ(query, mode, stepUp + base, skip, 32.0f);
				float z = ((vec4f &)p->pos).z;
				slide = z + m->maxStepUp < h || h < z - m->maxStepDown || m->slopeLimit < ({
					register s128 normal __asm__("vf1") = CollOutputNormal.v;
					s128 square = vecSum2(vecSquareNew(normal));
					register s128 raw __asm__("$3");
					VU0_ASM("qmfc2.ni %0, %1" : "=r"(raw) : "j"(normal));
					qSqrt(square);
					float zNormal = vecZFloat(raw);
					tmp[0] = square;
					qWait();
					register s128 root __asm__("vf1") = qRead();
					tmp[1] = root;
					FastArcTan(zNormal, vecXFloat(root));
				});
			}
			register int hot __asm__("$4") = hazard;
			if (hot || step || high || slide || outside) {
				m->linearSpeed = 0;
				m->vel.v = 0;
				arrested = 1;
				MVE_GetGroundInfo2(p, m, p->pos, m->linearSpeed);
			} else {
				p->pos = dest;
				MVE_GetGroundInfo2(p, m, dest, 0);
			}
		}
	} else {
		s128 velocity = m->vel.v;
		p->pos.v = vecAdd3(p->pos.v, velocity);
	}
	float eps = flying ? 0.0f : 0.05f;
	register s128 currentPos __asm__("vf1") = p->pos.v;
	register s128 raw __asm__("$4");
	VU0_OP("qmfc2.ni %0, %1" : "=r"(raw) : "j"(currentPos));
	if ((u8)reactAbove(vecZFloat(raw), m->groundZ + eps)) {
		++m->offGround;
		m->onGround = 0;
		m->hitGroundSpeed = 0;
	} else {
		register int gz __asm__("$3") = floatBits(m->groundZ);
		register long tr __asm__("$2") = gz;
		register s128 height __asm__("vf2");
		VU0_ASM("qmtc2.ni %1,%0" : "=j"(height) : "r"(tr));
		VU0_OP("vaddx.z %0, vf0, %1x" : "+j"(currentPos) : "j"(height));
		p->pos.v = currentPos;
		m->offGround = 0;
		if (++m->onGround == 1) m->hitGroundSpeed = m->gravityVel;
		else m->hitGroundSpeed = 0;
		if (m->groundSlope < m->slopeLimit) m->gravityVel = 0;
	}
	if (!flying && !(m->internalFlags & 12)) {
		register s128 v __asm__("$2") = m->arrestedPos.v;
		register s128 w __asm__("$3") = p->pos.v;
		float xv;
		MMI_OP("mtc1 %1,%0" : "=f"(xv) : "r"(v));
		float xw;
		MMI_OP("mtc1 %1,%0" : "=f"(xw) : "r"(w));
		s128 va;
		MMI_OP("por %0,$0,%1" : "=r"(va) : "r"(v));
		s128 wb = w;
		int far = !(fastAbs(xv - xw) < 0.5f && fastAbs(vecYFloat(va) - vecYFloat(wb)) < 0.5f);
		vec4 now;
		now.v = wb;
		if ((u8)far) {
			m->arrestedPos.v = wb;
			m->arrestedPos.v = moveResetArrest(wb);
		} else if ((u8)moveIsDistant(goal.way, now)) {
			s128 y = moveTickArrest(va);
			register s128 high __asm__("$5");
			MMI_OP("pcpyud %0,%1,%1" : "=r"(high) : "r"(y));
			register s128 lane __asm__("$4");
			float timer;
			MMI_OP("prot3w %1,%2\n\tmtc1 %1,%0" : "=f"(timer), "=&r"(lane) : "r"(high));
			if (timer <= 0) {
				m->arrestedPos.v = y;
				arrested = 1;
			} else m->arrestedPos.v = y;
		}
	}
	if (arrested) {
		if (++m->arrestedTimer >= 8) m->internalFlags |= 0x200;
	} else {
		m->arrestedTimer = 0;
		(int &)m->internalFlags &= ~0x200;
	}
	if (m->onGround == 1) m->internalFlags |= 0x800;
	if (m->linearSpeed != oldSpeed || m->bodyAngularSpeed != oldBody || m->legAngularSpeed != oldLeg ||
		m->linearLimit != oldLimit || m->onGround == 1 || m->offGround == 1)
		m->dirty = 1;
	m->internalFlags |= 0x100000;
	return 1;
}

#undef MOVE_LENGTH

/* Not byte-exact yet: 12 instruction words differ in the quadratic and bounce argument setup. */
GAME_SECTION(MB_UpdateReaction_2) int MB_UpdateReaction(moby *pMoby)
{
	s128 tmp[2];
	s128 slide;
	float xySpeed;
	float r1;
	float r2;
	int ret = 0;
	ReactVars *rVars;
	MoveVars_V2 *mVars;
	MobyReactAnim *rData;
	float curFrame;
	float desiredAnimSpeed;

	rVars = MB_getReactVars(pMoby);
	if (!rVars) return 2;
	mVars = MB_GetMoveVars(pMoby);
	if (!mVars) return 2;
	rData = pMoby->pClass->seqs[pMoby->animSeqId]->animInfo->reactData;
	curFrame = MobyMayaFrame(pMoby);
	if (mVars->reaction_state >= 5) {
		if (rVars->effectTimers[0]) return 3;
		if (!rData) return 3;
		if (rData->animType < 5) return 3;
	}
	if (MB_GetMoveDamper(pMoby) == 0.0f) {
		pMoby->animSpeed = 0.0f;
		if (mVars->pAttach) mVars->pAttach->animSpeed = 0.0f;
		return 2;
	}
	if ((mVars->elv_state != 0 || mVars->reaction_state >= 5) && mVars->reaction_state >= 3) {
		float grav;
		if (rVars->state == 0) grav = rVars->curUpGravity;
		else grav = rVars->curDownGravity;
		register int gravityBits __asm__("$3");
		FLOAT_BITS_ORDERED(gravityBits, grav);
		register long transfer __asm__("$2");
		s128 g;
		s128 v;
		transfer = gravityBits;
		VU0_OP("qmtc2.ni %1, %0" : "=j"(g) : "r"(transfer));
		v = vecLoadFree(mVars->vel.v);
		mVars->vel.v = vecSubZ(v, g);
	}
	/* Apply drag before collision response, preserving Z and W. */
	float minSpeed;
	{
		s128 squareSum = vecSum2(vecSquareFree(mVars->vel.v));
		s128 rootValue;
		qSqrt(squareSum);
		tmp[0] = squareSum;
		qWait();
		rootValue = qRead();
		minSpeed = 0.016666668f;
		vecStore(tmp[1], rootValue);
		{
			register int lowBits __asm__("$2");
			lowBits = vecBits(rootValue);
			*(int *)&xySpeed = lowBits;
		}
	}
	{

		if (rVars->state >= 2) minSpeed = 0.0f;
		Delt(xySpeed, minSpeed, rVars->drag);
	}
	{
		s128 original = vecLoad(mVars->vel.v);
		int lengthBits = floatBits(xySpeed);
		s128 scaled = vecCopy(original);
		s128 lengthX = vecFromBits(lengthBits);
		s128 squareSum = vecSum2(vecSquare(scaled));
		int lowBits;
		qRsqrt(lengthX, squareSum);
		lowBits = vecBits(squareSum);
		tmp[0] = squareSum;
		if (lowBits) {
			scaled = qWaitScale2(original);
		} else {
			VU0_ASM("vsub.xy %0, vf0, vf0" : "+j"(scaled));
		}
		mVars->vel.v = scaled;
	}
	int collided = MVE_Collision2(pMoby, mVars, 1);
	register s128 newVel __asm__("vf1") = mVars->vel.v;
	if (collided) {
		ret = 4;
		newVel = vecMinZ(newVel, reactFloatX(rData->zSpeed_mps * 0.016666668f));
		mVars->vel.v = newVel;
		newVel = vecLoad(mVars->vel.v);
	}
	{
		s128 vel = newVel;
		pMoby->pos.v = vecAdd3(pMoby->pos.v, vel);
	}
	if (mVars->reaction_state >= 3) {
		s128 square = vecSquare(mVars->vel.v);
		float threshold = 0.000277777814f;
		s128 sq = vecSum2(square);
		float face;
		tmp[0] = sq;
		if (vecXFloat(sq) > threshold) {
			s128 vel = mVars->vel.v;
			face = FastAddRots(FastArcTan(vecXFloat(vel), vecYFloat(vel)), 3.1415927f);
		} else {
			face = mVars->bodyFacing;
		}
		OrganicDeltAng(mVars->legFacing, face, mVars->legAngularSpeed, 0.0139626348f, 0.0139626348f, 12.566371f, 0);
		OrganicDeltAng(mVars->bodyFacing, face, mVars->bodyAngularSpeed, 0.0139626348f, 0.0139626348f, 12.566371f, 0);
	}
	MVE_GetGroundInfo2(pMoby, mVars, pMoby->pos, 0.0f);
	desiredAnimSpeed = pMoby->animSpeed;
	/* Sync the animation to the apex and the predicted landing. */
	if (rVars->peakFrame >= 0.0f) {
		switch (rVars->state) {
		case 0: {
			register float gravity __asm__("$f1") = rVars->curUpGravity;
			float t = fastAbs(((volatile vec4f *)&mVars->vel)->z / gravity);
			if (t > 2.0f) {
				float frameDelt = (rVars->peakFrame - curFrame) * 2.0f;
				desiredAnimSpeed = frameDelt / t;
			} else {
				desiredAnimSpeed = 1.0f;
			}
			{
				register float zero __asm__("$f0") = 0.0f;
				float up = ((vec4f *)&mVars->vel)->z;
				if (up < zero) rVars->state = 1;
			}
		} break;
		case 1:
			if (curFrame >= rVars->landFrame) {
				desiredAnimSpeed = 0.0f;
			} else {
				float a = rVars->curDownGravity * -0.5f;
				float posZ = ((vec4f *)&pMoby->pos)->z;
				float ground = mVars->groundZ;
				float v = ((vec4f *)&mVars->vel)->z;
				float frames;
				float frameDelt;
				float height = posZ - ground;
				float vel = v - a;
				int n = SolveQuad(a, vel, height, r1, r2);
				frames = 60.0f;
				if (n > 0 && r1 > 0.0f && r1 < frames) frames = r1;
				frameDelt = (rVars->landFrame - curFrame) * 2.0f;
				frames = frames >? 0.0001f;
				desiredAnimSpeed = frameDelt / frames <? 2.0f >? 0.0f;
			}
			if (mVars->groundZ > 0.0f && (u8)reactAtOrBelow(((vec4f *)&pMoby->pos)->z, mVars->groundZ)) {
				float speed;
				float minimum;
				float drag;
				s128 vel;
				float scale = 1.5f;
				rVars->state = 2;
				ret |= 4;
				int word = *(int *)&mVars->groundZ;
				s128 groundPos = vecLoad(pMoby->pos.v);
				register s128 gz __asm__("vf3");
				VU0_ASM("qmtc2.ni %1, %0" : "=j"(gz) : "r"(word));
				groundPos = vecSetZFree(groundPos, gz);
				pMoby->pos.v = groundPos;
				vel = mVars->vel.v;
				float impact = vecZFloat(vel) * scale;
				{
					s128 squareSum = vecSum2(vecSquareFree(vel));
					s128 rootValue;
					qSqrt(squareSum);
					mVars->hitGroundSpeed = impact;
					tmp[0] = squareSum;
					qWait();
					rootValue = qRead();
					minimum = 0.0f;
					vecStore(tmp[1], rootValue);
					{
						register int lowBits __asm__("$4");
						lowBits = vecBitsFree(rootValue);
						*(int *)&speed = lowBits;
					}
				}
				drag = rVars->bounceDamp;
				Delt(speed, minimum, drag);
				{
					s128 original = vecLoad(mVars->vel.v);
					int lengthBits = floatBits(speed);
					s128 scaled = vecCopy(original);
					s128 lengthX = vecFromBits(lengthBits);
					s128 squareSum = vecSum2(vecSquare(scaled));
					int lowBits;
					qRsqrt(lengthX, squareSum);
					lowBits = vecBits(squareSum);
					tmp[0] = squareSum;
					if (lowBits) {
						scaled = qWaitScale2(original);
					} else {
						VU0_ASM("vsub.xy %0, vf0, vf0" : "+j"(scaled));
					}
					mVars->vel.v = scaled;
				}
				mVars->vel.v = vecSetZ(mVars->vel.v, vecFromBitsFree(fastZero()));
			}
			{
				register float lim __asm__("$f0") = -0.5f;
				if (((vec4f *)&mVars->vel)->z < lim) ret |= 2;
			}
			break;
		case 2: {
			s128 pos = pMoby->pos.v;
			desiredAnimSpeed = 1.0f;
			if ((u8)reactAbove(vecZFloat(pos) - mVars->collRadius, mVars->groundZ)) {
				ret |= 2;
				goto testAnim;
			} else {
				float speed;
				float minimum;
				float drag;
				s128 ones = vecOneFree();
				register s128 gz __asm__("vf3") = reactFloatX(mVars->groundZ);
				VU0_OP("vaddx.z %0, vf0, %1x" : "+j"(pos) : "j"(gz));
				pMoby->pos.v = pos;
				{
					s128 squareSum = vecSum3(ones, vecSquareFree(mVars->vel.v));
					register s128 rootValue __asm__("vf2");
					qSqrt(squareSum);
					tmp[0] = squareSum;
					qWait();
					rootValue = qRead();
					vecStore(tmp[1], rootValue);
					{
						register int lowBits __asm__("$3");
						VU0_ASM("qmfc2.ni %0, %1" : "=r"(lowBits) : "j"(rootValue));
						*(int *)&mVars->hitGroundSpeed = lowBits;
					}
				}
				{
					s128 squareSum = vecSum2(vecSquareFree(vecLoad(mVars->vel.v)));
					s128 rootValue;
					qSqrt(squareSum);
					tmp[0] = squareSum;
					qWait();
					rootValue = qRead();
					minimum = 0.0f;
					vecStore(tmp[1], rootValue);
					{
						register int lowBits __asm__("$4");
						lowBits = vecBitsFree(rootValue);
						*(int *)&speed = lowBits;
					}
				}
				drag = rVars->bounceDamp;
				Delt(speed, minimum, drag);
				s128 original = vecLoad(mVars->vel.v);
				int lengthBits = floatBits(speed);
				slide = vecCopy(original);
				s128 lengthX = vecFromBits(lengthBits);
				s128 squareSum = vecSum2(vecSquare(slide));
				int lowBits;
				qRsqrt(lengthX, squareSum);
				lowBits = vecBits(squareSum);
				tmp[0] = squareSum;
				if (!lowBits) goto zeroSlide;
				qWait();
				slide = original;
				goto scaleSlide;
			}
		} break;
		}
	} else {
		if (mVars->groundZ > 0.0f && (u8)reactAtOrBelow(((vec4f *)&pMoby->pos)->z, mVars->groundZ)) {
			{
				float speed;
				float minimum;
				float drag;
				s128 vel;
				float scale = 1.5f;
				rVars->state = 2;
				ret |= 4;
				int word = *(int *)&mVars->groundZ;
				s128 groundPos = vecLoad(pMoby->pos.v);
				register s128 gz __asm__("vf3");
				VU0_ASM("qmtc2.ni %1, %0" : "=j"(gz) : "r"(word));
				groundPos = vecSetZFree(groundPos, gz);
				pMoby->pos.v = groundPos;
				vel = mVars->vel.v;
				float impact = vecZFloat(vel) * scale;
				{
					s128 squareSum = vecSum2(vecSquareFree(vel));
					s128 rootValue;
					qSqrt(squareSum);
					mVars->hitGroundSpeed = impact;
					tmp[0] = squareSum;
					qWait();
					rootValue = qRead();
					minimum = 0.0f;
					vecStore(tmp[1], rootValue);
					{
						register int lowBits __asm__("$4");
						lowBits = vecBitsFree(rootValue);
						*(int *)&speed = lowBits;
					}
				}
				drag = rVars->bounceDamp;
				Delt(speed, minimum, drag);
				s128 original = vecLoad(mVars->vel.v);
				int lengthBits = floatBits(speed);
				slide = vecCopy(original);
				s128 lengthX = vecFromBits(lengthBits);
				s128 squareSum = vecSum2(vecSquare(slide));
				int lowBits;
				qRsqrt(lengthX, squareSum);
				lowBits = vecBits(squareSum);
				tmp[0] = squareSum;
				if (!lowBits) goto zeroSlide;
				qWait();
				slide = original;
			}
			/* Both landing paths scale XY by Q and cancel vertical motion. */
		scaleSlide:
			slide = qScale2(slide);
			goto storeSlide;
		zeroSlide:
			VU0_ASM("vsub.xy %0, vf0, vf0" : "+j"(slide));
		storeSlide:
			mVars->vel.v = slide;
			mVars->vel.v = vecSetZ(mVars->vel.v, vecFromBitsFree(fastZero()));
		}
	testAnim:
		if (pMoby->animFlags & 2) ret |= 2;
		else if (rData && rData->endFrame && (float)rData->endFrame <= curFrame) ret |= 2;
	}
	desiredAnimSpeed = desiredAnimSpeed <? 10.0f >? 0.0f;
	Delt(pMoby->animSpeed, desiredAnimSpeed, 0.2f);
	{
		s128 pos = pMoby->pos.v;
		int dead = 0;
		register int flags __asm__("$3");
		if (vecZFloat(pos) < rVars->deathHeight || vecXFloat(pos) < 2.0f || vecXFloat(pos) > 1021.0f ||
			vecYFloat(pos) < 2.0f || vecYFloat(pos) > 1021.0f || vecZFloat(pos) < 2.0f || vecZFloat(pos) > 1021.0f)
			dead = 1;
		flags = rVars->flags;
		if (dead) ret |= 3;
		int reactionFlags = flags;
		{
			register s128 vel __asm__("vf1");
			int hs;
			f32 len;
			float cutoff;
			register int check __asm__("$3") = flags & 2;
			vel = mVars->vel.v;
			if (check && (ret & 4) && vecZFloat(vel) <= 0.0f) ret |= 2;
			if (ret & 2) {
				if (reactionFlags & 1) ret |= 1;
				else if (reactionFlags & 2) ret |= 1;
				else {
					hs = mVars->groundHotspot;
					goto testSpot;
				}
			}
			hs = mVars->groundHotspot;
		testSpot:
			if (hs >= 0 && (rVars->deadlyHotSpots >> hs & 1) && mVars->passThruSurface > 0.0f && pMoby->oClass != 0x268b)
				ret |= 3;
			{
				s128 sq = vecSum2(vecSquare(vel));
				s128 root;
				qSqrt(sq);
				tmp[0] = sq;
				qWait();
				root = qRead();
				cutoff = 0.018333334f;
				s32 bits;
				bits = vecBits(root);
				__builtin_memcpy(&len, &bits, 4);
				tmp[1] = root;
			}
			if (len < cutoff) {
				if (++rVars->eternalDeathCount >= 60) {
					rVars->eternalDeathCount = 60;
					if (rVars->flags & 1) ret |= 3;
					else ret |= 2;
				}
			} else {
				rVars->eternalDeathCount = 0;
			}
		}
	}
	mVars->onGround = 0;
	mVars->offGround++;
	return ret;
}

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
	vec4 bottom;
	int collFlags;
	int restore;
	int hotspot;
	float passDepth;

	top.v = mveAddZ(pos.v, pMoveVars->maxStepUp + 0.1f);
	if (checkDist <= 0.0f) {
		float extra;
		if (pMoveVars->offGround > 0 || MB_GetMoveReaction(pMoby))
			extra = 16.0f;
		else
			extra = 2.0f;
		checkDist = pMoveVars->maxStepDown + extra;
	}
	bottom.v = mveSubZ(pos.v, checkDist);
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
	if (!CollLine_Fix(&top, &bottom, collFlags, pMoby, 0)) {
		pMoveVars->passThruSurfaceType = -1;
		pMoveVars->groundNormal.v = 0;
		pMoveVars->groundZ = 0.0f;
		pMoveVars->pGroundMoby = 0;
		pMoveVars->groundHotspot = -1;
		pMoveVars->groundSlope = 0.0f;
	} else {
		hotspot = CollHotspot();
		pMoveVars->groundHotspot = hotspot;
		if ((pMoveVars->flags & 0x1000) && hotspot >= 0 && ((pMoveVars->passThruHotspots >> hotspot) & 1)) {
			pMoveVars->passThruSurfaceType = hotspot;
			passDepth = mvePassDepth(((vec4f *)&CollOutput.ip)->z, pos, pMoveVars->collRadius);
			pMoveVars->passThruSurface = passDepth;
			pMoveVars->passThruNormal = CollOutput.normal;
			pMoveVars->passThruPoint = CollOutput.ip;
			pMoveVars->passThruSurface = (passDepth <? 1.0f) >? 0.0f;
			pMoveVars->numColl++;
			if (CollLine_Fix(&top, &bottom, collFlags | 0x20 | hotspot << 8, pMoby, 0)) {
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
			passDepth = mvePassDepth(pMoveVars->groundZ + 0.2f, pos, pMoveVars->collRadius);
			pMoveVars->passThruSurface = passDepth;
			pMoveVars->passThruNormal = CollOutput.normal;
			pMoveVars->passThruSurface = (passDepth <? 1.0f) >? 0.0f;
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

/* n scaled by num / |n|, or zero when n has no length. */
static inline s128 mvcScaleTo(s128 n, float num, s128 one)
{
	s128 sq = vecDot3(n, n, one);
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
	int hotspot;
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
		hotspot = CollHotspot();
		if ((pMoveVars->flags & 0x1000) && !(collFlags & 0x20) && hotspot >= 0 && ((pMoveVars->passThruHotspots >> hotspot) & 1)) {
			s128 depth;
			s128 normLenSq;
			s128 normLen;
			float passDepth;
			pMoveVars->passThruSurfaceType = hotspot;
			depth = vecDot3(vecSub3(spherePos.v, CollOutput.ip.v), CollOutput.normal.v, one);
			normLenSq = vecDot3(CollOutput.normal.v, CollOutput.normal.v, one);
			qSqrt(normLenSq);
			qWait();
			VU0_OP("vaddq.x %0, vf0, Q" : "=j"(normLen));
			passDepth = 1.0f - vecXFloat(depth) / vecXFloat(normLen) / pMoveVars->collRadius;
			collFlags |= 0x20 | hotspot << 8;
			pMoveVars->passThruSurface = passDepth;
			pMoveVars->passThruNormal = CollOutput.normal;
			pMoveVars->passThruSurface = (passDepth <? 1.0f) >? 0.0f;
			pMoveVars->passThruPoint = CollOutput.ip;
		} else if (bounce) {
			s128 n = CollOutput.normal.v;
			s128 lenSq = vecDot3(n, n, one);
			s128 vel;
			float velDot;
			qInvSqrt(lenSq);
			if (vecBits(lenSq)) {
				qWait();
				n = qScale3Free(n);
			} else {
				n = vecZero3Free();
			}
			vel = pMoveVars->vel.v;
			velDot = vecXFloat(vecDot3(vel, n, one));
			if (velDot < 0.0f) {
				if (vecZFloat(n) >= 0.707f) {
					pMoveVars->hitGroundSpeed = vecZFloat(vel) * 1.5f;
					pMoveVars->vel.v = vecSub3(pMoveVars->vel.v, mvcScaleTo(n, velDot, one));
				} else {
					ReactVars *pRVars = MB_getReactVars(pMoby);
					float k = velDot * -(pRVars->bounceDamp + 1.0f);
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
		s128 lenSq;
		s128 h;
		float speed;
		VU0_OP("vmul.xyzw %0, %1, %1\n\tvaddy.x %0, %0, %0y" : "=&j"(lenSq) : "j"(pMoveVars->vel.v));
		qSqrt(lenSq);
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

extern void *pRegistered_PostDraws __asm__("pRegistered_PostDraws");
extern moby *MobyTargetableList[] __asm__("MobyTargetableList");
extern MathUtilities MU __asm__("D_222010");
void RegisterDrawFunction(void *&, void (*)(moby *), moby *) __asm__("RegisterDrawFunction");
int FastDecTimer(u16 &) __asm__("FastDecTimer___dupe3");
void MB_EndColorFlash(moby *, void *) __asm__("MB_EndColorFlash");
int MB_rand(int) __asm__("MB_rand");
int MB_randRangeInt(int, int) __asm__("MB_randRangeInt");
float MB_randRange(float, float) __asm__("MB_randRange");
float MB_randRot() __asm__("MB_randRot");
void MB_randSphere(vec4 &, float, float) __asm__("MB_randSphere");
s128 MB_GetRandomShadowSurfacePoint(moby *, int) __asm__("MB_GetRandomShadowSurfacePoint");
PartInstance *SpawnPart_097(vec4 &, vec4 &, int, int, int, int, int, float, float, float, int) __asm__("SpawnPart_097");
void CollDamageMobyDirect(moby *, moby *, int, float, s128, s128) __asm__("CollDamageMobyDirect___dupe2");
BogeyVars *MB_GetBogeyVars(moby *) __asm__("MB_GetBogeyVars");
void ShadowVolume_Electric(fxSpawningInterface_t *, moby *, s128, int, int, int, int,
						   float) __asm__("ShadowVolume_Electric");
void ShadowVolume_Fire(fxSpawningInterface_t *, moby *, s128, int, float, int, int) __asm__("ShadowVolume_Fire");
void ShadowVolume_Ice(fxSpawningInterface_t *, moby *, s128, int, float) __asm__("ShadowVolume_Ice");
void MB_MistDeathEffect(moby *, s128, int, int, int, int, int, int, int, float) __asm__("MB_MistDeathEffect");
void *SpawnPart_002(vec4 &, vec4 &, vec4 &, int, int, int, int, int, int) __asm__("SpawnPart_002");
moby *Lightning_SimpleTwoPoint(fxSpawningInterface_t *, vec4 &, vec4 &, int, int, bool, void *, moby *, moby *,
							   int) __asm__("Lightning_SimpleTwoPoint");

/* Not byte-exact yet: 16 instruction words differ in the lightning particle loops. */
GAME_SECTION(MB_UpdateReactionEffects) void MB_UpdateReactionEffects(moby *pMoby)
{
	modPostFXDef_t def;
	s128 distanceScratch[1];
	ReactVars *rVars;
	MoveVars_V2 *mVars;
	vec4 vel;
	if (!pMoby) return;
	rVars = MB_getReactVars(pMoby);
	if (!rVars || !rVars->effectStates) return;
	vel.v = 0;
	mVars = MB_GetMoveVars(pMoby);
	if (mVars) vel = mVars->vel;
	else {
		VehicleBase *vehicle = GB_GetVehicleForMoby(pMoby);
		if (vehicle) vel = vehicle->vel;
	}
	if (pMoby->modeBits & 1) return;
	TargetVars *bestVars;
	s128 one;
	s128 scale;
	s128 particle;
	s128 fall;
	if (rVars->effectStates & 0x10) {
		if (FastDecTimer(rVars->effectTimers[4])) rVars->effectStates &= ~0x10;
		else RegisterDrawFunction(pRegistered_PostDraws, MVE_DrawImpactEffect, pMoby);
	}

	/* Acid deals damage once every twenty frames, staggered by moby. */
	if (rVars->effectStates & 0x20) {
		if (FastDecTimer(rVars->effectTimers[5])) {
			rVars->effectStates &= ~0x20;
			MB_EndColorFlash(pMoby, 0);

		} else {
			def = GetModPostFXDefDirectly(7);
			float damage = 0.0f;
			if (MB_getTargetVars(pMoby)) damage = rVars->acidDamage / (def.sFXtimer / 20.0f - 1.0f);
			MB_StartColorFlash(pMoby, 5, 0x80308010, 0);
			moby *emitter;
			vec4 pos, shotVel;
			emitter = (mVars && mVars->pAttach && MB_rand(2)) ? mVars->pAttach : pMoby;
			particle = wordsConstX(0x41200000);
			pos.v = MB_GetRandomShadowSurfacePoint(emitter, -1);
			for (int p = 2; p >= 0; p--) {
				MB_randSphere(shotVel, 0.05f, 0.075f);
				pos.v = vecAdd3Free(vecScale3Free(shotVel.v, particle), emitter->pos.v);
				int frames = MB_randRangeInt(10, 30);
				int rotation = MB_randRangeInt(-1, -3);
				PartInstance *part =
					SpawnPart_097(pos, shotVel, frames, 0x5a182, rotation, 0x70, 0, 105000.0f, 210000.0f, 0.0016666667f, 0);
				if (part) {
					part->gs_alpha = MB_rand(2) ? 0x48 : 0x44;
					part->tex = *PartClassTexs[23];
				}
			}

			for (int p = 2; p >= 0; p--) {
				MB_randSphere(shotVel, 0.015f, 0.06f);
				pos.v = vecAdd3Free(vecScale3Free(shotVel.v, particle), emitter->pos.v);
				int frames = MB_randRangeInt(10, 30);
				int rotation = MB_randRangeInt(-1, -3);
				PartInstance *part =
					SpawnPart_097(pos, shotVel, frames, 0x55a182, rotation, 0x40, 0, 81900.0f, 58800.0f, 0.0016666667f, 0);
				if (part) {
					part->gs_alpha = MB_rand(2) ? 0x48 : 0x44;
					part->tex = *PartClassTexs[105];
				}
			}

			if (((int)pMoby + worldUpdateTime) % 20 == 0) CollDamageMobyDirect(pMoby, 0, 0xa01, damage, pMoby->pos.v, 0);
		}
	}
	if (rVars->effectStates & 0x40) {
		if (FastDecTimer(rVars->effectTimers[6])) {
			rVars->effectStates &= ~0x40;
			MB_EndColorFlash(pMoby, 0);
			BogeyVars *bogey = MB_GetBogeyVars(pMoby);
			if (bogey) bogey->flags &= ~0x1000;
		} else {
			BogeyVars *bogey = MB_GetBogeyVars(pMoby);
			if (bogey) bogey->flags |= 0x1000;
			MB_StartColorFlash(pMoby, 5, 0x8020cfff, 0);
			moby *emitter;
			vec4 pos, shotVel;
			emitter = (mVars && mVars->pAttach && MB_rand(2)) ? mVars->pAttach : pMoby;
			particle = wordsConstX(0x41200000);
			pos.v = MB_GetRandomShadowSurfacePoint(emitter, -1);
			for (int p = 2; p >= 0; p--) {
				MB_randSphere(shotVel, 0.022f, 0.045f);
				pos.v = vecAdd3Free(vecScale3Free(shotVel.v, particle), emitter->pos.v);
				int frames = MB_randRangeInt(10, 30);
				int rotation = MB_randRangeInt(-1, -3);
				PartInstance *part =
					SpawnPart_097(pos, shotVel, frames, 0x7080, rotation, 0x70, 0, 105000.0f, 210000.0f, -0.0016666667f, 0);
				if (part) {
					part->gs_alpha = MB_rand(2) ? 0x48 : 0x44;
					part->tex = *PartClassTexs[23];
				}
			}

			for (int p = 2; p >= 0; p--) {
				MB_randSphere(shotVel, 0.0075f, 0.03f);
				pos.v = vecAdd3Free(vecScale3Free(shotVel.v, particle), emitter->pos.v);
				int frames = MB_randRangeInt(10, 30);
				int rotation = MB_randRangeInt(-1, -3);
				PartInstance *part =
					SpawnPart_097(pos, shotVel, frames, 0x7080, rotation, 0x40, 0, 81900.0f, 58800.0f, -0.0016666667f, 0);
				if (part) {
					part->gs_alpha = MB_rand(2) ? 0x48 : 0x44;
					part->tex = *PartClassTexs[105];
				}
			}
		}
	}
	if (rVars->effectStates & 4) {
		if (FastDecTimer(rVars->effectTimers[2])) rVars->effectStates &= ~4;
		else {
			float intensity = rVars->effectTimers[2] / 20.0f <? 1.0f >? 0.0f;
			ShadowVolume_Electric(&FXSpawn, pMoby, vel.v, rVars->effectPrimMask, 0x80804020, 2, 3, intensity);
			if (mVars && mVars->pAttach)
				ShadowVolume_Electric(&FXSpawn, mVars->pAttach, vel.v, rVars->effectPrimMask, 0x80804020, 2, 3, intensity);
		}
	}

	/* On expiry or death, arc to the nearest eligible target. */
	if (rVars->effectStates & 0x80) {
		if (FastDecTimer(rVars->effectTimers[7]) || (mVars && mVars->reaction_state >= 5)) {
			rVars->effectTimers[7] = 0;
			rVars->effectStates &= ~0x80;
			def = GetModPostFXDefDirectly(8);
			moby *best = 0;
			bestVars = 0;
			float maxDistSq = def.fModifier * def.fModifier;
			int k = 0;
			moby *candidate = MobyTargetableList[k];
			if (candidate) {
				one = vecOneFree();
				do {
					if (candidate->modeBits & 1) continue;
					if ((*(u64 *)&candidate->updateDist & ((u64)0x8208 << 29)) == ((u64)0x8200 << 23) &&
						!candidate->collData)
						continue;
					if (!candidate->collData || pMoby == candidate) continue;
					ReactVars *react = MB_getReactVars(candidate);
					if (!react || (react->effectStates & 4)) continue;
					TargetVars *target = MB_getTargetVars(candidate);
					if (!target || (target->bogeyType & 7)) continue;
					s128 other = candidate->pos.v;
					register s128 here __asm__("vf2") = pMoby->pos.v;
					VU0_OP("vsub.xyz %0, %0, %1" : "+j"(here) : "j"(other));
					s128 sum = vecSum3Self(vecSquareFree(here), one);
					distanceScratch[0] = sum;
					float dist = vecXFloat(sum);
					if (dist < maxDistSq) {
						bestVars = target;
						best = candidate;
						maxDistSq = dist;
					}
				} while ((candidate = MobyTargetableList[++k]) != 0);
			}
			if (best) {
				vec4 startPos, endPos;
				fall = wordsConstX(0x3e2aaaab);
				scale = wordsConstX(0x3a800000);
				startPos.v = MB_GetRandomShadowSurfacePoint(pMoby, -1);
				int tex = 0x10019;
				endPos.v = MB_GetRandomShadowSurfacePoint(best, -1);
				Lightning_SimpleTwoPoint(&FXSpawn, startPos, endPos, 30, 4, true, 0, pMoby, best, 0x80804020);
				CollDamageMobyDirect(best, bestVars->mobyThatHurtMeLast, 0x20040, D_21F300, best->pos.v, 0);
				for (int i = 11; i >= 0;) {
					i--;
					vec4 vel0, vel1;
					float speed = MB_randRange(6.0f, 12.0f) * 0.016666668f;
					float angle = MB_randRot();
					float elevation = MB_randRot();
					s128 raw = MU.GetVectorSphere(speed, angle, elevation);
					/* Pack 0.2f in W for both particle velocities. */
					register s128 w __asm__("$6");
					register long hi __asm__("$3");
					int bits;
					MMI_ASM("li %0, 0x3e4ccccd\n\tdsll32 %1, %0, 0" : "=r"(bits), "=r"(hi));
					s128 origin = vecFromBits(raw);
					MMI_OP("pcpyld %0, %1, $0" : "=r"(w) : "r"(hi));
					s128 wt = vecFromBitsFree(w);
					vel0.v = raw;
					s128 base = vecCopyWFree(origin, wt);
					vel1.v = base;
					s128 copy = vecCopyFree(base);
					s128 finish = vecSubZFree(copy, fall);
					vel1.v = finish;
					vel0.v = base;
					vel1.v = vecCopyWFree(finish, wt);
					SpawnPart_002(endPos, vel0, vel1, 0x80408080, 0x80804020, 10, 10, 10, tex);
				}

				/* Repeat the arc between the two bounding sphere centers. */
				startPos = *(vec4 *)&pMoby->bSphere;
				startPos.v = vecScale3Free(startPos.v, scale);
				int tex2 = 0x10019;
				endPos = *(vec4 *)&best->bSphere;
				endPos.v = vecScale3Free(endPos.v, scale);
				Lightning_SimpleTwoPoint(&FXSpawn, startPos, endPos, 30, 4, true, 0, pMoby, best, 0x80804020);
				CollDamageMobyDirect(best, bestVars->mobyThatHurtMeLast, 0x20040, D_21F300, best->pos.v, 0);
				for (int i = 11; i >= 0;) {
					i--;
					vec4 vel0, vel1;
					float speed = MB_randRange(6.0f, 12.0f) * 0.016666668f;
					float angle = MB_randRot();
					float elevation = MB_randRot();
					s128 raw = MU.GetVectorSphere(speed, angle, elevation);
					/* Pack 0.2f in W for both particle velocities. */
					register s128 w __asm__("$4");
					register long hi __asm__("$3");
					int bits;
					MMI_ASM("li %0, 0x3e4ccccd\n\tdsll32 %1, %0, 0" : "=r"(bits), "=r"(hi));
					s128 origin = vecFromBits(raw);
					MMI_OP("pcpyld %0, %1, $0" : "=r"(w) : "r"(hi));
					s128 wt = vecFromBitsFree(w);
					vel0.v = raw;
					s128 base = vecCopyWFree(origin, wt);
					vel1.v = base;
					s128 copy = vecCopyFree(base);
					s128 finish = vecSubZFree(copy, fall);
					vel1.v = finish;
					vel0.v = base;
					vel1.v = vecCopyWFree(finish, wt);
					SpawnPart_002(endPos, vel0, vel1, 0x80408080, 0x80804020, 10, 10, 10, tex2);
				}
			}
		} else {
			ShadowVolume_Electric(&FXSpawn, pMoby, vel.v, rVars->effectPrimMask, 0x80408080, 3, 4, 1.0f);
			if (mVars && mVars->pAttach)
				ShadowVolume_Electric(&FXSpawn, mVars->pAttach, vel.v, rVars->effectPrimMask, 0x80408080, 3, 4, 1.0f);
		}
	}
	if (rVars->effectStates & 2) {
		if (FastDecTimer(rVars->effectTimers[1])) rVars->effectStates &= ~2;
		else {
			float intensity = rVars->effectTimers[1] / 30.0f <? 1.0f >? 0.0f;
			ShadowVolume_Fire(&FXSpawn, pMoby, vel.v, rVars->effectPrimMask, intensity, 0, 0);
			if (mVars && mVars->pAttach)
				ShadowVolume_Fire(&FXSpawn, mVars->pAttach, vel.v, rVars->effectPrimMask, intensity, 0, 0);
		}
	}
	if (rVars->effectStates & 1) {
		if (FastDecTimer(rVars->effectTimers[0])) {
			rVars->effectStates &= ~1;
			pMoby->alpha = 0x80;
			if (mVars && mVars->pAttach) mVars->pAttach->alpha = 0x80;
			MB_EndColorFlash(pMoby, 0);
		} else {
			def = GetModPostFXDefDirectly(3);
			int stopped = MB_GetMoveDamper(pMoby) == 0.0f;
			MB_StartColorFlash(pMoby, 5, 0x80804000, 0);
			ShadowVolume_Ice(&FXSpawn, pMoby, vel.v, rVars->effectPrimMask, 0.5f);
			if (mVars && mVars->pAttach) ShadowVolume_Ice(&FXSpawn, mVars->pAttach, vel.v, rVars->effectPrimMask, 0.5f);
			if (stopped) {
				pMoby->alpha = 0x80;
				if (mVars && mVars->pAttach) mVars->pAttach->alpha = 0x80;
			}
		}
	}
	if (rVars->effectStates & 8) {
		if (FastDecTimer(rVars->effectTimers[3])) rVars->effectStates &= ~8;
		else {
			MB_MistDeathEffect(pMoby, vel.v, rVars->effectPrimMask, 0x4f804020, 10, 16, 0x5e, 0, 0, 1.2f);
			if (mVars && mVars->pAttach)
				MB_MistDeathEffect(mVars->pAttach, vel.v, rVars->effectPrimMask, 0x4f804020, 10, 16, 0x5e, 0, 0, 1.2f);
		}
	}
}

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
	float fallSpeed;
	s128 horizSq;
	s128 horizSpeed;

	ringClr = Level == 4 ? 0x18204030 : 0x18808080;
	pos.v = pMoveVars->passThruPoint.v;
	VU0_OP("vaddx.z %0, %0, %1x" : "+j"(pos.v) : "j"(vecFromBits(floatBits(0.04f))));
	if ((worldUpdateTime & 0xf) == (((int)pMoby >> 8) & 0xf)) {
		MB_RandomizeVectorRange(-pMoveVars->collRadius * 0.5f, pMoveVars->collRadius * 0.5f);
		SpawnPart_045(pos, pMoveVars->collRadius * MB_randRange(0.4f, 0.6f), 0, ringClr, 5250.0f);
	}
	fallSpeed = fastAbs(((vec4f *)&pMoveVars->vel)->z);
	if (fallSpeed > 0.016666668f) {
		if (!(pMoveVars->internalFlags & 0x80000)) {
			float size = pMoveVars->collRadius * 40.0f * fallSpeed;
			if (pMoveVars->passThruSurfaceType == 14)
				size *= 0.5f;
			if (pMoveVars->collRadius < size) {
				do {
					int color = Level == 4 ? 0x80204030 : 0x80462828;
					*(s128 *)&rot = 0;
					SpawnMoby_775_V2(pos, rot, pMoveVars->collRadius, size, color);
					size -= 2.0f;
					SpawnPart_045(pos, pMoveVars->collRadius, 0, ringClr, (size - pMoveVars->collRadius) * 210000.0f * 0.0333333f);
					drops += (int)(fastAbs(((vec4f *)&pMoveVars->vel)->z) * 30.0f * pMoveVars->collRadius);
				} while (pMoveVars->collRadius < size);
			}
		}
		SpawnPart_045(pos, pMoveVars->collRadius, 0, ringClr, MB_randRange(10500.0f, 21000.0f));
		drops += (int)(fastAbs(((vec4f *)&pMoveVars->vel)->z) * 30.0f * pMoveVars->collRadius);
	}
	VU0_OP("vmul.xyzw %0, %1, %1\n\tvaddy.x %0, %0, %0y" : "=&j"(horizSq) : "j"(pMoveVars->vel.v));
	qSqrt(horizSq);
	qWait();
	VU0_OP("vaddq.x %0, vf0, Q" : "=j"(horizSpeed));
	if (vecXFloat(horizSpeed) > 0.016666668f) {
		if ((worldUpdateTime & 1) == (((int)pMoby >> 8) & 1)) {
			MB_RandomizeVectorRange(-pMoveVars->collRadius * 0.5f, pMoveVars->collRadius * 0.5f);
			SpawnPart_045(pos, pMoveVars->collRadius, 0, ringClr, 10500.0f);
		}
		drops += (int)(pMoveVars->passThruSurface * 4.0f * pMoveVars->collRadius);
	}
	for (; drops > 0; drops--) {
		float ang = MB_randRot();
		float speed = MB_randRange(0.0f, pMoveVars->linearSpeed * 0.5f + 0.033333335f);
		s128 sinCos = vecSinCos(vecFromBits(floatBits(ang)));
		float sinA = vecXFloat(sinCos);
		float cosA = vecYFloat(sinCos);
		float up = MB_randRange(0.0f, fastAbs(((vec4f *)&pMoveVars->vel)->z) * 0.8f) + 0.033333335f;
		float lifeW = MB_randRange(0.1f, 0.3f);
		int slow;
		int fade;
		int color0;
		int color1;
		{
			s128 xy = wordsMergeLowNew(floatBits(sinA * speed), floatBits(cosA * speed));
			s128 zw = wordsMergeLowNew(floatBits(lifeW), floatBits(up));
			vel0.v = wordsJoinLow(zw, xy);
		}
		rPos = pos;
		VU0_OP("vaddx.x %0, %0, %1x" : "+j"(rPos.v) : "j"(vecFromBits(floatBits(MB_randRange(0.0f, cosA * pMoveVars->collRadius * 0.5f)))));
		VU0_OP("vaddx.y %0, %0, %1x" : "+j"(rPos.v) : "j"(vecFromBits(floatBits(MB_randRange(0.0f, sinA * pMoveVars->collRadius * 0.5f)))));
		slow = MB_randRangeInt(40, 80);
		fade = MB_randRangeInt(10, 30);
		vel1.v = vecScale3(vel0.v, vecFromBits(0x3e800000));
		VU0_OP("vaddx.z %0, %0, %1x" : "+j"(vel1.v) : "j"(vecFromBits(floatBits(-(pMoveVars->gravity * 0.00027777778f) * (float)(slow + 1)))));
		if (pMoveVars->passThruSurfaceType == 14) {
			color0 = 0x80688040;
			color1 = 0x80688040;
		} else {
			color0 = 0x80806060;
			color1 = 0x60808080;
		}
		if (Level == 4) {
			color0 = 0x80204030;
			color1 = 0x80204030;
		}
		SpawnPart_002(rPos, vel0, vel1, color0, color1, 1, slow, fade, 0x23);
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
	vec2 sinCos;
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
		v = mveRadial(angle, dist, &sinCos);
		{
			s128 out = pos.v;
			s128 mobyPos = pMoby->pos.v;
			VU0_ASM("vmove.xyz %0, %1" : "+j"(out) : "j"(v));
			VU0_ASM("vadd.xyz %0, %0, %1" : "+j"(out) : "j"(mobyPos));
			pos.v = out;
		}
		pos.v = mveSetZ(pos.v, pMoveVars->groundZ);
		vspeed = (MB_randRange2(-0.15f, 0.15f) + 0.5f) * (1.0f / 60.0f) * intensity;
		v = mveRadial(angle, vspeed, &sinCos);
		{
			s128 out = vel0.v;
			VU0_ASM("vmove.xyz %0, %1" : "+j"(out) : "j"(v));
			vel0.v = out;
		}
		vel0.v = mveSetZ(vel0.v, MB_randRange(0.0f, pMoveVars->hitGroundSpeed * 0.1f));
		vel0.v = mveSetW(vel0.v, MB_randRange(-0.05f, 0.05f) + 0.1f);
		{
			s128 out = vel0.v;
			s128 k = vecFromBits(floatBits(0.1f));
			VU0_ASM("vmulx.xyz %0, %0, %1x" : "+j"(out) : "j"(k));
			vel1.v = out;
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
			unsigned char curAction = mmsuSeqAction(pMoby);
			if (curAction != action) {
				if (pMoveVars->pAttach)
					curAction = mmsuSeqAction(pMoveVars->pAttach);
				if (curAction != action)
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
		s128 localVel = MB_GetLocalSpaceVector(pMoby, pMoveVars->vel.v, 0);
		float pitch = -(vecXFloat(localVel) / pMoveVars->flySpeed) * pMoveVars->maxFlightAngle;
		s128 forward = MU.GetVectorSphere(1.0f, pMoby->rot.z, pitch);
		s128 up;
		s128 left;
		s128 top;
		VU0_OP("vmr32.xyzw %0, vf0" : "=j"(up));
		VU0_OP("vopmula.xyz ACC, %1, %2\n\tvopmsub.xyz %0, %2, %1" : "=j"(left) : "j"(up), "j"(forward));
		pMoby->rMtx.m_v0.v = forward;
		pMoby->rMtx.m_v1.v = left;
		VU0_OP("vopmula.xyz ACC, %1, %2\n\tvopmsub.xyz %0, %2, %1" : "=j"(top) : "j"(forward), "j"(left));
		pMoby->rMtx.m_v2.v = top;
		NormalizeColumns(&pMoby->rMtx);
	} else {
		s128 sinCos;
		float sinX, cosX, sinY, cosY, sinZ, cosZ;
		pMoby->rot.x = 0.0f;
		pMoby->rot.y = 0.0f;
		sinCos = vecSinCos(vecFromBits(floatBits(pMoby->rot.x)));
		sinX = vecXFloat(sinCos);
		cosX = vecYFloat(sinCos);
		sinCos = vecSinCos(vecFromBits(floatBits(pMoby->rot.y)));
		sinY = vecXFloat(sinCos);
		cosY = vecYFloat(sinCos);
		sinCos = vecSinCos(vecFromBits(floatBits(pMoby->rot.z)));
		sinZ = vecXFloat(sinCos);
		cosZ = vecYFloat(sinCos);
		pMoby->rMtx.m_v2.v = vecRowXyz0(sinY, -cosY * sinX, cosX * cosY);
		pMoby->rMtx.m_v0.v = vecRowXyz0(cosY * cosZ, cosZ * (sinX * sinY) + cosX * sinZ, -(cosX * sinY) * cosZ + sinX * sinZ);
		pMoby->rMtx.m_v1.v = vecRowXyz0(-cosY * sinZ, cosX * cosZ - sinX * sinY * sinZ, cosZ * sinX + cosX * sinY * sinZ);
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
