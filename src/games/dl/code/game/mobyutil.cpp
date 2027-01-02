#include "common.h"
#include "game_section.h"
#include "game_vu0.h"
#include "mathfunc_inline.h"
#include "mobyutil.h"
#include "mathutil.h"
#include "globals.h"
#include "mobyfunc.h"
#include "mobyanim_c.h"
#include "fastfunc.h"
#include "path.h"
#include "group_control.h"
#include "gameglobals.h"
#include "partfunc.h"
#include "guber/LocalHero.h"
#include "guber/GameController.h"
#include "guber/GadgetBox.h"
#include "guber/Vehicle.h"

struct MobyClass;
extern _BotSave BotSave __asm__("BotSave");
extern BotAbility Bot_AbilityDefinitions[] __asm__("D_3D8B60");
extern Bot_Communication Bot_Comm_Instance __asm__("Bot_Comm_Instance");
extern unsigned char CheatsActivated[] __asm__("CheatsActivated");
TargetVars *MB_getTargetVars(MobyInstance *) __asm__("MB_getTargetVars");
void MB_BlowCorn(MobyInstance *, int, vec4, float, float, float, float, unsigned char, float, float, int, bool, int, int, float, int, int, float, MobyInstance *, int) __asm__("MB_BlowCorn");
void MB_BlowFlamingCorn(MobyInstance *, int, vec4, int, int, float, float, float, float, float, unsigned char, float, float, int, bool, MobyInstance *) __asm__("MB_BlowFlamingCorn") GAME_SAVE_GPR128;
void MB_StartColorFlash(moby *, int, int, FlashVars *) __asm__("MB_StartColorFlash");
void SetMobyAmbientLights(moby *, int, int, int) __asm__("SetMobyAmbientLights");
float GetGroundZ(s128, int, float, moby *, float) __asm__("GetGroundZ");
void Bot_ResetGlobalComm() __asm__("Bot_ResetGlobalComm");
BotAbility *Bot_GetAbilityDef(unsigned int) __asm__("Bot_GetAbilityDef");
int Bot_GetCurrentPaintjob(unsigned int) __asm__("Bot_GetCurrentPaintjob");
bool Bot_HasHead(unsigned int) __asm__("Bot_HasHead");
bool Bot_HasPaintjob(unsigned int) __asm__("Bot_HasPaintjob");
void CreateMotionBlur(moby *, MotionBlur &) __asm__("CreateMotionBlur");
int Lerp(int, int, float) __asm__("Lerp");
int MB_GetBogeyType(moby *) __asm__("MB_GetBogeyType");
void MB_initMobyColorFlash(moby *, FlashVars &) __asm__("MB_initMobyColorFlash");
unsigned char Bot_HasAbility(int) __asm__("Bot_HasAbility");
float GetGroundZNoWater(s128) __asm__("GetGroundZNoWater");
void MB_SetAmbientLights(moby *, int) __asm__("MB_SetAmbientLights");
void MB_SetBogeyType(moby *, int) __asm__("MB_SetBogeyType");
void *MB_getReactVars(MobyInstance *) __asm__("MB_getReactVars");
float SubLerp(float, float, float) __asm__("SubLerp");
int Bot_GetCurrentHead(unsigned int) __asm__("Bot_GetCurrentHead");
Bot_Communication *Bot_GetGlobalComm() __asm__("Bot_GetGlobalComm");
float Delt(float &, float, float) __asm__("Delt");
void *MB_GetBogeyVars(moby *) __asm__("MB_GetBogeyVars");
void *MB_GetCommandVars(moby *) __asm__("MB_GetCommandVars");
void *MB_GetFlashVars(moby *) __asm__("MB_GetFlashVars");
void *MB_GetMoveVars_2(moby *) __asm__("MB_GetMoveVars_2");
void *MB_GetNavigationVars(moby *) __asm__("MB_GetNavigationVars");
void *MB_GetSuckVars(MobyInstance *) __asm__("MB_GetSuckVars");
void *MB_getTrackVars(MobyInstance *) __asm__("MB_getTrackVars");
void Bot_GrantAbility(int) __asm__("Bot_GrantAbility");
void Bot_GrantHead(unsigned int, int) __asm__("Bot_GrantHead");
float MB_WrapRot(float) __asm__("MB_WrapRot");

struct CommandData { // 0x20
	/* 0x00 */ int icon;
	/* 0x04 */ unsigned int color;
	/* 0x08 */ unsigned char targetMobyRequired;
	/* 0x09 */ unsigned char isSingleton;
	/* 0x0a */ unsigned char canBeOnDPad;
	/* 0x0c */ int timeLimit;
	/* 0x10 */ int soundId;
	/* 0x14 */ int msgTag;
	/* 0x18 */ short position;
	/* 0x1a */ short priority;
	/* 0x1c */ float maxDist;
};
extern short MB_UpgradeSceneQueue[8] __asm__("MB_UpgradeSceneQueue");
extern COLL_DAM_OUT CollDamage[64] __asm__("CollDamage");
extern CommandData CMD_CommandData[13] __asm__("CMD_CommandData");
int FastTweenColor(int, int, float) __asm__("FastTweenColor");
float FastCos(float) __asm__("FastCos");
char *msg_string(int) __asm__("msg_string");
LocalHero *GB_GetLocalHeroFromSlot(int) __asm__("GB_GetLocalHeroFromSlot");
void SetMobyLights(moby *, int, int, int, int) __asm__("SetMobyLights");
void MB_BobMotion___dupe2(vec4 &, float &, float &, float, float, float) __asm__("MB_BobMotion___dupe2");
float Bias0(float) __asm__("Bias0");
float Bias1(float) __asm__("Bias1");
int TweenColor(int, int, float) __asm__("TweenColor");
float Lerp___dupe2(float, float, float) __asm__("Lerp___dupe2");
int MB_isCrateOClass(int) __asm__("MB_isCrateOClass");
int MB_MP_GadgetDamageIndex(moby *) __asm__("MB_MP_GadgetDamageIndex");
void MB_BobMotion(moby *, float &, float &, float, float, float) __asm__("MB_BobMotion");
void MB_HeroOnlyCollOff() __asm__("MB_HeroOnlyCollOff");
void MB_HeroOnlyCollOn() __asm__("MB_HeroOnlyCollOn");
float MB_CubicInterpolate(float, float, float, float, float) __asm__("MB_CubicInterpolate");
float MB_CosineInterpolateUnit(float) __asm__("MB_CosineInterpolateUnit");
void MB_setState(moby *, int, int) __asm__("MB_setState");
bool MB_QueueUpgradeScene(int) __asm__("MB_QueueUpgradeScene");
bool MB_CheckQueuedUpgradeScene(int) __asm__("MB_CheckQueuedUpgradeScene");
COLL_DAM_OUT *_MB_damage(MobyInstance *, int, int) __asm__("_MB_damage");
void MB_SetDefaultLights(moby *) __asm__("MB_SetDefaultLights");
int MB_isMorph(MobyInstance *) __asm__("MB_isMorph");
char *MB_GetCommandName(unsigned int) __asm__("MB_GetCommandName");
void MB_SetMobyTeamTex(moby *, int) __asm__("MB_SetMobyTeamTex");
void MB_SelectRespawnNode(int, MobyInstance *, void *) __asm__("MB_SelectRespawnNode");
void MB_GhostMe(moby *) __asm__("MB_GhostMe");

extern _HeroSave HeroSave __asm__("HeroSave");
extern LocalHero *g_Hero[10] __asm__("g_Hero");
extern GameData g_GameControllerData __asm__("g_GameControllerData");
bool IsGameInChallengeMode() __asm__("IsGameInChallengeMode");
void LoadBotTextures(int) __asm__("LoadBotTextures");
void MB_HandleBoltMultiplier() __asm__("MB_HandleBoltMultiplier");
float MB_CosineInterpolate(float, float, float) __asm__("MB_CosineInterpolate");
void GainDampLimit(float &, float, float, float, float) __asm__("GainDampLimit");
unsigned int Float_To_RGBA(float, float, float, float) __asm__("Float_To_RGBA");
void ReorderRGB(int &, int &, int &, int) __asm__("ReorderRGB");
void Bot_GrantPaintjob(unsigned int, int) __asm__("Bot_GrantPaintjob");
bool MB_ValidateRespawnNode(int, MobyInstance *, void *) __asm__("MB_ValidateRespawnNode");
int MB_NumValidRespawnNodes(int) __asm__("MB_NumValidRespawnNodes");

static inline void agClamp(float &f, float lim) { float n = -lim; f = f <? lim; f = f >? n; }

extern MobyInstance *MobyInstances __asm__("MobyInstances");
void MobyTransitionSequence(MobyInstance *, MobySeq *, int, float, int) __asm__("MobyTransitionSequence");
float SubRots(float, float, int) __asm__("SubRots");
float FastAddRots(float, float) __asm__("FastAddRots");
void DeleteMoby(MobyInstance *) __asm__("DeleteMoby");
void MB_snapAnim(MobyInstance *, int, float) __asm__("MB_snapAnim");
float SlideDelt(float &, float, float, float) __asm__("SlideDelt");
float DeltAng(float &, float, float, int) __asm__("DeltAng");
int ReorderRGB___dupe2(int, int) __asm__("ReorderRGB___dupe2");
void MB_EndColorFlash(moby *, FlashVars *) __asm__("MB_EndColorFlash");
void MB_AddMobyToDynamicGroup(MobyInstance *, short *, short) __asm__("MB_AddMobyToDynamicGroup");
void MB_DeleteMobyFromDynamicGroup(MobyInstance *, short *) __asm__("MB_DeleteMobyFromDynamicGroup");
void DeleteMotionBlur(MotionBlur &) __asm__("DeleteMotionBlur");
struct XPBundle {
	/* 0x00 */ moby *pMoby;
	/* 0x04 */ float gadgetXp[20];
};
extern XPBundle MB_xpBundle[3] __asm__("MB_xpBundle");
extern MobyInstance *MobyInstanceEnd __asm__("MobyInstanceEnd");
extern int g_gameType __asm__("g_gameType");
extern LocalHero *MyHero __asm__("MyHero");
extern moby *_CMD_CommandCache[0x100] __asm__("_CMD_CommandCache");
unsigned char _CMD_CommandCacheInited __asm__("_CMD_CommandCacheInited") GAME_GP_DATA = 0;
int _CMD_CommandCacheSize __asm__("_CMD_CommandCacheSize") GAME_GP_DATA = 0;
void FastMemSet(void *, int, int) __asm__("FastMemSet");
int NumModActive(void *, int, int) __asm__("NumModActive");
bool AddGadgetXP(void *, int, int) __asm__("AddGadgetXP");
float MB_randRange(float, float) __asm__("MB_randRange");
int MB_rand(int) __asm__("MB_rand");
int MB_randRangeInt(int, int) __asm__("MB_randRangeInt");
struct ExplodeColors {
	/* 0x00 */ int c[6];
};
extern ExplodeColors g_explodeBeginColors __asm__("D_3D0DC0");
extern ExplodeColors g_explodeEndColors __asm__("D_3D0DD8");
PartInstance *SpawnPart_011(vec4 &pos, vec4 &vel, int beginRGBA, int endRGBA, float maxScale, int numFrames, int totalTime, float randomVelSpeed, int generationCount, int state) __asm__("SpawnPart_011");
moby *Spawn_Moby112(MobyInstance *, vec4 &, vec4 &, float, int, char, char, char, char) __asm__("Spawn_Moby112");
moby *SpawnMoby_639(M639_paramInit *, vec4 &, MobyInstance *, vec4 *) __asm__("SpawnMoby_639");
static inline int agIAbs(int x) { return x < 0 ? -x : x; }
int SlideDelt___dupe2(int &, int, float, int) __asm__("SlideDelt___dupe2");
bool MB_AddHoloshieldGadgetXP() __asm__("MB_AddHoloshieldGadgetXP");
int MB_isCrate(MobyInstance *) __asm__("MB_isCrate");
void MB_UnlockBogey(moby *) __asm__("MB_UnlockBogey");
void MB_InitializeCommandCache() __asm__("MB_InitializeCommandCache");
int MB_GetXPBundle(moby *) __asm__("MB_GetXPBundle");
float AccelDelt(float &, float, float &, float, float, float) __asm__("AccelDelt");
float FastSubRots(float, float) __asm__("FastSubRots");
float FastSin(float) __asm__("FastSin");
float MobyMayaFrame(MobyInstance *) __asm__("MobyMayaFrame");
int MB_MayaFrameTrigger(moby *, float) __asm__("MB_MayaFrameTrigger");
void MB_SwingMotion(moby *, float &, float &, float, float, float) __asm__("MB_SwingMotion");
unsigned char Bot_HasCommandAbility(unsigned int) __asm__("Bot_HasCommandAbility");
struct SoundTrigger {
	/* 0x0 */ unsigned short sound;
	/* 0x2 */ unsigned short frame;
};
extern int worldUpdateTime __asm__("worldUpdateTime");
bool IsWeaponTemp(LocalHero *, int) __asm__("IsWeaponTemp");
int sound_MobyPlay(int, int, moby *) __asm__("sound_MobyPlay");
void MB_AllocateXPBundle(XPBundle *, int) __asm__("MB_AllocateXPBundle");
void MB_PlaySoundsInSeq(moby *, int, unsigned short) __asm__("MB_PlaySoundsInSeq");
void MB_transAnim___dupe2(moby *, int, float, int, int) __asm__("MB_transAnim___dupe2");
int PointInsideComplexPoly(vec4f &, vec4f *, int) __asm__("PointInsideComplexPoly");
int MB_Level99ColorTimeBased(int) __asm__("MB_Level99ColorTimeBased");

static inline int GetXPBundle(moby *pMoby)
{
	int empty = -1;
	int i;
	for (i = 0; i < 3; i++) {
		if (MB_xpBundle[i].pMoby == 0) empty = i;
		if (MB_xpBundle[i].pMoby == pMoby) return i;
	}
	if (empty >= 0) {
		FastMemSet(&MB_xpBundle[empty], 0, 0x54);
		MB_xpBundle[empty].pMoby = pMoby;
		return empty;
	}
	return -1;
}
int MB_BundleDamage(moby *pMoby, unsigned int gadgetId, float damage, int index) __asm__("MB_BundleDamage");
void MB_transAnim(MobyInstance *pMoby, int seq, float frm, int steps) __asm__("MB_transAnim");
extern unsigned char MobyClassLookup[] __asm__("MobyClassLookup");
extern MobyClass *MobyClasses[] __asm__("MobyClassPtrs");
void PostUpdateMoby(moby *) __asm__("PostUpdateMoby");
int MB_SetOClass(moby *pMoby, int oClass) __asm__("MB_SetOClass");
int SolveQuad(float a, float b, float c, float &r1, float &r2) __asm__("SolveQuad");
float AccelDeltAng(float &val, float target, float &speed, float gain, float damp, float limit, int turnDir) __asm__("AccelDeltAng");
void GetMobyAmbientLights(moby *, int *, int *, int *) __asm__("GetMobyAmbientLights");
extern float NtscPalSpeedAdjuster __asm__("NtscPalSpeedAdjuster");
extern float NtscPalAccelAdjuster __asm__("NtscPalAccelAdjuster");
extern float NtscPalFrameAdjuster __asm__("NtscPalFrameAdjuster");
extern float NtscPalSpeedPerSecAdjuster __asm__("NtscPalSpeedPerSecAdjuster");
extern float NtscPalAccelPerSecAdjuster __asm__("NtscPalAccelPerSecAdjuster");
extern float NtscPalAccelXlPerSecAdjuster __asm__("NtscPalAccelXlPerSecAdjuster");
extern int NtscPalTimerTicksPerFrame __asm__("NtscPalTimerTicksPerFrame");
extern float NtscPalFrameTimeInSecondsFloat __asm__("NtscPalFrameTimeInSecondsFloat");
void SetNtscPalTiming(int mode) __asm__("SetNtscPalTiming");

void MatAdjoint(mtx3 &dm, mtx3 &u) __asm__("MatAdjoint");
int MB_IsDead(moby *) __asm__("MB_IsDead");
int GadgetIsModSupported(int, int) __asm__("GadgetIsModSupported___dupe2");
int GetActivePostFXMod(void *, int) __asm__("GetActivePostFXMod");
static inline moby *RootParent(moby *p)
{
	if (p->pParent) return RootParent(p->pParent);
	return p;
}
int MB_GadgetDamageIndex(moby *pMoby, int hero_index) __asm__("MB_GadgetDamageIndex");
extern int g_gameRules __asm__("g_gameRules");
MobyInstance *CreateMoby(int, int) __asm__("CreateMoby");
void SwitchMobyToCoOpArmor(MobyInstance *) __asm__("SwitchMobyToCoOpArmor");
void AddMotionBlurElem(MotionBlur &blur, int alpha, int stepsBehindTarget, float gapReductionFactor) __asm__("AddMotionBlurElem");
/* the Hero vtable slot GUI prompts call; dltypes records no vtable layout */
struct HeroVtbl {
	/* 0x00 */ void *slots[19];
	/* 0x4c */ int (*getPrompt)(Hero *);
};
extern tTriMode tri_mode[10] __asm__("tri_mode");
Hero *GB_GetHeroFromPlayerIndex(int) __asm__("GB_GetHeroFromPlayerIndex");
void GUI_PrintPrompt(int, char *) __asm__("GUI_PrintPrompt");
int MB_SetTmode(int iPlayer, int mode, int msg) __asm__("MB_SetTmode");

/* retail addresses MB_UpgradeSceneQueue gp-relative, so it is reached through a small-data view */
struct UQ { };
extern UQ MB_UQ __asm__("MB_UpgradeSceneQueue");

float MB_getJumpPeak(vec4 pos, vec4 vel, float gravity, int *ticks) __asm__("MB_getJumpPeak");
struct COLL_DAM_IN {
	/* 0x00 */ vec4 momentum;
	/* 0x10 */ MobyInstance *pMoby;
	/* 0x14 */ int damageFlags;
	/* 0x18 */ unsigned char damageClass;
	/* 0x19 */ unsigned char damageStrength;
	/* 0x1a */ unsigned short damageIndex;
	/* 0x1c */ float damageHp;
	/* 0x20 */ int flags;
	/* 0x24 */ float damageHeroHp;
	/* 0x28 */ int shotUID;
	/* 0x2c */ int pad[1];
};
void SetCollDamIn(COLL_DAM_IN &cdi, MobyInstance *pDamager, int damageFlags, float damageHp, vec4 momentum) __asm__("SetCollDamIn");
void CollDamageMobyDirect(MobyInstance *pMoby, COLL_DAM_IN &damIn) __asm__("CollDamageMobyDirect");
extern COLLOUTPUT CollOutput __asm__("CollOutput");
extern Path *Paths[] __asm__("Paths");
int MB_IsPntInPath(vec4 pnt, int path, int error) __asm__("MB_IsPntInPath");
extern AreaList *GameplayAreaList __asm__("GameplayAreaList");
int FastPointInSphere(vec4 pnt, const BSphere &sphere) __asm__("FastPointInSphere");
int MB_IsPntInCuboid(vec4 &pnt, int cuboid, vec4 *relative) __asm__("MB_IsPntInCuboid");
int MB_IsPntInSphere(vec4 pnt, int sphere, vec4 *relative) __asm__("MB_IsPntInSphere");
int MB_IsPntInCylinder(vec4 pnt, int cylinder, vec4 *relative) __asm__("MB_IsPntInCylinder");
int MB_IsPntInArea(vec4 pnt, int area) __asm__("MB_IsPntInArea");
extern MathUtilities MU __asm__("D_222010");
s128 MB_SlerpVectors(vec4 vFrom, vec4 vTo, float fInterp, bool bNormalized) __asm__("MB_SlerpVectors");
void MB_SpawnInit(moby *pMoby, moby *pParent) __asm__("MB_SpawnInit");

s128 MB_GetWorldSpaceVector(moby *pMoby) __asm__("MB_GetWorldSpaceVector");
void MB_AlignWithNormal(mtx3 &, s128, mtx3 *) __asm__("MB_AlignWithNormal");
void MB_AlignWithGravity(mtx3 &, s128, mtx3 *) __asm__("MB_AlignWithGravity");

static inline moby *RootParentL7(moby *p)
{
	if (p->pParent) return p->pParent;
	return p;
}
static inline moby *RootParentL6(moby *p)
{
	if (p->pParent) return RootParentL7(p->pParent);
	return p;
}
static inline moby *RootParentL5(moby *p)
{
	if (p->pParent) return RootParentL6(p->pParent);
	return p;
}
static inline moby *RootParentL4(moby *p)
{
	if (p->pParent) return RootParentL5(p->pParent);
	return p;
}
static inline moby *RootParentL3(moby *p)
{
	if (p->pParent) return RootParentL4(p->pParent);
	return p;
}
static inline moby *RootParentL2(moby *p)
{
	if (p->pParent) return RootParentL3(p->pParent);
	return p;
}
static inline moby *RootParentL1(moby *p)
{
	if (p->pParent) return RootParentL2(p->pParent);
	return p;
}
static inline moby *RootParentL0(moby *p)
{
	if (p->pParent) return RootParentL1(p->pParent);
	return p;
}

s128 Lerp___dupe3(s128 v0, s128 v1, float alpha) __asm__("Lerp___dupe3");
s128 MB_GetLocalSpaceVector(moby *pMoby, vec4 vector, mtx4 *pInvMtx) __asm__("MB_GetLocalSpaceVector");
float MB_relativeXYComponent(moby *pMoby, vec4 vector, mtx4 *pInvMtx) __asm__("MB_relativeXYComponent");
float MB_computeLobVelocity(vec4 start, vec4 target, float xySpeed, float gravity, float *pNumSteps) __asm__("MB_computeLobVelocity");

extern int SphericalWorld;
extern int SphericalCageMatch;
s128 MB_FindGravity(vec4 referencePos, int up) __asm__("MB_FindGravity");
s128 MB_AddGravity(vec4 referencePos, vec4 input, float magnitude) __asm__("MB_AddGravity");

s128 MB_FindGravity_CageMatch(vec4 referencePos, int up) __asm__("MB_FindGravity_CageMatch");

extern tNW_Info g_nwInfo __asm__("g_nwInfo");
extern GAMECAMERA GameCamera[4] __asm__("GameCamera");
int FastBsphereCheck(vec4 &bSphere, float draw_dist) __asm__("FastBsphereCheck");
int FastBsphereCheck(vec4 &bSphere, mtx4 &bsMtx, float draw_dist, float &ret_dist) __asm__("FastBsphereCheck___dupe2");

extern IssuedCommand CMD_IssuedCommandBuffer[8] __asm__("D_3D86A0");
extern int worldUpdateTimeLa[1] __asm__("worldUpdateTime");
int sound_Play(SoundDef *, unsigned int, moby *, float *, int) __asm__("sound_Play");
extern moby *MobyTargetableList[512] __asm__("MobyTargetableList");
int *MobyGetInterface(int, int, int) __asm__("MobyGetInterface___dupe2");
float MB_ComputeTargetScore(vec4 &firePos, moby *pMoby, float aimingAngZ, float range, float maxAngDiffThresh, float maxElvDiffThresh, int &outOfRange) __asm__("MB_ComputeTargetScore");
moby *MB_getTarget(vec4 firePos, float aimingAngZ, float range, float maxAngDiffThresh, float maxElvDiffThresh, int rc3AgentTargetMode) __asm__("MB_getTarget");
void MB_IssueCommand(vec4 target, int commandType, int playerNum) __asm__("MB_IssueCommand");
void MB_IssueCommand___dupe2(moby *pTarget, int playerNum) __asm__("MB_IssueCommand___dupe2");

s128 MB_scaleRelativeXY(moby *pMoby, vec4 vector, float scale, mtx4 *pInvMtx) __asm__("MB_scaleRelativeXY");

GAME_SECTION(MB_QueueUpgradeScene) bool MB_QueueUpgradeScene(int rootID)
{
	int i;
	short *q = (short *)&MB_UQ;
	for (i = 0; i < 8; i++) {
		if (q[i] == 0) {
			q[i] = rootID;
			return true;
		}
		if (q[i] == rootID) return false;
	}
	return false;
}

GAME_SECTION(MB_CheckQueuedUpgradeScene) bool MB_CheckQueuedUpgradeScene(int rootID)
{
	int i;
	short *q = (short *)&MB_UQ;
	for (i = 0; i < 8; i++) {
		if (q[i] == rootID) {
			q[i] = 0;
			return true;
		}
	}
	return false;
}

GAME_SECTION(MB_AddHoloshieldGadgetXP) bool MB_AddHoloshieldGadgetXP()
{
	float xp = 1.0f;
	LocalHero *pHero = GB_GetLocalHeroFromSlot(0);
	if (pHero) xp = NumModActive(pHero->pGadgetBox, 8, 6) * 0.5f + xp;
	xp = xp + MB_randRange(0.0f, 1.0f);
	return AddGadgetXP(MyHero->pGadgetBox, 8, (int)xp);
}

extern int Level __asm__("Level");
extern int mf_activeMissionIndex __asm__("mf_activeMissionIndex");
int MF_AllocateXPReward(moby *) __asm__("MF_AllocateXPReward");
int MF_AllocateBoltReward(moby *) __asm__("MF_AllocateBoltReward");
void UpgradeGadget(GadgetBox *, s32, moby *, char *, s32, bool) __asm__("UpgradeGadget");
bool Help_QueueMessageOnce(short, short, int) __asm__("Help_QueueMessageOnce");
moby *M6298_SpawnMobyWithoutParent(vec4 pos, int numTracers, int bigHealth) __asm__("M6298_SpawnMobyWithoutParent");
int TN_CalculateAmmoFromEnemies(int killedHp) __asm__("TN_CalculateAmmoFromEnemies");
void ST_RegisterEnemyKill(int) __asm__("ST_RegisterEnemyKill");
int MB_SpawnBolts(moby *pMoby, int bolts, int mobyCountMax) __asm__("MB_SpawnBolts");
extern int *gNumLocalHeroes __asm__("gNumLocalHeroes");
extern float xpMultiplierPerLevel[20] __asm__("D_3DAFE0");
extern float boltMultiplierPerLevel[20] __asm__("boltMultiplierPerLevel");
void MB_standardDeath(MobyInstance *pMoby) __asm__("MB_standardDeath");

GAME_SECTION(MB_standardDeath) void MB_standardDeath(MobyInstance *pMoby)
{
	TargetVars *pTargetVars;
	int noMultiplier;
	int xp;
	int boltCnt;
	int bolts;
	float limitBreak;

	if (g_gameType == 1) {
		return;
	}
	MB_EndColorFlash(pMoby, 0);
	pTargetVars = MB_getTargetVars(pMoby);
	if (MB_GetBogeyType(pMoby) & 7) {
		return;
	}
	noMultiplier = 0;
	if (Level == 1 || Level == 21) {
		if (mf_activeMissionIndex != 8 && mf_activeMissionIndex != 10 && mf_activeMissionIndex != 11 && mf_activeMissionIndex != 37) {
			noMultiplier = 1;
		}
	}
	xp = MF_AllocateXPReward(pMoby);
	if (IsGameInChallengeMode() && !noMultiplier) {
		xp = (int)(xp * xpMultiplierPerLevel[(Level - 1) % 20]);
	}
	if (pTargetVars != 0) {
		int gadgetId = pTargetVars->weaponThatHurtMeLast;
		LocalHero *pHero = GB_GetLocalHeroFromSlot(0);

		if (pHero != 0) {
			int slot;

			if (gadgetId == 200 || gadgetId == -1) {
				slot = pHero->gadgets[0].id;
			} else {
				slot = gadgetId;
			}
			xp += (int)(NumModActive(pHero->pGadgetBox, slot, 6) * 0.5f * xp);
		}
	}
	HeroSave.xp += xp;
	if (IsGameInChallengeMode()) {
		limitBreak = xp * 1.5f;
	} else {
		limitBreak = xp * 0.25f;
	}
	if (g_Hero[0]->limitBreakFull == 0) {
		HeroSave.limitBreak += limitBreak;
	}
	if (pTargetVars != 0) {
		if (pTargetVars->bundleDamage != 0) {
			int bundle = MB_GetXPBundle(pMoby);

			if (bundle != -1) {
				MB_AllocateXPBundle(&MB_xpBundle[bundle], xp);
			}
		} else if (g_gameType == 0 && g_gameRules == 0) {
			int gadgetId = MyHero->gadgets[0].id;
			moby *pGadgetMoby = MyHero->gadgets[0].pMoby;
			int weapon = pTargetVars->weaponThatHurtMeLast;
			GadgetDef *pDef;
			int i;

			if ((unsigned int)(weapon - 2) < 18) {
				gadgetId = weapon;
			}
			pDef = &GadgetBox::GetGadgetDef(gadgetId, 0);
			if (pDef != 0 && pDef->isWeapon == 0) {
				gadgetId = MyHero->preemptedGadgets[0];
			}
			for (i = 0; i < 4; i++) {
				if (HeroSave.tempWeapons[i] == gadgetId) {
					xp = 0;
				}
			}
			pDef = &GadgetBox::GetGadgetDef(gadgetId, 0);
			if ((unsigned int)(gadgetId - 2) < 18 && pDef->isWeapon != 0 && MyHero->pVehicle == 0 &&
				!(weapon == 0xff && g_Hero[0]->pVehicle != 0 && g_Hero[0]->pVehicle->pMoby != 0 && g_Hero[0]->pVehicle->pMoby->oClass == 0x263e)) {
				int upgraded = 0;
				int show;
				int later;
				int none;

				if (gadgetId != 8) {
					if (!IsWeaponTemp(MyHero, gadgetId)) {
						upgraded = AddGadgetXP(MyHero->pGadgetBox, gadgetId, xp);
					}
				} else {
					upgraded = MB_AddHoloshieldGadgetXP();
				}
				none = weapon == 0xff;
				show = upgraded;
				later = 0;
				if (weapon == 200 || none || MyHero->pVehicle != 0) {
					later = 1;
					if (show) {
						MB_QueueUpgradeScene(gadgetId);
					}
				} else {
					int queued = MB_CheckQueuedUpgradeScene(gadgetId);

					show = (show != 0) | (queued != 0);
				}
				if (show && !later) {
					UpgradeGadget(MyHero->pGadgetBox, gadgetId, pGadgetMoby, (char *)&MyHero->noWeaponSwitching, 0, MyHero->pVehicle == 0);
				}
			}
		} else {
			int weapon = pTargetVars->weaponThatHurtMeLast;
			int first = 0;
			int none = weapon == 0xff;
			int i;

			if (g_gameType == 0 && g_gameRules == 1) {
				int j;

				for (j = 0; j < gNumLocalHeroes[0]; j++) {
					int gadgetId = GB_GetLocalHeroFromSlot(j)->gadgets[0].id;
					GadgetDef *pDef = &GadgetBox::GetGadgetDef(gadgetId, 0);

					if (weapon == gadgetId && pDef != 0 && pDef->isWeapon != 0 && weapon >= 2 && weapon < 20) {
						first = j;
						break;
					}
				}
			}
			for (i = first; !none && i < gNumLocalHeroes[0]; i++) {
				LocalHero *pHero = GB_GetLocalHeroFromSlot(i);
				int gadgetId = pHero->gadgets[0].id;
				moby *pGadgetMoby = pHero->gadgets[0].pMoby;
				GadgetDef *pDef;
				int holoshield = 8;

				if ((unsigned int)(weapon - 2) < 18) {
					gadgetId = weapon;
				}
				pDef = &GadgetBox::GetGadgetDef(gadgetId, 0);
				if (pDef != 0 && pDef->isWeapon == 0) {
					gadgetId = pHero->preemptedGadgets[0];
				}
				pDef = &GadgetBox::GetGadgetDef(gadgetId, 0);
				if ((unsigned int)(gadgetId - 2) < 18 && pDef != 0 && pDef->isWeapon != 0 && !IsWeaponTemp(MyHero, gadgetId)) {
					if (gadgetId == holoshield && MB_AddHoloshieldGadgetXP()) {
						UpgradeGadget(pHero->pGadgetBox, 8, pGadgetMoby, (char *)&pHero->noWeaponSwitching, pHero->mpIndex, 1);
					} else if (AddGadgetXP(pHero->pGadgetBox, gadgetId, xp)) {
						UpgradeGadget(pHero->pGadgetBox, gadgetId, pGadgetMoby, (char *)&pHero->noWeaponSwitching, pHero->mpIndex, 1);
					}
				}
			}
		}
	}
	boltCnt = 4;
	switch (pMoby->oClass) {
	case 0x99c:
	case 0x2051:
	case 0x23ff:
	case 0x253b:
	case 0x2695:
	case 0x26e0:
		boltCnt = 3;
		break;
	case 0x246d:
	case 0x24d3:
	case 0x2570:
		boltCnt = 8;
		break;
	case 0x20a1:
	case 0x24f9:
	case 0x26e1:
		boltCnt = 9;
		break;
	case 0x20b5:
	case 0x20be:
	case 0x24ba:
	case 0x2510:
		boltCnt = 12;
		break;
	case 0x205c:
	case 0x20c4:
	case 0x20ec:
		boltCnt = 10;
		break;
	}
	bolts = MF_AllocateBoltReward(pMoby);
	if (!noMultiplier && IsGameInChallengeMode()) {
		bolts = (int)(bolts * boltMultiplierPerLevel[(Level - 1) % 20]);
		Help_QueueMessageOnce(0x297b, 0x2f2, 2);
	}
	if (g_gameType != 1 && pTargetVars != 0) {
		int weapon = pTargetVars->weaponThatHurtMeLast;
		LocalHero *pHero = GB_GetLocalHeroFromSlot(0);
		int luck;

		bolts = (int)(bolts * ((HeroSave.boltMultLevel + 1) + NumModActive(pHero->pGadgetBox, weapon, 7) * 0.5f));
		luck = NumModActive(pHero->pGadgetBox, weapon, 8);
		if (MB_randRange(0.0f, 1.0f) < luck * 0.1f) {
			M6298_SpawnMobyWithoutParent(pMoby->pos, 3, 0);
		}
	} else {
		bolts = HeroSave.boltMultLevel * bolts + bolts;
	}
	HeroSave.boltDeficit = MB_SpawnBolts(pMoby, bolts + HeroSave.boltDeficit, boltCnt);
	if (pTargetVars != 0) {
		int *pInterface = MobyGetInterface(0x2102, 0x11, 0xc);

		if (!(pInterface != 0 && pInterface[2] != 0 && ((int (*)())pInterface[2])())) {
			int ammo = TN_CalculateAmmoFromEnemies(pTargetVars->maxHitPoints);
			int i;
			int *pAmmoInterface = MobyGetInterface(0xae0, 0, 4);

			if (pAmmoInterface != 0 && pAmmoInterface[0] != 0) {
				for (i = 0; i < ammo; i++) {
					((void (*)(vec4 *, int, int))pAmmoInterface[0])(&pMoby->pos, -1, -1);
				}
			}
		}
	}
	if (pMoby->oClass == 0x20ec) {
		/* the class 0x20ec pvars hold the index of the moby whose pvars say which kill to count */
		MobyInstance *pOther = MobyInstances + *(int *)((char *)pMoby->pVar + 0x1c0);

		if (*((unsigned char *)pOther->pVar + 0x224) != 0) {
			ST_RegisterEnemyKill(0x2722);
		} else {
			ST_RegisterEnemyKill(0x2039);
		}
	} else if (pMoby->oClass != 0x213a && pMoby->oClass != 0x213b) {
		ST_RegisterEnemyKill(pMoby->oClass);
	}
	MB_HandleBoltMultiplier();
}

GAME_SECTION(MB_BundleDamage) int MB_BundleDamage(moby *pMoby, unsigned int gadgetId, float damage, int index)
{
	int bundleIndex;
	if (gadgetId >= 20) {
		return index;
	}
	bundleIndex = -1;
	if (index != -1 && MB_xpBundle[index].pMoby == pMoby) {
		bundleIndex = index;
	} else {
		bundleIndex = GetXPBundle(pMoby);
		if (bundleIndex == -1) {
			return -1;
		}
	}
	MB_xpBundle[bundleIndex].gadgetXp[gadgetId] += damage;
	return bundleIndex;
}

GAME_SECTION(MB_AllocateXPBundle) void MB_AllocateXPBundle(XPBundle *pBundle, int xp)
{
	float totalDamage = 0.0f;
	float invTotalDamage;
	LocalHero *pHero;
	int i;
	{
		int j;
		for (j = 0; j < 20; j++) totalDamage += pBundle->gadgetXp[j];
	}
	invTotalDamage = 1.0f / totalDamage;
	pHero = GB_GetLocalHeroFromSlot(0);
	for (i = 0; i < 20; i++) {
		int xpShare = (int)((float)xp * pBundle->gadgetXp[i] * invTotalDamage);
		if (!IsWeaponTemp(pHero, i)) AddGadgetXP(pHero->pGadgetBox, i, xpShare);
	}
}

struct BoltInfo { // 0x8
	/* 0x0 */ int value;
	/* 0x4 */ short oClass;
};
extern BoltInfo SpawnBoltInfo[10] __asm__("SpawnBoltInfo");
moby *M9450_SpawnMoby(int value, int oClass, vec4 pos) __asm__("M9450_SpawnMoby");
int MB_SpawnBolts(moby *pMoby, int bolts, int mobyCountMax) __asm__("MB_SpawnBolts");
/* MB_SpawnBolts is built from mobyutilSpawnBolts.c. */

GAME_SECTION(MB_HandleBoltMultiplier) void MB_HandleBoltMultiplier()
{
	if (IsGameInChallengeMode() && HeroSave.boltMultLevel + 1 < 20) {
		HeroSave.boltMultSubLevel++;
		if (HeroSave.boltMultSubLevel >= (HeroSave.boltMultLevel + 1) >> 1) {
			HeroSave.boltMultLevel++;
			HeroSave.boltMultSubLevel = 0;
		}
	}
}

GAME_SECTION(MB_snapAnim) void MB_snapAnim(MobyInstance *pMoby, int seq, float frm)
{
	MobySeq *pSeq = pMoby->pClass->seqs[seq];
	if (frm >= (float)pSeq->frameCnt) frm = pSeq->frameCnt - 1;
	MobyTransitionSequence(pMoby, pSeq, seq, frm, 0);
	pMoby->animFlags &= ~2;
}

GAME_SECTION(MB_transAnim) void MB_transAnim(MobyInstance *pMoby, int seq, float frm, int steps)
{
	int cnt = pMoby->pClass->seqs[seq]->frameCnt;
	if ((float)cnt <= frm) frm = cnt - 1;
	if (frm > 0.0f && frm <= 11.0f) MB_PlaySoundsInSeq(pMoby, seq, (int)frm);
	if (steps <= 0) {
		MB_snapAnim(pMoby, seq, frm);
	} else {
		MobyTransitionSequence(pMoby, pMoby->pClass->seqs[seq], seq, frm, steps);
		pMoby->animFlags &= ~2;
	}
}

GAME_SECTION(MB_transAnim___dupe2) void MB_transAnim___dupe2(moby *pMoby, int seq, float frm, int steps, int flags)
{
	if (frm > 0.0f && frm <= 10.0f && !(flags & 8)) MB_PlaySoundsInSeq(pMoby, seq, (int)frm - 1);
	if (steps <= 0) {
		MB_snapAnim(pMoby, seq, frm);
		return;
	}
	MobyTransitionSequence(pMoby, pMoby->pClass->seqs[seq], seq, frm, steps);
	pMoby->animFlags &= ~2;
	if (flags & 0x10) pMoby->modeBits2 |= 4;
	else pMoby->modeBits2 &= ~4;
}

JUNK_ASM(func_00473A80,
	"\taddiu $29, $29, 0x60\n"
	"\tnop\n");

GAME_SECTION(MB_setState) void MB_setState(moby *pMoby, int state, int stateType)
{
	pMoby->prevState = pMoby->state;
	pMoby->state = state;
	pMoby->stateTimer = 0;
	pMoby->triggers &= ~1;
	if (stateType != -1) {
		pMoby->stateType = stateType;
		pMoby->triggers &= ~2;
	}
}

JUNK_ASM(func_00473AD0,
	"\tsb $2, 0xbe($4)\n"
	"\tnop\n"
	"\tsb $2, 0xbe($4)\n"
	"\tnop\n");

GAME_SECTION(Bias0) float Bias0(float in)
{
	return in * in;
}

GAME_SECTION(Bias1) float Bias1(float in)
{
	return 1.0f - (1.0f - in) * (1.0f - in);
}

JUNK_ASM(func_00473B08,
	"\tmul.s $f0, $f0, $f13\n"
	"\tnop\n");

GAME_SECTION(MB_CubicInterpolate) float MB_CubicInterpolate(float v0, float v1, float v2, float v3, float x)
{
	float P = (v3 - v2) - (v0 - v1);
	float Q = (v0 - v1) - P;
	float R = v2 - v0;
	return P * (x * x * x) + Q * (x * x) + R * x + v1;
}

s128 MB_CubicInterpVec(s128 p1, s128 p2, s128 c1, s128 c2, float alpha) __asm__("MB_CubicInterpVec");
/* MB_CubicInterpVec is built from mobyutilCubicInterpVec.c. */

GAME_SECTION(MB_CosineInterpolate) float MB_CosineInterpolate(float a, float b, float x)
{
	if (x == 0.0f) return a;
	if (x == 1.0f) return b;
	return a + (b - a) * MB_CosineInterpolateUnit(x);
}

GAME_SECTION(MB_CosineInterpolateUnit) float MB_CosineInterpolateUnit(float x)
{
	return (1.0f - FastCos(x * 3.1415927f)) * 0.5f;
}

JUNK_ASM(func_00473CB8,
	"\taddiu $29, $29, 0x30\n"
	"\tnop\n"
	"\tqmfc2.ni $2, $vf1\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x30\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x40\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x20\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x20\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x30\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x80\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x120\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x100\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x110\n"
	"\tnop\n"
	"\taddiu $29, $29, 0xb0\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x20\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x80\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x70\n"
	"\tnop\n"
	"\taddiu $29, $29, 0xb0\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x40\n"
	"\tnop\n"
	"\tnop\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x30\n"
	"\tnop\n"
	"\tnop\n"
	"\tnop\n"
	"\taddiu $2, $0, -0x1\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x30\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x20\n"
	"\tnop\n");

GAME_SECTION(MB_getJumpPeak) float MB_getJumpPeak(vec4 pos, vec4 vel, float gravity, int *ticks)
{
	float velZ;
	float posZ;
	float peak;
	float t;
	int peak_time;
	MMI_ASM("pextuw %0, $0, %1" : "=r"(velZ) : "r"(vel.v));
	t = velZ / gravity;
	MMI_ASM("pextuw %0, $0, %1" : "=r"(posZ) : "r"(pos.v));
	peak_time = (int)t;
	peak = posZ + velZ * (float)peak_time - (float)((peak_time * peak_time + peak_time) >> 1) * gravity;
	if (ticks) *ticks = peak_time;
	return peak;
}

GAME_SECTION(MB_SetOClass) int MB_SetOClass(moby *pMoby, int oClass)
{
	if (pMoby->oClass == oClass) return 0;
	pMoby->oClass = oClass;
	pMoby->mClass = MobyClassLookup[(short)oClass];
	pMoby->pClass = MobyClasses[(unsigned char)pMoby->mClass];
	MB_snapAnim(pMoby, 0, 0.0f);
	MobyClass *pClass = pMoby->pClass;
	pMoby->lod_trans = pClass->lod_trans;
	pMoby->lod_trans2 = 0xff;
	pMoby->scale = pClass->gScale;
	if (pMoby->collData) pMoby->collData = (int *)pClass->collision;
	pMoby->lSeq = 0xff;
	if (pMoby->pClass) {
		if (pMoby->pClass->glow_rgba) {
			pMoby->modeBits |= 0x10;
			pMoby->glow_rgba = pMoby->pClass->glow_rgba;
		}
		if (!pMoby->pClass->shadow) {
			pMoby->modeBits &= ~0x400;
		} else {
			pMoby->shadow = 0x18;
			pMoby->shadow_plane = 0.0f;
			pMoby->modeBits |= 0x400;
			pMoby->shadow_range = 0.0f;
			pMoby->shadow_index = 0;
		}
		if (pMoby->pClass->metal_cnt) pMoby->metal = 0x18;
	}
	PostUpdateMoby(pMoby);
	return 1;
}

JUNK_ASM(func_00473F20,
	"\tsqc2 $vf1, 0x0($4)\n"
	"\tnop\n");

GAME_SECTION(SolveQuad) int SolveQuad(float a, float b, float c, float &r1, float &r2)
{
	float b2m4ac = b * b - a * 4.0f * c;
	if (b2m4ac == 0.0f) {
		r1 = -b / (a + a);
		return 1;
	}
	float f = fastSqrt(__builtin_fabsf(b2m4ac));
	r1 = (-b + f) / (a + a);
	r2 = (-b - f) / (a + a);
	if (r1 < r2) {
		float res = r2;
		r2 = r1;
		r1 = res;
	}
	int n = 0;
	if (b2m4ac > 0.0f) n = 2;
	return n;
}

int CollLine_Fix(vec4 *start, vec4 *end, int flags, moby *pIgnore, void *pOut) __asm__("CollLine_Fix");
extern COLLOUTPUT CollOutput __asm__("CollOutput");
/* GetGroundZ is built from mobyutilGetGroundZ.c. */

JUNK_ASM(func_00474088,
	"\taddiu $29, $29, 0x60\n"
	"\tnop\n");

GAME_SECTION(GetGroundZNoWater) float GetGroundZNoWater(s128 pos)
{
	return GetGroundZ(pos, 0x20, 0.5f, 0, 32.0f);
}

JUNK_ASM(func_004740C0,
	"\taddiu $29, $29, 0x30\n"
	"\tnop\n");

GAME_SECTION(PointInsideComplexPoly) int PointInsideComplexPoly(vec4f &point, vec4f *poly, int n)
{
	int cur;
	int nxt = 0;
	int oddNodes = 0;
	for (cur = 0; cur < n; cur++) {
		nxt++;
		if (nxt == n) nxt = 0;
		if (((poly[cur].y < point.y && point.y <= poly[nxt].y) || (poly[nxt].y < point.y && point.y <= poly[cur].y)) &&
			poly[cur].x + (point.y - poly[cur].y) / (poly[nxt].y - poly[cur].y) * (poly[nxt].x - poly[cur].x) < point.x)
			oddNodes = !oddNodes;
	}
	return oddNodes;
}

int SegmentIntersect2D(vec4 p1, vec4 p2, vec4 p3, vec4 p4, float *t) __asm__("SegmentIntersect2D");
/* SegmentIntersect2D is built from mobyutilSegmentIntersect2D.c. */

JUNK_ASM(func_00474290,
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n"
	"\taddiu $29, $29, 0xa0\n"
	"\tnop\n"
	"\tnop\n"
	"\tnop\n"
	"\tsb $0, 0x19($4)\n"
	"\tnop\n");

GAME_SECTION(SetCollDamIn) void SetCollDamIn(COLL_DAM_IN &cdi, MobyInstance *pDamager, int damageFlags, float damageHp, vec4 momentum)
{
	cdi.momentum = momentum;
	cdi.pMoby = pDamager;
	cdi.damageFlags = damageFlags;
	cdi.damageHp = damageHp;
	cdi.flags = 1;
	cdi.damageStrength = 0;
}

JUNK_ASM(func_004742D0,
	"\taddiu $29, $29, 0x60\n"
	"\tnop\n");

int CollMobysSphere_Fix(vec4 &pos, float radius, int collFlags, MobyInstance *pMoby, COLL_DAM_IN *pDamIn) __asm__("CollMobysSphere_Fix");
int DamageSphereAtPos(MobyInstance *pMoby, vec4 pos, float radius, int damageType, float damageHp, float momentumScale, int damageClass, int damageStrength, int collFlags) __asm__("DamageSphereAtPos");

/* DamageSphereAtPos is built from mobyutilDamageSphereAtPos.c. */

JUNK_ASM(func_00474478,
	"\taddiu $29, $29, 0x60\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x20\n"
	"\tnop\n");

/* Records a hit in the next CollDamage slot. A weaker hit on a moby that already has a slot
   only adds its flags to that slot; a stronger one keeps the old flags in the new slot. */
GAME_SECTION(CollDamageMobyDirect) void CollDamageMobyDirect(MobyInstance *pMoby, COLL_DAM_IN &damIn)
{
	int next = CollOutput.damage_next;
	int prevFlags = 0;
	if (pMoby->collDamage != 0xff) {
		COLL_DAM_OUT *d = &CollDamage[pMoby->collDamage];
		if (d->pMoby == pMoby) {
			if (d->damageHp > damIn.damageHp) {
				d->damageFlags |= damIn.damageFlags;
				return;
			}
			prevFlags = d->damageFlags;
		}
	}
	vecStoreZero(CollDamage[next].ip.v);
	CollDamage[next].momentum = damIn.momentum;
	CollDamage[next].damageFlags = damIn.damageFlags | prevFlags;
	CollDamage[next].pDamager = damIn.pMoby;
	CollDamage[next].damageClass = damIn.damageClass;
	CollDamage[next].damageStrength = damIn.damageStrength;
	CollDamage[next].damageIndex = damIn.damageIndex;
	CollDamage[next].damageHp = damIn.damageHp;
	CollDamage[next].damageHeroHp = damIn.damageHeroHp;
	CollDamage[next].flags = damIn.flags;
	CollDamage[next].pMoby = pMoby;
	CollDamage[next].shotUID = damIn.shotUID;
	pMoby->collDamage = next;
	CollOutput.damage_next = (next + 1) & 0x3f;
}

void CollDamageMobyDirect___dupe2(MobyInstance *pMoby, MobyInstance *pDamager, int damageFlags, float damageHp, s128 ip, s128 momentum) __asm__("CollDamageMobyDirect___dupe2");
/* CollDamageMobyDirect___dupe2 is built from mobyutilCollDamageMobyDirectdupe2.c. */

JUNK_ASM(func_004746C0,
	"\taddiu $29, $29, 0xa0\n"
	"\tnop\n");

extern int WaterTileCnt __asm__("WaterTileCnt");
extern int WaterPlaneActive __asm__("WaterPlaneActive");
extern vec4 WaterPlaneBounds __asm__("WaterPlaneBounds");
int WaterTile_GetHeight(float x, float y, float z, float *height, vec4 *normal) __asm__("WaterTile_GetHeight");
float CollWaterHeight(vec4 pos, vec4 *normal) __asm__("CollWaterHeight");
/* CollWaterHeight is built from mobyutilCollWaterHeight.c. */

int CollSphere_Fix(vec4 *pos, int flags, moby *pSkip, float radius) __asm__("CollSphere_Fix");
int CollHeroSphere(vec4 *pos, vec4 *pList, float radius) __asm__("CollHeroSphere");
int CollCameraSphere(vec4 *pos, vec4 *pList, float radius) __asm__("CollCameraSphere");
int CollLineTriListOfs(vec4 *p0, vec4 *p1, int numTris, float radius) __asm__("CollLineTriListOfs");
int CollMovingSphereVsTri(vec4 *p0, vec4 *p1, vec4 *pTri, float radius, float t) __asm__("CollMovingSphereVsTri");
void VU1_syncChain(int) __asm__("VU1_syncChain");
float CollMovingSphere(vec4 p0, vec4 p1, float radius, int flags, moby *pSkip) __asm__("CollMovingSphere");
extern vec4 *CollPolyList __asm__("CollPolyList");
extern char *vu1_DmaBuffers[2] __asm__("vu1_DmaBuffers");
extern char *vu1_bufPtr __asm__("vu1_bufPtr");
extern int vu1_bufSize __asm__("vu1_bufSize");
extern int vu1_bufId __asm__("vu1_bufId");

/* Sweeps a sphere of radius from p0 to p1; returns the hit fraction (1 when clear) and backs CollOutput.ip off the surface. */
/* CollMovingSphere is built from mobyutilCollMovingSphere.c. */

extern int LameShadowCnt __asm__("LameShadowCnt");
extern s128 LameShadows[32][2] __asm__("LameShadows");
int CollHotspot(void) __asm__("CollHotspot");
/* CollOutput.normal, addressed directly (lui/addiu of CollOutput + 0x40). */
extern s128 CollOutputNormal __asm__("CollOutputNormal");
void MB_RegisterLameShadow(moby *pMoby, float size, float groundZ) __asm__("MB_RegisterLameShadow");
/* MB_RegisterLameShadow is built from mobyutilRegisterLameShadow.c. */

JUNK_ASM(func_00474DA0,
	"\taddiu $29, $29, 0x30\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n");

GAME_SECTION(TweenColor) int TweenColor(int col0, int col1, float step)
{
	return FastTweenColor(col0, col1, step);
}

GAME_SECTION(_MB_damage) COLL_DAM_OUT *_MB_damage(MobyInstance *pMoby, int damageMask, int noClearDamage)
{
	COLL_DAM_OUT *d = &CollDamage[pMoby->collDamage];
	if (d->damageFlags & damageMask) return d;
	if (noClearDamage == 0) pMoby->collDamage = 0xff;
	return 0;
}

JUNK_ASM(func_00474E18,
	"\taddiu $29, $29, 0xc0\n"
	"\tnop\n");

/* Vertical launch speed that lands a lob on target when it covers the xy distance
   at xySpeed per step under gravity; the step count goes to pNumSteps. */
GAME_SECTION(MB_computeLobVelocity) float MB_computeLobVelocity(vec4 start, vec4 target, float xySpeed, float gravity, float *pNumSteps)
{
	float numSteps;
	float n2;
	float half;
	float dist;
	float startZ, targetZ;
	s128 lenSq[1];
	s128 res[1];
	{
		s128 d;
		s128 sq;
		d = vecSub3Free(target.v, start.v);
		sq = vecSquareSelfFree(d);
		sq = vecSum2Free(sq);
		qSqrt(sq);
		lenSq[0] = sq;
		qWait();
		VU0_OP("vaddq.x %0, vf0, Q" : "=j"(sq));
		dist = vecLowFloat(sq);
		res[0] = sq;
	}
	numSteps = dist / xySpeed;
	if (pNumSteps) *pNumSteps = numSteps;
	if (numSteps == 0.0f) return 0.0f;
	n2 = numSteps * numSteps;
	half = 0.5f;
	startZ = vecZFloat(start.v);
	targetZ = vecZFloat(target.v);
	return -((startZ - targetZ) + gravity * n2 * half) / numSteps;
}

JUNK_ASM(func_00475680,
	"\taddiu $29, $29, 0x30\n"
	"\tnop\n"
	"\tnop\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x90\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x220\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x40\n"
	"\tnop\n");

GAME_SECTION(Lerp) int Lerp(int val0, int val1, float alpha)
{
	return val0 + (int)((float)(val1 - val0) * alpha);
}

GAME_SECTION(Lerp___dupe2) float Lerp___dupe2(float val0, float val1, float alpha)
{
	return val0 + (val1 - val0) * alpha;
}

GAME_SECTION(Lerp___dupe3) s128 Lerp___dupe3(s128 v0, s128 v1, float alpha)
{
	s128 a;
	s128 b;
	register s128 s __asm__("vf3");
	register int ib __asm__("$3");
	register long bits __asm__("$2");
	ib = floatBits(alpha);
	a = v0;
	bits = ib;
	b = v1;
	b = vecSub3Free(b, a);
	VU0_OP("qmtc2.ni %1, %0" : "=j"(s) : "r"(bits));
	b = vecScale3(b, s);
	a = vecAdd3(a, b);
	return a;
}

JUNK_ASM(func_00475708,
	"\taddiu $29, $29, 0x20\n"
	"\tnop\n");

GAME_SECTION(SubLerp) float SubLerp(float val, float min, float max)
{
	float f = (val - min) / (max - min);
	return f <? 1.0f >? 0.0f;
}

GAME_SECTION(GainDampLimit) void GainDampLimit(float &speed, float delt, float gain, float damp, float limit)
{
	float mx = fastAbs(delt);
	speed = speed <? mx >? -mx;
	speed += gain * delt - damp * speed;
	if (limit > 0.0f) speed = speed <? limit >? -limit;
	speed = speed <? mx >? -mx;
}

JUNK_ASM(func_00475798,
	"\taddiu $29, $29, 0x20\n"
	"\tnop\n");

GAME_SECTION(Delt) float Delt(float &cur, float target, float maxDelt)
{
	cur += (target - cur) <? maxDelt >? -maxDelt;
	return fastAbs(target - cur);
}

JUNK_ASM(func_004757D8,
	"\taddiu $29, $29, 0x20\n"
	"\tnop\n");

GAME_SECTION(SlideDelt) float SlideDelt(float &fVal, float fTarget, float fRate, float fMinDelt)
{
	float fDelt = fTarget - fVal;
	if (fRate >= 1.0f || __builtin_fabsf(fDelt) < fMinDelt) {
		fVal = fTarget;
	} else {
		fDelt = fDelt * fRate;
		if (__builtin_fabsf(fDelt) < fMinDelt) fDelt = fTarget > fVal ? fMinDelt : -fMinDelt;
		fVal += fDelt;
	}
	return fDelt;
}

GAME_SECTION(SlideDelt___dupe2) int SlideDelt___dupe2(int &, int, float, int)
{
	__asm__ volatile(
		".set noreorder\n.set noat\n"
		"\tlui $1, (0x3f800000 >> 16)\n"
		"\tmtc1 $1, $f1\n"
		"\tabs.s $f0, $f12\n"
		"\tlw $7, 0x0($4)\n"
		"\tdaddu $3, $5, $0\n"
		"\tc.le.s $f1, $f0\n"
		"\tnop\n"
		"\tbc1t .L00475894\n"
		"\tsubu $5, $3, $7\n"
		"\tdaddu $2, $5, $0\n"
		"\tblezl $2, .L00475888\n"
		"\tneg $2, $2\n"
		".L00475888:\n"
		"\tslt $2, $2, $6\n"
		"\tbeqz $2, .L0047589C\n"
		"\tnop\n"
		".L00475894:\n"
		"\tb .L004758E0\n"
		"\tsw $3, 0x0($4)\n"
		".L0047589C:\n"
		"\tmtc1 $5, $f0\n"
		"\tnop\n"
		"\tcvt.s.w $f0, $f0\n"
		"\tmul.s $f0, $f0, $f12\n"
		"\tcvt.w.s $f1, $f0\n"
		"\tmfc1 $5, $f1\n"
		"\tdaddu $2, $5, $0\n"
		"\tblezl $2, .L004758C0\n"
		"\tneg $2, $2\n"
		".L004758C0:\n"
		"\tslt $2, $2, $6\n"
		"\tbeqz $2, .L004758D8\n"
		"\tslt $3, $7, $3\n"
		"\tnegu $2, $6\n"
		"\tdaddu $5, $6, $0\n"
		"\tmovz $5, $2, $3\n"
		".L004758D8:\n"
		"\taddu $2, $7, $5\n"
		"\tsw $2, 0x0($4)\n"
		".L004758E0:\n"
		"\tjr $31\n"
		"\tdaddu $2, $5, $0\n"
		".set at\n.set reorder\n" GAME_ASM_TAIL(SlideDelt___dupe2) : : : "memory");
}

GAME_SECTION(AccelDelt) float AccelDelt(float &val, float target, float &speed, float gain, float damp, float limit)
{
	GainDampLimit(speed, target - val, gain, damp, limit);
	val += speed;
	float f = target - val;
	if (fastAbs(f) < limit * 0.01f) {
		val = target;
		speed = 0.0f;
		return speed;
	}
	return f;
}

float AccelDelt___dupe2(vec4 &val, vec4 &target, float &speed, float gain, float damp, float limit) __asm__("AccelDelt___dupe2");
/* AccelDelt___dupe2 is built from mobyutilAccelDeltdupe2.c. */

float OrganicDelt(float &val, float target, float &speed, float accel, float deccel, float limit) __asm__("OrganicDelt");
GAME_SECTION(OrganicDelt) float OrganicDelt(float &val, float target, float &speed, float accel, float deccel, float limit)
{
	float delta = target - val;
	register float s __asm__("$f13");
	if (speed == 0.0f && delta == 0.0f) return 0.0f;
	s = speed;
	if (s * delta >= 0.0f) {
		register float stopDist __asm__("$f2") = s * s / deccel * 0.5f;
		if (fastAbs(delta) < stopDist) {
			register float as __asm__("$f0") = fastAbs(s);
			if (stopDist < fastAbs(delta) + as) Delt(speed, 0.0f, deccel);
			else Delt(speed, 0.0f, deccel * 1.1f);
		} else {
			float termSpeed = fastSqrt((deccel + deccel) * delta) <? limit;
			if (delta < 0.0f) Delt(speed, -termSpeed, accel);
			else Delt(speed, termSpeed, accel);
		}
		if (fastAbs(speed) < fastAbs(delta)) {
			val = val + speed;
		} else {
			val = target;
			speed = delta;
			return delta;
		}
	} else {
		if (s < 0.0f) s += deccel;
		else s -= deccel;
		speed = s;
		val = val + s;
	}
	return speed;
}

GAME_SECTION(SubRots) float SubRots(float a, float b, int turnDir)
{
	float delt = FastSubRots(a, b);
	if (turnDir == 0 || delt * (float)turnDir > 0.0f) return delt;
	if (fastAbs(delt) <= 0.0017453292f) return 0.0f;
	if (delt > 0.0f) return delt - 6.2831855f;
	return delt + 6.2831855f;
}

GAME_SECTION(DeltAng) float DeltAng(float &val, float target, float speed, int turnDir)
{
	float delt = SubRots(target, val, turnDir);
	delt = (delt <? speed) >? -speed;
	val = FastAddRots(val, delt);
	return SubRots(target, val, turnDir);
}

GAME_SECTION(AccelDeltAng) float AccelDeltAng(float &val, float target, float &speed, float gain, float damp, float limit, int turnDir)
{
	if (turnDir == 2) {
		if ((target > 0.0f && val < 0.0f) || (target < 0.0f && val > 0.0f)) {
			turnDir = 1;
			if (target < 0.0f) turnDir = -1;
		} else {
			turnDir = 0;
		}
	}
	float delt = SubRots(target, val, turnDir);
	GainDampLimit(speed, delt, gain, damp, limit);
	val = FastAddRots(val, speed);
	float f = SubRots(target, val, turnDir);
	if (__builtin_fabsf(f) < limit * 0.01f) {
		val = target;
		speed = 0.0f;
		return speed;
	}
	return f;
}

JUNK_ASM(func_00475EF8,
	"\taddiu $29, $29, 0x40\n"
	"\tnop\n");

float OrganicDeltAng(float &val, float target, float &speed, float accel, float deccel, float limit, int turnDir) __asm__("OrganicDeltAng");
GAME_SECTION(OrganicDeltAng) float OrganicDeltAng(float &val, float target, float &speed, float accel, float deccel, float limit, int turnDir)
{
	float delta;
	float stopDist;
	float s;
	if (turnDir == 2) {
		if ((target > 0.0f && val < 0.0f) || (target < 0.0f && val > 0.0f)) {
			turnDir = 1;
			if (target < 0.0f) turnDir = -1;
		} else {
			turnDir = 0;
		}
	}
	delta = SubRots(target, val, turnDir);
	if (speed == 0.0f && delta == 0.0f) return 0.0f;
	s = speed;
	if (s * delta >= 0.0f) {
		stopDist = s * s / deccel * 0.5f;
		if (fastAbs(delta) < stopDist) {
			if (stopDist < fastAbs(delta) + fastAbs(s)) Delt(speed, 0.0f, deccel);
			else Delt(speed, 0.0f, deccel * 1.1f);
		} else {
			float termSpeed = fastSqrt((deccel + deccel) * delta) <? limit;
			if (delta < 0.0f) DeltAng(speed, -termSpeed, accel, 0);
			else DeltAng(speed, termSpeed, accel, 0);
		}
		s = speed;
		if (!(fastAbs(s) < fastAbs(delta))) {
			val = target;
			goto done;
		}
	} else {
		if (s < 0.0f) s += deccel;
		else s -= deccel;
		speed = s;
	}
	val = FastAddRots(s, val);
done:
	return SubRots(target, val, turnDir);
}

void OrganicDeltSpeed(float target, float &speed, float accel, float deccel, float limit) __asm__("OrganicDeltSpeed");
GAME_SECTION(OrganicDeltSpeed) void OrganicDeltSpeed(float target, float &speed, float accel, float deccel, float limit)
{
	register float s __asm__("$f13");
	if (target == 0.0f && speed == 0.0f) return;
	float sp = speed;
	s = sp;
	if (sp * target >= 0.0f && target != 0.0f) {
		float stopDist = sp * sp / deccel * 0.5f;
		if (fastAbs(target) < stopDist) {
			if (stopDist < fastAbs(target) + fastAbs(s)) Delt(speed, 0.0f, deccel);
			else Delt(speed, 0.0f, deccel * 1.1f);
		} else {
			float termSpeed = fastSqrt((deccel + deccel) * target) <? limit;
			if (target < 0.0f) Delt(speed, -termSpeed, accel);
			else Delt(speed, termSpeed, accel);
		}
		if (fastAbs(speed) < fastAbs(target)) return;
		speed = target;
	} else {
		if (speed < 0.0f) s = speed + deccel;
		else s = speed - deccel;
		speed = s;
		if (target < 0.0f && s < target) {
			speed = target;
			return;
		}
		if (target > 0.0f && speed > target) speed = target;
	}
}

GAME_SECTION(MatAdjoint) void MatAdjoint(mtx3 &dm, mtx3 &u)
{
	float (*d)[4] = (float (*)[4])&dm;
	float (*m)[4] = (float (*)[4])&u;
	d[0][0] = m[2][2] * m[1][1] - m[1][2] * m[2][1];
	d[0][1] = m[0][2] * m[2][1] - m[2][2] * m[0][1];
	d[0][2] = m[1][2] * m[0][1] - m[0][2] * m[1][1];
	d[0][3] = 0;
	d[1][0] = m[1][2] * m[2][0] - m[1][0] * m[2][2];
	d[1][1] = m[2][2] * m[0][0] - m[0][2] * m[2][0];
	d[1][2] = m[1][0] * m[0][2] - m[1][2] * m[0][0];
	d[1][3] = 0;
	d[2][0] = m[1][0] * m[2][1] - m[2][0] * m[1][1];
	d[2][1] = m[2][0] * m[0][1] - m[0][0] * m[2][1];
	d[2][2] = m[0][0] * m[1][1] - m[1][0] * m[0][1];
	d[2][3] = 0;
}

GAME_SECTION(Float_To_RGBA) unsigned int Float_To_RGBA(float r, float g, float b, float alpha)
{
	unsigned int ir = (int)(r * 255.0f);
	unsigned int ig = (int)(g * 255.0f);
	unsigned int ib = (int)(b * 255.0f);
	unsigned int ia = (int)(alpha * 255.0f);
	ir &= 0xff;
	ig &= 0xff;
	ib &= 0xff;
	return ir | (ig << 8) | (ib << 16) | (ia << 24);
}

GAME_SECTION(ReorderRGB) void ReorderRGB(int &r, int &g, int &b, int order)
{
	int temp;
	if (order & 1) {
		temp = r;
		r = g;
		g = temp;
	}
	if (order & 2) {
		temp = g;
		g = b;
		b = temp;
	}
	if (order & 4) {
		temp = b;
		b = r;
		r = temp;
	}
}

GAME_SECTION(ReorderRGB___dupe2) int ReorderRGB___dupe2(int rgba, int order)
{
	if (order == 0) return rgba;
	int r = rgba & 0xff;
	int g = (rgba & 0xff00) >> 8;
	int b = ((unsigned int)rgba >> 16) & 0xff;
	unsigned int a = (unsigned int)rgba >> 24;
	ReorderRGB(r, g, b, order);
	return (a << 24) | (b << 16) | (g << 8) | r;
}

JUNK_ASM(func_004765A0,
	"\taddiu $29, $29, 0x60\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x30\n"
	"\tnop\n");

GAME_SECTION(MB_GetSuckVars) void *MB_GetSuckVars(MobyInstance *pMoby)
{
	void *r;
	if (!pMoby || !pMoby->pVar || !(pMoby->modeBits & 0x20)) r = 0;
	else r = ((SubVars *)pMoby->pVar)->sVars;
	return r;
}

JUNK_ASM(func_004765E8,
	"\tlw $2, 0x18($3)\n"
	"\tnop\n");

GAME_SECTION(MB_GetMoveVars_2) void *MB_GetMoveVars_2(moby *pMoby)
{
	void *r;
	if (!pMoby || !pMoby->pVar || !(pMoby->modeBits & 0x20)) r = 0;
	else r = ((SubVars *)pMoby->pVar)->m2Vars;
	return r;
}

GAME_SECTION(MB_GetNavigationVars) void *MB_GetNavigationVars(moby *pMoby)
{
	void *r;
	if (!pMoby || !pMoby->pVar || !(pMoby->modeBits & 0x20)) r = 0;
	else r = ((SubVars *)pMoby->pVar)->navVars;
	return r;
}

GAME_SECTION(MB_getReactVars) void *MB_getReactVars(MobyInstance *pMoby)
{
	if (pMoby == 0) return 0; if (pMoby->modeBits & 0x20) return ((SubVars *)pMoby->pVar)->rVars; return 0;
}

GAME_SECTION(MB_getTargetVars) TargetVars *MB_getTargetVars(MobyInstance *pMoby)
{
	if (pMoby) {
		int i = 0;
		LocalHero **pp = g_Hero;
		LocalHero *pHero = g_Hero[0];
		do {
			pp++;
			if (pHero && pMoby == pHero->pMoby) return &pHero->target;
			i++;
			pHero = *pp;
		} while (i < 10);
		if (pMoby->pVar != 0 && (pMoby->modeBits & 0x20)) goto out;
	}
	return 0;
out:
	return *(TargetVars **)pMoby->pVar;
}

JUNK_ASM(func_00476700,
	"\tlw $2, 0x24($3)\n"
	"\tnop\n"
	"\taddiu $29, $29, 0xb0\n"
	"\tnop\n");

int GetMobyShadowVolumes(MobyInstance *pMoby, vec4 *pVolumes) __asm__("GetMobyShadowVolumes");
int MB_randPrimPoints(MobyInstance *pMoby, float dist, int maxPoints, vec4 *pPoints, int primMask) __asm__("MB_randPrimPoints");
void MB_randSphere(vec4 &, float, float) __asm__("MB_randSphere");
float MB_randRot() __asm__("MB_randRot");
PartInstance *SpawnPart_097(vec4 &pos, vec4 &vel, int frames, int rgb, int rotSp, int initAlpha, int endAlpha, float initScale, float endScale, float gravity, int texID) __asm__("SpawnPart_097");
void MB_MistDeathEffect(moby *pMoby, vec4 kickVel, int primMask, int color, int lifetimeMin, int lifetimeMax, int partTexIdMajor, int partTexIdMinor, int pBlendMode, float speed) __asm__("MB_MistDeathEffect") GAME_SAVE_GPR128;

/* Mist puffs over a dying moby: along its shadow volumes when it has them (spheres, or capsules
   between two points), otherwise at random points on its prims. */
/* MB_MistDeathEffect is built from mobyutilMistDeathEffect.c. */

GAME_SECTION(MB_SetDefaultLights) void MB_SetDefaultLights(moby *pMoby)
{
	LocalHero *pHero = GB_GetLocalHeroFromSlot(0);
	if (pHero && pHero->pMoby) pMoby->lights = pHero->pMoby->lights;
}

void CollLineValidate(vec4 &beg, vec4 &end) __asm__("CollLineValidate");
GAME_SECTION(CollLineValidate) void CollLineValidate(vec4 &beg, vec4 &end)
{
	register int i __asm__("$7");
	s128 tmp[1];
	for (i = 0; i < 3; i++) {
		register s128 e __asm__("$4") = end.v;
		register int sa __asm__("$6") = i * 4;
		float ei;
		{
			register s128 r __asm__("$2");
			MMI_OP("nop\n\tnop\n\tnop\n\tmtsab %1, 0\n\tqfsrv %0, %2, %2" : "=r"(r) : "r"(sa), "r"(e));
			MMI_OP("mtc1 %1, %0" : "=f"(ei) : "r"(r));
			tmp[0] = r;
		}
		if (ei < 0.0f) {
			register s128 b __asm__("vf2");
			VU0_ASM("lqc2 %0, %1" : "=j"(b) : "m"(beg.v));
			register s128 d __asm__("vf1") = e;
			float bi;
			float di;
			VU0_OP("vsub.xyz %0, %0, %1" : "+j"(d) : "j"(b));
			{
				register s128 bg __asm__("$2") = vecToGpr(b);
				register s128 r __asm__("$3");
				MMI_OP("nop\n\tnop\n\tnop\n\tmtsab %1, 0\n\tqfsrv %0, %2, %2" : "=r"(r) : "r"(sa), "r"(bg));
				MMI_OP("mtc1 %1, %0" : "=f"(bi) : "r"(r));
				tmp[0] = r;
			}
			{
				register s128 dg __asm__("$4") = vecToGpr(d);
				register s128 r __asm__("$2");
				MMI_OP("nop\n\tnop\n\tnop\n\tmtsab %1, 0\n\tqfsrv %0, %2, %2" : "=r"(r) : "r"(sa), "r"(dg));
				MMI_OP("mtc1 %1, %0" : "=f"(di) : "r"(r));
				tmp[0] = r;
			}
			float t = fastAbs((bi - 0.1f) / di);
			register long zero __asm__("$0");
			register s32 raw __asm__("$3");
			raw = floatBits(t);
			register long bits __asm__("$2") = raw + zero;
			register s128 tv __asm__("vf3");
			VU0_OP("qmtc2.ni %1, %0" : "=j"(tv) : "e"(bits));
			VU0_OP("vmulx.xyz %0, %0, %1x" : "+j"(d) : "j"(tv));
			VU0_OP("vadd.xyz %0, %0, %1" : "+j"(b) : "j"(d));
			end.v = b;
		}
	}
}

float FastArcTan(float, float) __asm__("FastArcTan");
void DecomposeMtx4ToAng(mtx4 &matrix, vec4f &angle) __asm__("DecomposeMtx4ToAng");
/* DecomposeMtx4ToAng is built from mobyutilDecomposeMtx4ToAng.c. */

GAME_SECTION(MB_GetFlashVars) void *MB_GetFlashVars(moby *pMoby)
{
	if (pMoby == 0 || pMoby->pVar == 0) return 0;
	if (!(pMoby->modeBits & 0x20)) return 0;
	return ((SubVars *)pMoby->pVar)->flashVars;
}

GAME_SECTION(MB_StartColorFlash) void MB_StartColorFlash(moby *pMoby, int ft, int color, FlashVars *fVars)
{
	int r;
	int g;
	int b;
	if (!fVars) {
		fVars = (FlashVars *)MB_GetFlashVars(pMoby);
		if (!fVars) return;
	}
	if (ft == fVars->type) {
		if (color == fVars->destColor) return;
		if (fVars->timer < 20) return;
	}
	if (!color) {
		if (ft == 1) color = 0x800000f0;
		else if (ft == 2) color = 0x80f00000;
		else if (ft == 3) color = 0x8010a0a0;
		else if (ft == 4) color = 0x80f0f0f0;
		else if (ft == 5) color = 0x80804000;
		else if (ft == 6) color = 0x80808080;
		else if (ft == 0) color = fVars->srcColor;
	}
	if (ft == 0 && fVars->type) {
		b = ((unsigned char *)&fVars->srcColor)[2];
		g = ((unsigned char *)&fVars->srcColor)[1];
		r = ((unsigned char *)&fVars->srcColor)[0];
		SetMobyAmbientLights(pMoby, r, g, b);
	} else if (!fVars->type) {
		GetMobyAmbientLights(pMoby, &r, &g, &b);
		fVars->srcColor = (unsigned char)pMoby->alpha << 24 | b << 16 | g << 8 | r;
	}
	fVars->destColor = color;
	fVars->type = ft;
	fVars->timer = 0;
}

GAME_SECTION(MB_EndColorFlash) void MB_EndColorFlash(moby *pMoby, FlashVars *fVars)
{
	if (fVars || (fVars = (FlashVars *)MB_GetFlashVars(pMoby))) {
		if (fVars->type) {
			int c = fVars->srcColor;
			int a = (unsigned int)c >> 24;
			fVars->type = 0;
			int b = c >> 16;
			int g = c >> 8;
			SetMobyAmbientLights(pMoby, c & 0xff, g & 0xff, b & 0xff);
			if (fVars->flags & 1) pMoby->alpha = a;
		}
	}
}

void MB_UpdateColorFlash(moby *pMoby, FlashVars *fVars) __asm__("MB_UpdateColorFlash");
/* MB_UpdateColorFlash is built from mobyutilUpdateColorFlash.c. */

JUNK_ASM(func_00477648,
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n");

GAME_SECTION(MB_initMobyColorFlash) void MB_initMobyColorFlash(moby *pMoby, FlashVars &fv)
{
	MB_StartColorFlash(pMoby, 1, 0, &fv);
}

JUNK_ASM(func_00477678,
	"\taddiu $29, $29, 0x60\n"
	"\tnop\n");

GAME_SECTION(MB_WrapRot) float MB_WrapRot(float ang)
{
	float pi = 3.1415927f;
	float tp = 6.2831855f;
	float a = ang + pi;
	float x = a / tp;
	register float frac __asm__("$f1") = x - fastTrunc(x);
	register float r __asm__("$f12") = frac * tp;
	return r - pi;
}

JUNK_ASM(func_004776C0,
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n");

GAME_SECTION(MB_isCrateOClass) int MB_isCrateOClass(int oClass)
{
	return (unsigned int)(oClass - 500) < 0x29;
}

GAME_SECTION(MB_isCrate) int MB_isCrate(MobyInstance *pMoby)
{
	if (!pMoby) {
		return 0;
	}
	if (pMoby >= MobyInstances && pMoby <= MobyInstanceEnd) {
		if (g_gameType == 1) {
			if (pMoby->pClass && pMoby->pClass->type == 9) {
				return 1;
			}
		} else if (MB_isCrateOClass(pMoby->oClass)) {
			return 1;
		}
	}
	return 0;
}

GAME_SECTION(MB_isMorph) int MB_isMorph(MobyInstance *pMoby)
{
	if (pMoby) {
		short o = pMoby->oClass;
		if (o == 0x10e || o == 0xe7d || o == 0x1bc3 || o == 0x2569 || o == 0x2692) return 1;
	}
	return 0;
}

JUNK_ASM(func_004777C0,
	"\taddiu $29, $29, 0x230\n"
	"\tnop\n");

GAME_SECTION(MB_genericExplosion) void MB_genericExplosion(moby *pMoby, vec4 pos, float scale, int sound, float pointlight_radius)
{
	vec4 zeroVector;
	register s128 zero __asm__("$0");
	int i;
	float explosion_speed;
	ExplodeColors beginColor;
	ExplodeColors endColor;
	zeroVector.v = zero;
	for (i = 0; i < 3; i++) {
		explosion_speed = MB_randRange(8.0f, 10.0f) * 0.016666668f;
		beginColor = g_explodeBeginColors;
		endColor = g_explodeEndColors;
		SpawnPart_011(pos, zeroVector, beginColor.c[MB_rand(6)], endColor.c[MB_rand(6)], scale * 400000.0f, MB_randRangeInt(0xf, 0x14), MB_randRangeInt(0x19, 0x1e), explosion_speed * scale, 0, 0);
	}
	if (pMoby) {
		Spawn_Moby112(pMoby, pos, zeroVector, scale * 4.0f, 0x14, 0x7f, 0x40, 0, 0x30);
		Spawn_Moby112(pMoby, pos, zeroVector, scale * 3.0f, 0x1d, 0x60, 0x20, 0, 0x20);
		if (pMoby->state != 0xfe) {
			if (pMoby->state != 0xfd && sound != -1) sound_MobyPlay(sound, 0, pMoby);
		}
	}
	if (pointlight_radius != 0.0f) {
		if (pointlight_radius > 0.0f) {
			SmallerExplodeFlash.radius_peak = pointlight_radius;
			SmallerExplodeFlash.radius_min = pointlight_radius;
			SmallerExplodeFlash.radius_start = pointlight_radius;
		} else {
			SmallerExplodeFlash.radius_peak = 13.0f;
			SmallerExplodeFlash.radius_min = 13.0f;
			SmallerExplodeFlash.radius_start = 13.0f;
		}
		SpawnMoby_639(&SmallerExplodeFlash, pos, 0, 0);
	}
}

JUNK_ASM(func_00477A90,
	"\taddiu $29, $29, 0xe0\n"
	"\tnop\n");

GAME_SECTION(MB_AddMobyToDynamicGroup) void MB_AddMobyToDynamicGroup(MobyInstance *pMoby, short *pGroup, short limit)
{
	short index = pMoby - MobyInstances;
	int i;
	for (i = 1; i <= pGroup[0]; i++) {
		if (pGroup[i] == index) return;
	}
	if (pGroup[0] < limit) {
		pGroup[0]++;
		pGroup[pGroup[0]] = index;
	}
}

GAME_SECTION(MB_DeleteMobyFromDynamicGroup) void MB_DeleteMobyFromDynamicGroup(MobyInstance *pMoby, short *pGroup)
{
	int i;
	for (i = 1; i <= pGroup[0]; i++) {
		if (&MobyInstances[pGroup[i]] == pMoby) {
			pGroup[i] = pGroup[pGroup[0]];
			pGroup[0]--;
			return;
		}
	}
}

JUNK_ASM(func_00477B88,
	"\taddiu $29, $29, 0x20\n"
	"\tnop\n");

s128 MB_RandomizeVector(float range) __asm__("MB_RandomizeVector");
/* MB_RandomizeVector is built from mobyutilRandomizeVector.c. */

float MB_randRange2(float, float) __asm__("MB_randRange2");
s128 MB_RandomizeVector2(float mn, float mx) __asm__("MB_RandomizeVector___dupe2");
/* MB_RandomizeVector___dupe2 is built from mobyutilRandomizeVectordupe2.c. */

s128 MB_RandomizeVectorRange(float mn, float mx) __asm__("MB_RandomizeVectorRange");
/* MB_RandomizeVectorRange is built from mobyutilRandomizeVectorRange.c. */

/* MB_IsPntInCylinder is built from mobyutilIsPntInCylinder.c. */

/* MB_IsPntInSphere is built from mobyutilIsPntInSphere.c. */

GAME_SECTION(MB_IsPntInPath) int MB_IsPntInPath(vec4 pnt, int path, int error)
{
	Path *pPath;
	if (path != -1 && (pPath = Paths[path]) != 0 && pPath->nNodes != 0) return PointInsideComplexPoly(*(vec4f *)&pnt, (vec4f *)(pPath + 1), pPath->nNodes);
	return error;
}

JUNK_ASM(func_00477F30,
	"\taddiu $29, $29, 0x30\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x20\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x40\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x40\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x20\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x30\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x20\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x20\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x20\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x20\n"
	"\tnop\n");

GAME_SECTION(MB_SlerpVectors) s128 MB_SlerpVectors(vec4 vFrom, vec4 vTo, float fInterp, bool bNormalized)
{
	return MU.VecSlerp(vFrom, vTo, fInterp, 0.0f, bNormalized, false);
}

JUNK_ASM(func_00477FB8,
	"\taddiu $29, $29, 0xb0\n"
	"\tnop\n"
	"\tdaddu $2, $7, $0\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x40\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x70\n"
	"\tnop\n"
	"\taddiu $29, $29, 0xe0\n"
	"\tnop\n");

GAME_SECTION(MB_getTrackVars) void *MB_getTrackVars(MobyInstance *pMoby)
{
	if (pMoby == 0) {
	ret0:
		return 0;
	}
	if (!(pMoby->modeBits & 0x20)) goto ret0;
	SubVars *v = (SubVars *)pMoby->pVar;
	if (v == 0) goto ret0;
	return v->trVars;
}

/* a copy of the one in guber/Hero.cpp, which includes mobyutil.h, so the struct cannot move to that header yet */
struct TrackVars { // 0x40
	/* 0x00 */ vec4f rot;
	/* 0x10 */ vec4 disp;
	/* 0x20 */ vec4f oldTrackRot;
	/* 0x30 */ mtx3 *oldMtx;
	/* 0x34 */ int pad2[2];
	/* 0x3c */ int flags;
};
int MB_TrackMoby_OneFrame(MobyInstance *pMoby, MobyInstance *pTrack, vec4 oldPos, vec4f &oldRot, vec4 &newPos, vec4f &newRot) __asm__("MB_TrackMoby_OneFrame");
int MB_TrackMoby_OneFrame_Vel(MobyInstance *pMoby, MobyInstance *pTrack, vec4 &pos, vec4 &vel) __asm__("MB_TrackMoby_OneFrame_Vel");
#define trkSinCos(angle, vf15) ({ s128 lanes_; __asm__("mfc1 %0, %1" : "=r"(lanes_) : "f"(angle)); __asm__("qmtc2.ni %1, $vf15" : "=h"(vf15) : "r"(lanes_) : "vf15"); __asm__("vcallms 0xc60\n\tqmfc2.i %0, $vf15" : "=r"(lanes_), "=h"(vf15) : "h"(vf15) : "vf15", "lo"); lanes_; })
static inline s128 trkTurnSelf(s128 v, const s128 *m)
{
	int acc;
	__asm__("vmulax.xyzw ACC, %1, %2x" : "=l"(acc) : "j"(m[0]), "j"(v));
	__asm__("vmadday.xyzw ACC, %2, %3y" : "=l"(acc) : "0"(acc), "j"(m[1]), "j"(v));
	__asm__("vmaddaz.xyzw ACC, %2, %3z" : "=l"(acc) : "0"(acc), "j"(m[2]), "j"(v));
	__asm__("vmaddw.xyzw %0, $vf0, %0w" : "+j"(v) : "l"(acc));
	return v;
}
static inline void trkTranspose(s128 *out, const s128 *in)
{
	s128 a = in[0], b = in[1], c = in[2], d = in[3];
	s128 ab, cd, ab2, cd2;

	cd = wordsMergeLowZ(d, c);
	ab = wordsMergeLowZ(b, a);
	cd2 = wordsMergeHighZ(d, c);
	ab2 = wordsMergeHighZ(b, a);
	out[0] = wordsJoinLowLoHi(cd, ab);
	out[1] = wordsJoinHighFree(cd, ab);
	out[2] = wordsJoinLowLoHi(cd2, ab2);
	out[3] = wordsJoinHighFree(cd2, ab2);
}
static inline s128 trkRow(float x, float y, float z)
{
	return WORDS_JOIN_XY_ZW(floatsJoinXy(x, y), floatsJoinZ0(z));
}
/* the rotation rows of x, y and z angles */
static inline void trkEulerBasis(s128 *m, const float *angle)
{
	float sc[2];
	int vf15;
	float sx, cx, sy, cy, sz, cz, sxsy, cxsy;
	s128 lanes;

	lanes = trkSinCos(angle[0], vf15);
	sc[0] = vecXFloat(lanes);
	sc[1] = vecXFloat(__builtin_prot3w(lanes));
	sx = sc[0];
	cx = sc[1];
	lanes = trkSinCos(angle[1], vf15);
	sc[0] = vecXFloat(lanes);
	sc[1] = vecXFloat(__builtin_prot3w(lanes));
	sy = sc[0];
	cy = sc[1];
	lanes = trkSinCos(angle[2], vf15);
	sc[0] = vecXFloat(lanes);
	sc[1] = vecXFloat(__builtin_prot3w(lanes));
	sz = sc[0];
	cz = sc[1];
	sxsy = sx * sy;
	cxsy = cx * sy;
	m[0] = WORDS_JOIN_XY_ZW(floatsJoinXy(cy * cz, cy * sz), floatsJoinZ0(-sy));
	m[1] = WORDS_JOIN_XY_ZW(floatsJoinXy(cz * sxsy - cx * sz, cx * cz + sxsy * sz), floatsJoinZ0(cy * sx));
	m[2] = WORDS_JOIN_XY_ZW(floatsJoinXy(cxsy * cz + sx * sz, -cz * sx + cxsy * sz), floatsJoinZ0(cx * cy));
}
/* the same rows from three angle values */
static inline void trkEulerValues(s128 *m, float x, float y, float z)
{
	float sc[2];
	int vf15;
	float sx, cx, sy, cy, sz, cz, sxsy, cxsy;
	s128 lanes;

	lanes = trkSinCos(x, vf15);
	sc[0] = vecXFloat(lanes);
	sc[1] = vecXFloat(__builtin_prot3w(lanes));
	sx = sc[0];
	cx = sc[1];
	lanes = trkSinCos(y, vf15);
	sc[0] = vecXFloat(lanes);
	sc[1] = vecXFloat(__builtin_prot3w(lanes));
	sy = sc[0];
	cy = sc[1];
	lanes = trkSinCos(z, vf15);
	sc[0] = vecXFloat(lanes);
	sc[1] = vecXFloat(__builtin_prot3w(lanes));
	sz = sc[0];
	cz = sc[1];
	sxsy = sx * sy;
	cxsy = cx * sy;
	m[0] = trkRow(cy * cz, cy * sz, -sy);
	m[1] = trkRow(cz * sxsy - cx * sz, cx * cz + sxsy * sz, cy * sx);
	m[2] = trkRow(cxsy * cz + sx * sz, -cz * sx + cxsy * sz, cx * cy);
}
#define trkTurn4Row(v, x, y, z, w, acc) ({ s128 r_; __asm__("vmulax.xyzw ACC, %1, %2x" : "=l"(acc) : "j"(x), "j"(v)); __asm__("vmadday.xyzw ACC, %2, %3y" : "=l"(acc) : "0"(acc), "j"(y), "j"(v)); __asm__("vmaddaz.xyzw ACC, %2, %3z" : "=l"(acc) : "0"(acc), "j"(z), "j"(v)); __asm__("vmaddw.xyzw %0, %2, %3w" : "=j"(r_) : "l"(acc), "j"(w), "j"(v)); r_; })
/* vf0 is (0, 0, 0, 1), the last row of a matrix */
register s128 trkVf0 __asm__("vf0");
/* the same row as a value: inside a function the compiler copies vf0 to another register */
static inline s128 trkUnitRow()
{
	register s128 unit __asm__("vf0");
	return unit;
}
static inline void trkCopyRows(s128 *out, const s128 *in)
{
	s128 w = vecUnitWGpr();

	out[0] = in[0];
	out[1] = in[1];
	out[2] = in[2];
	out[3] = w;
}
static inline void trkMultiply(s128 *out, const s128 *a, const s128 *b)
{
	int acc;
	s128 x = b[0], y = b[1], z = b[2], w = b[3];
	s128 a0 = a[0], a1 = a[1], a2 = a[2], a3 = a[3];

	out[0] = trkTurn4Row(a0, x, y, z, w, acc);
	out[1] = trkTurn4Row(a1, x, y, z, w, acc);
	out[2] = trkTurn4Row(a2, x, y, z, w, acc);
	out[3] = trkTurn4Row(a3, x, y, z, w, acc);
}
static inline void trkTakeFrom(s128 *p, s128 v)
{
	*p = vecSub3Free(*p, v);
}
static inline void trkAddTo(s128 *p, s128 v)
{
	*p = vecAdd3Free(*p, v);
}
/* pos in the frame the track moby carries; m gets the frame's rows */
static inline void trkMovePoint(s128 *out, s128 *m, const TrackVars *trVars, const MobyInstance *pTrack, s128 pos)
{
	s128 p;

	trkEulerBasis(m, &trVars->rot.x);
	m[3] = trkVf0;
	trkAddTo(&pos, trVars->disp.v);
	*out = pos;
	trkTakeFrom(&pos, pTrack->pos.v);
	*out = pos;
	if (trVars->flags & 2) {
		s128 inverse[4];
		s128 tilt[4];

		trkEulerBasis(tilt, &trVars->oldTrackRot.x);
		tilt[3] = trkVf0;
		trkCopyRows(inverse, tilt);
		trkTranspose(inverse, inverse);
		*out = vecRotate3Rows(pos, inverse);
		*out = vecRotate3Rows(*out, (const s128 *)&pTrack->rMtx);
	} else {
		p = pos;
		p = trkTurnSelf(p, m);
		*out = p;
	}
	pos = pTrack->pos.v;
	p = vecAdd3Free(*out, pos);
	*out = p;
}
/* Moves a position and a set of angles by the track moby's frame (its displacement and turn since the last frame).
   Without track vars it copies them unchanged. Returns whether there were any. */
GAME_SECTION(MB_TrackMoby_OneFrame) int MB_TrackMoby_OneFrame(MobyInstance *pMoby, MobyInstance *pTrack, vec4 oldPos, vec4f &oldRot, vec4 &newPos, vec4f &newRot)
{
	TrackVars *trVars = (TrackVars *)MB_getTrackVars(pTrack);
	s128 trackMtx[4];

	if (trVars == 0) {
		newPos.v = oldPos.v;
		*(s128 *)&newRot = *(s128 *)&oldRot;
		return 0;
	}
	trkMovePoint(&newPos.v, trackMtx, trVars, pTrack, oldPos.v);
	{
		s128 turned[4];

		trkEulerValues(turned, oldRot.x, oldRot.y, oldRot.z);
		turned[3] = trkVf0;
		trkMultiply(turned, turned, trackMtx);
		DecomposeMtx4ToAng(*(mtx4 *)turned, newRot);
	}
	return 1;
}

/* Writes how far the track moby's frame (its displacement and turn since the last frame) moves pos. Writes zero and
   returns 0 when the moby has no track vars. */
GAME_SECTION(MB_TrackMoby_OneFrame_Vel) int MB_TrackMoby_OneFrame_Vel(MobyInstance *pMoby, MobyInstance *pTrack, vec4 &pos, vec4 &vel)
{
	TrackVars *trVars = (TrackVars *)MB_getTrackVars(pTrack);
	s128 rotMat[4];
	s128 newPos;

	if (trVars == 0) {
		vel.v = 0;
		return 0;
	}
	trkEulerBasis(rotMat, &trVars->rot.x);
	rotMat[3] = trkVf0;
	newPos = vecAdd3Free(pos.v, trVars->disp.v);
	newPos = vecSub3Free(newPos, pTrack->pos.v);
	if (trVars->flags & 2) {
		s128 invMtx[4];
		s128 oldMtx[4];

		trkEulerBasis(invMtx, &trVars->oldTrackRot.x);
		invMtx[3] = trkUnitRow();
		oldMtx[0] = invMtx[0];
		oldMtx[1] = invMtx[1];
		oldMtx[2] = invMtx[2];
		oldMtx[3] = trkVf0;
		trkTranspose(invMtx, invMtx);
		newPos = trkTurnSelf(newPos, invMtx);
		newPos = trkTurnSelf(newPos, (s128 *)&pTrack->rMtx);
	} else {
		newPos = trkTurnSelf(newPos, rotMat);
	}
	newPos = vecAdd3Free(newPos, pTrack->pos.v);
	vel.v = vecSub3Free(newPos, pos.v);
	return 1;
}

JUNK_ASM(func_004788E8,
	"\taddiu $29, $29, 0xd0\n"
	"\tnop\n"
	"\tsq $2, 0x0($6)\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x20\n"
	"\tnop\n");

GAME_SECTION(MB_GadgetDamageIndex) int MB_GadgetDamageIndex(MobyInstance *pMoby, int hero_index)
{
	if (!pMoby) return 0xff;
	LocalHero *pHero = g_Hero[hero_index];
	if (pMoby->oClass == 0x1c9e) return 200;
	if (RootParentL0(pMoby)->oClass == 0x268b) return pHero->gadgets[0].id;
	switch (pMoby->oClass) {
	case 0x1096:
	case 0x1097:
		return 5;
	case 0x210b:
	case 0x2106:
		return 0xf;
	case 0x1094:
	case 0x1095:
		return 2;
	case 0x1087:
	case 0x262b:
		return 3;
	case 0x1099:
	case 0x2094:
		return 6;
	case 0x108e:
	case 0x108f:
		return 7;
	case 0x108c:
	case 0x1864:
		return 4;
	case 0x10a5:
	case 0x10a9:
		return 8;
	case 0x24f8:
	case 0x24f2:
		return 9;
	case 0x2613:
	case 0x26ea:
		return 0xa;
	case 0x1b35:
		if (!MB_IsDead(pMoby->pParent)) {
			if (pMoby->pParent->oClass == 0x24f8) return 9;
		}
		return 200;
	case 0x1897:
		if (pMoby->pVar) return ((short *)pMoby->pVar)[5];
	case 0x20ab:
	case 0x20e3: {
		int gadgetID = -1;
		if (pMoby->oClass == 0x20e3 && pMoby->pVar) gadgetID = ((int *)pMoby->pVar)[0x68 / 4];
		if (pMoby->oClass == 0x20ab && pMoby->pVar) gadgetID = ((int *)pMoby->pVar)[0x98 / 4];
		if ((unsigned int)(gadgetID - 2) < 0x12 && GadgetIsModSupported(gadgetID, 1)) return gadgetID;
		for (gadgetID = 2; gadgetID < 20; gadgetID++) {
			if (GetActivePostFXMod(pHero->pGadgetBox, gadgetID) == 1) return gadgetID;
		}
		break;
	}
	case 0x23f7:
		return pHero->gadgets[0].id;
	}
	return 0xff;
}

GAME_SECTION(MB_MP_GadgetDamageIndex) int MB_MP_GadgetDamageIndex(moby *pMoby)
{
	return 0xff;
}

GAME_SECTION(SetNtscPalTiming) void SetNtscPalTiming(int mode)
{
	bootSettings.PalMode = mode;
	if (mode == 0) {
		NtscPalSpeedAdjuster = 1.0f;
		NtscPalAccelAdjuster = 1.0f;
		NtscPalFrameAdjuster = 1.0f;
		NtscPalSpeedPerSecAdjuster = 1.0f / 60.0f;
		NtscPalAccelPerSecAdjuster = 1.0f / 3600.0f;
		NtscPalAccelXlPerSecAdjuster = 1.0f / 216000.0f;
		NtscPalTimerTicksPerFrame = 5;
		NtscPalFrameTimeInSecondsFloat = 1.0f / 60.0f;
	} else if (mode == 1) {
		NtscPalSpeedAdjuster = 1.2f;
		NtscPalAccelAdjuster = 1.44f;
		NtscPalFrameAdjuster = 0.8333333f;
		NtscPalSpeedPerSecAdjuster = 0.020000001f;
		NtscPalAccelPerSecAdjuster = 0.00040000002f;
		NtscPalAccelXlPerSecAdjuster = 8e-06f;
		NtscPalTimerTicksPerFrame = 6;
		NtscPalFrameTimeInSecondsFloat = 0.02f;
	} else if (mode == 2) {
		NtscPalSpeedAdjuster = 2.0f;
		NtscPalAccelAdjuster = 2.0f;
		NtscPalFrameAdjuster = 2.0f;
		NtscPalSpeedPerSecAdjuster = 0.033333335f;
		NtscPalAccelPerSecAdjuster = 0.0011111111f;
		NtscPalAccelXlPerSecAdjuster = 3.7037036e-05f;
		NtscPalTimerTicksPerFrame = 10;
		NtscPalFrameTimeInSecondsFloat = 0.033333335f;
	} else if (mode == 3) {
		NtscPalSpeedAdjuster = 4.0f;
		NtscPalAccelAdjuster = 4.0f;
		NtscPalFrameAdjuster = 4.0f;
		NtscPalSpeedPerSecAdjuster = 0.06666667f;
		NtscPalAccelPerSecAdjuster = 0.0044444446f;
		NtscPalAccelXlPerSecAdjuster = 0.0002962963f;
		NtscPalTimerTicksPerFrame = 20;
		NtscPalFrameTimeInSecondsFloat = 0.06666667f;
	}
}

JUNK_ASM(func_00478E20,
	"\taddiu $29, $29, 0x190\n"
	"\tnop\n");

int FastVectorToPackedChars(vec4 &v) __asm__("FastVectorToPackedChars");
void MB_compressVector(vec4 v, int *c) __asm__("MB_compressVector");
GAME_SECTION(MB_compressVector) void MB_compressVector(vec4 v, int *c)
{
	vec4 s;
	register s128 p __asm__("$9");
	MMI_OP("por %0, $0, %1" : "=r"(p) : "r"(v.v));
	float ax = fastAbs(vecXFloat(p));
	float m = fastAbs(vecYFloat(p));
	float az = fastAbs(vecZFloat(p));
	if (m < ax)
		m = ax;
	float mx;
	if (az < m)
		mx = m;
	else
		mx = az;
	register s128 vv __asm__("vf2") = vecFromBitsFree(p);
	register int c42 __asm__("$6") = 0x42fe0000;
	register s128 ofs __asm__("vf3");
	VU0_OP("qmtc2.ni %1, %0" : "=j"(ofs) : "r"(c42));
	int i = (int)(mx * 10000.0f / 63.0f);
	if (i > 0xff)
		i = 0xff;
	if (i < 1)
		i = 1;
	float fi = (float)i;
	s128 _tmp2;
	s128 wbits;
	MMI_OP("dsll32 %0, %1, 0" : "=r"(_tmp2) : "r"(fi));
	MMI_OP("pcpyld %0, %1, $0" : "=r"(wbits) : "r"(_tmp2));
	register s32 raw __asm__("$5");
	raw = floatBits(1.0f / (fi * 0.0001f));
	register long zero __asm__("$0");
	register long bits __asm__("$2") = raw + zero;
	register s128 k __asm__("vf1");
	VU0_OP("qmtc2.ni %1, %0" : "=j"(k) : "r"(bits));
	VU0_OP("vmulx.xyz %0, %0, %1x" : "+j"(vv) : "j"(k));
	register s128 r __asm__("vf1");
	VU0_OP("vmove.xyzw %0, %1" : "=j"(r) : "j"(vv));
	s.v = vv;
	VU0_OP("vaddx.xyz %0, %0, %1x" : "+j"(r) : "j"(ofs));
	s.v = r;
	register s128 w __asm__("vf2");
	VU0_OP("qmtc2.ni %1, %0" : "=j"(w) : "r"(wbits), "m"(s));
	r = vecCopyWFree(r, w);
	s.v = r;
	*c = FastVectorToPackedChars(s);
}

void FastVectorFromPackedChars(void *, int) __asm__("FastVectorFromPackedChars");
s128 MB_decompressVector(int *pPacked) __asm__("MB_decompressVector");
/* MB_decompressVector is built from mobyutildecompressVector.c. */

JUNK_ASM(func_00478FD8,
	"\taddiu $29, $29, 0x30\n"
	"\tnop\n"
	"\tsw $2, 0x0($5)\n"
	"\tnop\n"
	"\tqmfc2.ni $2, $vf1\n"
	"\tnop\n"
	"\tnop\n"
	"\tnop\n");

/* MB_MayaFrameTrigger is built from mobyutilMayaFrameTrigger.c. */

JUNK_ASM(func_004790B0,
	"\taddiu $29, $29, 0xe0\n"
	"\tnop\n"
	"\taddiu $29, $29, 0xb0\n"
	"\tnop\n");

GAME_SECTION(CreateMotionBlur) void CreateMotionBlur(moby *pMoby, MotionBlur &blur)
{
	if (blur.active == 0) {
		blur.pTrackedMoby = pMoby;
		blur.active = 1;
		blur.ringValidSize = 0;
		blur.blurCnt = 0;
		blur.ringIndex = 0;
	}
}

GAME_SECTION(AddMotionBlurElem) void AddMotionBlurElem(MotionBlur &blur, int alpha, int stepsBehindTarget, float gapReductionFactor)
{
	if (blur.blurCnt != 4 && stepsBehindTarget < 9) {
		int isPlayer2 = 0;
		moby *pMoby;
		if (g_gameType == 0 && g_gameRules == 1 && blur.pTrackedMoby->oClass == 0x23f7 && g_Hero[1]->pMoby == blur.pTrackedMoby) isPlayer2 = 1;
		pMoby = CreateMoby(blur.pTrackedMoby->oClass, 0x80);
		if (pMoby) {
			pMoby->bangles = blur.pTrackedMoby->bangles;
			pMoby->drawDist = blur.pTrackedMoby->drawDist;
			pMoby->lights = blur.pTrackedMoby->lights;
			pMoby->scale = blur.pTrackedMoby->scale;
			pMoby->glow_rgba = blur.pTrackedMoby->glow_rgba;
			pMoby->drawn = 1;
			pMoby->oClass = 3;
			pMoby->modeBits = 0x80a;
			pMoby->updateDist = 0;
			pMoby->modeBits = (blur.pTrackedMoby->modeBits & 0x8000) | 0x80a;
			pMoby->collData = 0;
			if (isPlayer2) SwitchMobyToCoOpArmor(pMoby);
			pMoby->alpha = alpha;
			blur.blurSteps[blur.blurCnt] = stepsBehindTarget;
			blur.blurAlphas[blur.blurCnt] = alpha;
			blur.gapReduction[blur.blurCnt] = gapReductionFactor;
			blur.blurMobys[blur.blurCnt] = pMoby;
			blur.blurCnt++;
		}
	}
}

void UpdateMotionBlur(MotionBlur &blur, int fadeout) __asm__("UpdateMotionBlur");
/* UpdateMotionBlur is built from mobyutilUpdateMotionBlur.c. */

GAME_SECTION(DeleteMotionBlur) void DeleteMotionBlur(MotionBlur &blur)
{
	if (blur.active) {
		int i;
		for (i = 0; i < blur.blurCnt; i++) {
			if (blur.blurMobys[i]) {
				DeleteMoby(blur.blurMobys[i]);
				blur.blurMobys[i] = 0;
			}
		}
		blur.active = 0;
	}
}

JUNK_ASM(func_00479570,
	"\tswc1 $f12, 0x14($4)\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x150\n"
	"\tnop\n");

GAME_SECTION(MB_SetAmbientLights) void MB_SetAmbientLights(moby *pMoby, int rgba)
{
	int b = rgba >> 16;
	int g = rgba >> 8;
	SetMobyAmbientLights(pMoby, rgba & 0xff, g & 0xff, b & 0xff);
}

JUNK_ASM(func_004795B0,
	"\taddiu $29, $29, 0x60\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n");

GAME_SECTION(MB_BobMotion) void MB_BobMotion(moby *pMoby, float &bobt, float &bobz, float bobAmp, float bobSpeed, float centerZ)
{
	MB_BobMotion___dupe2(pMoby->pos, bobt, bobz, bobAmp, bobSpeed, centerZ);
}

GAME_SECTION(MB_BobMotion___dupe2) void MB_BobMotion___dupe2(vec4 &pPos, float &bobt, float &bobz, float bobAmp, float bobSpeed, float centerZ)
{
	register long zero __asm__("$0");
	if (0.0f < centerZ) {
		bobt = FastAddRots(bobt, bobSpeed);
		float s = FastSin(bobt) * bobAmp + centerZ;
		register s128 v __asm__("vf1") = pPos.v;
		register s32 raw __asm__("$3");
		raw = floatBits(s);
		register long bits __asm__("$2") = raw + zero;
		register s128 t __asm__("vf2");
		VU0_OP("qmtc2.ni %1, %0" : "=j"(t) : "e"(bits));
		VU0_OP("vaddx.z %0, vf0, %1x" : "+j"(v) : "j"(t));
		pPos.v = v;
	} else {
		bobt = FastAddRots(bobt, bobSpeed);
		{
			s128 v;
			s128 t;
			t = vecFromBits(*(int *)&bobz);
			v = pPos.v;
			v = vecSubZFree(v, t);
			pPos.v = v;
		}
		{
			float s = FastSin(bobt) * bobAmp;
			bobz = s;
			__asm__ volatile("");
			register s32 raw __asm__("$3");
			raw = floatBits(s);
			register long bits __asm__("$2") = raw + zero;
			register s128 t __asm__("vf2");
			register s128 v __asm__("vf1");
			VU0_ASM("lqc2 %0, %1" : "=j"(v) : "m"(pPos.v));
			VU0_OP("qmtc2.ni %1, %0" : "=j"(t) : "e"(bits));
			VU0_OP("vaddx.z %0, %0, %1x" : "+j"(v) : "j"(t));
			pPos.v = v;
		}
	}
}

JUNK_ASM(func_004796C0,
	"\taddiu $29, $29, 0x40\n"
	"\tnop\n");

GAME_SECTION(MB_SwingMotion) void MB_SwingMotion(moby *pMoby, float &swingAng1, float &swingAng2, float swingAmp, float swingRate1, float swingRate2)
{
	pMoby->rot.x = swingAmp * FastSin(swingAng1) * FastSin(swingAng2);
	pMoby->rot.y = swingAmp * FastSin(swingAng1) * FastCos(swingAng2);
	swingAng1 = FastAddRots(swingAng1, swingRate1);
	swingAng2 = FastAddRots(swingAng2, swingRate2);
}

JUNK_ASM(func_00479790,
	"\taddiu $29, $29, 0x20\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x20\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x20\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x20\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n"
	"\taddiu $29, $29, 0xf0\n"
	"\tnop\n"
	"\tnop\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x50\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x50\n"
	"\tnop\n");

void MB_AddVectorSphere(vec4 &v, vec4 oldVec, float rad, float ang, float elv) __asm__("MB_AddVectorSphere");
GAME_SECTION(MB_AddVectorSphere) void MB_AddVectorSphere(vec4 &v, vec4 oldVec, float rad, float ang, float elv)
{
	s128 r = MU.GetVectorSphere(rad, ang, elv);
	r = vecAdd3Free(r, oldVec.v);
	v.v = r;
}

JUNK_ASM(func_00479818,
	"\tdaddu $2, $0, $0\n"
	"\tnop\n");

void GetMobyJointMatrix(MobyInstance *pMoby, int index, mtx4 &mtx) __asm__("GetMobyJointMatrix");
void NormalizeColumns(mtx3 *self) __asm__("NormalizeColumns");
void PostUpdateMobyBsphere(MobyInstance *pMoby) __asm__("PostUpdateMobyBsphere");
void MB_AttachMobyToJoint(moby *pParent, moby *pAttachedMoby, int joint, int reverse) __asm__("MB_AttachMobyToJoint");
/* MB_AttachMobyToJoint is built from mobyutilAttachMobyToJoint.c. */

float FastDiffRots(float, float) __asm__("FastDiffRots");
/* MB_ComputeTargetScore is built from mobyutilComputeTargetScore.c. */

GAME_SECTION(MB_getTarget) moby *MB_getTarget(vec4 firePos, float aimingAngZ, float range, float maxAngDiffThresh, float maxElvDiffThresh, int rc3AgentTargetMode)
{
	moby *pTarget = 0;
	float bestScore = 1e+08f;
	moby *pMoby;
	int i;
	for (i = 0; (pMoby = MobyTargetableList[i]) != 0; i++) {
		TargetVars *pTVars = MB_getTargetVars(pMoby);
		int outOfRange;
		float score;
		if (!pTVars) continue;
		if (pTVars->hitPoints == 0.0f) continue;
		if (rc3AgentTargetMode) {
			int *pIface;
			if (pMoby->modeBits & 2) continue;
			if (!pMoby) continue;
			if (pMoby->state == 0xfe) continue;
			if (pMoby->state == 0xfd) continue;
			if (!pMoby->drawn) continue;
			if (!pMoby->pClass) continue;
			if (pMoby->pClass->type != 5) continue;
			if (pMoby->oClass == 0x1a17) continue;
			if (pMoby->oClass == 0x1b27) continue;
			if (pMoby->oClass == 0x1ae6) continue;
			if (pMoby->oClass == 0x1d87) continue;
			pIface = MobyGetInterface(pMoby->oClass, 6, 0xd0);
			if (pIface && *pIface == 1) continue;
		}
		score = MB_ComputeTargetScore(firePos, pMoby, aimingAngZ, range, maxAngDiffThresh, maxElvDiffThresh, outOfRange);
		if (outOfRange) continue;
		if (score < bestScore) {
			bestScore = score;
			pTarget = pMoby;
		}
	}
	return pTarget;
}

JUNK_ASM(func_0047AA28,
	"\taddiu $29, $29, 0xc0\n"
	"\tnop\n"
	"\tqmfc2.ni $2, $vf1\n"
	"\tnop\n"
	"\tqmfc2.ni $2, $vf2\n"
	"\tnop\n");

/* MB_GetLocalSpaceVector is built from mobyutilGetLocalSpaceVector.c. */

GAME_SECTION(MB_GetWorldSpaceVector) s128 MB_GetWorldSpaceVector(moby *pMoby)
{
	s128 *m = (s128 *)&pMoby->rMtx;
	s128 v = ((s128 *)pMoby->pVar)[2];
	s128 r;
	register s128 pos __asm__("vf4");
	accMulX(m[0], v);
	accMaddY(m[1], v);
	accMaddZ(m[2], v);
	pos = pMoby->pos.v;
	VU0_OP("vmaddw.xyzw %0, vf0, %1w\n\tvadd.xyz %0, %0, %2" : "=j"(r) : "j"(v), "j"(pos));
	return r;
}

JUNK_ASM(func_0047AB20,
	"\tqmfc2.ni $2, $vf1\n"
	"\tnop\n"
	"\tqmfc2.ni $2, $vf1\n"
	"\tnop\n");

GAME_SECTION(MB_scaleRelativeXY) s128 MB_scaleRelativeXY(moby *pMoby, vec4 vector, float scale, mtx4 *pInvMtx)
{
	register s128 result __asm__("vf3") = MB_GetLocalSpaceVector(pMoby, vector, pInvMtx);
	register s128 vA_ __asm__("vf4");
	register s128 ret __asm__("vf1");
	register s128 tmp __asm__("vf2");
	register s128 tmp1 __asm__("vf1");
	s128 lenSq[1];
	/* frame slot of the inlined setLength result: retail reserves it but never stores to it */
	vec4 lenRet[1];
	int itmp;
	register int sb __asm__("$2") = floatBits(scale);
	VU0_ASM("vmul.xyzw %0, %1, %1" : "=j"(tmp1) : "j"(result));
	VU0_OP("vaddy.x %0, %0, %0y" : "+j"(tmp1));
	/* keep on one line: with -g the line notes change the schedule */
	VU0_ASM("qmtc2.ni %1, %0" : "=j"(tmp) : "r"(sb)); vA_ = result; VU0_ASM("vrsqrt Q, %0x, %1x" : : "j"(tmp), "j"(tmp1));
	VU0_ASM("qmfc2.ni %0, %1" : "=r"(itmp) : "j"(tmp1));
	lenSq[0] = tmp1;
	if (itmp) {
		VU0_ASM("vwaitq");
		ret = vA_;
		VU0_ASM("vmulq.xy %0, %0, Q" : "+j"(ret));
		result = ret;
	} else {
		ret = result;
		VU0_ASM("vsub.xy %0, vf0, vf0" : "+j"(ret));
		result = ret;
	}
	{
		s128 *m = (s128 *)&pMoby->rMtx;
		register s128 r __asm__("vf1");
		s128 acc;
		register s128 m0 __asm__("vf2") = m[0];
		register s128 m1 __asm__("vf1") = m[1];
		register s128 m2 __asm__("vf2");
		VU0_ASM("vmulax.xyzw ACC, %1, %2x" : "=j"(acc) : "j"(m0), "j"(result));
		VU0_OP("vmadday.xyzw ACC, %1, %2y" : "+j"(acc) : "j"(m1), "j"(result));
		m2 = m[2];
		VU0_OP("vmaddaz.xyzw ACC, %1, %2z" : "+j"(acc) : "j"(m2), "j"(result));
		VU0_OP("vmaddw.xyzw %0, vf0, %1w" : "=j"(r) : "j"(result), "j"(acc));
		return r;
	}
}

GAME_SECTION(MB_relativeXYComponent) float MB_relativeXYComponent(moby *pMoby, vec4 vector, mtx4 *pInvMtx)
{
	s128 lenSq[1];
	s128 res[1];
	s128 v;
	s128 s;
	float len;
	v = MB_GetLocalSpaceVector(pMoby, vector, pInvMtx);
	s = vecSquareNew(v);
	s = vecSum2(s);
	qSqrt(s);
	lenSq[0] = s;
	qWait();
	VU0_OP("vaddq.x %0, vf0, Q" : "=j"(s));
	len = vecLowFloat(s);
	res[0] = s;
	return len;
}

JUNK_ASM(func_0047AC20,
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n");

/* SphericalCenter is followed by the cage-match center (prototype CageMatchCenter) */
extern vec4 SphericalCenters[2] __asm__("SphericalCenter");
/* MB_FindGravity_CageMatch is built from mobyutilFindGravityCageMatch.c. */

GAME_SECTION(MB_FindGravity) s128 MB_FindGravity(vec4 referencePos, int up)
{
	register s128 gravity __asm__("vf4");
	s128 pos = referencePos.v;
	s128 res[1];
	s128 lenSq[1];
	/* frame slot of the inlined setLength result: retail reserves it but never stores to it */
	vec4 lenRet[1];
	if (!SphericalWorld) {
		s128 r;
		r = vecUnitX();
		res[0] = r;
		gravity = r;
	} else if (g_gameType != 1) {
		if (SphericalCageMatch) {
			gravity = MB_FindGravity_CageMatch(*(vec4 *)&pos, 1);
		} else {
			s128 center = g_Hero[0]->sphereCenter.v;
			float gravScale = 1.0f;
			s128 hi, w;
			register s128 tmp __asm__("vf2");
			register s128 vA_ __asm__("vf5");
			register s128 ret __asm__("vf1");
			s128 tmp1;
			register s128 tmp2 __asm__("vf3");
			s128 acc;
			int itmp;
			{
				float sc;
				MMI_OP("pcpyud %1, %3, %3\n\tprot3w %2, %1\n\tmtc1 %2, %0" : "=f"(sc), "=&r"(hi), "=&r"(w) : "r"(center));
				if (0.0f < sc) gravScale = -1.0f;
			}
			gravity = center;
			VU0_OP("vsub.xyz %0, %0, %1" : "+j"(gravity) : "j"(pos));
			tmp = vecFromBits(floatBits(gravScale));
			tmp2 = vecSquareNewFree(gravity);
			tmp1 = vecOne();
			acc = accSum2Free(tmp2);
			vA_ = gravity;
			VU0_OP("vmaddz.x %0, %0, %1z" : "+j"(tmp1) : "j"(tmp2), "j"(acc));
			qRsqrt(tmp, tmp1);
			itmp = vecBits(tmp1);
			lenSq[0] = tmp1;
			if (itmp) {
				qWait();
				ret = vA_;
				ret = qScale3(ret);
				gravity = ret;
			} else {
				ret = gravity;
				ret = vecClear3Free(ret);
				gravity = ret;
			}
		}
	}
	if (!up) {
		s128 t;
		long bits = (int)0xbf800000;
		t = vecFromBitsFree(bits);
		gravity = vecScale3Free(gravity, t);
	}
	return gravity;
}

JUNK_ASM(func_0047ADE0,
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n");

GAME_SECTION(MB_AddGravity) s128 MB_AddGravity(vec4 referencePos, vec4 input, float magnitude)
{
	register s128 result __asm__("vf1");
	s128 in = input.v;
	if (!SphericalWorld) {
		s128 f;
		register int ib __asm__("$3") = floatBits(magnitude);
		register long bits __asm__("$2");
		result = in;
		bits = ib;
		VU0_OP("qmtc2.ni %1, %0" : "=j"(f) : "r"(bits));
		result = vecSubZ(result, f);
	} else {
		register s128 gravity __asm__("vf4") = MB_FindGravity(referencePos, 0);
		register s128 vA_ __asm__("vf5");
		s128 ret;
		register s128 tmp __asm__("vf2");
		s128 tmp1;
		register s128 tmp2 __asm__("vf3");
		s128 sum;
		s128 lenSq[1];
		/* frame slot of the inlined setLength result: retail reserves it but never stores to it */
		vec4 lenRet[1];
		s128 acc;
		int itmp;
		tmp1 = vecOne();
		VU0_OP("vmul.xyzw %0, %1, %1" : "=j"(tmp2) : "j"(gravity));
		acc = accSum2Free(tmp2);
		tmp = vecFromBits(floatBits(magnitude));
		tmp1 = accAddZ(tmp1, tmp2, acc);
		vA_ = gravity; VU0_ASM("vrsqrt Q, %0x, %1x" : : "j"(tmp), "j"(tmp1));
		itmp = vecBits(tmp1);
		lenSq[0] = tmp1;
		if (itmp) {
			qWait();
			ret = vA_;
			ret = qScale3Free(ret);
		} else {
			ret = gravity;
			ret = vecClear3Free(ret);
		}
		sum = vecAdd3Free(in, ret);
		result = sum;
	}
	return result;
}

JUNK_ASM(func_0047AEA8,
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n");

/* Distance from v to center; with fromTop, the height below the cage-match top (100). */
static inline float sphericalDistance(s128 v, const vec4 &center, int fromTop)
{
	s128 lenSq[1];
	s128 res[1];
	s128 one;
	register s128 c __asm__("vf1");
	one = vecOne();
	register s128 len __asm__("vf1");
	s128 sq;
	s128 acc;
	float top, dist;
	c = center.v;
	VU0_OP("vsub.xyz %0, %0, %1" : "+j"(v) : "j"(c));
	sq = vecSquare(v);
	VU0_OP("vadday.x ACC, %1, %1y" : "=j"(acc) : "j"(sq));
	one = accAddZFree(one, sq, acc);
	VU0_ASM("vsqrt Q, %0x" : : "j"(one));
	lenSq[0] = one;
	VU0_ASM("vwaitq");
	VU0_ASM("vaddq.x %0, vf0, Q" : "=j"(len));
	if (fromTop) top = 100.0f;
	VU0_ASM("qmfc2.ni %0, %1" : "=r"(dist) : "j"(len));
	res[0] = len;
	if (fromTop) return top - dist;
	return dist;
}
float MB_SphericalHeight(vec4 pos) __asm__("MB_SphericalHeight");
GAME_SECTION(MB_SphericalHeight) float MB_SphericalHeight(vec4 pos)
{
	if (SphericalCageMatch) return sphericalDistance(pos.v, SphericalCenters[1], 1);
	return sphericalDistance(pos.v, SphericalCenters[0], 0);
}

GAME_SECTION(MB_AlignWithGravity) void MB_AlignWithGravity(mtx3 &rMtx, s128 gravity, mtx3 *adjMtx)
{
	register s128 g __asm__("vf1") = gravity;
	s128 tmp;
	long bits = (int)0xbf800000;
	tmp = vecFromBitsFree(bits);
	g = vecScale3Free(g, tmp);
	MB_AlignWithNormal(rMtx, g, adjMtx);
}

void FastMemCopy(void *, const void *, int) __asm__("FastMemCopy");

/* MB_AlignWithNormal is built from mobyutilAlignWithNormal.c. */

JUNK_ASM(func_0047B0F0,
	"\taddiu $29, $29, 0x40\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x70\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x60\n"
	"\tnop\n");

/* FXRegistrySystemInterface FXReg's stripXYZ, stripRGBA and stripST, declared with small-data sizes so GCC emits whole-address accesses (assembler macros), as retail does */
extern s128 *FXRegStripXYZ __asm__("FXReg");
extern int *FXRegStripRGBA __asm__("D_221274");
extern void *FXRegStripST __asm__("D_221278");
/* FXRegistrySystemInterface::quadSquareCoords[4] and quadBaseSTValues[8][4] */
extern s128 FXQuadSquareCoords[4] __asm__("D_3CFFF0");
/* declared with a small-data size so the row offset stays a separate add, as retail does; the table is [8][4] st_t */
extern char FXQuadBaseSTValuesLa[8] __asm__("D_3D0030");
extern s128 CameraGlowRows[] __asm__("Camera");
void SetBlendModeFX(void *, int, int, int) __asm__("SetBlendMode");
void DrawQuadFX(void *, int) __asm__("DrawQuad___dupe3");
void MB_DrawGlowFX(vec4 pos, int rgba, float scale, float pushForward) __asm__("MB_DrawGlowFX");

/* MB_DrawGlowFX is built from mobyutilDrawGlowFX.c. */

JUNK_ASM(func_0047B2D0,
	"\taddiu $29, $29, 0x20\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x20\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x30\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x20\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x20\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x70\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x1c0\n"
	"\tnop\n");

float MB_randRot() __asm__("MB_randRot");
void GetMobyBangleStats(MobyInstance *pMoby, int &bangle_bits, int &bangle_cnt) __asm__("GetMobyBangleStats");
MobyInstance *CS_SpawnChunk(MobyInstance *pParent, int type, int oClass, int bangle_num, vec4 pos, vec4f rot, vec4 vel, float rotSpeed_dps, float gravity_mps, char sound, int chunkTimer, bool ignoreCPU, int pvarSize, int flags) __asm__("CS_SpawnChunk");
int *MobyGetInterface(int oClass, int id) __asm__("MobyGetInterface");

typedef void (*cornFlame_t)(int count, MobyInstance **chunks, int percent, int a, int b, float scale, float c);

/* MB_BlowCorn is built from mobyutilBlowCorn.c. */

GAME_SAVE_GPR128_PRIMER(mobyutil_SaveGpr128Primer);
GAME_SECTION(MB_BlowFlamingCorn) void MB_BlowFlamingCorn(MobyInstance *pMoby, int cornMask, vec4 momentum, int flameMode, int flamePercent, float flameScale, float minXY_mps, float maxXY_mps, float minZ_mps, float maxZ_mps, unsigned char sound, float gravity, float rotSpeed, int chunkTimer, bool ignoreCPU, MobyInstance *pParent)
{
	TargetVars *tVars = MB_getTargetVars(pMoby);
	if (!tVars || tVars->morphoraySpecial != 2)
		MB_BlowCorn(pMoby, cornMask, momentum, minXY_mps, maxXY_mps, minZ_mps, maxZ_mps, sound, gravity, rotSpeed, chunkTimer, ignoreCPU, flameMode, flamePercent, flameScale, 0, 0, 1.0f, pParent, 0);
}

JUNK_ASM(func_0047B7E8,
	"\taddiu $29, $29, 0xb0\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x120\n"
	"\tnop\n");

GAME_SECTION(MB_SetTmode) int MB_SetTmode(int iPlayer, int mode, int msg)
{
	tTriMode *pEntry = &tri_mode[iPlayer];
	int state = 2;
	if (pEntry->mode == mode && pEntry->tag == msg) {
		if (msg) {
			Hero *pHero = GB_GetHeroFromPlayerIndex(iPlayer);
			if (pHero && pHero->isLocal) GUI_PrintPrompt(((HeroVtbl *)pHero->__vtable)->getPrompt(pHero), msg_string(msg));
		}
		pEntry->activeTimer = state;
		pEntry->tag = msg;
		return 2;
	}
	if (g_gameType == 0) {
		int i;
		for (i = 0; i < 10; i++) {
			if (i == iPlayer) continue;
			if (tri_mode[i].mode) return 0;
		}
	}
	if (!pEntry->mode) {
		if (msg) {
			Hero *pHero = GB_GetHeroFromPlayerIndex(iPlayer);
			if (pHero && pHero->isLocal) GUI_PrintPrompt(((HeroVtbl *)pHero->__vtable)->getPrompt(pHero), msg_string(msg));
		}
		pEntry->activeTimer = state;
		pEntry->mode = mode;
		pEntry->tag = msg;
		return 1;
	}
	return 0;
}

JUNK_ASM(func_0047B978,
	"\tsw $0, 0x8($4)\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x30\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x20\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x1d0\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x60\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x50\n"
	"\tnop\n"
	"\taddiu $29, $29, 0xe0\n"
	"\tnop\n"
	"\taddiu $29, $29, 0xf0\n"
	"\tnop\n");

GAME_SECTION(MB_SpawnInit) void MB_SpawnInit(moby *pMoby, moby *pParent)
{
	pMoby->drawn = 1;
	if (pParent) {
		pMoby->pParent = pParent;
		pMoby->updateDist = pParent->updateDist;
		pMoby->drawDist = pParent->drawDist;
		pMoby->pos = pParent->pos;
		*(vec4 *)&pMoby->rot = *(vec4 *)&pParent->rot;
		pMoby->lights = pParent->lights;
		PostUpdateMoby(pMoby);
	} else {
		*(unsigned char *)&pMoby->updateDist = 0xff;
		pMoby->drawDist = 0xff;
	}
}

JUNK_ASM(func_0047BA28,
	"\taddiu $29, $29, 0x30\n"
	"\tnop\n"
	"\tnop\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x30\n"
	"\tnop\n");

/* An area is the union of its cuboids, spheres, cylinders and paths, behind a bounding sphere. */
GAME_SECTION(MB_IsPntInArea) int MB_IsPntInArea(vec4 pnt, int area)
{
	Area *pArea;
	int i;
	if (area < 0 || area >= GameplayAreaList->cnt) return 0;
	if (!FastPointInSphere(pnt, GameplayAreaList->areas[area].bSphere)) return 0;
	pArea = &GameplayAreaList->areas[area];
	for (i = 0; i < pArea->num_cuboids; i++) {
		if (MB_IsPntInCuboid(pnt, pArea->cuboids[i], 0)) return 1;
	}
	for (i = 0; i < pArea->num_spheres; i++) {
		if (MB_IsPntInSphere(pnt, pArea->spheres[i], 0)) return 1;
	}
	for (i = 0; i < pArea->num_cylinders; i++) {
		if (MB_IsPntInCylinder(pnt, pArea->cylinders[i], 0)) return 1;
	}
	for (i = 0; i < pArea->num_paths; i++) {
		Path *pPath = Paths[pArea->paths[i]];
		if (PointInsideComplexPoly(*(vec4f *)&pnt, (vec4f *)(pPath + 1), pPath->nNodes)) return 1;
	}
	return 0;
}

GAME_SECTION(MB_GetBogeyVars) void *MB_GetBogeyVars(moby *pMoby)
{
	void *r;
	if (!pMoby || !pMoby->pVar || !(pMoby->modeBits & 0x20)) r = 0;
	else r = ((SubVars *)pMoby->pVar)->bVars;
	return r;
}

GAME_SECTION(MB_GetBogeyType) int MB_GetBogeyType(moby *pMoby)
{
	TargetVars *tVars = MB_getTargetVars(pMoby);
	if (tVars == 0) return 0;
	return tVars->bogeyType;
}

GAME_SECTION(MB_SetBogeyType) void MB_SetBogeyType(moby *pMoby, int type)
{
	TargetVars *tVars = MB_getTargetVars(pMoby);
	if (tVars) tVars->bogeyType = type;
}

JUNK_ASM(func_0047BC68,
	"\taddiu $29, $29, 0x20\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x90\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x20\n"
	"\tnop\n");

GAME_SECTION(MB_UnlockBogey) void MB_UnlockBogey(moby *pMoby)
{
	BogeyVars *bVars = (BogeyVars *)MB_GetBogeyVars(pMoby);
	if (bVars && bVars->pTarget && bVars->targetStatus == 2) {
		TargetVars *tVars;
		bVars->targetStatus = 1;
		tVars = MB_getTargetVars(bVars->pTarget);
		if (tVars) {
			int i;
			for (i = 0; i < 8; i++) {
				if (tVars->pTargettedByBogeys[i] == pMoby) tVars->pTargettedByBogeys[i] = 0;
			}
			tVars->curDifficultySlotted -= bVars->difficultyRating;
		}
	}
}

JUNK_ASM(func_0047BD18,
	"\taddiu $29, $29, 0x30\n"
	"\tnop\n"
	"\tsltiu $2, $2, 0x1\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x1c0\n"
	"\tnop\n"
	"\taddiu $29, $29, 0xb0\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x190\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x100\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x20\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x40\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x60\n"
	"\tnop\n"
	"\taddiu $29, $29, 0xc0\n"
	"\tnop\n"
	"\taddiu $29, $29, 0xf0\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x30\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x30\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x50\n"
	"\tnop\n"
	"\tsq $3, 0x70($6)\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n"
	"\tnop\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x20\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x40\n"
	"\tnop\n");

int MB_FastBsphereCheck(vec4 bSphere, float draw_dist, float *closestDistSqr) __asm__("MB_FastBsphereCheck");
GAME_SECTION(MB_FastBsphereCheck) int MB_FastBsphereCheck(vec4 bSphere, float draw_dist, float *closestDistSqr)
{
	int res;
	float best_dist;
	if (g_gameType != 0 || g_gameRules != 0) {
		int i;
		res = -1;
		best_dist = 1024.0f;
		for (i = 0; i < g_nwInfo.NumLocalPlayers; i++) {
			LocalHero *pHero = GB_GetLocalHeroFromSlot(i);
			if (pHero && pHero->camera) {
				float ret_dist;
				int r = FastBsphereCheck(bSphere, pHero->camera->bsMtx, draw_dist, ret_dist);
				if (r != -1) {
					if (res < r) res = r;
					if (ret_dist < best_dist) best_dist = ret_dist;
				}
			}
		}
		if (closestDistSqr) *closestDistSqr = best_dist * best_dist;
	} else {
		int hit = FastBsphereCheck(bSphere, draw_dist);
		best_dist = 1048576.0f;
		if (hit != -1) {
			mtx4 *m = &GameCamera[0].bsMtx;
			s128 a = bSphere.v;
			s128 b;
			s128 one;
			s128 acc;
			s128 ret[1];
			float d;
			one = vecOne();
			b = m->m_v3.v;
			a = vecSub3Free(a, b);
			a = vecSquareSelf(a);
			acc = accSum2Free(a);
			one = accAddZ(one, a, acc);
			d = vecLowFloat(one);
			ret[0] = one;
			if (d < best_dist) best_dist = d;
		}
		if (closestDistSqr) *closestDistSqr = best_dist;
		return hit;
	}
	return res;
}

GAME_SECTION(MB_PlaySoundsInSeq) void MB_PlaySoundsInSeq(moby *pMoby, int seq, unsigned short end_frame)
{
	MobyClass *pClass = pMoby->pClass;
	if (pClass && seq < pClass->seq_cnt) {
		MobySeq *pSeq = pClass->seqs[seq];
		if (pSeq->trigsCnt) {
			int i;
			SoundTrigger *pTrigger = (SoundTrigger *)pSeq->trigs;
			for (i = 0; i < pSeq->trigsCnt; i++) {
				if ((end_frame << 4) < pTrigger[i].frame) break;
				sound_MobyPlay(pTrigger[i].sound, 0, pMoby);
			}
		}
	}
}

GAME_SECTION(MB_GetCommandVars) void *MB_GetCommandVars(moby *pMoby)
{
	if (pMoby == 0 || pMoby->pVar == 0) return 0;
	if (!(pMoby->modeBits & 0x20)) return 0;
	return ((SubVars *)pMoby->pVar)->cmdVars;
}

JUNK_ASM(func_0047C050,
	"\taddiu $29, $29, 0x30\n"
	"\tnop\n");

GAME_SECTION(MB_InitializeCommandCache) void MB_InitializeCommandCache()
{
	if (!_CMD_CommandCacheInited) {
		moby **pp = _CMD_CommandCache;
		int index = 0;
		moby *pMoby;
		for (pMoby = MobyInstances; pMoby < MobyInstanceEnd; pMoby++) {
			if (MB_GetCommandVars(pMoby)) {
				*pp++ = pMoby;
				index++;
				if (index >= 0x100) break;
			}
		}
		_CMD_CommandCacheInited = 1;
		_CMD_CommandCacheSize = index;
	}
}

extern Cuboid *Cuboids __asm__("Cuboids");
void MB_DrawDestroyIcon(moby *pMoby) __asm__("MB_DrawDestroyIcon");
void SetIconTexture(void *, int, int) __asm__("SetIconTexture");

/* MB_DrawDestroyIcon is built from mobyutilDrawDestroyIcon.c. */

GAME_SECTION(MB_GetCommandName) char *MB_GetCommandName(unsigned int type)
{
	char *r;
	if (type >= 13) r = 0;
	else r = msg_string(CMD_CommandData[type].msgTag);
	return r;
}

JUNK_ASM(func_0047CE60,
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x20\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n");

typedef struct contextCommand {
	/* 0x00 */ int commandType;
	/* 0x04 */ moby *pMoby;
} contextCommand_t;

extern short *MobyGroupData[272] __asm__("MobyGroupData");
extern int MobyGroupCnt __asm__("MobyGroupCnt") GAME_GP_DATA;
extern vec4 ZeroVec __asm__("ZeroVec");

bool MB_FindVisibleContextCommand(contextCommand_t &, int, moby *) __asm__("MB_FindVisibleContextCommand");

/* MB_FindVisibleContextCommand is built from mobyutilFindVisibleContextCommand.c. */

GAME_SECTION(MB_IssueCommand) void MB_IssueCommand(vec4 target, int commandType, int playerNum)
{
	Bot_Communication *pBC;
	IssuedCommand *freeCommand;
	int timeLimit;
	MobyClass *pClass;
	int i;
	pBC = Bot_GetGlobalComm();
	if (pBC->isLocked || !pBC->initialized || !pBC->botActive) return;
	freeCommand = 0;
	for (i = 0; i < 8; i++) {
		IssuedCommand *p;
		timeLimit = CMD_CommandData[CMD_IssuedCommandBuffer[i].commandType].timeLimit;
		if ((CMD_IssuedCommandBuffer[i].pTaker == 0 && timeLimit > 0 && worldUpdateTimeLa[0] - CMD_IssuedCommandBuffer[i].timeIssued >= timeLimit) || worldUpdateTimeLa[0] < CMD_IssuedCommandBuffer[i].timeIssued) {
			CMD_IssuedCommandBuffer[i].pMoby = 0;
			CMD_IssuedCommandBuffer[i].commandType = 0;
			CMD_IssuedCommandBuffer[i].playerNum = -1;
			CMD_IssuedCommandBuffer[i].pTaker = 0;
			CMD_IssuedCommandBuffer[i].timeIssued = 0;
			CMD_IssuedCommandBuffer[i].spot = -1;
		}
		p = &CMD_IssuedCommandBuffer[i];
		if (p->commandType == 0) {
			freeCommand = p;
		} else {
			if (p->commandType == commandType && CMD_CommandData[commandType].isSingleton) return;
			if (freeCommand == 0) {
				freeCommand = p;
			} else if (freeCommand->commandType != 0 && CMD_IssuedCommandBuffer[i].timeIssued < freeCommand->timeIssued) {
				freeCommand = p;
			}
		}
	}
	freeCommand->commandType = commandType;
	freeCommand->playerNum = playerNum;
	freeCommand->pMoby = 0;
	freeCommand->timeIssued = worldUpdateTimeLa[0];
	freeCommand->spot = -1;
	if (CMD_CommandData[commandType].soundId >= 0) {
		pClass = MobyClasses[MobyClassLookup[0x268b]];
		sound_Play((SoundDef *)((char *)pClass->sound_defs + CMD_CommandData[commandType].soundId * 0x20), 0, 0, 0, 0x400);
	}
}

GAME_SECTION(MB_IssueCommand___dupe2) void MB_IssueCommand___dupe2(moby *pTarget, int playerNum)
{
	CommandVars *cVars;
	IssuedCommand *freeCommand;
	int timeLimit;
	MobyClass *pClass;
	int i;
	int type;
	IssuedCommand *q;
	if (Bot_GetGlobalComm()->isLocked) return;
	cVars = (CommandVars *)MB_GetCommandVars(pTarget);
	if (cVars == 0) return;
	freeCommand = 0;
	for (i = 0; i < 8; i++) {
		timeLimit = CMD_CommandData[CMD_IssuedCommandBuffer[i].commandType].timeLimit;
		if ((CMD_IssuedCommandBuffer[i].pTaker == 0 && timeLimit > 0 && worldUpdateTimeLa[0] - CMD_IssuedCommandBuffer[i].timeIssued >= timeLimit) || worldUpdateTimeLa[0] < CMD_IssuedCommandBuffer[i].timeIssued) {
			CMD_IssuedCommandBuffer[i].pMoby = 0;
			CMD_IssuedCommandBuffer[i].commandType = 0;
			CMD_IssuedCommandBuffer[i].playerNum = -1;
			CMD_IssuedCommandBuffer[i].pTaker = 0;
			CMD_IssuedCommandBuffer[i].timeIssued = 0;
			CMD_IssuedCommandBuffer[i].spot = -1;
		}
		q = &CMD_IssuedCommandBuffer[i];
		if (q->commandType == 0) {
			freeCommand = q;
		} else {
			if (q->commandType == cVars->commandType && CMD_CommandData[q->commandType].isSingleton && CMD_IssuedCommandBuffer[i].pMoby == pTarget) return;
			if (freeCommand == 0) {
				freeCommand = &CMD_IssuedCommandBuffer[i];
			} else if (freeCommand->commandType != 0 && CMD_IssuedCommandBuffer[i].timeIssued < freeCommand->timeIssued) {
				freeCommand = &CMD_IssuedCommandBuffer[i];
			}
		}
	}
	type = cVars->commandType;
	freeCommand->playerNum = playerNum;
	freeCommand->commandType = type;
	freeCommand->pMoby = pTarget;
	freeCommand->timeIssued = worldUpdateTimeLa[0];
	freeCommand->pTaker = 0;
	freeCommand->spot = cVars->spot;
	MB_StartColorFlash(pTarget, 2, CMD_CommandData[type].color, 0);
	if (CMD_CommandData[freeCommand->commandType].soundId >= 0) {
		pClass = MobyClasses[MobyClassLookup[0x268b]];
		sound_Play((SoundDef *)((char *)pClass->sound_defs + CMD_CommandData[freeCommand->commandType].soundId * 0x20), 0, 0, 0, 0x400);
	}
}

JUNK_ASM(func_0047D240,
	"\tsw $4, 0x10($2)\n"
	"\tnop\n"
	"\tnop\n"
	"\tnop\n");

GAME_SECTION(Bot_GetAbilityDef) BotAbility *Bot_GetAbilityDef(unsigned int a)
{
	BotAbility *r;
	if (a > 0x10) r = 0;
	else r = &Bot_AbilityDefinitions[a];
	return r;
}

GAME_SECTION(Bot_HasAbility) unsigned char Bot_HasAbility(int a)
{
	return Bot_GetGlobalComm()->botAbilities[a];
}

GAME_SECTION(Bot_HasCommandAbility) unsigned char Bot_HasCommandAbility(unsigned int cmd)
{
	switch (cmd) {
	case 1:
	case 2:
	case 3:
	case 7:
	case 8:
	case 9:
	case 10:
		return 1;
	case 4:
		return Bot_HasAbility(6);
	case 5:
		return Bot_HasAbility(7);
	case 6:
		return Bot_HasAbility(9);
	case 11:
		return Bot_HasAbility(8);
	case 12: {
		unsigned char r = 0;
		if (Bot_HasAbility(4) || Bot_HasAbility(5)) r = 1;
		return r;
	}
	case 0:
	case 13:
	default:
		return 0;
	}
}

GAME_SECTION(Bot_GrantAbility) void Bot_GrantAbility(int a)
{
	Bot_GetGlobalComm()->botAbilities[a] = 1;
	BotSave.botUpgrades[a] = 1;
}

GAME_SECTION(Bot_GrantPaintjob) void Bot_GrantPaintjob(unsigned int paintjob, int setAsCurrent)
{
	if (paintjob < 11) {
		BotSave.botPaintjobs[paintjob] = 1;
		if (setAsCurrent && paintjob != BotSave.curBotPaintJob[0]) {
			BotSave.curBotPaintJob[0] = paintjob;
			BotSave.curBotPaintJob[1] = paintjob;
			LoadBotTextures(paintjob);
		}
	}
}

GAME_SECTION(Bot_HasPaintjob) bool Bot_HasPaintjob(unsigned int paintjob)
{
	if (paintjob < 11) return BotSave.botPaintjobs[paintjob] != 0;
	return false;
}

GAME_SECTION(Bot_GetCurrentPaintjob) int Bot_GetCurrentPaintjob(unsigned int botNum)
{
	if (botNum < 2) return BotSave.curBotPaintJob[botNum];
	return 0;
}

GAME_SECTION(Bot_GrantHead) void Bot_GrantHead(unsigned int headNum, int setAsCurrent)
{
	if (headNum < 8) {
		BotSave.botHeads[headNum] = 1;
		if (setAsCurrent & 1) BotSave.curBotHead[0] = headNum;
		if (setAsCurrent & 2) BotSave.curBotHead[1] = headNum;
	}
}

GAME_SECTION(Bot_HasHead) bool Bot_HasHead(unsigned int headNum)
{
	if (headNum < 8) return BotSave.botHeads[headNum] != 0;
	return false;
}

GAME_SECTION(Bot_GetCurrentHead) int Bot_GetCurrentHead(unsigned int botNum)
{
	unsigned char c = CheatsActivated[0];
	if (c) return c + 4;
	if (botNum < 2) return BotSave.curBotHead[botNum];
	return 0;
}

GAME_SECTION(Bot_GetGlobalComm) Bot_Communication *Bot_GetGlobalComm()
{
	if (!Bot_Comm_Instance.initialized) Bot_ResetGlobalComm();
	return &Bot_Comm_Instance;
}

void GUI_SetHudPanelVisibility(int, int, bool) __asm__("GUI_SetHudPanelVisibility");
void Bot_ResetGlobalComm() __asm__("Bot_ResetGlobalComm");
/* Bot_ResetGlobalComm is built from mobyutilBotResetGlobalComm.c. */

JUNK_ASM(func_0047D6A8,
	"\tsb $4, 0x1($2)\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x70\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x150\n"
	"\tnop\n");

typedef struct shadowVolume {
	/* 0x00 */ s128 a;
	/* 0x10 */ s128 b;
} shadowVolume_t;

int GetMobyShadowVolumes(MobyInstance *pMoby, vec4 *pVolumes) __asm__("GetMobyShadowVolumes");

float MB_GetShadowSurface(MobyInstance *pMoby) __asm__("MB_GetShadowSurface");
/* MB_GetShadowSurface is built from mobyutilGetShadowSurface.c. */

s128 MB_GetRandomShadowSurfacePoint(moby *pMoby, int shadowMask) __asm__("MB_GetRandomShadowSurfacePoint");

int MB_GetRandomShadowPoints(moby *pMoby, vec4 *points, int numPoints, int shadowMask) __asm__("MB_GetRandomShadowPoints");

/* Fills points[] with numPoints random points inside the moby's shadow volumes picked by shadowMask,
   weighted by volume: spheres, or capsules (two half-sphere caps and the tapered side between them).
   Without usable volumes, fills them with points in the moby's bounding sphere and returns 0. */
/* MB_GetRandomShadowPoints is built from mobyutilGetRandomShadowPoints.c. */

/* A random point on the surface of the moby's shadow volumes picked by shadowMask, weighted by area:
   spheres, or capsules (two end caps and the tapered side between them). Falls back to a point in
   the moby's bounding sphere. */
/* MB_GetRandomShadowSurfacePoint is built from mobyutilGetRandomShadowSurfacePoint.c. */

int MB_GetRandomShadowSurfacePoints(moby *pMoby, vec4 *points, int numPoints, int shadowMask) __asm__("MB_GetRandomShadowSurfacePoints");

/* Fills points[] with numPoints random points on the surface of the moby's shadow volumes picked by
   shadowMask, weighted by area (see MB_GetRandomShadowSurfacePoint). Without usable volumes, fills
   them with points in the moby's bounding sphere and returns 0. */
/* MB_GetRandomShadowSurfacePoints is built from mobyutilGetRandomShadowSurfacePoints.c. */

JUNK_ASM(func_0047EB40,
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n");

GAME_SECTION(MB_HeroOnlyCollOff) void MB_HeroOnlyCollOff()
{
}

GAME_SECTION(MB_HeroOnlyCollOn) void MB_HeroOnlyCollOn()
{
}

GAME_SECTION(MB_SetMobyTeamTex) void MB_SetMobyTeamTex(moby *pMoby, int iTeam)
{
	if (pMoby->pClass && pMoby->pClass->team_texs) {
		unsigned short b = (pMoby->modeBits2 | 0x8000) & 0x87ff;
		pMoby->modeBits2 = b;
		if (iTeam == 10) {
			pMoby->modeBits2 = b | 0x5000;
			return;
		}
		pMoby->modeBits2 = b | (iTeam << 11);
	}
}

JUNK_ASM(func_0047EBB0,
	"\taddiu $29, $29, 0x50\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x30\n"
	"\tnop\n");

GAME_SECTION(MB_SelectRespawnNode) void MB_SelectRespawnNode(int iPlayer, MobyInstance *pMobyDest, void *pUserData)
{
	LocalHero *pHero = GB_GetLocalHeroFromSlot(iPlayer);
	if (pHero && pMobyDest && pHero->state != 0x66) pHero->pRespawnDest = pMobyDest;
}

GAME_SECTION(MB_ValidateRespawnNode) bool MB_ValidateRespawnNode(int iPlayer, MobyInstance *pMobyDest, void *pUserData)
{
	bool ret = false;
	int playerTeam;
	LocalHero *pLocalHero;
	if (!pMobyDest || !(pLocalHero = GB_GetLocalHeroFromSlot(iPlayer))) return false;
	playerTeam = pLocalHero->mpTeam;
	if (pMobyDest->oClass == 0x2075) {
		int team = *((unsigned char *)pMobyDest->pVar + 0x2e4);
		ret = team == playerTeam;
	}
	return ret;
}

GAME_SECTION(MB_NumValidRespawnNodes) int MB_NumValidRespawnNodes(int iPlayer)
{
	int n = 0;
	LocalHero *pLocalHero = GB_GetLocalHeroFromSlot(iPlayer);
	if (!pLocalHero) return 0;
	if ((unsigned int)pLocalHero->mpTeam < 10) n = g_GameControllerData.teamStats.numNodesOwned[pLocalHero->mpTeam];
	return n;
}

GAME_SECTION(MB_GhostMe) void MB_GhostMe(moby *pMoby)
{
	pMoby->alpha = 0x40;
	pMoby->modeBits2 |= 8;
	SetMobyLights(pMoby, 0xff707070, 0xf, 0xf, 0);
}

GAME_SECTION(MB_Level99ColorTimeBased) int MB_Level99ColorTimeBased(int alpha)
{
	int color;
	float t = (float)(worldUpdateTime % 150) / 150.0f;
	if (t < 0.333f) color = FastTweenColor(0x804020, 0x208040, t * 3.0f);
	else if (t < 0.667f) color = FastTweenColor(0x208040, 0x402080, (t - 0.333f) * 3.0f);
	else color = FastTweenColor(0x402080, 0x804020, (t - 0.667f) * 3.0f);
	color &= 0xffffff;
	return color | (alpha << 24);
}

GAME_SECTION(MB_GetXPBundle) int MB_GetXPBundle(moby *pMoby)
{
	int empty = -1;
	int i;
	for (i = 0; i < 3; i++) {
		if (MB_xpBundle[i].pMoby == 0) empty = i;
		if (MB_xpBundle[i].pMoby == pMoby) return i;
	}
	if (empty >= 0) {
		FastMemSet(&MB_xpBundle[empty], 0, 0x54);
		MB_xpBundle[empty].pMoby = pMoby;
		return empty;
	}
	return -1;
}

JUNK_ASM(func_0047EEA8,
	"\taddiu $29, $29, 0x50\n"
	"\tnop\n"
	"\tsw $3, 0x0($28)\n"
	"\tnop\n"
	"\taddiu $29, $29, 0xe0\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x20\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x30\n"
	"\tnop\n"
	"\taddiu $29, $29, 0xd0\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x70\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x860\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x60\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x90\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x20\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x70\n"
	"\tnop\n"
	"\taddiu $29, $29, 0xb0\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n"
	"\tnop\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x70\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x90\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x50\n"
	"\tnop\n");

/* Up to maxPoints random points inside the moby's enabled collision prims (those in primMask), about
   pointDensity per unit of volume, each prim picked in proportion to its volume. */
/* MB_randPrimPoints is built from mobyutilrandPrimPoints.c. */

/* Rank targetable mobys by angle and distance, test visibility and put the selected target first. */
/* MB_autoTarget3D is built from mobyutilautoTarget3D.c. */
