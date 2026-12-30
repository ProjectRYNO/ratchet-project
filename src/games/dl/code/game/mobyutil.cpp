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
/* Not byte-exact yet: 15 instruction words differ from retail (register allocation/scheduling only). */
GAME_SECTION(MB_SpawnBolts) int MB_SpawnBolts(moby *pMoby, int bolts, int mobyCountMax)
{
	int index;
	int extraOClass;
	int extraValue;
	int value;
	vec4 pos;
	s128 scale = vecFromBitsFree(0x3a800000);
	pos.v = *(s128 *)&pMoby->bSphere;
	pos.v = vecScale3Free(pos.v, scale);
	index = 0;
	if (mobyCountMax != 0 && bolts > 0) {
		BoltInfo *p = SpawnBoltInfo;
		do {
			if (p->value < bolts || (bolts == p->value && mobyCountMax == 1 && index != 9)) {
				bolts -= p->value;
				mobyCountMax--;
				M9450_SpawnMoby(p->value, p->oClass, pos);
			} else {
				p++;
				index++;
			}
		} while (mobyCountMax != 0 && bolts > 0 && index < 10);
	}
	extraOClass = SpawnBoltInfo[9].oClass;
	extraValue = SpawnBoltInfo[9].value;
	while (mobyCountMax != 0) {
		bolts -= extraValue;
		M9450_SpawnMoby(extraValue, extraOClass, pos);
		mobyCountMax--;
	}
	return bolts;
}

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
/* Not byte-exact yet: 37 instruction words differ from retail (register allocation, scheduling and branch layout only). */
GAME_SECTION(MB_CubicInterpVec) s128 MB_CubicInterpVec(s128 p1, s128 p2, s128 c1, s128 c2, float alpha)
{
	if (alpha == 0.0f) return p1;
	if (alpha == 1.0f) return p2;
	float a2 = alpha * alpha;
	float a3 = a2 * alpha;
	s128 a = vecSub3Free(c2, p2);
	s128 b = vecSub3Free(p2, c1);
	s128 c = vecSub3Free(c1, p1);
	s128 d = vecSub3Free(a, c);
	s128 t;
	t = vecFromBitsFree(*(int *)&a2);
	d = vecScale3Free(d, t);
	t = vecFromBitsFree(*(int *)&a3);
	a = vecScale3Free(a, t);
	a = vecAdd3Free(a, d);
	t = vecFromBitsFree(*(int *)&alpha);
	b = vecScale3Free(b, t);
	a = vecAdd3Free(a, b);
	a = vecAdd3Free(a, p1);
	float w_ = 0.0f;
	int _tmp1 = *(int *)&w_;
	long _tmp2 = (long)_tmp1 << 32;
	s128 tmp;
	MMI_OP("pcpyld %0, %1, $0" : "=r"(tmp) : "r"(_tmp2));
	a = vecCopyWFree(a, tmp);
	return a;
}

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

static inline float vecZFloatV(s128 v)
{
	float res;
	s128 t;
	MMI_ASM("pextuw %1, $0, %2\n\tmtc1 %1, %0" : "=f"(res), "=&r"(t) : "r"(v));
	return res;
}
static inline float fastMaxV(float a, float b)
{
	float res;
	__asm__ __volatile__("max.s %0, %1, %2" : "=f"(res) : "f"(a), "f"(b));
	return res;
}
int CollLine_Fix(vec4 *start, vec4 *end, int flags, moby *pIgnore, void *pOut) __asm__("CollLine_Fix");
extern COLLOUTPUT CollOutput __asm__("CollOutput");
/* Not byte-exact yet: 21 instruction words differ from retail (register allocation/scheduling only). */
GAME_SECTION(GetGroundZ) float GetGroundZ(s128 pos, int flags, float up, moby *pIgnore, float down)
{
	s128 end[1];
	s128 start[1];
	s128 e;
	s128 s;
	float lo;
	float *ip;
	s128 p = vecFromBitsFree(pos);
	lo = fastMax(vecZFloat(pos) - down, 0.01f);
	end[0] = p;
	e = vecCopyFree(p);
	start[0] = p;
	{
		register int ib __asm__("$2") = floatBits(up);
		register long bits __asm__("$3");
		bits = ib;
		s128 f;
		VU0_OP("qmtc2.ni %1, %0" : "=j"(f) : "r"(bits));
		s = vecAddZFree(p, f);
	}
	start[0] = s;
	{
		register int ib __asm__("$3") = floatBits(lo);
		register long bits __asm__("$2");
		bits = ib;
		s128 f;
		VU0_ASM("qmtc2.ni %1, %0" : "=j"(f) : "r"(bits));
		e = vecSetZ(e, f);
	}
	end[0] = e;
	if (CollLine_Fix((vec4 *)start, (vec4 *)end, flags | 2, pIgnore, 0)) {
		ip = (float *)&CollOutput.ip;
		__asm__("" : "+r"(ip));
		return ip[2];
	}
	return 0.0f;
}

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
/* Not byte-exact yet: 5 instruction words differ from retail (register allocation/scheduling only). */
GAME_SECTION(SegmentIntersect2D) int SegmentIntersect2D(vec4 p1, vec4 p2, vec4 p3, vec4 p4, float *t)
{
	float alpha;
	float beta;
	float denom;
	vec4f a;
	vec4f b;
	vec4f c;
	float f;
	register float eps __asm__("$f3") = 0.0001f;
	{
		register s128 v3 __asm__("vf4") = p3.v;
		register s128 v1 __asm__("vf3") = p1.v;
		register s128 vb __asm__("vf1");
		VU0_OP("vmove.xyzw %0, %1" : "=j"(vb) : "j"(v3));
		register s128 va __asm__("vf2") = p2.v;
		register s128 v4 __asm__("vf5") = p4.v;
		VU0_OP("vsub.xyz %0, %0, %1" : "+j"(va) : "j"(v1));
		VU0_OP("vsub.xyz %0, %0, %1" : "+j"(vb) : "j"(v4));
		*(s128 *)&a = va;
		*(s128 *)&b = vb;
		VU0_OP("vsub.xyz %0, %0, %1" : "+j"(v1) : "j"(v3));
		*(s128 *)&c = v1;
	}
	register float ay __asm__("$f9") = a.y;
	register float bx __asm__("$f7") = b.x;
	register float ax __asm__("$f8") = a.x;
	register float by __asm__("$f5") = b.y;
	register float d __asm__("$f4");
	{
		register float p __asm__("$f2") = ay * bx;
		register float q __asm__("$f1") = ax * by;
		d = p - q;
	}
	{
		register float ab __asm__("$f0") = fastAbs(d);
		if (ab < eps) return 0;
	}
	{
		register float cx __asm__("$f1") = c.x;
		register float cy __asm__("$f0") = c.y;
		register float one __asm__("$f6") = 1.0f;
		register float inv __asm__("$f4") = one / d;
		register float p __asm__("$f3") = by * cx;
		register float q __asm__("$f2") = bx * cy;
		register float al __asm__("$f2") = (p - q) * inv;
		alpha = al;
		*t = alpha;
		register float be __asm__("$f0") = (ax * cy - ay * cx) * inv;
		beta = be;
		if (alpha <= 0.0f) return 0;
		if (one <= alpha) return 0;
		if (beta <= 0.0f) return 0;
		if (one <= beta) return 0;
	}
	return 1;
}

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

/* Not byte-exact yet: 22 instruction words differ from retail (register allocation/scheduling only). */
GAME_SECTION(DamageSphereAtPos) int DamageSphereAtPos(MobyInstance *pMoby, vec4 pos, float radius, int damageType, float damageHp, float momentumScale, int damageClass, int damageStrength, int collFlags)
{
	s128 tmp[2];
	COLL_DAM_IN damIn;
	register s128 m __asm__("vf1");
	if (pMoby->modeBits & 0x100) {
		register s128 v0 __asm__("vf5") = pMoby->rMtx.m_v0.v;
		register s128 one __asm__("vf1");
		register s128 d __asm__("vf4");
		register s128 sq __asm__("vf2");
		register s128 num __asm__("vf3");
		s128 acc;
		int ret;
		one = vecOneFree();
		{
			register s32 bits __asm__("$2");
			__asm__ __volatile__("mfc1 %0, %1" : "=r"(bits) : "f"(0.25f));
			num = vecFromBitsFree(bits);
			VU0_OP("vmove.xyzw %0, %1" : "=j"(d) : "j"(v0));
		}
		sq = vecSquareNewFree(d);
		VU0_OP("vadday.x ACC, %1, %1y" : "=j"(acc) : "j"(sq));
		VU0_OP("vmaddz.x %0, %0, %1z" : "+j"(one) : "j"(sq), "j"(acc));
		qRsqrt(num, one);
		ret = vecBits(one);
		tmp[0] = one;
		if (ret) {
			qWait();
			VU0_OP("vmove.xyzw %0, %1" : "=j"(d) : "j"(v0));
			d = qScale3(d);
		} else {
			d = vecClear3Free(d);
		}
		m = pMoby->rMtx.m_v0.v;
		d = vecAdd3(d, m);
		m = d;
	} else {
		register s128 zw __asm__("$3");
		register s128 a __asm__("vf15");
		register s128 sc __asm__("$5");
		float *sincos = (float *)tmp;
		register int oneBits __asm__("$4");
		{
			register s128 bits __asm__("$5");
			FLOAT_BITS_REG(bits, pMoby->rot.z);
			a = bits;
		}
		MMI_OP("addiu $4, $0, 0\n\taddiu $2, $0, 0\n\tpextlw %0, $4, $2" : "=r"(zw) : : "$2", "$4");
		/* the $6 clobber keeps damageType in $10 across the branch, as retail does */
		VU0_OP("vcallms %2\n\tqmfc2.i %0, %1" : "=r"(sc), "+j"(a) : "i"(VU0_SIN_COS) : "$6");
		oneBits = 0x3f800000;
		{
			s128 ry;
			register s128 xy __asm__("$2");
			register float sn __asm__("$f0");
			register float cs __asm__("$f1");
			sn = vecLowFloat(sc);
			ry = wordsYzx(sc);
			cs = vecLowFloat(ry);
			{
				register int by __asm__("$7") = floatBits(sn);
				register int bx __asm__("$8") = floatBits(cs);
				VU0_OP("pextlw %0, %1, %2" : "=r"(xy) : "r"(by), "r"(bx));
			}
			sincos[0] = sn;
			sincos[1] = cs;
			{
				register s128 dir __asm__("vf2");
				MMI_OP("pcpyld %0, %0, %1" : "+r"(zw) : "r"(xy));
				dir = vecFromBitsFree(zw);
				register s128 oneV __asm__("vf2");
				VU0_OP("vmove.xyz %0, %1" : "=j"(m) : "j"(dir));
				oneV = vecFromBitsFree(oneBits);
				VU0_OP("vaddx.z %0, vf0, %1x" : "+j"(m) : "j"(oneV));
			}
		}
	}
	{
		register long zero __asm__("$0");
		register s32 raw __asm__("$2");
		register s128 sc __asm__("vf2");
		register s128 wv __asm__("vf2");
		vec4 momentum;
		FLOAT_BITS_REG(raw, momentumScale);
		{
			register long bits __asm__("$3") = raw + zero;
			sc = vecFromBitsFree(bits);
		}
		VU0_OP("vmulx.xyz %0, %0, %1x" : "+j"(m) : "j"(sc));
		{
			register int wsrc __asm__("$4") = 0x45afdf66;
			register long wbits __asm__("$2");
			MMI_OP("dsll32 %0, %1, 0" : "=r"(wbits) : "r"(wsrc));
			register s128 q __asm__("$2");
			MMI_OP("pcpyld %0, %1, $0" : "=r"(q) : "r"(wbits));
			wv = vecFromBitsFree(q);
		}
		m = vecCopyWFree(m, wv);
		momentum.v = m;
		SetCollDamIn(damIn, pMoby, damageType, damageHp, momentum);
	}
	damIn.damageIndex = pMoby->oClass;
	damIn.damageClass = damageClass;
	damIn.damageStrength = damageStrength;
	return CollMobysSphere_Fix(pos, radius, collFlags, pMoby, &damIn);
}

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
/* Not byte-exact yet: 50 instruction words differ from retail (register allocation/scheduling only). */
GAME_SECTION(CollDamageMobyDirect___dupe2) void CollDamageMobyDirect___dupe2(MobyInstance *pMoby, MobyInstance *pDamager, int damageFlags, float damageHp, s128 ip, s128 momentum)
{
	s128 lenSq[1];
	s128 len[1];
	register s128 m __asm__("vf3");
	VU0_OP("qmtc2.ni %1, %0" : "=j"(m) : "r"(momentum));
	int next = CollOutput.damage_next;
	int prevFlags = 0;
	if (pMoby->collDamage != 0xff) {
		COLL_DAM_OUT *d = &CollDamage[pMoby->collDamage];
		if (d->pMoby == pMoby) {
			if (damageHp < d->damageHp) {
				d->damageFlags |= damageFlags;
				return;
			}
			prevFlags = d->damageFlags;
		}
	}
	register s128 sq __asm__("vf2") = vecSquareNewFree(m);
	register s128 one __asm__("vf1");
	VU0_OP("vmaxw.xyzw %0, vf0, vf0w" : "=j"(one));
	s128 acc = accSum2Free(sq);
	VU0_OP("vmaddz.x %0, %0, %1z" : "+j"(one) : "j"(sq), "j"(acc));
	CollDamage[next].damageFlags = damageFlags | prevFlags;
	s128 qtok;
	VU0_OP("vsqrt Q, %1x" : "=j"(qtok) : "j"(one));
	CollDamage[next].pDamager = pDamager;
	CollDamage[next].damageHeroHp = damageHp;
	CollDamage[next].shotUID = 0;
	CollDamage[next].damageClass = 0;
	CollDamage[next].pMoby = pMoby;
	CollDamage[next].damageHp = damageHp;
	lenSq[0] = one;
	qWait();
	register s128 l __asm__("vf1");
	VU0_ASM("vaddq.x %0, vf0, Q" : "=j"(l) : "j"(qtok));
	float f = vecXFloat(l);
	len[0] = l;
	if (0.0001f < f)
		CollDamage[next].flags = 1;
	else
		CollDamage[next].flags = 0;
	CollDamage[next].ip.v = ip;
	CollDamage[next].momentum.v = m;
	pMoby->collDamage = next;
	CollOutput.damage_next = (next + 1) & 0x3f;
}

JUNK_ASM(func_004746C0,
	"\taddiu $29, $29, 0xa0\n"
	"\tnop\n");

extern int WaterTileCnt __asm__("WaterTileCnt");
extern int WaterPlaneActive __asm__("WaterPlaneActive");
extern vec4 WaterPlaneBounds __asm__("WaterPlaneBounds");
int WaterTile_GetHeight(float x, float y, float z, float *height, vec4 *normal) __asm__("WaterTile_GetHeight");
static inline bool cwhInside(float d, float r)
{
	return d < r;
}
float CollWaterHeight(vec4 pos, vec4 *normal) __asm__("CollWaterHeight");
/* Not byte-exact yet: 57 instruction words differ from retail (register allocation/scheduling only). */
GAME_SECTION(CollWaterHeight) float CollWaterHeight(vec4 pos, vec4 *normal)
{
	s128 tmp[2];
	register s128 p __asm__("$16");
	MMI_OP("por %0, $0, %1" : "=r"(p) : "r"(pos.v));
	if (WaterTileCnt) {
		float height = vecZFloat(p);
		if (WaterTile_GetHeight(vecXFloat(p), vecYFloat(p), height, &height, normal))
			return height;
	}
	if (WaterPlaneActive) {
		vec4f *b = (vec4f *)&WaterPlaneBounds;
		s128 bv = WaterPlaneBounds.v;
		register s128 pv __asm__("vf1") = p;
		if (fastAbs(vecZFloat(p) - vecZFloat(bv)) < 0.5f) {
			register s128 bb __asm__("vf2") = bv;
			VU0_OP("vsub.xyz %0, %0, %1" : "+j"(pv) : "j"(bb));
			VU0_OP("vmul.xyzw %0, %0, %0" : "+j"(pv));
			VU0_OP("vaddy.x %0, %0, %0y" : "+j"(pv));
			qSqrt(pv);
			((volatile s128 *)tmp)[0] = pv;
			qWait();
			register s128 l __asm__("vf1");
			VU0_ASM("vaddq.x %0, vf0, Q" : "=j"(l));
			float r = b->w;
			float d = vecXFloat(l);
			((volatile s128 *)tmp)[1] = l;
			if (cwhInside(d, r)) {
				if (normal) {
					register s128 u __asm__("vf1");
					VU0_OP("vmr32.xyzw %0, vf0" : "=j"(u));
					normal->v = u;
					((volatile s128 *)tmp)[0] = u;
				}
				return b->z;
			}
		}
	}
	if (normal) {
		register s128 u __asm__("vf1");
		VU0_OP("vmr32.xyzw %0, vf0" : "=j"(u));
		normal->v = u;
		((volatile s128 *)tmp)[0] = u;
	}
	return vecZFloat(p);
}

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

/* |a - b| over xyz. */
static inline float cmsDist(s128 a, s128 b, s128 one)
{
	s128 t = vecSub3(a, b);
	VU0_OP("vmul.xyzw %0, %0, %0\n\tvadday.x ACC, %0, %0y\n\tvmaddz.x %0, %1, %0z" : "+j"(t) : "j"(one));
	qSqrt(t);
	return vecXFloat(vecToGprFree(qWaitRead()));
}

/* CollOutput.normal normalized, or zeroed when it has no length. */
static inline void cmsNormalizeHit(s128 one)
{
	s128 n = CollOutput.normal.v;
	s128 sq;
	VU0_OP("vmul.xyzw %0, %1, %1\n\tvadday.x ACC, %0, %0y\n\tvmaddz.x %0, %2, %0z" : "=&j"(sq) : "j"(n), "j"(one));
	qInvSqrt(sq);
	if (vecBits(sq)) {
		qWait();
		n = qScale3Free(n);
	} else {
		n = vecZero3Free();
	}
	CollOutput.normal.v = n;
}

/* Sweeps a sphere of radius from p0 to p1; returns the hit fraction (1 when clear) and backs CollOutput.ip off the surface. */
/* Not byte-exact yet: 248 instruction words differ from retail (register allocation/scheduling only). */
GAME_SECTION(CollMovingSphere) float CollMovingSphere(vec4 p0, vec4 p1, float radius, int flags, moby *pSkip)
{
	s128 one = vecOneFree();
	vec4 mid;
	float segLen;
	float best_t;
	int poly_cnt;
	int movingHero = (flags >> 16) & 1;
	int movingCamera = (flags >> 17) & 1;
	float brad;

	mid.v = vecScale3(vecAdd3(p0.v, p1.v), vecFromBits(floatBits(0.5f)));
	segLen = cmsDist(p0.v, p1.v, one);
	CollPolyList = (vec4 *)(vu1_DmaBuffers[vu1_bufId] + vu1_bufSize - 0x8000);
	brad = radius + segLen * 0.5f;
	best_t = 1.0f;
	if ((char *)CollPolyList < vu1_bufPtr + 0x1000) {
		VU1_syncChain(1);
		CollPolyList = (vec4 *)(vu1_DmaBuffers[1 - vu1_bufId] + vu1_bufSize - 0x8000);
	}
	poly_cnt = CollSphere_Fix(&mid, (flags & 0x2fb7) | 0x1040, pSkip, brad);
	if (movingHero) {
		int hero_poly_cnt = CollHeroSphere(&mid, CollPolyList, brad);
		poly_cnt += hero_poly_cnt;
		CollPolyList -= hero_poly_cnt * 4;
	}
	if (movingCamera) {
		int cam_poly_cnt = CollCameraSphere(&mid, CollPolyList, brad);
		poly_cnt += cam_poly_cnt;
		CollPolyList -= cam_poly_cnt * 4;
	}
	if (poly_cnt) {
		vec4 *ptri;
		CollOutput.normal.v = 0;
		if (CollLineTriListOfs(&p0, &p1, poly_cnt, radius)) {
			best_t = cmsDist(CollOutput.ip.v, p0.v, one) / segLen;
			cmsNormalizeHit(one);
		}
		for (ptri = CollPolyList; poly_cnt > 0; poly_cnt--, ptri += 4) {
			if (CollMovingSphereVsTri(&p0, &p1, ptri, radius, best_t)) {
				best_t = cmsDist(CollOutput.ip.v, p0.v, one) / segLen;
				cmsNormalizeHit(one);
			}
		}
	}
	if (best_t < 1.0f) {
		s128 hitPos = CollOutput.ip.v;
		CollOutput.ip.v = vecAdd3(vecScale3(CollOutput.normal.v, vecFromBits(floatBits(-radius))), hitPos);
		CollOutput.push.v = hitPos;
		if ((void *)CollOutput.pMoby == CollOutput.grid)
			CollOutput.pMoby = 0;
	}
	return best_t;
}

extern int LameShadowCnt __asm__("LameShadowCnt");
extern s128 LameShadows[32][2] __asm__("LameShadows");
int CollHotspot(void) __asm__("CollHotspot");
/* CollOutput.normal, addressed directly (lui/addiu of CollOutput + 0x40). */
extern s128 CollOutputNormal __asm__("CollOutputNormal");
void MB_RegisterLameShadow(moby *pMoby, float size, float groundZ) __asm__("MB_RegisterLameShadow");
/* Not byte-exact yet: 31 instruction words differ from retail (register allocation/scheduling only). */
GAME_SECTION(MB_RegisterLameShadow) void MB_RegisterLameShadow(moby *pMoby, float size, float groundZ)
{
	float height;
	float scale;
	if (pMoby->drawn && LameShadowCnt < 0x20) {
		float gz0 = groundZ;
		LameShadows[LameShadowCnt][0] = pMoby->pos.v;
		if (gz0 <= 0.0f)
			gz0 = GetGroundZ(pMoby->pos.v, 0, 0.5f, 0, 32.0f);
		if (CollHotspot()) {
			s128 *pShadow = LameShadows[LameShadowCnt];
			{
				float gz = gz0 + 0.025f;
				register s128 v __asm__("vf1") = pShadow[0];
				register s128 t __asm__("vf2") = vecFromBitsFree((long)*(int *)&gz);
				v = vecSetZFree(v, t);
				pShadow[0] = v;
			}
			LameShadows[LameShadowCnt][1] = CollOutputNormal;
			{
				register s128 v __asm__("vf1") = pShadow[0];
				height = fastAbs(((vec4f *)&pMoby->pos)->z - gz0);
				scale = fastMax((8.0f - height) * 0.125f, 0.25f);
				float w_ = size * scale;
				s128 _tmp2;
				s128 tmp;
				MMI_OP("dsll32 %0, %1, 0" : "=r"(_tmp2) : "r"(w_));
				MMI_OP("pcpyld %0, %1, $0" : "=r"(tmp) : "r"(_tmp2));
				register s128 t __asm__("vf2") = vecFromBitsFree(tmp);
				v = vecCopyWFree(v, t);
				pShadow[0] = v;
			}
			LameShadowCnt++;
		}
	}
}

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
/* Not byte-exact yet: 15 instruction words differ from retail (register allocation and the order of the first length block). */
GAME_SECTION(AccelDelt___dupe2) float AccelDelt___dupe2(vec4 &val, vec4 &target, float &speed, float gain, float damp, float limit)
{
	s128 tmp[2];
	vec4 delta;
	register s128 one __asm__("vf1");
	VU0_OP("vmaxw.xyzw %0, vf0, vf0w" : "=j"(one));
	register s128 v __asm__("vf2") = val.v;
	register s128 d __asm__("vf4") = target.v;
	VU0_OP("vsub.xyz %0, %0, %1" : "+j"(d) : "j"(v));
	register s128 sq __asm__("vf2") = vecSquareNewFree(d);
	s128 acc = accSum2Free(sq);
	VU0_OP("vmaddz.x %0, %0, %1z" : "+j"(one) : "j"(sq), "j"(acc));
	qSqrt(one);
	((volatile s128 *)tmp)[0] = one;
	qWait();
	register s128 l __asm__("vf1");
	VU0_ASM("vaddq.x %0, vf0, Q" : "=j"(l));
	float len = vecXFloat(l);
	((volatile s128 *)tmp)[1] = l;
	((volatile s128 *)&delta)[0] = d;
	GainDampLimit(speed, len, gain, damp, limit);
	register s128 d2 __asm__("vf4");
	VU0_OP("lqc2 %0, %1" : "=j"(d2) : "m"(delta));
	register s128 one2 __asm__("vf2");
	VU0_OP("vmaxw.xyzw %0, vf0, vf0w" : "=j"(one2));
	register s128 sq2 __asm__("vf3") = vecSquareNewFree(d2);
	s128 acc2 = accSum2Free(sq2);
	register s128 num __asm__("vf1");
	register s128 c __asm__("vf5");
	/* One noreorder block: retail has no hazard nops before the vrsqrt. */
	VU0_ASM(".set noreorder\n\tvmaddz.x %0, %0, %5z\n\tqmtc2.ni %6, %1\n\tvmove.xyzw %2, %3\n\tvrsqrt Q, %1x, %0x\n\t.set reorder"
		: "+j"(one2), "=&j"(num), "=&j"(c) : "j"(d2), "j"(acc2), "j"(sq2), "r"(floatBits(speed)));
	int bits = vecBits(one2);
	tmp[0] = one2;
	register s128 r __asm__("vf2");
	register s128 p __asm__("vf1");
	if (bits) {
		qWait();
		VU0_OP("vmove.xyzw %0, %1" : "=j"(r) : "j"(c));
		VU0_OP("vmulq.xyz %0, %0, Q" : "+j"(r));
	} else {
		VU0_OP("vmove.xyzw %0, %1" : "=j"(r) : "j"(d2));
		VU0_OP("vsub.xyz %0, vf0, vf0" : "+j"(r));
	}
	p = val.v;
	VU0_OP("vadd.xyz %0, %0, %1" : "+j"(p) : "j"(r));
	val.v = p;
	register float rem __asm__("$f0") = len - speed;
	if (fastAbs(rem) < limit * 0.01f) {
		val = target;
		speed = 0;
		rem = speed;
	}
	return rem;
}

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

/* Random mist velocity of the given size plus the kick, nudged upward by lift. */
static inline s128 mmdeVel(float size, vec4 &kickVel, float lift)
{
	float ang = MB_randRot();
	float elv = MB_randRot();
	s128 v = vecAdd3(MU.GetVectorSphere(size, ang, elv), kickVel.v);
	VU0_OP("vaddx.z %0, %0, %1x" : "+j"(v) : "j"(vecFromBits(floatBits(lift))));
	return v;
}

/* Fixed blend mode, or a random one of the two mist modes. */
static inline void mmdeFinish(PartInstance *pPart, int pBlendMode, int choices, u8 *texs, int texId)
{
	if (pBlendMode)
		pPart->gs_alpha = pBlendMode;
	else
		pPart->gs_alpha = MB_rand(choices) ? 0x48 : 0x44;
	pPart->tex = texs[texId];
}

/* Mist puffs over a dying moby: along its shadow volumes when it has them (spheres, or capsules
   between two points), otherwise at random points on its prims. */
/* Not byte-exact yet: 326 instruction words differ from retail (register allocation/scheduling only). */
GAME_SECTION(MB_MistDeathEffect) void MB_MistDeathEffect(moby *pMoby, vec4 kickVel, int primMask, int color, int lifetimeMin, int lifetimeMax, int partTexIdMajor, int partTexIdMinor, int pBlendMode, float speed)
{
	vec4 points[8];
	vec4 outRad;
	vec4 partPos;
	vec4 vel;
	PartInstance *pPart;
	int numPrims;

	numPrims = GetMobyShadowVolumes(pMoby, 0);
	if (numPrims != 0) {
		vec4 *prims = (vec4 *)0x70000000;
		for (; numPrims > 0; numPrims--, prims += 2) {
			if (((vec4f *)&prims[1])->w == 0.0f) {
				partPos.v = vecSetW1Free(prims[0].v);
				MB_randSphere(outRad, 0.0f, ((vec4f *)&prims[0])->w);
				partPos.v = vecAdd3(partPos.v, outRad.v);
				vel.v = mmdeVel(speed * 0.016666668f, kickVel, 0.0033333336f);
				pPart = SpawnPart_097(partPos, vel, MB_randRangeInt(lifetimeMin, lifetimeMax), color, 1, 0x2f, 0, 84000.0f, 168000.0f, 0.0f, 1);
				if (pPart)
					mmdeFinish(pPart, pBlendMode, 2, PartClassTexs[partTexIdMajor], partTexIdMinor);
			} else {
				s128 segEnd = vecSetW1Free(prims[1].v);
				s128 segPos = prims[0].v;
				float along = MB_randRange(0.0f, 1.0f);
				float jitter;
				float jitterX, jitterY, jitterZ;
				segPos = vecSetW1Free(segPos);
				VU0_OP("vaddax.xyz ACC, %0, vf0x\n\tvmsubax.xyz ACC, %0, %1x\n\tvmaddx.xyz %0, %2, %1x" : "+j"(segPos) : "j"(vecFromBits(floatBits(along))), "j"(segEnd));
				partPos.v = segPos;
				jitter = ((vec4f *)&prims[0])->w * 0.4f;
				jitterX = MB_randRange(-jitter, jitter);
				jitterY = MB_randRange(-jitter, jitter);
				jitterZ = MB_randRange(-jitter, jitter);
				{
					s128 xy = wordsMergeLowNew(floatBits(jitterY), floatBits(jitterX));
					s128 zw = wordsMergeLowNew(0, floatBits(jitterZ));
					partPos.v = vecAdd3(partPos.v, vecFromBits(wordsJoinLow(zw, xy)));
				}
				vel.v = mmdeVel(speed * 0.016666668f, kickVel, 0.0033333336f);
				pPart = SpawnPart_097(partPos, vel, MB_randRangeInt(lifetimeMin, lifetimeMax), color, 1, 0x2f, 0, 63000.0039f, 126000.008f, 0.0f, 1);
				if (pPart)
					mmdeFinish(pPart, pBlendMode, 3, PartClassTexs[partTexIdMajor], partTexIdMinor);
			}
		}
	} else {
		int i;
		/* 8 x 4 nops, as in retail */
		{
			int delay = 7;
			do {
				delay--;
				__asm__ volatile("nop\n\tnop\n\tnop\n\tnop" : : "r"(delay));
			} while (delay != -1);
		}
		numPrims = MB_randPrimPoints(pMoby, 6.0f, 8, points, primMask);
		if (numPrims == 0)
			return;
		for (i = 0; i < numPrims; i++) {
			vel.v = mmdeVel(0.03f, kickVel, 0.0066666673f);
			pPart = SpawnPart_097(points[i], vel, MB_randRangeInt(12, 18), color, 1, 0x2f, 0, 84000.0f, 168000.0f, 0.0f, 1);
			if (pPart)
				mmdeFinish(pPart, pBlendMode, 2, PartClassTexs[partTexIdMajor], partTexIdMinor);
		}
	}
}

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
/* Not byte-exact yet: 19 instruction words differ from retail (prologue scheduling, the row 0 load around the Q read, and the GPR of the first sin/cos call). */
GAME_SECTION(DecomposeMtx4ToAng) void DecomposeMtx4ToAng(mtx4 &matrix, vec4f &angle)
{
	float (*mat)[4] = (float (*)[4])&matrix;
	float cs;
	float sn;
	float rvx;
	float rvy;
	float rvz;
	float f;
	/* Row 0 length: retail keeps the dead stack stores of both vector temps. */
	{
		s128 tmp;
		s128 tmp1[1];
		s128 tmp2[1];
		tmp = vecLoad(matrix.m_v0.v);
		VU0_ASM("vmul.xyzw %0, %0, %0" : "+j"(tmp));
		VU0_ASM("vaddy.x %0, %0, %0y" : "+j"(tmp));
		qSqrt(tmp);
		vecStore(tmp1[0], tmp);
		VU0_ASM("vwaitq\n\tvaddq.x %0, vf0, Q" : "+j"(tmp));
		f = vecXFloat(tmp);
		vecStore(tmp2[0], tmp);
	}
	angle.y = FastArcTan(f, -mat[0][2]);
	angle.z = FastArcTan(mat[0][0], mat[0][1]);
	/* Undo the z rotation of row 1; sc mirrors retail's dead sin/cos stack stores. */
	if (fastAbs(angle.z) > 1e-05f) {
		float m10 = mat[1][0];
		float m11 = mat[1][1];
		float sc[2];
		s128 r = vecSinCos(vecFromBits(-angle.z));
		s128 t;
		MMI_OP("prot3w %0, %1" : "=r"(t) : "r"(r));
		sc[0] = vecXFloat(r);
		sc[1] = vecXFloat(t);
		sn = sc[0];
		cs = sc[1];
		rvx = cs * m10 - sn * m11;
		rvy = sn * m10 + cs * m11;
	} else {
		rvx = mat[1][0];
		rvy = mat[1][1];
	}
	/* Then undo the y rotation. */
	if (fastAbs(angle.y) > 1e-05f) {
		float m12 = mat[1][2];
		float sc[2];
		s128 r = vecSinCos(vecFromBits(-angle.y));
		s128 t;
		MMI_OP("prot3w %0, %1" : "=r"(t) : "r"(r));
		sc[0] = vecXFloat(r);
		sc[1] = vecXFloat(t);
		sn = sc[0];
		cs = sc[1];
		rvz = -sn * rvx + cs * m12;
		rvx = cs * rvx + sn * m12;
	} else {
		rvz = mat[1][2];
	}
	angle.x = FastArcTan(fastSqrt(rvx * rvx + rvy * rvy), rvz);
	if (rvy < 0.0f) {
		angle.x = (angle.x < 0.0f ? -3.1415927f : 3.1415927f) - angle.x;
	}
}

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
/* Not byte-exact yet: 242 instruction words differ from retail (retail repeats the color split in each case; ours shares one tail). */
GAME_SECTION(MB_UpdateColorFlash) void MB_UpdateColorFlash(moby *pMoby, FlashVars *fVars)
{
	int c[3];
	int a;
	int col;
	float t;

	if (!fVars && !(fVars = (FlashVars *)MB_GetFlashVars(pMoby)))
		return;
	switch (fVars->type) {
	case 0:
		if (fVars->flags & 2)
			break;
		GetMobyAmbientLights(pMoby, &c[0], &c[1], &c[2]);
		fVars->srcColor = pMoby->alpha << 24 | c[2] << 16 | c[1] << 8 | c[0];
		break;
	case 1:
		if (fVars->timer < 5)
			col = FastTweenColor(fVars->srcColor, fVars->destColor, fVars->timer * 0.25f);
		else if (fVars->timer < 20)
			col = FastTweenColor(fVars->destColor, fVars->srcColor, (fVars->timer - 5) / 14.0f);
		else
			goto end;
		goto split;
	case 2:
		if (fVars->timer >= 40)
			goto end;
		col = FastTweenColor(fVars->srcColor, fVars->destColor, FastCos((fVars->timer % 20) * 6.2831855f / 20.0f - 3.1415927f) * 0.5f + 0.5f);
		goto split;
	case 3:
		col = FastTweenColor(fVars->srcColor, fVars->destColor, FastCos((fVars->timer % 60) * 6.2831855f / 60.0f - 3.1415927f) * 0.5f + 0.5f);
		goto split;
	case 4:
		if (fVars->timer >= 40)
			goto end;
		if (fVars->timer % 6 < 3) {
			int s = fVars->srcColor;
			c[2] = (s >> 16) & 0xff;
			a = (unsigned int)s >> 24;
			c[1] = ((unsigned char *)&fVars->srcColor)[1];
			c[0] = ((unsigned char *)&fVars->srcColor)[0];
		} else {
			int s = fVars->destColor;
			c[2] = (s >> 16) & 0xff;
			a = (unsigned int)s >> 24;
			c[1] = ((unsigned char *)&fVars->destColor)[1];
			c[0] = ((unsigned char *)&fVars->destColor)[0];
		}
		goto set;
	case 5:
		{
			int s = fVars->destColor;
			c[2] = (s >> 16) & 0xff;
			a = (unsigned int)s >> 24;
			c[1] = ((unsigned char *)&fVars->destColor)[1];
			c[0] = ((unsigned char *)&fVars->destColor)[0];
		}
		goto set;
	case 6:
		t = fVars->timer / 30.0f;
		t = t <? 1.0f;
		t = t >? 0.0f;
		col = FastTweenColor(fVars->destColor, fVars->srcColor, t);
		c[2] = (col >> 16) & 0xff;
		c[1] = (col >> 8) & 0xff;
		c[0] = col & 0xff;
		a = (unsigned int)col >> 24;
		SetMobyAmbientLights(pMoby, c[0], c[1], c[2]);
		if (fVars->flags & 1)
			pMoby->alpha = a;
		if (1.0f <= t)
			MB_EndColorFlash(pMoby, fVars);
		break;
	}
	fVars->timer++;
	return;
split:
	c[2] = (col >> 16) & 0xff;
	c[1] = (col >> 8) & 0xff;
	c[0] = col & 0xff;
	a = (unsigned int)col >> 24;
set:
	SetMobyAmbientLights(pMoby, c[0], c[1], c[2]);
	if (fVars->flags & 1)
		pMoby->alpha = a;
	fVars->timer++;
	return;
end:
	MB_EndColorFlash(pMoby, fVars);
	fVars->timer++;
}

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
/* Not byte-exact yet: 7 instruction words differ from retail (register allocation/scheduling only). */
GAME_SECTION(MB_RandomizeVector) s128 MB_RandomizeVector(float range)
{
	register float r __asm__("$f22") = range;
	register float neg __asm__("$f23") = -r;
	register float x __asm__("$f21") = MB_randRange(neg, r);
	register float y __asm__("$f20") = MB_randRange(neg, r);
	float z = MB_randRange(neg, r);
	register int iw __asm__("$7");
	register int ix __asm__("$6");
	register int iy __asm__("$5");
	register int iz __asm__("$4");
	register s128 xy __asm__("$3");
	s128 zw;
	s128 v;
	FLOAT_BITS_REG(iy, y);
	iw = 0;
	FLOAT_BITS_REG(ix, x);
	__asm__ volatile("pextlw %0, %1, %2" : "=r"(xy) : "r"(iy), "r"(ix));
	FLOAT_BITS_REG(iz, z);
	__asm__("pextlw %0, %1, %2" : "=r"(zw) : "r"(iw), "r"(iz));
	__asm__("pcpyld %0, %1, %2" : "=r"(v) : "r"(zw), "r"(xy));
	return v;
}

static inline s128 vec4SetT(float x, float y, float z, int w)
{
	s128 _xy;
	s128 _zw;
	int _tmp1 = *(int *)&x;
	int _tmp2 = *(int *)&y;
	int _tmp3 = *(int *)&z;
	int _tmp4 = w;
	_xy = wordsMergeLowFree(_tmp2, _tmp1);
	_zw = wordsMergeLowFree(_tmp4, _tmp3);
	return wordsJoinLowFree(_zw, _xy);
}
float MB_randRange2(float, float) __asm__("MB_randRange2");
s128 MB_RandomizeVector2(float mn, float mx) __asm__("MB_RandomizeVector___dupe2");
/* Not byte-exact yet: 7 instruction words differ from retail (register allocation/scheduling only). */
GAME_SECTION(MB_RandomizeVector___dupe2) s128 MB_RandomizeVector2(float mn_, float mx_)
{
	register float mx __asm__("$f23") = mx_;
	register float mn __asm__("$f22") = mn_;
	float x = MB_randRange2(mn, mx);
	float y = MB_randRange2(mn, mx);
	float z = MB_randRange2(mn, mx);
	return vec4SetT(x, y, z, 0);
}

s128 MB_RandomizeVectorRange(float mn, float mx) __asm__("MB_RandomizeVectorRange");
/* Not byte-exact yet: 7 instruction words differ from retail (register allocation/scheduling only). */
GAME_SECTION(MB_RandomizeVectorRange) s128 MB_RandomizeVectorRange(float mn_, float mx_)
{
	register float mx __asm__("$f23") = mx_;
	register float mn __asm__("$f22") = mn_;
	float x = MB_randRange(mn, mx);
	float y = MB_randRange(mn, mx);
	float z = MB_randRange(mn, mx);
	return vec4SetT(x, y, z, 0);
}

/* Not byte-exact yet: 49 instruction words differ from retail (register allocation, scheduling and branch layout only). */
GAME_SECTION(MB_IsPntInCylinder) int MB_IsPntInCylinder(vec4 pnt, int cylinder, vec4 *relative)
{
	Cylinder *cyl;
	s128 v = pnt.v;
	s128 r;
	s128 s;
	s128 lenSq[1];
	s128 res[1];
	float z;
	float dist;
	int ret;
	if (cylinder < 0) return 0;
	cyl = &Cylinders[cylinder];
	{
		int _tmp1 = 0;
		s128 _tmp2;
		s128 tmp;
		MMI_OP("dsll32 %0, %1, 0" : "=r"(_tmp2) : "r"(_tmp1));
		MMI_OP("pcpyld %0, %1, $0" : "=r"(tmp) : "r"(_tmp2));
		v = vecSub3(v, cyl->pos.v);
		v = vecCopyW(v, vecFromBits(tmp));
	}
	{
		s128 *m = (s128 *)&cyl->imatrix;
		accMulX(m[0], v);
		accMaddY(m[1], v);
		accMaddZ(m[2], v);
		r = accAddW(v);
	}
	if (relative) relative->v = vecToGprFree(r);
	z = vecZFloat(r);
	s = vecSquare(r);
	s = vecSum2(s);
	qSqrt(s);
	lenSq[0] = s;
	qWait();
	VU0_OP("vaddq.x %0, vf0, Q" : "=j"(s));
	dist = vecLowFloat(s);
	res[0] = s;
	ret = 0;
	if (dist < 1.0f && -1.0f <= z && z <= 1.0f) ret = 1;
	return ret;
}

/* Not byte-exact yet: 15 instruction words differ from retail (register allocation, scheduling and branch layout only). */
GAME_SECTION(MB_IsPntInSphere) int MB_IsPntInSphere(vec4 pnt, int spherelink, vec4 *relative)
{
	register s128 rel __asm__("vf1") = pnt.v;
	s128 lenSq[1];
	s128 res[1];
	if (spherelink >= 0) {
		Sphere *sphere = &Spheres[spherelink];
		register int zero __asm__("$5");
		s128 hi;
		s128 w;
		s128 g;
		MMI_OP("addiu %0, $0, 0" : "=r"(zero));
		MMI_OP("dsll32 %0, %1, 0" : "=r"(hi) : "r"(zero));
		MMI_OP("pcpyld %0, %1, $0" : "=r"(w) : "r"(hi));
		{
			mtx3 *pm = &sphere->imatrix;
			register s128 pos __asm__("vf2") = sphere->pos.v;
			VU0_OP("vsub.xyz %0, %0, %1" : "+j"(rel) : "j"(pos));
			register s128 m0 __asm__("vf3") = sphere->imatrix.m_v0.v;
			register s128 wv __asm__("vf2") = vecFromBitsFree(w);
			VU0_OP("vmove.w %0, %1" : "+j"(rel) : "j"(wv));
			register s128 m1 __asm__("vf4") = pm->m_v1.v;
			s128 acc;
			VU0_OP("vmulax.xyzw ACC, %1, %2x" : "=j"(acc) : "j"(m0), "j"(rel));
			register s128 m2 __asm__("vf2") = pm->m_v2.v;
			VU0_OP("vmadday.xyzw ACC, %1, %2y" : "+j"(acc) : "j"(m1), "j"(rel));
			VU0_OP("vmaddaz.xyzw ACC, %1, %2z" : "+j"(acc) : "j"(m2), "j"(rel));
			VU0_OP("vmaddw.xyzw %0, vf0, %0w" : "+j"(rel) : "j"(acc));
		}
		g = vecToGprFree(rel);
		if (relative) relative->v = g;
		{
			register s128 sq __asm__("vf2") = vecSquareNewFree(rel);
			register s128 one __asm__("vf1") = vecOne();
			s128 acc;
			VU0_OP("vadday.x ACC, %1, %1y" : "=j"(acc) : "j"(sq));
			VU0_OP("vmaddz.x %0, %0, %1z" : "+j"(one) : "j"(sq), "j"(acc));
			qSqrt(one);
			lenSq[0] = one;
			qWait();
			VU0_OP("vaddq.x %0, vf0, Q" : "=j"(one));
			float len = vecLowFloat(one);
			res[0] = one;
			if (len < 1.0f) return 1;
		}
	}
	return 0;
}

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

static inline int luiBits(int hi) { int r; __asm__ __volatile__("lui %0, %1" : "=r"(r) : "i"(hi)); return r; }
static inline int zeroBits() { int r; __asm__ __volatile__("addiu %0, $0, 0" : "=r"(r)); return r; }
void FastVectorFromPackedChars(void *, int) __asm__("FastVectorFromPackedChars");
s128 MB_decompressVector(int *pPacked) __asm__("MB_decompressVector");
/* Not byte-exact yet: 24 instruction words differ from retail (register allocation/scheduling only). */
GAME_SECTION(MB_decompressVector) s128 MB_decompressVector(int *pPacked)
{
	s128 ofs;
	{
		s128 _xy, _zw;
		register int _tmp2 __asm__("$5") = luiBits(0x42fe);
		register int _tmp1 __asm__("$3") = luiBits(0x42fe);
		MMI_OP("pextlw %0, %1, %2" : "=r"(_xy) : "r"(_tmp2), "r"(_tmp1));
		register int _tmp4 __asm__("$4") = zeroBits();
		register int _tmp3 __asm__("$3") = luiBits(0x42fe);
		MMI_OP("pextlw %0, %1, %2" : "=r"(_zw) : "r"(_tmp4), "r"(_tmp3));
		ofs = wordsJoinLowFree(_zw, _xy);
	}
	vec4 v;
	FastVectorFromPackedChars(&v, *pPacked);
	s128 g = vecToGprFree(v.v);
	float scale = vecLowFloat(wordsYzxFree(wordsJoinHighFree(g, g))) * 0.0001f;
	v.v = vecSub3Free(v.v, ofs);
	return vecScale3Free(v.v, vecFromFloatFree(scale));
}

JUNK_ASM(func_00478FD8,
	"\taddiu $29, $29, 0x30\n"
	"\tnop\n"
	"\tsw $2, 0x0($5)\n"
	"\tnop\n"
	"\tqmfc2.ni $2, $vf1\n"
	"\tnop\n"
	"\tnop\n"
	"\tnop\n");

/* Not byte-exact yet: 12 instruction words differ from retail (register allocation/scheduling only). */
GAME_SECTION(MB_MayaFrameTrigger) int MB_MayaFrameTrigger(moby *pMoby, float frameTrig)
{
	float frameCurr = MobyMayaFrame(pMoby);
	int iframeTrig = (int)(frameTrig * 4096.0f + 0.5f);
	int iframeCurr = (int)(frameCurr * 4096.0f + 0.5f);
	int iframePrev = (int)((frameCurr - pMoby->animSpeed * 0.5f) * 4096.0f + 0.5f);
	int hit;
	if (pMoby->animSpeed < 0.0f) {
		if (iframeTrig < iframeCurr)
			return 0;
		hit = iframeTrig < iframePrev;
	} else {
		if (iframeCurr < iframeTrig)
			return 0;
		hit = iframePrev < iframeTrig;
	}
	__asm__("" : "+r"(hit));
	return hit ? 1 : 0;
}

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
/* Not byte-exact yet: 60 instruction words differ from retail (register allocation, scheduling and an equivalent byte-change test). */
GAME_SECTION(UpdateMotionBlur) void UpdateMotionBlur(MotionBlur &blur, int fadeout)
{
	int i;
	moby *pBlurMoby;
	if (!blur.active)
		return;
	moby *pTracked = blur.pTrackedMoby;
	if (!pTracked || pTracked->state == 0xfe || pTracked->state == 0xfd) {
		DeleteMotionBlur(blur);
		return;
	}
	*(s128 *)&blur.posRing[blur.ringIndex] = *(s128 *)&pTracked->pos;
	*(s128 *)&blur.rotRing[blur.ringIndex] = *(s128 *)&blur.pTrackedMoby->rot;
	blur.ringValidSize++;
	blur.ringIndex = (blur.ringIndex + 1) % 8;
	blur.ringValidSize = (blur.ringValidSize > 8) ? 8 : blur.ringValidSize;
	i = 0;
	if (blur.blurCnt <= 0)
		goto fade;
next:
	{
		int steps = blur.blurSteps[i];
		if (blur.ringValidSize < steps)
			goto skip;
		pBlurMoby = blur.blurMobys[i];
		pBlurMoby->animSeq = blur.pTrackedMoby->animSeq;
		int index = (blur.ringIndex - steps + 8) % 8;
		pBlurMoby->animSeqId = blur.pTrackedMoby->animSeqId;
		pBlurMoby->animSeqT = blur.pTrackedMoby->animSeqT;
		register s128 p __asm__("vf3") = blur.posRing[index].v;
		pBlurMoby->pos.v = p;
		*(s128 *)&pBlurMoby->rot = *(s128 *)&blur.rotRing[index];
		float gap = blur.gapReduction[i];
		register s128 d __asm__("vf2");
		VU0_OP("vmove.xyzw %0, %1" : "=j"(d) : "j"(p));
		if (gap != 0.0f) {
			register s128 t __asm__("vf1") = blur.pTrackedMoby->pos.v;
			VU0_OP("vsub.xyz %0, %0, %1" : "+j"(d) : "j"(t));
			register s128 s __asm__("vf1") = vecFromBitsV0Free(floatBits(gap));
			d = vecScale3Free(d, s);
			VU0_OP("vadd.xyz %0, %0, %1" : "+j"(p) : "j"(d));
			pBlurMoby->pos.v = p;
		}
		PostUpdateMoby(pBlurMoby);
		moby *pT = blur.pTrackedMoby;
		if (pT->bangles & 0x8000) {
			*(s128 *)&pBlurMoby->rMtx.m_v0 = *(s128 *)&pT->rMtx.m_v0;
			*(s128 *)&pBlurMoby->rMtx.m_v1 = *(s128 *)&pT->rMtx.m_v1;
			*(s128 *)&pBlurMoby->rMtx.m_v2 = *(s128 *)&pT->rMtx.m_v2;
		}
	}
skip:
	if (++i < blur.blurCnt)
		goto next;
fade:
	if (fadeout) {
		int done = 1;
		for (i = 0; i < blur.blurCnt; i++) {
			pBlurMoby = blur.blurMobys[i];
			if (pBlurMoby) {
				int alpha = pBlurMoby->alpha;
				int delt = (fadeout < alpha) ? fadeout : alpha;
				pBlurMoby->alpha = alpha - delt;
				if ((u8)(alpha - delt))
					done = 0;
			}
		}
		if (done)
			DeleteMotionBlur(blur);
	}
}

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
/* Not byte-exact yet: 3 instruction words differ from retail (register allocation/scheduling only). */
GAME_SECTION(MB_AttachMobyToJoint) void MB_AttachMobyToJoint(moby *pParent, moby *pAttachedMoby, int joint, int reverse)
{
	mtx4 rMtx;
	mtx3 *m;
	int r;
	int g;
	int b;
	GetMobyJointMatrix(pParent, joint, rMtx);
	pAttachedMoby->pos = rMtx.m_v3;
	if (reverse & 1) { int nb = 0xbf800000; s128 v = vecLoad(rMtx.m_v0.v); rMtx.m_v0.v = vecScale3(v, vecFromBits(nb)); }
	if (reverse & 2) { s128 v = vecLoadFree(rMtx.m_v1.v); rMtx.m_v1.v = vecScale3(v, vecFromBitsFree(0xbf800000)); }
	if (reverse & 4) { s128 v = vecLoadFree(rMtx.m_v2.v); rMtx.m_v2.v = vecScale3(v, vecFromBitsFree(0xbf800000)); }
	if (!(pAttachedMoby->modeBits & 4)) PostUpdateMoby(pAttachedMoby);
	m = &pAttachedMoby->rMtx;
	{
		register s128 row __asm__("$2");
		row = rMtx.m_v0.v;
		m->m_v0.v = row;
		m->m_v1.v = rMtx.m_v1.v;
		row = rMtx.m_v2.v;
		m->m_v2.v = row;
	}
	GetMobyAmbientLights(pParent, &r, &g, &b);
	SetMobyAmbientLights(pAttachedMoby, r, g, b);
	NormalizeColumns(m);
	PostUpdateMobyBsphere(pAttachedMoby);
	if (pParent->modeBits & 1) pAttachedMoby->modeBits |= 0x41;
	else pAttachedMoby->modeBits &= ~0x41;
	pAttachedMoby->modeBits |= 6;
}

float FastDiffRots(float, float) __asm__("FastDiffRots");
/* Not byte-exact yet: 4 instruction words differ from retail (the dead Q-result temp stores use the qmfc2 GPR copy instead of sqc2, and one mtc1 order). */
GAME_SECTION(MB_ComputeTargetScore) float MB_ComputeTargetScore(vec4 &firePos, moby *pMoby, float aimingAngZ, float range, float maxAngDiffThresh, float maxElvDiffThresh, int &outOfRange)
{
	float score;
	float angDiff;
	float angDiffY;
	float dist;
	outOfRange = 0;
	{
		s128 tmp1[1];
		s128 tmp2[1];
		s128 one = vecOneFree();
		s128 b = pMoby->pos.v;
		s128 d = vecSub3Free(firePos.v, b);
		d = vecMul4Free(d, d);
		one = vecSum3Free(one, d);
		qSqrt(one);
		tmp1[0] = one;
		qWait();
		VU0_OP("vaddq.x %0, vf0, Q" : "=j"(d));
		dist = vecLowFloat(d);
		tmp2[0] = d;
	}
	if (range < dist) outOfRange = 1;
	{
		s128 p = pMoby->pos.v;
		s128 f = firePos.v;
		angDiff = FastDiffRots(FastArcTan(vecXFloat(p) - vecXFloat(f), vecYFloat(p) - vecYFloat(f)), aimingAngZ);
	}
	{
		s128 tmp1[1];
		s128 tmp2[1];
		float lenXY;
		float dz;
		register s128 b __asm__("vf2") = pMoby->pos.v;
		register s128 d __asm__("vf1") = firePos.v;
		VU0_OP("vsub.xyz %0, %0, %1" : "+j"(d) : "j"(b));
		VU0_OP("vmul.xyzw %0, %0, %0" : "+j"(d));
		d = vecSum2(d);
		qSqrt(d);
		tmp1[0] = d;
		qWait();
		dz = ((vec4f *)&pMoby->pos)->z - ((vec4f *)&firePos)->z;
		d = qRead();
		lenXY = vecLowFloat(d);
		tmp2[0] = d;
		angDiffY = FastDiffRots(FastArcTan(lenXY, dz), 0.0f);
	}
	if (0.0f < maxAngDiffThresh && maxAngDiffThresh < angDiff) outOfRange = 1;
	if (0.0f < maxElvDiffThresh && maxElvDiffThresh < angDiffY) outOfRange = 1;
	score = dist + angDiff * dist;
	if (MB_isCrate(pMoby)) score += 8.0f;
	return score;
}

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

/* Not byte-exact yet: 32 instruction words differ from retail (register allocation/scheduling only). */
GAME_SECTION(MB_GetLocalSpaceVector) s128 MB_GetLocalSpaceVector(moby *pMoby, vec4 vector, mtx4 *pInvMtx)
{
	mtx4 invMtx;
	register s128 v __asm__("vf3") = vecFromBitsFree(vector.v);
	register s128 r __asm__("vf1");
	if (!pInvMtx) {
		invMtx.m_v0 = pMoby->rMtx.m_v0;
		invMtx.m_v1 = pMoby->rMtx.m_v1;
		invMtx.m_v2 = pMoby->rMtx.m_v2;
		s128 w;
		VU0_OP("qmfc2.ni %0, vf0" : "=r"(w));
		invMtx.m_v3.v = w;
		s128 v0 = invMtx.m_v0.v;
		s128 v1 = invMtx.m_v1.v;
		s128 v2 = invMtx.m_v2.v;
		s128 v3 = invMtx.m_v3.v;
		s128 tmp1 = wordsMergeLowFree(v1, v0);
		s128 tmp2 = wordsMergeHighFree(v1, v0);
		s128 tmp3 = wordsMergeLowFree(v3, v2);
		s128 tmp4 = wordsMergeHighFree(v3, v2);
		invMtx.m_v0.v = wordsJoinLowFree(tmp3, tmp1);
		invMtx.m_v1.v = wordsJoinHighFree(tmp1, tmp3);
		invMtx.m_v2.v = wordsJoinLowFree(tmp4, tmp2);
		invMtx.m_v3.v = wordsJoinHighFree(tmp2, tmp4);
		s128 acc = accMulXTokenFree(invMtx.m_v0.v, v);
		acc = accMaddYFree(acc, invMtx.m_v1.v, v);
		acc = accMaddZFree(acc, invMtx.m_v2.v, v);
		r = accAddWFree(v, acc);
	} else {
		s128 *m = (s128 *)pInvMtx;
		register s128 a __asm__("vf1") = m[0];
		s128 acc;
		VU0_OP("vmulax.xyzw ACC, %1, %2x" : "=j"(acc) : "j"(a), "j"(v));
		register s128 c __asm__("vf2") = m[1];
		register s128 d __asm__("vf1") = m[2];
		VU0_OP("vmadday.xyzw ACC, %1, %2y" : "+j"(acc) : "j"(c), "j"(v));
		VU0_OP("vmaddaz.xyzw ACC, %1, %2z" : "+j"(acc) : "j"(d), "j"(v));
		r = accAddWFree(v, acc);
	}
	return vecToGprFree(r);
}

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
/* Not byte-exact yet: 3 instruction words differ from retail (register allocation/scheduling only). */
GAME_SECTION(MB_FindGravity_CageMatch) s128 MB_FindGravity_CageMatch(vec4 referencePos, int up)
{
	vec4 gravity;
	s128 lenSq[1];
	s128 tmp[1];
	register s128 pos __asm__("vf2") = referencePos.v;
	register s128 g __asm__("vf3");
	register s128 one __asm__("vf1");
	register s128 sq __asm__("vf2");
	s128 acc;
	int ret;
	vec4 *pc;
	MMI_OP("la %0, %1" : "=r"(pc) : "i"(&SphericalCenters[1]));
	g = pc->v;
	VU0_OP("vsub.xyz %0, %0, %1" : "+j"(g) : "j"(pos));
	one = vecOne();
	{
		register int z __asm__("$3");
		MMI_OP("addiu %0, $0, 0" : "=r"(z));
		register s128 zero __asm__("vf2") = vecFromBitsFree(z);
		VU0_OP("vaddx.z %0, vf0, %1x" : "+j"(g) : "j"(zero));
	}
	{
		register vec4 *self __asm__("$3") = &gravity;
		sq = vecSquareNew(g);
		self->v = g;
		VU0_ASM("vadday.x ACC, %1, %1y" : "=j"(acc) : "j"(sq));
		VU0_OP("vmaddz.x %0, %0, %1z" : "+j"(one) : "j"(sq), "j"(acc));
		ret = vecBits(one);
		lenSq[0] = one;
		qInvSqrt(one);
		if (ret) {
			s128 v;
			qWait();
			v = self->v;
			v = qScale3(v);
			self->v = v;
		} else {
			one = vecClear3Free(one);
			tmp[0] = one;
			gravity.v = one;
		}
	}
	g = gravity.v;
	if (!up) {
		long bits = (int)0xbf800000;
		g = vecScale3Free(g, vecFromBitsFree(bits));
	}
	return g;
}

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

/* Not byte-exact yet: 12 instruction words differ from retail (register allocation/scheduling only). */
GAME_SECTION(MB_AlignWithNormal) void MB_AlignWithNormal(mtx3 &rMtx, s128 normal, mtx3 *adjMtx)
{
	mtx3 rotMat;
	s128 lenSq[1];
	s128 tmp[1];
	vec4 nn;
	register s128 n __asm__("vf2") = vecFromBitsFree(normal);
	register s128 one __asm__("vf1");
	register s128 sq __asm__("vf3");
	register s128 ones __asm__("vf4");
	s128 acc;
	int ret;
	one = vecOneFree();
	{
		register vec4 *self __asm__("$3") = &nn;
		sq = vecSquareNewFree(n);
		VU0_OP("vmove.xyzw %0, %1" : "=j"(ones) : "j"(one));
		VU0_OP("vadday.x ACC, %1, %1y" : "=j"(acc) : "j"(sq));
		VU0_OP("vmaddz.x %0, %0, %1z" : "+j"(one) : "j"(sq), "j"(acc));
		ret = vecBitsFree(one);
		self->v = n;
		qInvSqrt(one);
		lenSq[0] = one;
		if (ret) {
			s128 v;
			qWait();
			v = self->v;
			v = qScale3(v);
			self->v = v;
		} else {
			one = vecClear3Free(one);
			tmp[0] = one;
			nn.v = one;
		}
	}
	{
		register s128 v2 __asm__("vf1") = rMtx.m_v2.v;
		register s128 c __asm__("vf2") = nn.v;
		register s128 half __asm__("vf1");
		register s128 r3 __asm__("vf3");
		register s128 r4 __asm__("vf4");
		register s128 r5 __asm__("vf5");
		register s128 q15 __asm__("vf15");
		register s128 m0 __asm__("vf27");
		register s128 m1 __asm__("vf28");
		register s128 m2 __asm__("vf29");
		register s128 len __asm__("vf1");
		register s128 wq __asm__("vf1");
		register s128 out __asm__("vf1");
		float s, w;
		VU0_OP("vopmula.xyz ACC, %1, %2\n\tvopmsub.xyz %0, %2, %1" : "=j"(c) : "j"(v2), "0"(c));
		half = vecFromBitsFree((int)0x3f000000);
		VU0_OP("vmulx.xyz %0, %0, %1x" : "+j"(c) : "j"(half));
		len = vecSquareNew(c);
		len = vecSum3Self(len, ones);
		qSqrt(len);
		lenSq[0] = len;
		len = qWaitRead();
		{
			int b = vecBitsFree(len);
			MMI_OP("mtc1 %1, %0" : "=f"(s) : "r"(b));
		}
		r3 = rMtx.m_v0.v;
		r4 = rMtx.m_v1.v;
		r5 = rMtx.m_v2.v;
		tmp[0] = len;
		w = -fastSqrt(1.0f - s * s);
		{
			register s32 raw __asm__("$5") = floatBits(w);
			register long bits __asm__("$2") = (long)raw << 32;
			register s128 q __asm__("$2");
			MMI_OP("pcpyld %0, %1, $0" : "=r"(q) : "r"(bits));
			wq = vecFromBitsFree(q);
		}
		c = vecCopyWFree(c, wq);
		VU0_OP("vmove.xyzw %0, %1" : "=j"(q15) : "j"(c));
		VU0_OP("vcallms %3\n\tvnop" : "=j"(m0), "=j"(m1), "=j"(m2) : "i"(VU0_QUAT_TO_MATRIX), "j"(q15));
		acc = accMulXTokenFree(m0, r3);
		rotMat.m_v0.v = m0;
		acc = accMaddYFree(acc, m1, r3);
		rotMat.m_v1.v = m1;
		rotMat.m_v2.v = m2;
		VU0_OP("vmaddz.xyzw %0, %1, %2z" : "=j"(out) : "j"(m2), "j"(r3), "j"(acc));
		VU0_OP("vmulax.xyzw ACC, %1, %2x" : "=j"(acc) : "j"(m0), "j"(r4), "m"(rotMat.m_v2));
		rMtx.m_v0.v = out;
		acc = accMaddYFree(acc, m1, r4);
		VU0_OP("vmaddz.xyzw %0, %1, %2z" : "=j"(out) : "j"(m2), "j"(r4), "j"(acc));
		acc = accMulXTokenFree(m0, r5);
		rMtx.m_v1.v = out;
		acc = accMaddYFree(acc, m1, r5);
		VU0_OP("vmaddz.xyzw %0, %1, %2z" : "=j"(out) : "j"(m2), "j"(r5), "j"(acc));
		rMtx.m_v2.v = out;
	}
	if (adjMtx) FastMemCopy(adjMtx, &rotMat, 0x30);
}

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

/* Not byte-exact yet: 74 instruction words differ from retail (register allocation/scheduling only). */
GAME_SECTION(MB_DrawGlowFX) void MB_DrawGlowFX(vec4 pos, int rgba, float scale, float pushForward)
{
	s128 mat[4];
	s128 tmp[2];
	int i;
	SetBlendModeFX(&FXRegStripXYZ, 0, 1, 1);
	FastMemCopy(FXRegStripST, FXQuadBaseSTValuesLa + 0x60, 0x20);
	FXRegStripRGBA[0] = rgba;
	{
		register s128 one __asm__("vf2");
		register s128 sc __asm__("vf3");
		register s128 push __asm__("vf4");
		register s128 r0 __asm__("vf5");
		register s128 r1 __asm__("vf6");
		register s128 r2 __asm__("vf7");
		register s128 r0c __asm__("vf8");
		register s128 sq __asm__("vf1");
		register s128 p __asm__("vf2");
		register s128 pp __asm__("vf1");
		s128 *cm;
		s128 acc;
		int ret;
		{
			register long zero __asm__("$0");
			register s32 raw __asm__("$2");
			register s32 praw __asm__("$5");
			float npf = -pushForward;
			FLOAT_BITS_REG(praw, npf);
			FLOAT_BITS_REG(raw, scale);
			one = vecOneFree();
			{
				register long bits __asm__("$2") = raw + zero;
				sc = vecFromBitsFree(bits);
			}
			push = vecFromBitsFree(praw);
		}
		FXRegStripRGBA[1] = rgba;
		FXRegStripRGBA[2] = rgba;
		FXRegStripRGBA[3] = rgba;
		vec4 *pPos = &pos;
		s128 *pm = mat;
		cm = &CameraGlowRows[2];
		r0 = cm[0];
		sq = vecSquareNewFree(r0);
		r2 = cm[2];
		VU0_OP("vadday.x ACC, %1, %1y" : "=j"(acc) : "j"(sq));
		r1 = cm[1];
		VU0_OP("vmaddz.x %0, %0, %1z" : "+j"(one) : "j"(sq), "j"(acc));
		VU0_OP("vmove.xyzw %0, %1" : "=j"(r0c) : "j"(r0));
		VU0_OP("vmulx.xyz %0, %0, %1x" : "+j"(r2) : "j"(sc));
		qRsqrt(push, one);
		ret = vecBitsFree(one);
		VU0_OP("vmulx.xyz %0, %0, %1x" : "+j"(r1) : "j"(sc));
		tmp[0] = one;
		if (ret) {
			qWait();
			VU0_OP("vmove.xyzw %0, %1" : "=j"(p) : "j"(r0c));
			p = qScale3(p);
		} else {
			VU0_OP("vmove.xyzw %0, %1" : "=j"(p) : "j"(r0));
			p = vecClear3Free(p);
		}
		pp = pPos->v;
		{
			register int ob __asm__("$3") = 0x3f800000;
			register long wbits __asm__("$2");
			register s128 q __asm__("$2");
			MMI_OP("dsll32 %0, %1, 0" : "=r"(wbits) : "r"(ob));
			p = vecAdd3(p, pp);
			MMI_OP("pcpyld %0, %1, $0" : "=r"(q) : "r"(wbits));
			pp = vecFromBitsFree(q);
			p = vecCopyWFree(p, pp);
		}
		pm[0] = r0;
		pm[3] = p;
		pm[1] = r1;
		pm[2] = r2;
	}
	for (i = 0; i < 4; i++) {
		register s128 c __asm__("vf3") = FXQuadSquareCoords[i];
		s128 acc;
		s128 out;
		acc = accMulXTokenFree(mat[0], c);
		acc = accMaddYFree(acc, mat[1], c);
		acc = accMaddZFree(acc, mat[2], c);
		VU0_OP("vmaddw.xyzw %0, %1, %2w" : "=j"(out) : "j"(mat[3]), "j"(c), "j"(acc));
		tmp[0] = out;
		FXRegStripXYZ[i] = out;
	}
	DrawQuadFX(&FXRegStripXYZ, 1);
}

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

/* Not byte-exact yet: 218 instruction words differ from retail (register allocation/scheduling only). */
GAME_SECTION(MB_BlowCorn) void MB_BlowCorn(MobyInstance *pMoby, int cornMask, vec4 momentum, float minXY_mps, float maxXY_mps, float minZ_mps, float maxZ_mps, unsigned char sound, float gravity, float rotSpeed, int chunkTimer, bool ignoreCPU, int flameMode, int flamePercent, float flameScale, int unused0, int unused1, float unused2, MobyInstance *pParent, int flags)
{
	MobyInstance *chunkList[16];
	vec4f rot;
	int bangleBits;
	int bangleCnt;
	vec4 vel;
	vec4 mom;
	vec4 vel2;
	int n = 0;
	int i;

	if (!pParent)
		pParent = pMoby;
	mom = momentum;
	for (i = 0; i < 15; i++) {
		float ang;
		float spd;
		s128 sc;
		float s;
		float c;
		float rotR;
		float gravR;
		MobyInstance *ret;

		if (!((cornMask >> i) & 1))
			continue;
		GetMobyBangleStats(pMoby, bangleBits, bangleCnt);
		ang = MB_randRot();
		spd = MB_randRange(minXY_mps, maxXY_mps) * (1.0f / 60.0f);
		sc = vecSinCos(vecFromBits(vecFromFloatFree(ang)));
		s = vecXFloat(sc);
		c = vecXFloat(wordsYzxFree(sc));
		rot.x = s;
		rot.y = c;
		vel.v = vecCopyXyzFree(vel.v, wordsJoinLowFree(wordsMergeLowFree(0, 0), wordsMergeLowFree(floatBits(s * spd), floatBits(c * spd))));
		{
			s128 zb = vecFromBits(floatBits(MB_randRange(minZ_mps, maxZ_mps) * (1.0f / 60.0f)));
			s128 v = vel.v;
			VU0_ASM("vaddx.z %0, vf0, %1x" : "+j"(v) : "j"(zb));
			vel.v = v;
		}
		if (SphericalWorld) {
			s128 acc;
			s128 v = vel.v;
			acc = accMulXToken(pMoby->rMtx.m_v0.v, v);
			acc = accMaddY(acc, pMoby->rMtx.m_v1.v, v);
			acc = accMaddZ(acc, pMoby->rMtx.m_v2.v, v);
			VU0_ASM("vmaddw.xyzw %0, vf0, %1w" : "=j"(v) : "j"(v), "j"(acc));
			vel.v = v;
		}
		VU0_ASM("vadd.xyz %0, %1, %2" : "=j"(vel2.v) : "j"(vel.v), "j"(mom.v));
		vel = vel2;
		if (rotSpeed == -1.0f)
			rotR = MB_randRange(200.0f, 350.0f);
		else
			rotR = MB_randRange(rotSpeed * 0.75f, rotSpeed * 1.25f);
		if (gravity == -1.0f)
			gravR = MB_randRange(10.0f, 20.0f);
		else
			gravR = MB_randRange(gravity * 0.75f, gravity * 1.25f);
		if (chunkTimer > 0xb4)
			chunkTimer = MB_randRangeInt(0xb4, chunkTimer);
		*(s128 *)&rot = *(s128 *)&pMoby->rot;
		ret = CS_SpawnChunk(pParent, 2, pMoby->oClass, i, pMoby->pos, rot, vel2, rotR, gravR, sound, chunkTimer, ignoreCPU, 0x80, flags);
		chunkList[n] = ret;
		if (ret)
			n++;
	}
	if (flameMode) {
		int *iface = MobyGetInterface(0x1cd7, 4);
		if (iface)
			((cornFlame_t)iface[0])(n, chunkList, flamePercent, 7, 5, flameScale, -100000.0f);
	}
}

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

/* Not byte-exact yet: 157 instruction words differ from retail (register allocation/scheduling only). */
GAME_SECTION(MB_DrawDestroyIcon) void MB_DrawDestroyIcon(moby *pMoby)
{
	CommandVars *cVars;
	s128 mat[4];
	s128 tmp[2];
	vec4 pos[1];
	int icon;
	unsigned int rgba;
	float s;
	int i;
	vec4 *pPos = pos;
	cVars = (CommandVars *)MB_GetCommandVars(pMoby);
	if (!cVars || cVars->spot < 0 || cVars->commandType != 2 || !*(unsigned char *)&cVars->active) return;
	icon = CMD_CommandData[2].icon;
	if (!icon) return;
	rgba = CMD_CommandData[2].color;
	s = FastSin(((float)(worldUpdateTime % 90) / 90.0f) * 6.2831855f - 3.1415927f);
	{
		register s128 half __asm__("vf2") = vecFromBitsFree(0x3f000000);
		register s128 p __asm__("vf1");
		p = Cuboids[cVars->spot].pos.v;
		pPos->v = p;
		p = vecAddZFree(p, half);
		pPos->v = p;
	}
	rgba = (rgba & 0xffffff) | ((int)((s + 1.0f) * 0.5f * 191.0f + 64.0f) << 24);
	SetIconTexture(&FXRegStripXYZ, icon, 0);
	SetBlendModeFX(&FXRegStripXYZ, 0, 1, 1);
	FXRegStripRGBA[0] = rgba;
	FXRegStripRGBA[1] = rgba;
	FXRegStripRGBA[2] = rgba;
	FXRegStripRGBA[3] = rgba;
	FastMemCopy(FXRegStripST, FXQuadBaseSTValuesLa + 0x60, 0x20);
	{
		register s128 one __asm__("vf1");
		register s128 sc __asm__("vf3");
		register s128 push __asm__("vf2");
		register s128 r0 __asm__("vf4");
		register s128 r1 __asm__("vf5");
		register s128 r2 __asm__("vf6");
		register s128 r0c __asm__("vf7");
		register s128 sq __asm__("vf2");
		register s128 p __asm__("vf2");
		register s128 pp __asm__("vf1");
		s128 *cm;
		s128 acc;
		int ret;
		cm = &CameraGlowRows[2];
		one = vecOneFree();
		r0 = cm[0];
		sq = vecSquareNewFree(r0);
		{
			register long zero __asm__("$0");
			register s32 raw __asm__("$5");
			register s32 praw __asm__("$3");
			float npf = -0.5f;
			float scale = 1.0f;
			FLOAT_BITS_REG(praw, npf);
			FLOAT_BITS_REG(raw, scale);
			VU0_OP("vadday.x ACC, %1, %1y" : "=j"(acc) : "j"(sq));
			{
				register long bits __asm__("$5") = raw + zero;
				VU0_OP("vmaddz.x %0, %0, %1z" : "+j"(one) : "j"(sq), "j"(acc));
				r2 = cm[2];
				r1 = cm[1];
				push = vecFromBitsFree(praw);
				sc = vecFromBitsFree(bits);
			}
		}
		VU0_OP("vmove.xyzw %0, %1" : "=j"(r0c) : "j"(r0));
		VU0_OP("vmulx.xyz %0, %0, %1x" : "+j"(r2) : "j"(sc));
		qRsqrt(push, one);
		ret = vecBitsFree(one);
		VU0_OP("vmulx.xyz %0, %0, %1x" : "+j"(r1) : "j"(sc));
		tmp[0] = one;
		if (ret) {
			qWait();
			VU0_OP("vmove.xyzw %0, %1" : "=j"(p) : "j"(r0c));
			p = qScale3(p);
		} else {
			VU0_OP("vmove.xyzw %0, %1" : "=j"(p) : "j"(r0));
			p = vecClear3Free(p);
		}
		pp = pPos->v;
		{
			register int ob __asm__("$3") = 0x3f800000;
			register long wbits __asm__("$2");
			register s128 q __asm__("$2");
			MMI_OP("dsll32 %0, %1, 0" : "=r"(wbits) : "r"(ob));
			MMI_OP("pcpyld %0, %1, $0" : "=r"(q) : "r"(wbits));
			p = vecAdd3(p, pp);
			pp = vecFromBitsFree(q);
			p = vecCopyWFree(p, pp);
		}
		mat[0] = r0;
		mat[3] = p;
		mat[1] = r1;
		mat[2] = r2;
	}
	for (i = 0; i < 4; i++) {
		register s128 c __asm__("vf3") = FXQuadSquareCoords[i];
		s128 acc;
		s128 out;
		acc = accMulXTokenFree(mat[0], c);
		acc = accMaddYFree(acc, mat[1], c);
		acc = accMaddZFree(acc, mat[2], c);
		VU0_OP("vmaddw.xyzw %0, %1, %2w" : "=j"(out) : "j"(mat[3]), "j"(c), "j"(acc));
		tmp[0] = out;
		FXRegStripXYZ[i] = out;
	}
	DrawQuadFX(&FXRegStripXYZ, 1);
}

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
static inline float cmdDistanceSquaredXY(s128 hero, s128 mob)
{
	s128 savedD[1];
	s128 dsq = vecSum2Free(vecSquareSelfFree(vecSub3Free(hero, mob)));
	float dist = vecLowFloat(vecToGpr(dsq));
	savedD[0] = dsq;
	return dist;
}

static inline float cmdCableDistanceSquaredXY(s128 a, s128 c)
{
	s128 saved[1];
	register s128 v __asm__("vf1") = a;
	register s128 u __asm__("vf2") = c;
	VU0_OP("vsub.xyz %0,%0,%1" : "+j"(v) : "j"(u));
	VU0_OP("vmul.xyzw %0,%1,%1" : "=j"(u) : "j"(v));
	VU0_OP("vaddy.x %0,%0,%0y" : "+j"(u));
	float d = vecLowFloat(vecToGprFree(u));
	saved[0] = u;
	return d;
}
bool MB_FindVisibleContextCommand(contextCommand_t &, int, moby *) __asm__("MB_FindVisibleContextCommand");

/* Stop the visibility ray four units before the command target. */
static inline s128 cmdShortenRay(s128 delta, s128 one, vec4 &to)
{
	s128 saved[2];
	register s128 sum __asm__("vf1");
	VU0_OP("vmul.xyzw %0,%1,%1" : "=j"(sum) : "j"(delta));
	int acc1;
	VU0_OP("vadday.x ACC,%1,%1y" : "=l"(acc1) : "j"(sum));
	register s128 unit __asm__("vf2") = one;
	VU0_OP("vmaddz.x %0,%1,%0z" : "+j"(sum) : "j"(unit), "l"(acc1));
	qSqrt(sum);
	vecStore(saved[0], sum);
	qWait();
	register s128 restart __asm__("vf4") = to.v;
	VU0_ASM("vaddq.x %0,vf0,Q" : "+j"(sum));
	register float adjust __asm__("$f1") = 4.0f;
	float length = vecLowFloat(vecToGpr(sum));
	vecStore(saved[1], sum);
	register s128 dir __asm__("vf3") = restart;
	length -= adjust;
	register int ib __asm__("$2");
	FLOAT_BITS_REG(ib, length);
	register s128 sq __asm__("vf2");
	VU0_OP("vmul.xyzw %0,%1,%1" : "=j"(sq) : "j"(dir));
	int acc;
	VU0_OP("vadday.x ACC,%1,%1y" : "=l"(acc) : "j"(sq));
	sum = one;
	VU0_OP("vmaddz.x %0,%1,%0z" : "+j"(sq) : "j"(sum), "l"(acc));
	saved[0] = sq;
	VU0_OP("qmtc2.ni %1,%0" : "=j"(sum) : "r"(ib));
	qRsqrt(sum, sq);
	if (vecBits(sq)) {
		qWait();
		dir = qScale3Free(vecCopy(restart));
	} else
		dir = vecZero3Free();
	return dir;
}

/* Not byte-exact yet: 12 instruction words differ from retail. */
GAME_SECTION(MB_FindVisibleContextCommand)
bool MB_FindVisibleContextCommand(contextCommand_t &result, int slot, moby *pCurrentCommand)
{
	Bot_Communication *pBC = Bot_GetGlobalComm();
	int resultPriority = 0;
	bool found = false;
	MB_InitializeCommandCache();
	MB_HeroOnlyCollOn();
	result.commandType = 0;
	result.pMoby = 0;
	if (slot == CMD_CommandData[12].position && MyHero->limitBreakFull && pBC->numSighted > 0) {
		found = true;
		Help_QueueMessageOnce(0x293c, 0x2b3, 2);
		result.commandType = 12;
		result.pMoby = 0;
		resultPriority = CMD_CommandData[12].priority;
	}
	if (slot == CMD_CommandData[1].position && pBC->botActive) {
		result.commandType = 1;
		result.pMoby = 0;
		found = true;
		resultPriority = CMD_CommandData[1].priority;
	}
	register contextCommand_t *out __asm__("$23") = &result;
	for (int i = 0; i < _CMD_CommandCacheSize; i++) {
		s128 rayOne = vecOneFree();
		register moby **cache __asm__("$2") = _CMD_CommandCache;
		moby *pMoby = cache[i];
		CommandVars *pcVar = (CommandVars *)MB_GetCommandVars(pMoby);
		CommandData *pCmd = &CMD_CommandData[pcVar ? pcVar->commandType : 0];
		TargetVars *tVars = MB_getTargetVars(pMoby);
		if (!pMoby || pMoby->state == 0xfe || pMoby->state == 0xfd)
			continue;
		if (!pcVar || !*(u8 *)&pcVar->active || !pcVar->commandType)
			continue;
		if (pCmd->position != slot || pCmd->priority < resultPriority)
			continue;
		if (!pBC->botActive && pcVar->commandType != 9)
			continue;
		if (!pCmd->canBeOnDPad)
			continue;
		bool singletonFound = false;
		for (int j = 0; j < 8; ++j) {
			IssuedCommand *q = &CMD_IssuedCommandBuffer[j];
			if (q->commandType == pcVar->commandType && pCmd->isSingleton && q->pMoby == pMoby)
				singletonFound = true;
		}
		if (singletonFound)
			continue;
		if (pcVar->commandType == 4 && (!tVars || tVars->empTimer > 0))
			continue;
		register u8 tooHigh __asm__("$7") = 0;
		float z = ((vec4f *)&pMoby->pos)->z;
		Hero *self = *(LocalHero *volatile *)&MyHero;
		float limit = pCmd->maxDist;
		float h = ((vec4f *)&self->pos)->z;
		if (h - z > limit * 0.125f && !(Level == 13 && pcVar->commandType == 4) && self->stateType != 9)
			tooHigh = true;
		register int high __asm__("$2") = (u8)tooHigh;
		if (high || !Bot_HasCommandAbility(pcVar->commandType))
			continue;
		register float maxDistSq __asm__("$f0") = pCmd->maxDist;
		if (pMoby == pCurrentCommand) {
			maxDistSq += 2.0f;
			maxDistSq *= maxDistSq;
		} else {
			maxDistSq *= maxDistSq;
		}
		if (pcVar->commandType == 2 && Level == 2)
			maxDistSq = 676.0f;
		else if (pcVar->commandType == 10 && Level == 2 && mf_activeMissionIndex == 1)
			maxDistSq = 676.0f;
		else if (pcVar->commandType == 4) {
			if (Level == 6 && mf_activeMissionIndex == 1 && MyHero->stateType == 9) {
				maxDistSq = 2304.0f;
				goto ready;
			}
			if (pcVar->commandType == 4 && pMoby->oClass == 0x2408)
				maxDistSq = 400.0f;
		}
	ready:;
		float dist = cmdDistanceSquaredXY(MyHero->pos.v, pMoby->pos.v);
		if (dist > maxDistSq)
			continue;
		if (dist > 100.0f && pcVar->commandType != 11 && pcVar->commandType != 9) {
			float maxAngDiff = GameCamera[0].fov.actual * (pMoby == pCurrentCommand ? 0.7125f : 0.475f);
			float a = FastArcTan(vecXFloat(pMoby->pos.v) - vecXFloat(GameCamera[0].pos.v),
								 vecYFloat(pMoby->pos.v) - vecYFloat(GameCamera[0].pos.v));
			if (FastDiffRots(a, GameCamera[0].rot.z) > maxAngDiff)
				continue;
		}
		if (pcVar->commandType == 6) {
			register Hero *hero __asm__("$3") = MyHero;
			register int low __asm__("$6") = 1;
			register float twoZ __asm__("$f0") = 2.0f;
			register s128 hpos __asm__("vf1");
			VU0_OP("lqc2 %0,0xa0(%1)" : "=j"(hpos) : "r"(hero), "m"(hero->pos.v));
			register Hero *same __asm__("$5") = hero;
			register s128 mpos __asm__("$4") = pMoby->pos.v;
			float mz;
			{
				s128 tmp;
				MMI_ASM("pextuw %1,$0,%2\n\tmtc1 %1,%0" : "=f"(mz), "=&r"(tmp) : "r"(mpos));
			}
			mz -= twoZ;
			register s128 hbits __asm__("$3") = vecToGpr(hpos);
			float hz;
			{
				s128 tmp;
				MMI_OP("pextuw %1,$0,%2\n\tmtc1 %1,%0" : "=f"(hz), "=&r"(tmp) : "r"(hbits));
			}
			if (!(hz < mz))
				low = 0;
			register int lowByte __asm__("$2") = (u8)low;
			if (lowByte)
				continue;
			register int *cable __asm__("$2") = (int *)pMoby->pVar;
			if (cable) {
				register s128 mp __asm__("vf2") = mpos;
				int id = cable[0x68 / 4];
				register moby *pool __asm__("$4") = MobyInstances;
				register moby *other __asm__("$3") = (moby *)((u32)id * sizeof(moby) + (u32)pool);
				register s128 op __asm__("vf3");
				VU0_OP("lqc2 %0,0x10(%1)" : "=j"(op) : "r"(other), "m"(other->pos.v));
				float d = cmdCableDistanceSquaredXY(hpos, mp);
				register int closer __asm__("$3") = 1;
				float next = cmdDistanceSquaredXY(vecLoad(same->pos.v), op);
				if (!(next < d))
					closer = 0;
				register int less __asm__("$2") = (u8)closer;
				if (less)
					continue;
			}
		}
		if (pcVar->commandType == 5 && (Level == 8 || Level == 28)) {
			/* Average group members that share this hack position. */
			int *hack = MobyGetInterface(pMoby->oClass, 12, 0x28);
			if (hack) {
				typedef void (*hackPosition)(moby *, vec4 *);
				vec4 hackPos, memberHackPos;
				register hackPosition handler __asm__("$3") = (hackPosition)hack[9];
				handler(pMoby, &hackPos);
				int count = 0;
				register int groupNo __asm__("$2") = *(volatile u8 *)&pMoby->group;
				register short **groups __asm__("$5") = MobyGroupData;
				short *pGroup = groups[groupNo];
				register vec4 *zeroAddr __asm__("$3") = &ZeroVec;
				s128 average;
				VU0_ASM("lqc2 %0,0(%1)" : "=j"(average) : "r"(zeroAddr), "m"(zeroAddr->v));
				s128 one;
				goto check;
			repeat: {
				moby *member = MobyInstances + (*pGroup & 0x7fff);
				if (!member)
					goto finish;
				int *iface = MobyGetInterface(member->oClass, 12, 0x28);
				if (iface) {
					((hackPosition)iface[9])(member, &memberHackPos);
					s128 a = vecSub3Free(hackPos.v, memberHackPos.v);
					s128 saved[2];
					s128 sq;
					VU0_OP("vmul.xyzw %0,%1,%1" : "=j"(sq) : "j"(a));
					sq = vecSum3SelfFree(sq, one);
					qSqrt(sq);
					saved[0] = sq;
					qWait();
					VU0_ASM("vaddq.x %0,vf0,Q" : "+j"(sq));
					register float threshold __asm__("$f1") = 0.1f;
					float len = vecLowFloat(vecToGpr(sq));
					saved[1] = sq;
					if (len < threshold) {
						average = vecAdd3Free(average, member->pos.v);
						count++;
					}
				}
			}
				++pGroup;
			check: {
				VU0_OP("vmaxw.xyzw %0,vf0,vf0w" : "=j"(one));
				int group = pMoby->group;
				if (group == 255 || group > MobyGroupCnt || !pGroup)
					goto finish;
				/* The high bit terminates a group. Retail also reads the preceding word on entry. */
				if (*(const short *)((u32)pGroup - sizeof(short)) >= 0)
					goto repeat;
				register short **lookup __asm__("$3") = MobyGroupData;
				register short *begin __asm__("$4") = lookup[group];
				if (pGroup == begin)
					goto repeat;
			}
			finish:;
				register Hero *ref __asm__("$3") = MyHero;
				s128 h = vecLoadFree(hackPos.v);
				register s128 pp __asm__("vf1");
				pp = ref->pos.v;
				register float n __asm__("$f1") = count;
				float inv = 1.0f / n;
				n = 0.0f;
				register s32 fr __asm__("$3");
				FLOAT_BITS_ORDERED(fr, inv);
				register s32 tr __asm__("$2") = fr;
				register s128 factor __asm__("vf4");
				VU0_OP("qmtc2.ni %1,%0" : "=j"(factor) : "r"(tr));
				VU0_OP("vmulx.xyz %0,%0,%1x" : "+j"(average) : "j"(factor));
				VU0_OP("vsub.xyz %0,%0,%1" : "+j"(h) : "j"(average));
				VU0_OP("vsub.xyz %0,%0,%1" : "+j"(pp) : "j"(average));
				VU0_OP("vmul.xyzw %0,%0,%1" : "+j"(pp) : "j"(h));
				int acc;
				h = one;
				VU0_OP("vadday.x ACC,%1,%1y" : "=l"(acc) : "j"(pp));
				VU0_OP("vmaddz.x %0,%1,%0z" : "+j"(pp) : "j"(h), "l"(acc));
				s128 dot = pp;
				s128 saved[1];
				float dp = vecXFloatVu(dot);
				saved[0] = dot;
				if (dp < n)
					continue;
			}
		}
		if (pcVar->commandType == 10) {
			if (MyHero->stateType != 9 && (MyHero->hotspots.noStand || MyHero->ground.slope > 0.87266463f ||
										   fastAbs(MyHero->ground.height - ((vec4f *)&pMoby->pos)->z) > 4.0f))
				continue;
			vec4 from, to;
			s128 one = rayOne;
			register s128 cg __asm__("vf1") = MyHero->cg.v;
			register s128 two __asm__("vf5");
			register s128 a __asm__("vf6");
			register s128 pos __asm__("vf3");
			register s128 pt __asm__("vf4");
			register s128 delta __asm__("vf2");
			VU0_OP("qmtc2.ni %1,%0" : "=j"(two) : "r"(0x40000000));
			VU0_OP("vmove.xyzw %0,%1" : "=j"(a) : "j"(cg));
			vecStore(from.v, cg);
			VU0_OP("vaddx.z %0,%0,%1x" : "+j"(a) : "j"(two));
			from.v = a;
			pos = pMoby->pos.v;
			VU0_OP("vmove.xyzw %0,%1" : "=j"(pt) : "j"(pos));
			VU0_OP("vaddx.z %0,%0,%1x" : "+j"(pt) : "j"(two));
			vecStore(to.v, pos);
			VU0_OP("vmove.xyzw %0,%1" : "=j"(delta) : "j"(pt));
			VU0_OP("vsub.xyz %0,%0,%1" : "+j"(delta) : "j"(a));
			vecStore(to.v, pt);
			to.v = delta;
			s128 dir = cmdShortenRay(delta, one, to);
			register vec4 *start __asm__("$4") = &from;
			s128 src = from.v;
			register vec4 *end __asm__("$5") = &to;
			s128 result = vecAdd3Free(src, dir);
			vecStore(to.v, result);
			if (CollLine_Fix(start, end, 0, 0, 0) && (!CollOutput.pMoby || CollOutput.pMoby->oClass != 0x268b))
				continue;
		}
		u16 priority = pCmd->priority;
		if (pCmd->priority == resultPriority) {
			if (!pMoby->drawn) {
				if (!out->pMoby->drawn)
					goto compare;
				continue;
			}
			if (!out->pMoby->drawn)
				goto accept;
		compare:;
			{
				register int nearer __asm__("$3") = 1;
				float old = cmdDistanceSquaredXY(out->pMoby->pos.v, MyHero->pos.v);
				if (!(old < dist))
					nearer = 0;
				register int less __asm__("$2") = (u8)nearer;
				if (less)
					continue;
			}
			priority = pCmd->priority;
		}
	accept:;
		register int cmd __asm__("$3") = pcVar->commandType;
		out->pMoby = pMoby;
		resultPriority = (short)priority;
		out->commandType = cmd;
		found = true;
	}
	MB_HeroOnlyCollOff();
	return found;
}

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
/* Not byte-exact yet: 29 instruction words differ from retail (register allocation/scheduling only). */
GAME_SECTION(Bot_ResetGlobalComm) void Bot_ResetGlobalComm()
{
	Bot_Comm_Instance.initialized = 1;
	Bot_Comm_Instance.lastRoleUpdate = -1;
	Bot_Comm_Instance.nextIndex = 0;
	Bot_Comm_Instance.isLocked = 0;
	Bot_Comm_Instance.ignoreVehicles = 0;
	register s128 dir __asm__("vf1");
	register s128 k __asm__("vf2");
	if (MyHero->pMoby) {
		dir = MyHero->pMoby->rMtx.m_v0.v;
		VU0_OP("qmtc2.ni %1, %0" : "=j"(k) : "r"(0x3c888889));
	} else {
		int one = luiBits(0x3f80);
		int y = zeroBits();
		s128 xy = wordsMergeLowNewFree(y, one);
		int z = zeroBits();
		s128 zw;
		MMI_OP("pextlw %0, $0, %1" : "=r"(zw) : "r"(z));
		s128 v = wordsJoinLowFree(zw, xy);
		VU0_OP("qmtc2.ni %1, %0" : "=j"(dir) : "r"(v));
		VU0_OP("qmtc2.ni %1, %0" : "=j"(k) : "r"(0x3c888889));
	}
	VU0_OP("vmulx.xyz %0, %0, %1x" : "+j"(dir) : "j"(k));
	Bot_Comm_Instance.heroMovement.v = dir;
	Bot_Comm_Instance.botActive = 0;
	Bot_Comm_Instance.lastAttackMsg = -1000;
	Bot_Comm_Instance.nextSpeaker = MB_randRangeInt(1, 2);
	{
		vec4 *pPos = Bot_Comm_Instance.formationPos;
		IssuedCommand **ppCmd = Bot_Comm_Instance.botCommands;
		int i = 3;
		vecStoreZero(Bot_Comm_Instance.heroProjection.v);
		do {
			vecStoreZero(pPos->v);
			i--;
			ppCmd[4] = 0;
			pPos++;
			*ppCmd = 0;
			ppCmd++;
		} while (-1 < i);
	}
	{
		int i = 0;
		do {
			Bot_Comm_Instance.botAbilities[i] = BotSave.botUpgrades[i] != 0;
			i++;
		} while (i < 0x11);
	}
	if (Level == 0xb && mf_activeMissionIndex == 2)
		Bot_Comm_Instance.ignoreVehicles = 1;
	if (g_gameType == 0 && g_gameRules == 0)
		GUI_SetHudPanelVisibility(0, 8, false);
}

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

/* v.w as a float: the high doubleword, rotated so w lands in the low word. */
static inline float vecWFloatGpr(s128 v)
{
	s128 tmp1;
	s128 tmp2;
	float ret;
	MMI_OP("pcpyud %0, %1, %1" : "=r"(tmp1) : "r"(v));
	MMI_OP("prot3w %0, %1" : "=r"(tmp2) : "r"(tmp1));
	MMI_OP("mtc1 %1, %0" : "=f"(ret) : "r"(tmp2));
	return ret;
}

float MB_GetShadowSurface(MobyInstance *pMoby) __asm__("MB_GetShadowSurface");
/* Not byte-exact yet: 29 instruction words differ from retail (register allocation/scheduling only). */
GAME_SECTION(MB_GetShadowSurface) float MB_GetShadowSurface(MobyInstance *pMoby)
{
	int shadowCount;
	float totalShadowArea;
	float rad;
	int i;

	if (!pMoby) return 0.0f;
	shadowCount = GetMobyShadowVolumes(pMoby, (vec4 *)0x70000000);
	if ((unsigned int)(shadowCount - 1) >= 0x40) {
		rad = pMoby->bSphere.rad * 0.0009765625f;
		return rad * 12.566371f * rad;
	}
	totalShadowArea = 0.0f;
	for (i = 0; i < shadowCount; i++) {
		s128 a = ((shadowVolume_t *)0x70000000)[i].a;
		s128 bGpr = ((shadowVolume_t *)0x70000000)[i].b;
		float r2 = vecWFloatGpr(bGpr);
		float r1 = vecWFloatGpr(vecToGprFree(a));
		float area;
		if (r2 == 0.0f) {
			area = r1 * 12.566371f * r1;
		} else {
			struct {
				/* 0x00 */ s128 d;
				/* 0x10 */ s128 q;
			} frame;
			float r;
			s128 b;
			s128 d;
			s128 one;
			float dist;
			r = (r1 + r2) * 0.5f; float s1 = r1 * 6.2831855f * r1; float s2 = r2 * 6.2831855f * r2; one = vecOneFree(); VU0_OP("qmtc2.ni %1, %0" : "=j"(b) : "r"(bGpr)); d = vecSub3Free(a, b); d = vecSquareSelfFree(d); d = vecSum3SelfFree(d, one); qSqrt(d); vecStore(frame.d, d); totalShadowArea = totalShadowArea + s1 + s2; d = qWaitRead(); dist = vecXFloat(vecToGprFree(d)); vecStore(frame.q, d); area = dist * 3.1415927f * 2.0f * r;
		}
		totalShadowArea += area;
	}
	return totalShadowArea;
}

s128 MB_GetRandomShadowSurfacePoint(moby *pMoby, int shadowMask) __asm__("MB_GetRandomShadowSurfacePoint");

static inline s128 mgrsNeg3(s128 v)
{
	VU0_OP("vmulx.xyz %0, %0, %1x" : "+j"(v) : "j"(vecFromBits(0xbf800000)));
	return v;
}

int MB_GetRandomShadowPoints(moby *pMoby, vec4 *points, int numPoints, int shadowMask) __asm__("MB_GetRandomShadowPoints");

/* Fills points[] with numPoints random points inside the moby's shadow volumes picked by shadowMask,
   weighted by volume: spheres, or capsules (two half-sphere caps and the tapered side between them).
   Without usable volumes, fills them with points in the moby's bounding sphere and returns 0. */
/* Not byte-exact yet: 404 instruction words differ from retail (register allocation/scheduling only). */
GAME_SECTION(MB_GetRandomShadowPoints) int MB_GetRandomShadowPoints(moby *pMoby, vec4 *points, int numPoints, int shadowMask)
{
	vec4 *prims = (vec4 *)0x70000000;
	int shadowCount;
	float shadowVolume[64][4];
	float totalShadowVolume;
	int i;
	int k;
	s128 one;

	if (!pMoby || !points)
		return 0;
	shadowCount = GetMobyShadowVolumes(pMoby, prims);
	if ((unsigned int)(shadowCount - 1) >= 0x40 || !shadowMask || !(shadowMask & ((unsigned int)0xffffffff << (32 - shadowCount) >> (32 - shadowCount)))) {
		vec4 *p = points;
		for (k = numPoints; k > 0; k--, p++) {
			MB_randSphere(*p, 0.0f, pMoby->bSphere.rad * 0.0009765625f);
			p->v = vecAdd3(p->v, vecScale3(*(s128 *)&pMoby->bSphere, vecFromBits(0x3a800000)));
		}
		return 0;
	}
	totalShadowVolume = 0.0f;
	one = vecOneFree();
	for (i = 0; i < shadowCount; i++) {
		float rad0;
		float rad1;
		shadowVolume[i][0] = 0.0f;
		if (!((shadowMask >> i) & 1))
			continue;
		rad1 = ((vec4f *)&prims[i * 2 + 1])->w;
		rad0 = ((vec4f *)&prims[i * 2])->w;
		if (rad1 == 0.0f) {
			float sphereVol = rad0 * 4.18877983f * rad0 * rad0;
			shadowVolume[i][1] = sphereVol;
			shadowVolume[i][0] = sphereVol + shadowVolume[i][0];
		} else {
			float capVol0 = rad0 * 2.09440565f * rad0 * rad0;
			float capVol1 = rad1 * 2.09440565f * rad1 * rad1;
			float avgRad = (rad0 + rad1) * 0.5f;
			s128 axisDelta = vecSub3(prims[i * 2].v, prims[i * 2 + 1].v);
			s128 axisLen;
			float cylVol;
			shadowVolume[i][1] = capVol0;
			shadowVolume[i][2] = capVol1;
			shadowVolume[i][0] = capVol0 + shadowVolume[i][0] + capVol1;
			qSqrt(vecDot3(axisDelta, axisDelta, one));
			qWait();
			VU0_OP("vaddq.x %0, vf0, Q" : "=j"(axisLen));
			cylVol = vecXFloat(axisLen) * 3.1415927f;
			cylVol = cylVol * avgRad * avgRad;
			shadowVolume[i][0] = shadowVolume[i][0] + cylVol;
			shadowVolume[i][3] = cylVol;
		}
		totalShadowVolume += shadowVolume[i][0];
	}
	one = vecOneFree();
	for (k = 0; k < numPoints; k++) {
		vec4 *out = &points[k];
		vec4 *v0;
		vec4 *v1;
		float rad0;
		float rad1;
		float pickVolume = MB_randRange(0.0f, totalShadowVolume);
		for (i = 0; i < shadowCount; i++) {
			if (pickVolume < shadowVolume[i][0])
				break;
			pickVolume -= shadowVolume[i][0];
		}
		v0 = &prims[i * 2];
		v1 = &prims[i * 2 + 1];
		rad0 = ((vec4f *)v0)->w;
		rad1 = ((vec4f *)v1)->w;
		if (rad1 == 0.0f) {
			MB_randSphere(*out, 0.0f, rad0);
			out->v = vecAdd3(out->v, v0->v);
			continue;
		}
		{
			float capVol0 = shadowVolume[i][1];
			float capVol1 = shadowVolume[i][2];
			float pickShadow = MB_randRange(0.0f, shadowVolume[i][0]);
			vec4 axis;
			vec4 perp;
			vec4 side;
			vec4 center;
			float normHeight;
			float radius;
			float ang;
			s128 sinCos;
			if (pickShadow < capVol0) {
				MB_randSphere(*out, 0.0f, rad0);
				if (vecXFloat(vecDot3(vecSub3(v1->v, v0->v), out->v, one)) > 0.0f)
					out->v = mgrsNeg3(out->v);
				out->v = vecAdd3(out->v, v0->v);
				continue;
			}
			pickShadow -= capVol0;
			if (pickShadow < capVol1) {
				MB_randSphere(*out, 0.0f, rad1);
				if (vecXFloat(vecDot3(vecSub3(v1->v, v0->v), out->v, one)) < 0.0f)
					out->v = mgrsNeg3(out->v);
				out->v = vecAdd3(out->v, v1->v);
				continue;
			}
			normHeight = MB_randRange(0.0f, 1.0f);
			axis.v = vecSub3(v1->v, v0->v);
			((vec4f *)&axis)->w = 0.0f;
			{
				s128 lenSq = vecDot3(axis.v, axis.v, one);
				qInvSqrt(lenSq);
				if (vecBits(lenSq)) {
					qWait();
					axis.v = qScale3Free(axis.v);
				} else {
					axis.v = vecZero3Free();
				}
			}
			if (((vec4f *)&axis)->z < 1.0f) {
				float perpAngle = FastAddRots(FastArcTan(((vec4f *)&axis)->x, ((vec4f *)&axis)->y), 1.5707964f);
				sinCos = vecSinCos(vecFromBits(floatBits(perpAngle)));
				perp.v = vecRowXyz0(vecYFloat(sinCos), vecXFloat(sinCos), 0.0f);
			} else {
				perp.v = vecRowXyz0(1.0f, 0.0f, 0.0f);
			}
			((vec4f *)&perp)->w = 0.0f;
			VU0_OP("vopmula.xyz ACC, %1, %2\n\tvopmsub.xyz %0, %2, %1" : "=j"(side.v) : "j"(perp.v), "j"(axis.v));
			((vec4f *)&side)->w = 0.0f;
			center.v = Lerp___dupe3(v0->v, v1->v, normHeight);
			((vec4f *)&center)->w = 1.0f;
			radius = MB_randRange(0.0f, Lerp___dupe2(rad0, rad1, normHeight));
			ang = MB_randRot();
			sinCos = vecSinCos(vecFromBits(floatBits(ang)));
			{
				s128 ringPos = vecRowXyz0(vecYFloat(sinCos) * radius, vecXFloat(sinCos) * radius, 0.0f);
				accMulX(perp.v, ringPos);
				accMaddY(side.v, ringPos);
				accMaddZ(axis.v, ringPos);
				out->v = accAddW(ringPos);
			}
			out->v = vecAdd3(out->v, center.v);
		}
	}
	return 1;
}

/* A random point on the surface of the moby's shadow volumes picked by shadowMask, weighted by area:
   spheres, or capsules (two end caps and the tapered side between them). Falls back to a point in
   the moby's bounding sphere. */
/* Not byte-exact yet: 358 instruction words differ from retail (register allocation/scheduling only). */
GAME_SECTION(MB_GetRandomShadowSurfacePoint) s128 MB_GetRandomShadowSurfacePoint(moby *pMoby, int shadowMask)
{
	vec4 out;
	vec4 *prims = (vec4 *)0x70000000;
	int shadowCount;
	float shadowArea[64][4];
	float totalShadowArea;
	float pickArea;
	int i;
	vec4 *v0;
	vec4 *v1;
	float rad0;
	float rad1;
	s128 one;

	if (!pMoby)
		return out.v;
	shadowCount = GetMobyShadowVolumes(pMoby, prims);
	if ((unsigned int)(shadowCount - 1) >= 0x40 || !shadowMask || !(shadowMask & ((unsigned int)0xffffffff << (32 - shadowCount) >> (32 - shadowCount)))) {
		float boundRad = pMoby->bSphere.rad * 0.0009765625f;
		MB_randSphere(out, boundRad, boundRad);
		out.v = vecAdd3(out.v, vecScale3(*(s128 *)&pMoby->bSphere, vecFromBits(0x3a800000)));
		return out.v;
	}
	totalShadowArea = 0.0f;
	one = vecOneFree();
	for (i = 0; i < shadowCount; i++) {
		shadowArea[i][0] = 0.0f;
		if (!((shadowMask >> i) & 1))
			continue;
		rad1 = ((vec4f *)&prims[i * 2 + 1])->w;
		rad0 = ((vec4f *)&prims[i * 2])->w;
		if (rad1 == 0.0f) {
			float sphereArea = rad0 * 12.566371f * rad0;
			shadowArea[i][1] = sphereArea;
			shadowArea[i][0] = sphereArea + shadowArea[i][0];
		} else {
			float capArea0 = rad0 * 6.2831855f * rad0;
			float capArea1 = rad1 * 6.2831855f * rad1;
			float avgRad = (rad0 + rad1) * 0.5f;
			s128 axisDelta = vecSub3(prims[i * 2].v, prims[i * 2 + 1].v);
			s128 axisLen;
			float cylArea;
			shadowArea[i][1] = capArea0;
			shadowArea[i][2] = capArea1;
			shadowArea[i][0] = capArea0 + shadowArea[i][0] + capArea1;
			qSqrt(vecDot3(axisDelta, axisDelta, one));
			qWait();
			VU0_OP("vaddq.x %0, vf0, Q" : "=j"(axisLen));
			cylArea = vecXFloat(axisLen) * 3.1415927f;
			cylArea = (cylArea + cylArea) * avgRad;
			shadowArea[i][0] = shadowArea[i][0] + cylArea;
			shadowArea[i][3] = cylArea;
		}
		totalShadowArea += shadowArea[i][0];
	}
	pickArea = MB_randRange(0.0f, totalShadowArea);
	for (i = 0; i < shadowCount; i++) {
		if (pickArea < shadowArea[i][0])
			break;
		pickArea -= shadowArea[i][0];
	}
	v0 = &prims[i * 2];
	v1 = &prims[i * 2 + 1];
	rad0 = ((vec4f *)v0)->w;
	rad1 = ((vec4f *)v1)->w;
	if (rad1 == 0.0f) {
		MB_randSphere(out, rad0, rad0);
		out.v = vecAdd3(out.v, v0->v);
		return out.v;
	}
	{
		float capArea0 = shadowArea[i][1];
		float capArea1 = shadowArea[i][2];
		float pickShadow = MB_randRange(0.0f, shadowArea[i][0]);
		vec4 axis;
		vec4 perp;
		vec4 side;
		vec4 center;
		float normHeight;
		float radius;
		float ang;
		s128 sinCos;
		if (pickShadow < capArea0) {
			MB_randSphere(out, rad0, rad0);
			if (vecXFloat(vecDot3(vecSub3(v1->v, v0->v), out.v, vecOneFree())) > 0.0f)
				out.v = mgrsNeg3(out.v);
			out.v = vecAdd3(out.v, v0->v);
			return out.v;
		}
		pickShadow -= capArea0;
		if (pickShadow < capArea1) {
			MB_randSphere(out, rad1, rad1);
			if (vecXFloat(vecDot3(vecSub3(v1->v, v0->v), out.v, vecOneFree())) < 0.0f)
				out.v = mgrsNeg3(out.v);
			out.v = vecAdd3(out.v, v1->v);
			return out.v;
		}
		normHeight = MB_randRange(0.0f, 1.0f);
		one = vecOneFree();
		axis.v = vecSub3(v1->v, v0->v);
		((vec4f *)&axis)->w = 0.0f;
		{
			s128 lenSq = vecDot3(axis.v, axis.v, one);
			qInvSqrt(lenSq);
			if (vecBits(lenSq)) {
				qWait();
				axis.v = qScale3Free(axis.v);
			} else {
				axis.v = vecZero3Free();
			}
		}
		if (((vec4f *)&axis)->z < 1.0f) {
			float perpAngle = FastAddRots(FastArcTan(((vec4f *)&axis)->x, ((vec4f *)&axis)->y), 1.5707964f);
			sinCos = vecSinCos(vecFromBits(floatBits(perpAngle)));
			perp.v = vecRowXyz0(vecYFloat(sinCos), vecXFloat(sinCos), 0.0f);
		} else {
			perp.v = vecRowXyz0(1.0f, 0.0f, 0.0f);
		}
		((vec4f *)&perp)->w = 0.0f;
		VU0_OP("vopmula.xyz ACC, %1, %2\n\tvopmsub.xyz %0, %2, %1" : "=j"(side.v) : "j"(perp.v), "j"(axis.v));
		((vec4f *)&side)->w = 0.0f;
		center.v = Lerp___dupe3(v0->v, v1->v, normHeight);
		((vec4f *)&center)->w = 1.0f;
		radius = Lerp___dupe2(rad0, rad1, normHeight);
		ang = MB_randRot();
		sinCos = vecSinCos(vecFromBits(floatBits(ang)));
		{
			s128 ringPos = vecRowXyz0(vecYFloat(sinCos) * radius, vecXFloat(sinCos) * radius, 0.0f);
			accMulX(perp.v, ringPos);
			accMaddY(side.v, ringPos);
			accMaddZ(axis.v, ringPos);
			out.v = accAddW(ringPos);
		}
		out.v = vecAdd3(out.v, center.v);
		return out.v;
	}
}

int MB_GetRandomShadowSurfacePoints(moby *pMoby, vec4 *points, int numPoints, int shadowMask) __asm__("MB_GetRandomShadowSurfacePoints");

/* Fills points[] with numPoints random points on the surface of the moby's shadow volumes picked by
   shadowMask, weighted by area (see MB_GetRandomShadowSurfacePoint). Without usable volumes, fills
   them with points in the moby's bounding sphere and returns 0. */
/* Not byte-exact yet: 403 instruction words differ from retail (register allocation/scheduling only). */
GAME_SECTION(MB_GetRandomShadowSurfacePoints) int MB_GetRandomShadowSurfacePoints(moby *pMoby, vec4 *points, int numPoints, int shadowMask)
{
	vec4 *prims = (vec4 *)0x70000000;
	int shadowCount;
	float shadowArea[64][4];
	float totalShadowArea;
	int i;
	int k;
	s128 one;

	if (!pMoby || !points)
		return 0;
	shadowCount = GetMobyShadowVolumes(pMoby, prims);
	if ((unsigned int)(shadowCount - 1) >= 0x40 || !shadowMask || !(shadowMask & ((unsigned int)0xffffffff << (32 - shadowCount) >> (32 - shadowCount)))) {
		vec4 *p = points;
		for (k = numPoints; k > 0; k--, p++) {
			float boundRad = pMoby->bSphere.rad * 0.0009765625f;
			MB_randSphere(*p, boundRad, boundRad);
			p->v = vecAdd3(p->v, vecScale3(*(s128 *)&pMoby->bSphere, vecFromBits(0x3a800000)));
		}
		return 0;
	}
	totalShadowArea = 0.0f;
	one = vecOneFree();
	for (i = 0; i < shadowCount; i++) {
		float rad0;
		float rad1;
		shadowArea[i][0] = 0.0f;
		if (!((shadowMask >> i) & 1))
			continue;
		rad1 = ((vec4f *)&prims[i * 2 + 1])->w;
		rad0 = ((vec4f *)&prims[i * 2])->w;
		if (rad1 == 0.0f) {
			float sphereArea = rad0 * 12.566371f * rad0;
			shadowArea[i][1] = sphereArea;
			shadowArea[i][0] = sphereArea + shadowArea[i][0];
		} else {
			float capArea0 = rad0 * 6.2831855f * rad0;
			float capArea1 = rad1 * 6.2831855f * rad1;
			float avgRad = (rad0 + rad1) * 0.5f;
			s128 axisDelta = vecSub3(prims[i * 2].v, prims[i * 2 + 1].v);
			s128 axisLen;
			float cylArea;
			shadowArea[i][1] = capArea0;
			shadowArea[i][2] = capArea1;
			shadowArea[i][0] = capArea0 + shadowArea[i][0] + capArea1;
			qSqrt(vecDot3(axisDelta, axisDelta, one));
			qWait();
			VU0_OP("vaddq.x %0, vf0, Q" : "=j"(axisLen));
			cylArea = vecXFloat(axisLen) * 3.1415927f;
			cylArea = (cylArea + cylArea) * avgRad;
			shadowArea[i][0] = shadowArea[i][0] + cylArea;
			shadowArea[i][3] = cylArea;
		}
		totalShadowArea += shadowArea[i][0];
	}
	one = vecOneFree();
	for (k = 0; k < numPoints; k++) {
		vec4 *out = &points[k];
		vec4 *v0;
		vec4 *v1;
		float rad0;
		float rad1;
		float pickArea = MB_randRange(0.0f, totalShadowArea);
		for (i = 0; i < shadowCount; i++) {
			if (pickArea < shadowArea[i][0])
				break;
			pickArea -= shadowArea[i][0];
		}
		v0 = &prims[i * 2];
		v1 = &prims[i * 2 + 1];
		rad0 = ((vec4f *)v0)->w;
		rad1 = ((vec4f *)v1)->w;
		if (rad1 == 0.0f) {
			MB_randSphere(*out, rad0, rad0);
			out->v = vecAdd3(out->v, v0->v);
			continue;
		}
		{
			float capArea0 = shadowArea[i][1];
			float capArea1 = shadowArea[i][2];
			float pickShadow = MB_randRange(0.0f, shadowArea[i][0]);
			vec4 axis;
			vec4 perp;
			vec4 side;
			vec4 center;
			float normHeight;
			float radius;
			float ang;
			s128 sinCos;
			if (pickShadow < capArea0) {
				MB_randSphere(*out, rad0, rad0);
				if (vecXFloat(vecDot3(vecSub3(v1->v, v0->v), out->v, one)) > 0.0f)
					out->v = mgrsNeg3(out->v);
				out->v = vecAdd3(out->v, v0->v);
				continue;
			}
			pickShadow -= capArea0;
			if (pickShadow < capArea1) {
				MB_randSphere(*out, rad1, rad1);
				if (vecXFloat(vecDot3(vecSub3(v1->v, v0->v), out->v, one)) < 0.0f)
					out->v = mgrsNeg3(out->v);
				out->v = vecAdd3(out->v, v1->v);
				continue;
			}
			normHeight = MB_randRange(0.0f, 1.0f);
			axis.v = vecSub3(v1->v, v0->v);
			((vec4f *)&axis)->w = 0.0f;
			{
				s128 lenSq = vecDot3(axis.v, axis.v, one);
				qInvSqrt(lenSq);
				if (vecBits(lenSq)) {
					qWait();
					axis.v = qScale3Free(axis.v);
				} else {
					axis.v = vecZero3Free();
				}
			}
			if (((vec4f *)&axis)->z < 1.0f) {
				float perpAngle = FastAddRots(FastArcTan(((vec4f *)&axis)->x, ((vec4f *)&axis)->y), 1.5707964f);
				sinCos = vecSinCos(vecFromBits(floatBits(perpAngle)));
				perp.v = vecRowXyz0(vecYFloat(sinCos), vecXFloat(sinCos), 0.0f);
			} else {
				perp.v = vecRowXyz0(1.0f, 0.0f, 0.0f);
			}
			((vec4f *)&perp)->w = 0.0f;
			VU0_OP("vopmula.xyz ACC, %1, %2\n\tvopmsub.xyz %0, %2, %1" : "=j"(side.v) : "j"(perp.v), "j"(axis.v));
			((vec4f *)&side)->w = 0.0f;
			center.v = Lerp___dupe3(v0->v, v1->v, normHeight);
			((vec4f *)&center)->w = 1.0f;
			radius = Lerp___dupe2(rad0, rad1, normHeight);
			ang = MB_randRot();
			sinCos = vecSinCos(vecFromBits(floatBits(ang)));
			{
				s128 ringPos = vecRowXyz0(vecYFloat(sinCos) * radius, vecXFloat(sinCos) * radius, 0.0f);
				accMulX(perp.v, ringPos);
				accMaddY(side.v, ringPos);
				accMaddZ(axis.v, ringPos);
				out->v = accAddW(ringPos);
			}
			out->v = vecAdd3(out->v, center.v);
		}
	}
	return 1;
}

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

/* Length of v.xyz. */
static inline float rppLength(s128 v, s128 one, vec4 *work)
{
	VU0_OP("vmul.xyzw %0, %1, %1" : "=j"(v) : "j"(v));
	v = vecSum3SelfFree(v, one);
	qSqrt(v);
	work[0].v = v;
	qWait();
	VU0_OP("vaddq.x %0, vf0, Q" : "+j"(v));
	work[1].v = v;
	return vecLowFloat(vecToGprFree(v));
}

static inline float rppSampleLength(s128 v, s128 &one, vec4 *work)
{
	VU0_OP("vmul.xyzw %0, %1, %1" : "=j"(v) : "j"(v));
	register s128 unit __asm__("vf3") = vecLoad(one);
	VU0_ASM("vadday.x ACC, %0, %0y\n\tvmaddz.x %0, %1, %0z" : "+j"(v) : "j"(unit));
	qSqrt(v);
	work[0].v = v;
	qWait();
	VU0_OP("vaddq.x %0, vf0, Q" : "+j"(v));
	register float result __asm__("$f0") = vecXFloatVu(v);
	work[1].v = v;
	return result;
}

static inline int rppInside(s128 p, s128 &one, float r, vec4 *work)
{
	bool flag = rppSampleLength(p, one, work) <= r;
	return flag;
}

/* (x, y, z, 0). */
static inline s128 rppVec3(float x, float y, float z)
{
	register int xx __asm__("$2");
	FLOAT_BITS_REG(xx, x);
	register int yy __asm__("$6");
	FLOAT_BITS_REG(yy, y);
	register s128 xy __asm__("$3");
	MMI_ASM("pextlw %0,%1,%2" : "=r"(xy) : "r"(yy), "r"(xx));
	register int zz __asm__("$8");
	FLOAT_BITS_REG(zz, z);
	register s128 zw __asm__("$2");
	MMI_ASM("pextlw %0,$0,%1" : "=r"(zw) : "r"(zz));
	register s128 all __asm__("$9");
	MMI_ASM("pcpyld %0,%1,%2" : "=r"(all) : "r"(zw), "r"(xy));
	register s128 p __asm__("vf3");
	VU0_OP("qmtc2.ni %1,%0" : "=j"(p) : "r"(all));
	register s128 res __asm__("vf2");
	VU0_ASM("vmove.xyzw %0,%1" : "=j"(res) : "j"(p));
	return res;
}

/* A random offset inside the sphere of radius r. */
static inline s128 rppInSphere(float r, s128 &one, vec4 *work)
{
	s128 p;
	float nr = -r;
	do {
		float x = MB_randRange(nr, r);
		float y = MB_randRange(nr, r);
		float z = MB_randRange(nr, r);
		p = rppVec3(x, y, z);
	} while (!(u8)rppInside(p, one, r, work));
	return p;
}

/* Up to maxPoints random points inside the moby's enabled collision prims (those in primMask), about
   pointDensity per unit of volume, each prim picked in proportion to its volume. */
/* Not byte-exact yet: 8 instruction words differ from retail. */
GAME_SECTION(MB_randPrimPoints)
int MB_randPrimPoints(MobyInstance *pMoby, float pointDensity, int maxPoints, vec4 *pPoints, int primMask)
{
	int *collData = (int *)pMoby->pClass->collision;
	int primCnt;
	typedef struct collisionScratch {
		/* 0x00 */ float volumes[20];
		/* 0x50 */ int *pointers[20];
	} collisionScratch_t;
	collisionScratch_t data;
	float tVol;
	int pointCnt;
	/* Length, root, sphere offset, cylinder sample, unit, first joint, cylinder offset. */
	vec4 work[7];
	int iPrim;
	int iPoint;
	if (!collData)
		return 0;
	if (collData[1] <= 0)
		return 0;
	collData += 4;
	tVol = 0.0f;
	primCnt = 0;
	{
		register int iPrim __asm__("$13");
		register int terminator __asm__("$12");
		register float scaleFactor __asm__("$f5") = 0.0009765625f;
		register float halfPi __asm__("$f6") = 1.5707964f;
		iPrim = 0;
		do {
			int *prim = collData + 1;
			register int flags __asm__("$2") = prim[-1];
			register int type __asm__("$6") = flags & 0xff;
			int skip = ((primMask >> iPrim) & 1) == 0;
			terminator = flags < 0;
			register int flag __asm__("$4") = 0x20000;
			flags &= flag;
			if (!skip && flags) {
				register int bytes __asm__("$11") = primCnt << 2;
				register char *where __asm__("$2") = (char *)&data + bytes;
				*(int **)(where + sizeof(data.volumes)) = collData;
				{
					if (type == 3)
						goto cylinder;
					if (type < 4)
						goto first;
					register int joint __asm__("$2") = 4;
					if (type == joint)
						goto bone;
					goto unclassified;
				}
			first:
				if (type < 0)
					goto volumeEnd;
				{
					register int hires __asm__("$2") = type < 2;
					float r;
					if (hires) {
						register s128 val __asm__("vf1") = *(s128 *)&prim[3];
						register s128 av __asm__("vf2") = ({
							register s32 from_ __asm__("$3");
							FLOAT_BITS_REG(from_, pMoby->scale * scaleFactor);
							register s32 to_ __asm__("$2") = from_;
							s128 val_;
							VU0_OP("qmtc2.ni %1,%0" : "=j"(val_) : "r"(to_));
							val_;
						});
						VU0_OP("vmulx.xyzw %0,%0,%1x" : "+j"(val) : "j"(av));
						register s128 wb __asm__("$2");
						VU0_OP("qmfc2.ni %0,%1" : "=r"(wb) : "j"(val));
						register s128 hi __asm__("$4");
						MMI_OP("pcpyud %0,%1,%1" : "=r"(hi) : "r"(wb));
						register s128 ww __asm__("$3");
						MMI_OP("prot3w %0,%1" : "=r"(ww) : "r"(hi));
						VU0_OP("mtc1 %1,%0" : "=f"(r) : "r"(ww));
					} else {
						r = ((float *)prim)[2] * pMoby->scale * scaleFactor;
					}
					register float k __asm__("$f0") = 4.1887903f;
					data.volumes[primCnt] = r * k * r * r;
					goto volumeEnd;
				}
			cylinder: {
				float r;
				float h;
				float scalar = pMoby->scale;
				register int vbytes __asm__("$11") = primCnt * 4;
				register float *dest __asm__("$4") = (float *)((int)&data + vbytes);
				s128 val = vecLoad(*(s128 *)&prim[3]);
				register int from_ __asm__("$3");
				FLOAT_BITS_ORDERED(from_, scalar);
				register s32 to_ __asm__("$2") = from_;
				register float k __asm__("$f2") = 4.187743f;
				register s128 av __asm__("vf2");
				float sh = scalar * scaleFactor;
				VU0_OP("qmtc2.ni %1,%0" : "=j"(av) : "r"(to_));
				VU0_OP("vmulx.xyz %0,%0,%1x" : "+j"(val) : "j"(av));
				h = ((float *)prim)[0];
				register s128 wb __asm__("$6");
				VU0_OP("qmfc2.ni %0,%1" : "=r"(wb) : "j"(val));
				register s128 hi __asm__("$3");
				MMI_ASM("pcpyud %0,%1,%1" : "=r"(hi) : "r"(wb));
				register s128 rr __asm__("$2");
				MMI_ASM("prot3w %0,%1" : "=r"(rr) : "r"(hi));
				register float v0 __asm__("$f0");
				VU0_OP("mtc1 %1,%0" : "=f"(v0) : "r"(rr));
				r = v0 * pMoby->scale * scaleFactor;
				h *= sh;
				*dest = r * k * r * r + r * halfPi * r * h;
				goto volumeEnd;
			}
			bone: {
				float r;
				float h;
				float scale = pMoby->scale * scaleFactor;
				mtx4 *jc = pMoby->jointCache;
				mtx4 *pa = (mtx4 *)((((short *)prim)[0] << 6) + (int)jc);
				int index = ((short *)prim)[1];
				s128 va = vecLoad(pa->m_v3.v);
				mtx4 *pb = (mtx4 *)((index << 6) + (int)jc);
				register s128 vb __asm__("vf2") = vecLoadFree(pb->m_v3.v);
				float scalar = scale;
				int rawBits;
				__builtin_memcpy(&rawBits, &scalar, 4);
				register int bb __asm__("$2") = rawBits;
				register s128 s __asm__("vf3");
				VU0_ASM("qmtc2.ni %1,%0" : "=j"(s) : "r"(bb));
				s128 a = vecScale3Free(va, s);
				s128 b = vecScale3Free(vb, s);
				h = rppLength(vecSub3(a, b), vecOneFree(), work);
				r = ((float *)prim)[2] * pMoby->scale * scaleFactor;
				data.volumes[primCnt] = r * halfPi * r * h;
				goto volumeEnd;
			}
			volumeEnd:;
			unclassified:;
				tVol += data.volumes[primCnt];
				primCnt++;
			}

			collData += 8;
			iPrim++;
		} while (!terminator);
	}
	pointCnt = (int)(pointDensity * tVol + 0.5f);
	if (pointCnt > maxPoints)
		pointCnt = maxPoints;
	for (iPoint = 0; iPoint < pointCnt; iPoint++) {
		float r = MB_randRange(0.0f, tVol);
		int *collData;
		for (iPrim = 0; iPrim < primCnt; iPrim++) {
			if (r < data.volumes[iPrim])
				break;
			r -= data.volumes[iPrim];
		}
		collData = data.pointers[iPrim];
		switch (*(u8 *)collData) {
		case 0:
		case 1:
		case 2: {
			int type = *(u8 *)collData;
			float r;
			int hires = type < 2;
			register s128 off __asm__("vf2");

			if (hires) {
				register s128 input __asm__("vf1") = vecLoadFree(*(s128 *)&collData[4]);
				float scalar = pMoby->scale;
				int rawBits;
				__builtin_memcpy(&rawBits, &scalar, 4);
				register int lo __asm__("$3") = rawBits;
				register s64 hi __asm__("$2") = lo;
				register s128 mult __asm__("vf3");
				VU0_OP("qmtc2.ni %1,%0" : "=j"(mult) : "r"(hi));
				VU0_OP("vmulx.xyzw %0,%1,%2x" : "=j"(off) : "j"(input), "j"(mult));
				register s128 bits __asm__("$2");
				VU0_OP("qmfc2.ni %0,%1" : "=r"(bits) : "j"(off));
				register s128 top __asm__("$4");
				MMI_OP("pcpyud %0,%1,%1" : "=r"(top) : "r"(bits));
				register s128 rw __asm__("$3");
				MMI_OP("prot3w %0,%1" : "=r"(rw) : "r"(top));
				register float raw __asm__("$f0");
				VU0_OP("mtc1 %1,%0" : "=f"(raw) : "r"(rw));
				r = raw * pMoby->scale;
			} else {
				float scale = *(const volatile float *)&pMoby->scale;
				mtx4 *jc = pMoby->jointCache;
				int ix = collData[1];
				mtx4 *at = (mtx4 *)((ix << 6) + (int)jc);
				float raw = ((const volatile float *)collData)[3];
				register s128 input __asm__("vf1") = vecLoad(*(s128 *)&collData[4]);
				off = vecLoad(at->m_v3.v);
				r = raw * scale;
				VU0_OP("vadd.xyz %0,%0,%1" : "+j"(off) : "j"(input));
				register s32 lo __asm__("$4");
				FLOAT_BITS_REG(lo, scale);
				register s32 hi __asm__("$3") = lo;
				register s128 mult __asm__("vf1");
				VU0_ASM("qmtc2.ni %1,%0" : "=j"(mult) : "r"(hi));
				VU0_OP("vmulx.xyz %0,%0,%1x" : "+j"(off) : "j"(mult));
			}
			r *= 0.0009765625f;
			vec4 *dst = (vec4 *)((iPoint << 4) + (int)pPoints);
			register s128 oneV __asm__("vf4");
			VU0_OP("vmaxw.xyzw %0,vf0,vf0w" : "=j"(oneV));
			{
				register s128 b __asm__("$2") = WORDS_CONST_X(0x3a800000);
				vecStore(work[4].v, oneV);
				register s128 scale __asm__("vf3");
				VU0_OP("qmtc2.ni %1,%0" : "=j"(scale) : "r"(b));
				VU0_OP("vmulx.xyz %0,%0,%1x" : "+j"(off) : "j"(scale));
				work[2].v = off;
			}
			{
				mtx3 *mat = &pMoby->rMtx;
				s128 p = rppInSphere(r, work[4].v, work);
				register s128 answer __asm__("vf3");
				VU0_OP("vmove.xyzw %0,%1" : "=j"(answer) : "j"(p));
				register s128 offset __asm__("vf4") = vecLoadFree(work[2].v);
				VU0_ASM("vadd.xyz %0,%0,%1" : "+j"(answer) : "j"(offset));
				accMulX(pMoby->rMtx.m_v0.v, answer);
				accMaddY(mat->m_v1.v, answer);
				accMaddZ(mat->m_v2.v, answer);
				register s128 mpos __asm__("vf2") = vecLoadFree(pMoby->pos.v);
				answer = accAddW(answer);
				VU0_ASM("vadd.xyz %0,%0,%1" : "+j"(answer) : "j"(mpos));
				dst->v = answer;
			}
			break;
		}
		case 3: {
			float low0 = 0.0f;
			register s128 ib __asm__("$4") = WORDS_CONST_X(0x3a800000);
			float scalar = pMoby->scale;
			float r;
			float h;
			float randh;

			register s128 temp __asm__("vf2");
			s128 ofs;
			temp = vecLoad(*(s128 *)&collData[4]);
			register float low __asm__("$f12") = low0;
			ofs = vecScale3Free(temp, ({
									register int rawBits __asm__("$3");
									FLOAT_BITS_ORDERED(rawBits, scalar);
									register int to_ __asm__("$2") = rawBits;
									register s128 val_ __asm__("vf1");
									VU0_OP("qmtc2.ni %1,%0" : "=j"(val_) : "r"(to_));
									val_;
								}));
			h = ((float *)collData)[1] * pMoby->scale;
			register s128 bits __asm__("$5");
			VU0_OP("qmfc2.ni %0,%1" : "=r"(bits) : "j"(ofs));
			register s128 upper __asm__("$3");
			MMI_OP("pcpyud %0,%1,%1" : "=r"(upper) : "r"(bits));
			register s128 rotated __asm__("$2");
			float rw;
			MMI_ASM("prot3w %1,%2\n\tmtc1 %1,%0" : "=f"(rw), "=&r"(rotated) : "r"(upper));
			ofs = vecScale3Free(ofs, ({
									register s128 scale __asm__("vf1");
									VU0_ASM("qmtc2.ni %1,%0" : "=j"(scale) : "r"(ib));
									scale;
								}));
			work[6].v = ofs;
			r = rw * pMoby->scale;
			h *= 0.0009765625f;
			r *= 0.0009765625f;
			float radius = fastSqrt(MB_randRange(low, r * r));
			randh = MB_randRange(0.0f, h);
			{
				float ang = MB_randRot();

				register int angle __asm__("$4");
				FLOAT_BITS_ORDERED(angle, ang);
				register int zA __asm__("$3") = fastZero();
				register s128 zB __asm__("$2") = WORDS_CONST_X(0);
				register s128 _zw __asm__("$5");
				MMI_OP("pextlw %0,%1,%2" : "=r"(_zw) : "r"(zA), "r"(zB));

				register int bh __asm__("$2");
				FLOAT_BITS_ORDERED(bh, randh);
				register s128 arg __asm__("vf15");
				VU0_ASM("qmtc2.ni %1,%0" : "=j"(arg) : "r"(angle));
				register int hBits __asm__("$7") = bh;
				register s128 pair __asm__("$4");
				VU0_ASM("vcallms %2\n\tqmfc2.i %0,%1" : "=r"(pair), "+j"(arg) : "i"(VU0_SIN_COS));
				float sn;
				VU0_ASM("mtc1 %1,%0" : "=f"(sn) : "r"(pair));
				register s128 rot __asm__("$2");
				MMI_ASM("prot3w %0,%1" : "=r"(rot) : "r"(pair));
				float cs;
				VU0_OP("mtc1 %1,%0" : "=f"(cs) : "r"(rot));
				float xx = cs * radius;
				register float yy __asm__("$f0") = sn * radius;
				/* Only XYZ are used. Seed W from pos instead of the uninitialized scratch lane. */
				register s128 t __asm__("vf1") = vecLoad(pMoby->pos.v);
				register s128 pos __asm__("vf3") = vecLoad(pMoby->pos.v);
				register int offset __asm__("$6") = iPoint << 4;
				vec4 *dest = (vec4 *)(offset + (int)pPoints);
				register int by __asm__("$8");
				FLOAT_BITS_REG(by, yy);
				register int bx __asm__("$9");
				FLOAT_BITS_ORDERED(bx, xx);
				register s128 xy __asm__("$2");
				MMI_OP("pextlw %0,%1,%2" : "=r"(xy) : "r"(by), "r"(bx));
				MMI_OP("pcpyld %0,%0,%1" : "+r"(_zw) : "r"(xy));
				((float *)work)[0] = sn;
				((float *)work)[1] = cs;
				register s128 origin __asm__("vf2") = vecLoadFree(work[6].v);
				register s128 packed __asm__("vf4");
				VU0_OP("qmtc2.ni %1,%0" : "=j"(packed) : "r"(_zw));
				VU0_OP("vmove.xyz %0,%1" : "+j"(t) : "j"(packed));
				VU0_OP("qmtc2.ni %1,%0" : "=j"(packed) : "r"(hBits));
				VU0_OP("vaddx.z %0,vf0,%1x" : "+j"(t) : "j"(packed));
				t = vecAdd3Free(t, pos);
				vecStore(work[3].v, t);
				s128 pt = vecAdd3(origin, t);
				dest->v = pt;
			}
			break;
		}
		case 4: {
			float r;

			register int bits __asm__("$3") = *(volatile int *)&pMoby->scale;
			int ia = ((short *)collData)[2];
			register s128 s __asm__("vf2");
			VU0_OP("qmtc2.ni %1,%0" : "=j"(s) : "r"(bits));
			register s128 unit __asm__("vf1") = vecOne();
			register int ib __asm__("$3") = ((short *)collData)[3];
			mtx4 *jc = pMoby->jointCache;
			register mtx3 *mat __asm__("$18") = &pMoby->rMtx;
			work[4].v = unit;
			s128 a = vecScale3Free(jc[ia].m_v3.v, s);
			s128 b0 = vecScale3Free(jc[ib].m_v3.v, s);
			s128 d = vecSub3Free(b0, a);
			work[5].v = a;
			float t = MB_randRange(0.0f, 1.0f);
			s128 ofs;
			d = vecScale3Free(d, ({
								  register s32 from_ __asm__("$3");
								  FLOAT_BITS_ORDERED(from_, t);
								  register s32 to_ __asm__("$2") = from_;
								  register s128 val_ __asm__("vf2");
								  VU0_OP("qmtc2.ni %1,%0" : "=j"(val_) : "r"(to_));
								  val_;
							  }));
			float rad = ((float *)collData)[3];
			r = rad * pMoby->scale;
			r *= 0.0009765625f;
			vec4 *dest = (vec4 *)((iPoint << 4) + (int)pPoints);
			register int b __asm__("$2") = 0x3a800000;
			ofs = vecScale3(vecAdd3(d, vecLoadFree(work[5].v)), ({
								register s128 scale __asm__("vf3");
								VU0_ASM("qmtc2.ni %1,%0" : "=j"(scale) : "r"(b));
								scale;
							}));
			{
				s128 p = rppInSphere(r, work[4].v, work);
				register s128 answer __asm__("vf3");
				VU0_ASM("vmove.xyzw %0,%1" : "=j"(answer) : "j"(p));
				VU0_ASM("vadd.xyz %0,%0,%1" : "+j"(answer) : "j"(ofs));
				accMulX(vecLoadFree(pMoby->rMtx.m_v0.v), answer);
				accMaddY(mat->m_v1.v, answer);
				accMaddZ(mat->m_v2.v, answer);
				register s128 mpos __asm__("vf2") = vecLoadFree(pMoby->pos.v);
				answer = accAddW(answer);
				VU0_ASM("vadd.xyz %0,%0,%1" : "+j"(answer) : "j"(mpos));
				dest->v = answer;
			}
			break;
		}
		}
	}
	return pointCnt;
}

static inline s128 autoV0(float val)
{
	register s32 from_ __asm__("$3");
	FLOAT_BITS_REG(from_, val);
	register s32 to_ __asm__("$2") = from_;
	s128 val_;
	VU0_OP("qmtc2.ni %1,%0" : "=j"(val_) : "r"(to_));
	return val_;
}

typedef struct targetScore {
	/* 0x00 */ moby *pMoby;
	/* 0x04 */ float score;
	/* 0x08 */ targetScore *next;
	/* 0x0c */ targetScore **prev;
	/* 0x10 */ vec4 checkPos;
} targetScore_t;

/* The score pool follows 0x40 bytes of snowDrawState at D_26EFF0. */
extern targetScore_t targetScores[] __asm__("D_26EFF0");
float FastArcSin(float) __asm__("FastArcSin");
void GetMobyBangleStats(moby *, int &, int &) __asm__("GetMobyBangleStats");
moby *MB_autoTarget3D(vec4, vec4, float, float, float, int &, moby **, int, moby **, float, float, int, int *, short,
					  short, short, int) __asm__("MB_autoTarget3D") GAME_SAVE_GPR128;

GAME_SAVE_GPR128_PRIMER(targetScorePrimer);
/* Rank targetable mobys by angle and distance, test visibility and put the selected target first. */
/* Not byte-exact yet: 16 instruction words differ from retail. */
GAME_SECTION(MB_autoTarget3D)
moby *MB_autoTarget3D(vec4 pos, vec4 fwdIn, float maxYawIn, float maxElvIn, float maxDist, int &hitCnt, moby **pHitList,
					  int listMax, moby **pIgnoreList, float scaleElvIn, float scaleYaw, int allowCrates,
					  int *ignoreClassList, short cullDrawn, short groundIsMagnetic, short allowBreakables,
					  int hero_index)
{
	float maxYaw = maxYawIn;
	float maxElv = maxElvIn;
	float scaleElv = scaleElvIn;
	typedef struct targetWork {
		/* 0x00 */ s128 scratch[2];
		/* 0x20 */ int bangleFlags;
		/* 0x24 */ int numBangles;
		/* 0x28 */ targetScore *pListHead;
		/* 0x30 */ vec4 pos;
		/* 0x40 */ vec4 end;
		/* 0x50 */ int *hitCnt;
		/* 0x54 */ int listMax;
		/* 0x58 */ moby **pIgnoreList;
		/* 0x5c */ int allowCrates;
		/* 0x60 */ int *ignoreClassList;
		/* 0x64 */ int cullDrawn;
		/* 0x68 */ int groundIsMagnetic;
		/* 0x6c */ int allowBreakables;
		/* 0x70 */ moby *pTarget;
		/* 0x74 */ float fwdAng;
		/* 0x78 */ float fwdElv;
		/* 0x7c */ int numUsed;
		/* 0x80 */ union {
			/* 0x00 */ vec4 v;
			/* 0x00 */ vec4f c;
		} fwd;
		/* 0x90 */ int low;
	} targetWork_t;
	targetWork_t w;
	*(volatile s128 *)&w.pos.v = pos.v;
	register targetScore *pListTail __asm__("$22") = 0;
	w.fwd.v = fwdIn;
	w.allowBreakables = allowBreakables;
	*(int *volatile *)&w.hitCnt = &hitCnt;
	register int cull __asm__("$2") = cullDrawn;
	*(volatile int *)&w.cullDrawn = cull;
	w.pTarget = 0;
	w.groundIsMagnetic = groundIsMagnetic;
	hitCnt = 0;
	w.listMax = listMax;
	w.pIgnoreList = pIgnoreList;
	w.allowCrates = allowCrates;
	w.ignoreClassList = ignoreClassList;
	float best = 999999.0f;
	w.numUsed = 0;
	w.pListHead = 0;
	moby *pCheck;
	int iMobyLoop;
	TargetVars *tVars;

	float newMaxYaw, newMaxElv;

	register int useHeroGround __asm__("$2") = -1;
	if (w.groundIsMagnetic == useHeroGround) {
		if (g_gameType == 1)
			w.groundIsMagnetic = 0;
		else {
			register Hero *hero __asm__("$4") = g_Hero[hero_index];
			register int mag __asm__("$4") = hero->ground.magnetic;
			w.groundIsMagnetic = mag;
		}
	}
	if (maxYaw == 0.0f)
		return 0;
	if (maxElv == 0.0f)
		return 0;
	if (maxDist == 0.0f)
		return 0;
	float fy = *(volatile float *)&w.fwd.c.y;
	float fx = *(volatile float *)&w.fwd.c.x;
	w.fwdAng = FastArcTan(fx, fy);
	w.fwdElv = FastArcTan(({
							  register s128 argv = w.fwd.v.v;

							  register s128 sq;
							  sq = vecSquareNewFree(argv);
							  sq = vecSum2Free(sq);
							  qSqrt(sq);
							  w.scratch[0] = sq;
							  qWait();
							  VU0_OP("vaddq.x %0,vf0,Q" : "+j"(sq));
							  register s128 bits __asm__("$3");
							  float len;
							  VU0_OP("qmfc2 %1,%2\n\tmtc1 %1,%0" : "=f"(len), "=&r"(bits) : "j"(sq));
							  w.scratch[1] = sq;
							  len;
						  }),
						  w.fwd.c.z);
	pCheck = MobyTargetableList[0];
	iMobyLoop = 0;
	if (pCheck) {
		float zero = 0.0f;
		vec4 checkPos;
		register s128 u __asm__("vf3");
		u = vecOneFree();
		s128 groupOne = u;
		do {

			int isCrate, isBreakable, iMobyType;

			float distCubicFac, yaw, elv, scoreTotal;
			targetScore *pNewElem;
			if (w.cullDrawn && !pCheck->drawn && pCheck->oClass != 0x210d)
				continue;
			int oc = pCheck->oClass;
			w.low = 0;
			if (oc == 0x1a90 || oc == 0x1ade) {
				register int lowA __asm__("$3") = 1;
				w.low = lowA;
			}
			isCrate = MB_isCrate(pCheck);
			isBreakable = 0;
			if (pCheck && pCheck->pClass && pCheck->pClass->type == 22 && (pCheck->modeBits & 0x4000) &&
				pCheck->drawn) {

				GetMobyBangleStats(pCheck, w.bangleFlags, w.numBangles);
				if (w.numBangles > 0) {
					register int lowB __asm__("$4") = 1;
					w.low = lowB;
					isBreakable = 1;
				}
			}
			register int crates __asm__("$6") = w.allowCrates;
			if (isCrate && !crates)
				continue;
			if (isBreakable && !w.allowBreakables)
				continue;
			tVars = MB_getTargetVars(pCheck);
			if (!tVars && !isBreakable)
				continue;
			iMobyType = pCheck && pCheck->pClass ? pCheck->pClass->type : 0;
			if (iMobyType == 13) {
				int heroNo = hero_index;
				register LocalHero **players __asm__("$2") = g_Hero;
				if (!GB_VehicleShouldBeTargetedByTeam(pCheck, players[heroNo]->mpTeam))
					continue;
			} else if (iMobyType != 5 && !isCrate && !isBreakable) {
				bool isOrb = false;
				int *iface = MobyGetInterface(pCheck->oClass, 12, 0x28);
				typedef int (*testOrb)(moby *);
				if (iface && !((testOrb)iface[5])(pCheck) && !((testOrb)iface[3])(pCheck))
					isOrb = true;
				if (!isOrb)
					continue;
			}
			{
				register moby **ignore __asm__("$6") = w.pIgnoreList;
				if (ignore) {
					int i = 0;
					moby *first = *ignore;
					if (!first)
						goto checkClass;
					if (pCheck != first) {
						register moby **cursor __asm__("$4") = ignore;
						for (;;) {
							moby *candidate = *++cursor;
							++i;
							if (!candidate)
								goto checkClass;
							if (pCheck == candidate)
								break;
						}
					}
					register moby **ig __asm__("$3") = w.pIgnoreList;
					if (ig[i])
						continue;
				}
			}
		checkClass: {
			register int *classes __asm__("$4") = *(int *volatile *)&w.ignoreClassList;
			if (classes) {
				int i = 0;
				register int first __asm__("$3") = *classes;
				if (first == -1)
					goto noIgnore;
				register int oc __asm__("$2") = pCheck->oClass;
				if (oc != first) {
					int *cursor = w.ignoreClassList;
					register int target __asm__("$4") = oc;
					int end = -1;
					for (;;) {
						int cls = *++cursor;
						++i;
						if (cls == end)
							goto noIgnore;
						if (target == cls)
							break;
					}
				}
				register int *cl __asm__("$6") = w.ignoreClassList;
				if (cl[i] != -1)
					continue;
			}
		}
		noIgnore:;
			{
				s128 p0 = vecLoadGprFree(pCheck->pos.v);
				checkPos.v = p0;
			}
			{
				register s128 basis __asm__("vf1");
				s128 height;
				register s128 cur __asm__("vf3");
				if (tVars) {
					int mag = w.groundIsMagnetic;
					int sphere = SphericalWorld;
					if (sphere || mag) {
						basis = pCheck->rMtx.m_v2.v;
						int bits = *(volatile int *)&tVars->targetHeight;
						height = vecFromBits(bits);
						cur = checkPos.v;
						goto applyHeight;
					}
					register s128 posZ __asm__("vf9") = checkPos.v;
					s128 hZ = vecFromBitsFree(*(volatile int *)&tVars->targetHeight);
					posZ = vecAddZFree(posZ, hZ);
					checkPos.v = posZ;
				} else if (SphericalWorld || w.groundIsMagnetic) {
					{
						float rad = pCheck->bSphere.rad;
						register float k __asm__("$f1") = 0.0009765625f;
						basis = vecLoad(pCheck->rMtx.m_v2.v);
						height = autoV0(rad * k);
						cur = checkPos.v;
					}
				applyHeight:
					basis = vecScale3Free(basis, height);
					cur = vecAdd3Free(cur, basis);
					checkPos.v = cur;
				} else {
					s128 posZ = checkPos.v;
					height = autoV0(pCheck->bSphere.rad * 0.0009765625f);
					checkPos.v = vecAddZFree(posZ, height);
				}
			}
			s128 one;
			s128 posArg = w.pos.v;
			s128 check = checkPos.v;
			VU0_OP("vsub.xyz %0,%0,%1" : "+j"(check) : "j"(posArg));
			s128 direction = check;
			float dist = ({
				s128 argv = direction;
				s128 argone = groupOne;

				s128 sq;
				sq = vecSquareNewFree(argv);
				s128 a1;
				VU0_OP("vadday.x ACC,%1,%1y" : "=j"(a1) : "j"(sq));
				VU0_OP("vmaddz.x %0,%1,%0z" : "+j"(sq) : "j"(argone), "j"(a1));
				qSqrt(sq);
				w.scratch[0] = sq;
				qWait();
				VU0_OP("vaddq.x %0,vf0,Q" : "+j"(sq));
				one = vecOne();
				float d = vecLowFloat(vecToGpr(sq));
				w.scratch[1] = sq;
				d;
			});
			if (dist > maxDist || dist < 0.1f)
				continue;
			distCubicFac = MB_CubicInterpolate(-2.0f, 0.0f, 1.0f, 0.0f, dist / maxDist);
			yaw = elv = 0.0f;
			if (maxYaw < 3.1415927f || maxElv < 3.1415927f) {
				if (!SphericalWorld) {
					s128 xy = direction;
					float rx = vecLowFloat(xy);
					float ry = vecYFloat(xy);
					yaw = FastDiffRots(FastArcTan(rx, ry), w.fwdAng);
					newMaxYaw = maxYaw;
					if (scaleYaw > elv)
						newMaxYaw = scaleYaw + (newMaxYaw - scaleYaw) * distCubicFac;
					if (yaw >= newMaxYaw)
						continue;
					{
						s128 argv = direction;

						s128 sq;
						sq = vecSquareNewFree(argv);
						sq = vecSum2Free(sq);
						qSqrt(sq);
						w.scratch[0] = sq;
						qWait();
						VU0_ASM("vaddq.x %0,vf0,Q" : "+j"(sq));
						/* Keep the direction in $4 for the same lane extraction as vecZFloat. */
						register s128 zbits __asm__("$4") = direction;
						s128 temp;
						float dz;
						MMI_OP("pextuw %1,$0,%2\n\tmtc1 %1,%0" : "=f"(dz), "=&r"(temp) : "r"(zbits));
						float lenXY = vecLowFloat(vecToGpr(sq));
						w.scratch[1] = sq;
						elv = FastDiffRots(FastArcTan(lenXY, dz), w.fwdElv);
					}
					newMaxElv = maxElv;
					if (scaleElv > zero)
						newMaxElv = scaleElv + (newMaxElv - scaleElv) * distCubicFac;
				} else {

					s128 flatDir = direction;
					s128 up = MB_FindGravity(w.pos, 1);
					s128 p1, p2;
					VU0_OP("vmul.xyzw %0,%1,%2" : "=j"(p1) : "j"(up), "j"(direction));
					register s128 acc1 __asm__("vf10");
					VU0_OP("vadday.x ACC,%1,%1y" : "=j"(acc1) : "j"(p1));
					VU0_OP("vmaddz.x %0,%2,%0z" : "+j"(p1), "+j"(acc1) : "j"(one));
					s128 fwdVec = w.fwd.v.v;
					VU0_OP("vmul.xyzw %0,%1,%2" : "=j"(p2) : "j"(up), "j"(fwdVec));
					float height = vecXFloatVu(p1);
					VU0_OP("vadday.x ACC,%1,%1y" : "+j"(acc1) : "j"(p2));
					VU0_OP("vmaddz.x %0,%1,%0z" : "+j"(p2) : "j"(one), "j"(acc1));
					register float tilt __asm__("$f1") = vecXFloatVu(p2);
					register s32 hb __asm__("$6");
					FLOAT_BITS_REG(hb, height);
					register s32 h __asm__("$2") = hb;
					register s128 factor __asm__("vf9");
					VU0_OP("qmtc2.ni %1,%0" : "=j"(factor) : "r"(h));
					register s32 tb __asm__("$2");
					FLOAT_BITS_REG(tb, tilt);
					register s128 axis __asm__("vf3") = up;
					VU0_OP("vmulx.xyz %0,%0,%1x" : "+j"(axis) : "j"(factor));
					register s32 g __asm__("$3") = tb;
					s128 baseD = flatDir;
					flatDir = vecSub3Free(baseD, axis);
					axis = vecCopy(up);
					VU0_OP("qmtc2.ni %1,%0" : "=j"(factor) : "r"(g));
					VU0_OP("vmulx.xyz %0,%0,%1x" : "+j"(axis) : "j"(factor));
					s128 delta = axis;
					vecStore(w.scratch[0], p1);
					register s128 flatFwdReg __asm__("vf5");
					VU0_OP("vsub.xyz %0,%1,%2" : "=j"(flatFwdReg) : "j"(fwdVec), "j"(axis));
					vecStore(w.scratch[0], p2);

					s128 flatFwd = flatFwdReg;
					float dot = ({
						s128 argv = flatFwd;
						s128 argu = flatDir;
						s128 argone = one;

						s128 p;
						VU0_OP("vmul.xyzw %0,%1,%2" : "=j"(p) : "j"(argv), "j"(argu));
						p = vecSum3SelfFree(p, argone);
						float d = vecLowFloat(vecToGpr(p));
						w.scratch[0] = p;
						d;
					});
					if (dot < elv)
						continue;
					float dirLen = ({
						s128 argv = flatDir;
						s128 argone = one;

						s128 sq;
						sq = vecSquareNewFree(argv);
						sq = vecSum3SelfFree(sq, argone);
						qSqrt(sq);
						w.scratch[0] = sq;
						qWait();
						VU0_OP("vaddq.x %0,vf0,Q" : "+j"(sq));
						float d = vecLowFloat(vecToGpr(sq));
						w.scratch[1] = sq;
						d;
					});
					if (dirLen == zero)
						continue;
					float fwdLen = ({
						s128 argv = flatFwd;
						s128 argone = one;

						s128 sq;
						sq = vecSquareNewFree(argv);
						sq = vecSum3SelfFree(sq, argone);
						qSqrt(sq);
						w.scratch[0] = sq;
						qWait();
						VU0_ASM("vaddq.x %0,vf0,Q" : "+j"(sq));
						w.scratch[1] = sq;
						vecLowFloat(vecToGprFree(sq));
					});
					float yawZero = 0.0f;
					if (fwdLen == yawZero)
						continue;
					yaw = 1.5707964f - FastArcSin(dot / (dirLen * fwdLen));
					newMaxYaw = maxYaw;
					if (scaleYaw > yawZero)
						newMaxYaw = scaleYaw + (newMaxYaw - scaleYaw) * distCubicFac;
					if (yaw >= newMaxYaw)
						continue;
					s128 fwdMatch = vecCopy(vecAdd3Free(vecScale3Free(flatDir, autoV0(fwdLen / dirLen)), delta));
					{
						register s128 sq __asm__("vf1");
						sq = vecSquareFree(fwdMatch);
						sq = vecSum3SelfFree(sq, one);
						qSqrt(sq);
						w.scratch[0] = sq;
						qWait();
						VU0_ASM("vaddq.x %0,vf0,Q" : "+j"(sq));
						s128 p = vecMul4Free(fwdMatch, direction);
						register float matchLen __asm__("$f12") = vecXFloatVu(sq);
						int acc;
						VU0_OP("vadday.x ACC,%1,%1y" : "=l"(acc) : "j"(p));
						matchLen *= dist;
						register s128 argone __asm__("vf3") = groupOne;
						VU0_ASM("vmaddz.x %0,%1,%0z" : "+j"(p) : "j"(argone), "l"(acc));
						w.scratch[1] = sq;
						float dotVal = vecLowFloat(vecToGpr(p));
						w.scratch[0] = p;
						elv = 1.5707964f - FastArcSin(dotVal / matchLen);
					}
					newMaxElv = maxElv;
					if (scaleElv > zero)
						newMaxElv = scaleElv + (newMaxElv - scaleElv) * distCubicFac;
				}
				if (elv >= newMaxElv)
					continue;
			}
			float bias = dist * 0.1f;
			scoreTotal = yaw * 3.0f + elv * 0.2f * dist + bias;
			if (isCrate || w.low)
				scoreTotal *= maxDist * 0.8f;
			/* Reuse the tail once all 32 list nodes are occupied. */
			register int slot __asm__("$3") = w.numUsed;
			if (slot < 32) {
				int used = w.numUsed;
				register int off __asm__("$3") = slot * sizeof(targetScore);
				register targetScore *scores __asm__("$2") = &targetScores[2];
				pNewElem = (targetScore *)((char *)scores + off);
				w.numUsed = used + 1;
			} else {
				pNewElem = pListTail;
				*pNewElem->prev = 0;
			}
			register s128 pt __asm__("$2") = checkPos.v;
			*(volatile s128 *)&pNewElem->checkPos.v = pt;
			pNewElem->pMoby = pCheck;
			pNewElem->score = scoreTotal;
			if (w.pListHead) {
				targetScore *q;
				for (q = w.pListHead; q; q = q->next)
					if (pNewElem->score < q->score)
						break;
				pNewElem->next = q;
				if (q) {
					pNewElem->prev = q->prev;
					*q->prev = pNewElem;
					q->prev = &pNewElem->next;
				} else {
					pListTail->next = pNewElem;
					pNewElem->prev = &pListTail->next;
					pListTail = pNewElem;
				}
			} else {
				w.pListHead = pListTail = pNewElem;
				pListTail->prev = &w.pListHead;
				pListTail->next = 0;
			}
		} while ((pCheck = MobyTargetableList[++iMobyLoop]) != 0);
	}
	if (*(targetScore *volatile *)&w.pListHead) {
		s128 savedUnit;
		savedUnit = vecOneFree();
		do {
			moby *selected = w.pListHead->pMoby;
			if (w.pListHead->score < best) {
				w.end = w.pListHead->checkPos;
				moby *owner = w.pListHead->pMoby;
				if (owner && owner->oClass == 0x2077) {
					s128 center = vecLoad(w.pListHead->checkPos.v);
					float raw = owner->bSphere.rad;
					float inv = 0.0009765625f;
					s128 offset = vecLoad(w.pos.v);
					offset = vecSub3(offset, center);
					raw *= inv;
					s128 dir = vecCopyFree(offset);
					inv = 1.0f;
					vecStore(w.end.v, offset);
					register s128 cp __asm__("vf3") = dir;
					float rad = fastMax(raw, inv);
					register s128 sq __asm__("vf1");
					VU0_OP("vmul.xyzw %0,%1,%1" : "=j"(sq) : "j"(cp));
					register s128 radius __asm__("vf2") = vecFromFloatFree(rad);
					int acc;
					VU0_OP("vadday.x ACC,%1,%1y" : "=l"(acc) : "j"(sq));
					VU0_OP("vmaddz.x %0,%1,%0z" : "+j"(sq) : "j"(savedUnit), "l"(acc));
					qRsqrt(radius, sq);
					int bits = vecBits(sq);
					w.scratch[0] = sq;
					s128 outDir;
					if (bits != 0) {
						qWait();
						outDir = qScale3Free(vecCopy(dir));
					} else
						outDir = vecZero3();
					w.end.v = outDir;
					outDir = vecAdd3Free(outDir, w.pListHead->checkPos.v);
					w.end.v = outDir;
				}
				bool blocked = CollLine_Fix(&w.pos, &w.end, 0x1002, selected, 0) != 0;
				if (blocked && selected->oClass == 0x2008) {
					register float cutoff __asm__("$f1");
					float distance;
					{
						s128 argv = vecSub3Free(w.pListHead->checkPos.v, vecLoadFree(CollOutput.ip.v));
						s128 argone = savedUnit;

						s128 sq;
						VU0_OP("vmul.xyzw %0,%1,%1" : "=j"(sq) : "j"(argv));
						sq = vecSum3SelfFree(sq, argone);
						qSqrt(sq);
						w.scratch[0] = sq;
						qWait();
						VU0_ASM("vaddq.x %0,vf0,Q" : "+j"(sq));
						cutoff = 1.15f;
						s128 bits = vecToGprFree(sq);
						float d = vecLowFloat(bits);
						w.scratch[1] = sq;
						distance = d;
					}
					if (distance < cutoff || (CollOutput.pMoby && CollOutput.pMoby->oClass == 0x2007))
						blocked = false;
				}
				if (blocked)
					goto advance;
				targetScore *winning = w.pListHead;
				w.pTarget = selected;
				best = winning->score;
			}
			{
				register int *cnt __asm__("$6") = w.hitCnt;
				if (pHitList) {
					register int max __asm__("$4") = w.listMax;
					int numHits = *cnt;
					register int fits __asm__("$2") = numHits < max;
					if (fits)
						pHitList[(*cnt)++] = selected;
				}
			}
		advance:
			w.pListHead = w.pListHead->next;
		} while (*(targetScore *volatile *)&w.pListHead);
	}
	if (pHitList) {
		register moby *target __asm__("$6") = w.pTarget;
		if (target) {
			int i = 0;
			int size = w.listMax;
			if (size > 0) {
				register moby *fst __asm__("$2") = pHitList[0];
				moby *first = fst;
				if (fst != target) {
					moby **cursor = pHitList;
					moby *candidate;
					do {
						register int cap __asm__("$6") = w.listMax;
						++cursor;
						register int inBounds __asm__("$2") = ++i < cap;
						if (!inBounds)
							goto missing;
						candidate = *cursor;
						target = w.pTarget;
					} while (candidate != target);
					if (i) {
						pHitList[0] = target;
						*cursor = first;
					}
				}
			}
		missing:
			/* Retail tests capacity here even when the caller supplied a zero limit. */
			if (i == w.listMax) {
				register moby *chosen __asm__("$3") = w.pTarget;
				pHitList[0] = chosen;
			}
		}
		register int *num __asm__("$4") = w.hitCnt;
		register int n __asm__("$6") = *num;
		if (n < w.listMax) {
			register u32 off __asm__("$2") = n * 4;
			*(moby **)(off + (u32)pHitList) = 0;
		}
	}
	return w.pTarget;
}