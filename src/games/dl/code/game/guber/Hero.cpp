#include "common.h"
#include "game_section.h"
#include "game_vu0.h"
#include "../mathfunc_inline.h"
#include "Hero.h"
#include "HeroMath.h"
#include "../mathutil.h"
#include "../path.h"
#include "../mobyutil.h"
#include "../move.h"
#include "HeroInitBodyState.h"
#include "../fastfunc.h"
#include "../update/moby4244.h"
#include "../tuning.h"
#include "RemoteHero.h"
#include "LocalHero.h"
#include "Vehicle.h"
#include "../network/nwObjects.h"
#include "../network/nw.h"
#include "../gameglobals.h"
#include "../globals.h"
#include "../draw.h"
#include "../sound.h"
#include "../help.h"

#include "GadgetBox.h"
#include "GameController.h"
#include "GuberEvent.h"
#include "Guber.h"
#include "../mobyanim_c.h"
#include "../mobyfunc.h"
#include "../missionfunc.h"

s32 PeekGadgetEvent(GadgetBox *, u8, bool, bool, tNW_Player *, s32, GadgetEvent *) __asm__("PeekGadgetEvent___dupe2");
s32 GetGadgetEvent(GadgetBox *, u8, u8, bool, bool, tNW_Player *, s32, GadgetEvent *) __asm__("GetGadgetEvent___dupe2");
bool QueueGadgetEvent(GadgetBox *, u8, PAD *, bool, s32, u8, s16, u8, MobyInstance *, tNW_GadgetEventMessage *) __asm__("QueueGadgetEvent___dupe2");
s32 PeekGadgetEvent(Hero *, u8, bool, GadgetEvent *) __asm__("PeekGadgetEvent");
s32 GetGadgetEvent(Hero *, u8, bool, GadgetEvent *) __asm__("GetGadgetEvent");
bool QueueGadgetEvent(Hero *, u8, s32, s16, u8, tNW_GadgetEventMessage *) __asm__("QueueGadgetEvent");
void PlayBackpackIdle(Hero *) __asm__("PlayBackpackIdle");
s32 GetBackpackAnim(Hero *, s32, s32 &, s32 &) __asm__("GetBackpackAnim");
void MB_transAnim(MobyInstance *, s32, float, s32) __asm__("MB_transAnim");
void SnapAnim(Hero *, s32, s32) __asm__("SnapAnim");
void MobyFreeAnimLayer(MobyAnimLayer *) __asm__("MobyFreeAnimLayer");
void CreateSheepDeathEvent(Hero *, bool, bool) __asm__("CreateSheepDeathEvent");
s32 GetJuggSafeTeam(Hero *) __asm__("GetJuggSafeTeam");
bool FriendlyToTeam(Hero *, s32) __asm__("FriendlyToTeam");
void mp_PlayHelp(Hero *, s32) __asm__("mp_PlayHelp");
void mp_MarkHelpPlayed(Hero *, s32) __asm__("mp_MarkHelpPlayed");
void mp_PlayControllerHelp(Hero *, s32, s32) __asm__("mp_PlayControllerHelp");
bool GB_IsWeaponEnabled(s32) __asm__("GB_IsWeaponEnabled");
s32 GetStartWeaponGadgetId(Hero *) __asm__("GetStartWeaponGadgetId");
void UpdateStateHistory(Hero *) __asm__("UpdateStateHistory");
void TransBackpackAnim(Hero *, s32, s32, float) __asm__("TransBackpackAnim");
extern GameData g_GameControllerData;
extern s32 gameMode;
bool IsPlayerLinkHealthy(Hero *) __asm__("IsPlayerLinkHealthy");
void ClearIdleTweakVals(Hero *) __asm__("ClearIdleTweakVals");
void ResetTweakers(Hero *) __asm__("ResetTweakers");
void DetachManipulator(MobyInstance *, Manipulator *) __asm__("DetachManipulator");
void FeetSounds(Hero *) __asm__("FeetSounds");
s32 IsLoopingAnim(Hero *, s32) __asm__("IsLoopingAnim");
s32 IsTired(Hero *) __asm__("IsTired");
float MB_randRange(float, float) __asm__("MB_randRange");
s32 GetSpecialIdle(Hero *, s32 &) __asm__("GetSpecialIdle");
void FastMemCopy(void *, const void *, s32) __asm__("FastMemCopy");
s32 IsFPSModeActive(Hero *) __asm__("IsFPSModeActive");
void UpdateCameraData(Hero *) __asm__("UpdateCameraData");
void FPS_ResetCameraHeight(Hero *) __asm__("FPS_ResetCameraHeight");
extern float NtscPalSpeedPerSecAdjuster;
void MB_BobMotion(MobyInstance *, float &, float &, float, float, float) __asm__("MB_BobMotion");
void MB_SwingMotion(MobyInstance *, float &, float &, float, float, float) __asm__("MB_SwingMotion");
s32 CoreIdle(Hero *, s32) __asm__("CoreIdle");
void PosEffects(Hero *) __asm__("PosEffects");
void RotEffects(Hero *) __asm__("RotEffects");
extern s32 g_gameRules;
s32 GetSnapJumpDir(Hero *) __asm__("GetSnapJumpDir");
s32 GetSnapJumpSnapWindow(Hero *) __asm__("GetSnapJumpSnapWindow");
s32 Pad_MappedPad(s32, s32) __asm__("Pad_MappedPad");
s32 PadRingBitsOn(s32, s32, s32 *, PAD *) __asm__("PadRingBitsOn");
bool IsGadgetCoopOnly(s32) __asm__("IsGadgetCoopOnly");
bool IsValidGadgetID(s32) __asm__("IsValidGadgetID");
void GUI_SetMainGadget(s32, s32, bool) __asm__("GUI_SetMainGadget");
s32 CrouchJumpTransitions(Hero *) __asm__("CrouchJumpTransitions");
bool RequestGadgetEquip(Hero *, s32) __asm__("RequestGadgetEquip");
void MobyDetachAnimLayer(MobyInstance *, MobyAnimLayer *, s32) __asm__("MobyDetachAnimLayer");
extern s32 PlayerAnimEnvTickCnts[4] __attribute__((section(".sdata")));
MobyAnimLayer *MobyAllocAnimLayer(MobyInstance *) __asm__("MobyAllocAnimLayer");
void MB_PlaySoundsInSeq(MobyInstance *, s32, u16) __asm__("MB_PlaySoundsInSeq");
void TransAnim(Hero *, s32, s32, float, s32) __asm__("TransAnim");
void EndFiringAnim(Hero *) __asm__("EndFiringAnim");
s128 VecLimitLen3(s128, float) __asm__("VecLimitLen3");
s32 IdleCycleFiringTransition(Hero *) __asm__("IdleCycleFiringTransition");
extern float NtscPalAccelAdjuster;
extern float PlayerWalkSpeedTable[2][4];
void GetIdealThrustForWalk(Hero *) __asm__("GetIdealThrustForWalk");
void GetIdealThrustFromPad(Hero *, float, s32) __asm__("GetIdealThrustFromPad");
void Turn(Hero *, float, float, float, s32) __asm__("Turn");
void Turn3D(Hero *, float, float, float, s32) __asm__("Turn3D");
float AccelDeltAng(float &, float, float &, float, float, float, s32) __asm__("AccelDeltAng");
void StrafeTurnTowardCam(Hero *) __asm__("StrafeTurnTowardCam");
extern s32 gShowNetworkDisconnectError;
extern profileStruct_t mpProfiles[8] __asm__("D_001DFD70");
extern s32 mpProfileUsed[4] __attribute__((section(".sdata")));
s32 mp_IsHelpPlayed(Hero *, s32) __asm__("mp_IsHelpPlayed");
void GB_DisplayHelpMsgs(Hero *, s32) __asm__("GB_DisplayHelpMsgs");
void MakeAvailable(GadgetBox *, s32, s32, s32, s32) __asm__("MakeAvailable");
void MPUpgradeGadget(GadgetBox *, s32, MobyInstance *) __asm__("MPUpgradeGadget");
void AddToQuickSelect(s32, s32, s32) __asm__("AddToQuickSelect");
void MakeGadgetAvailable(Hero *, s32, s32, s32) __asm__("MakeGadgetAvailable");
s32 MB_isCrate(MobyInstance *) __asm__("MB_isCrate");
bool mpFPSCam_NetTargetingAnnoyingSpecialCases(Hero *, MobyInstance *, Guber *) __asm__("mpFPSCam_NetTargetingAnnoyingSpecialCases");
extern s32 Level;
extern tNW_GameSettings *g_NW_GameSettings;
void QueueRespawnHelpMess(Hero *) __asm__("QueueRespawnHelpMess");
s32 StateChangeIsLegal(Hero *, s32, s32) __asm__("StateChangeIsLegal");
extern s32 randWeapons[8];
s32 MB_rand(s32) __asm__("MB_rand");
void GiveMeRandomWeapons(Hero *, s32) __asm__("GiveMeRandomWeapons");
s32 HandGadgetID(Hero *) __asm__("HandGadgetID");
float ZRotDiffSpherical(Hero *, vec4 &, s32) __asm__("ZRotDiffSpherical");
float FastSubRots(float, float) __asm__("FastSubRots");
float FastArcTan(float, float) __asm__("FastArcTan");
float FastDiffRots(float, float) __asm__("FastDiffRots");
extern HelpDatum HelpDataMisc[16];
extern u32 TotalPlayTime;
s32 FastDecTimer(s16 &) __asm__("FastDecTimer___dupe2");
void HandleStrafeMovement(Hero *) __asm__("HandleStrafeMovement");
void GetPadFly(Hero *, vec4f &, vec4f &, float) __asm__("GetPadFly");
void ScaleAnim(Hero *, float, float, float, float) __asm__("ScaleAnim");
void ApplyTaper(Hero *, float) __asm__("ApplyTaper");
void ScaleRelativeZ(Hero *, vec4 &, vec4 &, float) __asm__("ScaleRelativeZ");
void ScaleRelativeXY(Hero *, vec4 &, vec4 &, float) __asm__("ScaleRelativeXY");
float RelativeXYComponent(Hero *, vec4 &) __asm__("RelativeXYComponent");
void MulScalarRelativeZ(Hero *, vec4 &, vec4 &, float) __asm__("MulScalarRelativeZ");
void MulScalarRelativeXY(Hero *, vec4 &, vec4 &, float) __asm__("MulScalarRelativeXY");
void ScaleGetHitMomentum(Hero *, vec4 &, float, float, s32) __asm__("ScaleGetHitMomentum");
void MakeVisible(Hero *) __asm__("MakeVisible");
void DeleteGadgets(Hero *) __asm__("DeleteGadgets");
void StripGadgets(GadgetBox *, bool, bool) __asm__("StripGadgets");
void HudAmmo_ClearGadgets(s32) __asm__("HudAmmo_ClearGadgets");
void HudAmmo_UnequipGadget(s32) __asm__("HudAmmo_UnequipGadget");
void WeaponStripMe(Hero *) __asm__("WeaponStripMe");
struct part;
part *SpawnPart_045(vec4 &, float, float *, s32, float) __asm__("SpawnPart_045");
s128 MB_RandomizeVectorRange(float, float) __asm__("MB_RandomizeVectorRange");
void SpawnWaterRings(Hero *, s32, s32) __asm__("SpawnWaterRings");
s32 HudAmmo_GetMainGadget(s32) __asm__("HudAmmo_GetMainGadget");
void DropFlag(Hero *, bool) __asm__("DropFlag");
float SubLerp(float, float, float) __asm__("SubLerp");
float CalcProgressToNextHpLevel(Hero *) __asm__("CalcProgressToNextHpLevel");
void VoidTemporaryWeaponList(Hero *) __asm__("VoidTemporaryWeaponList");
extern s32 TN_difficultyLevel;
extern GadgetBox g_HeroGadgetBox[];
void Init(GadgetBox *) __asm__("Init___dupe38");
void AddPoolMod(GadgetBox *, modBasicType_e, s32, s32) __asm__("AddPoolMod");
void InitGadgetBox(Hero *) __asm__("InitGadgetBox");
bool DeactivateBasicMod(GadgetBox *, s32, modBasicType_e, bool) __asm__("DeactivateBasicMod");
void SetGadgetLevel(GadgetBox *, s32, s32) __asm__("SetGadgetLevel");
bool DeactivateBasicMods(GadgetBox *, s32, bool) __asm__("DeactivateBasicMods");
u64 HasGadget(GadgetBox *, s32) __asm__("HasGadget");
void nwVoiceEnableGlobalChat(s32) __asm__("nwVoiceEnableGlobalChat");
void UnconvertJuggernaut(Hero *) __asm__("UnconvertJuggernaut");
void GetPlayerInput(Hero *) __asm__("func_00525BF8");
void PlayGetHitSound(Hero *) __asm__("PlayGetHitSound");
void ZeroMovement(Hero *) __asm__("ZeroMovement");
void DeleteMoby(MobyInstance *) __asm__("DeleteMoby");
void DeIceMe(Hero *) __asm__("DeIceMe");
extern TN_Data TN_difficultyTuning;
extern s32 g_gameType;
extern float armorDamageTable_MP[];
void DecHitPoints(Hero *, float) __asm__("DecHitPoints");
extern nwGameOptions_t *g_NW_GameOptions;

s32 Cam4_IsLookCamDisabled(s32) __asm__("Cam4_IsLookCamDisabled");
void PlayFootStep(Hero *, s32, s32, s32, s32) __asm__("PlayFootStep");
void QueueSound(Hero *hero, s32 sound, s32 timer, s32 flags) __asm__("QueueSound");
void SetDust(Hero *hero, s16 timer, u8 rate, u8 set_flags, u8 clear_flags, float velocity, float variation) __asm__("SetDust");
MobyInstance *TweakerMoby(Hero *hero, s32 type) __asm__("TweakerMoby");
void PlayJumpLandSound(Hero *hero) __asm__("PlayJumpLandSound");
float RotZRingVal(Hero *hero, s32 frame) __asm__("RotZRingVal");
bool IsMyLookCamDisabled(Hero *hero) __asm__("IsMyLookCamDisabled");

extern tNW_Info g_nwInfo;
extern u32 g_NetMessageId[19];
extern u32 playerStateMessageId[] __asm__("D_002120F8");
s32 NetSendApplicationMessage(u8, HDME, s32, u32, s32, const void *) __asm__("NetSendApplicationMessage");
s32 GB_ConvertToJuggernautMsgCB(NetTypeConnectionInfo *, s32, s32, void *) __asm__("GB_ConvertToJuggernautMsgCB");
float Delt(float &, float, float) __asm__("Delt");
void IncHitPoints(Hero *hero, float hp) __asm__("IncHitPoints");
void ThrustModeAccel(Hero *hero, float accel, float decel) __asm__("ThrustModeAccel");
bool IsOnHoverBike(Hero *hero) __asm__("IsOnHoverBike");
s32 CheckStateHistory(Hero *hero, s32 state, s32 frames) __asm__("CheckStateHistory");
void SendConvertToJuggernaut(Hero *hero) __asm__("SendConvertToJuggernaut");

extern u32 kInvalidUID;
extern _HeroSave HeroSave;
extern s32 gsFrame;
short sound_MobyPlay(u32 sound, u32 flags, MobyInstance *moby) __asm__("sound_MobyPlay");
void sound_KillById(s32 sound, MobyInstance *moby) __asm__("sound_KillById");
void SOUND_PLAY_LOOP(s32 &, MobyInstance *, s32) __asm__("SOUND_PLAY_LOOP");
void KillGadget(Hero *, s32, s32) __asm__("KillGadget");

bool AllowRemoteDeath(Hero *hero, s32 state) __asm__("AllowRemoteDeath");
bool AllowRemoteLedgeGrab(Hero *hero) __asm__("AllowRemoteLedgeGrab");
MobyInstance *GetMoby(Hero *hero) __asm__("GetMoby");
s32 GetTeam(Hero *hero) __asm__("GetTeam___dupe2");
MobyInstance *GetVehicleMoby(Hero *hero) __asm__("GetVehicleMoby");
void InitInstance(Hero *hero) __asm__("InitInstance___dupe3");
s32 getSlot(Hero *hero) __asm__("getSlot");
void KillLongSounds(Hero *hero) __asm__("KillLongSounds");
s32 HandGadgetID(Hero *hero) __asm__("HandGadgetID");
void KillSoundByID(Hero *hero, s32 sound) __asm__("KillSoundByID");
s32 PlaySound(Hero *hero, s32 sound, s32 flags) __asm__("PlaySound");
bool IsWeaponTemp(Hero *hero, s32 weapon) __asm__("IsWeaponTemp");
void ResetWhoHitMe(Hero *hero) __asm__("ResetWhoHitMe");
s32 MobyIsWrench(Hero *hero, MobyInstance *moby) __asm__("MobyIsWrench");
s32 MayaFrameTrigger(Hero *hero, float frame) __asm__("MayaFrameTrigger");
s32 IsSwimming(Hero *hero) __asm__("IsSwimming");
void PlayLoopSound(Hero *hero, s32 index, MobyInstance *moby, s32 sound) __asm__("PlayLoopSound");
void DeleteGadgets(Hero *hero) __asm__("DeleteGadgets");
typedef struct heroPlayerStats { // 0x2a0
	/* 0x000 */ u32 healthReceived;
	/* 0x004 */ u32 damageReceived;
	/* 0x008 */ u32 ammoReceived;
	/* 0x00c */ u32 timeChargeBooting;
	/* 0x010 */ u32 numDeaths;
	/* 0x014 */ u32 weaponKills[20];
	/* 0x064 */ float weaponKillPercentage[20];
	/* 0x0b4 */ u32 ammoUsed[20];
	/* 0x104 */ u32 shotsThatHit[20];
	/* 0x154 */ u32 shotsThatMiss[20];
	/* 0x1a4 */ float shotAccuracy[20];
	/* 0x1f4 */ u32 funcModKills[9];
	/* 0x218 */ u32 funcModUsed[9];
	/* 0x23c */ u32 timeSpentInVehicles[4];
	/* 0x24c */ u32 killsWithVehicleWeaps[4];
	/* 0x25c */ u32 killsFromVehicleSquashing[4];
	/* 0x26c */ u32 killsWhileInVehicle;
	/* 0x270 */ u32 vehicleShotsThatHit[4];
	/* 0x280 */ u32 vehicleShotsThatMiss[4];
	/* 0x290 */ float vehicleShotAccuracy[4];
} heroPlayerStats_t;


extern heroPlayerStats_t ST_PlayerStatistics[2];
extern COLL_DAM_OUT CollDamage[64];
extern u32 kGidObjectTypeMask, kGidObjectTypeShift;
MobyInstance *s_pJuggieSoundMoby __asm__("D_220BB0") GAME_GP_DATA = 0;
s32 D_220BB8 GAME_GP_DATA = 0;
void UpdateReactionEffects(Hero *) __asm__("UpdateReactionEffects");
s32 WhoHitMe(Hero *, MobyInstance *, bool) __asm__("WhoHitMe");
void KillLoopingSounds(Hero *) __asm__("KillLoopingSounds");
modPostFXDef_t &GetModPostFXDefDirectly(s32) __asm__("GetModPostFXDefDirectly");
TargetVars *MB_getTargetVars(MobyInstance *) __asm__("MB_getTargetVars");
s32 IsGameInChallengeMode() __asm__("IsGameInChallengeMode");
void GUI_SetBoltMultiplier(s32, s32) __asm__("GUI_SetBoltMultiplier");
s32 GB_GadgetIdToIndex(s32) __asm__("GB_GadgetIdToIndex");
s32 actuator_dbgplaywave(u32, PAD *) __asm__("actuator_dbgplaywave");
COLL_DAM_OUT *_MB_damage(MobyInstance *, s32, s32) __asm__("_MB_damage");
void MB_initMobyColorFlash(moby *, FlashVars &) __asm__("MB_initMobyColorFlash");
void Camera_StartShake(float, s32, s128, float, float, s32) __asm__("Camera_StartShake");
s32 rand() __asm__("rand");
s32 HandleDamage(Hero *, s32) __asm__("FUN_005185d0");

static inline void queueMorphEvent(Hero *hero, s32 id)
{
	if (FindEvent(hero, 5, false) || FindEvent(hero, 7, false) ||
		FindEvent(hero, 8, false) || FindEvent(hero, 9, false)) return;
	guberEvent_t *event = CreateEvent(hero, id, 0, 0);
	u8 data;
	if (hero->pWhoSheepedMe) {
		data = hero->pWhoSheepedMe->mpIndex;
		write(event, (char *)&data, 1);
	} else {
		data = 0xff;
		write(event, (char *)&data, 1);
	}
	if (hero->sheepMeLongTime) {
		data = 45;
		write(event, (char *)&data, 1);
	} else {
		data = 15;
		write(event, (char *)&data, 1);
	}
	hero->pWhoSheepedMe = 0;
}

static inline COLL_DAM_OUT *applyHeroDamage(MobyInstance *moby, s32 react)
{
	if (moby->collDamage == 0xff || CollDamage[moby->collDamage].pMoby != moby) return 0;
	return _MB_damage(moby, 1, react);
}

/* Not byte-exact yet: 5 instruction words differ from retail. */
GAME_SECTION(FUN_005185d0) s32 HandleDamage(Hero *hero, s32 transition)
{
	if (hero->timers.noDeathTimer) return 0;
	if (hero->stateType == HERO_TYPE_DEATH) return 0;
	if (hero->state == HERO_STATE_DEATHSAND_SINK) return 0;
	if (hero->state == HERO_STATE_CUT_SCENE) return 0;
	if (gameMode || hero->timers.invincibilityTimer) return 0;

	UpdateReactionEffects(hero);
	if (hero->state == HERO_STATE_VEHICLE) return 0;
	if (!hero->timers.postHitInvinc && hero->hitPoints > 0.0f &&
		hero->state != HERO_STATE_FALL && hero->state != HERO_STATE_GET_HIT &&
		hero->state != HERO_STATE_TURRET_DRIVER && hero->state != HERO_STATE_GET_FLATTENED)
		ResetWhoHitMe(hero);

	s8 rocketIndex = -1;
	if (hero->pMoby->collDamage == 0xff) return 0;
	COLL_DAM_OUT *pDam = &CollDamage[hero->pMoby->collDamage];
	register MobyInstance *pWhoReallyHitMe __asm__("$20") = pDam->pDamager;
	if (!pWhoReallyHitMe) return 0;
	if (pDam->pMoby != hero->pMoby) return 0;
	s32 flags = pDam->damageFlags;
	if (!(flags & 9)) return 0;
	bool flattenMe = (flags >> 3) & 1;
	register bool bDamageReduced __asm__("$22") = false;
	float fDamageBeforeReduction = 0.0f;

	if (!flattenMe && pWhoReallyHitMe->oClass != 0x1099 && pWhoReallyHitMe->oClass != 0x1095 &&
		!(pWhoReallyHitMe->oClass == 0x23fa && hero->lastDamagedMeGadgetId == 1) &&
		(hero->stateType == HERO_TYPE_GET_HIT || hero->timers.postHitInvinc) && !(pDam->flags & 0x200)) {
		if (!(pDam->damageHp > hero->lastDamagedMeHp)) return 0;
		fDamageBeforeReduction = pDam->damageHp;
		bDamageReduced = true;
		pDam->damageHp -= hero->lastDamagedMeHp;
	}
	// Campaign repeats the reduction with different gadget exclusions.
	if (!g_gameType && !g_gameRules && !flattenMe &&
		!(pWhoReallyHitMe && pWhoReallyHitMe->oClass == 0x1099) &&
		!(pWhoReallyHitMe && pWhoReallyHitMe->oClass == 0x23fa && hero->lastDamagedMeGadgetId == 1) &&
		(hero->stateType == HERO_TYPE_GET_HIT || hero->timers.postHitInvinc)) {
		if (!(pDam->damageHp > hero->lastDamagedMeHp)) return 0;
		fDamageBeforeReduction = pDam->damageHp;
		bDamageReduced = true;
		pDam->damageHp -= hero->lastDamagedMeHp;
	}
	if (!flattenMe && pWhoReallyHitMe && pWhoReallyHitMe->oClass == 0x23fa && hero->lastDamagedMeGadgetId == 1) {
		if (hero->timers.postHitInvinc > 40) return 0;
		if (pDam && pDam->damageStrength == 3 && hero->lastDamagedMeHp == pDam->damageHp) return 0;
	}
	if (!g_gameType && g_gameRules == 1) {
		register MobyInstance *source __asm__("$16") = pWhoReallyHitMe;
		if (pWhoReallyHitMe->pParent) {
			do {
				source = source->pParent;
			} while (source->pParent);
		}
		TargetVars *pSourceTVars = MB_getTargetVars(source);
		if (pSourceTVars) {
			TargetVars *pHeroTVars = MB_getTargetVars(hero->pMoby);
			if (source->oClass == 0x23f7 && pSourceTVars->team == pHeroTVars->team) return 0;
		}
	}
	if (pDam->damageHp != 0.0f && IsGameInChallengeMode()) {
		HeroSave.boltMultLevel = 0;
		HeroSave.boltMultSubLevel = 0;
		GUI_SetBoltMultiplier(((s32 (**)(Hero *))hero->__vtable)[19](hero), HeroSave.boltMultLevel + 1);
		if (!g_gameType && g_gameRules == 1) {
			GUI_SetBoltMultiplier(0, HeroSave.boltMultLevel + 1);
			GUI_SetBoltMultiplier(1, HeroSave.boltMultLevel + 1);
		}
	}
	if (pDam->damageHp != 0.0f) {
		s32 damage = (s32)pDam->damageHp;
		if (hero->mpIndex < 2)
			ST_PlayerStatistics[hero->mpIndex].damageReceived += damage;
	}
	if (D_220BB8 && !WhoHitMe(hero, pWhoReallyHitMe, flattenMe) && !flattenMe) return 0;
	if (hero->useAcidDamagerGadgetId && (pDam->damageFlags & 0x200)) {
		hero->useAcidDamagerGadgetId = false;
		hero->lastDamagedMeGadgetId = hero->acidDamagerGadgetId;
	}

	hero->pWhoHitMe = pDam->pDamager;
	bool dontReactUntilWeGetNetMessage = true;
	if (hero->isLocal) dontReactUntilWeGetNetMessage = false;
	else if (hero->lastDamagedMeGadgetId == 5 && !(pDam->damageFlags & 0x80000)) {
		bool gunSaysScoreHits = false;
		MobyInstance *gun = hero->pWhoHitMe;
		if (gun && gun->oClass == 0x1097 && gun->pVar && *((u8 *)gun->pVar + 0x49))
			gunSaysScoreHits = true;
		if (!hero->isLocal && gunSaysScoreHits) dontReactUntilWeGetNetMessage = false;
	}
	hero->rocketHitMe = -1;
	if (hero->lastDamagedMeGadgetId == 4 && hero->pWhoHitMe && hero->pWhoHitMe->oClass == 0x108c) {
		rocketIndex = hero->pWhoHitMe->prevState;
		Guber *pObj = GetObject(hero->lastDamagedMeOwnerUID);
		if (pObj && ((pObj->UID & kGidObjectTypeMask) >> kGidObjectTypeShift) == 0 && ((Hero *)pObj)->isLocal)
			hero->rocketHitMe = rocketIndex;
	}
	if ((u32)hero->lastDamagedMeGadgetId < 20) {
		s32 wpnIdx = GB_GadgetIdToIndex(hero->lastDamagedMeGadgetId);
		if ((u32)wpnIdx < 9) ++g_GameControllerData.playerStats.weaponShotsHit[hero->mpIndex][wpnIdx];
	}
	hero->timers.juggernautFadeTimer = 180;
	if (pDam && (pDam->damageFlags & 0x80)) {
		modPostFXDef_t postFXdef = GetModPostFXDefDirectly(7);
		s32 duration = postFXdef.sFXtimer + 18;
		hero->timers.acidTimer = hero->timers.acidTimer < duration ? duration : hero->timers.acidTimer;
		// Track the acid source through at most eight parent links.
		MobyInstance *source = pDam->pDamager;
		MobyInstance *next = source->pParent;
		if (next) {
			source = next->pParent;
			if (source) {
				MobyInstance *next = source->pParent;
				if (next) {
					source = next->pParent;
					if (source) {
						MobyInstance *next = source->pParent;
						if (next) {
							source = next->pParent;
							if (source) {
								MobyInstance *next = source->pParent;
								if (next) {
									source = next->pParent;
									if (!source) source = next;
								}
							} else source = next;
						}
					} else source = next;
				}
			} else source = next;
		}
		hero->pAcidDamager = source;
		hero->acidDamagerGadgetId = hero->lastDamagedMeGadgetId;
	}
	if (pDam && (pDam->damageFlags & 0x20000))
		hero->timers.elecTimer = hero->timers.elecTimer < 60 ? 60 : hero->timers.elecTimer;
	if (pDam && (pDam->damageFlags & 0x800000))
		hero->timers.freezeTimer = hero->timers.freezeTimer < 360 ? 360 : hero->timers.freezeTimer;
	if (!flattenMe && dontReactUntilWeGetNetMessage) return 0;

	TargetVars *tVars = MB_getTargetVars(hero->pMoby);
	if (pDam && (pDam->damageFlags & 0x400) && pDam->damageHp >= hero->hitPoints) {
		if (hero->isLocal && (!hero->vehicleState ||
			(hero->vehicleState == 5 && hero->pVehicle && hero->pVehicle->vehicleType == 2))) {
			hero->timers.postHitInvinc = 47;
			switch (rand() % 4) {
			case 0: queueMorphEvent(hero, 5); break;
			case 1: queueMorphEvent(hero, 7); break;
			case 2: queueMorphEvent(hero, 8); break;
			case 3: queueMorphEvent(hero, 9); break;
			}
		}
		tVars->morphoraySpecial = 1;
		return 0;
	}
	if (!flattenMe && bDamageReduced) {
		DecHitPoints(hero, pDam->damageHp);
		hero->lastDamagedMeHp = fDamageBeforeReduction;
		return 0;
	}
	bool gunHit = hero->lastDamagedMeGadgetId == 5 && !(pDam->damageFlags & 0x80000);
	if (hero->stateType == HERO_TYPE_GRIND) {
		hero->grind.cdo = pDam;
		hero->grind.damage = 1;
		return 0;
	}
	if (!transition) return 1;
	bool noMomentumBlast = false;
	KillLoopingSounds(hero);
	vec4 momentum;
	s32 newMomentum = 0;
	bool flatten = false;
	if (pDam->flags & 1) {
		momentum = pDam->momentum;
		float marker = 5627.925f;
		float amount = ((vec4f *)&pDam->momentum)->w;
		if (amount == marker) newMomentum = 1;
	} else if (pDam->pDamager) {
		momentum.v = vecSub3Free(hero->pos.v, pDam->pDamager->pos.v);
	} else {
		register s32 y __asm__("$5") = fastZeroOrdered();
		register s32 x __asm__("$4") = 0xbf800000;
		register s128 xy __asm__("$3");
		MMI_ASM("pextlw %0, %1, %2" : "=r"(xy) : "r"(y), "r"(x));
		register s32 w __asm__("$7") = fastZeroOrdered();
		register s32 z __asm__("$6") = fastZeroOrdered();
		register s128 zw __asm__("$2");
		MMI_ASM("pextlw %0, %1, %2" : "=r"(zw) : "r"(w), "r"(z));
		register s128 bits __asm__("$4") = wordsJoinLow(zw, xy);
		register s128 dir __asm__("vf3");
		VU0_ASM("qmtc2.ni %1, %0" : "=j"(dir) : "r"(bits));
		vecStore(momentum.v, dir);
		register mtx4 *matrix __asm__("$4") = &hero->mtx;
		s128 xRow = vecLoad(hero->mtx.m_v0.v);
		s128 yRow = vecLoad(matrix->m_v1.v);
		accMulX(xRow, dir);
		s128 zRow = vecLoad(matrix->m_v2.v);
		accMaddY(yRow, dir);
		s128 wRow = vecLoad(matrix->m_v3.v);
		accMaddZ(zRow, dir);
		s128 result = accMaddW(wRow, dir);
		vec4f transformed;
		vecStore(momentum.v, result);
		vecStore(((vec4 &)transformed).v, result);
	}
	if (hero->state == HERO_STATE_BOLT_CRANK) hero->pMoby->modeBits &= 0x7fff;

	typedef s32 (*damageState_t)(Hero *, s32, s32, bool, bool);
	if (hero->state == HERO_STATE_TURRET_DRIVER && !(pDam->damageFlags & 8)) {
		COLL_DAM_OUT *hit = applyHeroDamage(hero->pMoby, 0);
		if (hit) {
			DecHitPoints(hero, hit->damageHp);
			actuator_dbgplaywave(18, hero->pPad);
		}
		if (hero->hitPoints == 0.0f)
			((damageState_t *)hero->__vtable)[15](hero, HERO_STATE_GET_HIT, 1, false, true);
		hero->timers.postHitInvinc = 47;
		if (!hero->timers.screenFlashRed) hero->timers.screenFlashRed = 18;
		PlaySound(hero, 20, 0);
		return 0;
	}

	// Retail assumes a valid second damage lookup on the reaction paths below.
	if (hero->stateType == HERO_TYPE_SURF) {
		COLL_DAM_OUT *hit = applyHeroDamage(hero->pMoby, 1);
		if (!((hero->lastDamagedMeGadgetId == 3 && (!hit || (s32)hit->damageHp <= 1)) ||
			(!hero->isLocal && gunHit && hero->state == HERO_STATE_CHARGE))) {
			((damageState_t *)hero->__vtable)[15](hero, HERO_STATE_GET_HIT_SURF, 1, false, true);
		} else {
			noMomentumBlast = true;
			DecHitPoints(hero, hit->damageHp);
			actuator_dbgplaywave(18, hero->pPad);
			hero->pMoby->collDamage = 0xff;
		}
	} else if (hero->stateType == HERO_TYPE_SWIM) {
		COLL_DAM_OUT *hit = applyHeroDamage(hero->pMoby, 1);
		if (!((hero->lastDamagedMeGadgetId == 3 && (!hit || (s32)hit->damageHp <= 1)) ||
			(!hero->isLocal && gunHit && hero->state == HERO_STATE_CHARGE))) {
			((damageState_t *)hero->__vtable)[15](hero, HERO_STATE_GET_HIT_UNDER, 1, false, true);
		} else {
			noMomentumBlast = true;
			DecHitPoints(hero, hit->damageHp);
			actuator_dbgplaywave(18, hero->pPad);
			hero->pMoby->collDamage = 0xff;
		}
	} else if (pDam->damageFlags & 8) {
		((damageState_t *)hero->__vtable)[15](hero, HERO_STATE_GET_FLATTENED, 1, false, true);
		hero->timers.noInput = 200;
	} else {
		COLL_DAM_OUT *hit = applyHeroDamage(hero->pMoby, 1);
		if (!((hero->lastDamagedMeGadgetId == 3 && (!hit || (s32)hit->damageHp <= 1)) ||
			(!hero->isLocal && gunHit && hero->state == HERO_STATE_CHARGE))) {
			if ((hero->state != HERO_STATE_BOLT_CRANK && g_gameType == 1 && pWhoReallyHitMe && pWhoReallyHitMe->oClass == 0x1095) ||
				(pWhoReallyHitMe && pWhoReallyHitMe->oClass == 0x23fa && hero->timers.postHitInvinc > 0.0f) ||
				(pDam->damageFlags & 0x200)) {
				if (hero->state == HERO_STATE_TARGETING && hero->isLocal)
					Camera_StartShake(0.5f, 30, hero->camera->pos.v, 1.0f, 1.0f, 0);
				noMomentumBlast = true;
				DecHitPoints(hero, hit->damageHp);
				hero->pMoby->collDamage = 0xff;
				momentum.v = 0;
				if (!(pDam->damageFlags & 0x200)) {
					hero->timers.postHitInvinc = 47;
					actuator_dbgplaywave(18, hero->pPad);
				} else {
					actuator_dbgplaywave(3, hero->pPad);
				}
			} else if (hero->state != HERO_STATE_FLAIL_ATTACK && hero->timers.postHitInvinc <= 0.0f) {
				((damageState_t *)hero->__vtable)[15](hero, HERO_STATE_GET_HIT, 1, false, true);
			} else {
				DecHitPoints(hero, hit->damageHp);
				if (hit->pDamager && hit->pDamager->oClass == 0x1095)
					hero->timers.postHitInvinc = 47;
				else
					hero->timers.postHitInvinc = 10;
			}
		} else {
			noMomentumBlast = true;
			DecHitPoints(hero, hit->damageHp);
			actuator_dbgplaywave(18, hero->pPad);
			hero->pMoby->collDamage = 0xff;
		}
	}
	if (hero->state == HERO_STATE_GET_FLATTENED) {
		momentum.v = 0;
		flatten = true;
	} else {
		float xySpeed = NtscPalSpeedPerSecAdjuster * 3.3f * hero->heroSpeedAdjuster;
		float zSpeed = NtscPalSpeedPerSecAdjuster * 1.7f * hero->heroSpeedAdjuster;
		if (hero->hotspots.magnetic) xySpeed = 0.0f;
		ScaleGetHitMomentum(hero, momentum, xySpeed, zSpeed, newMomentum);
		if (newMomentum && pDam->damageClass == 4 && hero->armorLevel == 0)
			MulScalarRelativeZ(hero, momentum, momentum, 2.0f);
	}
	if (noMomentumBlast) momentum.v = 0;
	float speed;
	float adjuster;
	s128 behavior;
	float scale;
	if (!g_gameType) {
		scale = 3.3f;
		s128 raw = momentum.v;
		static_cast<volatile s128 &>(hero->move.behavior.v) = raw;
		hero->move.actual.v = raw;
		behavior = raw;
		speed = hero->heroSpeedAdjuster;
		adjuster = NtscPalSpeedPerSecAdjuster;
	} else {
		if (!(hero->hitPoints > 0.0f)) goto sendHit;
		hero->move.behavior.v = vecAdd3Free(hero->move.behavior.v, momentum.v);
		hero->move.actual.v = vecAdd3Free(hero->move.actual.v, momentum.v);
		if (noMomentumBlast) goto sendHit;
		adjuster = NtscPalSpeedPerSecAdjuster;
		behavior = hero->move.behavior.v;
		scale = 3.3f;
		speed = hero->heroSpeedAdjuster;
	}
	{
		s128 limited = VecLimitLen3(behavior, adjuster * scale * speed);
		static_cast<volatile s128 &>(hero->move.behavior.v) = limited;
		float nextSpeed = hero->heroSpeedAdjuster;
		float nextAdj = NtscPalSpeedPerSecAdjuster;
		s128 actual = hero->move.actual.v;
		hero->move.actual.v = VecLimitLen3(actual, nextAdj * scale * nextSpeed);
	}
sendHit:
	if (hero->isLocal && !gunHit)
		((void (**)(Hero *, vec4 &, bool, s32, bool))hero->__vtable)[16](hero, momentum, flatten, rocketIndex, noMomentumBlast);
	MB_initMobyColorFlash(hero->pMoby, hero->flashVars);
	return 1;
}



extern s32 Level, mf_activeMissionIndex, g_gameType, g_gameRules, SphericalWorld;
extern vec4 SphericalCenter;
extern MobyInstance *MobyInstances, *MobyInstancePermEnd;
u16 D_220C10 GAME_GP_DATA = 0;
extern COLLOUTPUT CollOutput;
extern vec4 CollOutputPush[];
void InitTweakers(Hero *) __asm__("InitTweakers");
s32 MB_SetOClass(MobyInstance *, s32) __asm__("MB_SetOClass");
void MB_SetMobyTeamTex(MobyInstance *, s32) __asm__("MB_SetMobyTeamTex");
MobyInstance *CreateMoby(s32, s32) __asm__("CreateMoby");
void MB_SpawnInit(MobyInstance *, MobyInstance *) __asm__("MB_SpawnInit");
void SwitchMobyToCoOpArmor(MobyInstance *) __asm__("SwitchMobyToCoOpArmor");
void SwitchArmor2(s32) __asm__("SwitchArmor2");
s32 CollSphere_Fix(vec4 *, float, s32, MobyInstance *) __asm__("CollSphere_Fix");
s32 CollLine_Fix(vec4 *, vec4 *, s32, MobyInstance *, s32) __asm__("CollLine_Fix");
void GetGroundInfo(Hero *, s32) __asm__("GetGroundInfo");
void MapToMoby(Hero *) __asm__("MapToMoby");
s32 MB_randRangeInt(s32, s32) __asm__("MB_randRangeInt");
void FPSCam_Init(FpsCamVars &, vec4 &, float, float, MobyInstance *) __asm__("FPSCam_Init");
void mpFPSCam_NetTargeting(FpsCamVars &) __asm__("mpFPSCam_NetTargeting");
void CleanTemporaryWeapons(Hero *) __asm__("CleanTemporaryWeapons");
void ResetHero(Hero *, MobyInstance *, vec4 &, vec4f &, s32) __asm__("ResetHero");

// The final rotation schedules the rotation pointer between the vf15 transfer and the microcall.
static inline s128 vecSinCosFree(s128 angle)
{
	register s128 arg __asm__("vf15") = angle;
	s128 res;
	VU0_OP("vcallms %2\n\tqmfc2.i %0, %1" : "=r"(res), "+j"(arg) : "i"(VU0_SIN_COS));
	return res;
}

#define RESET_ROTATION resetMobyRotation
#define RESET_REG(spawn, final) spawn
#include "HeroResetRotation.inl"
#undef RESET_REG
#undef RESET_ROTATION

#define RESET_FINAL
#define RESET_ROTATION resetFinalRotation
#define RESET_REG(spawn, final) final
#include "HeroResetRotation.inl"
#undef RESET_REG
#undef RESET_ROTATION
#undef RESET_FINAL

static inline void resetDownRay(Hero *hero, vec4 &bot, s128 down, s128 one, vec4 &lengthSq)
{
	register s128 unit __asm__("vf5") = one;
	s128 axis = hero->pMoby->rMtx.m_v2.v;
	register s128 input __asm__("vf3");
	VU0_ASM("vmove.xyzw %0, %1" : "=j"(input) : "j"(axis));
	s128 length = vecSquareNewFree(input);
	accSum2(length);
	length = accAddZSelf(length, unit);
	qRsqrt(down, length);
	register s128 lengthBits __asm__("$2") = vecToGpr(length);
	lengthSq.v = length;
	register s128 low __asm__("vf3") = (s64)lengthBits ? qWaitScale3(axis) : vecZero3();
	bot.v = low;
}

static inline void resetPartnerPosition(Hero *hero, s32 index, s32 mpIndex, bool existingArmor, vec4 &pos,
                                 vec4 *pushAddr, s32 attempts, MobyInstance *pool)
{
	// Retail applies the vertical offset before collision and removes it afterwards.
	register u32 displacement __asm__("$19") = index * sizeof(MobyInstance);
	register s32 verticalBits __asm__("$4") = 0x3ef1eb84;
	register s128 height __asm__("vf5");
	VU0_OP("qmtc2.ni %1, %0" : "=j"(height) : "r"(verticalBits));
	register MobyInstance *partner __asm__("$5") = hero->pMoby;
	float offset = (float)mpIndex * .45f;
	register s128 lateral __asm__("vf2");
	register s128 base __asm__("vf1");
	MobyInstance *spawn;
	MobyInstance *start = (MobyInstance *)(displacement + (u32)pool);
	VU0_OP("lqc2 %0, 0xd0(%1)" : "=j"(lateral) : "r"(start), "m"(start->rMtx.m_v1.v));
	register MobyInstance *origin __asm__("$3") = start;
	if (existingArmor)
		VU0_ASM("lqc2 %0, 0x10(%1)" : "=j"(base) : "r"(origin), "m"(origin->pos.v));
	else
		VU0_OP("lqc2 %0, 0x10(%1)" : "=j"(base) : "r"(origin), "m"(origin->pos.v));
	spawn = origin;
	// The converted spawn passes the lateral offset through t2.
	float lateralOffset = offset + offset;
	s32 bits;
	if (existingArmor) {
		register s32 lateralBits __asm__("$6") = floatBits(lateralOffset);
		bits = lateralBits;
	} else {
		register s32 offsetBits __asm__("$10") = floatBits(lateralOffset);
		bits = offsetBits;
	}
	s128 side = vecScale3(lateral, vecFromBitsV0Free(bits));
	vecStore(pos.v, vecAdd3(base, side));
	(vec4 &)partner->rot = (vec4 &)spawn->rot;
	register MobyInstance *objects __asm__("$3") = (MobyInstance *volatile &)MobyInstances;
	s128 position = vecLoad(pos.v);
	s128 axis = ((MobyInstance *)(displacement + (u32)objects))->rMtx.m_v2.v;
	s128 vertical = vecScale3(axis, height);
	vecStore(pos.v, vecAdd3(position, vertical));
	vec4 *point = &pos;
	register s32 count __asm__("$18") = attempts;
	while (CollSphere_Fix(point, .45f, 0x24, hero->pMoby) && count < 4) {
		s128 current = pos.v;
		++count;
		s128 push = vecLoad(pushAddr->v);
		pos.v = vecAdd3(current, vecSub3(push, current));
	}
	s128 finalPos = vecLoad(pos.v);
	MobyInstance *placed = hero->pMoby;
	s128 result = vecSub3(finalPos, vertical);
	vecStore(pos.v, result);
	vecStore(placed->pos.v, result);
}

/* Not byte-exact yet: 18 instruction words differ from retail. */
GAME_SECTION(ResetHero) void ResetHero(Hero *hero, MobyInstance *pHeroMoby, vec4 &pos, vec4f &rot, s32 index)
{
	s32 mpIndex = index;
	register vec4 *inputPos __asm__("$18") = &pos;
	vec4f *inputRot = &rot;
	MobyInstance *inputMoby = pHeroMoby;
	volatile s32 gadgetIDs[6];
	typedef struct resetScratch {
		/* 0x00 */ union {
			/* 0x00 */ vec4f trig;
			/* 0x00 */ vec4 lengthSq;
		};
		/* 0x10 */ vec4 downLengthSq;
		/* 0x20 */ vec4 secondUpLengthSq; // Retail reuses lengthSq for both upward rays.
		/* 0x30 */ vec4 firstPos;
		/* 0x40 */ vec4 firstUp;
		/* 0x50 */ vec4 firstTop;
		/* 0x60 */ vec4 firstBot;
		/* 0x70 */ vec4 secondPos;
		/* 0x80 */ vec4 secondUp;
		/* 0x90 */ vec4 secondTop;
		/* 0xa0 */ vec4 secondBot;
		/* 0xb0 */ vec4 finalUp;
	} resetScratch_t;
	resetScratch_t work;
	vec4 *axisRef = &work.finalUp;
	typedef struct finalRay {
		/* 0x00 */ vec4 top;
		/* 0x10 */ vec4 bot;
	} finalRay_t;
	finalRay_t ray;

	typedef struct resetRayScratch {
		/* 0x00 */ vec4 *top;
		/* 0x04 */ vec4 *bottom;
		/* 0x08 */ s32 *sounds;
		/* 0x0c */ vec4 *position;
		/* 0x10 */ FpsCamVars *camera;
	} resetRayScratch_t;
	resetRayScratch_t rayScratch;
	rayScratch.top = &ray.top;
	rayScratch.bottom = &ray.bot;
	volatile s128 savedUnit = vecOneFree();
	{
		register volatile s32 *dst __asm__("$5") = gadgetIDs;
		register u32 idAddr __asm__("$4") = (u32)&hero->gadgets[0].id;
		for (s32 n = 0; n < 6; ++n) {
			*dst = *(const s32 *)idAddr;
			idAddr += sizeof(Gadget);
			++dst;
		}
	}
	void (**methods)(Hero *) = (void (**)(Hero *))static_cast<__typeof__(hero->__vtable) volatile &>(hero->__vtable);
	register s16 *mineArg __asm__("$5") = hero->minesPendingExplode;
	register s32 *soundsArg __asm__("$6") = hero->loopingSounds;
	s16 *volatile minesPtr = mineArg;
	rayScratch.sounds = soundsArg;
	register FpsCamVars *cameraVars __asm__("$8") = &hero->fps.fVars;
	register vec4 *position __asm__("$9") = &hero->pos;

	void (*resetMethod)(Hero *) = methods[10];
	rayScratch.camera = cameraVars;
	rayScratch.position = position;
	resetMethod(hero);
	hero->mpIndex = mpIndex;
	InitTweakers(hero);
	// Retail takes a second snapshot here. Both loops read the gadget IDs.
	{
		volatile s32 *ids = gadgetIDs;
		u32 idAddr = (u32)&hero->gadgets[0].id;
		register s32 n __asm__("$3") = 5;
		do {
			*ids++ = *(const s32 *)idAddr;
			idAddr += sizeof(Gadget);
		} while (--n >= 0);
	}
	register s32 sphericalGravity __asm__("$4") = 2;
	if (SphericalWorld) {
		s128 center = SphericalCenter.v;
		hero->gravityType = sphericalGravity;
		hero->sphereCenter.v = center;
	}
	if (inputMoby) {
		hero->pMoby = inputMoby;
		hero->pMoby->pos = *inputPos;
		(vec4 &)hero->pMoby->rot = (vec4 &)*inputRot;
		hero->pos = *inputPos;
		(vec4 &)hero->rot = (vec4 &)*inputRot;
	} else {
		for (s32 i = 0; MobyInstances + i < MobyInstancePermEnd; ++i) {
			vec4 *pushAddr = &CollOutput.push;
			vec4 *ip = &CollOutput.ip;
			MobyInstance *start = MobyInstances + i;
			register s32 mask __asm__("$6");
			register s32 flags __asm__("$8");
			vec4 *topArg, *botArg;
			register MobyInstance *objectArg __asm__("$7");
			if (start->oClass == 0x171c) {
				// Retail keeps the first up vector address in s3 for the nonzero normalization path.
				register vec4 *firstAxis __asm__("$19");
				register vec4 *rayBot __asm__("$21");
				register vec4 *rayTop __asm__("$20");
				if (!mpIndex) {
					MB_SetOClass(start, 0x23f7);
					hero->pMoby = MobyInstances + i;
					register u16 mask __asm__("$3") = static_cast<volatile u16 &>(D_220C10);
					hero->pMoby->bangles |= mask;
					hero->mpTeam = 1;
					MB_SetMobyTeamTex(hero->pMoby, 1);
					firstAxis = &work.firstUp;
				} else {
					MobyInstance *partner = CreateMoby(0x23f7, 0xf0);
					register s32 firstTries __asm__("$18") = 0;
					MB_SpawnInit(partner, 0);
					hero->pMoby = partner;
					partner->bangles |= D_220C10;
					SwitchMobyToCoOpArmor(partner);
					SwitchArmor2(HeroSave.ArmorLevel2);
					resetPartnerPosition(hero, i, mpIndex, false, work.firstPos, pushAddr, firstTries, MobyInstances);
					firstAxis = &work.firstUp;
					hero->pos = hero->pMoby->pos;
				}
				register s128 downBits __asm__("$2") = vecFromFloatFree(-3.f);
				register s128 down __asm__("vf2") = downBits;
				resetMobyRotation(hero->pMoby, work.trig);
				(vec4 &)hero->rot = (vec4 &)hero->pMoby->rot;
				s128 axis = vecLoad(hero->pMoby->rMtx.m_v2.v);
				register s128 unit __asm__("vf5") = savedUnit;
				s128 input = vecCopy(axis);
				register s128 length __asm__("vf1") = vecSquareNewFree(input);
				accSum2(length);
				length = accAddZSelf(length, unit);
				qRsqrt(down, length);
				rayTop = &work.firstTop;
				rayBot = &work.firstBot;
				// Consume the downward result before starting the upward ray.
				s32 downValid = vecBits(length);
				work.downLengthSq.v = length;
				register s128 low __asm__("vf3");
				if (downValid)
					low = qWaitScale3(axis);
				else
					low = vecZero3();
				work.firstBot.v = low;

				register s128 riseAxis __asm__("vf1") = vecLoad(hero->pMoby->rMtx.m_v2.v);
				register s128 axisSquare __asm__("vf2") = vecSquare(riseAxis);
				accSum2(axisSquare);
				vecStore(work.firstUp.v, riseAxis);
				axisSquare = accAddZSelf(axisSquare, savedUnit);
				s32 valid = vecBits(axisSquare);
				work.lengthSq.v = axisSquare;
				qInvSqrt(axisSquare);
				if (valid)
					firstAxis->v = (qWait(), qScale3(firstAxis->v));
				else
					work.firstUp.v = work.downLengthSq.v = vecZero3();
				s128 rise = work.firstUp.v;
				topArg = rayTop;
				register MobyInstance *origin __asm__("$2") = hero->pMoby;
				botArg = rayBot;
				register s128 fall __asm__("vf2") = vecLoad(work.firstBot.v);
				mask = 2;
				vecStore(work.firstTop.v, rise);
				objectArg = origin;
				flags = 0;
				rise = vecAdd3(rise, vecLoad(hero->pMoby->pos.v));
				work.firstTop.v = rise;
				fall = vecAdd3(fall, vecLoad(origin->pos.v));
				work.firstBot.v = fall;
			} else if (start->oClass == 0x23f7) {
				register vec4 *secondAxis __asm__("$19");
				register vec4 *secondBot __asm__("$20");
				register vec4 *secondTop __asm__("$21");
				if (!mpIndex) {
					hero->pMoby = start;
					register s32 team __asm__("$2") = 1;
					register u16 bits __asm__("$3") = hero->pMoby->bangles;
					register u16 look __asm__("$4") = static_cast<volatile u16 &>(D_220C10);
					hero->pMoby->bangles = bits | look;
					hero->mpTeam = team;
					MB_SetMobyTeamTex(hero->pMoby, 1);
					secondAxis = &work.secondUp;
					secondTop = &work.secondTop;
					secondBot = &work.secondBot;
				} else {
					MobyInstance *partner = CreateMoby(0x23f7, 0xf0);
					MB_SpawnInit(partner, 0);
					hero->pMoby = partner;
					partner->bangles |= D_220C10;
					SwitchMobyToCoOpArmor(partner);
					SwitchArmor2(HeroSave.ArmorLevel2);
					// Override only on level 31, mission 2. Test both IDs before branching.
					register s32 levelID __asm__("$3") = Level;
					s32 missionID = mf_activeMissionIndex;
					s32 match = (levelID == 31) & (missionID == 2);
					register MobyInstance *pool __asm__("$3") = MobyInstances;
					if (match) {
						MobyInstance *spawn = hero->pMoby;
						register float y __asm__("$5") = 545.f;
						register float x __asm__("$4") = 544.f;
						register s128 xy __asm__("$3");
						MMI_ASM("pextlw %0, %1, %2" : "=r"(xy) : "r"(y), "r"(x));
						register s32 w __asm__("$7") = fastZero(), z __asm__("$6") = 0x42c80000;
						register s128 zw __asm__("$2");
						MMI_ASM("pextlw %0, %1, %2" : "=r"(zw) : "r"(w), "r"(z));
						register float yaw __asm__("$f0") = 2.6f;
						s128 packed = wordsJoinLow(zw, xy);
						s128 position = vecLoad(spawn->pos.v);
						s128 xyz = vecFromBitsFree(packed);
						spawn->pos.v = vecCopyXyzFree(position, xyz);
						static_cast<MobyInstance *volatile &>(hero->pMoby)->rot.z = yaw;
						secondAxis = &work.secondUp;
						secondTop = &work.secondTop;
						secondBot = &work.secondBot;
					} else {
						register s32 tries __asm__("$18") = 0;
						resetPartnerPosition(hero, i, mpIndex, true, work.secondPos, pushAddr, tries, pool);
						secondAxis = &work.secondUp;
						secondTop = &work.secondTop;
						secondBot = &work.secondBot;
					}
					hero->pos = hero->pMoby->pos;
				}
				s32 downBits;
				FLOAT_BITS_REG(downBits, -3.f);
				register s128 down __asm__("vf2") = vecFromBitsV0Free(downBits);
				resetMobyRotation(hero->pMoby, work.trig);
				(vec4 &)hero->rot = (vec4 &)hero->pMoby->rot;
				register s128 axis __asm__("vf4") = vecLoad(hero->pMoby->rMtx.m_v2.v);
				register s128 unit __asm__("vf5") = savedUnit;
				s128 input = vecCopy(axis);
				s128 length = vecSquareNewFree(input);
				accSum2(length);
				length = accAddZSelf(length, unit);
				qRsqrt(down, length);
				work.lengthSq.v = length;
				register s128 low __asm__("vf3");
				if ((s64)length)
					low = qWaitScale3(axis);
				else
					low = vecZero3();
				work.secondBot.v = low;

				register s128 up __asm__("vf1") = vecLoad(hero->pMoby->rMtx.m_v2.v);
				register s128 squared __asm__("vf2") = vecSquare(up);
				accSum2(squared);
				vecStore(work.secondUp.v, up);
				squared = accAddZSelf(squared, savedUnit);
				s32 valid = vecBits(squared);
				work.lengthSq.v = squared;
				qInvSqrt(squared);
				if (valid)
					secondAxis->v = (qWait(), qScale3(secondAxis->v));
				else
					work.secondUp.v = work.downLengthSq.v = vecZero3();

				s128 rise = work.secondUp.v;
				topArg = secondTop;
				register MobyInstance *origin __asm__("$2") = hero->pMoby;
				botArg = secondBot;
				register s128 fall __asm__("vf2") = vecLoad(work.secondBot.v);
				mask = 2;
				vecStore(work.secondTop.v, rise);
				objectArg = origin;
				flags = 0;
				rise = vecAdd3(rise, vecLoadFree(hero->pMoby->pos.v));
				work.secondTop.v = rise;
				fall = vecAdd3(fall, vecLoadFree(origin->pos.v));
				work.secondBot.v = fall;
			} else {
				continue;
			}
			if (CollLine_Fix(topArg, botArg, mask, objectArg, flags))
				hero->pMoby->pos = *ip;
			// A miss keeps the spawn position, which still needs to reach the hero.
			hero->pos = hero->pMoby->pos;
			break;
		}
	}
	hero->pMoby->modeBits |= 8;
	SetMobyObjectPtrToMe(hero, hero->pMoby);
	s32 downBits;
	register float distance __asm__("$f1") = -3.f;
	FLOAT_BITS_REG(downBits, distance);
	s128 down = vecFromBitsV0Free(downBits);
	resetFinalRotation(hero->pMoby, work.trig);
	resetDownRay(hero, ray.bot, down, savedUnit, work.lengthSq);
	register s128 up __asm__("vf1") = vecLoad(hero->pMoby->rMtx.m_v2.v);
	register s128 upLength __asm__("vf2") = vecSquare(up);
	accSum2(upLength);
	vecStore(work.finalUp.v, up);
	upLength = accAddZSelf(upLength, savedUnit);
	register s128 valid __asm__("$2") = vecToGprFree(upLength);
	work.lengthSq.v = upLength;
	qInvSqrt(upLength);
	register vec4 *upPtr __asm__("$30") = axisRef;
	if ((s64)valid)
		upPtr->v = (qWait(), qScale3(upPtr->v));
	else {
		s128 zero = vecZero3();
		vecStore(work.finalUp.v, zero);
		vecStore(work.downLengthSq.v, zero);
	}
	s128 high = vecLoad(work.finalUp.v);
	register s32 mask __asm__("$6") = 2;
	s128 origin = vecLoad(hero->pos.v);
	register s32 flags __asm__("$8") = 0;
	s128 low = vecLoad(ray.bot.v);
	ray.top.v = high;
	s128 bottom = vecAdd3Free(low, origin);
	ray.top.v = vecAdd3Free(high, origin);
	ray.bot.v = bottom;
	vec4 *top = rayScratch.top;
	vec4 *bot = rayScratch.bottom;
	MobyInstance *moby = hero->pMoby;
	if (CollLine_Fix(top, bot, mask, moby, flags))
		hero->pos = CollOutput.ip;
	hero->pMoby->modeBits |= 2;
	hero->pMoby->scale = hero->pMoby->pClass->gScale * 1.2f;
	hero->mobys.hero = hero->pMoby;
	GetGroundInfo(hero, 1);
	MapToMoby(hero);
	SnapAnim(hero, 0, 0);
	static_cast<__typeof__(hero->rocketHitMe) volatile &>(hero->rocketHitMe) = -1;
	register s16 *mines __asm__("$3") = minesPtr;
	register u32 cursor __asm__("$2") = (u32)mines + sizeof(s16);
	register s32 count __asm__("$3") = 1;
	s32 missing = -1;
	do {
		*(s16 *)cursor = missing;
		--count;
		cursor -= sizeof(s16);
	} while (count >= 0);
	if (!g_gameType && g_gameRules == 1 && hero->mpIndex == 1) {
		s32 first = HeroSave.lastEquippedGadget[0];
		if (first) {
			HeroSave.lastEquippedGadget[1] = first == HeroSave.lastEquippedGadget[1];
			if (HeroSave.lastEquippedGadget[1])
				HeroSave.lastEquippedGadget[1] = first == 2 ? 3 : 2;
		}
	}
	if (g_gameType != 1 && HeroSave.lastEquippedGadget[hero->mpIndex])
		RequestGadgetEquip(hero, HeroSave.lastEquippedGadget[hero->mpIndex]);
	{
		register s32 *sounds __asm__("$4") = rayScratch.sounds;
		s32 i = 8;
		u32 cursor = (u32)(sounds + 8);
		register s32 missing __asm__("$4") = -1;
		do {
			*(s32 *)cursor = missing;
			cursor -= sizeof(s32);
		} while (--i >= 0);
	}
	hero->boltPickupRadiusXY = 2.125f;
	hero->boltPickupZthresh = 1.25f;
	hero->headIdle.timer = MB_randRangeInt(180, 300);
	register FpsCamVars *camera __asm__("$4") = rayScratch.camera;
	register vec4 *posRef __asm__("$5") = rayScratch.position;
	float plane = ((volatile vec4f &)hero->pos).z;
	register float gain __asm__("$f5") = .007f;
	float height = 10.f;
	register float damp __asm__("$f4") = .3f;
	register float slope __asm__("$f2") = 1.16f;
	register float range __asm__("$f3") = .12f;
	((volatile Hero *)hero)->gadgetFilter = 0;
	hero->headIdle.gain = gain;
	hero->headIdle.damp = damp;
	hero->moonJumpIdealHeight = height;
	hero->shadow.slope = slope;
	hero->shadow.plane = plane;
	hero->shadow.range = range;
	hero->moonJumpGravity = 13.f;
	hero->targetGadgetFilterSize = 11;

	FPSCam_Init(*camera, *posRef, hero->rot.z, 0.f, hero->mobys.hero);
	hero->fps.camHeroOfs = 1.15f;
	if (hero->isLocal) {
		hero->fps.fVars.pWorldMtx = &hero->fps.worldMtx;
		hero->fps.fVars.pWorldInvMtx = &hero->fps.worldInvMtx;
	} else {
		hero->fps.fVars.pWorldMtx = (mtx3 *)&hero->mtx;
		hero->fps.fVars.pWorldInvMtx = (mtx3 *)&hero->invMtx;
	}
	if (g_gameType == 1 || !bootSettings.FirstPersonModeOn[hero->mpIndex])
		hero->fps.fVars.flags |= 1;
	register s32 playerSlot __asm__("$4") = hero->mpIndex;
	void *targeting = (void *)mpFPSCam_NetTargeting;
	register __typeof__(bootSettings) *settings __asm__("$3") = &bootSettings;
	hero->fps.fVars.cam_slot = playerSlot;
	((volatile Hero *)hero)->fps.fVars.special_target_func = targeting;
	hero->fps.fVars.camSettingsIndex = playerSlot;
	hero->fps.fVars.pHero = hero;
	register s32 enabled __asm__("$2") = 1;
	if (settings->FirstPersonModeOn[playerSlot] == enabled) {
		if (Level == 1) {
			register float back __asm__("$2") = -6.f;
			s128 offset = vecLoad(hero->fps.fVars.ext_pos_ofs.v);
			float extension = 6.f;
			s128 distance = vecFromBits(back);
			hero->fps.fVars.ext_pos_ofs.v = vecSetX(offset, distance);
			hero->fps.fVars.ext_extension = extension;
		} else {
			register float back __asm__("$2") = -6.f;
			s128 offset = vecLoad(hero->fps.fVars.ext_pos_ofs.v);
			register s128 distance __asm__("vf3");
			VU0_ASM("qmtc2.ni %1, %0" : "=j"(distance) : "r"(back));
			float extension = 6.f;
			hero->fps.fVars.ext_pos_ofs.v = vecSetX(offset, distance);
			hero->fps.fVars.ext_extension = extension;
		}
		s32 zeroBits = fastZero();
		register s32 flags __asm__("$3") = (u16)hero->fps.fVars.flags;
		s128 ofs = vecLoad(hero->fps.fVars.ext_pos_ofs.v);
		register s128 zero __asm__("vf5");
		VU0_ASM("qmtc2.ni %1, %0" : "=j"(zero) : "r"(zeroBits));
		flags &= ~1;
		ofs = vecSetZ(ofs, zero);
		hero->fps.fVars.flags = flags;
		vecStore(hero->fps.fVars.ext_pos_ofs.v, ofs);
	}
	register Hero *owner __asm__("$4") = hero;
	hero->restoreCamAzDir = -1;
	register s32 spherical __asm__("$3") = SphericalWorld;
	if (spherical) {
		register vec4 *center __asm__("$3") = &SphericalCenter;
		hero->sphereCenter = *center;
	}
	InitGadgetBox(owner);
	hero->movementSpeedModifier = 1.f;
	CleanTemporaryWeapons(hero);
	VoidTemporaryWeaponList(hero);
	s128 startPos = hero->pos.v;
	((volatile Hero *)hero)->noClank = 1;
	s32 anim1 = 1;
	hero->SpecialIdles[0].anim = anim1;
	register s32 anim2 __asm__("$4") = 2;
	((volatile Hero *)hero)->SpecialIdles[1].anim = anim2;
	hero->SpecialIdles[0].frequency = 10.f;
	hero->SpecialIdles[1].frequency = 10.f;
	hero->SpecialIdles[1].minRepeatTime = hero->SpecialIdles[0].minRepeatTime = 5.5f;
	register s32 anim3 __asm__("$8") = 4;
	hero->SpecialIdles[2].anim = anim3;
	s32 anim4 = 103;
	hero->SpecialIdles[3].anim = anim4;
	hero->SpecialIdles[3].frequency = hero->SpecialIdles[2].frequency = 8.f;
	hero->SpecialIdles[3].minRepeatTime = hero->SpecialIdles[2].minRepeatTime = 5.f;
	hero->initialPos.v = startPos;
	(vec4 &)hero->initialRot = (vec4 &)hero->rot;
}

GAME_SECTION(IsTired) s32 IsTired(Hero *hero)
{
	float hp = hero->hitPoints;
	float maxHP = hero->maxHP;
	float threshold = 0.2f;
	float ratio = hp / maxHP;
	return ratio <= threshold;
}

GAME_SECTION(CoreIdle) s32 CoreIdle(Hero *hero, s32 allowCycleFiring)
{
	if (allowCycleFiring && hero->cycleFiring && !hero->raisedGunArm) {
		s32 gadgetID = hero->gadgets[0].state == 2 ? hero->gadgets[0].id : -1;
		if (gadgetID == -1) return 0;
		return (s16)GadgetBox::GetGadgetDef(gadgetID, 0).fullFireAnim;
	}
	if (IsTired(hero) && g_gameType != 1) return 101;
	s32 gadgetID = hero->gadgets[0].id;
	if (gadgetID == 5) return 66;
	if (gadgetID == 2) return 64;
	if (gadgetID == 4 || gadgetID == 10) return 68;
	if ((u32)(gadgetID - 6) < 2 || gadgetID == 3 || gadgetID == 8 || gadgetID == 9 || gadgetID == 13) return 78;
	return 0;
}

GAME_SECTION(GetJuggSafeTeam) s32 GetJuggSafeTeam(Hero *hero)
{
	s32 team;
	if (g_gameType != 1 || (u8)g_NW_GameOptions->gameFlags[0x32] <= 0) team = ((s32 (**)(Hero *))hero->__vtable)[9](hero);
	else team = (u16)hero->pMoby->modeBits2 >> 11 & 15;
	return team;
}

GAME_SECTION(DecHitPoints) void DecHitPoints(Hero *hero, float hpDec)
{
	if (!hero->isLocal || hero->timers.noDeathTimer || hpDec <= 0.0f) return;
	s32 &difficulty = TN_difficultyLevel;
	s32 &mode = g_gameType;
	hero->lastDamagedMeHp = hpDec;
	hpDec *= TN_difficultyTuning.info[difficulty].heroDamageFactor;
	if (mode == 1 || hero->timers.armorLevelTimer) {
		s32 level = hero->armorLevel;
		float armorFactor = mode == 1 ? armorDamageTable_MP[level] : 1.0f;
		hpDec *= armorFactor;
	}
	hpDec = (float)(s32)(hpDec + 0.5f);
	hpDec = hpDec >? 1.0f;
	hero->hudHealthTimer = 360;
	hero->hitPoints = (hero->hitPoints - hpDec) >? 0.0f;
	if (hero->pNetPlayer && hero->pNetPlayer->pNetPlayerData) hero->pNetPlayer->pNetPlayerData->hitPoints = hero->hitPoints;
}

GAME_SECTION(IncHitPoints) void IncHitPoints(Hero *hero, float hp)
{
	if (!hero->isLocal || hp <= 0.0f) return;
	float new_hp = hero->hitPoints + hp;
	hp = new_hp <? hero->maxHP;
	hero->hudHealthTimer = 360;
	hero->hitPoints = hp;
	if (hero->pNetPlayer && hero->pNetPlayer->pNetPlayerData) hero->pNetPlayer->pNetPlayerData->hitPoints = hp;
}

GAME_SECTION(TweakerMoby) MobyInstance *TweakerMoby(Hero *hero, s32 type)
{
	if (type == 0) return hero->pMoby;
	if (type == 1) return hero->gadgets[3].pMoby2;
	if (type == 2) return hero->gadgets[0].pMoby;
	return 0;
}

GAME_SECTION(ResetTweakers) void ResetTweakers(Hero *hero)
{
	if (hero->tweakersReset) return;
	register s128 zero __asm__("$0");
	HeroTweaker *t = hero->tweaker;
	for (s32 i = 0; i < 18; ++i, ++t) {
		Manipulator *pManip = &t->manip;
		if (hero->tweaker[i].manip.state) {
			MobyInstance *pMoby = TweakerMoby(hero, hero->tweaker[i].whichMoby);
			if (pMoby) DetachManipulator(pMoby, pManip);
		}
		((vec4 *)&hero->tweaker[i].rot)->v = zero;
		((vec4 *)&hero->tweaker[i].target)->v = zero;
		((vec4 *)&hero->tweaker[i].transTarget)->v = zero;
		hero->tweaker[i].scale = 1.0f;
	}
	hero->tweakersReset = 1;
}

void InitTweakers(Hero *) __asm__("InitTweakers");

GAME_SECTION(InitTweakers) void InitTweakers(Hero *hero)
{
	hero->tweaker[0].joint = 9;
	hero->tweaker[0].whichMoby = 0;
	hero->tweaker[0].gain = 0.0f;
	hero->tweaker[0].damp = 0.0f;
	hero->tweaker[0].scale = 1.0f;

	hero->tweaker[1].joint = 10;
	hero->tweaker[1].whichMoby = 0;
	hero->tweaker[1].gain = 0.0f;
	hero->tweaker[1].damp = 0.0f;
	hero->tweaker[1].scale = 1.0f;

	hero->tweaker[2].joint = 11;
	hero->tweaker[2].whichMoby = 0;
	hero->tweaker[2].gain = 0.0f;
	hero->tweaker[2].damp = 0.0f;
	hero->tweaker[2].scale = 1.0f;

	hero->tweaker[3].joint = 4;
	hero->tweaker[3].whichMoby = 0;
	hero->tweaker[3].gain = 0.0f;
	hero->tweaker[3].damp = 0.0f;
	hero->tweaker[3].scale = 1.0f;

	hero->tweaker[4].joint = 15;
	hero->tweaker[4].whichMoby = 0;
	hero->tweaker[4].gain = 0.1f;
	hero->tweaker[4].damp = 0.3f;
	hero->tweaker[4].scale = 1.0f;

	hero->tweaker[5].joint = 16;
	hero->tweaker[5].whichMoby = 0;
	hero->tweaker[5].gain = 0.1f;
	hero->tweaker[5].damp = 0.3f;
	hero->tweaker[5].scale = 1.0f;

	hero->tweaker[6].joint = 7;
	hero->tweaker[6].whichMoby = 0;
	hero->tweaker[6].gain = 0.1f;
	hero->tweaker[6].damp = 0.3f;
	hero->tweaker[6].scale = 1.0f;

	hero->tweaker[7].joint = 8;
	hero->tweaker[7].whichMoby = 0;
	hero->tweaker[7].gain = 0.1f;
	hero->tweaker[7].damp = 0.3f;
	hero->tweaker[7].scale = 1.0f;

	hero->tweaker[8].joint = 13;
	hero->tweaker[8].whichMoby = 0;
	hero->tweaker[8].gain = 0.0f;
	hero->tweaker[8].damp = 0.0f;
	hero->tweaker[8].scale = 1.0f;

	hero->tweaker[9].joint = 12;
	hero->tweaker[9].whichMoby = 0;
	hero->tweaker[9].gain = 0.0f;
	hero->tweaker[9].damp = 0.0f;
	hero->tweaker[9].scale = 1.0f;

	hero->tweaker[10].joint = 6;
	hero->tweaker[10].whichMoby = 0;
	hero->tweaker[10].gain = 0.0f;
	hero->tweaker[10].damp = 0.0f;
	hero->tweaker[10].scale = 1.0f;

	hero->tweaker[11].joint = 0;
	hero->tweaker[11].whichMoby = 0;
	hero->tweaker[11].gain = 0.0f;
	hero->tweaker[11].damp = 0.0f;
	hero->tweaker[11].scale = 1.0f;

	hero->tweaker[12].joint = 26;
	if ((*(volatile s32 *)&g_gameType) == 1) hero->tweaker[12].whichMoby = -1;
	else hero->tweaker[12].whichMoby = 0;
	hero->tweaker[12].gain = 0.12f;
	hero->tweaker[12].damp = 0.3f;
	hero->tweaker[12].scale = 1.0f;
	hero->tweaker[13].joint = 1;
	if ((*(volatile s32 *)&g_gameType) == 1) hero->tweaker[13].whichMoby = -1;
	else hero->tweaker[13].whichMoby = 0;
	hero->tweaker[13].gain = 0.1f;
	hero->tweaker[13].damp = 0.3f;
	hero->tweaker[13].scale = 1.0f;
	hero->tweaker[14].joint = 19;
	if ((*(volatile s32 *)&g_gameType) == 1) hero->tweaker[14].whichMoby = -1;
	else hero->tweaker[14].whichMoby = 0;
	hero->tweaker[14].gain = 0.1f;
	hero->tweaker[14].damp = 0.3f;
	hero->tweaker[14].scale = 1.0f;
	if ((*(volatile s32 *)&g_gameType) == 1) { hero->tweaker[15].whichMoby = 0; hero->tweaker[15].joint = 20; } else { hero->tweaker[15].whichMoby = 0; hero->tweaker[15].joint = 27; }
	hero->tweaker[15].gain = 0.013f;
	hero->tweaker[15].damp = 0.25f;
	hero->tweaker[15].scale = 1.0f;
	hero->tweaker[16].joint = 30;
	if ((*(volatile s32 *)&g_gameType) == 1) hero->tweaker[16].whichMoby = -1;
	else hero->tweaker[16].whichMoby = 0;
	hero->tweaker[16].gain = 0.017f;
	hero->tweaker[16].damp = 0.21f;
	hero->tweaker[16].scale = 1.0f;
	hero->tweaker[17].joint = 17;
	if ((*(volatile s32 *)&g_gameType) == 1) hero->tweaker[17].whichMoby = -1;
	else hero->tweaker[17].whichMoby = 0;
	hero->tweaker[17].gain = 0.03f;
	hero->tweaker[17].damp = 0.2f;
	hero->tweaker[17].scale = 1.0f;
}

GAME_SECTION(PlayJumpLandSound) void PlayJumpLandSound(Hero *hero)
{
	PlayFootStep(hero, hero->hotspots.groundType, 0, 1, 50);
	QueueSound(hero, 28, 7, 0);
}

s16 sound_FootstepPlay(u32, u32, u32, u32, MobyInstance *, s32) __asm__("sound_FootstepPlay");

GAME_SECTION(PlayFootStep) void PlayFootStep(Hero *hero, s32 groundType, s32 whichFoot, s32 sound, s32 volume)
{
	register s32 floor __asm__("$5") = groundType;
	register s32 foot __asm__("$6") = whichFoot;
	register float volumeBits __asm__("$9") = ({ union { s32 i; float f; } u; u.i = volume; u.f; });
	if (sound) {
		register s32 boots __asm__("$7") = 0;
		register float heroBits __asm__("$4") = ({ union { Hero *p; float f; } u; u.p = hero; u.f; });
		MobyInstance *m = hero->gadgets[1].pMoby;
		register u16 flags __asm__("$3");
		if (m && (flags = m->bangles) == 1) {
			register s32 zero __asm__("$0");
			if (!({ union { Hero *p; float f; } u; u.f = heroBits; u.p; })->ground.magnetic) boots = zero;
			else boots = flags;
		}
		register s32 shifted __asm__("$2") = ({ union { s32 i; float f; } u; u.f = volumeBits; u.i; }) << 10;
		MobyInstance *body = ({ union { Hero *p; float f; } u; u.f = heroBits; u.p; })->pMoby;
		sound_FootstepPlay(floor, foot, boots, 0, body, shifted / 30);
	}
}

GAME_SECTION(FeetSounds) void FeetSounds(Hero *hero)
{
	if (hero->stateType != 1) return;
	if (hero->state == 2 && hero->timers.state < 15) return;
	s32 groundType = hero->hotspots.groundType;
	if (hero->state == 2 && hero->timers.state == 22) PlayFootStep(hero, groundType, 0, 1, 30);
	switch (hero->pMoby->animSeqId) {
	case 5: case 6:
		if (MayaFrameTrigger(hero, 38.5f)) PlayFootStep(hero, groundType, 0, 1, 30);
		if (MayaFrameTrigger(hero, 12.0f)) PlayFootStep(hero, groundType, 1, 1, 30);
		break;
	case 7: case 86: case 92: case 94: case 96:
		if (MayaFrameTrigger(hero, 12.0f)) PlayFootStep(hero, groundType, 0, 1, 30);
		if (MayaFrameTrigger(hero, 1.0f)) PlayFootStep(hero, groundType, 1, 1, 30);
		break;
	case 8: case 91: case 93: case 95: case 97:
		if (MayaFrameTrigger(hero, 8.0f)) PlayFootStep(hero, groundType, 0, 1, 30);
		if (MayaFrameTrigger(hero, 21.0f)) PlayFootStep(hero, groundType, 1, 1, 30);
		break;
	}
}

SoundData *sound_GetChannelFromHandle(s16) __asm__("sound_GetChannelFromHandle");
void sound_Kill(s32) __asm__("sound_Kill");
void KillLoopingSounds(Hero *) __asm__("KillLoopingSounds");

static inline void killLoopingSound(s32 &handle, MobyInstance *source, Hero *hero)
{
	s32 id = (s16)handle;
	register MobyInstance *moby __asm__("$17") = source;
	if (!moby)
		moby = hero->pMoby;

	SoundData *channel = sound_GetChannelFromHandle(id);
	if (channel && moby == channel->pMoby && channel->status) {
		sound_Kill(handle);
		handle = -1;
	}
}

GAME_SECTION(KillLoopingSounds) void KillLoopingSounds(Hero *hero)
{
	for (s32 j = 0; j < 9; ++j)
		killLoopingSound(hero->loopingSounds[j], hero->loopingSoundMobys[j], hero);
}

GAME_SECTION(UpdateCameraData) void UpdateCameraData(Hero *hero)
{
	GAMECAMERA *camera = hero->camera;
	CameraHeroData *cpData = &camera->camHeroData;
	cpData->mtx = hero->mtx;
	camera->camHeroData.pos = hero->pos;
	*(vec4 *)&camera->camHeroData.rot = *(vec4 *)&hero->rot;
	camera->camHeroData.cg = hero->cg;
	camera->camHeroData.moveActualFromExternal = hero->move.actualFromExternal;
	camera->camHeroData.groundGravity = hero->ground.gravity;
	camera->camHeroData.jumpGravity = *(vec4 *)&hero->jump.gravity;
	camera->camHeroData.sphereCenter = hero->sphereCenter;
	camera->camHeroData.fpsCamPos = hero->fps.fVars.pos;
	FastMemCopy(&cpData->fpsCamMtx, &hero->fps.fVars, sizeof(mtx3));
	cpData->pMoby = hero->pMoby;
	cpData->vehicleMoby = ((MobyInstance *(**)(Hero *))hero->__vtable)[18](hero);
	cpData->groundMoby = hero->ground.pMoby;
	cpData->desiredCam = hero->desiredCam;
	if (hero->state == 0x99 && hero->previousState == 0x76) cpData->state = 0x76;
	else cpData->state = hero->state;
	cpData->stateType = hero->stateType;
	cpData->previousState = hero->previousState;
	cpData->moveSpeed = hero->move.speed;
	cpData->moveSpeed2D = hero->move.speed2D;
	cpData->groundDist = hero->ground.dist;
	cpData->groundWaterHeight = hero->ground.waterHeight;
	cpData->groundOnGood = hero->ground.onGood;
	cpData->groundOffAny = hero->ground.offAny;
	cpData->groundOffGood = hero->ground.offGood;
	cpData->groundMagnetic = hero->ground.magnetic;
	cpData->lockOnStrafing = hero->lockOn.strafing;
	cpData->jumpFramesToLand = hero->jump.framesToLand;
	cpData->jumpDescend = hero->jump.descend;
	if (hero->state != 0x31) cpData->critterMode = 0;
	cpData->multiplayer = 1;
	cpData->aiFollowingMe = hero->aiFollowingMe;
	cpData->fpsActive = IsFPSModeActive(hero);
	cpData->hotSpotLava = hero->hotspots.lava;
	cpData->hotSpotDeathSand = hero->hotspots.deathsand;
	cpData->hotSpotQuickSand = hero->hotspots.quicksand;
	cpData->hotSpotIceWater = hero->hotspots.icewater;
	cpData->hotSpotWater = hero->hotspots.water;
	cpData->pPad = hero->pPad;
	cpData->timersLedgeCamAdj = (s16)hero->timers.ledgeCamAdj;
	cpData->ledgeWallAngZ = hero->ledge.wallAngZ;
	if (hero->stateType == 0xe) {
		cpData->pSwingTargetMoby = hero->swing.pTarget;
		cpData->swingForwardAng = hero->swing.forwardAng;
		cpData->swingIdealRadius = hero->swing.idealRadius;
	}
	if (hero->stateType == 0xd && !hero->fps.active && hero->grapple.pTarget) cpData->pSwingTargetMoby = hero->grapple.pTarget;
	if (hero->stateType == 0x1a) {
		cpData->pPath = hero->zip.pPath;
		cpData->EOPtime = hero->zip.EOPtime;
	} else if (hero->stateType == 0xf) {
		cpData->pPath = hero->grind.pPath;
		cpData->EOPtime = hero->grind.EOPtime;
	} else {
		cpData->pPath = 0;
		cpData->EOPtime = 0;
	}
}

GAME_SECTION(PosEffects) void PosEffects(Hero *hero)
{
	if (hero->state == 126 || (hero->state == 153 && hero->previousState == 126))
		MB_BobMotion(hero->pMoby, hero->surf.bobt, hero->surf.bobz, 0.3f, NtscPalSpeedPerSecAdjuster * 6.981317f * hero->heroSpeedAdjuster, -1.0f);
}

GAME_SECTION(RotEffects) void RotEffects(Hero *hero)
{
	if (hero->state == 126 || (hero->state == 153 && hero->previousState == 126))
		MB_SwingMotion(hero->pMoby, hero->surf.swingAng1, hero->surf.swingAng2, 0.17453292f,
			NtscPalSpeedPerSecAdjuster * 1.5707964f * hero->heroSpeedAdjuster,
			NtscPalSpeedPerSecAdjuster * 2.0943952f * hero->heroSpeedAdjuster);
	if (hero->grind.twirlTimer && !hero->grind.switching) hero->pMoby->rot.y = hero->grind.twirlRot;
}

void PostUpdateMoby(MobyInstance *) __asm__("PostUpdateMoby");
void AddGravity(Hero *, vec4 &, vec4 &, float) __asm__("AddGravity");
void SetMobyCollPill(MobyInstance *, s32, vec4 &, float, float) __asm__("SetMobyCollPill");
void MapToMoby(Hero *) __asm__("MapToMoby");

GAME_SECTION(MapToMoby) void MapToMoby(Hero *hero)
{
	hero->pMoby->collDamage = 0xff;
	hero->pMoby->pos = hero->pos;
	PosEffects(hero);
	*(vec4 *)&hero->pMoby->rot = *(vec4 *)&hero->rot;
	RotEffects(hero);
	FastMemCopy(&hero->pMoby->rMtx, &hero->mtx, sizeof(mtx3));
	hero->pMoby->animFlags &= 0x7f;
	hero->pMoby->animFlags &= 0xdf;
	PostUpdateMoby(hero->pMoby);
	MobyInstance *pMoby = hero->pMoby;
	s32 metal;
	if (pMoby->pClass && !pMoby->pClass->metal_cnt) {
		metal = 16;
		pMoby = ((volatile Hero *)hero)->pMoby;
	} else {
		metal = 16;
	}
	((volatile MobyInstance *)pMoby)->metal = metal;
	s32 off = hero->timers.collOff;
	if (!off && hero->pMoby->collData) {
		vec4 pos = hero->pos;
		AddGravity(hero, pos, pos, -hero->coll.bot);
		register float top1 __asm__("$f1") = hero->coll.top;
		SetMobyCollPill(hero->pMoby, 0, pos, hero->coll.radius, (top1 - hero->coll.bot) >? 0.05f);
		float bot = hero->coll.radius + 0.05f;
		if (hero->stateType == HERO_TYPE_JUMP) bot += 0.15f;
		if (IsSwimming(hero)) bot = hero->coll.bot;
		pos = hero->pos;
		AddGravity(hero, pos, pos, -bot);
		register float top2 __asm__("$f0") = hero->coll.top;
		SetMobyCollPill(hero->pMoby, 1, pos, hero->coll.radius, (top2 - bot) >? 0.05f);
	}
}

GAME_SECTION(GetPadFly) void GetPadFly(Hero *hero, vec4f &out, vec4f &padWindUp, float accel)
{
	vec4f in;
	in.x = -hero->stickInput.x;
	in.y = -hero->stickInput.y;
	Delt(padWindUp.z, in.x, accel);
	padWindUp.z = (padWindUp.z <? 1.0f) >? -1.0f;
	out.x = padWindUp.z;
	Delt(padWindUp.y, in.y, accel);
	padWindUp.y = (padWindUp.y <? 1.0f) >? -1.0f;
	out.y = padWindUp.y;
}

GAME_SECTION(ScaleAnim) void ScaleAnim(Hero *hero, float frame, float time, float mayaScale, float animAccel)
{
	float frameDelta;
	if (hero->anim.mayaFrm < frame) frameDelta = frame - hero->anim.mayaFrm;
	else frameDelta = frame + (hero->anim.iscale * 0.5f * hero->pMoby->animSeq->frameCnt - hero->anim.mayaFrm);
	if (time > 0.0f) {
		float animSpeed = mayaScale * frameDelta * hero->anim.iscale / time;
		if (animAccel == -1.0f) hero->anim.speed = animSpeed;
		else Delt(hero->anim.speed, animSpeed, animAccel);
	}
}

float GetAnimScaledVal(Hero *, float *, s32) __asm__("GetAnimScaledVal");

GAME_SECTION(GetAnimScaledVal) float GetAnimScaledVal(Hero *hero, float *table, s32 tableLen)
{
	float frame = hero->anim.mayaFrm;
	s32 prev = tableLen - 1;
	float integral;
	HERO_FRAME_TO_WORD(integral, frame);
	u32 flags = hero->anim.flags;
	s32 idx = (s32)frame;
	float rounded;
	HERO_WORD_TO_FRAME(rounded, integral);
	float fraction = frame - rounded;
	float delta = hero->anim.mayaFrmDelt;
	s32 wrapped = (idx + prev) % tableLen;
	if (!(flags & 2)) prev = wrapped;
	return fraction * table[idx] + (delta - fraction) * table[prev];
}

void DecomposeMtx4ToAng(volatile s128 *, vec4f *) __asm__("DecomposeMtx4ToAng");
void RotateAroundPoint(Hero *, vec4, float, float, float) __asm__("RotateAroundPoint");

GAME_SECTION(RotateAroundPoint) void RotateAroundPoint(Hero *self, vec4 point, float xrot, float yrot, float zrot)
{
	typedef struct rotationFrame {
		/* 0x00 */ volatile s128 matrix[4];
		/* 0x40 */ volatile s128 delta[4];
		/* 0x80 */ union {
			/* 0x00 */ float trig[4];
			/* 0x00 */ volatile s128 before;
		};
		/* 0x90 */ union {
			/* 0x00 */ float pair[4];
			/* 0x00 */ volatile s128 after;
		};
	} rotationFrame_t;
	rotationFrame_t work;
	register Hero *hero __asm__("$9") = self;
	s128 arg = point.v;

	s32 zero = 0;
	vec4f *rot = &hero->rot;
	s128 pivot;
	VU0_OP("qmtc2.ni %1, %0" : "=j"(pivot) : "r"(arg) : "memory");
	s128 sc;
	float rx = hero->rot.x;
	register float out __asm__("$5") = ({ union { vec4f *v; float i; } u; u.v = rot; u.i; });
	register s128 rxBits __asm__("$4");
	FLOAT_BITS_REG(rxBits, rx);
	s32 xBits;
	FLOAT_BITS_ORDERED(xBits, xrot);
	sc = rxBits;
	s32 yBits;
	FLOAT_BITS_ORDERED(yBits, yrot);
	register s128 rxPair __asm__("$4");
	VU0_ASM("vcallms %2\n\tqmfc2.i %0, %1" : "=r"(rxPair), "+j"(sc) : "i"(VU0_SIN_COS));
	register s128 zBits __asm__("$13");
	FLOAT_BITS_ORDERED(zBits, zrot);
	s128 rxCos;
	rxCos = wordsYzx(rxPair);
	register float sx __asm__("$f9") = vecLowFloatOrdered(rxPair);
	float cx = vecLowFloat(rxCos);
	work.trig[0] = sx;
	work.trig[1] = cx;
	volatile s128 *matrix = work.matrix;
	float ry = rot->y;
	register s128 ryBits __asm__("$6");
	FLOAT_BITS_ORDERED(ryBits, ry);
	sc = ryBits;
	register s128 ryPair __asm__("$6");
	ryPair = vecSinCos(sc);
	s128 ryCos;
	MMI_ASM("prot3w %0, %1" : "=r"(ryCos) : "r"(ryPair));
	register float sy __asm__("$f0") = vecLowFloatOrdered(ryPair);
	float cy = vecLowFloat(ryCos);
	work.trig[0] = sy;
	work.trig[1] = cy;
	register float sxsy __asm__("$f5") = sx * sy;
	register float cxsy __asm__("$f6") = cx * sy;
	float rz = rot->z;
	sy = -sy;
	register s32 rzBits __asm__("$6");
	FLOAT_BITS_ORDERED(rzBits, rz);
	register float z2 __asm__("$f4") = cx * cy;
	register float z1 __asm__("$f1") = cy * sx;
	sc = vecFromBits(rzBits);
	register s32 z0Bits __asm__("$11");
	FLOAT_BITS_ORDERED(z0Bits, sy);
	register s128 rzPair __asm__("$6");
	rzPair = vecSinCos(sc);
	register s128 a __asm__("$8");
	a = wordsMergeLow(zero, z0Bits);
	register float sz __asm__("$f8") = vecLowFloatOrdered(rzPair);
	register s128 rzCos __asm__("$2");
	MMI_ASM("prot3w %0, %1" : "=r"(rzCos) : "r"(rzPair));
	register s32 z1Bits __asm__("$14");
	FLOAT_BITS_ORDERED(z1Bits, z1);
	register float cz __asm__("$f0") = vecLowFloat(rzCos);
	float m11 = sxsy * sz;
	float m10 = cx * sz;
	work.trig[1] = cz;
	register float m21 __asm__("$f1") = cxsy * sz;
	s128 b;
	b = wordsMergeLow(zero, z1Bits);
	register float neg __asm__("$f2") = -cz;
	register s32 wideZero __asm__("$11") = 0;
	sxsy = cz * sxsy;
	sc = vecFromBits(xBits);
	cx = cx * cz;
	{ register s128 w __asm__("vf0"); work.matrix[3] = w; }
	cxsy = cxsy * cz;
	work.trig[0] = sz;
	cz = cy * cz;
	VU0_ASM("sqc2 vf0, %0" : "=m"(work.delta[3]));
	cy = cy * sz;
	register s128 last __asm__("vf3") = work.matrix[3];
	register s32 z2Bits __asm__("$14");
	FLOAT_BITS_ORDERED(z2Bits, z2);
	s128 c;
	MMI_ASM("pextlw %0, %1, %2" : "=r"(c) : "r"(wideZero), "r"(z2Bits));
	neg = neg * sx;
	sxsy = sxsy - m10;
	s128 dLast ; VU0_ASM("lqc2 %0, %1" : "=j"(dLast) : "m"(work.delta[3]));
	cx = cx + m11;
	sx = sx * sz;
	register s32 y0 __asm__("$11");
	FLOAT_BITS_ORDERED(y0, cy);
	register s32 x0 __asm__("$14");
	FLOAT_BITS_ORDERED(x0, cz);
	register s128 xy0 __asm__("$2");
	xy0 = wordsMergeLow(y0, x0);
	cxsy = cxsy + sx;
	register s128 r0 __asm__("$3");
	MMI_ASM("pcpyld %0, %1, %2" : "=r"(r0) : "r"(a), "r"(xy0));
	neg = neg + m21;
	register s128 v0 __asm__("vf8");
	v0 = vecFromBits(r0);
	register s32 y1 __asm__("$8");
	y1 = floatBits(cx);
	register s32 x1 __asm__("$14");
	FLOAT_BITS_ORDERED(x1, sxsy);
	accMulX(v0, pivot);
	register s128 xy1 __asm__("$3");
	xy1 = wordsMergeLow(y1, x1);
	work.matrix[0] = v0;
	s128 r1;
	MMI_ASM("pcpyld %0, %1, %2" : "=r"(r1) : "r"(b), "r"(xy1));
	s128 v1;
	v1 = r1;
	register s32 y2 __asm__("$3");
	FLOAT_BITS_ORDERED(y2, neg);
	register s32 x2 __asm__("$7");
	x2 = floatBits(cxsy);
	accMaddY(v1, pivot);
	register s128 xy2 __asm__("$2");
	xy2 = wordsMergeLow(y2, x2);
	work.matrix[1] = v1;
	register s128 r2 __asm__("$8");
	MMI_ASM("pcpyld %0, %1, %2" : "=r"(r2) : "r"(c), "r"(xy2));
	s128 v2;
	v2 = r2;
	accMaddZ(v2, pivot);
	work.matrix[2] = v2;
	s128 before;
	VU0_ASM("vmaddw.xyzw %0, %1, %2w" : "=j"(before) : "j"(last), "j"(pivot));
	register s128 xPair __asm__("$10");
	xPair = vecSinCos(sc);
	work.before = before;
	sc = vecFromBits(yBits);
	register float dx __asm__("$f6") = vecLowFloatOrdered(xPair);
	register s128 yPair __asm__("$12");
	yPair = vecSinCos(sc);
	register s128 xCos __asm__("$6");
	MMI_ASM("prot3w %0, %1" : "=r"(xCos) : "r"(xPair));
	sc = zBits;
	register s128 yCos __asm__("$3");
	MMI_ASM("prot3w %0, %1" : "=r"(yCos) : "r"(yPair));
	register s128 zPair __asm__("$13");
	VU0_ASM("vcallms %2\n\tqmfc2.i %0, %1" : "=r"(zPair), "+j"(sc) : "i"(VU0_SIN_COS));
	register float ey __asm__("$f8") = vecLowFloatOrdered(yCos);
	s128 zCos;
	zCos = wordsYzx(zPair);
	register float dy __asm__("$f7") = vecLowFloatOrdered(yPair);
	register float ez __asm__("$f10") = vecLowFloatOrdered(zCos);
	register float dxdy __asm__("$f4") = dx * dy;
	register float p __asm__("$f2") = ey * ez;
	register float dz __asm__("$f9") = vecLowFloatOrdered(zPair);
	register float ex __asm__("$f5") = vecLowFloat(xCos);
	float u = ey * dz;
	register float w __asm__("$f1") = -dy;
	register s32 zero1 __asm__("$10") = 0;
	register s32 px __asm__("$8");
	FLOAT_BITS_ORDERED(px, p);
	register float cross __asm__("$f11") = dxdy * dz;
	work.pair[0] = dx;
	p = ex * ez;
	work.pair[1] = ex;
	register s32 py __asm__("$14");
	FLOAT_BITS_ORDERED(py, u);
	u = ex * dz;
	work.pair[0] = dy;
	p = p + cross;
	work.pair[1] = ey;
	register s32 pz __asm__("$11");
	FLOAT_BITS_ORDERED(pz, w);
	dxdy = ez * dxdy;
	register s128 dA __asm__("$3");
	MMI_ASM("pextlw %0, %1, %2" : "=r"(dA) : "r"(zero1), "r"(pz));
	w = ex * dy;
	register s128 dXY __asm__("$2");
	dXY = wordsMergeLow(py, px);
	register float n __asm__("$f3") = -ez;
	register s128 dR __asm__("$10");
	MMI_ASM("pcpyld %0, %1, %2" : "=r"(dR) : "r"(dA), "r"(dXY));
	dxdy = dxdy - u;
	s128 d0;
	d0 = vecFromBits(dR);
	register s32 by __asm__("$11");
	by = floatBits(p);
	accMulX(v0, d0);
	u = ey * dx;
	register s32 zero2 __asm__("$8") = 0;
	p = w * dz;
	accMaddY(v1, d0);
	n = n * dx;
	accMaddZ(v2, d0);
	w = w * ez;
	s128 row0;
	row0 = accMaddW(last, d0);
	dx = dx * dz;
	work.trig[0] = xrot;
	register s32 bx __asm__("$14");
	FLOAT_BITS_ORDERED(bx, dxdy);
	ex = ex * ey;
	register s128 bxy __asm__("$3");
	bxy = wordsMergeLow(by, bx);
	register s32 bz __asm__("$10");
	FLOAT_BITS_ORDERED(bz, u);
	register s128 bzw __asm__("$2");
	bzw = wordsMergeLow(zero2, bz);
	n = n + p;
	w = w + dx;
	register s128 bRow __asm__("$11");
	MMI_ASM("pcpyld %0, %1, %2" : "=r"(bRow) : "r"(bzw), "r"(bxy));
	register s32 cZbits __asm__("$14");
	FLOAT_BITS_ORDERED(cZbits, ex);
	s128 d1;
	d1 = bRow;
	register s128 czw __asm__("$3");
	czw = wordsMergeLow(zero2, cZbits);
	accMulX(v0, d1);
	register s32 cYbits __asm__("$6");
	cYbits = floatBits(n);
	accMaddY(v1, d1);
	register s32 cXbits __asm__("$7");
	cXbits = floatBits(w);
	accMaddZ(v2, d1);
	register s128 cxy __asm__("$2");
	cxy = wordsMergeLow(cYbits, cXbits);
	s128 row1;
	row1 = accMaddW(last, d1);
	register s128 cRow __asm__("$8");
	MMI_ASM("pcpyld %0, %1, %2" : "=r"(cRow) : "r"(czw), "r"(cxy));
	work.trig[1] = yrot;
	s128 d2;
	d2 = cRow;
	work.trig[2] = zrot;
	VU0_ASM("vmulax.xyzw ACC, %0, %1x" : : "j"(v0), "j"(d2));
	work.delta[2] = d2;
	accMaddY(v1, d2);
	work.pair[0] = dz;
	accMaddZ(v2, d2);
	work.pair[1] = ez;
	s128 row2;
	row2 = accMaddW(last, d2);
	work.delta[0] = d0;
	accMulX(v0, dLast);
	work.delta[1] = d1;
	accMaddY(v1, dLast);
	work.matrix[0] = row0;
	accMaddZ(v2, dLast);
	work.matrix[1] = row1;
	last = accMaddW(last, dLast);
	work.matrix[2] = row2;
	accMulX(row0, pivot);
	work.matrix[3] = last;
	accMaddY(row1, pivot);
	accMaddZ(row2, pivot);
	last = accMaddW(last, pivot);
	work.after = last;
	before = vecSub3(before, last);
	s128 pos = hero->pos.v;
	pos = vecAdd3(pos, before);
	hero->pos.v = pos;
	DecomposeMtx4ToAng(matrix, ({union {vec4f *v; float i;} u;u.i=out;u.v;}));
}

void RotateAroundCG(Hero *, float, float, float) __asm__("RotateAroundCG");

GAME_SECTION(RotateAroundCG) void RotateAroundCG(Hero *hero, float xrot, float yrot, float zrot)
{
	register s128 pivot __asm__("vf1");
	s128 offset;
	register float height __asm__("$2") = 0.6f;
	VU0_OP("qmtc2.ni %1, %0" : "=j"(pivot) : "rJ"(0));
	VU0_OP("qmtc2.ni %1, %0" : "=j"(offset) : "r"(height));
	pivot = vecSetZFree(pivot, offset);
	vec4 point;
	point.v = pivot;
	RotateAroundPoint(hero, point, xrot, yrot, zrot);
}

GAME_SECTION(SpawnWaterRings) void SpawnWaterRings(Hero *hero, s32 rand_rate, s32 rate)
{
	if (++hero->swim.ring_timer > rate) {
		vec4 pos;
		s128 tmp = MB_RandomizeVectorRange(-0.05f, 0.05f);
		register s128 v __asm__("vf1");
		v = vecLoad(hero->pos.v);
		s32 height = *(s32 *)&hero->ground.waterHeight;
		s128 offset;
		offset = vecFromBits(tmp);
		float low = 0.4f;
		v = vecAdd3(v, offset);
		float high = 0.6f;
		pos.v = v;
		s128 z;
		z = vecFromBits(height);
		v = vecSetZ(v, z);
		pos.v = v;
		SpawnPart_045(pos, MB_randRange(low, high), 0, -1, 5250.0f);
		hero->swim.ring_timer = MB_rand(rand_rate);
	}
}

float FastAddRots(float, float) __asm__("FastAddRots");
// The prototype passes the water height pointer in $6, after two vector references.
part *SpawnPart_046(vec4 &, vec4 &, float, float, float *) __asm__("SpawnPart_046");
void SpawnWaterWake(Hero *, s32, s32) __asm__("SpawnWaterWake");

GAME_SECTION(SpawnWaterWake) void SpawnWaterWake(Hero *hero, s32 rand_rate, s32 rate)
{
	if (++hero->swim.wake_timer > rate) {
		typedef struct wakeFrame {
			/* 0x00 */ float trig[2];
			/* 0x10 */ vec4 vel;
			/* 0x20 */ vec4 pos;
			/* 0x30 */ volatile vec4 distance;
		} wakeFrame_t;

		wakeFrame_t data;
		// Only the low lane (18.0f) is used by vmulx below.
		s32 factor = 0x41900000;
		MMI_OP("sq %1, %0" : "=m"(data.distance.v) : "r"(factor));
		s32 i = 0;
		vec4 *pVel = &data.vel;
		vec4 *pPos = &data.pos;
		float *water = &hero->ground.waterHeight;
		do {
			float rot;
			if (!i) rot = FastAddRots(hero->rot.z, 0.785398f);
			else rot = FastSubRots(hero->rot.z, 0.785398f);

			register float forwardScale __asm__("$f2") = NtscPalSpeedPerSecAdjuster;
			register s32 angleBits __asm__("$3");
			FLOAT_BITS_ORDERED(angleBits, rot);
			register float wakeScale __asm__("$f1") = 0.6f;
			s128 sinCosVu;
			sinCosVu = vecFromBits(angleBits);
			register float speed __asm__("$f4") = hero->heroSpeedAdjuster;
			s128 wakePair;
			wakePair = vecSinCos(sinCosVu);
			wakeScale = forwardScale * wakeScale;
			register float forwardSpeed __asm__("$f0") = 1.5f;
			register s128 tmp __asm__("$2");
			MMI_ASM("prot3w %0, %1" : "=r"(tmp) : "r"(wakePair));
			register float sine __asm__("$f5") = vecLowFloatOrdered(wakePair);
			forwardScale = forwardScale * forwardSpeed;
			float cosine = vecLowFloatOrdered(tmp);
			wakeScale = wakeScale * speed;

			register float heading __asm__("$f3") = hero->rot.z;
			register s128 headingBits __asm__("$7");
			FLOAT_BITS_ORDERED(headingBits, heading);
			register s128 upper __asm__("$6");
			s32 zeroZ = fastZeroOrdered();
			upper = wordsWidenLowFree(zeroZ);
			forwardScale = forwardScale * speed;
			sinCosVu = headingBits;
			register float y __asm__("$f0") = sine * wakeScale;
			register s128 headingPair __asm__("$7");
			headingPair = vecSinCos(sinCosVu);
			wakeScale = cosine * wakeScale;
			MMI_ASM("prot3w %0, %1" : "=r"(tmp) : "r"(headingPair));
			float headingCos = vecLowFloatOrdered(tmp);

			s128 scale = data.distance.v;
			register s32 by __asm__("$9");
			FLOAT_BITS_ORDERED(by, y);
			register s32 bx __asm__("$8");
			FLOAT_BITS_ORDERED(bx, wakeScale);
			float headingSin = vecLowFloatOrdered(headingPair);
			register s128 lo __asm__("$3");
			lo = wordsMergeLow(by, bx);
			y = headingSin * forwardScale;
			register s128 packet __asm__("$2");
			MMI_ASM("pcpyld %0, %1, %2" : "=r"(packet) : "r"(upper), "r"(lo));
			forwardScale = headingCos * forwardScale;

			s128 v;
			v = vecFromBits(packet);
			s128 offset;
			offset = vecCopy(v);
			register float maxSize __asm__("$f13") = 0.5f;
			offset = vecScale3(offset, scale);

			register s32 fy __asm__("$7");
			FLOAT_BITS_ORDERED(fy, y);
			register s32 fx __asm__("$5");
			FLOAT_BITS_ORDERED(fx, forwardScale);
			s128 p = hero->pos.v;
			packet = wordsMergeLow(fy, fx);
			p = vecAdd3(p, offset);
			MMI_ASM("pcpyld %0, %0, %1" : "+r"(upper) : "r"(packet));
			data.vel.v = v;
			offset = vecFromBitsFree(upper);

			s32 heightBits = *(s32 *)&hero->ground.waterHeight;
			v = vecSub3(v, offset);
			data.pos.v = p;
			offset = vecFromBits(heightBits);
			((volatile float *)data.trig)[0] = sine;
			p = vecSetZ(p, offset);
			((volatile float *)data.trig)[1] = cosine;
			float minSize = 0.4f;
			data.pos.v = p;
			data.vel.v = v;
			data.trig[0] = headingSin;
			data.trig[1] = headingCos;

			float size = MB_randRange(minSize, maxSize);
			float spin = -2.0f;
			if (!i) spin = 2.0f;
			SpawnPart_046(*pPos, *pVel, size, spin, water);
			hero->swim.wake_timer = rand_rate ? MB_rand(rand_rate) : 0;
		} while (++i < 2);
	}
}

float MB_randRot() __asm__("MB_randRot");
s32 MB_randRangeInt(s32, s32) __asm__("MB_randRangeInt");
part *SpawnPart_035(vec4 &, vec4 &, s32, s32) __asm__("SpawnPart_035");
void SpawnWaterDrops(Hero *, s32, s32) __asm__("SpawnWaterDrops");

GAME_SECTION(SpawnWaterDrops) void SpawnWaterDrops(Hero *hero, s32 rand_rate, s32 rate)
{
	if (++hero->swim.drop_timer > rate) {
		volatile float trig[2];
		vec4 pos;
		vec4 vel;
		float minVerticalSpeed = 3.0f;
		s128 offset = MB_RandomizeVectorRange(-0.15f, 0.15f);
		register float z __asm__("$f0") = hero->ground.waterHeight;
		register s128 offsetVu __asm__("vf3");
		offsetVu = offset;
		register float dz __asm__("$f1") = 0.1f;
		register s32 eight __asm__("$3") = 0x41000000;
		s128 position;
		position = vecLoad(hero->pos.v);
		vec4 *pPos = &pos;
		z += dz;
		VU0_ASM("vadd.xyz %0, %0, %1" : "+j"(position) : "j"(offsetVu));
		VU0_ASM("qmtc2.ni %1, %0" : "=j"(offsetVu) : "r"(eight));
		s128 actual = hero->move.actual.v;
		actual = vecScale3Free(actual, offsetVu);
		register s32 heightBits __asm__("$3");
		FLOAT_BITS_ORDERED(heightBits, z);
		register s64 heightWord __asm__("$2") = heightBits;
		position = vecAdd3(position, actual);
		pos.v = position;
		s128 height;
		VU0_ASM("qmtc2.ni %1, %0" : "=j"(height) : "r"(heightWord));
		position = vecSetZ(position, height);
		pos.v = position;

		float angle = MB_randRot();
		float adjust = NtscPalSpeedPerSecAdjuster;
		float speed = hero->heroSpeedAdjuster;
		float magnitude = MB_randRange(adjust * 0.0f * speed, adjust * minVerticalSpeed * speed);
		register s128 angleBits __asm__("$5");
		FLOAT_BITS_ORDERED(angleBits, angle);
		float adjust2 = NtscPalSpeedPerSecAdjuster;
		s128 sinCosVu;
		float maxVerticalSpeed = 6.5f;
		sinCosVu = angleBits;
		register s128 pair __asm__("$5");
		pair = vecSinCos(sinCosVu);
		float low = adjust2 * minVerticalSpeed;
		s128 rot;
		MMI_ASM("prot3w %0, %1" : "=r"(rot) : "r"(pair));

		// Reload both values after the random speed calculation.
		s128 move = ((volatile Hero *)hero)->move.actual.v;
		float speed2 = ((volatile Hero *)hero)->heroSpeedAdjuster;
		register float cosine __asm__("$f20") = vecLowFloatOrdered(rot);
		register float momentum __asm__("$f4") = 0.75f;
		float high = adjust2 * maxVerticalSpeed;
		register float sine __asm__("$f2") = vecLowFloatOrdered(pair);
		// Extract the two horizontal components of the actual movement.
		register s128 rotatedMove __asm__("$4");
		register float dx __asm__("$f1");
		float dy;
		MMI_OP("prot3w %0, %3\n\tmtc1 %0, %1\n\tmtc1 %3, %2"
			: "=&r"(rotatedMove), "=f"(dy), "=f"(dx) : "r"(move));
		trig[1] = cosine;
		trig[0] = sine;
		register float y __asm__("$f21") = sine * magnitude;
		float driftY = dy * momentum;
		cosine = cosine * magnitude;
		float driftX = dx * momentum;
		cosine = cosine + driftX;
		y = y + driftY;
		float vz = MB_randRange(low * speed2, high * speed2);

		// Pack the horizontal and vertical speeds into one velocity vector.
		register s32 xbits __asm__("$2");
		FLOAT_BITS_ORDERED(xbits, cosine);
		vec4 *pVel = &vel;
		register s32 ybits __asm__("$6");
		FLOAT_BITS_ORDERED(ybits, y);
		register s128 xy __asm__("$3");
		xy = wordsMergeLow(ybits, xbits);
		float zbits = vz;
		s128 xyz;
		xyz = wordsWidenLowFree(zbits);
		MMI_OP("pcpyld %0, %0, %1" : "+r"(xyz) : "r"(xy));
		vel.v = xyz;

		s32 life = MB_randRangeInt(90, 120);
		if (hero->waterDepth < 0.25f)
			SpawnPart_035(*pPos, *pVel, 3, life);
		else
			SpawnPart_035(*pPos, *pVel, 1, life);
		hero->swim.drop_timer = MB_rand(rand_rate);
	}
}

void SpawnPart_028(vec4 &, mtx3 *, float) __asm__("SpawnPart_028");
part *SpawnPart_034(vec4 &, vec4 &, float, float, s32) __asm__("SpawnPart_034");
void GetMobyJointWorld(MobyInstance *, s32, vec4 &) __asm__("GetMobyJointWorld");
void SpawnWaterBubbles(Hero *, s32, s32, s32) __asm__("SpawnWaterBubbles");
GAME_SECTION(SpawnWaterBubbles) void SpawnWaterBubbles(Hero *hero, s32 bubble_cnt, s32 location, s32 dust)
{
	s32 i = 0;
	if (bubble_cnt <= 0)
		return;
	register float lo __asm__("$f25") = -0.1f;
	register float hi __asm__("$f22") = 0.1f;
	float vlo = -0.4f;
	float vhi = 0.4f;
	do {
		vec4 pos, vel;
		if (!location) {
			float x = MB_randRange(lo, hi);
			float upper = hi;
			float lower = lo;
			float y = MB_randRange(lower, upper);
			float z = MB_randRange(-0.5f, hi);
			register float xb __asm__("$2") = x;

			register s32 yb __asm__("$6");
			yb = floatBits(y);
			register s128 xy __asm__("$3");
			MMI_ASM("pextlw %0, %1, %2" : "=r"(xy) : "r"(yb), "r"(xb));
			s128 src = hero->pos.v;
			s32 zb;
			s128 xyz;
			zb = floatBits(z);
			xyz = wordsWidenLow(zb);
			xyz = wordsJoinLow(xyz, xy);
			s128 off;
			off = xyz;
			src = vecAdd3(src, off);
			pos.v = src;
		} else if (location == 1) {
			if (i & 1)
				goto oddHand;
			GetMobyJointWorld(hero->pMoby, 0, pos);
			goto done;
		oddHand:
			GetMobyJointWorld(hero->pMoby, 14, pos);
		} else if (location == 2) {
			if (i & 1)
				goto oddFoot;
			GetMobyJointWorld(hero->pMoby, 16, pos);
			goto done;
		oddFoot:
			GetMobyJointWorld(hero->pMoby, 15, pos);
		}
	done:
		s128 p = pos.v;
		float height = hero->ground.waterHeight;
		s128 cp = p;
		s128 high;
		high = wordsZFirstFree(cp);
		float pz = vecLowFloat(high);
		register u8 above __asm__("$3") = 1;
		if (!(height < pz))
			above = 0;
		register s32 test __asm__("$2") = above;
		if (test) {
			register s32 hb __asm__("$6");
			hb = floatBits(height);
			register s64 word __asm__("$2") = hb;
			register s128 h __asm__("vf2");
			VU0_OP("qmtc2.ni %1, %0" : "=j"(h) : "r"(word));
			p = vecSetZ(p, h);
			pos.v = p;
		}
		s128 v = hero->move.actual.v;
		vel.v = v;
		register s128 scale __asm__("vf2");
		if (hero->state == HERO_STATE_IDLEUNDER) {
			s128 amount;
			HERO_BUBBLE_SCALE(amount);
			scale = amount;
		} else {
			s32 amount = 0x3f333333;
			VU0_OP("qmtc2.ni %1, %0" : "=j"(scale) : "r"(amount));
		}
		v = vecScale3Free(v, scale);
		VU0_ASM("sqc2 %1, %0" : "=m"(vel.v) : "j"(v));
		float adjust = NtscPalSpeedPerSecAdjuster;
		float speed = hero->heroSpeedAdjuster;
		float x = MB_randRange(adjust * vlo * speed, adjust * vhi * speed);
		adjust = NtscPalSpeedPerSecAdjuster;
		speed = hero->heroSpeedAdjuster;
		float y = MB_randRange(adjust * vlo * speed, adjust * vhi * speed);
		float az = NtscPalSpeedPerSecAdjuster;
		speed = hero->heroSpeedAdjuster;
		register float zero __asm__("$f1") = 0.0f;
		float vzlo = -az;
		az = az * zero;
		float z = MB_randRange(vzlo * speed, az * speed);
		register s32 xb __asm__("$2");
		FLOAT_BITS_ORDERED(xb, x);
		register vec4 *pVel __asm__("$16") = &vel;
		register s32 yb __asm__("$6");
		FLOAT_BITS_ORDERED(yb, y);
		register s128 xy __asm__("$3");
		xy = wordsMergeLowFree(yb, xb);
		register s128 src __asm__("vf1") = vel.v;
		s32 zb;
		FLOAT_BITS_ORDERED(zb, z);
		s128 xyz;
		xyz = wordsWidenLowFree(zb);
		MMI_OP("pcpyld %0, %0, %1" : "+r"(xyz) : "r"(xy));
		s128 off;
		off = xyz;
		VU0_OP("vadd.xyz %0, %0, %1" : "+j"(src) : "j"(off));
		vel.v = src;
		if (dust) {
			mtx3 *mat = &hero->pMoby->rMtx;
			float size = MB_randRange(0.7f, 1.1f);
			SpawnPart_028(pos, mat, hero->move.speed * size);
		} else {
			float size = MB_randRange(4200.0f, 7350.0f);
			SpawnPart_034(pos, *pVel, size, -1.0f, 0x88a0a0a0);
		}
	} while (++i < bubble_cnt);
}

MobyInstance *SpawnMoby_775(vec4 &, float, float, char, char) __asm__("SpawnMoby_775");
void SpawnWaterSplash(Hero *, s32, s32, s32) __asm__("SpawnWaterSplash");
GAME_SECTION(SpawnWaterSplash) void SpawnWaterSplash(Hero *hero, s32 ring_cnt, s32 drop_cnt, s32 splash_moby)
{
	volatile float trig[2];
	vec4 splashPos, ringPos, vel, pos;
	if (splash_moby) {
		s128 p = hero->pos.v;
		s32 word = *(s32 *)&hero->ground.waterHeight;
		s128 h;
		h = vecFromBits(word);
		register float sr __asm__("$1") = 2.25f;
		float size = sr;
		register float gr __asm__("$1") = 1.025f;
		register float growth __asm__("$f13") = gr;
		vec4 *point = &splashPos;
		vecStore(splashPos.v, p);
		register s32 mode __asm__("$5") = 3;
		p = vecSetZ(p, h);
		register s64 flag __asm__("$6") = 0;
		splashPos.v = p;
		SpawnMoby_775(*point, size, growth, mode, flag);
	}
	vec4 *ring = &ringPos;
	if (ring_cnt > 0) {
		register float r __asm__("$f20") = 0.3f;
		do {
			--ring_cnt;
			s128 offset = MB_RandomizeVectorRange(-0.3f, r);
			s128 p = hero->pos.v;
			register s32 word __asm__("$3") = *(s32 *)&hero->ground.waterHeight;
			s128 h;
			h = vecFromBits(offset);
			register float maxR __asm__("$f13") = 0.6f;
			p = vecAdd3(p, h);
			register float minR __asm__("$f12") = r;
			ringPos.v = p;
			h = vecFromBits(word);
			p = vecSetZFree(p, h);
			ringPos.v = p;
			float size = MB_randRange(minR, maxR);
			register Hero *me __asm__("$17") = hero;
			float *water = &me->ground.waterHeight;
			SpawnPart_045(*ring, size, water, -1, 5250.0f);
		} while (ring_cnt);
	}
	register s32 n __asm__("$18") = drop_cnt;
	if (drop_cnt > 0) {
		register s128 bits0 __asm__("$0");
		float zero;
		zero = vecLowFloatOrdered(bits0);
		register float three __asm__("$f23") = 3.0f;
		vec4 *pVel = &vel;
		register float eight __asm__("$f22") = 8.0f;
		vec4 *pPos = &pos;
		do {
			--n;
			float a = MB_randRot();
			register float adj __asm__("$f12") = NtscPalSpeedPerSecAdjuster;
			float speed = hero->heroSpeedAdjuster;
			float mag = MB_randRange(adj * zero * speed, adj * three * speed);
			adj = NtscPalSpeedPerSecAdjuster;
			register s32 bits __asm__("$3");
			FLOAT_BITS_ORDERED(bits, a);
			s128 sc;
			sc = vecFromBits(bits);
			float speed2 = hero->heroSpeedAdjuster;
			float high = adj * eight;
			s128 pair;
			pair = vecSinCos(sc);
			adj = adj * three;
			s128 rot;
			rot = wordsYzx(pair);
			register float x __asm__("$f21") = vecLowFloatOrdered(rot);
			float y = vecLowFloatOrdered(pair);
			HERO_STORE_TRIG(trig[0], y);
			high = high * speed2;
			trig[1] = x;
			adj = adj * speed2;
			x = x * mag;
			y = y * mag;
			float z = MB_randRange(adj, high);
			register s32 yb __asm__("$6");
			FLOAT_BITS_ORDERED(yb, y);
			register float lo __asm__("$f12") = zero;
			register s32 xb __asm__("$4");
			FLOAT_BITS_ORDERED(xb, x);
			register s128 xy __asm__("$2");
			xy = wordsMergeLow(yb, xb);
			s128 p = hero->pos.v;
			s32 zb;
			FLOAT_BITS_ORDERED(zb, z);
			register s128 xyz __asm__("$4");
			xyz = wordsWidenLow(zb);
			register float hi __asm__("$f13") = 0.2f;
			MMI_ASM("pcpyld %0, %0, %1" : "+r"(xyz) : "r"(xy));
			pos.v = p;
			float dx = vecLowFloatOrdered(xyz);
			rot = wordsYzx(xyz);
			float dy = vecLowFloatOrdered(rot);
			dx = dx * eight;
			vecStoreGpr(vel.v, xyz);
			dy = dy * eight;
			register s32 xoff __asm__("$6");
			FLOAT_BITS_ORDERED(xoff, dx);
			register s64 word __asm__("$2") = xoff;
			s128 off;
			VU0_ASM("qmtc2.ni %1, %0" : "=j"(off) : "r"(word));
			register s32 yoff __asm__("$2");
			yoff = floatBits(dy);
			p = vecAddX(p, off);
			register s64 wordY __asm__("$3") = yoff;
			pos.v = p;
			VU0_OP("qmtc2.ni %1, %0" : "=j"(off) : "r"(wordY));
			p = vecAddYFree(p, off);
			pos.v = p;
			float d = MB_randRange(lo, hi);
			register s32 count __asm__("$4") = 2;
			float level = hero->ground.waterHeight - d;
			p = pos.v;
			register s32 hbits __asm__("$3");
			hbits = floatBits(level);
			register s64 hw __asm__("$2") = hbits;
			VU0_OP("qmtc2.ni %1, %0" : "=j"(off) : "r"(hw));
			p = vecSetZ(p, off);
			pos.v = p;
			s32 type = MB_rand(count);
			s32 life = MB_randRangeInt(90, 120);
			SpawnPart_035(*pPos, *pVel, type, life);
		} while (n);
	}
}

part *SpawnPart_004(vec4 &, vec4 &, s32, s32, s32, s32, s32, s32) __asm__("SpawnPart_004");
extern float NtscPalAccelPerSecAdjuster;
float MB_randRange2(float, float) __asm__("MB_randRange2");
void SpawnPart_025(vec4 &, vec4 &, s32, float, float) __asm__("SpawnPart_025");
void SpawnLavaAssParticles(Hero *) __asm__("SpawnLavaAssParticles");
extern MathUtilities MU __asm__("D_222010");

GAME_SECTION(SpawnLavaAssParticles) void SpawnLavaAssParticles(Hero *hero)
{
	volatile float trig[2];
	vec4 pos;
	vec4 vel;
	vec4 pos2;
	vec4 vel2;

	if (FastDecTimer(hero->jump.particleTimer2)) {
		vec4 *point = &pos;
		point->v = hero->pos.v;
		float angle = FastAddRots(hero->rot.z, 1.57079637f);
		float speed = hero->heroSpeedAdjuster;
		float adjust = NtscPalSpeedPerSecAdjuster;
		register float radius __asm__("$f0") = MB_randRange2(adjust * 0.2f * speed, adjust * 0.7f * speed);
		register s128 raw __asm__("$3");
		FLOAT_BITS_ORDERED(raw, angle);
		float accel = NtscPalAccelPerSecAdjuster;
		s128 sc;
		register float gravity __asm__("$f1") = -8.0f;
		register s128 pair __asm__("$3");
		sc = raw;
		pair = vecSinCos(sc);
		float heroSpeed = hero->heroSpeedAdjuster;
		register float sine __asm__("$f4") = vecLowFloat(pair);
		register s128 tmp __asm__("$2");
		MMI_ASM("prot3w %0, %1" : "=r"(tmp) : "r"(pair));
		accel = accel * gravity;
		float cosine = vecLowFloat(tmp);
		register float y __asm__("$f1") = sine * radius;
		register s128 upper __asm__("$3");
		register s32 zeroW __asm__("$5") = fastZeroOrdered();
		register s32 zeroZ __asm__("$4") = fastZeroOrdered();
		MMI_ASM("pextlw %0, %1, %2" : "=r"(upper) : "r"(zeroW), "r"(zeroZ));
		radius = cosine * radius;
		register s128 v __asm__("vf1");
		VU0_ASM("lqc2 %0, %1" : "=j"(v) : "m"(vel.v));
		accel = accel * heroSpeed;
		float size = -1.0f;
		register s32 by __asm__("$4");
		FLOAT_BITS_ORDERED(by, y);
		register s32 bx __asm__("$5");
		FLOAT_BITS_ORDERED(bx, radius);
		tmp = wordsMergeLowFree(by, bx);
		register s128 bits __asm__("$0");
		float zero;
		zero = vecLowFloatOrdered(bits);
		MMI_ASM("pcpyld %0, %0, %1" : "+r"(upper) : "r"(tmp));
		vec4 *partVel = &vel;
		register s128 off __asm__("vf2");
		off = upper;
		trig[0] = sine;
		register s32 w __asm__("$3");
		FLOAT_BITS_ORDERED(w, accel);
		VU0_ASM("vmove.xyz %0, %1" : "+j"(v) : "j"(off));
		u64 packed = (u64)w << 32;
		vel.v = v;
		MMI_ASM("pcpyld %0, %1, $0" : "=r"(tmp) : "r"(packed));
		register vec4 *partPos __asm__("$4") = point;
		off = vecFromBits(tmp);
		register s32 color __asm__("$6") = 0;
		v = vecCopyW(v, off);
		trig[1] = cosine;
		vel.v = v;
		SpawnPart_025(*partPos, *partVel, color, size, zero);
		hero->jump.particleTimer2 = MB_randRangeInt(2, 3);
	}

	if (FastDecTimer(hero->jump.particleTimer)) {
		float fade = (float)(40 - hero->timers.state) / 40.0f;
		fade = fade <? 1.0f;
		fade = fade >? 0.0f;
		s32 alpha = (s32)(fade * 240.0f);
		alpha = alpha <? 160;
		alpha = alpha >? 32;
		s32 color = ((u32)alpha << 24) | 0xc0f0;
		vec4 *sparkPos = &pos2;
		vec4 *sparkVel = &vel2;
		s32 i = 56;
		do {
			s32 start = (s32)(MB_randRange(4200.0f, 7350.0f) / 1000.0f);
			s32 maximum = (s32)(MB_randRange(21000.0f, 31500.002f) / 1000.0f);
			float speed = hero->heroSpeedAdjuster;
			float adjust = NtscPalSpeedPerSecAdjuster;
			float radius = MB_randRange(adjust * 0.15f * speed, adjust * 0.57f * speed);
			pos2.v = hero->pos.v;
			float ang = MB_randRot();
			float elev = MB_randRot();
			vel2.v = MU.GetVectorSphere(radius, ang, elev);
			SpawnPart_004(*sparkPos, *sparkVel, color, 0x70f0, 40, start, maximum, 1);
		} while(--i >= 0);
		hero->jump.particleTimer = MB_randRangeInt(3, 7);
	}
}

extern COLLOUTPUT CollOutput;
void GetHeroRelativePolarVector(Hero *, vec4 &, float, float, float, s32) __asm__("GetHeroRelativePolarVector");
s32 CollLine_Fix(vec4 *, vec4 *, s32, MobyInstance *, s32) __asm__("CollLine_Fix");
s32 CheckWall(Hero *, float, float, float *) __asm__("CheckWall");

GAME_SECTION(CheckWall) s32 CheckWall(Hero *hero, float height, float dist, float *distToWall)
{
	vec4 near, far;
	if (fastAbs(height - hero->stashedWallCheckHeight) > 0.133f || hero->stashedWallCheckDist < dist) {
		float radius = dist + 1.0f;
		hero->stashedWallCheckHeight = height;
		hero->stashedWallCheckDist = radius;
		GetHeroRelativePolarVector(hero, near, hero->coll.radius - 0.02f, 0.0f, height, 1);
		GetHeroRelativePolarVector(hero, far, radius, 0.0f, height, 1);
		if (CollLine_Fix(&near, &far, 2, 0, 0)) {
			vec4 work[2];
			s128 diff = near.v;
			s128 len;
			len = vecOneFree();
			vec4 *ip = &CollOutput.ip;
			s128 pos = ip->v;
			diff = vecSub3Free(diff, pos);
			diff = vecSquareSelf(diff);
			s128 accLength;
			accLength = accSum2Free(diff);
			len = accAddZFree(len, diff, accLength);
			qSqrt(len);
			work[0].v = len;
			diff = qWaitRead();
			register s32 bits __asm__("$3");
			bits = vecBits(diff);
			*(s32 *)&hero->stashedWallDist = bits;
			work[1].v = diff;
		} else hero->stashedWallDist = 2000.0f;
	}
	float res = hero->stashedWallDist;
	if (res < dist) {
		if (distToWall) *distToWall = res;
		return 1;
	}
	return 0;
}

GAME_SECTION(ClearIdleTweakVals) void ClearIdleTweakVals(Hero *hero)
{
	hero->headIdle.rotOffset.y = 0;
	hero->headIdle.rotOffset.z = 0;
	const u32 tailOffset = (u32)&((Hero *)0)->tailIdle.rotOffsets[0];
	u8 *cursor = (u8 *)hero;
	for (s32 i = 3; i >= 0; --i) {
		((vec4f *)(cursor + tailOffset))->y = 0;
		((vec4f *)(cursor + tailOffset))->z = 0;
		cursor += sizeof(vec4f);
	}
}

extern vec4 CollOutputPush[];

// TrackVars layout from dltypes.txt, 0x40 bytes on EE.
struct TrackVars {
	/* 0x00 */ vec4f rot;
	/* 0x10 */ vec4 disp;
	/* 0x20 */ vec4f oldTrackRot;
	/* 0x30 */ mtx3 *oldMtx;
	/* 0x34 */ s32 pad2[2];
	/* 0x3c */ s32 flags;
};
TrackVars *MB_getTrackVars(MobyInstance *) __asm__("MB_getTrackVars");
TargetVars *MB_getTargetVars(MobyInstance *) __asm__("MB_getTargetVars");
float RelativeZComponent(Hero *, vec4 &) __asm__("RelativeZComponent");
s32 CollSphere_Fix(vec4 *, float, s32, MobyInstance *) __asm__("CollSphere_Fix");
s32 CollHotspot() __asm__("CollHotspot");
float Slope(Hero *, vec4 &) __asm__("Slope");
float FastCos(float) __asm__("FastCos");
s32 UpdateLedge(Hero *,vec4 &,vec4f &,HeroLedge *) __asm__("UpdateLedge");

GAME_SECTION(UpdateLedge) s32 UpdateLedge(Hero *self, vec4 &heroPos, vec4f &heroRot, HeroLedge *data)
{
	volatile vec4 scratch[3];
	vec4 workspace[9];
	typedef struct ledgeCache {
		/* 0x00 */ vec4 *input;
		/* 0x10 */ volatile vec4 vectors[10];
	} ledgeCache_t;
	ledgeCache_t cache;
	cache.input = &heroPos;
#define src cache.input
#define preserved cache.vectors
#define top workspace[0]
#define bot workspace[1]
#define relGroundPos workspace[2]
#define pill workspace[3]
#define near workspace[4]
#define far workspace[5]
#define wallNormal workspace[6]
#define testHigh workspace[7]
#define testLow workspace[8]
#define extension preserved[0]
#define groundPos preserved[1]
#define contact preserved[2]
#define start preserved[3]
#define unitVec preserved[4]
#define lowOffset preserved[5]
#define basis preserved[6]
	float heroRaw = ({
		union {
			float f;
			Hero *p;
		} u;
		u.p = self;
		u.f;
	});
	Hero *hero = ({
		union {
			float f;
			Hero *p;
		} u;
		u.f = heroRaw;
		u.p;
	});
	float ledgeDataRaw = ({
		union {
			float f;
			HeroLedge *p;
		} u;
		u.p = data;
		u.f;
	});
	HeroLedge *ledgeData = ({
		union {
			float f;
			HeroLedge *p;
		} u;
		u.f = ledgeDataRaw;
		u.p;
	});
	if (ledgeData && hero->state != HERO_STATE_LEDGE_GRAB)
		ledgeData->valid = 0;
	if (hero->timers.noLedge)
		return 0;
	register s32 stateOk __asm__("$16") = 0;
	if ((hero->stateType == HERO_TYPE_JUMP &&
	     (hero->jump.descend || RelativeZComponent(hero, hero->move.behavior) <
	                                NtscPalSpeedPerSecAdjuster * 0.5f * hero->heroSpeedAdjuster)) ||
	    hero->stateType == HERO_TYPE_FALL || hero->state == HERO_STATE_GLIDE ||
	    hero->state == HERO_STATE_LEDGE_TRAVERSE_LEFT || hero->state == HERO_STATE_LEDGE_TRAVERSE_RIGHT)
		stateOk = 1;
	if (hero->state == HERO_STATE_DOUBLE_JUMP && hero->anim.mayaFrm < 24.0f)
		stateOk = 0;
	if (ledgeData != &hero->ledge)
		stateOk = 1;
	if (!stateOk)
		return 0;

	float zForWallCheck;
	register float reachExtend __asm__("$f1");
	float zReachMax;
	float zReachMin;
	s32 numIters;
	float zOfsOnWall;
	float grabMinHeight;
	float idealDistToWall;
	if (hero->isLocal || hero->stateType == HERO_TYPE_JUMP) {
		zForWallCheck = -0.7f;
		reachExtend = 0.3f;
		zReachMax = 1.5f;
		zReachMin = 1.15f;
		numIters = 1;
		zOfsOnWall = -1.43f;
		grabMinHeight = 1.8f;
		idealDistToWall = 0.5f;
	} else {
		zForWallCheck = -0.7f;
		reachExtend = 0.3f;
		zReachMax = 2.25f;
		zReachMin = 1.9f;
		numIters = 4;
		zOfsOnWall = -1.43f;
		grabMinHeight = 1.8f;
		idealDistToWall = 0.5f;
	}
	register float axisPtr __asm__("$4") = ({
		union {
			float f;
			mtx4 *p;
		} u;
		u.p = &hero->mtx;
		u.f;
	});
	register mtx4 *axis __asm__("$4") = ({
		union {
			float f;
			mtx4 *p;
		} u;
		u.f = axisPtr;
		u.p;
	});
	register mtx4 *mat __asm__("$21") = axis;
	s32 attempt;
	register s32 collGood __asm__("$16");
	{
		float reach = hero->coll.radius + reachExtend;
		register s128 forward __asm__("vf4");
		forward = hero->mtx.m_v0.v;
		register float pad __asm__("$f1") = 0.15f;
		attempt = 0;
		collGood = 0;
		s128 offset;
		offset = forward;
		s32 rb;
		FLOAT_BITS_ORDERED(rb, reach);
		register s64 bits __asm__("$2") = rb;
		register float rise __asm__("$f1") = zReachMax + pad;
		s128 scale;
		scale = vecFromBits(bits);
		asm volatile("neg.s %0,%1" : "=f"(reach) : "f"(zReachMin));
		vec4 *input = src;
		VU0_ASM("vmulx.xyz %0,%0,%1x" : "+j"(offset) : "j"(scale));
		FLOAT_BITS_ORDERED(rb, rise);
		s128 p = input->v;
		bits = rb;
		p = vecAdd3(p, offset);
		register s128 up __asm__("vf1");
		up = axis->m_v2.v;
		VU0_ASM("qmtc2.ni %1,%0" : "=j"(offset) : "r"(bits));
		up = vecScale3(up, offset);
		register s32 dz __asm__("$2");
		dz = floatBits(reach);
		offset = vecCopy(p);
		s64 down = dz;
		offset = vecAdd3(offset, up);
		register float step __asm__("$2") = 0.3f;
		vecStore(top.v, offset);
		s128 lower;
		lower = vecFromBits(down);
		offset = vecFromBits(step);
		VU0_OP("lqc2 %0,32(%1)" : "=j"(up) : "r"(axisPtr), "m"(axis->m_v2.v));
		forward = vecScale3(forward, offset);
		up = vecScale3(up, lower);
		extension.v = forward;
		p = vecAdd3(p, up);
		bot.v = p;
	}
	{
		if (numIters != 0)
			do {
				register s128 t __asm__("vf1") = top.v;
				vec4 *targ;
				asm volatile("la %0,%1" : "=r"(targ) : "m"(top.v));
				s128 b;
				b = vecLoad(bot.v);
				register vec4 *barg __asm__("$5") = &bot;
				register s128 e __asm__("vf6");
				VU0_ASM("lqc2 %0,%1" : "=j"(e) : "m"(extension.v));
				register s32 mask __asm__("$6") = 4;
				MobyInstance *m = hero->pMoby;
				t = vecAdd3(t, e);
				b = vecAdd3(b, e);
				top.v = t;
				vecStore(bot.v, b);
				if (CollLine_Fix(targ, barg, mask, m, 0)) {
					s32 hotspot = CollHotspot();
					if (hotspot != 9 && hotspot != 12 && hotspot && Slope(hero, CollOutputPush[1]) < 0.34906584f)
						collGood = 1;
				}
				if (collGood)
					break;
			} while (++attempt < numIters);
		if (!collGood)
			return 0;
	}
	if (CollOutput.pMoby) {
		s32 grabbable = 0;
		float tvBits = ({
			union {
				float f;
				TargetVars *p;
			} u;
			u.p = MB_getTargetVars(CollOutput.pMoby);
			u.f;
		});
		TargetVars *tv = ({
			union {
				float f;
				TargetVars *p;
			} u;
			u.f = tvBits;
			u.p;
		});
		TrackVars *tr = MB_getTrackVars(CollOutput.pMoby);
		if (tv && (tv->flags & 1))
			grabbable = 1;
		else if (tr) {
			s32 flags = tr->flags;
			grabbable = flags & 1;
		}
		if (!grabbable)
			return 0;
	}
	s32 ipBase;
	if (ledgeData)
		ledgeData->pMoby = CollOutput.pMoby;
	{
		register s32 ipHigh __asm__("$2");
		asm("lui %0,%%hi(CollOutput+32)" : "=r"(ipHigh));
		vec4 *origin = src;
		ipBase = ipHigh;
		register vec4 *initial __asm__("$5") = &relGroundPos;
		register vec4 *ipPtr __asm__("$2");
		asm("addiu %0,%1,%%lo(CollOutput+32)" : "=r"(ipPtr) : "r"(ipHigh));
		s128 p = origin->v;
		register s128 ip __asm__("$2") = ipPtr->v;
		vec4 *saved = initial;
		Hero *h;
		asm volatile("daddu %0,%1,$0" : "=r"(h) : "r"(hero));
		register s128 v __asm__("vf1");
		v = ip;
		groundPos.v = ip;
		v = vecSub3Free(v, p);
		contact.v = ip;
		relGroundPos.v = v;
		if (RelativeZComponent(h, *initial) > zReachMax)
			return 0;
		s128 up = mat->m_v2.v;
		float z = ((volatile vec4f *)&groundPos)->z;
		if (ledgeData) {

			register float radius __asm__("$2") = 0.6f;
			register s128 bump __asm__("vf2");
			register s128 p __asm__("vf3") = groundPos.v;
			VU0_ASM("qmtc2.ni %1,%0" : "=j"(bump) : "r"(radius));
			MobyInstance *skip = hero->pMoby;
			up = vecScale3(up, bump);
			float size = 0.45f;
			VU0_ASM("vadd.xyz %0,%0,%1" : "+j"(p) : "j"(up));
			vec4 *pp = &pill;
			s128 raw;
			raw = vecToGpr(p);
			register s64 flags __asm__("$5") = 4;
			pill.v = raw;
			if (CollSphere_Fix(pp, size, flags, skip))
				ledgeData->flags |= 1;
			else
				ledgeData->flags &= ~1;
		}
		register s32 raw __asm__("$3");
		raw = floatBits(z);
		register vec4 *rel __asm__("$5") = saved;
		register s64 bits __asm__("$2") = raw;
		register s128 g __asm__("vf1") = contact.v;
		s128 scale;
		VU0_ASM("qmtc2.ni %1,%0" : "=j"(scale) : "r"(bits));
		register Hero *who __asm__("$4") = hero;
		VU0_ASM("vaddx.z %0,vf0,%1x" : "+j"(g) : "j"(scale));
		((vec4 *)&groundPos)->v = g;
		float relLedgeHeight = RelativeZComponent(who, *rel);
		start.v = groundPos.v;
		float height = relLedgeHeight + hero->ground.dist;
		if (height < grabMinHeight || relLedgeHeight < 0.5f)
			return 0;
	}
	register vec4 *pt20 __asm__("$20");
	vec4 *pt18;
	vec4 *nearPtr;
	{
		register s128 xy __asm__("$3"), zw __asm__("$2"), packet __asm__("$4");
		register s32 zeroY __asm__("$5") = fastZeroOrdered();
		register s32 one __asm__("$4") = 0x3f800000;
		MMI_ASM("pextlw %0,%1,%2" : "=r"(xy) : "r"(zeroY), "r"(one));
		s128 col = hero->mtx.m_v0.v;
		register s32 zero __asm__("$4") = 0;
		register s32 dz __asm__("$5");
		dz = floatBits(zForWallCheck);
		MMI_ASM("pextlw %0,%1,%2" : "=r"(zw) : "r"(zero), "r"(dz));
		s128 next = mat->m_v1.v;
		packet = wordsJoinLow(zw, xy);
		register vec4 *input __asm__("$5") = src;
		register s128 local __asm__("vf3");
		VU0_ASM("qmtc2.ni %1,%0" : "=j"(local) : "r"(packet));
		register vec4 *narg __asm__("$6") = &near;
		accMulX(col, local);
		s128 f = groundPos.v;
		col = mat->m_v2.v;
		accMaddY(next, local);
		next = mat->m_v3.v;
		accMaddZ(col, local);
		next = accMaddWRow(next, local);
		s128 n = input->v;
		f = vecAdd3(f, next);
		((volatile vec4 *)&far)->v = local;
		n = vecSub3(n, f);
		float scaleZero;
		asm volatile("mtc1 $0,%0" : "=f"(scaleZero));
		near.v = n;
		nearPtr = narg;
		scratch[0].v = next;
		far.v = f;
		ScaleRelativeZ(hero, *narg, *narg, scaleZero);
	}
	{
		register s32 wallPosFound __asm__("$18") = 0;
		float heightStep = -zForWallCheck;
		register float stepCount __asm__("$f1") = 5.0f;
		heightStep /= stepCount;
		s128 n;
		s32 base;
		VU0_OP("lqc2 %0,%2\n\tlui %1,%%hi(CollOutputPush+16)" : "=j"(n), "=r"(base) : "m"(near.v));
		s128 f;
		vec4 *normalPtr;
		VU0_OP("lqc2 %0,%2\n\taddiu %1,%3,%%lo(CollOutputPush+16)" : "=j"(f), "=r"(normalPtr) : "m"(far.v),
		       "r"(base));
		n = vecAdd3(n, f);
		s128 delta = mat->m_v2.v;
		f = vecOne();
		near.v = n;
		unitVec.v = f;
		s32 step = 0;
		register vec4 *farPtr __asm__("$20") = &far;
		s128 zero;
		zero = vecZero3();
		register s32 raw __asm__("$3");
		raw = floatBits(heightStep);
		register s64 bits __asm__("$2") = raw;
		VU0_ASM("qmtc2.ni %1,%0" : "=j"(n) : "r"(bits));
		delta = vecScale3(delta, n);

		do {
			preserved[7].v = delta;
			preserved[8].v = zero;
			s32 hit = CollLine_Fix(nearPtr, farPtr, 2, 0, 0);
			delta = preserved[7].v;
			zero = ((vec4 *)preserved)[8].v;
			if (hit) {
				vec4 *wn = &wallNormal;
				s128 normal = normalPtr->v;
				register s128 sq __asm__("vf2");
				sq = vecSquareFree(normal);
				register s128 one __asm__("vf3") = unitVec.v;
				accSum2(sq);
				register vec4 *arg __asm__("$5") = wn;
				VU0_ASM("vmaddz.x %0,%1,%0z" : "+j"(sq) : "j"(one));
				wallNormal.v = normal;
				s64 check;
				check = vecBits(sq);
				scratch[1].v = sq;
				qInvSqrt(sq);
				if (check) {
					qWait();
					normal = wn->v;
					normal = qScale3(normal);
					wn->v = normal;
				} else {
					((vec4 *)scratch)[2].v = zero;
					wallNormal.v = zero;
				}
				ScaleRelativeZ(hero, *arg, *arg, 0.0f);
				wallPosFound = 1;
				break;
			}
			n = vecLoad(near.v);
			++step;
			f = far.v;
			n = vecAdd3(n, delta);
			f = vecAdd3(f, delta);
			near.v = n;
			far.v = f;
		} while (step < 5);
		if (!wallPosFound)
			return 0;
	}
	{
		register s128 dir __asm__("vf2") = hero->mtx.m_v0.v;
		s128 one;
		one = vecOne();
		s128 normal = wallNormal.v;
		dir = vecMul4(dir, normal);
		basis.v = one;
		accSum2(dir);
		float angle = 1.134464f;
		one = accAddZ(one, dir);
		s128 raw;
		float dot;
		// Keep the VU transfer and its low-word read together for the wall test.
		VU0_ASM("qmfc2.ni %0,%2\n\tmtc1 %0,%1" : "=r"(raw), "=f"(dot) : "j"(one));
		((vec4 *)scratch)[0].v = one;
		float limit = FastCos(angle);
		s32 facing = dot < limit;
		if (!(u8)facing)
			return 0;
	}
	s128 high;
	s32 i;
	{
		s128 gravity = hero->ground.gravity.v;
		register s128 rise __asm__("vf4");
		{
			float amt = (-0.05f);
			s32 bits;
			FLOAT_BITS_ORDERED(bits, amt);
			register s128 one __asm__("vf5") = basis.v;
			rise = gravity;
			s128 scale;
			scale = vecFromBits(bits);
			register s128 sq __asm__("vf1");
			VU0_ASM("vmul.xyzw %0,%1,%1" : "=j"(sq) : "j"(rise));
			sq = vecSum3Self(sq, one);
			qRsqrt(scale, sq);
			s64 valid;
			valid = vecBits(sq);
			((vec4 *)scratch)[0].v = sq;
			if (valid) {
				qWait();
				rise = gravity;
				rise = qScale3(rise);
			} else {
				rise = vecZero3();
			}
		}
		s128 normal = wallNormal.v;
		s128 low;
		{
			float amt = (0.03f);
			s32 bits;
			FLOAT_BITS_ORDERED(bits, amt);
			register s128 one __asm__("vf6") = basis.v;
			low = normal;
			s128 scale;
			scale = vecFromBits(bits);
			s128 sq;
			sq = vecSquare(low);
			sq = vecSum3Self(sq, one);
			qRsqrt(scale, sq);
			s64 valid;
			valid = vecBits(sq);
			((vec4 *)scratch)[0].v = sq;
			if (valid) {
				qWait();
				low = normal;
				low = qScale3(low);
			} else {
				low = vecZero3();
			}
		}
		high = low;
		i = 0;
		low = vecAdd3(low, rise);
		s128 b = start.v;
		high = vecAdd3(high, rise);
		register s128 t __asm__("vf2") = start.v;
		t = vecAdd3(t, high);
		b = vecAdd3(b, low);
		s128 tmp;
		tmp = vecToGprFree(t);
		pt20 = &testHigh;
		VU0_ASM("sqc2 %1,%0" : "=m"(lowOffset.v) : "j"(low));
		pt18 = &testLow;
		vecStore(testLow.v, b);
		testHigh.v = tmp;
	}

	do {
		MobyInstance *m = hero->pMoby;
		preserved[9].v = high;
		s32 hit = CollLine_Fix(pt20, pt18, 4, m, 0);
		high = ((vec4 *)preserved)[9].v;
		if (!hit) {
			s128 wall = wallNormal.v;
			if (ledgeData) {

				s128 grav;
				register s128 shift __asm__("vf3");
				{
					float amt = (idealDistToWall);
					s32 bits;
					FLOAT_BITS_ORDERED(bits, amt);
					s128 grab = groundPos.v;

					register s128 scale __asm__("vf2");
					scale = vecFromBits(bits);
					ledgeData->idealGrabPos.v = grab;
					shift = wall;
					register s128 sq __asm__("vf1");
					VU0_ASM("vmul.xyzw %0,%1,%1" : "=j"(sq) : "j"(shift));
					accSum2(sq);
					register s128 one __asm__("vf5") = basis.v;
					sq = accAddZSelf(sq, one);
					qRsqrt(scale, sq);
					s64 valid;
					valid = vecBits(sq);
					((vec4 *)scratch)[0].v = sq;
					if (valid) {
						qWait();
						shift = wall;
						shift = qScale3(shift);
						grav = hero->ground.gravity.v;
					} else {
						shift = vecZero3();
						grav = hero->ground.gravity.v;
					}
				}
				float amt = -zOfsOnWall;
				s128 wallShift;
				wallShift = shift;
				{
					s32 bits;
					FLOAT_BITS_ORDERED(bits, amt);
					register s128 one __asm__("vf6") = basis.v;

					s128 scale;
					scale = vecFromBits(bits);
					shift = grav;
					register s128 sq __asm__("vf1");
					VU0_ASM("vmul.xyzw %0,%1,%1" : "=j"(sq) : "j"(shift));
					sq = vecSum3Self(sq, one);
					qRsqrt(scale, sq);
					s64 valid;
					valid = vecBits(sq);
					((vec4 *)scratch)[0].v = sq;
					if (valid) {
						qWait();
						shift = grav;
						shift = qScale3(shift);
					} else {
						shift = vecZero3();
					}
				}
				ledgeData->idealWallPos.v = shift;
				register s128 offset __asm__("vf2");
				offset = vecCopy(shift);
				offset = vecAdd3(offset, wallShift);
				s128 wp = ledgeData->idealGrabPos.v;
				register s128 raw __asm__("$2") = wallNormal.v;
				VU0_ASM("vadd.xyz %0,%0,%1" : "+j"(wp) : "j"(offset));
				s128 y;
				MMI_ASM("prot3w %0,%1" : "=r"(y) : "r"(raw));
				float ny = vecLowFloatOrdered(y);
				float nx = vecLowFloatOrdered(raw);
				ledgeData->idealWallPos.v = wp;
				ledgeData->wallAngZ = FastArcTan(nx, ny);
				if (hero->isLocal || ((s32 (*)(Hero *))((void **)hero->__vtable)[21])(hero))
					ledgeData->valid = 1;
			}
			return 1;
		}
		++i;
		register vec4 *ipPtr __asm__("$2");
		asm("addiu %0,%1,%%lo(CollOutput+32)" : "=r"(ipPtr) : "r"(ipBase));
		register s128 ip __asm__("$2");
		ip = vecLoadGprFree(ipPtr->v);
		register s128 t __asm__("vf1") = ip;
		s128 b;
		VU0_OP("sq %2,%0\n\tqmtc2.ni %2,%1" : "=m"(groundPos.v), "=j"(b) : "r"(ip));
		s128 low;
		VU0_OP("lqc2 %0,%3\n\tvadd.xyz %1,%1,%4\n\tvadd.xyz %2,%2,%0" : "=&j"(low), "+j"(t),
		       "+j"(b) : "m"(lowOffset.v), "j"(high));
		testHigh.v = t;
		testLow.v = b;
	} while ((float)i < 80.00001f);
	return 0;
}

#undef src
#undef preserved
#undef top
#undef bot
#undef relGroundPos
#undef pill
#undef near
#undef far
#undef wallNormal
#undef testHigh
#undef testLow
#undef extension
#undef groundPos
#undef contact
#undef start
#undef unitVec
#undef lowOffset
#undef basis

typedef struct grindPath {
	/* 0x00 */ vec4 boundSphere;
	/* 0x10 */ Path *pPath;
	/* 0x14 */ s32 wrap;
	/* 0x18 */ s32 inactive;
	/* 0x1c */ s32 pad;
} grindPath_t;
extern grindPath_t *GrindPaths;
extern s32 GrindPathCnt __attribute__((section(".sdata")));
s32 NearestPointOnPath(Path *, vec4 &, vec4 &, s32 &, float &, float, s32, float, float) __asm__("NearestPointOnPath");
s32 CheckGrindAtPos(Hero *, vec4, Path *&, vec4 &, s32 &, float &, s32 &, Path *, Path *,
					s32) __asm__("CheckGrindAtPos");

// SN uses the previous frame's precision to locate stack arguments. Keep PlaySound adjacent.
// Its first register_precision entry is skipped, so specify $16 twice.
#define GRIND_PRECISION \
	__attribute__((register_precision($16, 128), register_precision($16, 128), register_precision($17, 128), \
		register_precision($18, 128), register_precision($19, 128), register_precision($20, 128), \
		register_precision($21, 128), register_precision($22, 128), register_precision($23, 128), \
		register_precision($30, 128)))
GRIND_PRECISION
GAME_SECTION(PlaySound) s32 PlaySound(Hero *hero, s32 sound, s32 flags)
{
	return sound_MobyPlay(sound, flags, hero->pMoby);
}

GRIND_PRECISION
GAME_SECTION(CheckGrindAtPos)
s32 CheckGrindAtPos(Hero *self, vec4 posRaw, Path *&path, vec4 &closest, s32 &node, float &segLen, s32 &wrap,
					Path *skip0, Path *onlyPath, s32 ignore)
{
	vec4 work[2];
	union {
		vec4 vec;
		vec4f f;
	} position;
	((volatile vec4 *)&position)->v = posRaw.v;
	register Path *only __asm__("$22") = ((Path *volatile &)onlyPath);
	register Hero *hero __asm__("$21") = self;

	register Path *skip __asm__("$20") = skip0;
	s32 bestNode;
	float bestLen;
	vec4 top, bot;
	s32 i = 0;
	if (GrindPathCnt <= 0)
		goto fail;
	{
		s128 ones;
		ones = vecOneFree();
		do {
			if (GrindPaths[i].inactive)
				continue;
			if (skip && GrindPaths[i].pPath == skip)
				continue;
			if (only && GrindPaths[i].pPath != only)
				continue;
			if (!GrindPaths[i].pPath->nNodes)
				continue;
			register s128 p __asm__("vf2") = position.vec.v;
			register s128 v __asm__("vf1") = GrindPaths[i].boundSphere.v;
			v = vecSub3(v, p);
			v = vecSquareSelfFree(v);
			p = ones;
			s128 acc;
			acc = accSum2Free(v);
			VU0_ASM("vmaddz.x %0, %1, %0z" : "+j"(v) : "j"(p), "j"(acc));
			qSqrt(v);
			work[0].v = v;
			qWait();
			register grindPath_t *base __asm__("$3") = GrindPaths;
			v = qRead();
			s128 bits;
			float dist;
			VU0_ASM("qmfc2.ni %0,%3\n\tmtc1 %0,%1\n\tsqc2 %3,%2" : "=r"(bits), "=f"(dist), "=m"(work[1].v) : "j"(v));
			grindPath_t *gp = (grindPath_t *)(i * sizeof(grindPath_t) + (u32)base);
			register float addr __asm__("$4") = ({
				union {
					grindPath_t *p;
					float f;
				} u;
				u.p = gp;
				u.f;
			});
			gp = ({
				union {
					grindPath_t *p;
					float f;
				} u;
				u.f = addr;
				u.p;
			});
			register u8 outside __asm__("$5") = 1;
			float bound;
			bound = *(volatile float *)&((vec4f *)&gp->boundSphere)->w;
			if (!(dist > bound))
				outside = 0;
			register s64 cond __asm__("$2") = (u8)outside;
			if (cond)
				continue;
			if (!NearestPointOnPath(gp->pPath, position.vec, closest, bestNode, bestLen, 12.0f, gp->wrap, 10.0f, 0.0f))
				continue;
			float maxXY = 0.9f, maxZ = 1.5f;
			if ((u32)hero->stateType < 2)
				maxXY = 0.3f;
			if (hero->timers.instaGrind) {
				maxXY += 0.5f;
				maxZ = 10.0f;
			}
			s32 valid = 1;
			if (!ignore) {
				s128 btm = closest.v;
				register s32 up __asm__("$2") = 0x3e800000;
				s128 amount;
				VU0_ASM("qmtc2.ni %1, %0" : "=j"(amount) : "r"(up));

				register float val __asm__("$3") = 1.0f;
				s64 down = ({
					union {
						float f;
						s32 i;
					} c;
					c.f = val;
					c.i;
				});
				register vec4 *pt __asm__("$4") = &top;
				register vec4 *pb __asm__("$5") = &bot;
				s128 hi;
				hi = vecCopy(btm);
				register s32 mask __asm__("$6") = 2;
				VU0_ASM("vaddx.z %0, %0, %3x\n\tsqc2 %4,%1\n\tsqc2 %4,%2" : "+j"(hi), "=m"(top.v),
						"=m"(bot.v) : "j"(amount), "j"(btm));
				register MobyInstance *skipM __asm__("$7") = 0;
				amount = vecFromBits(down);
				register s32 flag __asm__("$8") = 0;
				btm = vecSubZ(btm, amount);
				top.v = hi;
				bot.v = btm;
				if (!CollLine_Fix(pt, pb, mask, skipM, flag))
					valid = 0;
			}
			p = closest.v;
			v = position.vec.v;
			VU0_OP("vsub.xyz %0, %0, %1" : "+j"(v) : "j"(p));
			v = vecSquare(v);
			v = vecSum2(v);
			qSqrt(v);
			work[0].v = v;
			qWait();
			v = qRead();
			float hz = ((volatile vec4f *)&position)->z;
			s128 raw;
			raw = v;
			float xy = vecLowFloatOrdered(raw);
			float cz = ((volatile vec4f *)&closest)->z;
			work[1].v = v;
			float z = fastAbs(hz - cz);
			if (xy < maxXY && z < maxZ && valid) {
				register float *segLenPtr __asm__("$30") = &segLen;
				path = GrindPaths[i].pPath;
				node = bestNode;
				*segLenPtr = bestLen;
				wrap = GrindPaths[i].wrap;
				return 1;
			}
		} while (++i < GrindPathCnt);
	}
fail:
	return 0;
}

#undef GRIND_PRECISION

GAME_SECTION(HandGadgetID) s32 HandGadgetID(Hero *hero)
{
	if (hero->gadgets[0].state == 2) return hero->gadgets[0].id;
	return -1;
}

GAME_SECTION(IsSwimming) s32 IsSwimming(Hero *hero)
{
	if (hero->stateType == 17 || hero->stateType == 18 || hero->state == 106 || hero->state == 129 || hero->state == 117 || hero->state == 116) return 1;
	return 0;
}

GAME_SECTION(RotZRingVal) float RotZRingVal(Hero *hero, s32 frame)
{
	if (frame > 31) frame = 31;
	if (frame > hero->rotZringValidSize) frame = hero->rotZringValidSize;
	return hero->rotZRing[(hero->rotZringIndex - frame + 31) % 32];
}

float ComputeTargetScore(Hero *, MobyInstance *, float, float, float, float, s32 &) __asm__("ComputeTargetScore");

GAME_SECTION(ComputeTargetScore) float ComputeTargetScore(Hero *hero, MobyInstance *m, float aimingAngZ, float rangeArg, float angleLimit, float elevationLimit, s32 &outOfRange)
{
	float range = rangeArg;
	register float maxAngDiffThresh __asm__("$f24") = angleLimit;
	register float maxElvDiffThresh __asm__("$f25") = elevationLimit;
	s128 work[2];
	outOfRange = 0;
	s128 pos = hero->pos.v;
	if (hero->state == HERO_STATE_JUMP_ATTACK) {
		s32 h = *(s32 *)&hero->ground.height;
		register s128 v __asm__("vf1");
		v = vecFromBits(pos);
		s128 w;
		w = vecFromBits(h);
		v = vecSetZ(v, w);
		pos = v;
	}

	// Compare the full three-dimensional distance against the range.
	float dist;
	{
		s128 target = m->pos.v;
		s128 one;
		one = vecOne();
		register s128 v __asm__("vf1") = pos;
		v = vecSub3Free(v, target);
		v = vecSquare(v);
		one = vecSum3(one, v);
		qSqrt(one);
		work[0] = one;
		qWait();
		v = qRead();
		s128 bits;
		bits = v;
		dist = vecLowFloatOrdered(bits);
		work[1] = v;
	}
	if (dist > range)
		outOfRange = 1;

	float total;
	float angle;
	float elev;
	{
		register s128 t __asm__("$2") = m->pos.v;
		float x = vecLowFloatOrdered(pos);
		register s128 r __asm__("$3");
		r = wordsYzx(t);
		register float ty __asm__("$f1") = vecLowFloatOrdered(r);
		float tx = vecLowFloatOrdered(t);
		MMI_ASM("prot3w %0, %1" : "=r"(r) : "r"(pos));
		float y = vecLowFloat(r);
		tx = tx - x;
		y = ty - y;
		register float yawDiff __asm__("$f0") = FastDiffRots(FastArcTan(tx, y), aimingAngZ);

		s128 t2 = m->pos.v;
		total = yawDiff;
		register s128 v __asm__("vf1") = pos;
		angle = total;
		v = vecSub3Free(v, t2);
		v = vecSquare(v);
		v = vecSum2(v);
		qSqrt(v);
		work[0] = v;
		qWait();
		float dz = ((vec4f *)&m->pos)->z;
		s128 bits;
		bits = wordsZFirstFree(pos);
		float hz = vecLowFloatOrdered(bits);
		dz = dz - hz;
		v = qRead();
		bits = v;
		float xy = vecLowFloatOrdered(bits);
		work[1] = v;
		elev = FastDiffRots(FastArcTan(xy, dz), 0.0f);
	}

	// For camera aiming, combine the horizontal and vertical angle errors.
	if (hero->state == HERO_STATE_LOOK || hero->state == HERO_STATE_TARGETING || hero->lookAndThrowWrench) {
		s128 t = m->pos.v;
		register s128 cam __asm__("$3") = hero->camPos.v;
		register s128 ry __asm__("$4");
		MMI_ASM("prot3w %0, %1" : "=r"(ry) : "r"(t));
		float ty = vecLowFloatOrdered(ry);
		register s128 cy __asm__("$5");
		MMI_ASM("prot3w %0, %1" : "=r"(cy) : "r"(cam));
		float y = vecLowFloatOrdered(cy);
		float tx = vecLowFloatOrdered(t);
		float x = vecLowFloatOrdered(cam);
		angle = FastDiffRots(FastArcTan(tx - x, ty - y), hero->camRot.z);

		s128 tgt = m->pos.v;
		register s128 v __asm__("vf1") = hero->camPos.v;
		v = vecSub3Free(v, tgt);
		v = vecSquare(v);
		v = vecSum2(v);
		qSqrt(v);
		work[0] = v;
		qWait();
		float tz = ((vec4f *)&m->pos)->z;
		float dz = ((vec4f *)&hero->camPos)->z;
		dz = tz - dz;
		v = qRead();
		s128 bits;
		bits = v;
		float xy = vecLowFloatOrdered(bits);
		work[1] = v;
		elev = FastDiffRots(FastArcTan(xy, dz), -hero->camRot.y);
		total = angle + elev;
		angle = angle >? elev;
	}

	if (maxAngDiffThresh > 0.0f && angle > maxAngDiffThresh)
		outOfRange = 1;
	if (maxElvDiffThresh > 0.0f && elev > maxElvDiffThresh)
		outOfRange = 1;

	register float penalty __asm__("$f0") = total * dist;
	register float score __asm__("$f20") = dist + penalty;
	if (MB_isCrate(m) || (m && m->pClass && m->pClass->type == 22)) {
		float extra = range * 0.8f;
		score += extra;
	}
	return score;
}

float ComputeTargetScoreSpherical(Hero *, MobyInstance *, vec4 &, float, float, float, s32 &, mtx4 &) __asm__("ComputeTargetScoreSpherical");

GAME_SECTION(ComputeTargetScoreSpherical) float ComputeTargetScoreSpherical(Hero *hero, MobyInstance *m, vec4 &aim, float rangeArg, float angleLimit, float elevationLimit, s32 &outOfRange, mtx4 &inv)
{
	float range = rangeArg;
	float maxAngDiffThresh = angleLimit;
	float maxElvDiffThresh = elevationLimit;
	s128 work[2];
	outOfRange = 0;
	s128 pos = hero->pos.v;
	if (hero->state == HERO_STATE_JUMP_ATTACK && hero->ground.height > 0.0f)
		pos = hero->ground.point.v;

	// Compare the full three-dimensional distance against the range.
	float dist;
	{
		s128 target = m->pos.v;
		s128 one;
		one = vecOne();
		register s128 v __asm__("vf1");
		v = pos;
		v = vecSub3Free(v, target);
		v = vecSquare(v);
		one = vecSum3(one, v);
		qSqrt(one);
		work[0] = one;
		qWait();
		v = qRead();
		s128 bits;
		bits = v;
		dist = vecLowFloatOrdered(bits);
		work[1] = v;
	}
	if (dist > range)
		outOfRange = 1;

	float total;
	float angle;
	float elev;
	{
		// Transform the target offset and aim vector into the hero frame.
		s128 vec = m->pos.v;
		mtx4 *mat = &hero->invMtx;
		vec = vecSub3Free(vec, pos);
		register s128 row __asm__("vf5") = hero->invMtx.m_v0.v;
		register s128 out __asm__("vf2");
		VU0_ASM("lqc2 %0, 0x10(%1)" : "=j"(out) : "r"(mat), "m"(mat->m_v1.v));
		accMulX(row, vec);
		register s128 last __asm__("vf1");
		last = *(volatile s128 *)&mat->m_v2.v;
		accMaddY(out, vec);
		accMaddZ(last, vec);
		out = *(volatile s128 *)&mat->m_v3.v;
		out = accMaddWRow(out, vec);
		pos = aim.v;
		work[0] = out;
		accMulX(row, pos);
		s128 local = out;
		register s128 ry __asm__("$3");
		MMI_ASM("prot3w %0, %1" : "=r"(ry) : "r"(local));
		float ty = vecLowFloatOrdered(ry);
		float tx = vecLowFloatOrdered(local);
		vec = *(volatile s128 *)&mat->m_v1.v;
		last = *(volatile s128 *)&mat->m_v2.v;
		accMaddY(vec, pos);
		out = *(volatile s128 *)&mat->m_v3.v;
		accMaddZ(last, pos);
		last = accMaddW(out, pos);
		s128 localAim = last;
		work[0] = localAim;
		float yaw = FastArcTan(tx, ty);

		s128 ay;
		float y;
		MMI_OP("prot3w %0, %2\n\tmtc1 %0, %1" : "=r"(ay), "=f"(y) : "r"(localAim));
		float x = vecLowFloat(localAim);
		float diff = FastDiffRots(yaw, FastArcTan(x, y));

		s128 t;
		t = vecFromBits(local);
		total = diff;
		s128 v;
		v = vecSquareNewFree(t);
		angle = total;
		v = vecSum2(v);
		qSqrt(v);
		work[0] = v;
		qWait();
		v = qRead();
		s128 zbits;
		zbits = wordsZFirstFree(local);
		float dz = vecLowFloatOrdered(zbits);
		s128 bits;
		bits = vecToGprFree(v);
		float xy = vecLowFloatOrdered(bits);
		work[1] = v;
		elev = FastArcTan(xy, dz);
	}

	// For camera aiming, combine the horizontal and vertical angle errors.
	if (hero->state == HERO_STATE_LOOK || hero->state == HERO_STATE_TARGETING || hero->lookAndThrowWrench) {
		register s128 origin __asm__("vf2") = hero->camPos.v;
		s128 vec = m->pos.v;
		vec = vecSub3Free(vec, origin);
		register s128 row __asm__("vf1") = inv.m_v0.v;
		accMulX(row, vec);
		origin = inv.m_v1.v;
		register s128 third __asm__("vf3") = inv.m_v2.v;
		VU0_ASM("vmadday.xyzw ACC, %0, %1y" : : "j"(origin), "j"(vec));
		VU0_ASM("vmaddaz.xyzw ACC, %0, %1z" : : "j"(third), "j"(vec));
		row = inv.m_v3.v;
		row = accMaddWRow(row, vec);
		work[0] = row;
		register s128 cam __asm__("$16") = row;
		s128 ry;
		ry = wordsYzxFree(cam);
		float ty = vecLowFloatOrdered(ry);
		float tx = vecLowFloatOrdered(cam);
		float diff = FastArcTan(tx, ty);

		register s128 t __asm__("vf3");
		VU0_OP("qmtc2.ni %1, %0" : "=j"(t) : "r"(cam));
		angle = diff;
		register s128 v __asm__("vf1");
		v = vecSquareFree(t);
		v = vecSum2(v);
		qSqrt(v);
		work[0] = v;
		qWait();
		v = qRead();
		s128 zbits;
		zbits = wordsZFirstFree(cam);
		float dz = vecLowFloatOrdered(zbits);
		s128 bits;
		bits = vecToGprFree(v);
		float xy = vecLowFloatOrdered(bits);
		work[1] = v;
		elev = FastArcTan(xy, dz);
		total = angle + elev;
		angle = angle >? elev;
	}

	if (maxAngDiffThresh > 0.0f && angle > maxAngDiffThresh)
		outOfRange = 1;
	if (maxElvDiffThresh > 0.0f && elev > maxElvDiffThresh)
		outOfRange = 1;

	float penalty = total * dist;
	float score = dist + penalty;
	if (MB_isCrate(m)) {
		float extra = range * 0.8f;
		score += extra;
	}
	return score;
}

extern MobyInstance *MobyTargetableList[];
MobyInstance *GetAutoTargetMoby(Hero *, float, float, vec4 &, float, float, s32, s32) __asm__("GetAutoTargetMoby");

GAME_SECTION(GetAutoTargetMoby) MobyInstance *GetAutoTargetMoby(Hero *hero, float range, float aimingAngZ, vec4 &aimingVec, float maxAngDiffThresh, float maxElvDiffThresh, s32 mobyType, s32 reqLineOfSight)
{
	typedef struct autoTargetFrame {
		/* 0x00 */ mtx4 inv;
		/* 0x40 */ volatile s128 lengths[2];
		/* 0x60 */ s32 outOfRange;
		/* 0x70 */ vec4 dir;
		/* 0x80 */ vec4 near;
		/* 0x90 */ vec4 far;
		/* 0xa0 */ volatile vec4 ones;
		/* 0xb0 */ vec4 zero;
	} autoTargetFrame_t;

	autoTargetFrame_t w;
	MobyInstance *best = 0;
	float minScore = 100000000.0f;

	// Transpose the camera rotation for spherical targeting.
	if (hero->gravityType) {
		register s128 a __asm__("$4") = hero->camUMtx.m_v0.v;
		register mtx3 *cam __asm__("$8") = &hero->camUMtx;
		s128 d;
		VU0_ASM("qmfc2.ni %0, vf0" : "=r"(d));
		w.inv.m_v0.v = a;
		s128 b;
		MMI_ASM("lq %0, 0x10(%1)" : "=r"(b) : "r"(cam), "m"(cam->m_v1.v));
		s128 hi;
		hi = wordsMergeHighFree(b, a);
		w.inv.m_v1.v = b;
		MMI_ASM("pextlw %0, %1, %0" : "+r"(a) : "r"(b));
		register s128 c __asm__("$3");
		MMI_ASM("lq %0, 0x20(%1)" : "=r"(c) : "r"(cam), "m"(cam->m_v2.v));
		s128 hi2;
		hi2 = wordsMergeHighFree(d, c);
		b = wordsMergeLowFree(d, c);
		s128 col1;
		register s128 col3 __asm__("$9");
		col1 = wordsJoinHigh(b, a);
		col3 = wordsJoinHighFree(hi2, hi);
		w.inv.m_v2.v = c;
		a = wordsJoinLow(b, a);
		w.inv.m_v3.v = d;
		MMI_ASM("pcpyld %0, %1, %0" : "+r"(hi) : "r"(hi2));
		w.inv.m_v0.v = a;
		w.inv.m_v1.v = col1;
		w.inv.m_v2.v = hi;
		w.inv.m_v3.v = col3;
	}

	register MobyInstance **base __asm__("$16") = MobyTargetableList;
	register MobyInstance *m __asm__("$16") = *base;
	if (m) {
		MobyInstance **it = MobyTargetableList;
		register s128 init __asm__("vf1");
		init = vecOneFree();
		w.ones.v = init;
		init = vecZero3();
		w.zero.v = init;

		do {
			register s32 anyType __asm__("$2") = -1;
			if (mobyType != anyType && m->pClass->type != mobyType)
				continue;
			register s32 type __asm__("$2") = 5;
			if (mobyType == type) {
				TargetVars *vars = MB_getTargetVars(m);
				if (!vars)
					continue;
				register float zero __asm__("$f0") = 0.0f;
				if (vars->hitPoints == zero)
					continue;
			}
			if (!(m->modeBits & 0x1000))
				continue;
			float score;
			if (hero->gravityType)
				score = ComputeTargetScoreSpherical(hero, m, aimingVec, range, maxAngDiffThresh, maxElvDiffThresh, w.outOfRange, w.inv);
			else
				score = ComputeTargetScore(hero, m, aimingAngZ, range, maxAngDiffThresh, maxElvDiffThresh, w.outOfRange);
			if (!w.outOfRange && score < minScore) {
				if (reqLineOfSight) {
					// Normalize the target up vector before testing the sight line.
					vec4 *direction = &w.dir;
					w.near.v = hero->cg.v;
					s128 delta = m->rMtx.m_v2.v;
					s128 sq;
					VU0_ASM("vmul.xyzw %0, %1, %1\n\tvadday.x ACC, %0, %0y" : "=j"(sq) : "j"(delta));
					w.dir.v = delta;
					delta = w.ones.v;
					sq = accAddZSelf(sq, delta);
					s32 bits;
					bits = vecBitsFree(sq);
					w.lengths[0] = sq;
					qInvSqrt(sq);
					if (bits) {
						qWait();
						delta = direction->v;
						delta = qScale3(delta);
						direction->v = delta;
					} else {
						s128 fallback = w.zero.v;
						w.dir.v = fallback;
						w.lengths[1] = fallback;
					}
					sq = w.dir.v;
					w.far.v = sq;
					delta = m->pos.v;
					sq = vecAdd3Free(sq, delta);
					w.far.v = sq;
					if (CollLine_Fix(&w.near, &w.far, 2, 0, 0))
						continue;
				}
				minScore = score;
				best = m;
			}
		} while ((m = *++it));
	}
	return best;
}

GAME_SECTION(SendConvertToJuggernaut) void SendConvertToJuggernaut(Hero *hero)
{
	u8 player_index = hero->mpIndex;
	if (!g_nwInfo.onlyLocalPlayers) NetSendApplicationMessage((u8)g_nwInfo.m_RussiaHouseTransportFlagHack | 0x40, g_nwInfo.MyConnectionIndex, -1, g_NetMessageId[11], 1, (const void *)&player_index);
	GB_ConvertToJuggernautMsgCB(0, 0, 0, &player_index);
}

GAME_SECTION(UnconvertJuggernaut) void UnconvertJuggernaut(Hero *hero)
{
	if (hero->mpTeam == 1) {
		for (s32 i = 1; i < 20; ++i) {
			for (s32 j = 10; j--; )
				if (!DeactivateBasicMod(hero->pGadgetBox, i, (modBasicType_e)2, false)) break;
			DeactivateBasicMods(hero->pGadgetBox, i, false);
		}
		for (s32 i = 2; i < 20; ++i)
			if ((u8)HasGadget(hero->pGadgetBox, i)) SetGadgetLevel(hero->pGadgetBox, i, 0);
	}
	g_NW_GameSettings->playerTeams[hero->mpIndex] = 0;
	hero->mpTeam = 0;
	hero->pMoby->triggers |= 0x10;
	hero->pMoby->triggers &= 0xf7;
	hero->target.team = hero->mpTeam;
	if (hero->pNetPlayer && hero->pNetPlayer->pNetPlayerData)
		hero->pNetPlayer->pNetPlayerData->playerTeam = hero->mpTeam;
	hero->maxHP = 50.0f;
	if (hero->isLocal) nwVoiceEnableGlobalChat(1);
	hero->pMoby->alpha = 0x80;
	hero->pMoby->modeBits &= 0xdfff;
	hero->pMoby->modeBits2 &= 0xfff7;
}

extern Hero *g_Hero[];
extern LocalHero g_LocalHero[];
extern s32 *gNumLocalHeroes;
extern char buffer_3335[70];
extern char D_220C30[];
extern char D_220C38[];
void GUI_PrintPrompt(s32, char *) __asm__("GUI_PrintPrompt");
char *msg_string(s32) __asm__("msg_string");
extern "C" char *strstr(const char *, const char *);
extern "C" int sprintf(char *, const char *, ...);
void StripMods(GadgetBox *, bool) __asm__("StripMods");
void MPUpgradeGadget(GadgetBox *, s32, MobyInstance *) __asm__("MPUpgradeGadget");
void ConvertToJuggernaut(Hero *) __asm__("ConvertToJuggernaut");

GAME_SECTION(ConvertToJuggernaut) void ConvertToJuggernaut(Hero *hero)
{
	s32 thisIdx = -1;
	Hero *pLoopHero;
	// The retail loop preloads the next pointer in the branch delay slot.
	// The final read reaches ObjectList at 0x003367e0 and is discarded.
	for (s32 i = 0; pLoopHero = g_Hero[i], i < 10; ++i) {
		if (pLoopHero) {
			if (hero == pLoopHero) thisIdx = i;
			UnconvertJuggernaut(pLoopHero);
		}
	}
	if (strstr(msg_string(0x3399), D_220C30))
		sprintf(buffer_3335, msg_string(0x3399), g_NW_GameSettings->playerNames[hero->mpIndex]);
	else
		sprintf(buffer_3335, D_220C38, g_NW_GameSettings->playerNames[hero->mpIndex], msg_string(0x3399));
	LocalHero *pLocalHero;
	for (s32 i = 0; pLocalHero = &g_LocalHero[i], i < *gNumLocalHeroes; ++i)
		GUI_PrintPrompt(((s32 (**)(Hero *))pLocalHero->__vtable)[19](pLocalHero), buffer_3335);
	register MobyInstance *sound __asm__("$6") = *(MobyInstance *volatile *)&s_pJuggieSoundMoby;
	if (sound) {
		((volatile MobyInstance *)sound)->pos.v = hero->pMoby->pos.v;
		sound_MobyPlay(0, 0, s_pJuggieSoundMoby);
	}
	hero->maxHP = 200.0f;
	hero->hitPoints = 100.0f;
	StripMods(hero->pGadgetBox, true);
	for (s32 i = 2; i < 20; ++i) {
		if ((u8)HasGadget(hero->pGadgetBox, i)) {
			SetGadgetLevel(hero->pGadgetBox, i, 0);
			MobyInstance *pMoby = 0;
			if (hero->gadgets[0].id == i) pMoby = hero->gadgets[0].pMoby;
			MPUpgradeGadget(hero->pGadgetBox, i, pMoby);
		}
	}
	hero->mpTeam = 1;
	(*(tNW_GameSettings *volatile *)&g_NW_GameSettings)->playerTeams[thisIdx] = 1;
	register MobyInstance *m __asm__("$4");
	s32 flags;
	if (!hero->mpTeam) {
		register MobyInstance *ally __asm__("$3") = hero->pMoby;
		ally->triggers |= 0x10;
		m = hero->pMoby;
		flags = m->triggers & 0xf7;
	} else {
		if (hero->mpTeam == 1) hero->pMoby->triggers |= 8;
		else hero->pMoby->triggers &= 0xf7;
		m = hero->pMoby;
		flags = m->triggers & 0xef;
	}
	m->triggers = flags;
	hero->target.team = hero->mpTeam;
	if (hero->pNetPlayer && hero->pNetPlayer->pNetPlayerData)
		hero->pNetPlayer->pNetPlayerData->playerTeam = hero->mpTeam;
	if (hero->isLocal) nwVoiceEnableGlobalChat(0);
	hero->damageMultipler = 1.0f;
	hero->timers.armorLevelTimer = 0;
	hero->armorLevel = 0;
	hero->timers.damageMuliplierTimer = 0;
	hero->pMoby->alpha = 0x80;
	if (g_NW_GameOptions->gameFlags[0x34] && hero->pMoby->alpha > 0x80)
		hero->pMoby->modeBits2 |= 8;
	hero->timers.juggernautFadeTimer = 180;
}

extern s32 PlayerShoulderJoints[2] __asm__("D_220CF0");
MobyAnimLayer *MobyAttachAnimLayer(MobyInstance *, MobySeq *, s32, float, s32, s32, s32) __asm__("MobyAttachAnimLayer");
void PlayFiringAnim(Hero *, s32) __asm__("PlayFiringAnim");

GAME_SECTION(PlayFiringAnim) void PlayFiringAnim(Hero *hero, s32 id)
{
	if (id == -1) id = hero->gadgets[0].id;
	if (id == -1 || id == 0) return;
	hero->firingGadget = id;
	GadgetDef def = GadgetBox::GetGadgetDef(id, 0);
	s32 full = def.fullFireAnim;
	s32 arm = (hero->stateType == HERO_TYPE_CROUCH || hero->lookAndCrouch) ? def.armFireAnimCrouch : def.armFireAnimDefault;
	s32 cycle = def.cycleFire;
	if (hero->state != HERO_STATE_WALK || hero->gadgets[0].id == 2) hero->firing = 1;
	hero->cycleFiring = cycle;
	s32 frame = 0;
	s32 interp = -1;
	if (!def.handGadgetType) {
		interp = 11;
		frame = 7;
	} else if (full == 60 || id == 3) interp = 2;
	else if (id == 2) interp = 8;
	s32 fade = interp;
	if (fade < 0) fade = 11;
	ClearIdleTweakVals(hero);
	hero->headIdle.timer = MB_randRangeInt(90, 120);
	if ((hero->stateType == HERO_TYPE_IDLE || hero->stateType == HERO_TYPE_ATTACK) && !hero->raisedGunArm && !hero->lookAndCrouch &&
		hero->gadgets[0].id != 2 && hero->gadgets[0].id != 13 && hero->gadgets[0].id != 6) {
		hero->firingAnim = full;
		TransAnim(hero, full, frame, interp, 0);
		hero->animLayers.detachingFiring = 1;
		return;
	}
	if (hero->stateType == HERO_TYPE_GRIND && hero->gadgets[0].id == 2) return;
	if (arm == -1) {
		for (s32 i = 0; i < 2; ++i) {
			if (hero->animLayers.pFiringBlenders[i]) {
				MobyDetachAnimLayer(hero->pMoby, hero->animLayers.pFiringBlenders[i], 0);
				hero->animLayers.pFiringBlenders[i] = 0;
			}
			hero->animLayers.detachingFiring = 0;
		}
	} else {
		for (s32 i = 0; i < 2; ++i) {
			if (i == 1 && hero->handGadgetType != 2) break;
			if (hero->gadgets[0].id == 13 || hero->gadgets[0].id == 16) arm = 87;
			if (!hero->animLayers.pFiringBlenders[i] && hero->gadgets[0].id != 16)
				hero->animLayers.pFiringBlenders[i] = MobyAttachAnimLayer(hero->pMoby, hero->pMoby->pClass->seqs[arm], arm, 0.0f, fade, PlayerShoulderJoints[i], 255);
		}
	}
}

GAME_SECTION(EndFiringAnim) void EndFiringAnim(Hero *hero)
{
	hero->animLayers.detachingFiring = 0;
	if (!hero->firing) {
		hero->firing = 0;
		hero->cycleFiring = 0;
		for (s32 i = 0; i < 2; ++i) {
			if (hero->animLayers.pFiringBlenders[i]) {
				MobyDetachAnimLayer(hero->pMoby, hero->animLayers.pFiringBlenders[i], 0);
				hero->animLayers.pFiringBlenders[i] = 0;
			}
		}
		if (!hero->state && hero->pMoby->animSeqId == hero->firingAnim) {
			if (hero->gadgets[0].id == 3) {
				TransAnim(hero, 62, 0, -2.0f, 0);
				MB_transAnim(hero->gadgets[0].pMoby, 4, 0.0f, -2);
			} else TransAnim(hero, CoreIdle(hero, 0), 0, -2.0f, 0);
		}
	} else {
		hero->firing = 0;
		hero->cycleFiring = 0;
		if (hero->animLayers.pFiringBlenders[0]) {
			for (s32 i = 0; i < 2; ++i) {
				if (hero->animLayers.pFiringBlenders[i]) {
					MobyDetachAnimLayer(hero->pMoby, hero->animLayers.pFiringBlenders[i], 10);
					hero->animLayers.pFiringBlenders[i] = 0;
				}
			}
			hero->animLayers.detachingFiring = 0;
		}
		if (!hero->state && hero->pMoby->animSeqId == hero->firingAnim) {
			if (hero->gadgets[0].id == 3) TransAnim(hero, 62, 0, -2.0f, 0);
			else TransAnim(hero, CoreIdle(hero, 0), 0, -2.0f, 0);
		}
		hero->firing = 0;
		hero->cycleFiring = 0;
	}
}

void DeleteMotionBlur(MotionBlur &) __asm__("DeleteMotionBlur");

GAME_SECTION(KillGadget) void KillGadget(Hero *hero, s32 gadgetType, s32 nextLegalSpawnFrame)
{
	s32 gadgetID = hero->gadgets[gadgetType].id;
	hero->gadgets[gadgetType].gsSpawnFrame = nextLegalSpawnFrame;
	if (hero->gadgets[gadgetType].state != 3) {
		hero->gadgets[gadgetType].state = 3;
		MobyInstance *pMoby = hero->gadgets[gadgetType].pMoby;
		if (pMoby && pMoby->state != 0xfe && pMoby->state != 0xfd && pMoby->pUpdate)
			((void (*)(MobyInstance *))pMoby->pUpdate)(pMoby);
	}
	if (hero->gadgets[gadgetType].id == 13) EndFiringAnim(hero);
	hero->gadgets[gadgetType].state = 0;
	hero->gadgets[gadgetType].id = 0;
	if (hero->gadgets[gadgetType].pMoby) {
		if (MobyIsWrench(hero, hero->gadgets[gadgetType].pMoby)) {
			hero->gadgets[gadgetType].detached = 0;
			DeleteMotionBlur(hero->wrenchMotionBlur);
		}
		MobyInstance *pMoby = hero->gadgets[gadgetType].pMoby;
		if (pMoby->oClass == 0x2106) {
			MobyInstance *child = *(MobyInstance **)((u8 *)pMoby->pVar + 0x33c);
			if (child) DeleteMoby(child);
		}
		DeleteMoby(hero->gadgets[gadgetType].pMoby);
		hero->gadgets[gadgetType].pMoby = 0;
	}
	if (hero->gadgets[gadgetType].pMoby2 && gadgetType != 3) {
		DeleteMoby(hero->gadgets[gadgetType].pMoby2);
		hero->gadgets[gadgetType].pMoby2 = 0;
	}
	// Retail retains the old ID check even though both paths test the same slot.
	if ((gadgetType || gadgetID != -1) && gadgetID) {
		if (gadgetType != 1) return;
	} else if (gadgetType != 1) return;
	{
		vec4 scale[1];
		s128 one;
		one = vecOne();
		hero->tweaker[4].manip.scale.v = one;
		scale[0].v = one;
		hero->tweaker[5].manip.scale.v = one;
	}
}

#include "../loaders.h"
extern LevelChunkDef LevelChunk;
extern s32 Level, mf_activeMissionIndex, g_gameType;
extern MobyInstance *MobyInstanceChain;
extern u8 D_220BAC;
s32 PadRingBitsOn(s32,s32,s32 *,PAD *) __asm__("PadRingBitsOn");
bool HudAmmo_IsQuickSelectInUse(s32) __asm__("HudAmmo_IsQuickSelectInUse");
void GUI_UnequipGadget(s32) __asm__("GUI_UnequipGadget");
void GUI_SwapMainGadget(s32,s32) __asm__("GUI_SwapMainGadget");
void GUI_SetGadgetLock(s32,bool) __asm__("GUI_SetGadgetLock");
void GUI_UpdateAvailableGadgets() __asm__("GUI_UpdateAvailableGadgets");
u64 HasGadget(GadgetBox *,s32) __asm__("HasGadget");
Hero *GB_GetSingleHero() __asm__("GB_GetSingleHero");
MobyInstance *GetAutoTargetMoby(Hero *,float,float,vec4 &,float,float,s32,s32) __asm__("GetAutoTargetMoby");
s32 FastDecTimer(u8 &) __asm__("FastDecTimer___dupe4");
void sound_KillByMoby(MobyInstance *,s32) __asm__("sound_KillByMoby");
s32 IsLoaded(s32) __asm__("IsLoaded");
void Load(s32,s32) __asm__("Load___dupe2");
s32 MB_randRangeInt(s32,s32) __asm__("MB_randRangeInt");
void MB_transAnim(MobyInstance *,s32,float,s32) __asm__("MB_transAnim");
#define SLOT(h) ((s32 (**)(Hero *))(h)->__vtable)[19](h)
#define IDLE(h) ((s32 (**)(Hero *,s32,s32,bool,bool))(h)->__vtable)[15](h,0,1,false,true)
void HandleGadgetSwitching(Hero *,s32) __asm__("FUN_00516c30");
static inline Gadget *gadgetForSwitch(Hero *hero, s32 index)
{
	register s32 stride __asm__("$2") = sizeof(Gadget);
	return (Gadget *)((u8 *)&hero->gadgets + index * stride);
}

register s32 switchZero __asm__("$0");
/* Not byte-exact yet: 18 instruction words differ from retail. */
GAME_SECTION(FUN_00516c30) void HandleGadgetSwitching(Hero *self, s32 type)
{
	s32 level = Level;
	Hero *hero = self;
	register s32 gadgetType __asm__("$19") = type;
	typedef struct switchTemps {
		/* 0x00 */ vec4 scratch[2];
		/* 0x20 */ s32 hitFrame;
		/* 0x30 */ vec4 aiming;
	} switchTemps_t;
	switchTemps_t vars;
	s32 oldAssGadget;
	s32 doWrench;
	s32 *hudSlots;
	oldAssGadget = hero->assGadgets[gadgetType];
	if ((level == 1 || level == 21) && mf_activeMissionIndex < 8 && !LevelChunk.active_id && !gadgetType &&
	    hero->gadgets[0].id == 1)
		return;
	if (!gadgetType && hero->wrenchOnly && hero->gadgets[0].id != 1) {
		hero->forceWrenchSwitch = 1;
		hero->forceSwingSwitch = 0;
	}
	if (hero->isLocal && !gadgetType && hero->gadgets[0].id == 1 && !hero->preemptedGadgets[0] &&
	    HudAmmo_GetMainGadget(SLOT(hero)))
		hero->assGadgets[0] = HudAmmo_GetMainGadget(SLOT(hero));
	if (hero->gadgetsOff && !gadgetType && (!hero->forceWrenchSwitch || hero->gadgets[0].id == 1)) {
		hero->forceWrenchSwitch = 0;
		return;
	}

	doWrench = 1;
	register Hero *hudOwner __asm__("$16") = hero;
	hudSlots = hudOwner->hudGadgets;
	s32 changeGadget = 0;
	register Hero *restoreOwner __asm__("$16") = hero;
	s32 *restore = restoreOwner->restoreGadgetFlags;
	s32 mode = g_gameType;
	if (mode == 1 && HasGadget(hero->pGadgetBox, 13)) {
		if (D_220BAC) {
			if (PadRingBitsOn(0x80, 3, 0, hero->pPad) && gadgetType == switchZero && hero->gadgets[0].id != 13) {
				s32 validHackerRayTarget = 0;
				for (MobyInstance *m = MobyInstanceChain; m; m = m->pChain) {
					if (m->oClass != 0x2075)
						continue;
					register u8 *pVar __asm__("$5") = (u8 *)m->pVar;
					register s32 team __asm__("$2") = pVar[0x2e4];
					if (team != 10 && ((s32(**)(Hero *, s32))hero->__vtable)[7](hero, team))
						continue;
					Hero *player = hero ? hero : GB_GetSingleHero();
					s128 origin = player->pos.v;
					register s128 delta __asm__("vf1") = m->pos.v;
					delta = vecSub3(delta, origin);
					delta = vecSquareSelf(delta);
					delta = vecSum2(delta);
					qSqrt(delta);
					vecStore(vars.scratch[0].v, delta);
					qWait();
					delta = qRead();
					s128 raw = delta;
					float distance = vecLowFloatOrdered(raw);
					vars.scratch[1].v = delta;
					if (distance <= 8.f) {
						validHackerRayTarget = 1;
					}
				}
				if (validHackerRayTarget) {
					hero->desiredGadgets[gadgetType] = 13;
					if (hero->isLocal)
						GUI_SetMainGadget(SLOT(hero), 13, false);
					changeGadget = 1;
					if (hero->state == HERO_STATE_FLAIL_ATTACK)
						IDLE(hero);
					doWrench = 0;
				}
			}
		} else {
			s32 hackerButton = !bootSettings.FirstPersonModeOn[hero->mpIndex] ? 2 : 0x20;
			if (hero->tauntOverrideTimer && hero->timers.noHackerSwitch < 10)
				hero->timers.noHackerSwitch = 10;
			if (hero->hitPoints > 0.f) {
				if (PadRingBitsOn(hackerButton, 10, &vars.hitFrame, hero->pPad) ||
				    (PadRingBitsOn(0x10, 10, &vars.hitFrame, hero->pPad) && hero->gadgets[0].id == 13)) {
					if (!gadgetType && hero->state != HERO_STATE_JUMP_ATTACK && !hero->timers.noHackerSwitch &&
					    ((volatile s32 &)hero->gadgets[0].id != 5 ||
					     (hero->state != HERO_STATE_LOOK && hero->state != HERO_STATE_TARGETING)) &&
					    (!hero->isLocal || !HudAmmo_IsQuickSelectInUse(SLOT(hero)))) {
						s32 id = hero->gadgets[0].id;
						if (id == 13) {
							if (hero->isLocal)
								GUI_UnequipGadget(SLOT(hero));
							changeGadget = 1;
							hero->timers.noHackerSwitch += 10;
						} else {
							if (id && id != 13)
								hero->preemptedGadgets[0] = id;
							hero->desiredGadgets[gadgetType] = 13;
							if (hero->isLocal)
								GUI_SetMainGadget(SLOT(hero), 13, false);
							changeGadget = 1;
							if (hero->state == HERO_STATE_FLAIL_ATTACK)
								IDLE(hero);
							hero->timers.noHackerSwitch += 10;
						}
					}
				}
			}
			if (hero->gadgets[0].id == 13) {
				hudSlots = hero->hudGadgets;
				restore = hero->restoreGadgetFlags;
				if (((u8 *)hero->gadgets[0].pMoby->pVar)[0x12]) {
					vars.aiming = hero->camUMtx.m_v0;
					hero->lockOn.pMoby = GetAutoTargetMoby(hero, 8.f, hero->camRot.z, vars.aiming, 90.f, 90.f, 17, 1);
					hero->lockOn.strafing = 1;
				}
			} else {
				hero->lockOn.pMoby = 0;
				hero->lockOn.strafing = 0;
				restore = hero->restoreGadgetFlags;
				hudSlots = hero->hudGadgets;
			}
		}
	}
	if (doWrench && (PadRingBitsOn(0x80, 3, 0, hero->pPad) || hero->forceWrenchSwitch) && !gadgetType &&
	    hero->gadgets[0].id != 1 && !hero->forceSwingSwitch && !hero->noWrenchEquip) {
		s32 id = hero->gadgets[0].id;
		if (hero->forceWrenchSwitch && id && id != 13)
			hero->preemptedGadgets[0] = id;
		hero->desiredGadgets[gadgetType] = 1;
		changeGadget = 1;
		if (hero->isLocal && g_gameType != 1)
			GUI_UnequipGadget(SLOT(hero));
		GUI_UpdateAvailableGadgets();
	}
	if (g_gameType != 1) {
		if (gadgetType == switchZero && hero->stateType == HERO_TYPE_GRIND) {
			GUI_SetGadgetLock(SLOT(hero), true);
			if (hero->gadgets[0].id != 2) {
				hero->desiredGadgets[0] = 2;
				hero->preemptedGadgets[0] = hero->gadgets[0].id;
				changeGadget = 1;
				GUI_SetMainGadget(SLOT(hero), 2, false);
			}
			hero->grindRailWeaponLock = 1;
		}
		if (gadgetType == switchZero && hero->stateType != HERO_TYPE_GRIND && hero->gadgets[0].id == 2 &&
		    !hero->pVehicle && hero->preemptedGadgets[0] && !hero->forceSwingSwitch) {
			hero->desiredGadgets[0] = hero->preemptedGadgets[0];
			changeGadget = 1;
			hero->preemptedGadgets[0] = switchZero;
		}
	}
	if (gadgetType == switchZero && !hero->forceSwingSwitch && hero->gadgets[0].id == 14 && hero->preemptedGadgets[0] &&
	    !hero->desiredGadgets[0]) {
		changeGadget = 1;
		hero->desiredGadgets[0] = hero->preemptedGadgets[0];
		if (hero->desiredGadgets[0] == 14)
			hero->desiredGadgets[0] = 1;
	}
	hero->noWrenchEquip = 0;
	if (gadgetType == switchZero) {
		if (!hero->forceSwingSwitch && hero->gadgets[0].id == 14 && hero->preemptedGadgets[0] &&
		    !hero->desiredGadgets[0]) {
			changeGadget = 1;
			hero->desiredGadgets[0] = hero->preemptedGadgets[0];
			if (hero->desiredGadgets[0] == 14)
				hero->desiredGadgets[0] = 1;
		}
	}
	if (gadgetType == switchZero) {
		if (hero->forceSwingSwitch && hero->gadgets[0].id != 14 && hero->desiredGadgets[0] != 14 &&
		    hero->stateType != HERO_TYPE_DEATH) {
			s32 id = hero->gadgets[0].id;
			if (id && id != 13)
				hero->preemptedGadgets[0] = id;
			changeGadget = 1;
			hero->desiredGadgets[0] = 14;
		}
		if (!hero->forceSwingSwitch && !hero->grindRailWeaponLock && hero->gadgets[0].id != 13 &&
		    (((hero->pPad->bitsOn & 0x20) && hero->desiredGadgets[0] != 13) || (hero->pPad->bitsOn & 8)) &&
		    !hero->wrenchOnly && (hero->state != HERO_STATE_COMBO_ATTACK || hero->timers.state > 7) &&
		    hero->state != HERO_STATE_JUMP_ATTACK && hero->gadgets[0].id != hero->assGadgets[gadgetType] &&
		    hero->assGadgets[gadgetType] && !hero->tauntOverrideTimer) {
			changeGadget = 1;
			hero->desiredGadgets[gadgetType] = hero->assGadgets[gadgetType];
			GUI_UpdateAvailableGadgets();
		}
	}
	s32 *restoreSlot = restore + gadgetType;
	if (*restoreSlot) {
		*restoreSlot = 0;
		s32 previous = hero->preemptedGadgets[gadgetType];
		if (previous) {
			register s32 stride __asm__("$2") = sizeof(Gadget);
			s32 offset = gadgetType * stride;
			s32 active = ((Gadget *)((u8 *)&hero->gadgets + offset))->id;
			if (previous != active && (previous == 20 || previous == 1 || HasGadget(hero->pGadgetBox, previous))) {
				// HasGadget may have changed the preempted slot.
				s32 id = hero->preemptedGadgets[gadgetType];
				s32 original = id;
				if (id == 20)
					id = 0;
				if (original != 1)
					hero->assGadgets[gadgetType] = id;
				hero->desiredGadgets[gadgetType] = id;
				hero->preemptedGadgets[gadgetType] = 0;
				if (hero->isLocal)
					GUI_SetMainGadget(SLOT(hero), id, false);
				if (!gadgetType)
					GadgetBox::GetGadgetDef(hero->desiredGadgets[0], switchZero).padButton = 0x20;
				changeGadget = 1;
			}
		}
	}
	bool hudRequestedTheSwitch = false;
	s32 slotOffset = gadgetType * sizeof(s32);
	register s32 *hudBase __asm__("$4") = hudSlots;
	s32 *slot = hudBase + gadgetType;
	register s32 request __asm__("$4") = *slot;
	if (request && !hero->tauntOverrideTimer) {
		s32 *current = hero->desiredGadgets;
		register s32 *desired __asm__("$6") = current;
		current += gadgetType;
		if (request != *current) {
			bool requested = true;
			s32 id = *(s32 *)((u8 *)hudSlots + slotOffset);
			s32 none = 20;
			s32 mode = g_gameType;
			if (id == none) {
				*(hero->desiredGadgets + gadgetType) = 0;
				hero->assGadgets[gadgetType] = 0;
			} else {
				register s32 restrictedMode __asm__("$5") = 1;
				if (mode != restrictedMode || hero->state != HERO_STATE_THROW_ATTACK) {
					desired[gadgetType] = id;
					if (id != 1)
						hero->assGadgets[gadgetType] = id;
					if (!gadgetType)
						GadgetBox::GetGadgetDef(desired[0], switchZero).padButton = 0x20;
				}
			}
			changeGadget = requested;
			hudRequestedTheSwitch = true;
		} else {
			(volatile s32 &)*slot = 0;
		}
	}
	if (!gadgetType && hero->flagMoby &&
	    (changeGadget || (hero->hudGadgets[0] && hero->hudGadgets[0] != hero->desiredGadgets[0])) &&
	    hero->desiredGadgets[0] != 14 && hero->desiredGadgets[0] != 1) {
		hero->desiredGadgets[0] = switchZero;
		changeGadget = switchZero;
		hero->loadingGadget = switchZero;
		hero->hudGadgets[0] = switchZero;
	}
	if (hero->gadgets[gadgetType].unEquipStatus == 2)
		changeGadget = 0;
	if (hero->gadgets[gadgetType].unEquipStatus == 1 && !hero->gadgets[gadgetType].unEquipTimer)
		hero->gadgets[gadgetType].unEquipTimer = hero->gadgets[gadgetType].unEquipDelay;
	register Gadget *gadget __asm__("$4") = &hero->gadgets[gadgetType];
	if (!FastDecTimer(gadget->unEquipTimer)) {
		// Retail reads forceSwingSwitch here, then overwrites the result at +0xadc.
		(void)(volatile u8 &)hero->forceSwingSwitch;
		register s32 id __asm__("$2") = hero->desiredGadgets[gadgetType];
		id ^= 13;
		if (id)
			changeGadget = 0;
	}
	if (!gadgetType) {
		if (changeGadget) {
			MobyInstance *m = hero->gadgets[0].pMoby;
			if (m && (u8)m->state != 0xfe && (u8)m->state != 0xfd)
				sound_KillByMoby(m, 1);
			changeGadget = 0;
			hero->loadingGadget = hero->desiredGadgets[gadgetType];
		}
		if (hero->loadingGadget) {
			s32 oClass = (s16)GadgetBox::GetGadgetDef(hero->loadingGadget, 0).mobyClass;
			if (!IsLoaded(oClass))
				Load(oClass, hero->mpIndex);
			else {
				changeGadget = 1;
				hero->desiredGadgets[gadgetType] = hero->loadingGadget;
				hero->loadingGadget = 0;
			}
		}
	}
	if (changeGadget) {
		s32 equipTime = 3;
		gadgetForSwitch(hero, gadgetType)->equippedTime = equipTime;
		ClearIdleTweakVals(hero);
		hero->headIdle.timer = MB_randRangeInt(50, 90);
		if (hero->firing)
			EndFiringAnim(hero);
		if (!gadgetType) {
			if (hero->isLocal) {
				if (hero->desiredGadgets[0] == 13 && HudAmmo_GetMainGadget(SLOT(hero)) != 13) {
					hero->hackerRemovedGadget = HudAmmo_GetMainGadget(SLOT(hero));
					GUI_SwapMainGadget(SLOT(hero), hero->desiredGadgets[0]);
				} else if (gadgetForSwitch(hero, gadgetType)->id == 13 && HudAmmo_GetMainGadget(SLOT(hero)) == 13)
					GUI_SwapMainGadget(SLOT(hero), hero->hackerRemovedGadget);
			}
			MobyInstance *m;
			if (hero->gadgets[gadgetType].id == 6 && (m = hero->gadgets[gadgetType].pMoby) && m->oClass == 0x2094) {
				MobyInstance **child = (MobyInstance **)m->pVar;
				if (child && *child) {
					DeleteMoby(*child);
					*child = 0;
				}
			}
			switch (hero->desiredGadgets[gadgetType]) {
			case 5:
				hero->fps.fVars.range = 207.f;
				break;
			case 4:
				hero->fps.fVars.range = 120.f;
				break;
			case 2:
				hero->fps.fVars.range = 35.f;
				break;
			case 3:
				hero->fps.fVars.range = 30.f;
				break;
			case 1:
			case 14:
				hero->fps.fVars.range = 0.f;
				break;
			default:
				hero->fps.fVars.range = 20.f;
				break;
			}
			hero->fps.fVars.flags &= 0xffdf;
		}
		s32 *entry = hudSlots + gadgetType;
		register s32 stride __asm__("$2") = sizeof(Gadget);
		s32 offset = gadgetType * stride;
		((Gadget *)((u8 *)&hero->gadgets + offset))->detached = 0;
		*entry = 0;
		hero->forceWrenchSwitch = 0;
		hero->forceSwingSwitch = 0;
		if (hero->gadgets[gadgetType].pMoby && hero->gadgets[gadgetType].pMoby->pClass->seq_cnt > 2)
			MB_transAnim(hero->gadgets[gadgetType].pMoby, 2, 0.f, 2);
		MobyInstance *second = gadgetForSwitch(hero, gadgetType)->pMoby2;
		if (second && gadgetType != 3 && second->pClass->seq_cnt > 2)
			MB_transAnim(second, 2, 0.f, 2);
		gadgetForSwitch(hero, gadgetType)->state = 3;
	} else if (hudRequestedTheSwitch)
		hero->desiredGadgets[gadgetType] = 0;
	if (g_gameType != 1 && !gadgetType) {
		s32 assignedGadget = hero->assGadgets[0];
		if (oldAssGadget != assignedGadget && assignedGadget) {
			HeroSave.lastEquippedGadget[hero->mpIndex] = hero->assGadgets[0];
		}
	}
}
#undef SLOT
#undef IDLE

GAME_SECTION(ZeroMovement) void ZeroMovement(Hero *hero)
{
	register s128 zero __asm__("$0");
	hero->thrust.ideal = 0;
	hero->thrust.actual = 0;
	hero->move.external.v = zero;
	hero->move.behavior.v = zero;
	hero->move.actual.v = zero;
	hero->move.actualFromBehavior.v = zero;
	hero->move.actualFromBehaviorGrav.v = zero;
	hero->move.taper.v = zero;
	((vec4 *)&hero->rotSpeed)->v = zero;
	hero->turn.speed = 0;
	hero->move.forwardSpeed = 0;
	hero->move.speed = 0;
}

GAME_SECTION(ScaleGetHitMomentum) void ScaleGetHitMomentum(Hero *hero, vec4 &momentum, float xySpeed, float zSpeed, s32 newMomentum)
{
	if (newMomentum) {
		MulScalarRelativeXY(hero, momentum, momentum, xySpeed);
		MulScalarRelativeZ(hero, momentum, momentum, zSpeed);
	} else {
		ScaleRelativeXY(hero, momentum, momentum, xySpeed);
		ScaleRelativeZ(hero, momentum, momentum, zSpeed);
	}
}

extern COLL_DAM_OUT CollDamage[64];
Hero *GB_GetHeroDamager(MobyInstance *) __asm__("GB_GetHeroDamager");
Guber *GetObject(MobyInstance *) __asm__("GetObject___dupe3");
s32 WhoHitMe(Hero *, MobyInstance *, bool) __asm__("WhoHitMe");

GAME_SECTION(WhoHitMe) s32 WhoHitMe(Hero *hero, MobyInstance *pWhoReallyHitMe, bool flattenMe)
{
	register s32 flatten __asm__("$21") = flattenMe;
	bool didPrettyInPink = false;
	Hero *pHero = pWhoReallyHitMe ? GB_GetHeroDamager(pWhoReallyHitMe) : 0;
	if (pHero) {
		if (((bool (**)(Hero *, s32))pHero->__vtable)[7](pHero, hero->mpTeam)) {
			if (flatten) hero->lastDamagedMeOwnerUID = pHero->UID;
			return 0;
		}
		switch (pWhoReallyHitMe->oClass) {
		case 0x20ab: hero->lastDamagedMeGadgetId = *(s32 *)((u8 *)pWhoReallyHitMe->pVar + 0x98); break;
		case 0x1095: hero->lastDamagedMeGadgetId = 2; break;
		case 0x1087: hero->lastDamagedMeGadgetId = 3; break;
		case 0x1096:
		case 0x1097: hero->lastDamagedMeGadgetId = 5; break;
		case 0x108c: hero->lastDamagedMeGadgetId = 4; break;
		case 0x23fa: hero->lastDamagedMeGadgetId = 1; break;
		case 0x1099: hero->lastDamagedMeGadgetId = 6; break;
		case 0x10a9: hero->lastDamagedMeGadgetId = 8; break;
		case 0x2106: hero->lastDamagedMeGadgetId = 15; break;
		case 0x108f: hero->lastDamagedMeGadgetId = 7; break;
		default: if (!(CollDamage[hero->pMoby->collDamage].damageFlags & 0x200)) hero->lastDamagedMeGadgetId = -1;
		}
		hero->lastDamagedMeOwnerUID = pHero->UID;
	} else {
		if (pWhoReallyHitMe && pWhoReallyHitMe->pParent && pWhoReallyHitMe->pParent != pWhoReallyHitMe) {
			s32 explosiveId = 7;
			// Follow the parent chain until a special owner is found.
		again:
			{
				s32 c = pWhoReallyHitMe->oClass;
				if (c == 0x10a9) goto hit8;
				if (c < 0x10aa) {
					if (c == 0x108f) goto prettyInPink;
					if (c < 0x1090) {
						if (c == 0x1089) goto hit4;
						if (c < 0x108a) {
							if (c == 0x1087) goto hit3;
						}
						else if (c == 0x108a) hero->lastDamagedMeGadgetId = explosiveId;
					} else {
						if (c == 0x1096) goto hit5;
						if (c < 0x1097) {
							if (c == 0x1094) goto hit2;
						}
						else if (c == 0x1098) goto hit6;
					}
				} else {
					if (c >= 0x2594) goto next;
					if (c >= 0x2580) goto next;
					if (c == 0x23fa) goto hit1;
				}
				goto next;
			hit2: hero->lastDamagedMeGadgetId = 2; goto next;
			hit3: hero->lastDamagedMeGadgetId = 3; goto next;
			hit5: hero->lastDamagedMeGadgetId = 5; goto next;
			hit4: hero->lastDamagedMeGadgetId = 4; goto next;
			hit1: hero->lastDamagedMeGadgetId = 1; goto next;
			hit6: hero->lastDamagedMeGadgetId = 6; goto next;
			hit8: hero->lastDamagedMeGadgetId = 8; goto next;
			prettyInPink:
				{
					hero->lastDamagedMeGadgetId = explosiveId;
					u8 *pExploPvar = (u8 *)pWhoReallyHitMe->pVar;
					if (pExploPvar && *(Guber **)(pExploPvar + 0x3c)) {
						didPrettyInPink = true;
						Guber *pObjWhoReallyHitMe = *(Guber **)(pExploPvar + 0x3c);
						if (((bool (**)(Guber *, s32))pObjWhoReallyHitMe->__vtable)[7](pObjWhoReallyHitMe, hero->mpTeam)) {
							goto ally;
						}
						hero->lastDamagedMeOwnerUID = (*(Guber **)(pExploPvar + 0x3c))->UID;
					}
				}
			next:
				if (didPrettyInPink) goto finish;
				pWhoReallyHitMe = pWhoReallyHitMe->pParent;
			}
			if (pWhoReallyHitMe && pWhoReallyHitMe->pParent && pWhoReallyHitMe->pParent != pWhoReallyHitMe) goto again;
		}
	finish:
		if (!didPrettyInPink) {
			Guber *pObjWhoReallyHitMe;
			pObjWhoReallyHitMe = GetObject(pWhoReallyHitMe);
			if (pObjWhoReallyHitMe) {
				if (((bool (**)(Guber *, s32))pObjWhoReallyHitMe->__vtable)[7](pObjWhoReallyHitMe, hero->mpTeam)) {
					if (flatten) hero->lastDamagedMeOwnerUID = pObjWhoReallyHitMe->UID;
					return 0;
				ally:
					hero->lastDamagedMeGadgetId = -1;
					return 0;
				}
				hero->lastDamagedMeOwnerUID = pObjWhoReallyHitMe->UID;
			}
		}
	}
	return 1;
}

GAME_SECTION(ResetWhoHitMe) void ResetWhoHitMe(Hero *hero)
{
	hero->pWhoHitMe = 0;
	hero->lastDamagedMeOwnerUID = kInvalidUID;
	hero->lastDamagedMeGadgetId = -1;
}

extern s32 worldUpdateTime;
extern u8 FXSpawn[1];
extern u8 *PartClassTexs[128];
void MB_randSphere(vec4 &, float, float) __asm__("MB_randSphere");
part *SpawnPart_097(vec4 &, vec4 &, s32, s32, s32, s32, s32, float, float, float, s32) __asm__("SpawnPart_097");
void ShadowVolume_Electric(void *, MobyInstance *, s128, s32, s32, s32, s32, float) __asm__("ShadowVolume_Electric");
void ShadowVolume_Ice(void *, MobyInstance *, s128, s32, float) __asm__("ShadowVolume_Ice");
void MB_EndColorFlash(MobyInstance *, FlashVars *) __asm__("MB_EndColorFlash");
void MB_StartColorFlash(MobyInstance *, s32, s32, FlashVars *) __asm__("MB_StartColorFlash");
modPostFXDef_t &GetModPostFXDefDirectly(s32) __asm__("GetModPostFXDefDirectly");
void CollDamageMobyDirect(MobyInstance *, moby *, s32, s128, s128, float) __asm__("CollDamageMobyDirect___dupe2");
s128 MB_GetRandomShadowSurfacePoint(MobyInstance *, s32) __asm__("MB_GetRandomShadowSurfacePoint");
void UpdateReactionEffects(Hero *) __asm__("UpdateReactionEffects");

GAME_SECTION(UpdateReactionEffects) void UpdateReactionEffects(Hero *hero)
{
	modPostFXDef_t def;
	typedef struct acidParticles {
		/* 0x00 */ vec4 velocity;
		/* 0x10 */ vec4 position;
		/* 0x20 */ vec4 radius;
	} acidParticles_t;
	acidParticles_t particles;
	if (!FastDecTimer(hero->timers.elecTimer)) ShadowVolume_Electric(FXSpawn, hero->pMoby, 0, 0xffff, 0xff204080, 2, 3, 1.0f);
	if (hero->timers.freezeTimer > 0.0f) {
		if (!FastDecTimer(hero->timers.freezeTimer)) {
			hero->movementSpeedModifier = 0.65f;
			def = GetModPostFXDefDirectly(3);
			MB_StartColorFlash(hero->pMoby, 5, 0x80804000, 0);
			ShadowVolume_Ice(FXSpawn, hero->pMoby, hero->move.actual.v, 0xffff, 1.0f);
		} else {
			hero->movementSpeedModifier = 1.0f;
			MB_EndColorFlash(hero->pMoby, 0);
		}
	}
	if (!FastDecTimer(hero->timers.acidTimer)) {
		float damage = 0.0f;
		def = GetModPostFXDefDirectly(7);
		TargetVars *target = MB_getTargetVars(hero->pMoby);
		if (target) {
			float hp = target->maxHitPoints;
			float time = def.sFXtimer;
			float factor = def.fDamage;
			damage = (hp * factor) / (time / 30.0f - 1.0f);
		}
		if (((s32)hero->pMoby + worldUpdateTime) % 20 == 0) {
			s32 scaleBits = 0x41200000;
			vecStoreGprFree(particles.radius.v, scaleBits);
			MB_StartColorFlash(hero->pMoby, 1, 0x80308010, 0);
			CollDamageMobyDirect(hero->pMoby, hero->pAcidDamager, 0xa01, hero->pMoby->pos.v, 0, damage);
			hero->useAcidDamagerGadgetId = 1;
			MobyInstance *m = hero->pMoby;
			particles.position.v = MB_GetRandomShadowSurfacePoint(m, -1);
			register vec4 *vel __asm__("$22") = &particles.velocity;
			vec4 *pos = &particles.position;
			{
				vec4 *v = vel;
				for (s32 i = 47; i >= 0; --i) {
					MB_randSphere(*v, 0.05f, 0.075f);
					s128 offset;
					offset = vecLoad(particles.velocity.v);
					register s32 low __asm__("$4") = 10;
					s128 scale;
					scale = vecLoad(particles.radius.v);
					register s32 high __asm__("$5") = 30;
					s128 origin = m->pos.v;
					offset = vecScale3(offset, scale);
					offset = vecAdd3Free(offset, origin);
					particles.position.v = offset;
					s32 frames = MB_randRangeInt(low, high);
					s32 rotation = MB_randRangeInt(-1, -3);
					u8 *p = (u8 *)SpawnPart_097(*pos, *v, frames, 0x5a182, rotation, 0x70, 0, 105000.0f, 210000.0f, 0.0016666667f, 0);
					if (p) {
						p[3] = MB_rand(2) ? 0x48 : 0x44;
						p[2] = *PartClassTexs[23];
					}
				}
			}
			{
				register vec4 *v __asm__("$18") = vel;
				for (register s32 i __asm__("$19") = 47; i >= 0; --i) {
					MB_randSphere(*v, 0.015f, 0.06f);
					s128 offset;
					offset = vecLoad(particles.velocity.v);
					register s32 low __asm__("$4") = 10;
					s128 scale;
					scale = vecLoad(particles.radius.v);
					register s32 high __asm__("$5") = 30;
					s128 origin = m->pos.v;
					offset = vecScale3(offset, scale);
					offset = vecAdd3Free(offset, origin);
					particles.position.v = offset;
					s32 frames = MB_randRangeInt(low, high);
					s32 rotation = MB_randRangeInt(-1, -3);
					u8 *p = (u8 *)SpawnPart_097(*pos, *v, frames, 0x5a182, rotation, 0x40, 0, 81900.0f, 58800.0f, 0.0016666667f, 0);
					if (p) {
						p[3] = MB_rand(2) ? 0x48 : 0x44;
						p[2] = *PartClassTexs[105];
					}
				}
			}
		}
	}
	bool flatten;
	if (hero->pMoby->collDamage != 255) {
		s32 index = hero->pMoby->collDamage;
		register COLL_DAM_OUT *data __asm__("$3") = CollDamage;
		register s32 flags __asm__("$4") = data[index].damageFlags;
		register s32 shifted __asm__("$16") = flags >> 3;
		flatten = shifted & 1;
	} else flatten = false;
	if (D_220BB8) {
		if (hero->pMoby->collDamage == 255) return;
		if (!WhoHitMe(hero, CollDamage[hero->pMoby->collDamage].pDamager, flatten) && !flatten) return;
	}
	if (hero->pMoby->collDamage != 255 && (hero->state == 1 || hero->state == 29 || hero->fps.active == 2) && !flatten && !hero->timers.postHitInvinc) {
		s32 flash = 1;
		if (!g_gameType && g_gameRules == 1) {
			MobyInstance *m = CollDamage[hero->pMoby->collDamage].pDamager;
			// Ascend at most eight parents to identify the original damager.
			MobyInstance *next = m->pParent;
			if (next) {
				m = next->pParent;
				if (m) {
					MobyInstance *next = m->pParent;
					if (next) {
						m = next->pParent;
						if (m) {
							MobyInstance *next = m->pParent;
							if (next) {
								m = next->pParent;
								if (m) {
									MobyInstance *next = m->pParent;
									if (next) {
										m = next->pParent;
										if (!m) m = next;
									}
								} else m = next;
							}
						} else m = next;
					}
				} else m = next;
			}
			if (m && m->oClass == 0x23f7) flash = 0;
		}
		if (flash && !hero->timers.screenFlashRed) hero->timers.screenFlashRed = 18;
	}
}


void SendGetHitMessage(Hero *, vec4 &, bool) __asm__("SendGetHitMessage");
GAME_SECTION(SendGetHitMessage) void SendGetHitMessage(Hero *hero, vec4 &getHitMomentum, bool flatten)
{
	tNW_GetHitMessage msg;
	tNW_Player *net = hero->pNetPlayer;
	msg.hitPlayerIndex = hero->mpIndex;
	msg.sequenceNum = net->lastActiveSeqNum;
	msg.frame = net->activePadFrame;
	if (flatten) msg.frame |= 0x40;

	s128 v;
	v = vecLoadGpr(getHitMomentum.v);
	s128 tmp;
	float z;
	MMI_OP("pextuw %0, $0, %2\n\tmtc1 %0, %1" : "=r"(tmp), "=f"(z) : "r"(v));
	tNW_Info *info = &g_nwInfo;
	tNW_Info *nw = info;
	register s32 local __asm__("$3") = nw->onlyLocalPlayers;
	register float x __asm__("$f0") = vecLowFloatOrdered(v);
	MMI_ASM("prot3w %0, %1" : "=r"(tmp) : "r"(v));
	float y = vecLowFloat(tmp);
	msg.momentum.x = x;
	msg.momentum.y = y;
	msg.momentum.z = z;
	if (!local)
		NetSendApplicationMessage((u8)nw->m_RussiaHouseTransportFlagHack, nw->MyConnectionIndex, -1, g_NetMessageId[10], sizeof(msg), &msg);
}

extern s32 mf_deathsInMission, TotalDeaths;
extern s32 DeathsPerLevel[20] __asm__("D_171F70");
extern u32 kGidObjectTypeMask, kGidObjectTypeShift;
extern MobyInstance *MobyInstanceChain;



typedef struct heroGame {
	/* 0x00 */ Guber base;
	/* 0x18 */ s32 m_ResetWorld;
} heroGame_t;

extern heroGame_t TheGame;
extern heroPlayerStats_t ST_PlayerStatistics[2];
void Help_ClearUsedSinceDeath() __asm__("Help_ClearUsedSinceDeath");
void FadeToBlack(s32, u32) __asm__("FadeToBlack");
s32 IsGameInChallengeMode() __asm__("IsGameInChallengeMode");
void GUI_SetBoltMultiplier(s32, s32) __asm__("GUI_SetBoltMultiplier");
Hero *GB_GetSingleHero() __asm__("GB_GetSingleHero");
void GB_GameControllerKillReceieved(tNW_KillDeathMessage *) __asm__("GB_GameControllerKillReceieved");
void GB_GameControllerHandleReceivedKillMessages() __asm__("GB_GameControllerHandleReceivedKillMessages");
void SpawnBackpack(Hero *) __asm__("SpawnBackpack");
s32 MB_NumValidRespawnNodes(s32) __asm__("MB_NumValidRespawnNodes");
void MB_SelectRespawnNode(s32, MobyInstance *, void *) __asm__("MB_SelectRespawnNode");
bool MB_ValidateRespawnNode(s32, MobyInstance *, void *) __asm__("MB_ValidateRespawnNode");
void GUI_RadarSelect(s32, s32, void (*)(s32, MobyInstance *, void *), bool (*)(s32, MobyInstance *, void *), s32, void *) __asm__("GUI_RadarSelect");
void Death(Hero *, bool) __asm__("Death");
s32 iTagWrenchKill[2] __asm__("D_220C48") GAME_GP_DATA = {0};
s32 iTagWrenchKillFlg[2] __asm__("D_220C50") GAME_GP_DATA = {0};
s32 iTagDefensiveKill[2] __asm__("D_220C58") GAME_GP_DATA = {0};
s32 iTagDefensiveKillFlg[2] __asm__("D_220C60") GAME_GP_DATA = {0};
s32 iTagSniperKill[2] __asm__("D_220C68") GAME_GP_DATA = {0};
s32 iTagSniperKillFlg[2] __asm__("D_220C70") GAME_GP_DATA = {0};
s32 iTagNodeKill[1] __asm__("D_220C78") GAME_GP_DATA = {0};
s32 iTagNodeKillFlg[1] __asm__("D_220C80") GAME_GP_DATA = {0};
extern s32 iTagRoadKill[5] __asm__("D_3DD9B8");
extern s32 iTagRoadKillFlg[5] __asm__("D_3DD9D0");
s32 iTagMultiKill[3] __asm__("D_220C88") GAME_GP_DATA = {0};
s32 iTagMultiKillFlg[3] __asm__("D_220C98") GAME_GP_DATA = {0};

GAME_SECTION(Death) void Death(Hero *hero, bool suicide)
{
	if (hero->timers.noDeathTimer) return;
	if (!g_gameType && !g_gameRules) {
		((volatile s32 &)mf_deathsInMission) ++;
		++TotalDeaths;
		++DeathsPerLevel[(Level - 1) % 20];
		Help_ClearUsedSinceDeath();
		FadeToBlack(16, 0);
		if (IsGameInChallengeMode()) {
			HeroSave.boltMultLevel = 0;
			HeroSave.boltMultSubLevel = 0;
			GUI_SetBoltMultiplier(((s32 (**)(Hero *))hero->__vtable)[19](hero), HeroSave.boltMultLevel + 1);
		}
		TheGame.m_ResetWorld = 1;
		return;
	}

	if (!hero->isLocal) {
		s32 receivedState = ((RemoteHero *)hero)->receivedState;
		if (receivedState != HERO_STATE_ICEWATER_FREEZE && receivedState != HERO_STATE_DEATH && receivedState != HERO_STATE_DEATHSAND_SINK &&
			receivedState != HERO_STATE_DEATH_FALL && receivedState != HERO_STATE_DEATH_NO_FALL && receivedState != HERO_STATE_GET_FLATTENED &&
			receivedState != HERO_STATE_WAIT_FOR_RESURRECT && hero && hero->state != HERO_STATE_DROPPED) {
			(void)((volatile Hero *)hero)->pNetPlayer;
		}
	}
	if (hero->state == HERO_STATE_WAIT_FOR_RESURRECT) return;
	hero->hitPoints = 0.0f;
	Help_ClearUsedSinceDeath();
	IsGameInChallengeMode();
	if (suicide) hero->lastDeathWasSuicide = 1;
	else hero->lastDeathWasSuicide = 0;
	bool called = false;
	if (hero->previousType == HERO_TYPE_DEATH) called = hero->deathWasCalled != 0;
	hero->deathWasCalled = 1;

	if (hero->isLocal && !called) {
		tNW_KillDeathMessage msg;
		msg.deathData = 0;
		Guber *killer = GetObject(hero->lastDamagedMeOwnerUID);
		if (killer && ((killer->UID & kGidObjectTypeMask) >> kGidObjectTypeShift) == 0 &&
			(!((bool (**)(Guber *, s32))killer->__vtable)[7](killer, hero->mpTeam) || (u8)g_NW_GameOptions->gameFlags[0x32] > 0))
			msg.killingPlayerIndex = ((Hero *)killer)->mpIndex;
		else msg.killingPlayerIndex = -1;
		msg.deadPlayerIndex = hero->mpIndex;
		msg.deathState = hero->state;
		msg.killingWeapon = hero->lastDamagedMeGadgetId;
		msg.killerUID = hero->lastDamagedMeOwnerUID;
		msg.killType = MB_rand(26);
		msg.iTagFlg = -1;
		msg.iTag = -1;
		msg.netFrameTime = g_nwInfo.NetFrameTime;

		bool killNearEnemyBase = false;
		for (MobyInstance *m = MobyInstanceChain; m; m = m->pChain) {
			if (m->oClass != 0x2075) continue;
			u8 *vars = (u8 *)m->pVar;
			if (((bool (**)(Hero *, s32))hero->__vtable)[7](hero, vars[0x2e4])) continue;
			Hero *who = hero ? hero : GB_GetSingleHero();
			vec4 work[2];
			s128 p = who->pos.v;
			register s128 v __asm__("vf1") = m->pos.v;
			v = vecSub3(v, p);
			v = vecSquareSelfFree(v);
			v = vecSum2Free(v);
			qSqrt(v);
			work[0].v = v;
			qWait();
			VU0_ASM("vaddq.x %0, vf0, Q" : "=j"(v));
			s128 raw;
			raw = v;
			float dist = vecLowFloat(raw);
			work[1].v = v;
			if (dist <= 15.0f) {
				if (vars[0x2e4] != 10) msg.deathData |= 1;
				killNearEnemyBase = true;
				break;
			}
		}

		if (killNearEnemyBase) {
			s32 frame = ((volatile tNW_Info &)g_nwInfo).NetFrameTime;
			s32 elapsed = frame - hero->lastHackTime;
			if ((hero->lastHackTime && elapsed < 7000) || CheckStateHistory(hero, HERO_STATE_BOLT_CRANK, 420)) msg.deathData |= 2;
		}
		if (hero->state == HERO_STATE_GET_FLATTENED) msg.deathData |= 4;
		if (hero->lastDamagedMeGadgetId == 1) msg.deathData |= 8;
		if (hero->lastDamagedMeGadgetId == 5) msg.deathData |= 16;
		if (msg.killingPlayerIndex >= 0 && g_Hero[msg.killingPlayerIndex] && g_Hero[msg.killingPlayerIndex]->timers.multiKillTimer > 0.0f) msg.deathData |= 32;
		if (g_gameType == 1 && msg.killingPlayerIndex != -1) {
			s32 tag = -1, tagFlag = -1;
			if (msg.deathData & 8) {
				s32 index = MB_rand(2);
				tag = iTagWrenchKill[index];
				tagFlag = iTagWrenchKillFlg[index];
			} else if (msg.deathData & 1) {
				s32 index = MB_rand(2);
				tag = iTagDefensiveKill[index];
				tagFlag = iTagDefensiveKillFlg[index];
			} else if (msg.deathData & 16) {
				s32 index = MB_rand(2);
				tag = iTagSniperKill[index];
				tagFlag = iTagSniperKillFlg[index];
			} else if (msg.deathData & 2) {
				s32 index = MB_rand(1);
				tag = iTagNodeKill[index];
				tagFlag = iTagNodeKillFlg[index];
			} else if (msg.deathData & 4) {
				s32 index = MB_rand(5);
				tag = iTagRoadKill[index];
				tagFlag = iTagRoadKillFlg[index];
			} else if (msg.deathData & 32) {
				s32 index = MB_rand(3);
				tag = iTagMultiKill[index];
				tagFlag = iTagMultiKillFlg[index];
			}

			msg.iTag = tag;
			msg.iTagFlg = tagFlag;
		}
		if (!g_nwInfo.onlyLocalPlayers) {
			NetSendApplicationMessage((u8)g_nwInfo.m_RussiaHouseTransportFlagHack | 0x40, g_nwInfo.MyConnectionIndex, -1, playerStateMessageId[4], sizeof(msg), &msg);
		}
		GB_GameControllerKillReceieved(&msg);
		GB_GameControllerHandleReceivedKillMessages();
		ResetWhoHitMe(hero);
	}

	if (g_gameType == 1) {
		if (!called) hero->timers.resurrectWait = (s16)((u32)g_NW_GameOptions->gameFlags[0x24] * 60.0f);
		((void (**)(Hero *, s32, s32, s32, s32))hero->__vtable)[15](hero, HERO_STATE_WAIT_FOR_RESURRECT, 0, 1, 1);
		hero->damageMultipler = 1.0f;
		hero->timers.armorLevelTimer = 0;
		hero->armorLevel = 0;
		hero->timers.damageMuliplierTimer = 0;
		if (((volatile Hero *)hero)->isLocal && !hero->lastDeathWasSuicide && !called && !g_GameControllerData.gameIsOver) SpawnBackpack(hero);
	} else {
		hero->timers.resurrectWait = 360;
		((void (**)(Hero *, s32, s32, s32, s32))hero->__vtable)[15](hero, HERO_STATE_WAIT_FOR_RESURRECT, 0, 1, 1);
		if (hero->mpIndex < 2) ++ST_PlayerStatistics[hero->mpIndex].numDeaths;
	}
	if (hero->isLocal) hero->anim.speed = 0.0f;
	hero->forceSwingSwitch = 0;
	if (hero->isLocal && g_gameType == 1 && !g_GameControllerData.gameIsOver && g_NW_GameOptions->gameFlags[0x24] >= 0) {
		if (MB_NumValidRespawnNodes(((s32 (**)(Hero *))hero->__vtable)[19](hero)) > 0)
			GUI_RadarSelect(((s32 (**)(Hero *))hero->__vtable)[19](hero), 16, MB_SelectRespawnNode, MB_ValidateRespawnNode, 3, 0);
	}
}

SpawnPointData *MF_GetBestSpawnPoint(Hero *) __asm__("MF_GetBestSpawnPoint");
void Warp(Hero *, vec4 &, vec4f &, s32, s32, s32, bool, bool) __asm__("Warp");
bool GB_GetCOOPRespawnHoverBike(Hero *) __asm__("GB_GetCOOPRespawnHoverBike");
void HudAmmo_AddGadget(s32, s32, s32) __asm__("HudAmmo_AddGadget");
void GB_GetResurrectionSpot(Hero *, vec4 &, vec4f &, bool) __asm__("GB_GetResurrectionSpot");
void GUI_CancelRadarSelect(s32) __asm__("GUI_CancelRadarSelect");

void Resurrect(Hero *) __asm__("Resurrect");
GAME_SECTION(Resurrect) void Resurrect(Hero *hero)
{
	if (g_gameType == 0) {
		hero->invisible = 0;
		hero->rocketHitMe = -1;
		hero->pMoby->modeBits &= 0x7fff;
		hero->inBaseHack = 0;
		DeIceMe(hero);
		hero->pSheepMoby = 0;
		hero->hitPoints = hero->maxHP;
		if (hero->pNetPlayer && hero->pNetPlayer->pNetPlayerData &&
			(hero->isLocal || hero->pNetPlayer->pNetPlayerData->hitPoints == 0.0f))
			hero->pNetPlayer->pNetPlayerData->hitPoints = hero->hitPoints;
		TargetVars *target = MB_getTargetVars(hero->pMoby);
		if (target) target->morphoraySpecial = 1;

		if (hero->isLocal) {
			if (g_gameType == 0 && g_gameRules == 1) {
				SpawnPointData *spawn = MF_GetBestSpawnPoint(hero);
				if (spawn) Warp(hero, spawn->pos, spawn->rot, 0, 1, 1, true, true);
				else Warp(hero, hero->initialPos, hero->initialRot, 0, 1, 1, true, true);
				GB_GetCOOPRespawnHoverBike(hero);
			} else Warp(hero, hero->initialPos, hero->initialRot, 0, 1, 1, true, true);
			hero->mtxFxScale.x = 0.0f;
			hero->mtxFxScale.y = 0.0f;
			hero->mtxFxActive = 1;
			hero->mtxFxScale.z = 1.0f;
			PlaySound(hero, 26, 16);
		}
	} else {
		hero->timers.acidTimer = 0;
		if (hero->timers.freezeTimer > 0.0f) {
			hero->movementSpeedModifier = 1.0f;
			MB_EndColorFlash(hero->pMoby, 0);
		}
		hero->timers.freezeTimer = 0;
		hero->timers.armorLevelTimer = 0;
		hero->armorLevel = 0;
		hero->timers.damageMuliplierTimer = 0;
		hero->rocketHitMe = -1;
		hero->damageMultipler = 1.0f;
		WeaponStripMe(hero);

		if (g_NW_GameOptions->gameFlags[0x21]) GiveMeRandomWeapons(hero, 3);
		else {
			s32 startWeaponGadgetId = GetStartWeaponGadgetId(hero);
			MakeAvailable(hero->pGadgetBox, startWeaponGadgetId, 0, 0, 0);
			RequestGadgetEquip(hero, startWeaponGadgetId);
			if (hero->isLocal) HudAmmo_AddGadget(((s32 (**)(Hero *))hero->__vtable)[19](hero), startWeaponGadgetId, -1);
			if (g_gameType != 1 || (g_NW_GameOptions->gameFlags[9] && (u8)g_NW_GameOptions->gameFlags[0x2a] == 1)) {
				MakeAvailable(hero->pGadgetBox, 13, 0, 0, 0);
				if (hero->isLocal) HudAmmo_AddGadget(((s32 (**)(Hero *))hero->__vtable)[19](hero), 13, -1);
			}
		}
		if (g_NW_GameOptions->gameFlags[0x1f]) MakeAvailable(hero->pGadgetBox, 17, 0, 0, 0);
		MakeAvailable(hero->pGadgetBox, 18, 0, 0, 0);
		MakeAvailable(hero->pGadgetBox, 14, 0, 0, 0);

		hero->invisible = 0;
		hero->pMoby->modeBits &= 0x7fff;
		hero->inBaseHack = 0;
		DeIceMe(hero);
		hero->pSheepMoby = 0;
		hero->hitPoints = 50.0f;
		if (((volatile s32 &)g_gameType) == 1) hero->timers.invincibilityTimer = 120;
		if (hero->pNetPlayer && hero->pNetPlayer->pNetPlayerData &&
			(hero->isLocal || hero->pNetPlayer->pNetPlayerData->hitPoints == 0.0f))
			hero->pNetPlayer->pNetPlayerData->hitPoints = hero->hitPoints;
		hero->lastHackTime = 0;
		TargetVars *target = MB_getTargetVars(hero->pMoby);
		if (target) target->morphoraySpecial = 1;

		vec4 resPos;
		vec4f resRot;
		GB_GetResurrectionSpot(hero, resPos, resRot, false);

		if (hero->isLocal) {
			PlaySound(hero, 26, 16);
			Warp(hero, resPos, resRot, 0, 1, 1, true, true);
			hero->mtxFxActive = 1;
			hero->mtxFxScale.z = 2.0f;
			hero->mtxFxScale.x = 0.0f;
			hero->mtxFxScale.y = 0.0f;
			if (((volatile s32 &)g_gameType) != 1) return;
			GUI_CancelRadarSelect(((s32 (**)(Hero *))hero->__vtable)[19](hero));
		}
	}

	if (g_gameType == 1 && (u8)g_NW_GameOptions->gameFlags[0x32] > 0) {
		g_NW_GameSettings->playerTeams[hero->mpIndex] = 0;
		hero->maxHP = 50.0f;
		hero->damageMultipler = 1.0f;
		hero->mpTeam = 0;
		hero->timers.damageMuliplierTimer = 0;
		hero->pMoby->alpha = 0x80;
		hero->pMoby->modeBits &= 0xdfff;
		hero->pMoby->modeBits2 &= 0xfff7;
	}
}

GAME_SECTION(WeaponStripMe) void WeaponStripMe(Hero *hero)
{
	StripGadgets(hero->pGadgetBox, true, g_gameType != 1);
	DeleteGadgets(hero);
	if (hero->isLocal) {
		HudAmmo_ClearGadgets(((s32 (**)(Hero *))hero->__vtable)[19](hero));
		HudAmmo_UnequipGadget(((s32 (**)(Hero *))hero->__vtable)[19](hero));
	}
	for (s32 i = 0; i < 6; ++i) {
		hero->gadgets[i].id = 0;
		hero->assGadgets[i] = 0;
		hero->desiredGadgets[i] = 0;
		hero->preemptedGadgets[i] = 0;
		hero->hudGadgets[i] = 0;
		hero->restoreGadgetFlags[i] = 0;
	}
	hero->forceSwingSwitch = 0;
	if (g_gameType == 1) {
		MakeGadgetAvailable(hero, 0x12, 0, -1);
		MakeAvailable(hero->pGadgetBox, 0xe, 0, 0, 0);
		if (g_NW_GameOptions->gameFlags[9] && (u8)g_NW_GameOptions->gameFlags[0x2a] == 1)
			MakeGadgetAvailable(hero, 0xd, 0, -1);
	}
}

GAME_SECTION(DeIceMe) void DeIceMe(Hero *hero)
{
	if (hero->surf.pIceCube) {
		DeleteMoby(hero->surf.pIceCube);
		hero->surf.pIceCube = 0;
	}
	if (hero->timers.collOff) hero->timers.collOff = 0;
	hero->coll.radius = 0.45f;
	hero->coll.radiusSqd = 0.2025f;
	hero->coll.top = 1.05f;
	hero->coll.ideal_top = 1.05f;
	hero->coll.bot = 0.7f;
	hero->coll.ideal_bot = 0.7f;
}

s32 GetGadgetLevel(GadgetBox *, s32) __asm__("GetGadgetLevel");
typedef void (*spawnBackpackCallback)(Hero *, vec3 *, vec3 *, s32, s32);
spawnBackpackCallback *MobyGetInterface(s32, s32, s32) __asm__("MobyGetInterface___dupe2");

GAME_SECTION(SpawnBackpack) void SpawnBackpack(Hero *hero)
{
	s32 gadgets = 0;
	s32 upgrades = 0;
	for (s32 i = 1; i < 20; ++i) {
		if (i == 16 || i == 13 || i == 14) continue;
		if (g_gameType == 1 && (u32)(i - 18) < 2) continue;
		if (HasGadget(hero->pGadgetBox, i)) gadgets |= 1 << i;
		if (GetGadgetLevel(hero->pGadgetBox, i) > 0) upgrades |= 1 << i;
	}
	if (!gadgets) return;
	spawnBackpackCallback *iface = MobyGetInterface(0x1afc, 0, 12);
	if (!iface) return;
	register Hero *owner __asm__("$4") = hero;
	if (*iface) {
		vec3 pos, gravity;
		s128 v = hero->pos.v;
		register s128 z __asm__("$5");
		register s128 y __asm__("$5");
		register s128 z2 __asm__("$6");
		s128 y2;
		z = wordsZFirst(v);
		float pz;
		VEC_LOW_ORDERED(pz, z);
		s128 g = hero->ground.gravity.v;
		y = wordsYzx(v);
		float py;
		VEC_LOW_ORDERED(py, y);
		float px;
		px = vecLowFloatOrdered(v);
		z2 = wordsZFirst(g);
		float gz;
		VEC_LOW_ORDERED(gz, z2);
		y2 = wordsYzx(g);
		float gy;
		register float gx __asm__("$f2");
		gy = vecLowFloatOrdered(y2);
		gx = vecLowFloat(g);
		pos.x = px; pos.y = py; pos.z = pz;
		gravity.x = gx; gravity.y = gy; gravity.z = gz;
		(*iface)(owner, &pos, &gravity, gadgets, upgrades);
	}
}

extern HelpDatum HelpDataMessages[];
s32 GetGadgetLevel(GadgetBox *, s32) __asm__("GetGadgetLevel");
GadgetLevelDef &GetGadgetLevelDef(s32, s32) __asm__("GetGadgetLevelDef");
s32 GetGadgetXP(GadgetBox *, s32) __asm__("GetGadgetXP");
bool AddGadgetXP(GadgetBox *, s32, s32) __asm__("AddGadgetXP");
void SetGadgetXP(GadgetBox *, s32, s32) __asm__("SetGadgetXP");
bool IsGadgetUpgraded(GadgetBox *, s32) __asm__("IsGadgetUpgraded");
void Help_QueueMessageOnce(s16, s16, s32) __asm__("Help_QueueMessageOnce");
void GUI_PrintPrompt(s32, s32) __asm__("GUI_PrintPrompt___dupe2");

void CreditKill(Hero *, tNW_KillDeathMessage *) __asm__("CreditKill");
GAME_SECTION(CreditKill) void CreditKill(Hero *hero, tNW_KillDeathMessage *pKillMsg)
{
	if (g_gameType != 1 || !pKillMsg) return;
	GadgetDef *killingGadgetDef = 0;
	if (pKillMsg->killingWeapon > 0) killingGadgetDef = &GadgetBox::GetGadgetDef(pKillMsg->killingWeapon, 0);
	s32 level = GetGadgetLevel(hero->pGadgetBox, pKillMsg->killingWeapon);
	GadgetLevelDef *weaponLevelDef = pKillMsg->killingWeapon > 0 ? &GetGadgetLevelDef(pKillMsg->killingWeapon, level) : 0;

	Hero *pDeadPlayer = 0;
	if (pKillMsg->deadPlayerIndex >= 0) pDeadPlayer = g_Hero[pKillMsg->deadPlayerIndex];
	if (pDeadPlayer && pDeadPlayer->mpTeam != hero->mpTeam) {
		s32 teamTicketScore;
		if (pKillMsg->deathData & 8) teamTicketScore = g_NW_GameOptions->pointValues[5];
		else if (pKillMsg->deathData & 2) teamTicketScore = g_NW_GameOptions->pointValues[8];
		else if (pKillMsg->deathData & 16) teamTicketScore = g_NW_GameOptions->pointValues[7];
		else if (pKillMsg->deathData & 4) teamTicketScore = g_NW_GameOptions->pointValues[9];
		else if (pKillMsg->deathData & 1) teamTicketScore = g_NW_GameOptions->pointValues[6];
		else teamTicketScore = g_NW_GameOptions->pointValues[4];
		if (pKillMsg->deathData & 32 && g_NW_GameOptions->pointValues[10]) {
			teamTicketScore *= g_NW_GameOptions->pointValues[10];
			if (hero->pointsLastKill) {
				teamTicketScore += hero->pointsLastKill * g_NW_GameOptions->pointValues[10] - hero->pointsLastKill;
				hero->pointsLastKill = 0;
			}
		} else hero->pointsLastKill = teamTicketScore;
		g_GameControllerData.playerStats.ticketScore[GetJuggSafeTeam(hero)] += teamTicketScore;
		g_GameControllerData.teamStats.teamTicketScore[GetJuggSafeTeam(hero)] += teamTicketScore;
	}

	hero->timers.multiKillTimer = 300;

	if (!killingGadgetDef || pKillMsg->killingWeapon == -1 || pKillMsg->killingWeapon == 1 ||
		!weaponLevelDef || weaponLevelDef->level || (u8)g_NW_GameOptions->gameFlags[0x32] > 0 || hero->state == HERO_STATE_WAIT_FOR_RESURRECT) return;
	bool gimmeCredit = true;
	if (pDeadPlayer) {
		s32 enemy = 0;
		if (pDeadPlayer->mpTeam != GetJuggSafeTeam(hero)) enemy = 1;
		gimmeCredit = enemy;
	}
	if (!gimmeCredit) return;

	s32 id = pKillMsg->killingWeapon;
	if (id <= 0 || (id >= 20 && id != 200)) return;
	if (IsGadgetUpgraded(hero->pGadgetBox, id)) return;
	AddGadgetXP(hero->pGadgetBox, id, 1);
	if (hero->isLocal && !g_gameType && !g_gameRules) {
		if (!(HelpDataMessages[0x637].level_die & (1 << ((Level - 1) % 20))) &&
			!(HelpDataMessages[0x322].level_die & (1 << ((Level - 1) % 20)))) {
			if (MB_rand(100) < 50) Help_QueueMessageOnce(0x2f56, 0x637, 2);
			else Help_QueueMessageOnce(0x29ab, 0x322, 2);
			HelpDataMessages[0x637].level_die |= 1 << ((Level - 1) % 20);
			HelpDataMessages[0x322].level_die |= 1 << ((Level - 1) % 20);
		}
	}

	GadgetLevelDef levelDef = GetGadgetLevelDef(id, GetGadgetLevel(hero->pGadgetBox, id));
	if (GetGadgetXP(hero->pGadgetBox, id) == levelDef.mpLevelUpExperience) {
		MobyInstance *pMoby = 0;
		if (hero->gadgets[0].id == id) pMoby = hero->gadgets[0].pMoby;
		MPUpgradeGadget(hero->pGadgetBox, id, pMoby);
		SetGadgetXP(hero->pGadgetBox, id, levelDef.mpLevelUpExperience);
		if (hero->isLocal) GUI_PrintPrompt(((s32 (**)(Hero *))hero->__vtable)[19](hero), 0x2330);
	}
}

GAME_SECTION(MobyIsWrench) s32 MobyIsWrench(Hero *hero, MobyInstance *moby)
{
	if (!moby) return 0;
	return moby->oClass == 0x23fa;
}

s32 OutsideStrafeDirTolerance(Hero *, float) __asm__("OutsideStrafeDirTolerance");

GAME_SECTION(OutsideStrafeDirTolerance) s32 OutsideStrafeDirTolerance(Hero *hero, float angTolerance)
{
	if (!(hero->pPad->bits & Pad_MappedPad(1, hero->mpIndex)) ||
		hero->gadgets[0].id == 1 || hero->gadgets[0].id == 14 || hero->gadgets[0].id == 15) {
		if (!hero->fps.active)
			goto fail;
		if (!hero->lockOn.strafing)
			return 0;
	}

	float rotDiffFromIdeal;
	if (hero->gravityType)
		rotDiffFromIdeal = fastAbs(ZRotDiffSpherical(hero, hero->camUMtx.m_v0, 0));
	else
		rotDiffFromIdeal = FastDiffRots(hero->rot.z, hero->camRot.z);
	if (rotDiffFromIdeal < angTolerance)
		return 0;
	return 1;
fail:
	return 0;
}

GAME_SECTION(StrafeTurnTowardCam) void StrafeTurnTowardCam(Hero *hero)
{
	if (hero->isLocal && hero->camera->pCurrentUpdCam->type == 33) return;
	hero->turn.ideal = hero->camRot.z;
	hero->turn.speed = hero->lockOn.strafeRotSpeed;
	hero->turn.idealVec = hero->camUMtx.m_v0;
	float &accel = NtscPalAccelAdjuster;
	float &speed = NtscPalSpeedPerSecAdjuster;
	Turn(hero, accel * 0.042f * hero->heroSpeedAdjuster, accel * 0.25f * hero->heroSpeedAdjuster,
		speed * 19.198622f * hero->heroSpeedAdjuster, 0);
	hero->lockOn.strafeTurnDiff = hero->turn.diff;
	hero->lockOn.strafeRotSpeed = hero->turn.speed;
	if (hero->turn.diff == 0.0f) ++hero->lockOn.strafeTurnDiffZero;
	else hero->lockOn.strafeTurnDiffZero = 0;
}

GAME_SECTION(HandleStrafeMovement) void HandleStrafeMovement(Hero *hero)
{
	hero->lockOn.strafeRot = hero->turn.ideal;
	hero->lockOn.strafeIdealVec = hero->turn.idealVec;
	FastDecTimer(hero->lockOn.strafeLeftDampTimer);
	FastDecTimer(hero->lockOn.strafeRightDampTimer);
	float speedScale = 1.0f;
	if (hero->lockOn.strafingDir == 0) {
		hero->lockOn.strafeRightDampTimer = 3;
		if (hero->lockOn.strafeLeftDampTimer) speedScale = (3 - hero->lockOn.strafeRightDampTimer) / 3;
	} else if (hero->lockOn.strafingDir == 1) {
		hero->lockOn.strafeLeftDampTimer = 3;
		if (hero->lockOn.strafeRightDampTimer) speedScale = (3 - hero->lockOn.strafeRightDampTimer) / 3;
	}
	hero->thrust.actual *= speedScale;
	if (IsFPSModeActive(hero)) {
		HelpDatum *base = HelpDataMisc;
		HelpDatum &data = base[3];
		if (data.timesUsed < 0xffff) ++data.timesUsed;
		if (TotalPlayTime > data.lastTime) data.lastTime = TotalPlayTime;
		data.level_die |= 1 << ((Level - 1) % 20);
		data.level_die |= 0x80000000;
	}
	StrafeTurnTowardCam(hero);
	hero->turn.diff = 0;
	hero->turn.speed = 0;
}

GAME_SECTION(MayaFrameTrigger) s32 MayaFrameTrigger(Hero *hero, float frame)
{
	if (frame < hero->anim.mayaFrm && hero->anim.mayaFrm - frame <= hero->anim.mayaFrmDelt) return 1;
	return 0;
}

float RelativeZAngle(Hero *) __asm__("RelativeZAngle");

#define HERO_PAD_Y(value) ({register s128 yy __asm__("$2"); MMI_ASM("prot3w %0, %1" : "=r"(yy) : "r"(value)); vecLowFloatOrdered(yy);})
__attribute__((register_precision($16, 128)))
GAME_SECTION(GetIdealThrustFromPad) void GetIdealThrustFromPad(Hero *hero, float scale, s32 mode)
{
	vec4 work[4];
	s32 snapToAxis = 1;
	float y = -hero->stickInput.y;
	register s32 xBits __asm__("$7") = *(s32 *)&hero->stickInput.x;
	register s32 yBits __asm__("$8");
	yBits = floatBits(y);
	register s128 xy __asm__("$2");
	MMI_OP("pextlw %0, %1, %2" : "=r"(xy) : "r"(yBits), "r"(xBits));
	s128 stick;
	MMI_OP("pcpyld %0, $0, %1" : "=r"(stick) : "r"(xy));
	register s128 v __asm__("vf1") = stick;

	// Ignore small input on the other axis near the four cardinal directions.
	if (mode == snapToAxis) {
		float absY = fastAbs(HERO_PAD_Y(stick));
		s32 onAxisY = 0;
		if (absY > 0.7f && fastAbs(vecLowFloatOrdered(stick)) < 0.12f) onAxisY = 1;
		if ((u8)onAxisY) {
			s32 zero = fastZeroOrdered();
			s128 f;
			f = vecFromBits(zero);
			v = vecSetX(v, f);
			stick = v;
		}
		float absX = fastAbs(vecLowFloatOrdered(stick));
		s32 onAxisX = 0;
		if (absX > 0.7f && fastAbs(HERO_PAD_Y(stick)) < 0.12f) onAxisX = 1;
		if ((u8)onAxisX) {
			s32 zero = fastZeroOrdered();
			register s128 input __asm__("vf3") = stick;
			s128 f;
			f = vecFromBits(zero);
			VU0_ASM("vaddx.y %0, vf0, %1x" : "+j"(input) : "j"(f));
			stick = input;
		}
	}

	// Limit the stick magnitude before transforming the direction.
	s128 input = stick;
	s128 sq;
	sq = vecSquare(input);
	sq = vecSum2(sq);
	qSqrt(sq);
	work[0].v = sq;
	sq = qWaitRead();
	float limit = 1.0f;
	s128 raw;
	raw = sq;
	float length = vecLowFloat(raw);
	work[1].v = sq;
	if (length > limit) {
		float inv;
		FLOAT_BITS_ORDERED(inv, limit / length);
		register s32 bits __asm__("$2") = ({union { /* 0x00 */ float f; /* 0x00 */ s32 i; } u; u.f = inv; u.i;});
		VU0_ASM("qmtc2.ni %1, %0" : "=j"(sq) : "e"(bits));
		input = vecScale3(input, sq);
		stick = input;
	}
	float centre = 0.0f;
	float stickX = vecLowFloatOrdered(stick);
	s32 atRest = 0;
	if (stickX == centre && HERO_PAD_Y(stick) == centre) atRest = 1;
	if ((u8)atRest) {
		*(s32 *)&hero->thrust.ideal = 0;
		if (hero->gravityType) hero->turn.ideal = RelativeZAngle(hero);
		else hero->turn.ideal = hero->rot.z;
		MobyInstance *mob = hero->pMoby;
		register s32 zeroY __asm__("$6") = fastZeroOrdered();
		register s32 one __asm__("$5") = 0x3f800000;
		register s128 lo __asm__("$3");
		MMI_ASM("pextlw %0, %1, %2" : "=r"(lo) : "r"(zeroY), "r"(one));
		register s32 zeroW __asm__("$8") = fastZeroOrdered();
		register s32 zeroZ __asm__("$7") = fastZeroOrdered();
		register s128 hi __asm__("$2");
		MMI_ASM("pextlw %0, %1, %2" : "=r"(hi) : "r"(zeroW), "r"(zeroZ));
		register s128 unit __asm__("$5");
		unit = wordsJoinLow(hi, lo);
		register s128 a __asm__("vf1") = mob->rMtx.m_v0.v;
		register s128 src __asm__("vf2") = unit;
		mtx3 *m = &mob->rMtx;
		accMulX(a, src);
		s128 b;
		b = vecLoad(m->m_v1.v);
		register s128 c __asm__("vf4");
		c = *(volatile s128 *)&m->m_v2.v;
		accMaddY(b, src);
		accMaddZ(c, src);
		a = accAddW(src);
		hero->turn.idealVec.v = a;
		return;
	}
	float py = HERO_PAD_Y(stick);
	float px = vecLowFloatOrdered(stick);
	hero->turn.ideal = FastArcTan(-py, -px);
	if ((hero->lockOn.strafing || (hero->fps.active == 1 && PadRingBitsOn(0x28, 2, 0, hero->pPad) && HandGadgetID(hero) != 1 && HandGadgetID(hero) != 15)) && hero->state != 16) {
		float angle = FastArcTan(px, py);
		s32 dir = 2;
		if (FastDiffRots(angle, 1.57079637f) < 1.04719758f) dir = 3;
		else if (FastDiffRots(angle, 0.0f) < 0.7853982f) dir = 1;
		else if (FastDiffRots(angle, 3.14159265f) < 0.7853982f) dir = 0;
		hero->lockOn.strafingDir = dir;
		if (dir == 3 && hero->stickStrength > 0.05f) hero->lockOn.strafingBack = 1;
		else hero->lockOn.strafingBack = 0;
	}

	// Transform the stick from camera space to the local ground plane.
	float rot = FastAddRots(hero->turn.ideal, hero->camRot.z);
	float dx = HERO_PAD_Y(stick);
	float dy = vecLowFloatOrdered(stick);
	dx = -dx;
	s128 offset;
	offset = vecFromBits(stick);
	dy = -dy;
	register s32 z __asm__("$4") = fastZeroOrdered();
	s128 axis;
	VU0_ASM("qmtc2.ni %1, %0" : "=j"(axis) : "r"(z));
	hero->turn.ideal = rot;
	register float bx __asm__("$7");
	FLOAT_BITS_ORDERED(bx, dx);
	Hero *target = hero;
	register s32 xword __asm__("$2") = ({union {float f; s32 i;} u; u.f=bx; u.i;});
	float flat; register s128 zeroReg __asm__("$0"); flat=vecLowFloatOrdered(zeroReg);
	register s128 val __asm__("vf1");
	VU0_ASM("qmtc2.ni %1, %0" : "=j"(val) : "e"(xword));
	register float by __asm__("$2") = dy;
	offset = vecSetX(offset, val);
	register s32 yword __asm__("$3") = ({union {float f; s32 i;} u; u.f=by; u.i;});
	VU0_ASM("qmtc2.ni %1, %0" : "=j"(val) : "e"(yword));
	register s32 w __asm__("$5") = fastZeroOrdered();
	s64 zw = (s64)w << 32;
	register s128 packed __asm__("$2");
	MMI_ASM("pcpyld %0, %1, $0" : "=r"(packed) : "r"(zw));
	offset = vecSetY(offset, val);
	register s128 high __asm__("vf3") = packed;
	offset = vecSetZ(offset, axis);
	VU0_ASM("vmove.w %0, %1" : "+j"(offset) : "j"(high));
	register mtx3 *cam __asm__("$3") = &hero->camUMtx;
	s128 row;
	row = vecLoad(hero->camUMtx.m_v0.v);
	register vec4 *ideal __asm__("$5") = &hero->turn.idealVec;
	register s128 second __asm__("vf2");
	VU0_ASM("lqc2 %0, 0x10(%1)" : "=j"(second) : "r"(cam), "m"(cam->m_v1.v));
	accMulX(row, offset);
	row = cam->m_v2.v;
	accMaddY(second, offset);
	accMaddZ(row, offset);
	vec4 *srcVec = ideal;
	row = accAddW(offset);
	hero->turn.idealVec.v = row;
	work[3].v = offset;
	ScaleRelativeZ(target, *ideal, *srcVec, flat);
	s128 dirVec = hero->turn.idealVec.v;
	register s128 sum __asm__("vf2");
	sum = vecOne();
	register s128 prod __asm__("vf3");
	prod = vecSquare(dirVec);
	vec4 *p = &work[2];
	accSum2(prod);
	offset = work[3].v;
	sum = accAddZ(sum, prod);
	work[2].v = dirVec;
	s64 len;
	len = vecBits(sum);
	work[0].v = sum;
	qInvSqrt(sum);
	if (len) {
		qWait();
		s128 unit = p->v;
		unit = qScale3(unit);
		p->v = unit;
	} else {
		s128 zero;
		zero = vecZero3();
		work[1].v = zero;
		work[2].v = zero;
	}
	s128 norm = work[2].v;
	sq = vecSquare(offset);
	sq = vecSum2(sq);
	hero->turn.idealVec.v = norm;
	qSqrt(sq);
	work[0].v = sq;
	sq = qWaitRead();
	raw = sq;
	float magnitude = vecLowFloat(raw);
	work[1].v = sq;
	hero->thrust.ideal = scale * magnitude;
}

#undef HERO_PAD_Y

GAME_SECTION(GetIdealThrustForWalk) void GetIdealThrustForWalk(Hero *hero)
{
	GetIdealThrustFromPad(hero, 1.0f, 0);
	if (hero->thrust.ideal > 0.0f)
		hero->thrust.ideal = PlayerWalkSpeedTable[1][2] * NtscPalSpeedPerSecAdjuster * hero->heroSpeedAdjuster * hero->stickStrength * hero->movementSpeedModifier;
	if (hero->state == 114) {
		float ideal = hero->thrust.ideal * 0.8f;
		hero->thrust.ideal = ideal;
		float &speed = NtscPalSpeedPerSecAdjuster;
		hero->thrust.ideal = ideal >? (speed * 2.5f * hero->heroSpeedAdjuster);
	}
}

void Turn3D_XYZ(Hero *, float, float, float) __asm__("Turn3D_XYZ");
GAME_SECTION(Turn3D_XYZ) void Turn3D_XYZ(Hero *hero, float x, float y, float z)
{
	struct turnFrame {
		/* 0x00 */ float angles[4];
		/* 0x10 */ volatile s128 delta[4];
		/* 0x50 */ s128 matrix[4];
		/* 0x90 */ float trig[4];
	} work;
	float dx = x;
	register float dy __asm__("$f15") = y;
	if (dx == 0.0f && dy == 0.0f && hero->gravityType != 1) {
		hero->rot.z = FastAddRots(hero->rot.z, z);
		return;
	}
	// Build the local rotation from the three angle increments.
	register s128 sc __asm__("vf15");
	register s128 xBits __asm__("$3");
	FLOAT_BITS_ORDERED(xBits, dx);
	register s32 yBits __asm__("$5");
	FLOAT_BITS_ORDERED(yBits, dy);
	sc = xBits;
	s128 zBits;
	FLOAT_BITS_ORDERED(zBits, z);
	register s128 xPair __asm__("$3");
	VU0_ASM("vcallms %2\n\tqmfc2.i %0, %1" : "=r"(xPair), "+j"(sc) : "i"(VU0_SIN_COS));
	float rx = hero->rot.x;
	sc = vecFromBits(yBits);
	s128 xCos;
	xCos = wordsYzx(xPair);
	s128 yPair;
	yPair = vecSinCos(sc);
	float sx = vecLowFloatOrdered(xPair);
	sc = zBits;
	float cx = vecLowFloatOrdered(xCos);
	register s128 zPair __asm__("$4");
	VU0_ASM("vcallms %2\n\tqmfc2.i %0, %1" : "=r"(zPair), "+j"(sc) : "i"(VU0_SIN_COS));
	float sy = vecLowFloatOrdered(yPair);
	register float sxsy __asm__("$f1") = sx * sy;
	s128 zCos;
	zCos = wordsYzx(zPair);
	register float cz __asm__("$f10") = vecLowFloatOrdered(zCos);
	register float cxsy __asm__("$f3") = cx * sy;
	register float sz __asm__("$f7") = vecLowFloatOrdered(zPair);
	register float neg __asm__("$f4") = -cz;
	float m11 = sxsy * sz;
	register s128 rxBits __asm__("$10");
	FLOAT_BITS_ORDERED(rxBits, rx);
	float m10 = cx * sz;
	s128 yCos;
	yCos = wordsYzxFree(yPair);
	float m21 = cxsy * sz;
	work.trig[0] = sx;
	float m12 = cx * cz;
	work.trig[1] = cx;
	sxsy = cz * sxsy;
	float cy = vecLowFloatOrdered(yCos);
	float m20 = sx * sz;
	sc = rxBits;
	neg = neg * sx;
	work.trig[0] = sy;
	cxsy = cxsy * cz;
	s128 rxPair;
	rxPair = vecSinCos(sc);
	sxsy -= m10;
	s128 rxCos;
	rxCos = wordsYzx(rxPair);
	m12 += m11;
	register s32 zero __asm__("$11") = 0;
	cxsy += m20;
	work.trig[1] = cy;
	neg += m21;
	register float cosX __asm__("$f8") = vecLowFloatOrdered(rxCos);
	cx *= cy;
	work.trig[0] = sz;
	register s32 aY __asm__("$6");
	FLOAT_BITS_ORDERED(aY, m12);
	register s32 aX __asm__("$7");
	FLOAT_BITS_ORDERED(aX, sxsy);
	sy = -sy;
	register s128 aXY __asm__("$5");
	aXY = wordsMergeLow(aY, aX);
	register s32 bY __asm__("$8");
	FLOAT_BITS_ORDERED(bY, neg);
	register s32 bX __asm__("$9");
	FLOAT_BITS_ORDERED(bX, cxsy);
	float dxX = cy * cz;
	register s128 bXY __asm__("$3");
	bXY = wordsMergeLow(bY, bX);
	register float dxY __asm__("$f0") = cy * sz;
	work.trig[1] = cz;
	register s32 bZ __asm__("$7");
	bZ = floatBits(cx);
	register s128 bZW __asm__("$2");
	MMI_ASM("pextlw %0, %1, %2" : "=r"(bZW) : "r"(zero), "r"(bZ));
	register s32 dxZ __asm__("$8");
	dxZ = floatBits(sy);
	register s128 bRow __asm__("$9");
	MMI_ASM("pcpyld %0, %1, %2" : "=r"(bRow) : "r"(bZW), "r"(bXY));
	register s128 dxZW __asm__("$4");
	MMI_ASM("pextlw %0, %1, %2" : "=r"(dxZW) : "r"(zero), "r"(dxZ));
	cy *= sx;
	s128 d2;
	d2 = vecFromBits(bRow);
	register s32 dxYBits __asm__("$11");
	FLOAT_BITS_ORDERED(dxYBits, dxY);
	float sinX = vecLowFloatOrdered(rxPair);
	register s32 dxXBits __asm__("$3");
	FLOAT_BITS_ORDERED(dxXBits, dxX);
	register s32 baseZero __asm__("$10") = 0;
	register s128 dxXY __asm__("$2");
	dxXY = wordsMergeLow(dxYBits, dxXBits);
	{ register s128 w __asm__("vf0"); work.delta[3] = w; }
	s32 aZ;
	FLOAT_BITS_ORDERED(aZ, cy);
	s32 daZero = 0;
	register s128 aZW __asm__("$3");
	aZW = wordsMergeLowNew(daZero, aZ);
	work.delta[2] = d2;
	register s128 xRow __asm__("$8");
	MMI_ASM("pcpyld %0, %1, %2" : "=r"(xRow) : "r"(dxZW), "r"(dxXY));
	register s128 aRow __asm__("$9");
	MMI_ASM("pcpyld %0, %1, %2" : "=r"(aRow) : "r"(aZW), "r"(aXY));
	s128 d0;
	d0 = xRow;
	work.trig[0] = sinX;
	register s128 d1 __asm__("vf6");
	work.trig[1] = cosX;
	d1 = aRow;
	VU0_ASM("sqc2 %1, %0" : "=m"(work.delta[0]) : "j"(d0));
	// Pass the output rotation to DecomposeMtx4ToAng in the second argument register.
	register float ptrBits __asm__("$3") = ({
		union {
			float f;
			vec4f *p;
		} u;
		u.p = &hero->rot;
		u.f;
	});
	register vec4f *ptr __asm__("$3") = ({
		union {
			float f;
			vec4f *p;
		} u;
		u.f = ptrBits;
		u.p;
	});
	VU0_ASM("sqc2 %1, %0" : "=m"(work.delta[1]) : "j"(d1));
	register float out __asm__("$5") = ptrBits;
	work.angles[0] = dx;
	volatile s128 *matrix = work.matrix;
	HERO_STORE_TRIG(work.angles[1], dy);
	work.angles[2] = z;
	s128 dLast;
	dLast = work.delta[3];
	// Apply the local rotation to the current orientation.
	float ry = ({
										   union {
											   vec4f *v;
											   s32 i;
										   } u;
										   u.i = (s32)ptr;
										   u.v;
									   })->y;
	register s128 ryBits __asm__("$6");
	FLOAT_BITS_ORDERED(ryBits, ry);
	sc = ryBits;
	s128 ryPair;
	ryPair = vecSinCos(sc);
	register s128 ryCos __asm__("$2");

	MMI_ASM("prot3w %0, %1" : "=r"(ryCos) : "r"(ryPair));
	float sinY = vecLowFloatOrdered(ryPair);
	register float cosY __asm__("$f3");
	cosY = vecLowFloat(ryCos);
	register float xsy __asm__("$f5") = sinX * sinY;
	register float ysy __asm__("$f7") = cosX * sinY;
	HERO_STORE_TRIG(work.trig[0], sinY);
	work.trig[1] = cosY;
	sinY = -sinY;
	register float rowZ2 __asm__("$f4") = cosX * cosY;
	register float rz __asm__("$f1") = ({
										   union {
											   vec4f *v;
											   s32 i;
										   } u;
										   u.i = (s32)ptr;
										   u.v;
									   })->z;
	register s32 rzBits __asm__("$6");
	FLOAT_BITS_ORDERED(rzBits, rz);
	register s32 rowZ0Bits __asm__("$11");
	FLOAT_BITS_ORDERED(rowZ0Bits, sinY);
	float rowZ1 = cosY * sinX;
	sc = vecFromBits(rzBits);
	register s128 row0ZW __asm__("$8");
	MMI_ASM("pextlw %0, %1, %2" : "=r"(row0ZW) : "r"(baseZero), "r"(rowZ0Bits));
	register s128 rzPair __asm__("$6");
	rzPair = vecSinCos(sc);
	float sinZ = vecLowFloatOrdered(rzPair);
	s128 rzCos;
	MMI_ASM("prot3w %0, %1" : "=r"(rzCos) : "r"(rzPair));
	register s32 rowZ1Bits __asm__("$6");
	rowZ1Bits = floatBits(rowZ1);
	register float cosZ __asm__("$f0") = vecLowFloatOrdered(rzCos);
	float u = xsy * sinZ;
	work.trig[1] = cosZ;
	float v = cosX * sinZ;
	s128 row1ZW;
	MMI_ASM("pextlw %0, %1, %2" : "=r"(row1ZW) : "r"(baseZero), "r"(rowZ1Bits));
	register float w __asm__("$f1") = ysy * sinZ;
	{ register s128 w __asm__("vf0"); work.matrix[3] = w; }
	register float negZ __asm__("$f2") = -cosZ;
	work.trig[0] = sinZ;
	xsy = cosZ * xsy;
	cosX *= cosZ;
	s128 last;
	last = *(volatile s128 *)&work.matrix[3];
	ysy *= cosZ;
	cosZ = cosY * cosZ;
	cosY *= sinZ;
	register s32 rowZ2Bits __asm__("$9");
	FLOAT_BITS_ORDERED(rowZ2Bits, rowZ2);
	register s128 row2ZW __asm__("$6");
	MMI_ASM("pextlw %0, %1, %2" : "=r"(row2ZW) : "r"(baseZero), "r"(rowZ2Bits));
	negZ *= sinX;
	register s32 row0Y __asm__("$10");
	FLOAT_BITS_ORDERED(row0Y, cosY);
	register s32 row0X __asm__("$11");
	FLOAT_BITS_ORDERED(row0X, cosZ);
	xsy -= v;
	register s128 row0XY __asm__("$2");
	row0XY = wordsMergeLow(row0Y, row0X);
	cosX += u;
	register s128 row0 __asm__("$3");
	MMI_ASM("pcpyld %0, %1, %2" : "=r"(row0) : "r"(row0ZW), "r"(row0XY));
	sinX *= sinZ;
	s128 v0;
	v0 = row0;
	negZ += w;
	accMulX(v0, d0);
	register s32 row1Y __asm__("$8");
	FLOAT_BITS_ORDERED(row1Y, cosX);
	ysy += sinX;
	work.matrix[0] = v0;
	register s32 row1X __asm__("$11");
	FLOAT_BITS_ORDERED(row1X, xsy);
	register s128 row1XY __asm__("$3");
	row1XY = wordsMergeLow(row1Y, row1X);
	s128 row1;
	MMI_ASM("pcpyld %0, %1, %2" : "=r"(row1) : "r"(row1ZW), "r"(row1XY));
	s128 v1;
	v1 = row1;
	register s32 row2Y __asm__("$3");
	FLOAT_BITS_ORDERED(row2Y, negZ);
	register s32 row2X __asm__("$7");
	row2X = floatBits(ysy);
	accMaddY(v1, d0);
	register s128 row2XY __asm__("$2");
	row2XY = wordsMergeLow(row2Y, row2X);
	work.matrix[1] = v1;
	register s128 row2 __asm__("$8");
	MMI_ASM("pcpyld %0, %1, %2" : "=r"(row2) : "r"(row2ZW), "r"(row2XY));
	s128 v2;
	v2 = row2;
	accMaddZ(v2, d0);
	work.matrix[2] = v2;
	d0 = accMaddW(last, d0);
	accMulX(v0, d1);
	work.matrix[0] = d0;
	accMaddY(v1, d1);
	accMaddZ(v2, d1);
	d1 = accMaddW(last, d1);
	accMulX(v0, d2);
	work.matrix[1] = d1;
	accMaddY(v1, d2);
	accMaddZ(v2, d2);
	d2 = accMaddW(last, d2);
	accMulX(v0, dLast);
	work.matrix[2] = d2;
	accMaddY(v1, dLast);
	accMaddZ(v2, dLast);
	last = accMaddW(last, dLast);
	work.matrix[3] = last;
	DecomposeMtx4ToAng(matrix, ({
						   union {
							   vec4f *v;
							   float i;
						   } u;
						   u.i = out;
						   u.v;
					   }));
}


static inline s128 turn3DTransform(mtx4 *src, vec4 *vec)
{
	register mtx4 *m __asm__("$3") = src;
	register s128 input __asm__("vf3") = vec->v;
	register s128 a __asm__("vf2") = m->m_v0.v;
	register s128 col __asm__("vf1");
	VU0_OP("vmulax.xyzw ACC, %0, %2x\n\t"
		"lqc2 %1, 0x10(%3)\n\t"
		"vmadday.xyzw ACC, %1, %2y\n\t"
		"lqc2 %0, 0x20(%3)\n\t"
		"lqc2 %1, 0x30(%3)\n\t"
		"vmaddaz.xyzw ACC, %0, %2z\n\t"
		"vmaddw.xyzw %0, %1, %2w"
	: "+&j"(a), "=&j"(col) : "j"(input), "r"(m), "m"(m->m_v1.v), "m"(m->m_v2.v), "m"(m->m_v3.v));
	return a;
}

GAME_SECTION(Turn3D) void Turn3D(Hero *hero, float gain, float damp, float limit, s32 turnDir)
{
	float rotZ;
	float zero;
	register s128 bits __asm__("$0");
	zero = vecLowFloat(bits);
	vec4 saved[1];
	s128 out = turn3DTransform(&hero->invMtx, &hero->turn.idealVec);
	register s128 raw __asm__("$2");
	raw = out;
	s128 y;
	float yy;
	float xx;
	MMI_OP("prot3w %0, %3\n\tmtc1 %0, %1\n\tmtc1 %3, %2" : "=&r"(y), "=f"(yy), "=f"(xx) : "r"(raw));
	saved[0].v = raw;
	float angle = FastArcTan(xx, yy);
	rotZ = zero;
	hero->turn.diff = AccelDeltAng(rotZ, angle, hero->turn.speed, gain,damp,limit,turnDir);
	Turn3D_XYZ(hero, zero, zero, rotZ);
}

GAME_SECTION(Turn) void Turn(Hero *hero, float gain, float damp, float limit, s32 turnDir)
{
	if (hero->state != 63 && hero->fps.active && (hero->firing || PadRingBitsOn(0x28, 2, 0, hero->pPad)) && hero->gadgets[0].id != 1) {
		gain = gain >? (NtscPalAccelAdjuster * 0.2f * hero->heroSpeedAdjuster);
		limit = limit >? (NtscPalSpeedPerSecAdjuster * 52.35988f * hero->heroSpeedAdjuster);
	}
	if (hero->gravityType) Turn3D(hero, gain, damp, limit, turnDir);
	else hero->turn.diff = AccelDeltAng(hero->rot.z, hero->turn.ideal, hero->turn.speed, gain, damp, limit, turnDir);
}

void GunTurnWalk(Hero *) __asm__("GunTurnWalk");

GAME_SECTION(GunTurnWalk) void GunTurnWalk(Hero *hero)
{
	float strength = hero->stickStrength;
	float accel, speed;
	if (strength == 1.0f) {
		accel = NtscPalAccelAdjuster * 0.022f * hero->heroSpeedAdjuster;
	} else {
		accel = NtscPalAccelAdjuster * 0.02f * hero->heroSpeedAdjuster * strength;
		accel = accel <? (NtscPalAccelAdjuster * 0.022f * hero->heroSpeedAdjuster);
		accel = accel >? (NtscPalAccelAdjuster * 0.01f * hero->heroSpeedAdjuster);
	}
	if (hero->stickStrength == 1.0f) {
		speed = NtscPalSpeedPerSecAdjuster * 5.5850534f * hero->heroSpeedAdjuster;
	} else {
		speed = NtscPalSpeedPerSecAdjuster * 3.8397243f * hero->heroSpeedAdjuster * strength;
		speed = speed <? (NtscPalSpeedPerSecAdjuster * 5.5850534f * hero->heroSpeedAdjuster);
		speed = speed >? (NtscPalSpeedPerSecAdjuster * 1.9198622f * hero->heroSpeedAdjuster);
	}
	float decel = NtscPalAccelAdjuster * 0.27f * hero->heroSpeedAdjuster;
	if (hero->walk.qturning) {
		accel = NtscPalAccelAdjuster * 0.035f * hero->heroSpeedAdjuster;
		speed = NtscPalSpeedPerSecAdjuster * 11.693706f * hero->heroSpeedAdjuster;
	}
	register s32 id __asm__("$3") = -1;
	if (hero->gadgets[0].state == 2)
		id = hero->gadgets[0].id;
	if (id == 2 && hero->firing && !hero->walk.qturning) {
		if (strength > 0.95f) {
			accel = NtscPalAccelAdjuster * 0.017f * hero->heroSpeedAdjuster;
			decel = NtscPalAccelAdjuster * 0.18f * hero->heroSpeedAdjuster;
			speed = NtscPalSpeedPerSecAdjuster * 8.726646f * hero->heroSpeedAdjuster;
		} else {
			accel = NtscPalAccelAdjuster * 0.009f * hero->heroSpeedAdjuster * strength;
			decel = NtscPalAccelAdjuster * 0.15f * hero->heroSpeedAdjuster;
			speed = NtscPalSpeedPerSecAdjuster * 4.712389f * hero->heroSpeedAdjuster * strength;
		}
	}
	Turn(hero, accel, decel, speed, 0);
}

GAME_SECTION(ThrustModeAccel) void ThrustModeAccel(Hero *hero, float accel, float decel)
{
	if (hero->thrust.actual < hero->thrust.ideal) Delt(hero->thrust.actual, hero->thrust.ideal, accel);
	else Delt(hero->thrust.actual, hero->thrust.ideal, decel);
}

void ThrustToMotion(Hero *, float) __asm__("ThrustToMotion");

GAME_SECTION(ThrustToMotion) void ThrustToMotion(Hero *hero, float idealRotZ)
{
	float rotZ = hero->rot.z;
	if (idealRotZ <= 3.1415927f) rotZ = idealRotZ;
	float thrust = hero->thrust.actual;
	s128 result;
	if (hero->gravityType) {
		vec4 saved[1];
		float angle = 0.0f;
		s32 w = fastZeroOrdered();
		s32 z = fastZeroOrdered();
		register s128 zw __asm__("$3");
		zw = wordsMergeLowNewFree(w, z);
		s32 radians = floatBits(angle);
		register s128 a __asm__("vf1") = hero->mtx.m_v0.v;
		s128 vu;
		vu = vecFromBits(radians);
		mtx4 *m = &hero->mtx;
		register s128 trig __asm__("$5");
		trig = vecSinCos(vu);
		s128 co;
		co = wordsYzxFree(trig);
		register float sine __asm__("$f2");
		VEC_LOW_ORDERED(sine, trig);
		register float cosine __asm__("$f3") = vecLowFloat(co);
		register float y __asm__("$f1") = sine * thrust;
		float x = cosine * thrust;
		((float *)saved)[0] = sine;
		((float *)saved)[1] = cosine;
		register s32 by __asm__("$7");
		FLOAT_BITS_REG(by, y);
		register s32 bx __asm__("$8") = floatBits(x);
		register s128 xy __asm__("$2");
		MMI_ASM("pextlw %0, %1, %2" : "=r"(xy) : "r"(by), "r"(bx));
		register s128 c __asm__("vf4") = m->m_v2.v;
		zw = wordsJoinLow(zw, xy);
		register s128 polar __asm__("vf3");
		polar = zw;
		register s128 dir __asm__("vf2");
		VU0_ASM("vmove.xyz %0, %1" : "=j"(dir) : "j"(polar));
		register s128 b __asm__("vf3") = m->m_v1.v;
		s128 acc;
		VU0_ASM("vmulax.xyzw ACC, %1, %2x" : "=j"(acc) : "j"(a), "j"(dir));
		acc = accMaddY(acc, b, dir);
		register s128 d __asm__("vf1") = m->m_v3.v;
		acc = accMaddZ(acc, c, dir);
		d = accMaddWRow(d, dir, acc);
		saved[0].v = d;
		result = d;
	} else {
		result = MU.GetVectorSphere(thrust, rotZ, hero->ground.pitchSlope);
	}
	hero->move.behavior.v = result;
}

void ThrustToMotion(Hero *, vec4 &) __asm__("ThrustToMotion___dupe2");

GAME_SECTION(ThrustToMotion___dupe2) void ThrustToMotion(Hero *hero, vec4 &idealVec)
{
	vec4 work[2];
	s128 sum;
	s128 vec;
	s128 factor;
	register s128 input __asm__("vf5") = idealVec.v;
	vec = input;
	sum = vecOneFree();
	float force = hero->thrust.actual;
	s32 bits = floatBits(force);
	factor = vecFromBits(bits);
	register s128 prod __asm__("vf2");
	register s128 accLength __asm__("vf6");
	prod = vecSquareNewFree(vec);
	accLength = accSum2Free(prod);
	VU0_ASM("vmaddz.x %0, %0, %1z" : "+j"(sum) : "j"(prod), "j"(accLength));
	qRsqrt(factor, sum);
	s64 result;
	result = sum;
	work[0].v = sum;
	if (result) {
		vec = qWaitScale3(input);
		hero->move.behavior.v = vec;
	} else {
		vec = vecClear3Free(vec);
		hero->move.behavior.v = vec;
	}
}

void WallSloopMotion(Hero *) __asm__("WallSloopMotion");

static inline s32 wallSloopMotionCheck(Hero *hero)
{
	s32 result = 0;
	if (hero->ground.offGood && hero->ground.dist < 0.15f) {
		register s128 bits __asm__("$0");
		register float zero __asm__("$f1");
		VEC_LOW_ORDERED(zero, bits);
		if (((vec4f *)&hero->move.actual)->z > zero && hero->coll.contact && ((vec4f *)&hero->coll.normal)->z > zero)
			result = 1;
	}
	return result;
}

GAME_SECTION(WallSloopMotion) void WallSloopMotion(Hero *hero)
{
	s128 tmp[2];
	vec4 normal;
	if (!(u8)(wallSloopMotionCheck(hero))) return;

	// Measure the wall angle from the horizontal length and vertical component.
	s128 n = hero->coll.normal.v;
	register s128 sq __asm__("vf2");
	sq = vecSquare(n);
	sq = vecSum2(sq);
	s128 raw;
	raw = n;
	qSqrt(sq);
	s128 z;
	z = wordsZFirst(raw);
	float nz;
	tmp[0] = sq;
	nz = vecLowFloat(z);
	n = qWaitRead();
	s128 xy;
	xy = vecToGprFree(n);
	float mag;
	mag = vecLowFloatOrdered(xy);
	tmp[1] = n;
	if (FastArcTan(nz, mag) >= 0.87266463f) {
		register s128 src __asm__("vf4") = hero->coll.normal.v;
		s32 bits = fastZero();
		s128 sum;
		sum = vecFromBits(bits);
		vec4 *p = &normal;
		s128 v;
		v = src;
		v = vecSetZ(v, sum);
		normal.v = src;
		s128 prod;
		prod = vecSquare(v);
		sum = vecOne();
		accSum2(prod);
		normal.v = v;
		sum = accAddZ(sum, prod);
		s64 len;
		len = vecBits(sum);
		tmp[0] = sum;
		qInvSqrt(sum);
		if (len) {
			qWait();
			s128 unit = p->v;
			unit = qScale3Free(unit);
			p->v = unit;
		} else {
			s128 zero;
			zero = vecZero3Free();
			tmp[1] = zero;
			normal.v = zero;
		}

		// Remove motion into the wall before applying the downward acceleration.
		s128 move = hero->move.behavior.v;
		float mx;
		mx = vecLowFloat(move);
		float neg = -mx;
		s128 plane = normal.v;
		register s128 py __asm__("$3");
		py = wordsYzx(plane);
		float ny;
		VEC_LOW_ORDERED(ny, py);
		float nx;
		nx = vecLowFloatOrdered(plane);
		s128 my;
		my = wordsYzx(move);
		float vy;
		vy = vecLowFloatOrdered(my);
		vy *= ny;
		float dot = neg * nx - vy;
		register s128 shift __asm__("vf2") = plane;
		register float compare __asm__("$f0") = 0.0f;
		if (dot > compare) {
			register s32 rawDot __asm__("$3");
			FLOAT_BITS_ORDERED(rawDot, dot);
			register s32 dotBits __asm__("$2") = rawDot;
			float speed = hero->heroSpeedAdjuster;
			register s128 factor __asm__("vf1");
			VU0_OP("qmtc2.ni %1, %0" : "=j"(factor) : "r"(dotBits));
			register float force __asm__("$f2") = 54.0f;
			VU0_OP("vmulx.xyz %0, %0, %1x" : "+j"(shift) : "j"(factor));

			factor = move;
			factor = vecAdd3(factor, shift);
			((volatile vec4 &)normal).v = shift;
			hero->move.behavior.v = factor;
			float accel = (*(volatile float *)&NtscPalAccelPerSecAdjuster) * force * speed;
			register s32 rawDrop __asm__("$3") = floatBits(accel + accel);
			register s32 dropBits __asm__("$2") = rawDrop;
			VU0_ASM("qmtc2.ni %1, %0" : "=j"(shift) : "r"(dropBits));
			factor = vecSubZ(factor, shift);
			hero->move.behavior.v = factor;
		}
	}
}

extern s32 worldUpdateTime;
extern u8 D_220BA8;
void KneeBumpMotion(Hero *, s32) __asm__("KneeBumpMotion");
GAME_SECTION(KneeBumpMotion) void KneeBumpMotion(Hero *hero, s32 force)
{
	vec4 work[9];
	float speed = RelativeXYComponent(hero, hero->move.behavior);
	if (speed < NtscPalSpeedPerSecAdjuster * 0.1f * hero->heroSpeedAdjuster) return;
	if (!hero->isLocal && D_220BA8 && (hero->mpIndex & 7) != (worldUpdateTime & 7) && hero->bSphereVis < 0 && !hero->attack.pGunPointMoby) return;
	float height = 0.37f;
	float dist = 0.5f;
	if ((u32)(hero->stateType - 17) < 2) {
		height = 0.0f;
		dist = 0.7f;
	}

	register s32 y __asm__("$5") = fastZeroOrdered();
	register s32 x __asm__("$3") = fastZeroOrdered();
	s128 xy;
	MMI_ASM("pextlw %0, %1, %2" : "=r"(xy) : "r"(y), "r"(x));
	float ratio = 0.3f;
	register s32 w __asm__("$3") = 0;
	register s32 z __asm__("$5");
	FLOAT_BITS_ORDERED(z,height);
	register s128 zw __asm__("$2");
	MMI_ASM("pextlw %0, %1, %2" : "=r"(zw) : "r"(w), "r"(z));
	ratio = height * ratio;
	register s128 upper __asm__("$7");
	upper = wordsJoinLow(zw, xy);
	mtx4 *m = &hero->mtx;
	s128 high;
	VU0_ASM("qmtc2.ni %1, %0" : "=j"(high) : "r"(upper));
	register s32 w2 __asm__("$8") = 0;
	work[6].v = high;
	register s32 lowBits __asm__("$7");
	FLOAT_BITS_ORDERED(lowBits,ratio);
	MMI_ASM("pextlw %0, %1, %2" : "=r"(zw) : "r"(w2), "r"(lowBits));
	s128 axis = hero->mtx.m_v0.v;
	register s128 lower __asm__("$8");
	lower = wordsJoinLow(zw, xy);
	register s128 a __asm__("vf1");
	VU0_ASM("lqc2 %0, 0x10(%1)" : "=j"(a) : "r"(m), "m"(m->m_v1.v));
	accMulX(axis, high);
	register s128 b __asm__("vf3");
	b = m->m_v2.v;
	accMaddY(a, high);
	a = m->m_v3.v;
	accMaddZ(b, high);
	a = accMaddWRow(a, high);
	register s128 low __asm__("vf3") = lower;
	work[0].v = a;
	accMulX(axis, low);
	work[6].v = a;
	register s128 pos __asm__("vf5") = hero->pos.v;
	a = vecAdd3(a, pos);
	vecStore(work[4].v, low);
	work[6].v = a;
	high = m->m_v1.v;
	register s128 c __asm__("vf4");
	c = m->m_v2.v;
	accMaddY(high, low);
	a = m->m_v3.v;
	VU0_ASM("vmaddaz.xyzw ACC, %0, %1z" : : "j"(c), "j"(low));
	a = accMaddWRow(a, low);
	work[4].v = a;
	work[0].v = a;
	VU0_ASM("vadd.xyz %0, %0, %1" : "+j"(a) : "j"(pos));
	work[4].v = a;
	vec4 *end;
	if (!force) {
		a = hero->move.behavior.v;
		a = vecSquare(a);
		a = vecSum2(a);
		qSqrt(a);
		work[1].v = a;
		VU0_ASM("vwaitq\n\tvaddq.x %0, vf0, Q" : "=j"(a));
		float cutoff = 0.01f;
		s128 len;
		len = a;
		float mag = vecLowFloat(len);
		work[2].v = a;
		if (!(mag < cutoff)) goto moving;
	}
	{
		register s128 src __asm__("vf5");
		src = axis;
		s128 ones;
		ones = vecOne();
		s32 amount;
		FLOAT_BITS_ORDERED(amount,dist);
		work[8].v = ones;
		s128 mag;
		register s128 direction __asm__("vf4");
		direction = src;
		mag = vecFromBits(amount);
		register s128 squared __asm__("vf2");
		VU0_ASM("vmul.xyzw %0, %1, %1" : "=j"(squared) : "j"(direction));
		accSum2(squared);
		ones = accAddZ(ones, squared);
		qRsqrt(mag, ones);
		s64 length;
		length = vecBits(ones);
		work[0].v = ones;
		if (length) {
			direction = qWaitScale3(src);
			src = hero->mtx.m_v0.v;
		} else {
			direction = vecZero3();
			src = hero->mtx.m_v0.v;
		}
		float farther = 1.4f;
		register s128 unit __asm__("vf2") = work[8].v;
		register s128 dir __asm__("vf3");
		dir = vecCopy(src);
		farther = dist * farther;
		a = vecSquareNew(dir);
		s128 factor;
		FLOAT_BITS_ORDERED(factor,farther);
		accSum2(a);
		work[3].v = direction;
		a = accAddZSelf(a, unit);
		unit = factor;
		work[0].v = a;
		VU0_ASM("vrsqrt Q, %0x, %1x" : : "j"(unit), "j"(a));
		length = vecBits(a);
		if (length) {
			dir = qWaitScale3(src);
			work[5].v = dir;
		} else {
			dir = vecZero3();
			work[5].v = dir;
		}
		end = &work[3];
		goto probe;
	}
moving:
	{
		vec4 *dest = &work[3];
		register float addr __asm__("$18")=({union { /* 0x00 */ vec4 *p; /* 0x00 */ float i; } u; u.p=dest;u.i;});
		ScaleRelativeZ(hero, *dest, hero->move.behavior, 0.0f);
		end = ({union { /* 0x00 */ vec4 *p; /* 0x00 */ float i; } u; u.i=addr;u.p;});
		s128 src = work[3].v;
		s128 ones;
		ones = vecOne();
		s32 amount;
		FLOAT_BITS_ORDERED(amount,dist);
		work[8].v = ones;
		s128 mag;
		register s128 direction __asm__("vf4");
		mag = vecFromBits(amount);
		direction = src;
		register s128 squared __asm__("vf2");
		VU0_ASM("vmul.xyzw %0, %1, %1" : "=j"(squared) : "j"(direction));
		accSum2(squared);
		ones = accAddZ(ones, squared);
		qRsqrt(mag, ones);
		s64 length;
		length = vecBits(ones);
		work[0].v = ones;
		if (length) {
			direction = qWaitScale3(src);
		} else {
			direction = vecZero3();
		}
		register float longScale __asm__("$2") = 1.4f;
		work[3].v = direction;
		VU0_ASM("qmtc2.ni %1, %0" : "=j"(mag) : "r"(longScale));
		direction = vecScale3(direction, mag);
		work[5].v = direction;
	}
probe:
	s128 nearEnd = work[3].v;
	s32 hotspot = -1;
	s128 farEnd;
	farEnd = vecLoad(work[5].v);
	vec4 *from=&work[4];
	s128 top;
	top = vecLoad(work[6].v);
	vec4 *to=&work[5];
	register s128 bottom __asm__("vf1") = work[4].v;
	nearEnd = vecAdd3(nearEnd, top);
	MobyInstance *mob = hero->pMoby;
	VU0_ASM("vadd.xyz %0, %0, %1" : "+j"(farEnd) : "j"(bottom));
	work[3].v = nearEnd;
	work[5].v = farEnd;
	if (CollLine_Fix(from,to, 2, mob, 0) && CollOutput.poly > 0) hotspot = CollHotspot();
	float slope = 0.0f;
	if (CollLine_Fix(&work[6], end, 2, hero->pMoby, 0) && CollOutput.poly > 0) slope = Slope(hero,CollOutput.normal);
	if (slope >= 0.87266463f || hotspot == 8 || hotspot == 12) {
		COLLOUTPUT *coll = &CollOutput;
		hero->coll.pBumpMoby = coll->pMoby;
		vec4 *normal = &coll->normal;
		ScaleRelativeZ(hero,*normal,*normal,0.0f);
		s128 v = coll->normal.v;
		register vec4 *p __asm__("$3") = &work[7];
		register s128 sq __asm__("vf2");
		sq = vecSquare(v);
		accSum2(sq);
		work[7].v = v;
		v = work[8].v;
		sq = accAddZSelf(sq, v);
		s64 len;
		len = vecBits(sq);
		work[0].v = sq;
		qInvSqrt(sq);
		if (len) {
			qWait();
			s128 unit = p->v;
			unit = qScale3(unit);
			p->v = unit;
		} else {
			s128 zero;
			zero = vecZero3();
			work[1].v = zero;
			work[7].v = zero;
		}
		s128 norm = work[7].v;
		vec4 *push = &CollOutput.normal;
		float zero = 0.0f;
		normal->v = norm;
		register s128 n __asm__("vf2") = push->v;
		s128 movement = hero->move.behavior.v;
		VU0_ASM("vmul.xyzw %0, %1, %0" : "+j"(movement) : "j"(n));
		s128 ones = work[8].v;
		movement = vecSum3Self(movement, ones);
		s128 dot;
		dot = movement;
		float speed = vecLowFloatOrdered(dot);
		work[0].v = movement;
		if (speed < zero) {
			float neg;
			FLOAT_BITS_ORDERED(neg,-speed);
			register s32 bits __asm__("$2") = ({union { /* 0x00 */ float f; /* 0x00 */ s32 i; } u;u.f=neg;u.i;});
			VU0_ASM("qmtc2.ni %1, %0" : "=j"(movement) : "e"(bits));
			n = vecScale3(n, movement);
			push->v = n;
			movement = hero->move.behavior.v;
			movement = vecAdd3(movement, n);
			hero->move.behavior.v = movement;
		}
	}
}

extern s32 SphericalWorld;
void CollLineValidate(vec4 &, vec4 &) __asm__("CollLineValidate");
void GetGroundCollTestVecs(Hero *, vec4 &, vec4 &, float, float, s32) __asm__("GetGroundCollTestVecs");

GAME_SECTION(GetGroundCollTestVecs) void GetGroundCollTestVecs(Hero *hero, vec4 &top, vec4 &bot, float topHeight, float botHeight, s32 use3space)
{
	// Vector normalization scratch, shared by the top and bottom probes.
	s128 work[2];
	if (use3space) {
		s128 one;
		register s128 ofs __asm__("vf2");
		{
			register s128 vec __asm__("vf4");
			if (*(volatile s32 *)&SphericalWorld) {
				register s128 input __asm__("vf5") = hero->ground.gravity.v;
				register s128 factor __asm__("vf3");
				register s128 prod __asm__("vf2");
				register s128 sum __asm__("vf1");
				sum = vecOne();
				s32 bits;
				one = sum;
				bits = floatBits(-botHeight);
				vec = input;
				factor = vecFromBits(bits);
				VU0_OP("vmul.xyzw %0, %1, %1" : "=j"(prod) : "j"(vec));
				s128 acc;
				acc = accSum2Free(prod);
				VU0_ASM("vmaddz.x %0, %0, %1z" : "+j"(sum) : "j"(prod), "j"(acc));
				qRsqrt(factor, sum);
				s64 result;
				result = vecBits(sum);
				work[0] = sum;
				if (!result) goto zeroBottom;
				qWait();
				vec = input;
			} else {
				register s128 input __asm__("vf5") = hero->pMoby->rMtx.m_v2.v;
				register s128 factor __asm__("vf3");
				register s128 prod __asm__("vf1");
				register s128 sum __asm__("vf2");
				sum = vecOneFree();
				one = sum;
				s32 bits = floatBits(botHeight);
				factor = vecFromBits(bits);
				vec = input;
				VU0_OP("vmul.xyzw %0, %1, %1" : "=j"(prod) : "j"(vec));
				s128 acc;
				acc = accSum2Free(prod);
				VU0_ASM("vmaddz.x %0, %0, %1z" : "+j"(sum) : "j"(prod), "j"(acc));
				qRsqrt(factor, sum);
				s64 result;
				result = vecBits(sum);
				work[0] = sum;
				if (!result) goto zeroBottom;
				qWait();
				vec = input;
			}
			vec = qScale3Free(vec);
			ofs = vec;
			goto doneBottom;
		zeroBottom:
			vec = vecZero3Free();
			ofs = vec;
		doneBottom:
			s128 pos = hero->pos.v;
			pos = vecAdd3Free(pos, ofs);
			bot.v = pos;
		}
		{
			register s128 vec __asm__("vf3");
			if (*(volatile s32 *)&SphericalWorld) {
				s128 input = hero->ground.gravity.v;
				register s128 factor __asm__("vf2");
				register s128 prod __asm__("vf1");
				factor = vecFromFloat(-topHeight);
				vec = input;
				VU0_OP("vmul.xyzw %0, %1, %1" : "=j"(prod) : "j"(vec));
				s128 acc;
				acc = accSum2Free(prod);
				prod = accAddZSelf(prod, one, acc);
				qRsqrt(factor, prod);
				s64 result;
				result = vecBits(prod);
				work[0] = prod;
				if (!result) goto zeroTop;
				VU0_ASM("vwaitq" : : "j"(input));
				vec = input;
			} else {
				MobyInstance *moby = hero->pMoby;
				register s128 factor __asm__("vf2");
				register s128 prod __asm__("vf1");

				factor = vecFromFloatStrict(topHeight);
				register s128 input __asm__("vf4") = moby->rMtx.m_v2.v;
				vec = input;
				VU0_OP("vmul.xyzw %0, %1, %1" : "=j"(prod) : "j"(vec));
				s128 acc;
				acc = accSum2Free(prod);
				prod = accAddZSelf(prod, one, acc);
				VU0_ASM("vrsqrt Q, %1x, %0x" : : "j"(prod), "j"(factor));
				s64 result;
				result = vecBits(prod);
				work[0] = prod;
				if (!result) goto zeroTop;
				qWait();
				vec = input;
			}
			vec = qScale3Free(vec);
			ofs = vec;
			goto doneTop;
		zeroTop:
			vec = vecZero3Free();
			ofs = vec;
		doneTop:
			s128 pos = hero->pos.v;
			pos = vecAdd3Free(pos, ofs);
			top.v = pos;
		}
		CollLineValidate(top, bot);
	} else {
		register s128 pos __asm__("vf2") = hero->pos.v;
		register s32 b __asm__("$3");
		FLOAT_BITS_ORDERED(b, botHeight);
		s32 lo = b;
		register s32 t __asm__("$6") = floatBits(topHeight);
		s128 botPos;
		botPos = pos;
		register s32 zero __asm__("$3") = fastZero();
		register s128 factor __asm__("vf3");
		factor = vecFromBits(lo);
		register s32 hi __asm__("$4") = t;
		bot.v = pos;
		VU0_ASM("vaddx.z %0, %0, %1x" : "+j"(botPos) : "j"(factor) : "memory");
		bot.v = botPos;
		VU0_ASM("qmtc2.ni %1, %0" : "=j"(factor) : "r"(zero) : "memory");
		botPos = vecMaxZ(botPos, factor);
		bot.v = botPos;
		top.v = pos;
		VU0_ASM("qmtc2.ni %1, %0" : "=j"(botPos) : "r"(hi) : "memory");
		pos = vecAddZFree(pos, botPos);
		top.v = pos;
	}
}

extern s32 gIntelligentFrameRate;
extern u8 D_220BA7;
s32 CollSoundSurface() __asm__("CollSoundSurface");
float CollWaterHeight(s128, vec4 *) __asm__("CollWaterHeight");
s32 MB_isCrate(MobyInstance *) __asm__("MB_isCrate");
float MB_SphericalHeight(s128) __asm__("MB_SphericalHeight");
void GetHeroRelativeGroundAngs(Hero *, vec4 &, float *) __asm__("GetHeroRelativeGroundAngs");
void GetGroundInfo(Hero *, s32) __asm__("GetGroundInfo");

// The EE zero register supplies the gravity reset in the branch delay slot.
namespace
{
	register s128 hardwareZero __asm__("$0");
}

GAME_SECTION(GetGroundInfo) void GetGroundInfo(Hero *owner, s32 forceUpdate)
{
	register s32 saved __asm__("$18") = (s32)owner;
	Hero *hero = (Hero *)(s32)saved;

	union groundScratch {
		/* 0x00 */ volatile vec4 scratch[5];
		/* 0x00 */ float angle[5][4];
	};
	typedef struct groundWork {
		/* 0x00 */ groundScratch work;
		/* 0x50 */ vec4 top;
		/* 0x60 */ vec4 feet;
		/* 0x70 */ vec4 hitNormal;
		/* 0x80 */ vec4 upper;
		/* 0x90 */ vec4 lower;
		/* 0xa0 */ vec4 footHit;
		/* 0xb0 */ vec4 normal;
		/* 0xc0 */ volatile vec4 ones;
		/* 0xd0 */ volatile vec4 zeros;
		/* 0xe0 */ volatile vec4 dotUnit;
	} groundWork_t;
	groundWork_t ws;
	if (g_gameType == 1 && !forceUpdate &&
	    (!hero->isLocal || hero->ground.pitchSlope > -0.1f || gIntelligentFrameRate == 30)) {
		if (hero->mpIndex % 2 == worldUpdateTime % 2 &&
		    (hero->state != HERO_STATE_WALK || hero->stickStrength > 0.5f) && hero->state != HERO_STATE_SKID &&
		    hero->gravityType != 1 && (hero->bSphereVis != -1 || !D_220BA7))
			return;
	}
	if (!g_gameType && !forceUpdate && hero->ground.pitchSlope > -0.1f &&
	    hero->mpIndex % 2 == worldUpdateTime % 2 &&
	    (hero->state != HERO_STATE_WALK || hero->stickStrength > 0.5f) && hero->state != HERO_STATE_SKID &&
	    hero->gravityType != 1 && !hero->ground.pMoby)
		return;
	s32 good = hero->ground.offGood;
	s128 up;
	up = vecUnitX();
	register s32 any __asm__("$3") = hero->ground.offAny;
	register s32 uw __asm__("$4") = *(volatile s32 *)&hero->ground.underWater;
	float ng = good;
	float adj = hero->heroSpeedAdjuster;
	register float na __asm__("$f1") = any;
	float dist = 32.f;

	ng += adj;
	*(volatile float *)&hero->ground.dist = dist;
	na += adj;
	hero->ground.normal.v = up;
	VU0_ASM("sqc2 %1,%0" : "=m"(ws.work.scratch[0].v) : "j"(up));
	s32 newGood = (s32)ng;
	hero->ground.slope = 0;
	s32 newAny = (s32)na;
	hero->ground.height = 0;
	MMI_ASM("sq $0,%0" : "=m"(hero->ground.point.v));
	hero->ground.offGood = newGood;
	hero->ground.offAny = newAny;
	hero->ground.stickLanding = 0;
	hero->ground.pMoby = 0;
	if (uw)
		hero->ground.underWater = uw + adj;
	float radius = hero->coll.radius;
	s32 mp = 1;
	float scale = 2.2f;
	s32 fall = HERO_TYPE_FALL;
	s32 state = hero->stateType;
	register float upCheck __asm__("$f20") = radius * scale;
	if (state == fall) {
		scale = 2.9f;
		upCheck = radius * scale;
	}
	if (g_gameType != mp && IsSwimming(hero))
		upCheck = 0;
	register s32 online __asm__("$22") = 1;
	float downLine = g_gameType == online ? -20.f : -48.f;
	GetGroundCollTestVecs(hero, ws.top, ws.feet, upCheck, downLine, 1);
	if (!CollLine_Fix(&ws.top, &ws.feet, 2, hero->pMoby, 0))
		goto finishGround;
	hero->hotspots.groundType = CollSoundSurface();
	{
		COLLOUTPUT *output = &CollOutput;
		if (output->pMoby)
			hero->hotspots.groundType = 0;
		s32 index = CollHotspot();
		register s32 high __asm__("$3") = (s32)((u32)index << 16);
		register s32 surfaceValue __asm__("$16") = high >> 16;
		s64 hotspot = surfaceValue;
		hero->hotspots.index = index;
		if (!hotspot) {
			float surface = CollWaterHeight(output->ip.v, &hero->ground.waterNormal);
			float bodyZ = ((vec4f *)&hero->pos)->z;
			*(volatile float *)&hero->ground.waterHeight = surface;
			s32 submerged;
			register float bits __asm__("$2") = bodyZ < surface ? (
			                                                          {
				                                                          union {
					                                                          float f;
					                                                          s32 i;
				                                                          } u;
				                                                          u.i = 1;
				                                                          u.f;
			                                                          })
			                                                    : 0.f;
			submerged = ({
				union {
					float f;
					s32 i;
				} u;
				u.f = bits;
				u.i;
			});
			if ((u8)submerged) {
				s32 count = hero->ground.underWater;
				if (count <= hotspot)
					count = online;
				hero->ground.underWater = count;
			}
			if (!CollLine_Fix(&ws.top, &ws.feet, 0x24, hero->pMoby, 0))
				goto finishGround;
			hero->hotspots.groundType = CollSoundSurface();
		}
	}
	// Trace again just below the water or quicksand surface.
	if (hero->hotspots.index == 13) {
		vec4 *point = &CollOutput.ip;
		s128 t = ws.top.v;
		MobyInstance *skip = hero->pMoby;
		float gap = 0.01f;
		register float level __asm__("$f0") = ((vec4f *)point)->z;
		hero->ground.waterHeight = level;
		register vec4 *from __asm__("$4") = &ws.top;
		register float height __asm__("$f0") = ((vec4f *)point)->z;
		register vec4 *to __asm__("$5") = &ws.feet;
		s32 mask;
		s32 flags;
		asm("sub.s %0,%0,%3\n\taddiu %1,$0,4\n\tdaddu %2,$0,$0"
		    : "+f"(height), "=r"(mask), "=r"(flags) : "f"(gap));
		register s32 raw __asm__("$3");
		raw = floatBits(height);
		register s64 bits __asm__("$2") = raw;
		register s128 delta __asm__("vf2");
		VU0_OP("qmtc2.ni %1,%0" : "=j"(delta) : "r"(bits));
		t = vecSetZFree(t, delta);
		ws.top.v = t;
		if (!CollLine_Fix(from, to, mask, skip, flags))
			goto finishGround;
	}
	if (hero->hotspots.index == 3) {
		vec4 *point = &CollOutput.ip;
		s128 t = ws.top.v;
		MobyInstance *skip = hero->pMoby;
		float gap = 0.01f;
		register float level __asm__("$f0") = ((vec4f *)point)->z;
		hero->ground.quicksandHeight = level;
		register vec4 *from __asm__("$4") = &ws.top;
		register float height __asm__("$f0") = ((vec4f *)point)->z;
		register vec4 *to __asm__("$5") = &ws.feet;
		s32 mask;
		s32 flags;
		asm("sub.s %0,%0,%3\n\taddiu %1,$0,4\n\tdaddu %2,$0,$0"
		    : "+f"(height), "=r"(mask), "=r"(flags) : "f"(gap));
		register s32 raw __asm__("$3");
		raw = floatBits(height);
		register s64 bits __asm__("$2") = raw;
		register s128 delta __asm__("vf2");
		VU0_OP("qmtc2.ni %1,%0" : "=j"(delta) : "r"(bits));
		t = vecSetZFree(t, delta);
		ws.top.v = t;
		if (!CollLine_Fix(from, to, mask, skip, flags))
			goto finishGround;
	}
	{
		s32 surface = hero->hotspots.index;
		s32 sticky = 1;
		if (surface != 11) {
			if (surface == sticky && hero->state == HERO_STATE_LAVA_DEATH)
				goto finishGround;
			if (surface != 4)
				goto solid;
		}
		{
			vec4 *ip = &CollOutput.ip;
			hero->ground.quicksandHeight = ((volatile vec4f *)ip)->z;
			goto finishGround;
		}
	solid:
		if (CollOutput.pMoby) {
			if (MB_isCrate(CollOutput.pMoby))
				hero->ground.stickLanding = sticky;
			TargetVars *target = MB_getTargetVars(CollOutput.pMoby);
			if (target && (target->flags & 8))
				hero->ground.stickLanding = sticky;
			TrackVars *track = MB_getTrackVars(CollOutput.pMoby);
			if (track && (track->flags & 8)) {
				s32 flag = 1;
				hero->ground.stickLanding = flag;
			}
		}
	}
	{
		register COLLOUTPUT *contact __asm__("$4") = &CollOutput;
		if (contact->poly > 0) {
			hero->ground.point.v = contact->ip.v;
			hero->ground.height = ((vec4f *)&contact->ip)->z;
			s32 sphere = *(volatile s32 *)&SphericalWorld;
			if (sphere)
				hero->ground.height = MB_SphericalHeight(contact->ip.v);
			s128 p = hero->ground.point.v;
			register s128 unit __asm__("vf2");
			unit = vecOne();
			s128 d = hero->pos.v;
			d = vecSub3(d, p);
			d = vecSquare(d);
			unit = vecSum3(unit, d);
			qSqrt(unit);
			ws.work.scratch[1].v = unit;
			qWait();
			d = qRead();
			unit = vecOne();
			s32 result;
			result = vecBitsFree(d);
			vec4 *normalPtr = &ws.hitNormal;
			*(s32 *)&hero->ground.dist = result;
			register COLLOUTPUT *output __asm__("$2") = &CollOutput;
			MobyInstance *hit = output->pMoby;
			ws.dotUnit.v = unit;
			ws.work.scratch[2].v = d;
			hero->ground.pMoby = hit;
			d = output->normal.v;
			p = vecSquare(d);
			unit = vecSum3(unit, p);
			ws.hitNormal.v = d;
			s64 valid;
			valid = vecBits(unit);
			ws.work.scratch[0].v = unit;
			qInvSqrt(unit);
			if (valid) {
				qWait();
				d = normalPtr->v;
				d = qScale3(d);
				normalPtr->v = d;
			} else {
				d = vecZero3();
				ws.work.scratch[1].v = d;
				ws.hitNormal.v = d;
			}
			s128 n = ws.hitNormal.v;
			vec4 *push = &CollOutputPush[1];
			Hero *hp = hero;
			hero->ground.normal.v = n;
			hero->ground.slope = Slope(hp, *push);
			s128 raw;
			raw = vecLoadGpr(push->v);
			register s128 y __asm__("$3");
			MMI_ASM("prot3w %0,%1" : "=r"(y) : "r"(raw));
			float ny = vecLowFloatOrdered(y);
			float nx = vecLowFloatOrdered(raw);
			float angle = FastArcTan(nx, ny);
			p = hero->pos.v;
			d = hero->ground.point.v;
			unit = hero->ground.normal.v;
			d = vecSub3(d, p);
			hero->ground.angz = angle;
			VU0_ASM("vmul.xyzw %0,%0,%1" : "+j"(d) : "j"(unit));
			accSum2(d);
			float zero = 0.f;
			unit = ws.dotUnit.v;
			d = accAddZSelf(d, unit);
			s128 proj;
			proj = d;
			float dot = vecLowFloatOrdered(proj);
			((vec4 *)ws.work.scratch)[0].v = d;
			if (dot > zero)
				hero->ground.dist = -hero->ground.dist;
			if (hero->ground.dist < 0.02f) {
				hero->ground.offAny = 0;
				if (hero->ground.slope <= 0.87266463f || hero->gravityType) {
					hero->ground.offGood = 0;
					hero->mobys.ground = ((COLLOUTPUT *)((char *)push - 0x40))->pMoby;
				}
			}
		}
	}
finishGround:
	float water = hero->ground.waterHeight;
	register float z __asm__("$f1") = ((vec4f *)&hero->pos)->z;
	s32 dry = water < z;
	if ((u8)dry)
		hero->ground.underWater = 0;
	if (hero->hotspots.index == 4 && !hero->ground.offGood)
		hero->ground.offGood += hero->heroSpeedAdjuster;
	if (hero->ground.offGood)
		hero->ground.onGood = 0;
	else {
		hero->ground.lastGoodPos.v = hero->ground.point.v;
		hero->ground.onGood += hero->heroSpeedAdjuster;
		if (!CheckStateHistory(hero, HERO_STATE_LAVA_JUMP, 120) || hero->timers.noDeathTimer)
			hero->quicksand.timesFallen = 0;
	}
	s128 gravity;
	gravity = hardwareZero;
	hero->ground.gravity.v = gravity;
	// Select world, magnetic or spherical gravity.
	switch (hero->gravityType) {
	case 0: {
		register float minus __asm__("$2") = -1.f;
		register s128 scale __asm__("vf2");
		VU0_ASM("qmtc2.ni %1,%0" : "=j"(scale) : "r"(minus));
		gravity = vecSetZ(gravity, scale);
		hero->ground.gravity.v = gravity;
		break;
	}
	case 1: {
		float zeroW = 0.f;
		vec4f *external = (vec4f *)&hero->ground.externalBootGrav;
		if (external->w != zeroW) {
			Delt(external->w, zeroW, 1.f);
			gravity = hero->ground.externalBootGrav.v;
			register float minus __asm__("$2") = -1.f;
			register s128 scale __asm__("vf2");
			VU0_ASM("qmtc2.ni %1,%0" : "=j"(scale) : "r"(minus));
			hero->ground.gravity.v = gravity;
			gravity = vecScale3(gravity, scale);
			hero->ground.normal.v = gravity;
		} else {
			gravity = hero->ground.normal.v;
			register float minus __asm__("$2") = -1.f;
			register s128 scale __asm__("vf2");
			VU0_ASM("qmtc2.ni %1,%0" : "=j"(scale) : "r"(minus));
			hero->ground.gravity.v = gravity;
			gravity = vecScale3(gravity, scale);
			hero->ground.gravity.v = gravity;
		}
		break;
	}
	case 2: {
		s128 raw = hero->sphereCenter.v;
		float origin = 0.f;
		register s128 upper __asm__("$3"), w __asm__("$2");
		upper = wordsJoinHigh(raw, raw);
		MMI_ASM("prot3w %0,%1" : "=r"(w) : "r"(upper));
		float radiusW = vecLowFloat(w);
		float sign = -1.f;
		if (radiusW > origin)
			sign = 1.f;
		gravity = hero->pos.v;
		s32 bits;
		FLOAT_BITS_ORDERED(bits, sign);
		register s128 center __asm__("vf3") = raw;
		register s128 len __asm__("vf2"), scale __asm__("vf4"), dir __asm__("vf5"), delta __asm__("vf6");
		len = vecOne();
		VU0_ASM("vsub.xyz %0,%0,%1" : "+j"(center) : "j"(gravity));
		scale = vecFromBits(bits);
		hero->ground.gravity.v = center;
		delta = center;
		dir = delta;
		VU0_ASM("vmul.xyzw %0,%1,%1" : "=j"(gravity) : "j"(dir));
		len = vecSum3(len, gravity);
		qRsqrt(scale, len);
		s64 nz;
		nz = vecBits(len);
		((vec4 *)ws.work.scratch)[0].v = len;
		if (nz) {
			qWait();
			dir = delta;
			dir = qScale3(dir);
		} else
			dir = vecZero3();
		hero->ground.gravity.v = dir;
		break;
	}
	}
	hero->ground.pitchSlope = 0;
	hero->ground.rollSlope = 0;
	hero->ground.rollSlopes[0] = 0;
	hero->ground.rollSlopes[1] = 0;
	hero->ground.pitchSlopes[0] = 0;
	hero->ground.pitchSlopes[1] = 0;
	hero->ground.feetHeights[0] = 0;
	hero->ground.feetHeights[1] = 0;
	if (!hero->isLocal && (hero->mpIndex & 7) != (worldUpdateTime & 7))
		return;
	if (!(hero->ground.dist < 0.25f))
		return;
	if (hero->stateType != HERO_TYPE_IDLE && hero->stateType != HERO_TYPE_CROUCH &&
	    hero->stateType != HERO_TYPE_BUSY && hero->stateType != HERO_TYPE_GET_HIT &&
	    !(hero->stateType == HERO_TYPE_JUMP && hero->jump.land_timer) && hero->stateType != HERO_TYPE_WALK)
		return;
	Hero *subject = hero;
	GetHeroRelativeGroundAngs(subject, hero->ground.normal, ws.work.angle[0]);
	const float limit = 0.785398163f;
	if (ws.work.angle[0][1] > -limit && ws.work.angle[0][1] < limit)
		hero->ground.pitchSlope = ws.work.angle[0][1];
	if (ws.work.angle[0][0] > -limit && ws.work.angle[0][0] < limit)
		hero->ground.rollSlope = ws.work.angle[0][0];
	s128 one, zero __asm__("vf2");
	one = vecOne();
	zero = vecZero3();
	((vec4 *)&ws.ones)->v = one;
	register float idx __asm__("$19") = 0.f;
	s32 i = ({
		union {
			float f;
			s32 i;
		} u;
		u.f = idx;
		u.i;
	});
	register float upperAddr __asm__("$22") = ({
		union {
			float f;
			vec4 *p;
		} u;
		u.p = &ws.upper;
		u.f;
	});
	vec4 *upper = ({
		union {
			float f;
			vec4 *p;
		} u;
		u.f = upperAddr;
		u.p;
	});
	register float lowerAddr __asm__("$21") = ({
		union {
			float f;
			vec4 *p;
		} u;
		u.p = &ws.lower;
		u.f;
	});
	vec4 *lower = ({
		union {
			float f;
			vec4 *p;
		} u;
		u.f = lowerAddr;
		u.p;
	});
	ws.zeros.v = zero;
	vec4 *ip = &CollOutput.ip;
	vec4 *np = &CollOutput.normal;
	register char *roll __asm__("$17") = (char *)&hero->ground + 0x70;
	float *foot = hero->ground.feetHeights;
	do {
		float side = 1.570796327f;
		if (i == 1)
			side = -side;

		GetHeroRelativePolarVector(hero, *upper, 0.2f, side, 0.45f, 1);
		GetHeroRelativePolarVector(hero, *lower, 0.2f, side, -0.45f, 1);
		if (CollLine_Fix(upper, lower, 0x22, hero->pMoby, 0)) {
			if (SphericalWorld) {
				float h = MB_SphericalHeight(ip->v);
				*foot = h - MB_SphericalHeight(hero->ground.point.v);
			} else {
				float base = hero->ground.height;
				float actual = ((vec4f *)ip)->z;
				*foot = actual - base;
			}
			if (fastAbs(*foot) > 0.4f)
				*foot = 0;
			s128 n = np->v;
			vec4 *hitNormal = &ws.footHit;
			register s128 len __asm__("vf2");
			len = vecSquare(n);
			accSum2(len);
			ws.footHit.v = n;
			n = ws.ones.v;
			len = accAddZSelf(len, n);
			s64 nz;
			nz = vecBits(len);
			ws.work.scratch[3].v = len;
			qInvSqrt(len);
			if (nz) {
				qWait();
				n = hitNormal->v;
				n = qScale3(n);
				hitNormal->v = n;
			} else {
				s128 empty = ((vec4 *)&ws.zeros)->v;
				ws.footHit.v = empty;
				ws.work.scratch[4].v = empty;
			}
			{
				s128 normalized = ws.footHit.v;
				ws.normal.v = normalized;
				Hero *subject = hero;
				vec4 *norm = &ws.normal;
				float *angles = ws.work.angle[1];
				GetHeroRelativeGroundAngs(subject, *norm, angles);
			}
			if (ws.work.angle[1][1] > -limit && ws.work.angle[1][1] < limit)
				*(float *)(roll - 8) = ws.work.angle[1][1];
			if (ws.work.angle[1][0] > -limit && ws.work.angle[1][0] < limit)
				*(float *)roll = ws.work.angle[1][0];
		} else {
			*foot = 0;
			*(float *)(roll - 8) = hero->ground.pitchSlope;
			*(float *)roll = hero->ground.rollSlope;
		}
		++i;
		roll += sizeof(float);
		++foot;
	} while (i < 2);
}

void ForwardThrust(Hero *, vec4 &, vec4 &, float) __asm__("ForwardThrust");
float ForwardComponent(Hero *, s128) __asm__("ForwardComponent");
GAME_SECTION(ForwardComponent) float ForwardComponent(Hero *hero, s128 v)
{
	typedef struct forwardFrame {
		/* 0x00 */ volatile vec4 dot;
		/* 0x10 */ vec4 forward;
		/* 0x20 */ vec4 saved;
	} forwardFrame_t;
	forwardFrame_t frame;
	register s128 initial __asm__("vf3");
	initial = vecFromBitsFree(v);
	s128 zero;
	MMI_OP("por %0, $0, $0" : "=r"(zero));
	frame.forward.v = zero;
	frame.saved.v = initial;
	ForwardThrust(hero, frame.forward, frame.forward, 1.0f);
	register s128 f __asm__("vf2") = frame.forward.v;
	register s128 sum __asm__("vf1");
	sum = vecOne();
	s128 product = frame.saved.v;
	product = vecMul4Free(product, f);
	sum = vecSum3Free(sum, product);
	float bits = vecLowFloat(sum);
	frame.dot.v = sum;
	return bits;
}

void ScaleMotion(Hero *, float) __asm__("ScaleMotion");
GAME_SECTION(ScaleMotion) void ScaleMotion(Hero *hero, float scale)
{
	float scaled = hero->thrust.actual * scale;
	s128 factor;
	// The EE zero register supplies the 64-bit zero for the scalar transfer.
	register long zero __asm__("$0");
	register s32 raw __asm__("$2");
	raw = floatBits(scale);
	register long bits __asm__("$2") = raw + zero;
	VU0_ASM("qmtc2.ni %1, %0" : "=j"(factor) : "e"(bits));
	s128 actual = hero->move.actual.v;
	register s128 behavior __asm__("vf4") = hero->move.actualFromBehavior.v;
	actual = vecScale3(actual, factor);
	s128 gravity = hero->move.actualFromBehaviorGrav.v;
	VU0_ASM("vmulx.xyz %0, %0, %1x" : "+j"(behavior) : "j"(factor));
	s128 movement = hero->move.behavior.v;
	gravity = vecScale3(gravity, factor);
	s128 taper = hero->move.taper.v;
	movement = vecScale3Free(movement, factor);
	taper = vecScale3Free(taper, factor);
	hero->thrust.actual = scaled;
	hero->move.actual.v = actual;
	hero->move.actualFromBehavior.v = behavior;
	hero->move.actualFromBehaviorGrav.v = gravity;
	vecStore(hero->move.behavior.v, movement);
	hero->move.taper.v = taper;
}

void JumpTranslation(Hero *, float) __asm__("JumpTranslation");
GAME_SECTION(JumpTranslation) void JumpTranslation(Hero *hero, float accel)
{
	vec4 work[7];
	s32 strafe;
	s32 mode = hero->gravityType;
	switch (mode) {
	case 0: {
		float angle = hero->turn.ideal;
		float thrust = hero->thrust.ideal;
		if (hero->stateType == HERO_TYPE_JUMP && hero->jump.minForwardThrust && hero->coll.contact)
			thrust = NtscPalSpeedPerSecAdjuster * 5.0f * hero->heroSpeedAdjuster;
		if (hero->ground.stickLanding && hero->state == HERO_STATE_DOUBLE_JUMP)
			thrust = thrust <? (NtscPalSpeedPerSecAdjuster * hero->heroSpeedAdjuster);
		register s128 angleBits __asm__("$5");
		FLOAT_BITS_ORDERED(angleBits, angle);
		s32 w = fastZeroOrdered();
		s32 z = fastZeroOrdered();
		register s128 zw __asm__("$3");
		zw = wordsMergeLowNewFree(w, z);
		s128 sc;
		sc = angleBits;
		register s128 target __asm__("vf2");
		target = work[3].v;
		register s128 pair __asm__("$5");
		pair = vecSinCos(sc);
		s128 motion = hero->move.behavior.v;
		s128 tmp;
		MMI_ASM("prot3w %0, %1" : "=r"(tmp) : "r"(pair));
		float sine = vecLowFloatOrdered(pair);
		float cosine = vecLowFloat(tmp);
		register float y __asm__("$f1") = sine * thrust;
		register float x __asm__("$f0") = cosine * thrust;
		((float *)work)[0] = sine;
		((float *)work)[1] = cosine;
		register s32 yBits __asm__("$6");
		FLOAT_BITS_REG(yBits, y);
		register s32 xBits __asm__("$7");
		FLOAT_BITS_REG(xBits, x);
		tmp = wordsMergeLow(yBits, xBits);
		zw = wordsJoinLowFree(zw, tmp);
		register s128 input __asm__("vf3");
		input = zw;
		VU0_ASM("vmove.xyz %0, %1" : "+j"(target) : "j"(input));
		input = target;
		input = vecCopyZ(input, motion);
		work[3].v = target;
		motion = vecMul4(motion, input);
		target = vecSquare(input);
		motion = vecSum2(motion);
		target = vecSum2(target);
		tmp = motion;
		register float dot __asm__("$f0") = vecLowFloatOrdered(tmp);
		qSqrt(target);
		register float neg __asm__("$f2") = -dot;
		work[3].v = input;
		work[0].v = motion;
		work[1].v = target;
		qWait();
		motion = hero->move.behavior.v;
		target = qRead();
		motion = vecSquare(motion);
		tmp = target;
		float len = vecLowFloatOrdered(tmp);
		motion = vecSum2(motion);
		float lenTest = len;
		qSqrt(motion);
		work[2].v = target;
		work[0].v = motion;
		qWait();
		float zero = 0.0f;
		motion = qRead();
		tmp = motion;
		float speed = vecLowFloatOrdered(tmp);
		work[1].v = motion;
		if (lenTest == zero || speed == zero) neg = zero;
		else {
			neg /= len;
			neg /= speed;
		}
		if (hero->state == HERO_STATE_SKYDIVE) neg = neg + 0.5f;
		else neg = (neg + 1.0f) * 1.5f;
		motion = hero->move.behavior.v;
		target = vecLoad(work[3].v);
		float maxScale = 3.0f;
		target = vecSub3(target, motion);
		float minScale = 1.0f;
		motion = vecSquare(target);
		neg = neg <? maxScale;
		motion = vecSum2(motion);
		neg = neg >? minScale;
		qSqrt(motion);
		accel *= neg;
		work[3].v = target;
		work[0].v = motion;
		motion = qWaitRead();
		tmp = motion;
		float delta = vecLowFloatOrdered(tmp);
		work[1].v = motion;
		if (delta > accel) {
			s128 src;
			src = *(volatile s128 *)&work[3].v;
			target = vecFromFloat(accel);
			input = src;
			VU0_ASM("vmul.xyzw %0, %1, %1" : "=j"(motion) : "j"(input));
			motion = vecSum2(motion);
			s64 length;
			qRsqrt(target, motion);
			length = vecBits(motion);
			work[0].v = motion;
			if (length) {
				input = qWaitScale2(src);
				work[3].v = input;
			} else {
				input = vecZero2();
				work[3].v = input;
			}
		}
		target = vecLoad(hero->move.behavior.v);
		register Hero *owner __asm__("$4") = hero;
		motion = work[3].v;
		target = vecAdd3(target, motion);
		hero->move.behavior.v = target;
		float wind = ForwardComponent(owner, hero->wind.vel.v);
		hero->thrust.actual = hero->move.forwardSpeed - wind;
		strafe = hero->lockOn.strafing;
		break;
	}
	case 1:
	case 2: {
		work[4].v = hero->turn.idealVec.v;
		register vec4 *dest __asm__("$5") = &work[3];
		register vec4 *adjust __asm__("$18") = dest;
		float dist = hero->thrust.ideal;
		ScaleRelativeZ(hero, *dest, work[4], 0.0f);
		s128 src = work[3].v;
		s128 ones;
		ones = vecOne();
		s32 amount;
		work[6].v = ones;
		amount = floatBits(dist);
		s128 mag;
		register s128 direction __asm__("vf4");
		mag = vecFromBits(amount);
		direction = src;
		register s128 squared __asm__("vf2");
		VU0_ASM("vmul.xyzw %0, %1, %1" : "=j"(squared) : "j"(direction));
		accSum2(squared);
		ones = accAddZ(ones, squared);
		qRsqrt(mag, ones);
		s64 length;
		length = vecBits(ones);
		work[0].v = ones;
		if (length) {
			direction = qWaitScale3(src);
		} else {
			direction = vecZero3();
		}
		register s128 bitsZero __asm__("$0");
		float zero = vecLowFloatOrdered(bitsZero);
		vec4 *current = &hero->move.behavior;
		vec4 *plane = &work[5];
		vecStore(work[3].v, direction);
		register vec4 *cur __asm__("$6") = current;
		register float flat __asm__("$f12") = zero;
		Hero *player = hero;
		ScaleRelativeZ(player, *plane, *cur, flat);
		s128 desired;
		desired = vecLoad(work[3].v);
		Hero *owner = hero;
		register s128 velocity __asm__("vf1");
		velocity = vecLoad(work[5].v);
		vec4 *goal = adjust;
		velocity = vecMul4(velocity, desired);
		accSum2(velocity);
		desired = work[6].v;
		velocity = accAddZSelf(velocity, desired);
		s128 word;
		word = velocity;
		float dot = vecLowFloatOrdered(word);
		work[0].v = velocity;
		dist = -dot;
		float len = RelativeXYComponent(owner, *goal);
		float speed = RelativeXYComponent(hero, *current);
		if (len == zero || speed == zero) dist = zero;
		else {
			dist /= len;
			dist /= speed;
		}
		float lower = 1.0f;
		register Hero *self __asm__("$4") = hero;
		float coeff = 1.5f;
		register vec4 *dst __asm__("$5") = adjust;
		dist += lower;
		float upper = 3.0f;
		velocity = vecLoad(work[3].v);
		register vec4 *source __asm__("$6") = adjust;
		desired = hero->move.behavior.v;
		dist *= coeff;
		velocity = vecSub3(velocity, desired);
		float reset = 0.0f;
		vecStore(work[3].v, velocity);
		dist = (dist <? upper) >? lower;
		ScaleRelativeZ(self, *dst, *source, reset);
		accel *= dist;
		if (RelativeXYComponent(hero, *adjust) > accel) ScaleRelativeXY(hero, *adjust, *adjust, accel);
		desired = work[3].v;
		velocity = vecLoad(hero->move.behavior.v);
		float forward = hero->move.forwardSpeed;
		velocity = vecAdd3(velocity, desired);
		strafe = hero->lockOn.strafing;
		vecStore(hero->move.behavior.v, velocity);
		hero->thrust.actual = forward;
		break;
	}
	default:
		return;
	}
	if ((strafe || (hero->fps.active == 1 && PadRingBitsOn(0x28, 2, 0, hero->pPad) && HandGadgetID(hero) != 1 && HandGadgetID(hero) != 15)) && hero->state != HERO_STATE_CHARGE_JUMP)
		hero->thrust.actual = hero->move.speed2D;
}

void VerticalThrust(Hero *, vec4 &, vec4 &, float) __asm__("VerticalThrust");
void JumpThrustGrav(Hero *) __asm__("JumpThrustGrav");
GAME_SECTION(JumpThrustGrav) void JumpThrustGrav(Hero *hero)
{
	vec4 work[4];
	float value;
	if (hero->state != HERO_STATE_LEDGE_JUMP || hero->timers.state >= 2) {
		if (hero->timers.state < hero->jump.pushOffTime) {
			vec4 *v = &hero->move.behavior;
			ScaleRelativeZ(hero, *v, *v, 0.0f);
			AddGravity(hero, *v, *v, NtscPalAccelPerSecAdjuster * 48.0f * hero->heroSpeedAdjuster);
		} else if (hero->jump.land_timer) {
			vec4 *v = &hero->move.behavior;
			ScaleRelativeZ(hero, *v, *v, 0.0f);
			AddGravity(hero, *v, *v, NtscPalAccelPerSecAdjuster * 54.0f * hero->heroSpeedAdjuster);
		} else {
			vec4 *v = &hero->move.behavior;
			AddGravity(hero, *v, *v, hero->jump.gravity);
			float speed = RelativeZComponent(hero, *v);
			speed = speed >? -hero->jump.maxFallSpeed;
			ScaleRelativeZ(hero, *v, *v, speed);
		}
	}
	if (hero->state == HERO_STATE_DOUBLE_JUMP) {
		float rate = NtscPalSpeedPerSecAdjuster;
		register Hero *owner __asm__("$4") = hero;
		float coeff = 7.0f;
		vec4 *delta = &work[1];
		register s128 b __asm__("vf2");
		b = vecLoad(hero->jump.takeoffPos.v);
		rate *= coeff;
		float adjust = hero->heroSpeedAdjuster;
		register s128 a __asm__("vf1") = hero->pos.v;
		a = vecSub3(a, b);
		vecStore(work[1].v, a);
		float speed = rate * adjust;
		float h = RelativeZComponent(owner, *delta);
		register s32 w __asm__("$7") = fastZeroOrdered();
		register s32 z __asm__("$6") = 0x3f800000;
		register s128 zw __asm__("$2");
		MMI_ASM("pextlw %0, %1, %2" : "=r"(zw) : "r"(w), "r"(z));
		register s32 y __asm__("$5") = fastZeroOrdered();
		register s32 x __asm__("$4") = fastZeroOrdered();
		register s128 xy __asm__("$3");
		xy = wordsMergeLowNewFree(y, x);
		register s128 point __asm__("$4");
		point = wordsJoinLow(zw, xy);
		s128 axis = hero->mtx.m_v0.v;
		s128 low;
		VU0_ASM("qmtc2.ni %1, %0" : "=j"(low) : "r"(point));
		mtx4 *m = &hero->mtx;
		work[2].v = low;
		accMulX(axis, low);
		y = fastZeroOrdered();
		x = 0x402ccccd;
		MMI_ASM("pextlw %0, %1, %2" : "=r"(zw) : "r"(y), "r"(x));
		register float height __asm__("$f21") = h;
		point = wordsJoinLow(zw, xy);
		vec4 *end = &work[3];
		a = *(volatile s128 *)&m->m_v1.v;
		register s32 flags __asm__("$6") = 2;
		b = m->m_v2.v;
		accMaddY(a, low);
		a = *(volatile s128 *)&m->m_v3.v;
		VU0_ASM("vmaddaz.xyzw ACC, %0, %1z" : : "j"(b), "j"(low));
		register s128 pos __asm__("vf6") = hero->pos.v;
		a = accMaddWRow(a, low);
		work[0].v = a;
		register MobyInstance *except __asm__("$7") = 0;
		work[2].v = a;
		register s32 option __asm__("$8") = 0;
		register s128 high __asm__("vf4");
		high = vecFromBits(point);
		VU0_ASM("vadd.xyz %0, %0, %1" : "+j"(a) : "j"(pos));
		work[3].v = high;
		accMulX(axis, high);
		work[2].v = a;
		vec4 *start = &work[2];
		a = *(volatile s128 *)&m->m_v1.v;
		b = *(volatile s128 *)&m->m_v2.v;
		accMaddY(a, high);
		a = *(volatile s128 *)&m->m_v3.v;
		accMaddZ(b, high);
		a = accMaddWRow(a, high);
		work[3].v = a;
		work[0].v = a;
		VU0_ASM("vadd.xyz %0, %0, %1" : "+j"(a) : "j"(pos));
		work[3].v = a;
		if (!CollLine_Fix(start, end, flags, except, option)) {
			if (height > 2.8f) speed *= 0.47f;
			else if (height > 2.2f) speed *= 0.7f;
		} else {
			if (height > 2.1f) speed *= 0.45f;
			else if (height > 1.7f) speed *= 0.7f;
		}
		if (hero->timers.state < 8) {
			vec4 *v = &hero->move.behavior;
			value = RelativeZComponent(hero, *v);
			if (value < speed) Delt(value, speed, NtscPalAccelPerSecAdjuster * 150.0f * hero->heroSpeedAdjuster);
			ScaleRelativeZ(hero, *v, *v, value);
		}
		return;
	}
	s32 first = hero->jump.up_thrust == 0.0f && hero->jump.up_thrust_total == 0.0f;
	if ((hero->pPad->bits & Pad_MappedPad(0x40, hero->mpIndex)) || first || hero->state == HERO_STATE_WATER_JUMP) {
		if (hero->jump.ideal_height < hero->jump.maxHeight && hero->timers.state <= hero->jump.maxUpTime) {
			float step = (hero->jump.maxHeight - hero->jump.minHeight) / hero->jump.maxUpTime;
			float target = (hero->jump.ideal_height + step) <? hero->jump.maxHeight;
			hero->jump.ideal_height = target;
			hero->jump.up_thrust += fastSqrt((target + target) * hero->jump.gravity) - hero->jump.up_thrust_total - hero->jump.up_thrust;
		}
	}
	if (hero->timers.state >= hero->jump.pushOffTime && hero->jump.up_thrust > 0.0f) {
		VerticalThrust(hero, hero->move.behavior, hero->move.behavior, hero->jump.up_thrust);
		hero->jump.up_thrust_total += hero->jump.up_thrust;
		hero->jump.up_thrust = 0.0f;
	}
	if (hero->jump.useNonParabAscent && hero->timers.state >= hero->jump.nonParab.startThrustTime && hero->timers.state < hero->jump.nonParab.endThrustTime) {
		s32 sentinel = -1;
		float ptr = ({ union { /* 0x00 */ float f; /* 0x00 */ HeroJumpNonParab *p; } u; u.p = &hero->jump.nonParab; u.f; });
		HeroJumpNonParab *np = ({ union { /* 0x00 */ float f; /* 0x00 */ HeroJumpNonParab *p; } u; u.f = ptr; u.p; });
		float adjust = hero->heroSpeedAdjuster;
		register float frame __asm__("$f1") = np->thrustStageTimer;
		vec4 *v = &hero->move.behavior;
		frame += adjust;
		register float word __asm__("$f0");
		HERO_FRAME_TO_WORD(word, frame);
		s32 timer;
		timer = floatBits(word);
		np->thrustStageTimer = timer;
		while (np->thrustStageIndex == sentinel || np->thrustStageTimer >= np->thrustTable[np->thrustStageIndex].time) {
			np->thrustStageIndex++;
			np->thrustStageTimer = 0;
			float thrust = np->thrustTable[np->thrustStageIndex].initThrust;
			if (thrust != -999999.0f) np->thrust = thrust * NtscPalAccelPerSecAdjuster * hero->heroSpeedAdjuster;
			sentinel = -1;
		}
		if (np->thrustStageTimer > 0)
			np->thrust += np->thrustTable[np->thrustStageIndex].thrustDelta * NtscPalAccelPerSecAdjuster * hero->heroSpeedAdjuster;
		VerticalThrust(hero, *v, *v, np->thrust);
	}
}

float FastSin(float) __asm__("FastSin");
extern s32 ledgeLateral[] __asm__("D_220CA8");
extern const float walkSpeedLimits[2][4] __asm__("PlayerWalkSpeedTable");
void JumpTurnTrans(Hero *) __asm__("JumpTurnTrans");
#define JUMP_STRAFE                                                                                               \
	((hero->lockOn.strafing || (hero->fps.active == 1 && PadRingBitsOn(0x28, 2, 0, hero->pPad) &&                 \
	                            HandGadgetID(hero) != 1 && HandGadgetID(hero) != 15)) &&                          \
	 hero->state != charge)
__attribute__((register_precision($16, 128), register_precision($17, 128)))
GAME_SECTION(JumpTurnTrans) void JumpTurnTrans(Hero *owner)
{
	union jumpWork {
		/* 0x00 */ vec4 length;
		/* 0x00 */ float trig[2];
	};
	// Retail math scratch spans 0x00..0x2f before top at 0x30.
	// Only the first two slots have observed accesses.
	jumpWork work[3];
	vec4 top, bot, farTop, farBot, temp;
	float rotz, speed;
	Hero *hero = owner;
	if (hero->state == HERO_STATE_LONG_JUMP) {
		hero->move.taper = hero->wind.vel;
		hero->thrust.actual = hero->move.speed2D;
		return;
	}
	s32 charge = HERO_STATE_CHARGE_JUMP;
	if (hero->state == charge) {
		if (hero->timers.state >= 55)
			Delt(hero->jump.gravity, NtscPalAccelPerSecAdjuster * 25.f * hero->heroSpeedAdjuster,
			     NtscPalAccelPerSecAdjuster * 7.f * hero->heroSpeedAdjuster);
		if (hero->timers.state < 55)
			hero->thrust.ideal = hero->jump.nonParab.chargeJumpThrust;
		else
			hero->thrust.ideal = NtscPalSpeedPerSecAdjuster * 3.5f * hero->heroSpeedAdjuster;
		float base = NtscPalAccelPerSecAdjuster;
		float aa = 44.f;
		float factor = hero->heroSpeedAdjuster;
		ThrustModeAccel(hero, base * aa * factor, base * 45.f * factor);
		ScaleRelativeXY(hero, hero->move.behavior, hero->move.behavior, 0.f);
		ForwardThrust(hero, hero->move.behavior, hero->move.behavior, hero->thrust.actual);
		return;
	}
	if (hero->state == HERO_STATE_LEDGE_JUMP) {
		if (hero->timers.state >= 41) {
			Turn(hero, NtscPalAccelAdjuster * 0.04f * hero->heroSpeedAdjuster,
			     NtscPalAccelAdjuster * 0.2f * hero->heroSpeedAdjuster,
			     NtscPalSpeedPerSecAdjuster * 15.009831f * hero->heroSpeedAdjuster, 0);
			JumpTranslation(hero, NtscPalAccelPerSecAdjuster * 20.f * hero->heroSpeedAdjuster);
		}
		float frame = hero->anim.mayaFrm;
		if (frame >= 13.f && frame <= 30.f) {
			if (frame > 27.f)
				Delt(hero->jump.ledgeJumpSpeed, 0.f, NtscPalAccelPerSecAdjuster * 8.f * hero->heroSpeedAdjuster);
			else
				Delt(hero->jump.ledgeJumpSpeed, NtscPalSpeedPerSecAdjuster * 2.f * hero->heroSpeedAdjuster,
				     NtscPalAccelPerSecAdjuster * 8.f * hero->heroSpeedAdjuster);
		}
		float mBits = ({
			union {
				float f;
				mtx4 *p;
			} u;
			u.p = &hero->mtx;
			u.f;
		});
		mtx4 *m = ({
			union {
				float f;
				mtx4 *p;
			} u;
			u.f = mBits;
			u.p;
		});
		register s128 prod __asm__("vf2") = hero->move.behavior.v;
		s128 up;
		up = vecLoad(m->m_v2.v);
		register s128 one __asm__("vf1");
		register s32 sideRaw __asm__("$6") = (s32)ledgeLateral;
		s128 accDot;
		VU0_OP("vmul.xyzw %0,%0,%3\n\tvmaxw.xyzw %1,vf0,vf0w\n\tvadday.x ACC,%0,%0y" : "+j"(prod), "=j"(one),
		       "=j"(accDot) : "j"(up));
		one = accAddZ(one, prod, accDot);
		float sideF = ({
			union {
				float f;
				s32 i;
			} u;
			u.i = (s32)sideRaw;
			u.f;
		});
		s32 *side = ({
			union {
				float f;
				s32 *p;
			} u;
			u.f = sideF;
			u.p;
		});
		register s32 x __asm__("$5") = *(volatile s32 *)&hero->jump.ledgeJumpSpeed;
		register s32 y __asm__("$2") = *(volatile s32 *)side;
		register s128 xy __asm__("$3");
		xy = wordsMergeLow(y, x);
		s128 dot;
		dot = one;
		float z;
		z = vecLowFloat(dot);
		register s128 a __asm__("vf4") = hero->mtx.m_v0.v;
		register s32 zb __asm__("$7");
		FLOAT_BITS_ORDERED(zb, z);
		work[0].length.v = one;
		s128 zw;
		zw = wordsWidenLow(zb);
		s128 packed;
		MMI_ASM("pcpyld %0, %1, %2" : "=r"(packed) : "r"(zw), "r"(xy));
		s128 dir;
		dir = packed;
		register s128 b __asm__("vf1") = m->m_v1.v;
		s128 acc;
		VU0_ASM("vmulax.xyzw ACC, %1, %2x" : "=j"(acc) : "j"(a), "j"(dir));
		up = m->m_v2.v;
		VU0_ASM("vmadday.xyzw ACC, %1, %2y" : "+j"(acc) : "j"(b), "j"(dir));
		acc = accMaddZ(acc, up, dir);
		b = accAddWFree(dir, acc);
		hero->move.behavior.v = b;
		return;
	}
	if (hero->state == HERO_STATE_FLIP_JUMP) {
		if (JUMP_STRAFE)
			StrafeTurnTowardCam(hero);
		else {
			float rawGain = 0.04f;
			float ang = hero->jump.snapJumpForwardAng;
			s128 facing = ((volatile vec4 *)&hero->jump.snapJumpForwardVec)->v;
			*(volatile float *)&hero->turn.ideal = ang;
			((volatile vec4 *)&hero->turn.idealVec)->v = facing;
			float aa = *(volatile float *)&NtscPalAccelAdjuster;
			Turn(hero, aa * rawGain * hero->heroSpeedAdjuster, aa * 0.2f * hero->heroSpeedAdjuster,
			     NtscPalSpeedPerSecAdjuster * 6.981317f * hero->heroSpeedAdjuster, 0);
		}
		if (hero->jump.snapJumpDir != -1)
			hero->thrust.actual = hero->jump.snapJumpRunThrust;
		else
			hero->thrust.actual = 0.f;
		s32 stop = 0;
		if (!SphericalWorld && hero->ground.dist < 3.f && hero->timers.state >= 14) {
			register s64 above __asm__("$17");

			{
				s128 src = hero->move.actual.v;
				s32 bits;
				float range = 0.57f;
				bits = floatBits(range);
				s128 dir, factor __asm__("vf2"), sq __asm__("vf1");
				dir = src;
				factor = vecFromBits(bits);
				sq = vecSquare(dir);
				sq = vecSum2(sq);
				qRsqrt(factor, sq);
				s64 nonzero;
				nonzero = vecBits(sq);
				work[1].length.v = sq;
				if (nonzero) {
					dir = qWaitScale2(src);
				} else
					dir = vecZero2();
				s128 pos = hero->pos.v;
				above = 0x40000000;
				register s128 last __asm__("vf1") = hero->ground.lastGoodPos.v;
				dir = vecAdd3(dir, pos);
				VU0_ASM("vmove.z %0, %1" : "+j"(dir) : "j"(last));
				VU0_ASM("qmtc2.ni %1, %0" : "=j"(factor) : "r"(above));
				register s128 high __asm__("vf1");
				high = dir;
				// The low lane holds 3.0f. qmtc2 preserves the GPR for the second probe.
				register s32 lo __asm__("$16") = 0x40400000;
				register s128 whole __asm__("$16");
				VU0_ASM("vaddx.z %0, %0, %3x\n\tsqc2 %4,%1\n\tsqc2 %4,%2" : "+j"(high), "=m"(top.v),
				        "=m"(bot.v) : "j"(factor), "j"(dir));
				vec4 *pt = &top;
				VU0_ASM("qmtc2.ni %1, %0" : "=j"(factor), "=r"(whole) : "1"(lo));
				vec4 *pb = &bot;
				dir = vecSubZ(dir, factor);
				VU0_ASM("sqc2 %2,%0\n\tsqc2 %3,%1" : "=m"(top.v), "=m"(bot.v) : "j"(high), "j"(dir));
				s32 hit = CollLine_Fix(pt, pb, 2, 0, 0);
				s128 farUp, farDown __asm__("vf6");
				VU0_ASM("qmtc2.ni %1, %0" : "=j"(farUp) : "r"(above));
				farDown = whole;
				if (!hit) {

					{
						s128 src = hero->move.actual.v;
						s32 bits;
						float range = 5.5f;

						s128 dir, factor __asm__("vf2"), sq __asm__("vf1");
						bits = floatBits(range);
						dir = src;
						factor = vecFromBits(bits);
						sq = vecSquare(dir);
						sq = vecSum2(sq);
						qRsqrt(factor, sq);
						s64 nonzero;
						nonzero = vecBits(sq);
						work[0].length.v = sq;
						if (nonzero) {
							dir = qWaitScale2(src);
						} else
							dir = vecZero2();
						s128 pos = hero->pos.v;
						float topPtr = ({
							union {
								float f;
								vec4 *p;
							} u;
							u.p = &farTop;
							u.f;
						});
						register vec4 *ftop __asm__("$4") = ({
							union {
								float f;
								vec4 *p;
							} u;
							u.f = topPtr;
							u.p;
						});
						register s128 last __asm__("vf2") = hero->ground.lastGoodPos.v;
						dir = vecAdd3(dir, pos);
						VU0_ASM("vmove.z %0, %1" : "+j"(dir) : "j"(last));

						vec4 *fbot = &farBot;
						s128 high;
						vecStore(farTop.v, dir);
						register s32 mask __asm__("$6") = 2;
						high = vecCopy(dir);
						((volatile vec4 *)&farBot)->v = dir;
						register MobyInstance *skip __asm__("$7") = 0;
						high = vecAddZ(high, farUp);

						dir = vecSubZ(dir, farDown);
						VU0_ASM("sqc2 %2,%0\n\tsqc2 %3,%1" : "=m"(farTop.v), "=m"(farBot.v) : "j"(high), "j"(dir));
						if (!CollLine_Fix(ftop, fbot, mask, skip, 0)) {
							hero->jump.snapJumpSpeed = 0.f;
							stop = 1;
						}
					}
				}
			}
		}
		if (hero->jump.strafingFlip) {
			if (!stop) {
				float minimum = NtscPalSpeedPerSecAdjuster * 2.f * hero->heroSpeedAdjuster;
				float target = NtscPalSpeedPerSecAdjuster * 5.5f * hero->heroSpeedAdjuster * hero->stickStrength;
				Delt(hero->jump.snapJumpSpeed,target >? minimum,NtscPalAccelPerSecAdjuster*47.f*hero->heroSpeedAdjuster);
				hero->thrust.actual = hero->move.speed2D;
			}
		} else if (hero->jump.descend && hero->jump.framesToLand < 12)
			Delt(hero->jump.snapJumpSpeed, 0.f, NtscPalAccelPerSecAdjuster * 8.f * hero->heroSpeedAdjuster);
		else if (!stop)
			Delt(hero->jump.snapJumpSpeed, NtscPalSpeedPerSecAdjuster * 4.2f * hero->heroSpeedAdjuster,
			     NtscPalAccelPerSecAdjuster * 8.f * hero->heroSpeedAdjuster);
		if (!hero->gravityType) {

			float angle = hero->jump.snapJumpThrustAng;
			s32 zeroY = fastZeroOrdered(), zeroX __asm__("$2") = fastZeroOrdered();
			register s128 zw __asm__("$3");
			zw = wordsMergeLowNewFree(zeroY, zeroX);
			register s128 bits __asm__("$4");
			FLOAT_BITS_ORDERED(bits, angle);
			register float mag __asm__("$f1") = hero->jump.snapJumpSpeed;
			s128 sc, pair __asm__("$4"), rot __asm__("$2");
			sc = bits;
			s128 motion = hero->move.behavior.v;
			pair = vecSinCos(sc);
			register float sine __asm__("$f2"), cosine __asm__("$f3");
			sine = vecLowFloat(pair);
			rot = wordsYzx(pair);
			HERO_READ_COSINE(cosine, rot);
			float sy = sine * mag;
			float cx = cosine * mag;
			((volatile jumpWork *)work)[0].trig[0] = sine;
			((volatile jumpWork *)work)[0].trig[1] = cosine;
			register s32 y __asm__("$6");
			register s32 x __asm__("$7");
			y = floatBits(sy);
			x = floatBits(cx);
			register s128 xy __asm__("$2"), delta __asm__("vf2");
			MMI_ASM("pextlw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
			zw = wordsJoinLow(zw, xy);
			delta = zw;
			VU0_ASM("vmove.xy %0,%1" : "+j"(motion) : "j"(delta));
			hero->move.behavior.v = motion;
		} else {
			ScaleRelativeXY(hero, temp, hero->jump.snapJumpThrustVec, hero->jump.snapJumpSpeed);
			ScaleRelativeZ(hero, temp, temp, 0.f);
			ScaleRelativeXY(hero, hero->move.behavior, hero->move.behavior, 0.f);
			s128 motion = hero->move.behavior.v;
			s128 delta = temp.v;
			motion = vecAdd3Free(motion, delta);
			hero->move.behavior.v = motion;
		}
		if (!hero->gravityType && !hero->jump.strafingFlip) {
			float gain = FastSin(FastDiffRots(hero->jump.snapJumpForwardAng, hero->jump.snapJumpThrustAng));

			float angle = hero->jump.snapJumpForwardAng;

			register s128 bits __asm__("$3");
			FLOAT_BITS_ORDERED(bits, angle);
			float mag = hero->jump.snapJumpRunThrust;
			register s128 sc __asm__("vf15"), pair __asm__("$3"), rot __asm__("$2");
			sc = bits;
			s128 motion = hero->move.behavior.v;
			pair = vecSinCos(sc);
			mag *= gain;
			register float sine __asm__("$f1"), cosine __asm__("$f0");
			rot = wordsYzx(pair);
			sine = vecLowFloatOrdered(pair);
			HERO_READ_COSINE(cosine, rot);
			((volatile jumpWork *)work)[0].trig[0] = sine;
			((volatile jumpWork *)work)[0].trig[1] = cosine;
			sine *= mag;
			cosine *= mag;
			register s32 y __asm__("$6");
			register s32 x __asm__("$5");
			FLOAT_BITS_ORDERED(y, sine);
			FLOAT_BITS_ORDERED(x, cosine);
			register s128 xy __asm__("$2"), delta __asm__("vf2");
			xy = wordsMergeLow(y, x);
			xy = wordsClearHigh(xy);
			delta = xy;
			VU0_ASM("vadd.xy %0,%0,%1" : "+j"(motion) : "j"(delta));
			hero->move.behavior.v = motion;
		}
		hero->move.taper = hero->wind.vel;
		return;
	}
	if (hero->state == HERO_STATE_WALL_JUMP) {
		s32 timer = hero->timers.state;
		register s128 dir __asm__("$2") = hero->jump.wallJumpDirCur.v;
		register s128 upper __asm__("$5"), angle __asm__("$4");
		upper = wordsJoinHighFree(dir, dir);
		angle = wordsYzxFree(upper);
		float ideal;
		HERO_READ_COSINE(ideal, angle);
		hero->turn.ideal = ideal;
		hero->turn.idealVec.v = dir;
		register s64 cur __asm__("$3") = timer;
		if (cur >= 10)
			Turn(hero, NtscPalAccelAdjuster * .042f * hero->heroSpeedAdjuster,
			     NtscPalAccelAdjuster * .2f * hero->heroSpeedAdjuster,
			     NtscPalSpeedPerSecAdjuster * 11.868238f * hero->heroSpeedAdjuster, -1);
		if (hero->timers.state >= 9) {
			if (!hero->ground.magnetic) {

				float mag = NtscPalSpeedPerSecAdjuster;
				s32 zeroY = fastZeroOrdered(), zeroX __asm__("$2") = fastZeroOrdered();
				register s128 zw __asm__("$3");
				zw = wordsMergeLowNew(zeroY, zeroX);
				register float ratio __asm__("$f0") = 4.9f;
				float angle = hero->turn.ideal;
				register s32 bits __asm__("$4");
				FLOAT_BITS_ORDERED(bits, angle);
				mag *= ratio;
				float multiplier = hero->heroSpeedAdjuster;
				s128 sc, pair __asm__("$4"), rot __asm__("$2");
				sc = vecFromBits(bits);

				pair = vecSinCos(sc);
				s128 motion;
				motion = vecLoad(hero->move.behavior.v);
				mag *= multiplier;
				float sine, cosine __asm__("$f1");
				rot = wordsYzx(pair);
				HERO_READ_COSINE(cosine, rot);
				sine = vecLowFloatOrdered(pair);
				((volatile jumpWork *)work)[0].trig[0] = sine;
				((volatile jumpWork *)work)[0].trig[1] = cosine;
				sine *= mag;
				cosine *= mag;
				register s32 y __asm__("$6");
				register s32 x __asm__("$7");
				FLOAT_BITS_ORDERED(y, sine);
				FLOAT_BITS_ORDERED(x, cosine);
				register s128 xy __asm__("$2"), delta __asm__("vf2");
				xy = wordsMergeLow(y, x);
				MMI_ASM("pcpyld %0,%0,%1" : "+r"(zw) : "r"(xy));
				delta = zw;
				motion = vecCopyXy(motion, delta);
				hero->move.behavior.v = motion;
			} else {
				ScaleRelativeXY(hero, hero->move.behavior, hero->move.behavior, 0.f);
				s128 src = hero->turn.idealVec.v;
				register s128 len __asm__("vf2"), prod __asm__("vf1"), axis __asm__("vf3");
				len = vecOne();
				float mag = NtscPalSpeedPerSecAdjuster;
				float ratio = 4.9f;
				float multiplier = hero->heroSpeedAdjuster;
				axis = vecCopy(src);
				mag *= ratio;
				prod = vecSquareNewFree(axis);
				len = vecSum3(len, prod);
				mag *= multiplier;
				s64 nonzero;
				register s32 bits __asm__("$2");
				nonzero = vecBits(len);
				FLOAT_BITS_ORDERED(bits, mag);
				work[0].length.v = len;
				prod = vecFromBits(bits); VU0_ASM("vrsqrt Q,%1x,%0x" : : "j"(len), "j"(prod));
				if (nonzero)
					axis = qWaitScale3(src);
				else
					axis = vecZero3();
				s128 motion = hero->move.behavior.v;
				motion = vecAdd3Free(motion, axis);
				hero->move.behavior.v = motion;
			}
		}
		hero->thrust.actual = hero->move.speed2D;
		return;
	}
	if (hero->state == HERO_STATE_SWING_FALL) {
		rotz = hero->rot.z;
		hero->turn.diff = AccelDeltAng(rotz, hero->turn.ideal, hero->turn.speed,
		                               NtscPalAccelAdjuster * .018f * hero->heroSpeedAdjuster,
		                               NtscPalAccelAdjuster * .2f * hero->heroSpeedAdjuster,
		                               NtscPalSpeedPerSecAdjuster * 7.330383f * hero->heroSpeedAdjuster, 0);
		float change = FastSubRots(rotz, hero->rot.z);
		float pitch = 0.f;
		RotateAroundCG(hero, pitch, pitch, change);
	} else {
		float ideal = hero->turn.ideal;
		s128 direction = hero->turn.idealVec.v;
		if (JUMP_STRAFE) {
			hero->turn.ideal = hero->camRot.z;
			hero->turn.idealVec = hero->camUMtx.m_v0;
		}
		Turn(hero, NtscPalAccelAdjuster * .04f * hero->heroSpeedAdjuster,
		     NtscPalAccelAdjuster * .2f * hero->heroSpeedAdjuster, hero->jump.turnSpeed, 0);
		if (((hero->lockOn.strafing || (hero->fps.active == 1 && PadRingBitsOn(0x28, 2, 0, hero->pPad) &&
		                                HandGadgetID(hero) != 1 && HandGadgetID(hero) != 15)) &&
		     hero->state != HERO_STATE_CHARGE_JUMP)) {
			hero->lockOn.strafeRot = ideal;
			hero->lockOn.strafeIdealVec.v = direction;
			hero->turn.ideal = ideal;
			hero->turn.idealVec.v = direction;
		}
	}
	s128 wind = hero->wind.vel.v;
	hero->move.taper.v = wind;
	register float accel __asm__("$f0");
	float modifier = hero->heroSpeedAdjuster;
	float defaultAccel = NtscPalAccelPerSecAdjuster * 20.f * modifier;
	if (hero->thrust.ideal < walkSpeedLimits[1][2] * (*(volatile float *)&NtscPalSpeedPerSecAdjuster) * modifier *
	                             .2f * hero->movementSpeedModifier) {
		if (hero->stateType == HERO_TYPE_FALL) {
			float decel = hero->fall.xyDecel;
			speed = RelativeXYComponent(hero, hero->move.behavior);
			Delt(speed, 0.f, decel);
			ScaleRelativeXY(hero, hero->move.behavior, hero->move.behavior, speed);
			return;
		}
		if (hero->ground.stickLanding)
			accel = NtscPalAccelPerSecAdjuster * 11.f;
		else if (hero->jump.minForwardThrust)
			accel = NtscPalAccelPerSecAdjuster * 2.f;
		else
			accel = NtscPalAccelPerSecAdjuster * 8.f;
		defaultAccel = accel * modifier;
	}
	JumpTranslation(hero, defaultAccel);
}
#undef JUMP_STRAFE

void SetAttackRot(Hero *, float, float, float) __asm__("SetAttackRot");

GAME_SECTION(SetAttackRot) void SetAttackRot(Hero *hero, float dist, float angle, float elv)
{
	if (hero->attack.rotSet) return;
	vec4 idealVec = hero->mtx.m_v0;
	float idealAng = hero->rot.z;
	if (hero->stickStrength > 0.5f) {
		GetIdealThrustFromPad(hero, 1.0f, 0);
		idealVec = hero->turn.idealVec;
		hero->attack.rotSet = 1;
		hero->attack.pMoby = 0;
		idealAng = hero->turn.ideal;
	}
	MobyInstance *target;
	if (!hero->isLocal) {
		MobyInstance *gun = hero->attack.pGunPointMoby;
		if (gun) {
			target = gun;
			goto chosen;
		}
	}
	target = GetAutoTargetMoby(hero, dist, idealAng, idealVec, angle, elv, -1, 0);
chosen:
	if (target && (!hero->attack.pMoby || hero->attack.rotSet)) {
		s128 to = target->pos.v;
		register s128 from __asm__("$3") = hero->pos.v;
		register s128 ty __asm__("$4");
		MMI_ASM("prot3w %0, %1" : "=r"(ty) : "r"(to));
		float y1 = vecLowFloatOrdered(ty);
		register float x1 __asm__("$f0") = vecLowFloat(to);
		register s128 fy __asm__("$5");
		MMI_ASM("prot3w %0, %1" : "=r"(fy) : "r"(from));
		float y2 = vecLowFloatOrdered(fy);
		float x2 = vecLowFloat(from);
		hero->attack.rot = FastArcTan(x1 - x2, y1 - y2);
		s128 origin = hero->pos.v;
		s128 delta = target->pos.v;
		delta = vecSub3(delta, origin);
		hero->attack.idealVec.v = delta;
		hero->attack.pMoby = target;
		if (hero->isLocal) hero->attack.pGunPointMoby = target;
	} else {
		hero->attack.rot = idealAng;
		hero->attack.idealVec = idealVec;
	}
	ScaleRelativeZ(hero, hero->attack.idealVec, hero->attack.idealVec, 0.0f);
}

void SetBankTwistSway(Hero *) __asm__("SetBankTwistSway");
GAME_SECTION(SetBankTwistSway) void SetBankTwistSway(Hero *hero)
{
	if ((hero->lockOn.strafing || (hero->fps.active == 1 && PadRingBitsOn(0x28, 2, 0, hero->pPad) && HandGadgetID(hero) != 1 && HandGadgetID(hero) != 15)) && hero->state != 16 &&
		hero->stickStrength > 0.15f && hero->state != 11 && hero->state != 100 && hero->state != 103 && !hero->lockOn.strafingBack) {
		float gain = *(volatile float *)&NtscPalAccelAdjuster;
		gain *= 0.037f;
		float speed = hero->heroSpeedAdjuster;
		float damp = 0.27f;
		float coeff = 0.025f;
		hero->tweaker[0].gain = gain * speed;
		hero->tweaker[0].damp = *(volatile float *)&NtscPalAccelAdjuster * damp * speed;
		hero->tweaker[1].gain = *(volatile float *)&NtscPalAccelAdjuster * coeff * speed;
		hero->tweaker[1].damp = *(volatile float *)&NtscPalAccelAdjuster * damp * speed;
		float diff;
		if (hero->gravityType) diff = ZRotDiffSpherical(hero, hero->lockOn.strafeIdealVec, 0);
		else diff = FastSubRots(hero->lockOn.strafeRot, hero->rot.z);
		hero->tweaker[0].target.z = diff;
		hero->tweaker[1].target.z = -diff;
		return;
	}
	s32 two = 2;
	if (hero->state == two) {
		float damp = 0.2f;
		float gain = 0.04f;
		float head = 0.02f;
		hero->tweaker[0].gain = gain;
		hero->tweaker[0].damp = damp;
		hero->tweaker[1].gain = gain;
		hero->tweaker[1].damp = damp;
		hero->tweaker[2].gain = gain;
		hero->tweaker[2].damp = damp;
		hero->tweaker[3].gain = head;
		hero->tweaker[3].damp = damp;
		if (hero->subState == 1) {
			float turn = hero->turn.speed;
			float factor = 17.0f;
			float diff = *(volatile float *)&hero->turn.diff;
			float angle = fastAbs(diff);
			float bank = turn * factor;
			float scale = 3.0f;
			float negative = -angle;
			bank = (bank <? 1.4f) >? -1.4f;
			bank = (bank <? (angle * scale)) >? (negative * scale);
			if (hero->walk.qturning) {
				float accel = *(volatile float *)&NtscPalAccelAdjuster;
				float dampRate = 0.3f;
				float d = accel * dampRate;
				float speed = hero->heroSpeedAdjuster;
				float gainRate = 0.055f;
				accel *= gainRate;
				float maxBank = 1.1f;
				float minBank = -1.1f;
				d *= speed;
				bank = bank <? maxBank;
				accel *= speed;
				bank = bank >? minBank;
				float g = 0.07f;
				bank = bank <? angle;
				hero->tweaker[1].damp = d;
				bank = bank >? negative;
				hero->tweaker[1].gain = accel;
				float rate = *(volatile float *)&NtscPalAccelAdjuster;
				dampRate = rate * dampRate;
				rate *= g;
				hero->tweaker[3].damp = dampRate * speed;
				hero->tweaker[3].gain = rate * speed;
			}
			hero->tweaker[0].target.x = -bank * 0.11f;
			if (hero->walk.qturning) hero->tweaker[0].target.x *= 0.25f;
			float rollScale = 0.31f;
			float ratio = hero->move.speed2D / (NtscPalSpeedPerSecAdjuster * 5.7f * hero->heroSpeedAdjuster);
			hero->tweaker[1].target.z = bank * rollScale;
			hero->tweaker[0].target.x *= (ratio <? 1.0f) >? 0.0f;
			if (hero->walk.qturning) hero->tweaker[1].target.z = 0.0f;
			float rate = -0.15f;
			float magnitude = fastAbs(bank);
			float z = 0.7f;
			float x = 0.16f;
			float y = magnitude * rate;
			rate = bank * rate;
			magnitude *= x;
			z = bank * z;
			hero->tweaker[3].target.y = y;
			hero->tweaker[3].target.z = z;
			hero->tweaker[3].target.x = magnitude;
			hero->tweaker[2].target.x = rate;
		} else {
			float diff = hero->turn.diff;
			if (hero->stickStrength < 0.8f && hero->timers.state < 40) Delt(diff, 0.0f, (40 - hero->timers.state) * 0.08726646f);
			float turn = diff;
			float half = 0.5f;
			float cap = 0.8f;
			float bank = turn * half;
			float floor = -0.8f;
			float scale = 1.25f;
			float factor = 0.25f;
			bank = bank <? cap;
			bank = bank >? floor;
			register float shaped __asm__("$f0") = fastAbs(bank);
			shaped = bank * shaped;
			bank = shaped * scale;
			register float pitch __asm__("$f1") = fastAbs(bank);
			pitch *= factor;
			hero->tweaker[3].target.z = bank;
			hero->tweaker[1].target.z = bank;
			hero->tweaker[3].target.y = pitch;
		}
	} else if (hero->state == 8) {
		float multiplier = 1.6f;
		float bank = hero->turn.diff;
		bank *= multiplier;
		float cap = 1.25f;
		float floor = -1.25f;
		float pitchScale = 0.2f;
		register float leanScale __asm__("$f7") = 0.52f;
		bank = bank <? cap;
		float twistScale = 1.2f;
		bank = bank >? floor;
		float roll = 0.58f;
		float tilt = -bank;
		float magnitude = fastAbs(bank);
		float pitch = magnitude * pitchScale;
		register float swayScale __asm__("$f11") = -0.28f;
		float twist = bank * twistScale;
		register float chin __asm__("$f4") = 0.16f;
		tilt *= leanScale;
		register float maxTilt __asm__("$f6") = 0.28f;
		float maxTwist = 0.6f;
		roll = bank * roll;
		pitch = pitch <? pitchScale;
		magnitude *= chin;
		tilt = tilt <? maxTilt;
		twist = twist <? maxTwist;
		register float minTwist __asm__("$f8") = -0.6f;
		bank *= swayScale;
		register float minPitch __asm__("$f9") = -0.2f;
		tilt = tilt >? swayScale;
		float damp = 0.08f;
		twist = twist >? minTwist;
		float slow = 0.008f;
		pitch = pitch >? minPitch;
		float gain = 0.015f;
		float fast = 0.1f;
		hero->tweaker[0].gain = slow;
		hero->tweaker[0].damp = damp;
		hero->tweaker[1].gain = gain;
		hero->tweaker[1].damp = damp;
		hero->tweaker[2].gain = gain;
		hero->tweaker[2].damp = damp;
		hero->tweaker[3].gain = slow;
		hero->tweaker[3].damp = fast;
		hero->tweaker[0].target.x = tilt;
		hero->tweaker[1].target.z = roll;
		hero->tweaker[2].target.x = bank;
		hero->tweaker[3].target.z = twist;
		hero->tweaker[3].target.y = pitch;
		hero->tweaker[3].target.x = magnitude;
	} else if (hero->state == 132) {
		float bank = hero->turn.diff;
		float multiplier = 0.7f;
		bank *= multiplier;
		float twist = 1.2f;
		float floor = -1.2f;
		float leanScale = 0.52f;
		register float chin __asm__("$f4") = 0.16f;
		bank = bank <? twist;
		float roll = 0.58f;
		bank = bank >? floor;
		float swayScale = -0.28f;
		float tilt = -bank;
		float magnitude = fastAbs(bank);
		twist = bank * twist;
		float maxTwist = 0.6f;
		magnitude *= chin;
		float maxTilt = 0.28f;
		tilt *= leanScale;
		register float minTwist __asm__("$f4") = -0.6f;
		roll = bank * roll;
		twist = twist <? maxTwist;
		twist = twist >? minTwist;
		bank *= swayScale;
		tilt = tilt <? maxTilt;
		float damp = 0.25f;
		float gain = 0.015f;
		tilt = tilt >? swayScale;
		register float baseGain __asm__("$f7") = 0.017f;
		register float baseDamp __asm__("$f6") = 0.33f;
		float slow = 0.008f;
		hero->tweaker[0].gain = baseGain;
		hero->tweaker[0].damp = baseDamp;
		hero->tweaker[1].gain = gain;
		hero->tweaker[1].damp = damp;
		hero->tweaker[2].gain = gain;
		hero->tweaker[2].damp = damp;
		hero->tweaker[3].gain = slow;
		hero->tweaker[3].damp = damp;
		hero->tweaker[0].target.x = tilt;
		hero->tweaker[1].target.z = roll;
		hero->tweaker[2].target.x = bank;
		hero->tweaker[3].target.z = twist;
		hero->tweaker[3].target.x = magnitude;
		hero->tweaker[0].target.y = FastAddRots(hero->tweaker[0].target.y, -0.12217305f);
		if (hero->stickStrength > 0.1f) {
			float angle = FastSubRots(hero->turn.ideal, hero->rot.z);
			float strength = hero->stickStrength;
			strength *= 0.61086524f;
			hero->tweaker[0].target.x = -FastSin(angle) * strength;
			float y = FastAddRots(hero->tweaker[0].target.y, FastCos(angle) * strength);
			float x = hero->tweaker[0].target.x;
			x = x <? 0.47123888f;
			y = y <? 0.47123888f;
			x = x >? -0.47123888f;
			y = y >? -0.47123888f;
			hero->tweaker[0].target.x = x;
			hero->tweaker[0].target.y = y;
		}
		float armGain = 0.025f;
		float armDamp = 0.37f;
		hero->tweaker[8].gain = armGain;
		hero->tweaker[8].damp = armDamp;
		hero->tweaker[9].gain = armGain;
		hero->tweaker[9].damp = armDamp;
		s32 left = 1;
		s32 right = 1;
		s32 hand = hero->handGadgetType;
		register float armScale __asm__("$f12");
		// Giving each hand case its scale keeps the load ahead of vertical velocity.
		if (hand == right) {
			right = 0;
			armScale = 5.0f;
		} else if (hand == two) {
			left = 0;
			right = 0;
			armScale = 5.0f;
		} else {
			armScale = 5.0f;
		}
		float vertical = ((volatile vec4f *)&hero->move.actual)->z;
		float arm = FastAddRots(vertical * armScale, 0.29670596f);
		if (left) {
			hero->tweaker[8].target.z = -0.34906584f;
			hero->tweaker[8].target.x = (-arm <? 0.61086524f) >? -0.61086524f;
		}
		if (right) {
			register float side __asm__("$f0") = 0.61086524f;
			float limit = -0.61086524f;
			side = arm <? side;
			float offset = 0.34906584f;
			side = side >? limit;
			hero->tweaker[9].target.z = offset;
			hero->tweaker[9].target.x = side;
		}
		hero->tweaker[3].target.y = (-((volatile vec4f *)&hero->move.actual)->z * 7.7f <? 0.6457718f) >? -0.6457718f;
	} else if (hero->stateType == two || hero->stateType == 4) {
		float bank = (hero->turn.diff <? 1.4f) >? -1.4f;
		float twist = bank * 0.29f;
		float sway = bank * -0.27f;
		float scale = 0.87f;
		float damp = 0.2f;
		bank *= scale;
		float gain = 0.04f;
		float head = 0.02f;
		hero->tweaker[0].gain = gain;
		hero->tweaker[0].damp = damp;
		hero->tweaker[1].gain = gain;
		hero->tweaker[1].damp = damp;
		hero->tweaker[2].gain = gain;
		hero->tweaker[2].damp = damp;
		hero->tweaker[3].gain = head;
		hero->tweaker[3].damp = damp;
		hero->tweaker[1].target.z = twist;
		hero->tweaker[2].target.x = sway;
		hero->tweaker[3].target.z = bank;
	}
}

void GetHeroRelativeGroundAngs(Hero *, vec4 &, float *) __asm__("GetHeroRelativeGroundAngs");

GAME_SECTION(GetHeroRelativeGroundAngs) void GetHeroRelativeGroundAngs(Hero *hero, vec4 &vector, float *result)
{
	typedef struct groundFrame {
		/* 0x00 */ volatile s128 matrix[4];
		/* 0x40 */ volatile s128 inv[4];
		/* 0x80 */ union {
			/* 0x00 */ float trig[4];
			/* 0x00 */ volatile s128 output;
		};
	} groundFrame_t;
	groundFrame_t work;
	s32 wideZero = 0;
	s128 origin;
	VU0_OP("qmfc2.ni %0, vf0" : "=r"(origin));
	register MobyInstance *m __asm__("$3") = hero->pMoby;
	s128 src = vector.v;
	float rx = m->rot.x;

	register s128 raw __asm__("$4");
	FLOAT_BITS_ORDERED(raw, rx);
	s128 sc;
	vec4f *rot = &m->rot;
	s128 pair;
	sc = raw;
	pair = vecSinCos(sc);
	register s128 tmp __asm__("$2");
	MMI_ASM("prot3w %0, %1" : "=r"(tmp) : "r"(pair));
	register float sx __asm__("$f9") = vecLowFloatOrdered(pair);
	register float cx __asm__("$f4") = vecLowFloatOrdered(tmp);
	work.trig[0] = sx;
	work.trig[1] = cx;

	float ry = rot->y;
	FLOAT_BITS_ORDERED(raw, ry);
	sc = raw;
	pair = vecSinCos(sc);
	float sy;
	MMI_ASM("prot3w %0, %2\n\tmtc1 %2, %1" : "=&r"(tmp), "=f"(sy) : "r"(pair));
	float cy = vecLowFloat(tmp);
	work.trig[0] = sy;
	work.trig[1] = cy;

	register float sxsy __asm__("$f3") = sx * sy;
	register float cxsy __asm__("$f5") = cx * sy;
	register s32 zero __asm__("$2") = 0;
	float rz = rot->z;
	sy = -sy;
	register s32 rb __asm__("$5");
	FLOAT_BITS_ORDERED(rb, rz);
	register float cz1 __asm__("$f2") = cy * sx;
	sc = vecFromBits(rb);
	register s32 pz __asm__("$6");
	float cz2 = cx * cy;
	pz = floatBits(sy);
	register s128 tail __asm__("$5");
	tail = vecSinCos(sc);

	s128 a;
	MMI_ASM("pextlw %0, %1, %2" : "=r"(a) : "r"(zero), "r"(pz));
	register float sz __asm__("$f8") = vecLowFloat(tail);
	MMI_ASM("prot3w %0, %1" : "=r"(tmp) : "r"(tail));
	register s32 z1 __asm__("$10");
	FLOAT_BITS_ORDERED(z1, cz1);
	register float cz __asm__("$f0") = vecLowFloat(tmp);

	register float m11 __asm__("$f10") = sxsy * sz;
	register float neg __asm__("$f1") = -cz;
	register s128 b __asm__("$6");
	b = wordsMergeLow(wideZero, z1);
	float m10 = cx * sz;
	((volatile groundFrame_t*)&work)->trig[1] = cz;
	sxsy = cz * sxsy;
	work.inv[3] = origin;
	cx = cx * cz;
	work.trig[0] = sz;
	register float m21 __asm__("$f11") = cxsy * sz;
	VU0_OP("sqc2 vf0, %0" : "=m"(work.matrix[3]));
	neg = neg * sx;
	sx = sx * sz;
	cxsy = cxsy * cz;
	sxsy = sxsy - m10;
	cx = cx + m11;
	register s32 z2 __asm__("$4");
	FLOAT_BITS_ORDERED(z2, cz2);
	cxsy = cxsy + sx;
	register s128 c __asm__("$5");
	c = wordsMergeLow(wideZero, z2);
	neg = neg + m21;
	register s32 y0 __asm__("$9");
	FLOAT_BITS_ORDERED(y0, cx);
	register s32 x0 __asm__("$10");
	FLOAT_BITS_ORDERED(x0, sxsy);
	tmp = wordsMergeLow(y0, x0);
	cz = cy * cz;
	MMI_ASM("pcpyld %0, %0, %1" : "+r"(b) : "r"(tmp));
	register s32 y1 __asm__("$9");
	FLOAT_BITS_ORDERED(y1, neg);
	register s32 x1 __asm__("$10");
	FLOAT_BITS_ORDERED(x1, cxsy);
	cy = cy * sz;
	tmp = wordsMergeLow(y1, x1);
	MMI_ASM("pcpyld %0, %0, %1" : "+r"(c) : "r"(tmp));
	register s128 last __asm__("$3");
	register s32 x2 __asm__("$4");
	FLOAT_BITS_ORDERED(x2, cz);
	work.inv[1] = b;
	register s32 y2 __asm__("$2");
	FLOAT_BITS_ORDERED(y2, cy);
	last = wordsMergeLow(y2, x2);
	work.inv[2] = c;
	MMI_ASM("pcpyld %0, %0, %1" : "+r"(a) : "r"(last));
	s128 lo;
	lo = wordsMergeLow(origin, c);
	register s128 lo2 __asm__("$2");
	lo2 = wordsMergeLow(b, a);
	s128 hi;
	hi = wordsMergeHigh(origin, c);
	register s128 t0 __asm__("$9");
	t0 = wordsJoinLow(lo, lo2);
	s128 hi2;
	hi2 = wordsMergeHighFree(b, a);
	register s128 col __asm__("vf2");
	col = t0;
	register s128 t1 __asm__("$4");
	MMI_ASM("pcpyud %0, %1, %2" : "=r"(t1) : "r"(lo2), "r"(lo));
	VU0_ASM("vmulax.xyzw ACC, %0, %1x" : : "j"(col), "j"(src));
	s128 t2;
	t2 = wordsJoinLow(hi, hi2);
	col = t1;
	s128 t3;
	t3 = wordsJoinHigh(hi, hi2);
	VU0_ASM("vmadday.xyzw ACC, %0, %1y" : : "j"(col), "j"(src));
	work.inv[0] = a;
	col = t2;
	work.matrix[0] = a;
	accMaddZ(col, src);
	work.matrix[1] = b;
	col = vecFromBits(t3);
	work.matrix[2] = c;
	VU0_ASM("vmaddw.xyzw %0, %1, %0w" : "+j"(src) : "j"(col));
	work.inv[0] = t0;
	work.output = src;
	work.inv[1] = t1;
	work.inv[2] = t2;
	float x = work.trig[0];
	float z = work.trig[2];
	float y = work.trig[1];
	work.inv[3] = t3;
	result[0] = FastArcTan(fastSqrt(x * x + z * z), y);
	result[1] = -FastArcTan(work.trig[2], work.trig[0]);
}

GAME_SECTION(ApplyTaper) void ApplyTaper(Hero *hero, float decel)
{
	float len = RelativeXYComponent(hero, hero->move.taper);
	if (len > 0.001f) {
		ScaleRelativeZ(hero, hero->move.taper, hero->move.taper, 0.0f);
		float newLen = (len - decel) >? 0.0f;
		ScaleRelativeXY(hero, hero->move.taper, hero->move.taper, newLen);
		s128 behavior = hero->move.behavior.v;
		behavior = vecAdd3(behavior, hero->move.taper.v);
		hero->move.behavior.v = behavior;
	} else {
		register s128 zero __asm__("$0");
		hero->move.taper.v = zero;
	}
}

float SubRots(float, float, s32) __asm__("SubRots");

GAME_SECTION(ZRotDiffSpherical) float ZRotDiffSpherical(Hero *hero, vec4 &v, s32 turnDir)
{
	vec4 saved[1];
	mtx4 *m = &hero->invMtx;
	register s128 input __asm__("vf3") = v.v;
	register s128 a __asm__("vf2") = hero->invMtx.m_v0.v;
	s128 acc;
	VU0_OP("vmulax.xyzw ACC, %1, %2x" : "=j"(acc) : "j"(a), "j"(input) : "memory");
	s128 b = m->m_v1.v;
	acc = accMaddY(acc, b, input);
	register s128 c __asm__("vf2") = m->m_v2.v;
	s128 d = m->m_v3.v;
	VU0_OP("vmaddaz.xyzw ACC, %1, %2z" : "+j"(acc) : "j"(c), "j"(input));
	s128 out;
	s128 raw;
	out = accMaddW(d, input, acc);
	raw = out;
	register s128 y __asm__("$3");
	MMI_OP("prot3w %0, %1" : "=r"(y) : "r"(raw));
	float yy = vecLowFloatOrdered(y);
	float xx = vecLowFloat(raw);
	saved[0].v = raw;
	float angle = FastArcTan(xx, yy);
	return SubRots(angle, 0.0f, turnDir);
}

GAME_SECTION(KillSoundByID) void KillSoundByID(Hero *hero, s32 sound)
{
	sound_KillById(sound, hero->pMoby);
}

GAME_SECTION(KillLongSounds) void KillLongSounds(Hero *hero)
{
	KillSoundByID(hero, 25);
}

GAME_SECTION(PlayLoopSound) void PlayLoopSound(Hero *hero, s32 index, MobyInstance *moby, s32 sound)
{
	SOUND_PLAY_LOOP(hero->loopingSounds[index], moby, sound);
	hero->loopingSoundMobys[index] = moby;
}

GAME_SECTION(QueueSound) void QueueSound(Hero *hero, s32 sound, s32 timer, s32 flags)
{
	for (s32 i = 0; i < 2; ++i) {
		HeroQueuedSound *queued = &hero->queuedSounds[i];
		if (!queued->active) {
			queued->active = 1;
			queued->flags = flags;
			queued->timer = timer;
			queued->sound = sound;
			return;
		}
	}
}

#include "RemoteHero.h"
#include "../network/nwObjects.h"
#include "../network/nw.h"
extern tNW_Info g_nwInfo;
extern u32 g_NetMessageId[19];
extern GAMECAMERA GameCamera[];
void InitPadRing(PAD *) __asm__("InitPadRing");
void SetMobyLightCuboid(MobyInstance *) __asm__("SetMobyLightCuboid");
void GetMobyAmbientLights(MobyInstance *, s32 *, s32 *, s32 *) __asm__("GetMobyAmbientLights");
void PE_UpdateEnvEffectsForCameraWarp(s32) __asm__("PE_UpdateEnvEffectsForCameraWarp");
void MB_snapAnim(MobyInstance *, s32, float) __asm__("MB_snapAnim");
void GetGroundInfo(Hero *, s32) __asm__("GetGroundInfo");
void FPSCam_Init(FpsCamVars &, vec4 &, float, float, MobyInstance *) __asm__("FPSCam_Init");
void FPSCam_Reset(FpsCamVars &, vec4 &, float, float) __asm__("FPSCam_Reset");
void FPS_SetCamera(Hero *) __asm__("FPS_SetCamera");
void Camera_resetToFollow(s32, bool) __asm__("Camera_resetToFollow");
#define WARP_SLOT(h) ((s32 (*)(Hero *))((void **)(h)->__vtable)[19])(h)

extern u8 warpBootSettings[1] __asm__("bootSettings");
GAME_SECTION(Warp) void Warp(Hero *self, vec4 &position, vec4f &rotation, s32 to, s32 cut, s32 reset, bool resurrect, bool drop)
{
	typedef union warpFrame {
		volatile float trig[4];
		volatile s128 tmp[3];
		nwPlayerWarpMessage_t message;
	} warpFrame_t;
	warpFrame_t work;
	vec4 vtmp;
	float hr = ({
		union {
			float f;
			Hero *p;
		} u;
		u.p = self;
		u.f;
	});
	Hero *hero = ({
		union {
			float f;
			Hero *p;
		} u;
		u.f = hr;
		u.p;
	});
	vec4 *pos = &position;
	vec4f *rot = &rotation;
	register s32 state __asm__("$20") = to;
	register s32 cameraCut __asm__("$23") = cut;
	register s32 resetRing __asm__("$22") = reset;
	bool resurrecting = resurrect;
	if (drop && hero->isLocal && hero->flagMoby)
		DropFlag(hero, true);
	if (resetRing)
		InitPadRing(hero->pPad);
	if (hero->pVehicle) {
		SetMobyLightCuboid(hero->pMoby);
		register s32 local __asm__("$3") = hero->isLocal;
		if (local)
			PE_UpdateEnvEffectsForCameraWarp(WARP_SLOT(hero));
		return;
	}
	{
		register s128 raw __asm__("$2") = pos->v;
		register s32 outside __asm__("$3") = 0;
		float low = 2.0f;
		float x = vecLowFloat(raw);
		s128 point = raw;
		float high;
		float y;
		float z;
		if (x < low || x > (high = 1021.0f) || (y = ({
			                                        s128 bits;
			                                        bits = wordsYzx(point);
			                                        vecLowFloat(bits);
		                                        })) < low ||
		    y > high || (z = ({
			                 s128 bits;
			                 bits = wordsZFirst(point);
			                 vecLowFloat(bits);
		                 })) < low ||
		    z > high)
			outside = 1;
		register s32 check __asm__("$2") = (u8)outside;
		if (check) {
			register float minX __asm__("$2") = 2.0f;
			s128 a;
			a = vecFromBits(point);
			register s128 b __asm__("vf2");
			b = vecFromBits(minX);
			register float maxX __asm__("$3") = 1021.0f;
			a = vecMaxX(a, b);
			s32 minY = 0x40000000;
			VU0_ASM("qmtc2.ni %1,%0" : "=j"(b) : "r"(maxX));
			register s32 minZ __asm__("$2") = 0x40000000;
			register s128 c __asm__("vf3");
			c = vecCopy(a);
			register s32 maxY __asm__("$3") = 0x447f4000;
			vecStore(pos->v, a);
			c = vecMinX(c, b);
			b = vecCopy(c);
			a = vecFromBits(minY);
			((volatile vec4 *)pos)->v = c;
			b = vecMaxY(b, a);
			((volatile vec4 *)pos)->v = b;
			VU0_ASM("qmtc2.ni %1,%0" : "=j"(c) : "r"(maxY));
			VU0_ASM("vminix.y %0,%0,%1x" : "+j"(b) : "j"(c));
			a = b;
			VU0_ASM("qmtc2.ni %1,%0" : "=j"(c) : "r"(minZ));
			a = vecMaxZ(a, c);
			register float maxZ __asm__("$2") = 1021.0f;
			((volatile vec4 *)pos)->v = a;
			VU0_ASM("qmtc2.ni %1,%0" : "=j"(b) : "r"(maxZ));
			a = vecMinZ(a, b);
			pos->v = a;
		}
	}
	hero->failsafeRingValidSize = 0;
	vec4f *angles = &hero->rot;
	MobyInstance *m;
	__asm__("lw %0,%1" : "=r"(m) : "m"(hero->pMoby) : "memory");
	register s32 zero1 __asm__("$10") = 0;
	s128 vec;
	vec = vecLoadGpr(pos->v);
	float m1Ptr = ({
		union {
			float f;
			mtx4 *p;
		} u;
		u.p = &hero->mtx;
		u.f;
	});
	mtx4 *m1 = ({
		union {
			float f;
			mtx4 *p;
		} u;
		u.f = m1Ptr;
		u.p;
	});
	mtx4 *matrix;
	matrix = m1;
	register s32 zeroNext __asm__("$9");
	register s128 limit __asm__("$1");
	__asm__ volatile("lui %0,0x3f5d\n\tori %0,%0,0xb22d" : "=r"(limit));
	float threshold = vecLowFloatOrdered(limit);
	hero->pos.v = vec;
	m->pos.v = pos->v;
	*(s128 *)&hero->rot = *(s128 *)rot;
	{

		float rx = hero->rot.x;
		register s128 xBits __asm__("$3");
		FLOAT_BITS_ORDERED(xBits, rx);
		s128 sc;
		sc = xBits;
		s128 xPair;
		xPair = vecSinCos(sc);
		register s128 xCos __asm__("$2");
		MMI_ASM("prot3w %0,%1" : "=r"(xCos) : "r"(xPair));
		register float sx __asm__("$f8") = vecLowFloatOrdered(xPair);
		register float cx __asm__("$f4") = vecLowFloatOrdered(xCos);
		work.trig[0] = sx;
		work.trig[1] = cx;
		float ry = angles->y;
		register s128 yBits __asm__("$3");
		FLOAT_BITS_ORDERED(yBits, ry);
		sc = yBits;
		register s128 yPair __asm__("$3");
		yPair = vecSinCos(sc);
		register s128 yCos __asm__("$2");
		register float sy __asm__("$f0"), cy __asm__("$f6");
		MMI_ASM("prot3w %0,%2\n\tmtc1 %2,%1" : "=r"(yCos), "=f"(sy) : "r"(yPair));
		cy = vecLowFloat(yCos);
		work.trig[0] = sy;
		((float *)work.trig)[1] = cy;
		register float xsy __asm__("$f3") = sx * sy;
		float ysy = cx * sy;
		s32 zero0 = 0;
		sy = -sy;
		float rz = angles->z;
		register s32 zBits __asm__("$5");
		FLOAT_BITS_ORDERED(zBits, rz);
		register float z1 __asm__("$f2") = cy * sx;
		sc = vecFromBits(zBits);
		float z2 = cx * cy;
		register s32 bz0 __asm__("$9");
		FLOAT_BITS_ORDERED(bz0, sy);
		register s128 zPair __asm__("$5");
		zPair = vecSinCos(sc);
		s128 zw0;
		zw0 = wordsMergeLowNew(zero0, bz0);
		register float sz __asm__("$f7") = vecLowFloatOrdered(zPair);
		register s128 zCos __asm__("$2");
		MMI_ASM("prot3w %0,%1" : "=r"(zCos) : "r"(zPair));
		register s32 bz1 __asm__("$11");
		FLOAT_BITS_ORDERED(bz1, z1);
		register float cz __asm__("$f0") = vecLowFloatOrdered(zCos);
		register float pos1 __asm__("$f10") = xsy * sz;
		float neg = -cz;
		register s128 zw1 __asm__("$4");
		MMI_ASM("pextlw %0,%1,%2" : "=r"(zw1) : "r"(zero1), "r"(bz1));
		float sub1 = cx * sz;
		work.trig[1] = cz;
		xsy = cz * xsy;
		work.trig[0] = sz;
		cx = cx * cz;
		register float pos2 __asm__("$f11") = ysy * sz;
		neg *= sx;
		sx *= sz;
		ysy *= cz;
		xsy -= sub1;
		cx += pos1;
		register s32 bz2 __asm__("$9");
		FLOAT_BITS_ORDERED(bz2, z2);
		ysy += sx;
		register s128 zw2 __asm__("$5");
		MMI_ASM("pextlw %0,%1,%2" : "=r"(zw2) : "r"(zero1), "r"(bz2));
		neg += pos2;
		register s32 b1y __asm__("$10");
		FLOAT_BITS_ORDERED(b1y, cx);
		register s32 b1x __asm__("$11");
		FLOAT_BITS_ORDERED(b1x, xsy);
		register s128 xy1 __asm__("$2");
		xy1 = wordsMergeLow(b1y, b1x);
		cz = cy * cz;
		cy *= sz;
		MMI_ASM("pcpyld %0,%1,%2" : "=r"(zw1) : "r"(zw1), "r"(xy1));
		register s32 b2y __asm__("$10");
		FLOAT_BITS_ORDERED(b2y, neg);
		register s32 b2x __asm__("$11");
		FLOAT_BITS_ORDERED(b2x, ysy);

		register s128 xy2 __asm__("$2");
		xy2 = wordsMergeLow(b2y, b2x);
		hero->mtx.m_v1.v = zw1;
		MMI_ASM("pcpyld %0,%1,%2" : "=r"(zw2) : "r"(zw2), "r"(xy2));
		register s32 b0x __asm__("$11");
		FLOAT_BITS_ORDERED(b0x, cz);
		register s32 b0y __asm__("$2");
		FLOAT_BITS_ORDERED(b0y, cy);
		register s128 xy0 __asm__("$3");
		xy0 = wordsMergeLow(b0y, b0x);
		hero->mtx.m_v2.v = zw2;
		MMI_ASM("pcpyld %0,%1,%2" : "=r"(zw0) : "r"(zw0), "r"(xy0));
		zeroNext = 0;
		VU0_ASM("sq %2,%0\n\tsqc2 vf0,48(%3)" : "=m"(hero->mtx.m_v0.v), "=m"(m1->m_v3.v) : "r"(zw0), "r"(m1Ptr));
	}
	{

		float rx = hero->rot.x;
		register s128 xBits __asm__("$3");
		FLOAT_BITS_ORDERED(xBits, rx);
		MobyInstance *target = hero->pMoby;
		register s128 sc __asm__("vf15");
		sc = xBits;
		s128 xPair;
		xPair = vecSinCos(sc);
		register s128 xCos __asm__("$2");
		MMI_ASM("prot3w %0,%1" : "=r"(xCos) : "r"(xPair));
		float sx = vecLowFloatOrdered(xPair);
		register float cx __asm__("$f3") = vecLowFloatOrdered(xCos);
		work.trig[0] = sx;
		work.trig[1] = cx;
		float ry = angles->y;
		register s128 yBits __asm__("$3");
		FLOAT_BITS_ORDERED(yBits, ry);
		sc = yBits;
		register s128 yPair __asm__("$3");
		yPair = vecSinCos(sc);
		register s128 yCos __asm__("$2");
		register float sy __asm__("$f0"), cy __asm__("$f4");
		MMI_ASM("prot3w %0,%2\n\tmtc1 %2,%1" : "=r"(yCos), "=f"(sy) : "r"(yPair));
		__asm__("mtc1 %3,%0\n\tswc1 %4,%1\n\tswc1 %0,%2"
		        : "=f"(cy), "=m"(work.trig[0]), "=m"(work.trig[1])
		        : "r"(yCos), "f"(sy));
		register float xsy __asm__("$f2") = sx * sy;
		register float ysy __asm__("$f7") = cx * sy;
		register s32 zero0 __asm__("$2") = 0;
		sy = -sy;
		float rz;
		HERO_LOAD_FLOAT_ORDERED(rz, angles->z);
		float z1 = cy * sx;
		register s128 zBits __asm__("$5");
		FLOAT_BITS_ORDERED(zBits, rz);
		sc = zBits;
		register float z2 __asm__("$f6") = cx * cy;
		register s32 bz0 __asm__("$8");
		FLOAT_BITS_ORDERED(bz0, sy);
		register s128 zPair __asm__("$5");
		VU0_ASM("vcallms %2\n\tqmfc2.i %0,%1" : "=r"(zPair), "+j"(sc) : "i"(VU0_SIN_COS));
		register s128 zw0 __asm__("$6");
		MMI_ASM("pextlw %0,%1,%2" : "=r"(zw0) : "r"(zero0), "r"(bz0));
		float sz = vecLowFloatOrdered(zPair);
		register s32 bz1 __asm__("$10");
		bz1 = floatBits(z1);
		s128 zCos;
		zCos = wordsYzx(zPair);
		register float cz __asm__("$f0") = vecLowFloatOrdered(zCos);
		float pos1 = xsy * sz;
		register float sub1 __asm__("$f5") = cx * sz;
		register s128 zw1 __asm__("$5");
		MMI_ASM("pextlw %0,%1,%2" : "=r"(zw1) : "r"(zeroNext), "r"(bz1));
		xsy = cz * xsy;
		((float *)work.trig)[1] = cz;
		cx = cx * cz;
		work.trig[0] = sz;
		register s32 bz2 __asm__("$11");
		FLOAT_BITS_ORDERED(bz2, z2);
		register float neg __asm__("$f1") = -cz;
		s128 zw2;
		MMI_ASM("pextlw %0,%1,%2" : "=r"(zw2) : "r"(zeroNext), "r"(bz2));
		float pos2 = ysy * sz;
		__asm__ volatile("sub.s %0,%0,%1" : "+f"(xsy) : "f"(sub1));
		__asm__ volatile("add.s %0,%0,%1" : "+f"(cx) : "f"(pos1));
		ysy *= cz;
		cz = cy * cz;
		neg *= sx;
		register float b1y __asm__("$9");
		b1y = cx;
		register float b1x __asm__("$10");
		b1x = xsy;
		cy *= sz;
		s128 xy1;
		MMI_ASM("pextlw %0,%1,%2" : "=r"(xy1) : "r"(b1y), "r"(b1x));
		sx *= sz;
		zw1 = wordsJoinLow(zw1, xy1);
		register s32 b0x __asm__("$2");
		FLOAT_BITS_REG(b0x, cz);
		neg += pos2;
		target->rMtx.m_v1.v = zw1;
		ysy += sx;
		register s32 b0y __asm__("$11");
		FLOAT_BITS_REG(b0y, cy);
		register s128 xy0 __asm__("$3");
		xy0 = wordsMergeLow(b0y, b0x);
		MMI_ASM("pcpyld %0,%1,%2" : "=r"(zw0) : "r"(zw0), "r"(xy0));
		register s32 b2x __asm__("$10");
		FLOAT_BITS_ORDERED(b2x, ysy);
		register s32 b2y __asm__("$3");
		FLOAT_BITS_ORDERED(b2y, neg);
		register s128 xy2 __asm__("$2");
		xy2 = wordsMergeLow(b2y, b2x);
		target->rMtx.m_v0.v = zw0;
		MMI_ASM("pcpyld %0,%1,%2" : "=r"(zw2) : "r"(zw2), "r"(xy2));
		target->rMtx.m_v2.v = zw2;
	}

	float upZ = ((vec4f *)&hero->mtx.m_v2)->z;
	((volatile Hero *)hero)->fps.fVars.facing_dir.v = hero->mtx.m_v0.v;
	float zVal = hero->rot.z;
	__asm__("swc1 %1,%0" : "=m"(hero->fps.fVars.z_rot) : "f"(zVal) : "memory");
	hero->fps.fVars.y_rot = 0.0f;
	if (upZ < threshold)
		hero->gravityType = 1;
	{
		register s128 xy __asm__("$3"), zw __asm__("$2"), packet __asm__("$11");
		register s32 zeroY __asm__("$5") = fastZeroOrdered();
		register s32 zeroX __asm__("$4") = fastZeroOrdered();
		MMI_ASM("pextlw %0,%1,%2" : "=r"(xy) : "r"(zeroY), "r"(zeroX));
		register s32 zeroW __asm__("$7") = fastZeroOrdered();
		register s32 lift __asm__("$6") = 0x3f333333;
		MMI_ASM("pextlw %0,%1,%2" : "=r"(zw) : "r"(zeroW), "r"(lift));
		packet = wordsJoinLow(zw, xy);
		s128 col0;
		col0 = vecLoad(hero->mtx.m_v0.v);
		s128 offset = packet;
		void **table = (void **)hero->__vtable;
		hero->cg.v = offset;
		accMulX(col0, offset);
		s128 origin;
		origin = vecLoad(hero->pos.v);
		Hero *arg = hero;
		s128 col1 = matrix->m_v1.v;
		register s128 col2 __asm__("vf2") = matrix->m_v2.v;
		accMaddY(col1, offset);
		VU0_ASM("vmaddaz.xyzw ACC,%0,%1z" : : "j"(col2), "j"(offset));
		s128 dest = matrix->m_v3.v;
		dest = accMaddWRow(dest, offset);
		work.tmp[0] = dest;
		((volatile Hero *)hero)->cg.v = dest;
		dest = vecAdd3(dest, origin);
		hero->cg.v = dest;
		((void (*)(Hero *))table[14])(arg);
	}
	DeleteMotionBlur(hero->motionBlur);
	DeleteMotionBlur(hero->wrenchMotionBlur);
	s32 flags = hero->track.flags;
	s32 first = ~1;
	s32 second = ~2;
	register s32 off __asm__("$4") = 1;
	flags &= first;
	hero->ground.offGood = off;
	flags &= second;
	hero->track.pMoby = 0;
	hero->pHeadTargetMoby = 0;
	hero->track.flags = flags;
	EndFiringAnim(hero);
	ResetTweakers(hero);
	if (state != -1)
		((void (*)(Hero *, s32, s32, s32, s32))((void **)hero->__vtable)[15])(hero, state, 1, 1, 1);
	MobyInstance *wrench = 0;
	if (hero->gadgets[0].state == 2)
		wrench = hero->gadgets[0].pMoby;
	if (MobyIsWrench(hero, wrench))
		MB_snapAnim(wrench, 1, 0.0f);
	if (hero->stateType == 17) {
		if (hero->isLocal)
			GameCamera[WARP_SLOT(hero)].CamUnderWater = 1;
	} else if (hero->isLocal)
		GameCamera[WARP_SLOT(hero)].CamUnderWater = 0;
	GetGroundInfo(hero, 1);
	s128 ones;
	{
		s128 ground = hero->ground.point.v;
		s128 sum;
		sum = vecOne();
		register s128 diff __asm__("vf1") = hero->pos.v;
		diff = vecSub3(diff, ground);
		diff = vecSquare(diff);
		sum = vecSum3(sum, diff);
		qSqrt(sum);
		work.tmp[1] = sum;
		qWait();
		diff = qRead();
		float min = 1.0f;
		s128 raw;
		raw = diff;
		float size = vecLowFloatOrdered(raw);
		ones = vecOne();
		((s128 *)work.tmp)[2] = diff;
		if (size < min)
			hero->pos.v = hero->ground.point.v;
	}
	s32 idx;
	__asm__("lw %0,%1" : "=r"(idx) : "m"(hero->mpIndex));
	float addr = ({
		union {
			float f;
			u8 *p;
		} u;
		u.p = warpBootSettings;
		u.f;
	});
	u8 *settingsBase = ({
		union {
			float f;
			u8 *p;
		} u;
		u.f = addr;
		u.p;
	});
	s32 mode = (settingsBase + idx)[0xa8];
	s32 firstPerson = 1;
	float ofs = 1.15f;
	float range = hero->fps.fVars.range;
	if (mode == firstPerson)
		ofs = 2.0f;
	((volatile Hero *)hero)->fps.camHeroOfs = ofs;
	s128 up;
	up = *(volatile s128 *)&matrix->m_v2.v;
	float adjust = ((volatile Hero *)hero)->fps.camHeroOfs;
	s32 raw;
	raw = floatBits(adjust);
	s128 delta;
	delta = up;
	s128 scale;
	scale = vecFromBits(raw);
	s128 sq;
	sq = vecSquare(delta);
	sq = vecSum3Self(sq, ones);
	qRsqrt(scale, sq);
	s64 check;
	check = vecBits(sq);
	((s128 *)work.tmp)[0] = sq;
	if (check) {
		qWait();
		delta = up;
		delta = qScale3(delta);
		vtmp.v = delta;
	} else {
		delta = vecZero3();
		vtmp.v = delta;
	}
	register vec4 *initPos __asm__("$5") = &vtmp;
	register FpsCamVars *initCam __asm__("$4") = &hero->fps.fVars;
	float ry = 0.0f;
	vec4 *camPos = initPos;
	FpsCamVars *cam = initCam;
	s128 origin = hero->pos.v;
	delta = vecAdd3(delta, origin);
	float rz = hero->rot.z;
	MobyInstance *moby = hero->mobys.hero;
	vtmp.v = delta;
	FPSCam_Init(*initCam, *initPos, rz, ry, moby);
	if (hero->isLocal)
		hero->fps.fVars.cam_slot = WARP_SLOT(hero);
	else
		hero->fps.fVars.cam_slot = 0;
	hero->fps.ignoreGroundHeight = 0;
	hero->fps.fVars.camSettingsIndex = hero->mpIndex;
	u16 camFlags;
	if (((vec4f *)&hero->mtx.m_v2)->z > 0.99f)
		camFlags = ((volatile Hero *)hero)->fps.fVars.flags | 2;
	else
		camFlags = ((volatile Hero *)hero)->fps.fVars.flags & ~2;
	__asm__ volatile("sh %1,%0" : "=m"(hero->fps.fVars.flags) : "r"(camFlags));
	float resetZ = ((volatile Hero *)hero)->rot.z;
	FpsCamVars *rc = cam;
	float resetY = 0.0f;
	vec4 *rp = camPos;
	FPSCam_Reset(*rc, *rp, resetZ, resetY);
	FPS_SetCamera(hero);
	hero->camera->disableBlendTimer = 1;
	hero->fps.fVars.range = range;
	if (cameraCut && hero->isLocal)
		Camera_resetToFollow(hero->camera->pCurrentUpdCam->gameCamIdx, true);
	SetMobyLightCuboid(hero->pMoby);
	GetMobyAmbientLights(hero->pMoby, &hero->rAmb, &hero->gAmb, &hero->bAmb);
	if (hero->isLocal) {
		nwPlayerWarpMessage_t &msg = work.message;
		msg.netPlayerIndex = hero->mpIndex;
		FastMemCopy(&msg.playerPos, pos, 12);
		FastMemCopy(&msg.playerRot, rot, 12);
		tNW_Info *net = &g_nwInfo;
		s32 baseHack = hero->inBaseHack;
		s32 seq = ((LocalHero *)hero)->curPadMsgSequenceNum;
		s32 only = net->onlyLocalPlayers;
		msg.resetPadRing = resetRing;
		__asm__("sh %2,%0\n\tsb %3,%1"
		        : "=m"(msg.state), "=m"(msg.isResurrecting)
		        : "r"(state), "r"(resurrecting));
		msg.dontKillMeInBaseHack = baseHack;
		msg.playerSeq = seq;
		if (!only)
			NetSendApplicationMessage((u8)net->m_RussiaHouseTransportFlagHack | 0x40, net->MyConnectionIndex, -1,
			                          g_NetMessageId[5], sizeof(msg), &msg);
		register s128 point __asm__("$2") = hero->pos.v;
		register float localHero __asm__("$4") = ({
			union {
				Hero *h;
				float f;
			} u;
			u.h = hero;
			u.f;
		});
		s128 zb;
		zb = wordsZFirstFree(point);
		float z = vecLowFloatOrdered(zb);
		float x = vecLowFloatOrdered(point);
		register s128 yb __asm__("$3");
		MMI_ASM("prot3w %0,%1" : "=r"(yb) : "r"(point));
		float y = vecLowFloatOrdered(yb);
		hero->cheatX = x;
		hero->cheatY = y;
		hero->cheatZ = z;
		PE_UpdateEnvEffectsForCameraWarp(((s32 (*)(Hero *))((void **)hero->__vtable)[19])(({
			union {
				Hero *h;
				float f;
			} u;
			u.f = localHero;
			u.h;
		})));
	}
}

#undef WARP_SLOT

void ScaleMotion(Hero *, float) __asm__("ScaleMotion");
s32 EdgeStop(Hero *, float, float, float) __asm__("EdgeStop");

GAME_SECTION(EdgeStop) s32 EdgeStop(Hero *hero, float lookAhead, float minForwardDist, float lookDown)
{
	vec4 top, bot;
	if (RelativeXYComponent(hero, hero->move.behavior) == 0.0f) return 0;
	if (hero->stickStrength > 0.5f && hero->stateType != HERO_TYPE_ATTACK && !hero->timers.edgeStop && !hero->hotspots.magnetic) return 0;
	if (hero->ground.offGood && hero->state != HERO_STATE_CHARGE) return 0;
	float zero = 0.0f;
	register s32 raw __asm__("$3");
	FLOAT_BITS_ORDERED(raw, lookAhead);
	register s64 bits __asm__("$2") = raw;
	s128 move = hero->move.behavior.v;
	s128 factor;
	VU0_OP("qmtc2.ni %1, %0" : "=j"(factor) : "r"(bits));
	move = vecScale3Free(move, factor);
	top.v = move;
	if (minForwardDist > zero && RelativeXYComponent(hero, top) < minForwardDist) {
		ScaleRelativeXY(hero, top, top, zero);
		ForwardThrust(hero, top, top, minForwardDist);
	}
	ScaleRelativeZ(hero, top, top, 0.0f);
	s32 screech = 1;
	vec4 *other = &bot;
	s128 origin = hero->pos.v;
	s128 end = top.v;
	end = vecAdd3Free(end, origin);
	top.v = end;
	other->v = end;
	VerticalThrust(hero, top, top, 0.3f);
	VerticalThrust(hero, *other, *other, -lookDown);
	if (CollLine_Fix(&top, other, 4, hero->pMoby, 0) && CollOutput.poly > 0) {
		if (Slope(hero, CollOutput.normal) <= 0.87266463f || hero->state == HERO_STATE_CHARGE) screech = 0;
	}
	if (!screech) return 0;
	ScaleMotion(hero, 0.0f);
	return 1;
}

void SpawnLavaDeathParts(Hero *) __asm__("SpawnLavaDeathParts");

GAME_SECTION(SpawnLavaDeathParts) void SpawnLavaDeathParts(Hero *hero)
{
	s32 i = 9;
	float divisor = 1000.0f;
	do {
		volatile float trig[2];
		vec4 pos;
		vec4 vel;
		s32 startScale = (s32)(MB_randRange(4200.0f, 7350.0f) / divisor);
		s32 maxScale = (s32)(MB_randRange(21000.0f, 31500.002f) / divisor);
		register float scale __asm__("$f13") = NtscPalSpeedPerSecAdjuster;
		float adjust = hero->heroSpeedAdjuster;
		register float low __asm__("$f12") = 0.15f;
		register float high __asm__("$f2") = 0.7f;
		float minSpeed = scale * low;
		register float maxSpeed __asm__("$f13") = scale * high;
		float speed = MB_randRange(minSpeed * adjust, maxSpeed * adjust);
		register s128 v __asm__("vf1") = hero->pos.v;
		pos.v = v;
		register s32 level __asm__("$2") = 6;
		if (Level != level) {
			s32 height = *(s32 *)&hero->ground.quicksandHeight;
			s128 h;
			h = vecFromBits(height);
			v = vecSetZ(v, h);
			pos.v = v;
		}
		--i;
		float ang = MB_randRot();
		float elv = MB_randRange(0.34906584f, 1.3962634f);
		float radius = MB_randRange(0.05f, hero->coll.radius + 0.2f);
		register MathUtilities *util __asm__("$4") = &MU;
		register float elevation __asm__("$f14"), magnitude __asm__("$f12");
		HERO_LAVA_ARGS(elevation, magnitude, elv, speed);
		s128 velocity = util->GetVectorSphere(magnitude, ang, elevation);
		register s128 bits __asm__("$3"); FLOAT_BITS_REG(bits, ang);
		vel.v = velocity;

		s128 sc;
		sc = bits;
		register s128 point __asm__("vf1") = pos.v;
		s128 packet;
		packet = vecSinCos(sc);

		union {
			float f;
			s32 i;
		} colorBits;
		colorBits.i = 0x70000000;
		register float alpha __asm__("$6") = colorBits.f;
		register float sine __asm__("$f1");
		s128 rot;
		float cosine;
		sine = vecLowFloatOrdered(packet);
		rot = wordsYzx(packet);
		HERO_READ_COSINE(cosine, rot);
		float y = sine * radius;
		register float x __asm__("$f20") = cosine * radius;
		register s32 start __asm__("$9") = startScale;
		register s32 maximum __asm__("$10") = maxScale;
		trig[0] = sine;
		register s32 ybits __asm__("$7") = floatBits(y);
		colorBits.f = alpha;
		register s32 color __asm__("$6") = colorBits.i | 0xc0f0;
		register s32 xbits __asm__("$5");
		FLOAT_BITS_ORDERED(xbits, x);
		register s32 life __asm__("$8") = 40;
		register s128 xy __asm__("$2");
		MMI_ASM("pextlw %0, %1, %2" : "=r"(xy) : "r"(ybits), "r"(xbits));
		HERO_STORE_TRIG(trig[1], cosine);
		xy = wordsClearHighFree(xy);
		s128 delta;
		delta = xy;
		VU0_OP("vadd.xy %0, %0, %1" : "+j"(point) : "j"(delta));
		pos.v = point;
		SpawnPart_004(pos, vel, color, 0x70f0, life, start, maximum, 1);
	} while (i >= 0);
}

s32 RotZAdder GAME_GP_DATA = 0;
s32 RotYAdder GAME_GP_DATA = 0;
void CreateMotionBlur(MobyInstance *, MotionBlur &) __asm__("CreateMotionBlur");
void AddMotionBlurElem(MotionBlur &, s32, s32, float) __asm__("AddMotionBlurElem");
void ThrowWrench(Hero *) __asm__("ThrowWrench");

typedef struct update6315 {
	/* 0x00 */ mtx4 blurMat;
	/* 0x40 */ vec4 vel;
	/* 0x50 */ vec4 targetPos;
	/* 0x60 */ float speed;
	/* 0x64 */ float decel;
	/* 0x68 */ s32 returnTimer;
	/* 0x6c */ s32 soundReplayTimer;
	/* 0x70 */ float blurCnt;
	/* 0x74 */ s16 attackIdCnt;
	/* 0x76 */ s16 autoRebound;
	/* 0x78 */ s16 lastSeq;
	/* 0x7a */ s16 lastThrowDamageId;
	/* 0x7c */ s16 attackId;
	/* 0x7e */ s16 targetPosValid;
} update6315_t;
typedef char checkWrenchSize[sizeof(update6315_t) == 0x80 ? 1 : -1];
typedef char checkWrenchRebound[(s32)&((update6315_t *)0)->autoRebound == 0x76 ? 1 : -1];

GAME_SECTION(ThrowWrench) void ThrowWrench(Hero *hero)
{
	typedef struct wrenchFrame {
		/* 0x00 */ vec4f angles;
		/* 0x10 */ s128 delta[3];
		/* 0x40 */ volatile float trig[4];
		/* 0x50 */ s128 matrix[3];
	} wrenchFrame_t;
	wrenchFrame_t work;
	if (hero->gadgets[0].detached) return;
	hero->chargeDoubleTapTimer = 0;
	if (hero->flagMoby) DropFlag(hero, false);
	s32 aim = 1;
	if (hero->fps.active == 2)
		aim = 1;
	else
		aim = 0;
	if (hero->state == HERO_STATE_LOOK || hero->state == HERO_STATE_TARGETING || hero->lookAndThrowWrench) {
		s32 early = hero->timers.state < 21;
		aim = early ^ 1;
	}
	if (aim) {
		*(volatile float *)&hero->attack.aimAngz = FastAddRots(hero->camRot.z, RotZAdder * 0.017453292f);
		hero->attack.aimAngy = FastAddRots(-hero->camRot.y, RotYAdder * 0.017453292f);
	}
	MobyInstance *m = hero->gadgets[0].pMoby;
	if (!MobyIsWrench(hero, m)) return;
	hero->gadgets[0].detached = 1;
	m->state = 10;
	m->stateTimer = 0;
	update6315_t *vars = (update6315_t *)m->pVar;
	if (hero->coll.distToWall < 1.2f && hero->coll.wallSlope > 0.66322511f && !hero->coll.wallIsCrate)
		vars->autoRebound = 1;
	vec4 *direction = &vars->vel;
	register s128 zeroBits __asm__("$0");
	vars->vel.v = zeroBits;
	if (!aim) {
		ForwardThrust(hero, *direction, *direction, 1.0f);
		*(s128 *)&work.angles = zeroBits;
	} else {
		vars->vel.v = MU.GetVectorSphere(1.0f, hero->attack.aimAngz, hero->attack.aimAngy);
		*(s128 *)&work.angles = zeroBits;
	}
	register s128 sc __asm__("vf15");
	float dx = work.angles.x;
	register s32 xBits __asm__("$4");
	FLOAT_BITS_ORDERED(xBits, dx);
	float dy = work.angles.y;
	sc = vecFromBits(xBits);
	register s32 yBits __asm__("$5");
	FLOAT_BITS_ORDERED(yBits, dy);
	s128 xPair;
	xPair = vecSinCos(sc);
	float dz = work.angles.z;
	sc = vecFromBits(yBits);
	s128 zBits;
	FLOAT_BITS_ORDERED(zBits, dz);
	s128 yPair;
	yPair = vecSinCos(sc);
	s128 xCos;
	xCos = wordsYzx(xPair);
	sc = zBits;
	register float cx __asm__("$f7") = vecLowFloatOrdered(xCos);
	float sx = vecLowFloatOrdered(xPair);
	float sy = vecLowFloatOrdered(yPair);
	s128 zPair;
	VU0_ASM("vcallms %2\n\tqmfc2.i %0, %1" : "=r"(zPair), "+j"(sc) : "i"(VU0_SIN_COS));
	register float sxsy __asm__("$f1") = sx * sy;
	s128 zCos;
	zCos = wordsYzx(zPair);
	register float cxsy __asm__("$f2") = cx * sy;
	register float cz __asm__("$f6") = vecLowFloatOrdered(zCos);
	register float sz __asm__("$f3") = vecLowFloatOrdered(zPair);
	register float neg __asm__("$f5") = -cz;
	s128 yCos;
	yCos = wordsYzx(yPair);
	float k = sxsy * sz;
	float cy = vecLowFloatOrdered(yCos);
	register float l __asm__("$f12") = cxsy * sz;
	work.trig[1] = cx;
	float p = cx * sz;
	((float*)work.trig)[0] = sx;
	register float mm __asm__("$f0") = cx * cz;
	work.trig[0] = sy;
	sxsy = cz * sxsy;
	((float*)work.trig)[1] = cy;
	cxsy *= cz;
	work.trig[0] = sz;
	register float n __asm__("$f9") = sx * sz;
	work.trig[1] = cz;
	neg *= sx;
	sxsy -= p;
	mm += k;
	cxsy += n;
	neg += l;
	cx *= cy;
	register s32 aY __asm__("$4");
	FLOAT_BITS_ORDERED(aY, mm);
	register s32 aX __asm__("$6");
	FLOAT_BITS_ORDERED(aX, sxsy);
	s128 aXY;
	aXY = wordsMergeLow(aY, aX);
	register s32 bY __asm__("$7");
	FLOAT_BITS_ORDERED(bY, neg);
	register s32 bX __asm__("$8");
	FLOAT_BITS_ORDERED(bX, cxsy);
	register s128 bXY __asm__("$3");
	bXY = wordsMergeLow(bY, bX);
	sy = -sy;
	register s32 zero __asm__("$7") = 0;
	register s32 bZ __asm__("$8");
	FLOAT_BITS_ORDERED(bZ, cx);
	register s128 bZW __asm__("$2");
	MMI_ASM("pextlw %0, %1, %2" : "=r"(bZW) : "r"(zero), "r"(bZ));
	cz = cy * cz;
	register s128 bRow __asm__("$4");
	MMI_ASM("pcpyld %0, %1, %2" : "=r"(bRow) : "r"(bZW), "r"(bXY));
	sz = cy * sz;
	s128 d2;
	d2 = vecFromBits(bRow);
	register s32 cZ __asm__("$6");
	cZ = floatBits(sy);
	register s128 cZW __asm__("$4");
	MMI_ASM("pextlw %0, %1, %2" : "=r"(cZW) : "r"(zero), "r"(cZ));
	cy *= sx;
	register s32 cY __asm__("$7");
	FLOAT_BITS_ORDERED(cY, sz);
	register s32 cX __asm__("$8");
	FLOAT_BITS_ORDERED(cX, cz);
	register s128 cXY __asm__("$2");
	cXY = wordsMergeLow(cY, cX);
	work.delta[2] = d2;
	register s128 cRow __asm__("$3");
	MMI_ASM("pcpyld %0, %1, %2" : "=r"(cRow) : "r"(cZW), "r"(cXY));
	register s32 aZ __asm__("$8");
	FLOAT_BITS_ORDERED(aZ, cy);
	s128 d0;
	d0 = cRow;
	register s32 anotherZero __asm__("$4") = 0;
	register s128 aZW __asm__("$3");
	MMI_ASM("pextlw %0, %1, %2" : "=r"(aZW) : "r"(anotherZero), "r"(aZ));
	work.delta[0] = d0;
	s128 aRow;
	aRow = wordsJoinLow(aZW, aXY);
	register s128 d1 __asm__("vf5");
	d1 = aRow;
	work.delta[1] = d1;
	s128 v2;
	if (aim) {
		register float rx __asm__("$f11") = hero->camRot.x;
		s32 rxBits;
		rxBits = floatBits(rx);
		register float ry __asm__("$f14") = hero->camRot.y;
		sc = vecFromBits(rxBits);
		register s32 ryBits __asm__("$5");
		FLOAT_BITS_ORDERED(ryBits, ry);
		s128 rxPair;
		rxPair = vecSinCos(sc);
		float rz = hero->camRot.z;
		sc = vecFromBits(ryBits);
		register s128 rzBits __asm__("$4");
		FLOAT_BITS_ORDERED(rzBits, rz);
		s128 ryPair;
		ryPair = vecSinCos(sc);
		register s128 rxCos __asm__("$3");
		MMI_ASM("prot3w %0, %1" : "=r"(rxCos) : "r"(rxPair));
		sc = rzBits;
		register float sinX __asm__("$f5") = vecLowFloatOrdered(rxPair);
		register float cosX __asm__("$f6") = vecLowFloatOrdered(rxCos);
		register float sinY __asm__("$f2") = vecLowFloatOrdered(ryPair);
		register s128 rzPair __asm__("$4");
		VU0_ASM("vcallms %2\n\tqmfc2.i %0, %1" : "=r"(rzPair), "+j"(sc) : "i"(VU0_SIN_COS));
		register float xsy __asm__("$f3") = sinX * sinY;
		register float ysy __asm__("$f4") = cosX * sinY;
		s128 rzCos;
		rzCos = wordsYzx(rzPair);
		register float cosZ __asm__("$f9") = vecLowFloatOrdered(rzCos);
		work.trig[0] = sinX;
		register float sinZ __asm__("$f1") = vecLowFloatOrdered(rzPair);
		s128 ryCos;
		ryCos = wordsYzxFree(ryPair);
		work.trig[0] = sinY;
		register float cosY __asm__("$f10") = vecLowFloatOrdered(ryCos);
		*(volatile float *)&work.angles.x = rx;
		float u = xsy * sinZ;
		float v = cosX * sinZ;
		work.angles.z = rz;
		register float w __asm__("$f13") = ysy * sinZ;
		((float*)work.trig)[0] = sinZ;
		register float t __asm__("$f11") = sinX * sinZ;
		register s32 baseZero __asm__("$5") = 0;
		sinY = -sinY;
		HERO_STORE_TRIG(work.trig[1], cosX);
		register float z0 __asm__("$f8") = cosX * cosZ;
		HERO_STORE_TRIG(work.trig[1], cosY);
		register float axisX = cosY * cosZ;
		work.angles.y = ry;
		sinZ = cosY * sinZ;
		HERO_STORE_TRIG(work.trig[1], cosZ);
		register float negZ __asm__("$f7") = -cosZ;
		xsy = cosZ * xsy;
		register s32 row0Z __asm__("$6");

		register s128 row0ZW __asm__("$3");
		FLOAT_BITS_ORDERED(row0Z, sinY);
		MMI_ASM("pextlw %0, %1, %2" : "=r"(row0ZW) : "r"(baseZero), "r"(row0Z));
		negZ *= sinX;
		register s32 row0Y __asm__("$7");
		FLOAT_BITS_ORDERED(row0Y, sinZ);
		register s32 row0X __asm__("$8");
		FLOAT_BITS_ORDERED(row0X, axisX);
		xsy -= v;
		register s128 row0XY __asm__("$2");
		row0XY = wordsMergeLow(row0Y, row0X);
		z0 += u;
		register s128 row0 __asm__("$4");
		MMI_ASM("pcpyld %0, %1, %2" : "=r"(row0) : "r"(row0ZW), "r"(row0XY));
		sinX = cosY * sinX;
		register s128 v0 __asm__("vf4");
		v0 = vecFromBits(row0);
		ysy *= cosZ;
		register s32 zero1 __asm__("$7") = 0;
		register s32 row1Y __asm__("$5");
		FLOAT_BITS_ORDERED(row1Y, z0);
		accMulX(v0, d0);
		register s32 row1X __asm__("$6");
		FLOAT_BITS_ORDERED(row1X, xsy);
		register s128 row1XY __asm__("$3");
		row1XY = wordsMergeLow(row1Y, row1X);
		ysy += t;
		register s32 row1Z __asm__("$8");
		FLOAT_BITS_ORDERED(row1Z, sinX);
		negZ += w;
		register s128 row1ZW __asm__("$2");
		row1ZW = wordsMergeLow(zero1, row1Z);
		register s128 row1 __asm__("$4");
		MMI_ASM("pcpyld %0, %1, %2" : "=r"(row1) : "r"(row1ZW), "r"(row1XY));
		cosX *= cosY;
		register s128 v1 __asm__("vf3");
		v1 = row1;
		register s32 row2X __asm__("$7");
		FLOAT_BITS_ORDERED(row2X, ysy);
		register s32 row2Y __asm__("$6");
		FLOAT_BITS_ORDERED(row2Y, negZ);
		register s32 zero2 __asm__("$8") = 0;
		register s128 row2XY __asm__("$3");
		row2XY = wordsMergeLow(row2Y, row2X);
		VU0_ASM("vmadday.xyzw ACC, %0, %1y" : : "j"(v1), "j"(d0));
		register s32 row2Z __asm__("$4");
		FLOAT_BITS_ORDERED(row2Z, cosX);
		register s128 row2ZW __asm__("$2");
		row2ZW = wordsMergeLow(zero2, row2Z);
		work.matrix[0] = v0;
		register s128 row2 __asm__("$5");
		MMI_ASM("pcpyld %0, %1, %2" : "=r"(row2) : "r"(row2ZW), "r"(row2XY));
		work.matrix[1] = v1;
		v2 = vecFromBits(row2);
		d0 = accMaddZEndSelf(d0, v2);
		work.matrix[2] = v2;
		accMulX(v0, d1);
		work.delta[0] = d0;
		accMaddY(v1, d1);
		d0 = accMaddZEnd(v2, d1);
		accMulX(v0, d2);
		work.delta[1] = d0;
		accMaddY(v1, d2);
	} else {
		mtx3 *matrix = &hero->pMoby->rMtx;
		register s128 v0 __asm__("vf3") = matrix->m_v0.v;
		accMulX(v0, d0);
		register s128 v1 __asm__("vf4");
		v1 = *(volatile s128 *)&matrix->m_v1.v;
		v2 = *(volatile s128 *)&matrix->m_v2.v;
		accMaddY(v1, d0);
		d0 = accMaddZEndSelf(d0, v2);
		accMulX(v0, d1);
		work.delta[0] = d0;
		accMaddY(v1, d1);
		d0 = accMaddZEnd(v2, d1);
		accMulX(v0, d2);
		work.delta[1] = d0;
		accMaddY(v1, d2);
	}
	VU0_ASM("vmaddz.xyzw %0, %0, %1z" : "+j"(v2) : "j"(d2));
	work.delta[2] = v2;
	DecomposeMtx4ToAng(work.delta, &m->rot);
	m->modeBits &= ~0x100;
	register float speed=*(volatile float *)&NtscPalSpeedPerSecAdjuster * 23.0f;
	float factor=hero->heroSpeedAdjuster;
	*(s32 *)&vars->decel = 0;
	*(float *)&vars->speed = speed * factor;
	if (hero->move.externalSpeed < NtscPalSpeedPerSecAdjuster * 20.0f * hero->heroSpeedAdjuster) {
		MotionBlur &blur = hero->wrenchMotionBlur;
		CreateMotionBlur(m, blur);
		AddMotionBlurElem(blur, 48, 3, 0.0f);
		AddMotionBlurElem(blur, 23, 5, 0.0f);
	}
	MB_transAnim(m, 6, 0.0f, 5);
}

static inline u8 noSnapWindow()
{
	return 0;
}

GAME_SECTION(GetSnapJumpSnapWindow) s32 GetSnapJumpSnapWindow(Hero *hero)
{
	s32 window = 12;
	s32 dir = GetSnapJumpDir(hero);
	register s32 limit __asm__("$2") = 2;
	if (dir == limit) window = noSnapWindow();
	return window;
}

GAME_SECTION(GetSnapJumpDir) s32 GetSnapJumpDir(Hero *hero)
{
	s32 dir = 2;
	if ((hero->lockOn.strafing || (hero->fps.active == 1 && PadRingBitsOn(0x28, 2, 0, hero->pPad) && HandGadgetID(hero) != 1 && HandGadgetID(hero) != 15)) && hero->state != 16) {
		if (hero->lockOn.strafingDir == 0) dir = 0;
		else if (hero->lockOn.strafingDir == 3) dir = -1;
		else if (hero->lockOn.strafingDir == 2) dir = 2;
		else dir = 1;
	} else {
		GetIdealThrustFromPad(hero, 1.0f, 0);
		float rotDiff;
		if (hero->gravityType) rotDiff = ZRotDiffSpherical(hero, hero->turn.idealVec, 0);
		else rotDiff = FastSubRots(hero->turn.ideal, hero->rot.z);
		if (FastDiffRots(rotDiff, 3.14159265f) < 0.7853982f) dir = -1;
		else if (FastDiffRots(rotDiff, -1.57079633f) < 0.7853982f) dir = 1;
		else if (FastDiffRots(rotDiff, 1.57079633f) < 0.7853982f) dir = 0;
	}
	return dir;
}

GAME_SECTION(UpdateStateHistory) void UpdateStateHistory(Hero *hero)
{
	s32 length = hero->stateHistoryLen <? 7;
	for (s32 i = length - 1; i >= 0; --i) {
		hero->stateHistory[i + 1] = hero->stateHistory[i];
		hero->stateTypeHistory[i + 1] = hero->stateTypeHistory[i];
		hero->stateTimerHistory[i + 1] = hero->stateTimerHistory[i];
	}
	s32 next = hero->stateHistoryLen + 1;
	s32 count = next <= 8 ? next : 8;
	s32 state = hero->state;
	s32 type = hero->stateType;
	s32 timer = hero->timers.state;
	s32 previous_state = hero->previousState;
	s32 previous_type = hero->previousType;
	hero->stateHistory[0] = state;
	hero->stateTypeHistory[0] = type;
	hero->stateHistoryLen = count;
	hero->prePreviousState = previous_state;
	hero->stateTimerHistory[0] = timer;
	hero->prePreviousType = previous_type;
	hero->previousStateTimer = timer;
	hero->previousState = state;
	hero->previousType = type;
}

GAME_SECTION(CheckStateHistory) s32 CheckStateHistory(Hero *hero, s32 state, s32 frames)
{
	s32 accumulated = hero->timers.state;
	for (s32 i = 0; i < hero->stateHistoryLen; ++i) {
		if (accumulated > frames) return 0;
		if (hero->stateHistory[i] == state) return 1;
		accumulated += hero->stateTimerHistory[i];
	}
	return 0;
}

GAME_SECTION(StateChangeIsLegal) s32 StateChangeIsLegal(Hero *hero, s32 state, s32 anim_switch)
{
	bool death = false;
	if ((hero->state == 0x39 || hero->state == 0x8e || (hero->state == 0x99 && (hero->previousState == 0x39 || hero->previousState == 0x8e))) &&
		(state == 0x7a || state == 0x7e || state == 0x7b || state == 0x76 || state == 0x94)) death = true;
	if (!death && hero->stateType == 0x14 && (state != 99 || anim_switch != 2)) return 0;
	if ((gameMode == 2 || gameMode == 6) && anim_switch != 2) return 0;
	if (!(death || hero->hitPoints != 0.0f || (hero->stateType != 2 && hero->stateType != 7) ||
		state == 6 || state == 0x39 || state == 0x76 || state == 0x7a || state == 0x7b || state == 0x7e ||
		state == 0x6a || state == 0x7f || state == 0x81 || state == 0x99 || state == 0x94)) return 0;
	return 1;
}

extern float NtscPalSpeedAdjuster;
float AccelDelt(float &, float, float &, float, float, float) __asm__("AccelDelt");
void SurfBob(Hero *) __asm__("SurfBob");

GAME_SECTION(SurfBob) void SurfBob(Hero *hero)
{
	if (hero->timers.state >= 11 || hero->surf.sinkDepth < 0.0f || hero->previousType == HERO_TYPE_SWIM ||
		hero->prePreviousType == HERO_TYPE_SWIM || hero->state == HERO_STATE_WAIT_FOR_RESURRECT) {
		if (hero->state == HERO_STATE_SWIMSURF) {
			float &accel = NtscPalAccelAdjuster;
			float &speed = NtscPalSpeedPerSecAdjuster;
			AccelDelt(hero->surf.sinkDepth, 0.0f, hero->swim.buoyancySpeed,
				accel * 0.03f * hero->heroSpeedAdjuster, accel * 0.3f * hero->heroSpeedAdjuster,
				speed * 1.5f * hero->heroSpeedAdjuster);
			hero->surf.sinkRate = 0.0f;
		} else {
			hero->surf.sinkRate -= NtscPalAccelAdjuster * 0.005f * hero->heroSpeedAdjuster * hero->surf.sinkDepth +
				NtscPalSpeedAdjuster * 0.045f * hero->heroSpeedAdjuster * hero->surf.sinkRate;
			if (fastAbs(hero->surf.sinkDepth) < 0.001f && hero->surf.sinkRate < 0.0001f) hero->surf.sinkRate = 0;
		}
	}
	hero->surf.sinkDepth += hero->surf.sinkRate;
	if (hero->state == HERO_STATE_SWIMSURF && hero->surf.sinkDepth > 0.0f) {
		hero->surf.sinkRate = hero->surf.sinkRate <? 0.0f;
		Delt(hero->surf.sinkDepth, 0.0f, (*(volatile float *)&NtscPalSpeedPerSecAdjuster) * 0.7f * hero->heroSpeedAdjuster);
	}
	if (hero->state != HERO_STATE_ICEWATER_FREEZE && hero->state != HERO_STATE_WAIT_FOR_RESURRECT) {
		float &accel = NtscPalAccelAdjuster;
		AccelDelt(hero->surf.surfHeight, hero->ground.waterHeight, hero->surf.surfHeightSpeed,
			accel * 0.027f * hero->heroSpeedAdjuster, accel * 0.3f * hero->heroSpeedAdjuster, 0);
	}
	float height = hero->surf.surfHeight + (-0.12f) + hero->surf.sinkDepth;
	register s32 raw __asm__("$3") = floatBits(height);
	register s32 bits __asm__("$2") = raw;
	s128 v = hero->pos.v;
	register s128 z __asm__("vf2");
	VU0_OP("qmtc2.ni %1, %0" : "=j"(z) : "r"(bits));
	v = vecSetZFree(v, z);
	hero->pos.v = v;
}

s32 JumpOrSnapJumpCheck(Hero *, s32, s32) __asm__("JumpOrSnapJumpCheck");
GAME_SECTION(JumpOrSnapJumpCheck) s32 JumpOrSnapJumpCheck(Hero *hero, s32 lookback, s32 snapJumpsOnly)
{
	s32 hitFrame;
	if (!PadRingBitsOn(Pad_MappedPad(0x40, hero->mpIndex), lookback, &hitFrame, hero->pPad)) return 0;
	GetSnapJumpSnapWindow(hero);
	Pad_MappedPad(8, hero->mpIndex);
	if (!hero->lockOn.strafing && hero->fps.active == 1 && PadRingBitsOn(0x28, 2, 0, hero->pPad) && HandGadgetID(hero) != 1)
		HandGadgetID(hero);
	{
		// The inlined vector length calculation was optimized out.
		// Its dot product and length temporaries still precede hitFrame.
		vec4 lengthWork[2];
	}
	if (snapJumpsOnly) return 0;
	if (!hero->ground.onGood) return 0;
	else {
		((s32 (**)(Hero *, s32, s32, bool, bool))hero->__vtable)[15](hero, HERO_STATE_JUMP, 1, false, true);
		return 1;
	}
}

extern s32 PlayerWalkTransDelta[2][2] __asm__("D_220CE0") __attribute__((section(".sdata")));
void UpdateWalkAnim(Hero *) __asm__("UpdateWalkAnim");
GAME_SECTION(UpdateWalkAnim) void UpdateWalkAnim(Hero *hero)
{
	if ((hero->lockOn.strafing || (hero->fps.active == 1 && PadRingBitsOn(0x28, 2, 0, hero->pPad) &&
		HandGadgetID(hero) != 1 &&
		HandGadgetID(hero) != 15)) &&
		hero->state != HERO_STATE_CHARGE_JUMP && hero->lockOn.strafingBack) {
		s32 currAnim = 8;
		s32 id = hero->gadgets[0].id;
		if (id == 6 || id == 7 || id == 3 || id == 8 || id == 9 || id == 16) currAnim = 91;
		else if (id == 5) currAnim = 95;
		else if (id == 2) currAnim = 93;
		else if (id == 4 || id == 10) currAnim = 97;
		if (hero->pMoby->animSeqId != currAnim) TransAnim(hero, currAnim, 0, 11.0f, 0);
		hero->anim.speed = (hero->thrust.actual * 10.0f >? 0.7f) <? 1.2f;
		return;
	}

	if (hero->pMoby->animSeqId == 8 || hero->pMoby->animSeqId == 93 || hero->pMoby->animSeqId == 91) {
		TransAnim(hero, hero->subState + 6, 0, 7.0f, 0);
		s32 currAnim = hero->subState + 6;
		if (hero->gadgets[0].id == 2 && currAnim == 7) TransAnim(hero, 86, 0, 7.0f, 0);
	} else if (hero->timers.subState >= 5 && !hero->walk.long_trans) {
		s32 dec = hero->thrust.actual < walkSpeedLimits[hero->subState][0] *
			hero->movementSpeedModifier * NtscPalSpeedPerSecAdjuster * hero->heroSpeedAdjuster;
		if (dec || hero->thrust.actual > walkSpeedLimits[hero->subState][1] *
			hero->movementSpeedModifier * NtscPalSpeedPerSecAdjuster * hero->heroSpeedAdjuster) {
			s32 old = hero->subState;
			if (dec) {
				if (hero->thrust.actual < walkSpeedLimits[hero->subState][0] *
					hero->movementSpeedModifier * NtscPalSpeedPerSecAdjuster * hero->heroSpeedAdjuster) {
					do {
						--hero->subState;
					} while (hero->thrust.actual < walkSpeedLimits[hero->subState][0] *
						hero->movementSpeedModifier * ((volatile float &)NtscPalSpeedPerSecAdjuster) * hero->heroSpeedAdjuster);
				}
			} else {
				if (hero->thrust.actual > walkSpeedLimits[hero->subState][1] *
					hero->movementSpeedModifier * NtscPalSpeedPerSecAdjuster * hero->heroSpeedAdjuster) {
					do {
						++hero->subState;
					} while (hero->thrust.actual > walkSpeedLimits[hero->subState][1] *
						hero->movementSpeedModifier * ((volatile float &)NtscPalSpeedPerSecAdjuster) * hero->heroSpeedAdjuster);
				}
			}

			hero->subState = (hero->subState >? 0) <? 1;
			if (!hero->subState && hero->stickStrength > 0.22f) hero->subState = -1;
			s32 newState = hero->subState;
			if (old != newState) {
				s32 t = (s32)hero->pMoby->animSeqT;
				MobySeq *oldSeq = hero->pMoby->pClass->seqs[old + 6];
				s32 scaled = t * hero->pMoby->pClass->seqs[newState + 6]->frameCnt / oldSeq->frameCnt;
				s32 offset = PlayerWalkTransDelta[old][newState];
				s32 currAnim = newState + 6;
				if (currAnim == 7) {
					s32 id = hero->gadgets[0].id;
					if (id == 6 || id == 7 || id == 3 || id == 8 || id == 9 || id == 16) currAnim = 92;
					else if (id == 5) currAnim = 94;
					else if (id == 4 || id == 10) currAnim = 96;
				}

				s32 delta = scaled + offset;
				TransAnim(hero, currAnim, delta % hero->pMoby->pClass->seqs[currAnim]->frameCnt, 8.0f, 0);
				if (hero->gadgets[0].id == 2 && currAnim == 7) TransAnim(hero, 86, delta % hero->pMoby->pClass->seqs[hero->subState + 6]->frameCnt, 8.0f, 0);
			}
		}
	}

	switch (hero->subState) {
	case 0:
		hero->anim.speed = (hero->thrust.actual * 157.0f >? 0.6f) <? 2.0f;
		break;
	case 1:
		hero->anim.speed = (hero->thrust.actual * 13.0f >? 0.6f) <? 2.2f;
		s32 desiredAnim = 7;
		s32 id = hero->gadgets[0].id;
		if (id == 6 || id == 7 || id == 3 || id == 8 || id == 9 || id == 16) desiredAnim = 92;
		else if (id == 5) desiredAnim = 94;
		else if (id == 2) desiredAnim = 86;
		else if (id == 4 || id == 10) desiredAnim = 96;
		if (hero->pMoby->animSeqId != desiredAnim) {
			s32 frames = hero->pMoby->pClass->seqs[hero->subState + 6]->frameCnt;
			s32 delta = (s32)hero->pMoby->animSeqT * frames / frames + PlayerWalkTransDelta[hero->subState][hero->subState];
			TransAnim(hero, desiredAnim, delta % hero->pMoby->pClass->seqs[desiredAnim]->frameCnt, 4.0f, 0);
		}
		break;
	}
}

GAME_SECTION(GetSpecialIdle) s32 GetSpecialIdle(Hero *hero, s32 &idle)
{
	s32 candidates[20];
	s32 candidateCnt = 0;
	s32 i;
	if (hero->timers.idle || hero->firing || hero->gadgets[0].id == 2) return 0;
	if (g_gameType != 1 && IsTired(hero)) {
		idle = 3;
		if (hero->SpecialIdles[3].repeatTimer) return 0;
		if (!(hero->anim.flags & 2)) return 0;
		if (MB_randRange(0.0f, 1.0f) < 0.33f) return 1;
		return 0;
	}
	for (i = 0; i < 4; ++i) {
		if (hero->SpecialIdles[i].repeatTimer || hero->SpecialIdles[i].frequency == 0.0f || (u32)(i - 2) < 2) continue;
		candidates[candidateCnt++] = i;
	}
	if (!candidateCnt) return 0;
	float probSum = 0.0f;
	for (i = 0; i < candidateCnt; ++i)
		probSum += 1.0f / (s32)(hero->SpecialIdles[candidates[i]].frequency * 60.0f);
	float r = MB_randRange(0.0f, 1.0f);
	if (r < probSum) {
		for (i = 0; i < candidateCnt; ++i) {
			idle = candidates[i];
			probSum -= 1.0f / (s32)(hero->SpecialIdles[idle].frequency * 60.0f);
			if (probSum < r) break;
		}
		return 1;
	}
	return 0;
}

void JumpLandTransitions(Hero *) __asm__("JumpLandTransitions");
extern s32 walkStartFrame __asm__("D_220BC4");

GAME_SECTION(JumpLandTransitions) void JumpLandTransitions(Hero *hero)
{
	typedef s32 (*initBodyState_t)(Hero *, s32, s32, bool, bool);

	hero->desiredCam = 0;
	GetIdealThrustFromPad(hero, 1.0f, 0);
	if (hero->stickStrength > 0.3f && !hero->timers.noInput) {
		if (hero->hotspots.ice || hero->inShallowWater) {
			((initBodyState_t *)hero->__vtable)[15](hero, HERO_STATE_WALK, 1, false, true);
		} else if (((initBodyState_t *)hero->__vtable)[15](hero, HERO_STATE_WALK, 0, false, true)) {
			hero->subState = 1;
			s32 interp = hero->jump.land_timer > 5 ? 14 : 8;
			TransAnim(hero, 7, walkStartFrame, interp, 0);
			if (hero->gadgets[0].id == 2) TransAnim(hero, 0x56, walkStartFrame, interp, 0);
			hero->walk.long_trans = 1;
		}
	} else if ((hero->move.forwardSpeed > NtscPalSpeedPerSecAdjuster * 3.0f * hero->heroSpeedAdjuster && hero->jump.land_timer > 3) || hero->state == HERO_STATE_CHARGE_JUMP) {
		if (((initBodyState_t *)hero->__vtable)[15](hero, HERO_STATE_SKID, 0, false, true)) {
			TransAnim(hero, 9, 0, -1.0f, 0);
			hero->move.taper.v = VecLimitLen3(hero->move.taper.v, NtscPalSpeedPerSecAdjuster * 5.0f * hero->heroSpeedAdjuster);
		}
	} else if (hero->jump.land_timer >= 13 || hero->anim.flags & 2) {
		hero->fps.ignoreGroundHeight = 0;
		if (((initBodyState_t *)hero->__vtable)[15](hero, HERO_STATE_IDLE, 0, false, true))
			TransAnim(hero, CoreIdle(hero, 0), 0, -2.0f, 0);
	}
}

GAME_SECTION(CrouchJumpTransitions) s32 CrouchJumpTransitions(Hero *hero)
{
	if (hero->timers.noInput) return 1;
	if (hero->state == 14) return 0;
	GetSnapJumpDir(hero);
	GetSnapJumpSnapWindow(hero);
	Pad_MappedPad(8, hero->mpIndex);
	if (hero->timers.state < 7) return 0;
	if (!PadRingBitsOn(Pad_MappedPad(0x40, hero->mpIndex), 9, 0, hero->pPad)) return 0;
	else {
		((s32 (**)(Hero *, s32, s32, bool, bool))hero->__vtable)[15](hero, 7, 1, false, true);
		return 1;
	}
}

s32 CheckFloorOkAhead(Hero *) __asm__("CheckFloorOkAhead");

GAME_SECTION(CheckFloorOkAhead) s32 CheckFloorOkAhead(Hero *hero)
{
	volatile float trig[2];
	vec4 top, bot;

	if (hero->gravityType == 2)
		return 0;
	if (hero->move.speed2D < hero->coll.radius / 20.0f)
		return 0;
	s128 move = hero->move.actual.v;
	s128 rot;
	rot = wordsYzxFree(move);
	register float y __asm__("$f13") = vecLowFloatOrdered(rot);
	float x = vecLowFloatOrdered(move);
	if (FastDiffRots(FastArcTan(x, y), hero->rot.z) > 0.5235988f)
		return 0;

	// Probe three quarters of a collision radius in front of the hero.
	float heading = hero->rot.z;
	register u64 rise __asm__("$6") = 0x3ef0a3d7;
	register s32 bits __asm__("$3");
	FLOAT_BITS_ORDERED(bits, heading);
	float d = hero->coll.radius;
	float scale = 0.75f;
	s128 sc;
	sc = vecFromBits(bits);
	s128 pair;
	pair = vecSinCos(sc);
	s128 p;
	p = vecLoad(hero->pos.v);
	d = d * scale;
	register s128 tmp __asm__("$2");
	tmp = wordsYzxFree(pair);
	float sine = vecLowFloatOrdered(pair);
	float cosine = vecLowFloatOrdered(tmp);
	top.v = p;
	register s32 fall __asm__("$3") = 0x3f800000;
	register float dy __asm__("$f0") = sine * d;
	s128 step;
	VU0_ASM("qmtc2.ni %1, %0" : "=j"(step) : "r"(rise));
	float dx = cosine * d;
	register s32 mask __asm__("$6") = 2;
	MobyInstance *m = hero->pMoby;
	register s32 yb __asm__("$9");
	FLOAT_BITS_ORDERED(yb, dy);
	register s32 xb __asm__("$8");
	FLOAT_BITS_ORDERED(xb, dx);
	tmp = wordsMergeLow(yb, xb);
	trig[0] = sine;
	tmp = wordsClearHighFree(tmp);
	trig[1] = cosine;

	// Cast from 0.47 above the probe point to 1.0 below it.
	register s128 hi __asm__("vf1");
	hi = tmp;
	vec4 *a = &top;
	VU0_ASM("vadd.xy %0, %0, %1" : "+j"(p) : "j"(hi));
	vec4 *b = &bot;
	hi = vecCopy(p);
	register s32 flags __asm__("$8") = 0;
	hi = vecAddZ(hi, step);
	top.v = p;
	bot.v = p;
	VU0_ASM("qmtc2.ni %1, %0" : "=j"(step) : "r"(fall));
	p = vecSubZ(p, step);
	top.v = hi;
	bot.v = p;

	if (CollLine_Fix(a, b, mask, m, flags)) {
		volatile vec4f *ip = (vec4f *)&CollOutput.ip;
		float dz = ((vec4f *)&hero->pos)->z;
		float limit = 0.37f;
		float hz = ip->z;
		dz = hz - dz;
		if (dz < limit && dz > -1.0f)
			return 1;
	}
	return 0;
}

GAME_SECTION(IdleCycleFiringTransition) s32 IdleCycleFiringTransition(Hero *hero)
{
	if (!hero->firing || !hero->cycleFiring || hero->raisedGunArm) return 0;
	s32 gadgetID = -1;
	if (hero->gadgets[0].state == 2) gadgetID = hero->gadgets[0].id;
	if (gadgetID == hero->firingGadget) {
		if (hero->lockOn.strafeTurnDiffZero < 5) return 0;
		s32 fullFiringAnim = GadgetBox::GetGadgetDef(gadgetID, 0).fullFireAnim;
		if (((s32 (**)(Hero *, s32, s32, bool, bool))hero->__vtable)[15](hero, 0, 0, false, true)) {
			hero->move.taper.v = VecLimitLen3(hero->move.taper.v, NtscPalSpeedPerSecAdjuster * 1.5f * hero->heroSpeedAdjuster);
			hero->thrust.actual = hero->thrust.actual <? (*(volatile float *)&NtscPalSpeedPerSecAdjuster * 1.5f * hero->heroSpeedAdjuster);
			TransAnim(hero, fullFiringAnim, 0, 11.0f, 0);
			hero->firingAnim = fullFiringAnim;
			return 1;
		}
	} else EndFiringAnim(hero);
	return 0;
}

void HandleLockon(Hero *) __asm__("HandleLockon");

GAME_SECTION(HandleLockon) void HandleLockon(Hero *hero)
{
	if (hero->state == HERO_STATE_VEHICLE) {
		hero->lockOn.pMoby = 0;
		return;
	}
	MobyInstance *initial = hero->lockOn.pMoby;
	if (!initial) return;
	volatile vec4 square;
	vec4f length;
	s128 pos = initial->pos.v;
	register s128 sum __asm__("vf2");
	sum = vecOne();
	s128 delta = hero->pos.v;
	delta = vecSub3(delta, pos);
	delta = vecSquareSelf(delta);
	s128 accLength;
	accLength = accSum2Free(delta);
	sum = accAddZFree(sum, delta, accLength);
	qSqrt(sum);
	square.v = sum;
	delta = qWaitRead();
	float limit = 30.0f; float dist;
	VU0_ASM("qmfc2.ni %0, %1" : "=r"(dist) : "j"(delta));
	((vec4 *)&length)->v = delta;
	if (dist > limit) hero->lockOn.pMoby = 0;
	if ((hero->pPad->bits & 3) != 3) hero->lockOn.pMoby = 0;
	MobyInstance *target = hero->lockOn.pMoby;
	// The retail mask spans the adjacent update, draw and mode fields.
	if (target && ((*(u64 *)&target->updateDist & 0x100200000000LL) != 0x100000000000LL ||
		target->state == 0xfe || target->state == 0xfd || !target->drawn)) {
		hero->lockOn.pMoby = 0;
		HelpDatum *base = HelpDataMisc;
		HelpDatum &data = base[10];
		if (data.timesUsed < 0xffff) ++data.timesUsed;
		if (TotalPlayTime > data.lastTime) data.lastTime = TotalPlayTime;
		data.level_die |= 1 << ((Level - 1) % 20);
		data.level_die |= 0x80000000;
	}
}

GAME_SECTION(RequestGadgetEquip) bool RequestGadgetEquip(Hero *hero, s32 rootID)
{
	if (!g_gameType && !g_gameRules && IsGadgetCoopOnly(rootID)) return false;
	if (!IsValidGadgetID(rootID)) return false;
	hero->hudGadgets[GadgetBox::GetGadgetDef(rootID, 0).type] = rootID;
	if (hero->isLocal) GUI_SetMainGadget(((s32 (**)(Hero *))hero->__vtable)[19](hero), rootID, true);
	return true;
}

GAME_SECTION(QueueGadgetEvent) bool QueueGadgetEvent(Hero *hero, u8 cGadgetEventType, s32 iActiveTime, s16 gadgetID, u8 cGadgetType, tNW_GadgetEventMessage *netMsg)
{
	bool isLocal = hero->isLocal != 0;
	u8 mpIndex = (u8)hero->mpIndex;
	if (gadgetID == -1) gadgetID = (s16)hero->gadgets[cGadgetType].id;
	return QueueGadgetEvent(hero->pGadgetBox, cGadgetEventType, hero->pPad, isLocal, iActiveTime, mpIndex, gadgetID, cGadgetType, hero->gadgets[cGadgetType].pMoby, netMsg);
}

GAME_SECTION(PeekGadgetEvent) s32 PeekGadgetEvent(Hero *hero, u8 cGadgetType, bool bGadgetFiredEventsOnly, GadgetEvent *pReturnGadgetEvent)
{
	return PeekGadgetEvent(hero->pGadgetBox, cGadgetType, bGadgetFiredEventsOnly, hero->isLocal != 0, hero->pNetPlayer, hero->gadgets[cGadgetType].id, pReturnGadgetEvent);
}

GAME_SECTION(GetGadgetEvent) s32 GetGadgetEvent(Hero *hero, u8 cGadgetType, bool bGadgetFiredEventsOnly, GadgetEvent *pReturnGadgetEvent)
{
	return GetGadgetEvent(hero->pGadgetBox, cGadgetType, (u8)hero->mpIndex, bGadgetFiredEventsOnly, hero->isLocal != 0, hero->pNetPlayer, hero->gadgets[cGadgetType].id, pReturnGadgetEvent);
}

GAME_SECTION(GB_DisplayHelpMsgs) void GB_DisplayHelpMsgs(Hero *pHero, s32 rootID)
{
	if (rootID == 8 && !mp_IsHelpPlayed(pHero, 13)) {
		mp_IsHelpPlayed(pHero, 14);
	}
	mp_PlayControllerHelp(pHero, 13, 14);
	if (rootID == 17 && !mp_IsHelpPlayed(pHero, 30)) {
		mp_IsHelpPlayed(pHero, 31);
	}
	mp_PlayControllerHelp(pHero, 30, 31);
	if (rootID == 5 && !mp_IsHelpPlayed(pHero, 38)) {
		mp_IsHelpPlayed(pHero, 39);
	}
	mp_PlayControllerHelp(pHero, 38, 39);
}

GAME_SECTION(MakeGadgetAvailable) void MakeGadgetAvailable(Hero *hero, s32 rootID, s32 level, s32 iSlot)
{
	GB_DisplayHelpMsgs(hero, rootID);
	MakeAvailable(hero->pGadgetBox, rootID, level, 1, 0);
	if (g_gameType == 1 && (u8)g_NW_GameOptions->gameFlags[0x32] > 0 && hero->mpTeam == 1 && hero->maxHP == 200.0f) {
		MobyInstance *pMoby = 0;
		if (hero->gadgets[0].id == rootID) pMoby = hero->gadgets[0].pMoby;
		MPUpgradeGadget(hero->pGadgetBox, rootID, pMoby);
	}
	if (hero->isLocal) AddToQuickSelect(((s32 (**)(Hero *))hero->__vtable)[19](hero), rootID, iSlot);
}

GAME_SECTION(DropFlag) void DropFlag(Hero *hero, bool force)
{
	long local = hero->isLocal != 0;
	if (!local && !force) return;
	if (hero->flagMoby) {
		hero->flagMoby = 0;
		hero->wrenchOnly = 0;
		if ((u8)local) {
			s32 slot = ((s32 (**)(Hero *))hero->__vtable)[19](hero);
			RequestGadgetEquip(hero, HudAmmo_GetMainGadget(slot));
		}
	}
}

GAME_SECTION(PlayBackpackIdle) void PlayBackpackIdle(Hero *hero)
{
	MobyInstance *pBackpack = hero->gadgets[3].pMoby;
	MobyInstance *pBackpack2 = hero->gadgets[3].pMoby2;
	int backpackAnim;
	int coreBackpackAnim;
	if (pBackpack && pBackpack2 && pBackpack->animSeqId == 1 && GetBackpackAnim(hero, 0, backpackAnim, coreBackpackAnim)) {
		MB_transAnim(pBackpack, backpackAnim, 0.0f, 7);
		MB_transAnim(pBackpack2, coreBackpackAnim, 0.0f, 7);
	}
}

GAME_SECTION(TransBackpackAnim) void TransBackpackAnim(Hero *hero, s32 heroAnim, s32 frame, float ticks)
{
	int backpackAnim;
	int coreBackpackAnim;
	if (hero->gadgets[3].state == 2) {
		MobyInstance *pBackpack = hero->gadgets[3].pMoby;
		MobyInstance *pCoreBackpack = hero->gadgets[3].pMoby2;
		if (pBackpack && pCoreBackpack) {
			if (GetBackpackAnim(hero, heroAnim, backpackAnim, coreBackpackAnim) && heroAnim != 0) {
				if (pBackpack->animSeqId != backpackAnim) {
					MB_transAnim(pBackpack, backpackAnim, (float)frame, (s32)ticks);
					MB_transAnim(pCoreBackpack, coreBackpackAnim, (float)frame, (s32)ticks);
				}
			} else {
				long animSwitch = 1;
				if (pBackpack->animSeqId != 1) MB_transAnim(pBackpack, 1, 0.0f, 7);
				if (pCoreBackpack->animSeqId != animSwitch) MB_transAnim(pCoreBackpack, 1, 0.0f, 7);
			}
		}
	}
}

GAME_SECTION(GetBackpackAnim) s32 GetBackpackAnim(Hero *hero, s32 heroAnim, s32 &backpackAnim, s32 &coreBackpackAnim)
{
	// Original prototype local retained; SN preserves its retail stack frame.
	int candidates[20];
	backpackAnim = 1;
	return 0;
}

GAME_SECTION(TransAnim) void TransAnim(Hero *hero, s32 seq, s32 frame, float ticks, s32 flags)
{
	if (ticks < 0.0f) {
		ticks = (float)PlayerAnimEnvTickCnts[hero->anim.env_index];
	}
	MobyInstance *pMoby = hero->pMoby;
	MobyAnimLayer *pLayer = MobyAllocAnimLayer(pMoby);
	if (pLayer) {
		pLayer->nextLayer = pMoby->animLayers;
		pMoby->animLayers = pLayer;
		pLayer->animSeq = pMoby->animSeq;
		pLayer->animSeqT = pMoby->animSeqT;
		pLayer->animSpeed = 0.0f;
		pLayer->animIScale = pMoby->animIScale;
		pLayer->animSeqId = pMoby->animSeqId;
		pLayer->animFlags = pMoby->animFlags;
		pLayer->blendWeight = 1.0f - 1.0f / ticks;
		pLayer->blendFade = 1.0f / ticks;
		pLayer->animJointIndexA = 0xff;
		pLayer->animJointIndexB = 0xff;
	}
	pMoby->animSeqId = seq;
	MobySeq *pSeq = pMoby->pClass->seqs[seq];
	pMoby->animSeq = pSeq;
	pMoby->animSeqT = (float)frame;
	pMoby->animSpeed = 1.0f;
	pMoby->animIScale = ((u16 *)(pSeq + 1))[frame * 2];
	hero->anim.speed = 1.0f;
	hero->anim.iscale = pMoby->animIScale;
	if (!IsLoopingAnim(hero, seq)) {
		hero->pMoby->animFlags |= 0x10;
		hero->anim.flags |= 0x10;
	} else {
		hero->pMoby->animFlags &= ~0x10;
		hero->anim.flags &= ~0x10;
	}
	if (frame > 0 && frame < 12 && !(flags & 8)) MB_PlaySoundsInSeq(pMoby, seq, frame);
	pMoby->soundDesired = pMoby->pClass->seqs[seq]->sound;
	pMoby->soundTrigger = pMoby->pClass->seqs[seq]->trigsCnt;
	if (flags & 0x10) pMoby->modeBits2 |= 4;
	else pMoby->modeBits2 &= ~4;
	if (!hero->noClank) TransBackpackAnim(hero, seq, frame, ticks);
	if (!hero->cycleFiring && seq != hero->firingAnim) EndFiringAnim(hero);
}

GAME_SECTION(IsLoopingAnim) s32 IsLoopingAnim(Hero *hero, s32 seq)
{
	if (seq == 0 || seq == 6 || seq == 7 || seq == 5 || seq == 8 ||
		seq == 11 || seq == 19 || seq == 20 || seq == 23 || seq == 24 ||
		seq == 25 || seq == 28 || seq == 29 || seq == 30 || seq == 105 ||
		seq == 106 || seq == 107 || seq == 108 || seq == 32 || seq == 110 ||
		seq == 111 || seq == 36 || seq == 37 || seq == 38 || seq == 50 ||
		seq == 54 || seq == 57 || seq == 71 || seq == 73 || seq == 74 ||
		seq == 76 || seq == 68 || seq == 64 || seq == 78 || seq == 66 ||
		seq == 86 || seq == 87 || seq == 101 || seq == 91 || seq == 92 ||
		seq == 93 || seq == 94 || seq == 95 || seq == 65 || seq == 96 ||
		seq == 97) return 1;
	return 0;
}

GAME_SECTION(SnapAnim) void SnapAnim(Hero *hero, s32 seq, s32 frame)
{
	MobyInstance *pMoby = hero->pMoby;
	for (MobyAnimLayer *pLayer = pMoby->animLayers; pLayer; pLayer = pLayer->nextLayer)
		MobyFreeAnimLayer(pLayer);
	pMoby->animSeqId = seq;
	pMoby->animLayers = 0;
	MobySeq *pSeq = pMoby->pClass->seqs[seq];
	pMoby->animSeqT = (float)frame;
	pMoby->animSpeed = 1.0f;
	pMoby->animSeq = pSeq;
	pMoby->animIScale = ((u16 *)(pSeq + 1))[frame * 2];
}

s32 SolveQuad(float, float, float, float &, float &) __asm__("SolveQuad");
float PredictLand(Hero *, float, float, float) __asm__("PredictLand");

GAME_SECTION(PredictLand) float PredictLand(Hero *hero, float frames, float gravity, float groundHeight)
{
	register float height __asm__("$f20") = groundHeight;
	vec4 work[2];
	vec4 end0, start;
	float r1, r2;
	vec4 end1;
	float s1, s2;
	vec4 end2;
	float t1, t2;
	s32 mode = hero->gravityType;
	switch (mode) {
	case 0: {
		if (height < 0.0f) {
			vec4 *end = &end0;
			float fall = frames * frames;
			float half = 0.5f;
			register s32 fb __asm__("$3");
			FLOAT_BITS_ORDERED(fb, frames);
			register s64 wide __asm__("$2") = fb;
			s128 v;
			v = vecLoad(hero->move.behavior.v);
			fall += frames;
			s128 factor;
			VU0_OP("qmtc2.ni %1, %0" : "=j"(factor) : "r"(wide));
			v = vecScale3Free(v, factor);
			vec4 *a = &hero->pos;
			s128 pos;
			pos = hero->pos.v;
			register vec4 *b __asm__("$5") = end;
			fall *= half;
			end0.v = v;
			fall *= gravity;
			fb = floatBits(fall);
			wide = fb;
			register s128 z __asm__("vf3");
			VU0_ASM("qmtc2.ni %1, %0" : "=j"(z) : "r"(wide));
			v = vecSubZFree(v, z);
			end0.v = v;
			v = vecAdd3(v, pos);
			end0.v = v;
			CollLineValidate(*a, *b);
			float lift = hero->coll.radius;
			b = end;
			float scale = 2.9f;
			a = &start;
			v = vecLoad(hero->pos.v);
			s32 mask;
			HERO_LAND_MASK(mask);
			lift *= scale;
			register MobyInstance *moby __asm__("$7") = 0;
			register s32 flags __asm__("$8") = 0;
			start.v = v;
			FLOAT_BITS_ORDERED(fb, lift);
			wide = fb;
			VU0_ASM("qmtc2.ni %1, %0" : "=j"(factor) : "r"(wide));
			v = vecAddZ(v, factor);
			start.v = v;
			if (CollLine_Fix(a, b, mask, moby, flags)) {
				volatile vec4f *ip = (vec4f *)&CollOutput.ip;
				height = ip->z;
			}
		}
		if (height > 0.0f) {
			float c = ((vec4f *)&hero->pos)->z - height;
			if (c < 0.01f)
				return 0.0f;
			float a = -0.5f;
			float vz;
			HERO_LOAD_FLOAT(vz, ((vec4f *)&hero->move.behavior)->z);
			a *= gravity;
			if (SolveQuad(a, vz - a, c, r1, r2) > 0 && r1 > 0.0f)
				return r1;
		}
		break;
	}
	case 1: {
		s128 normal = hero->ground.normal.v;
		s128 raw;
		FLOAT_BITS_ORDERED(raw, gravity);
		s128 prod;
		prod = vecSquare(normal);
		s128 sum;
		sum = vecOne();
		accSum2(prod);
		register s128 dir __asm__("vf1");
		dir = raw;
		sum = accAddZ(sum, prod);
		register s128 copy __asm__("vf5");
		copy = normal; VU0_ASM("vrsqrt Q, %1x, %0x" : : "j"(sum), "j"(dir));
		s64 ok;
		ok = vecBits(sum);
		work[0].v = sum;
		if (ok) {
			dir = qWaitScale3(copy);
		} else {
			VU0_ASM("vmove.xyzw %0, %1\n\tvsub.xyz %0, vf0, vf0" : "=j"(dir) : "j"(normal));
		}
		register float fall __asm__("$f0") = frames * frames;
		float half = 0.5f;
		s32 neg = 0xbf800000;
		register s128 v __asm__("vf3") = hero->move.behavior.v;
		register s128 sign __asm__("vf4");
		VU0_ASM("qmtc2.ni %1, %0" : "=j"(sign) : "r"(neg));
		vec4 *end = &end1;
		fall += frames;
		dir = vecScale3(dir, sign);
		register s32 fb __asm__("$2");
		FLOAT_BITS_ORDERED(fb, frames);
		vec4 *pos = &hero->pos;
		register s128 wide __asm__("$3");
		vec4 *a;
		HERO_LAND_ARGS(wide, a, fb, pos);
		fall *= half;
		s128 factor;
		factor = wide;
		VU0_ASM("vmulx.xyz %0, %0, %1x" : "+j"(v) : "j"(factor));
		register vec4 *b __asm__("$5") = end;
		vecStore(end1.v, v);
		fall *= gravity;
		register s128 origin __asm__("vf2") = hero->pos.v;
		register s32 zb __asm__("$3");
		zb = floatBits(fall);
		register s64 zw __asm__("$2") = zb;
		s128 z;
		VU0_ASM("qmtc2.ni %1, %0" : "=j"(z) : "r"(zw));
		dir = vecScale3(dir, z);
		dir = vecAdd3(dir, v);
		origin = vecAdd3(origin, dir);
		((volatile vec4 *)&end1)->v = dir;
		end1.v = origin;
		CollLineValidate(*a, *b);
		if (CollLine_Fix(pos, end, 0x22, 0, 0)) {
			float qa = gravity * -0.5f;
			float qb = RelativeZComponent(hero, hero->move.behavior) - qa;
			float p = RelativeZComponent(hero, *pos);
			float qc = p - RelativeZComponent(hero, CollOutput.ip);
			if (SolveQuad(qa, qb, qc, s1, s2) > 0 && s1 > 0.0f)
				return s1;
		}
		break;
	}
	case 2: {
		register s128 xy __asm__("$3"), xyz __asm__("$2");
		register s32 downX __asm__("$5") = 0x42c80000;
		register s32 downY __asm__("$4") = 0x42c80000;
		MMI_ASM("pextlw %0, %1, %2" : "=r"(xy) : "r"(downY), "r"(downX));
		register s32 downZ __asm__("$6") = 0x42c80000;
		MMI_ASM("pextlw %0, $0, %1" : "=r"(xyz) : "r"(downZ));
		xyz = wordsJoinLow(xyz, xy);
		s128 normal = hero->pos.v;
		s128 dir;
		dir = vecFromBits(xyz);
		register s128 sum __asm__("vf2");
		sum = vecOne();
		normal = vecSub3(normal, dir);
		s128 raw;
		FLOAT_BITS_ORDERED(raw, gravity);
		register s128 prod __asm__("vf3");
		prod = vecSquare(normal);
		dir = raw;
		accSum2(prod);
		register s128 copy __asm__("vf5");
		copy = normal;
		sum = accAddZ(sum, prod);
		qRsqrt(dir, sum);
		s64 ok;
		ok = vecBits(sum);
		work[0].v = sum;
		if (ok) {
			dir = qWaitScale3(copy);
		} else {
			VU0_ASM("vmove.xyzw %0, %1\n\tvsub.xyz %0, vf0, vf0" : "=j"(dir) : "j"(normal));
		}
		register float fall __asm__("$f0") = frames * frames;
		float half = 0.5f;
		s32 neg = 0xbf800000;
		register s128 v __asm__("vf3") = hero->move.behavior.v;
		register s128 sign __asm__("vf2");
		VU0_ASM("qmtc2.ni %1, %0" : "=j"(sign) : "r"(neg));
		vec4 *end = &end2;
		fall += frames;
		dir = vecScale3(dir, sign);
		register s32 fb __asm__("$2");
		FLOAT_BITS_ORDERED(fb, frames);
		vec4 *pos = &hero->pos;
		register s128 wide __asm__("$3");
		vec4 *a;
		HERO_LAND_ARGS(wide, a, fb, pos);
		fall *= half;
		s128 factor;
		factor = wide;
		VU0_ASM("vmulx.xyz %0, %0, %1x" : "+j"(v) : "j"(factor));
		register vec4 *b __asm__("$5") = end;
		vecStore(end2.v, v);
		fall *= gravity;
		register s128 origin __asm__("vf2") = hero->pos.v;
		register s32 zb __asm__("$3");
		zb = floatBits(fall);
		register s64 zw __asm__("$2") = zb;
		register s128 z __asm__("vf4");
		VU0_ASM("qmtc2.ni %1, %0" : "=j"(z) : "r"(zw));
		dir = vecScale3(dir, z);
		dir = vecAdd3(dir, v);
		origin = vecAdd3(origin, dir);
		((volatile vec4 *)&end2)->v = dir;
		end2.v = origin;
		CollLineValidate(*a, *b);
		if (CollLine_Fix(pos, end, 0x22, 0, 0)) {
			float qa = gravity * -0.5f;
			float qb = RelativeZComponent(hero, hero->move.behavior) - qa;
			float p = RelativeZComponent(hero, *pos);
			float qc = p - RelativeZComponent(hero, CollOutput.ip);
			if (SolveQuad(qa, qb, qc, t1, t2) > 0 && t1 > 0.0f)
				return t1;
		}
		break;
	}
	}
	return frames;
}

extern GAMECAMERA GameCamera[4];
extern SceneDef Scene;
void MakeInvisible(Hero *) __asm__("MakeInvisible");

GAME_SECTION(MakeInvisible) void MakeInvisible(Hero *hero)
{
	if (g_gameType != 1 && gameMode != 2) {
		s32 type = GameCamera[hero->mpIndex].pCurrentUpdCam->type;
		if (type == 23 || type == 19) {
			MakeVisible(hero);
			return;
		}
	}
	hero->mobys.hero->modeBits |= 1;
	if (hero->state != HERO_STATE_TARGETING && hero->state != HERO_STATE_LOOK && !IsFPSModeActive(hero))
		hero->mobys.hero->collData = 0;

	for (s32 i = 0; i < 6; ++i) {
		if (!i && IsFPSModeActive(hero) == 2 && gameMode != 2)
			continue;
		if (gameMode == 2) {
			s32 found = 0;
			for (s32 a = 0; a < Scene.actor_cnt; ++a) {
				MobyInstance *actor = Scene.actors[a];
				if (actor && actor->oClass == 0) found = 1;
			}
			if (found) continue;
		}
		if (hero->gadgets[i].pMoby) hero->gadgets[i].pMoby->modeBits |= 1;
		if (hero->gadgets[i].pMoby2) hero->gadgets[i].pMoby2->modeBits |= 1;
	}

	if (hero->gadgets[0].id == 15 && hero->gadgets[0].pMoby && !gameMode && !hero->hideWeapon && !hero->hideWrench && !hero->gadgetsOff)
		hero->gadgets[0].pMoby->modeBits &= ~0x41;
	if (hero->gadgets[0].id == 1 && hero->gadgets[0].pMoby && !gameMode && hero->gadgets[0].pMoby->state)
		hero->gadgets[0].pMoby->modeBits &= ~0x41;
}

GAME_SECTION(MakeVisible) void MakeVisible(Hero *hero)
{
	hero->mobys.hero->modeBits &= ~1;
	if (hero->state == 0x99 || hero->state == 0x31) hero->mobys.hero->collData = 0;
	else hero->mobys.hero->collData = (int *)hero->mobys.hero->pClass->collision;
	for (s32 i = 0; i < 6; ++i) {
		if (hero->gadgets[i].pMoby) hero->gadgets[i].pMoby->modeBits &= ~1;
		if (hero->gadgets[i].pMoby2) hero->gadgets[i].pMoby2->modeBits &= ~1;
	}
	if (hero->flagMoby && hero->gadgets[0].id == 1) {
		if (hero->gadgets[0].pMoby) hero->gadgets[0].pMoby->modeBits |= 1;
		if (hero->gadgets[0].pMoby2) hero->gadgets[0].pMoby2->modeBits |= 1;
	}
	if ((hero->hideWrench && hero->gadgets[0].id == 1) || hero->hideWeapon) {
		if (hero->gadgets[0].pMoby) {
			hero->gadgets[0].pMoby->modeBits |= 0x41;
			if (hero->gadgets[0].pMoby->oClass == 0x1094) {
				update4244_t *pVar = (update4244_t *)hero->gadgets[0].pMoby->pVar;
				pVar->pOtherGun->modeBits |= 0x41;
			}
		}
	}
}

GAME_SECTION(SetDust) void SetDust(Hero *hero, s16 timer, u8 rate, u8 set_flags, u8 clear_flags, float velocity, float variation)
{
	hero->dust.timer = timer;
	hero->dust.rate = rate;
	hero->dust.flags = (hero->dust.flags & ~clear_flags) | set_flags;
	hero->dust.vel = velocity;
	hero->dust.velvar = variation;
}

/* Not byte-exact yet: 8 instruction words differ from retail. */
GAME_SECTION(RelativeZAngle) float RelativeZAngle(Hero *self)
{
	typedef struct angleFrame {
		/* 0x00 */ s128 rows[4];
		/* 0x40 */ union {
			/* 0x00 */ float angles[4];
			/* 0x00 */ s128 orientation;
		};
		/* 0x50 */ union {
			/* 0x00 */ float tilt[4];
			/* 0x00 */ s128 tiltVec;
		};
		/* 0x60 */ union {
			/* 0x00 */ volatile float trig[4];
			/* 0x00 */ float raw[4];
			/* 0x00 */ s128 result;
		};
		/* 0x70 */ s128 dir;
		/* 0x80 */ s128 aligned;
		/* 0x90 */ s128 normal;
	} angleFrame_t;
	angleFrame_t work;
	float zero = 0.0f;
	register Hero *hero __asm__("$10") = self;
	register s128 sc __asm__("vf15") = vecFromFloatFree(zero);
	register s128 base __asm__("$4") = vecSinCosFree(sc);
	register s32 rowBits __asm__("$12");
	FLOAT_BITS_REG(rowBits, zero);
	float rx = hero->rot.x;
	s128 baseCos;
	MMI_OP("prot3w %0, %1" : "=r"(baseCos) : "r"(base));
	register s128 xPair __asm__("$5");
	FLOAT_BITS_REG(xPair, rx);
	s128 normal = hero->ground.normal.v;
	sc = vecFromBitsFree(xPair);
	float forwardX = vecLowFloatOrdered(baseCos);
	xPair = vecSinCos(sc);
	float forwardY = vecLowFloatOrdered(base);
	register s128 xCos __asm__("$3");
	MMI_ASM("prot3w %0, %1" : "=r"(xCos) : "r"(xPair));
	work.angles[1] = forwardX;
	register float cx __asm__("$f8") = vecLowFloatOrdered(xCos);
	work.angles[0] = forwardY;
	register float sx __asm__("$f9") = vecLowFloatOrdered(xPair);
	register s32 fy __asm__("$2");
	FLOAT_BITS_ORDERED(fy, forwardY);
	register s32 fx __asm__("$7");
	FLOAT_BITS_ORDERED(fx, forwardX);
	vec4f *angles = &hero->rot;
	work.angles[0] = sx;
	s128 frontXY = wordsMergeLow(fy, fx);
	work.angles[1] = cx;
	register s32 wZero __asm__("$8") = fastZeroOrdered();
	register s32 zZero __asm__("$7") = fastZeroOrdered();
	register s128 frontZW __asm__("$2");
	MMI_ASM("pextlw %0, %1, %2" : "=r"(frontZW) : "r"(wZero), "r"(zZero));
	s128 front = wordsJoinLow(frontZW, frontXY);
	float nx = vecLowFloatOrdered(normal);
	float ry = angles->y;
	s128 baseVec = front;
	register s128 ryBits __asm__("$3");
	FLOAT_BITS_REG(ryBits, ry);
	sc = ryBits;
	register s32 padZero __asm__("$5");
	FLOAT_BITS_REG(padZero, zero);
	s128 yPair = vecSinCosFree(sc);
	register s128 input __asm__("vf4");
	VU0_OP("vmove.xyz %0, %1" : "=j"(input) : "j"(baseVec));
	register s128 yCos __asm__("$2");
	MMI_OP("prot3w %0,%1" : "=r"(yCos) : "r"(yPair));
	register float sy __asm__("$f0") = vecLowFloat(yPair);
	float cy = vecLowFloat(yCos);
	work.angles[0] = sy;
	work.angles[1] = cy;
	register float sxsy __asm__("$f5") = sx * sy;
	register float cxsy __asm__("$f7") = cx * sy;
	register s32 tilted __asm__("$11") = 0;
	float rz = angles->z;
	sy = -sy;
	register s128 zPair __asm__("$4") = vecFromFloatFree(rz);
	float pz2 = cx * cy;
	register float pz1 __asm__("$f1") = cy * sx;
	sc = zPair;
	register float z0 __asm__("$f0") = sy;
	VU0_OP("vcallms %2\n\tqmfc2.i %0, %1" : "=r"(zPair), "+j"(sc) : "i"(VU0_SIN_COS));
	s128 high0;
	{
		s32 tmp1, tmp2;
		MMI_OP("pextlw %2,%3,%4" : "=r"(tmp1), "=r"(tmp2), "=r"(high0) : "r"(padZero), "r"(z0));
	}
	register float sz __asm__("$f6") = vecLowFloat(zPair);
	s128 zCos;
	MMI_OP("prot3w %0,%1" : "=r"(zCos) : "r"(zPair));
	register float cz __asm__("$f0") = vecLowFloat(zCos);
	float m11 = sxsy * sz;
	float m10 = cx * sz;
	work.angles[1] = cz;
	register s128 high1 __asm__("$5");
	{
		register float tmp1 __asm__("$8");
		s32 tmp2;
		MMI_OP("pextlw %2,%3,%4" : "=r"(tmp1), "=r"(tmp2), "=r"(high1) : "r"(padZero), "0"(pz1));
	}
	float m21 = cxsy * sz;
	float neg = -cz;
	register s128 unitW __asm__("vf0");
	static_cast<volatile s128 &>(work.rows[3]) = unitW;
	sxsy = cz * sxsy;
	work.angles[0] = sz;
	cx = cx * cz;
	cxsy = cxsy * cz;
	register s128 last __asm__("vf1") = work.rows[3];
	cz = cy * cz;
	cy = cy * sz;
	register float y0 __asm__("$8") = cy;
	register float z2 __asm__("$7") = pz2;
	s128 high2;
	MMI_OP("pextlw %0, %1, %2" : "=r"(high2) : "r"(rowBits), "r"(z2));
	neg = neg * sx;
	sxsy = sxsy - m10;
	FLOAT_BITS_REG(rowBits, cz);
	s128 low0;
	{
		s32 tmp1, tmp2;
		MMI_OP("pextlw %2,%3,%4" : "=r"(tmp1), "=r"(tmp2), "=&r"(low0) : "r"(y0), "r"(rowBits));
	}
	cx = cx + m11;
	s128 row0 = wordsJoinLowFree(high0, low0);
	sx = sx * sz;
	s128 col = row0;
	register s128 acc __asm__("vf3") = accMulXTokenFree(col, input);
	cxsy += sx;
	s128 low1;
	{
		s32 tmp1, tmp2;
		MMI_OP("pextlw %2,%4,%3" : "=r"(tmp1), "=r"(tmp2), "=r"(low1) : "r"(sxsy), "r"(cx));
	}
	neg += m21;
	s128 row1 = wordsJoinLowFree(high1, low1);
	col = row1;
	work.rows[0] = row0;
	acc = accMaddYFree(acc, col, input);
	s128 low2;
	{
		s32 tmp1, tmp2;
		MMI_OP("pextlw %2,%3,%4" : "=r"(tmp1), "=r"(tmp2), "=r"(low2) : "r"(neg), "r"(cxsy));
	}
	work.rows[1] = row1;
	s128 row2 = wordsJoinLowFree(high2, low2);
	col = row2;
	work.rows[2] = row2;
	acc = accMaddZFree(acc, col, input);
	VU0_OP("vmaddw.xyzw %0, %1, %2w" : "=j"(last) : "j"(last), "j"(input), "j"(acc));
	work.orientation = last;
	s128 dir = last;
	register s128 output __asm__("vf4") = dir;
	if (nx != zero || vecLowFloatOrdered(wordsYzxFree(normal)) != zero)
		tilted = 1;
	s128 result = output;
	register s32 test __asm__("$2") = (u8)tilted;
	if (test) {
		s128 ground = hero->ground.normal.v;
		work.dir = dir;
		register s128 origin __asm__("$0");
		work.orientation = origin;
		s128 raw = vecToGpr(ground);
		work.tiltVec = origin;
		s128 ny = wordsYzx(raw);
		float ay = vecLowFloatOrdered(ny);
		float ax = vecLowFloatOrdered(raw);
		work.normal = ground;
		float heading = FastArcTan(ax, ay);
		{
			float a = work.angles[0];
			register float angle __asm__("$f0") = -heading;
			s32 first = floatBits(a);
			float b = work.angles[1];
			sc = vecFromBits(first);
			register s128 second __asm__("$5");
			FLOAT_BITS_ORDERED(second, b);
			s128 xp = vecSinCos(sc);
			register s128 third __asm__("$4");
			FLOAT_BITS_ORDERED(third, angle);
			sc = vecFromBits(second);
			register float sx __asm__("$f5") = vecLowFloatOrdered(xp);
			register s128 yp __asm__("$5") = vecSinCos(sc);
			s128 xc = wordsYzx(xp);
			register float sy __asm__("$f3");
			VEC_LOW_ORDERED(sy, yp);
			sc = third;
			s128 zp = vecSinCos(sc);
			float cx = vecLowFloat(xc);
			register float sxsy __asm__("$f4") = sx * sy;
			s128 zc = wordsYzx(zp);
			register float cxsy __asm__("$f6") = cx * sy;
			register float cz __asm__("$f10") = vecLowFloatOrdered(zc);
			float sz = vecLowFloat(zp);
			work.trig[0] = sx;
			float m11 = sxsy * sz;
			work.trig[0] = sy;
			s128 yc;
			MMI_OP("prot3w %0, %1" : "=&r"(yc) : "r"(yp));
			register float cy __asm__("$f11") = vecLowFloat(yc);
			float m10 = cx * sz;
			work.raw[0] = sz;
			register float m21 __asm__("$f14") = cxsy * sz;
			register float m20 __asm__("$f12") = sx * sz;
			s32 zeroA = 0;
			register float yy __asm__("$f9") = cx * cz;
			work.trig[1] = cx;
			float down = -sy;
			register float neg __asm__("$f8") = -cz;
			register s32 zeroB __asm__("$12") = 0;
			sxsy = cz * sxsy;
			dir = vecLoad(work.dir);
			register float xx __asm__("$f1") = cy * cz;
			vecStore(work.rows[3], unitW);
			register float yx __asm__("$f2") = cy * sz;
			ground = vecLoad(work.normal);
			sxsy = sxsy - m10;
			work.trig[1] = cy;
			yy = yy + m11;
			register s128 last __asm__("vf5") = vecLoad(work.rows[3]);
			register s32 z0 __asm__("$6") = floatBits(down);
			neg = neg * sx;
			register s128 high0 __asm__("$3");
			{
				register s32 tmp1 __asm__("$5");
				MMI_ASM("pextlw %1, %2, %3" : "=r"(tmp1), "=r"(high0) : "0"(zeroA), "r"(z0));
			}
			sx = cy * sx;
			work.trig[1] = cz;
			register s32 y0 __asm__("$7");
			FLOAT_BITS_ORDERED(y0, yx);
			register s32 x0 __asm__("$8");
			FLOAT_BITS_ORDERED(x0, xx);
			cxsy = cxsy * cz;
			register s128 low0 __asm__("$2") = wordsMergeLow(y0, x0);
			register s128 row0 __asm__("$9");
			MMI_ASM("pcpyld %0, %1, %2" : "=r"(row0) : "r"(high0), "r"(low0));
			register s32 y1 __asm__("$10");
			FLOAT_BITS_ORDERED(y1, yy);
			register s32 x1 __asm__("$11");
			FLOAT_BITS_ORDERED(x1, sxsy);
			register s128 col0 __asm__("vf4") = row0;
			register s128 low1 __asm__("$3") = wordsMergeLow(y1, x1);
			cxsy = cxsy + m20;
			neg = neg + m21;
			accMulX(col0, dir);
			cx = cx * cy;
			work.rows[0] = col0;
			register s32 z1 __asm__("$6");
			FLOAT_BITS_ORDERED(z1, sx);
			register s128 high1 __asm__("$2") = wordsMergeLow(zeroB, z1);
			register s32 y2 __asm__("$8");
			FLOAT_BITS_ORDERED(y2, neg);
			register s128 row1 __asm__("$7");
			MMI_ASM("pcpyld %0, %1, %2" : "=r"(row1) : "r"(high1), "r"(low1));
			register s32 x2 __asm__("$9");
			FLOAT_BITS_ORDERED(x2, cxsy);
			register s128 col1 __asm__("vf3") = row1;
			register s32 z2 __asm__("$10");
			FLOAT_BITS_ORDERED(z2, cx);
			register s128 low2 __asm__("$3") = wordsMergeLow(y2, x2);
			register s128 high2 __asm__("$2") = wordsMergeLow(zeroB, z2);
			register s128 row2 __asm__("$11");
			MMI_ASM("pcpyld %0, %1, %2" : "=r"(row2) : "r"(high2), "r"(low2));
			accMaddY(col1, dir);
			s128 col2 = row2;
			work.angles[2] = angle;
			accMaddZ(col2, dir);
			work.rows[2] = col2;
			dir = accMaddW(last, dir);
			work.rows[1] = col1;
			accMulX(col0, ground);
			work.result = dir;
			accMaddY(col1, ground);
			output = dir;
			accMaddZ(col2, ground);
			last = accMaddW(last, ground);
			work.aligned = output;
			register s128 vector __asm__("$12");
			VU0_ASM("qmfc2.ni %0, %1" : "=r"(vector) : "j"(last));
			s128 z = wordsZFirst(vector);
			float nz = vecLowFloatOrdered(z);
			work.result = last;
			heading = FastArcTan(nz, nz);
		}
		{
			register float rx __asm__("$f1") = work.tilt[0];
			float angle = -heading;
			s128 xb = vecFromFloatFree(rx);
			register s128 yb __asm__("$5");
			FLOAT_BITS_ORDERED(yb, angle);
			sc = xb;
			rx = work.tilt[2];
			s128 xp = vecSinCos(sc);
			register s128 zb __asm__("$4");
			FLOAT_BITS_ORDERED(zb, rx);
			sc = vecFromBits(yb);
			register float sx __asm__("$f9") = vecLowFloatOrdered(xp);
			s128 yp = vecSinCos(sc);
			s128 xc = wordsYzx(xp);
			sc = zb;
			register float sy __asm__("$f18") = vecLowFloatOrdered(yp);
			register s128 zp __asm__("$4");
			VU0_ASM("vcallms %2\n\tqmfc2.i %0, %1" : "=r"(zp), "+j"(sc) : "i"(VU0_SIN_COS));
			register float sxsy __asm__("$f4") = sx * sy;
			s128 zc = wordsYzx(zp);
			register float cx __asm__("$f17") = vecLowFloatOrdered(xc);
			register float cz __asm__("$f16") = vecLowFloatOrdered(zc);
			register float sz __asm__("$f14") = vecLowFloatOrdered(zp);
			s128 yc = wordsYzx(yp);
			register float undoX __asm__("$f1") = work.angles[0];
			register float cy __asm__("$f15") = vecLowFloatOrdered(yc);
			register float cxsy __asm__("$f5") = cx * sy;
			s32 ux;
			FLOAT_BITS_ORDERED(ux, undoX);
			register float m11 __asm__("$f13") = sxsy * sz;
			undoX = cy * sz;
			sc = vecFromBits(ux);
			register float m10 __asm__("$f11") = cx * sz;
			register s32 zeroA __asm__("$4") = 0;
			float z0f = -sy;
			register s32 zeroB __asm__("$11") = 0;
			register float yy __asm__("$f7") = cx * cz;
			output = work.aligned;
			register float neg __asm__("$f6") = -cz;
			vecStore(work.rows[3], unitW);
			sxsy = cz * sxsy;
			float undoZ = work.angles[2];
			float rotatedX = sxsy - m10;
			float xx = cy * cz;
			register float undoY __asm__("$f8") = work.angles[1];
			float m21 = cxsy * sz;
			s128 last = vecLoad(work.rows[3]);
			float rotatedY = yy + m11;
			work.trig[0] = sx;
			work.trig[1] = cx;
			register float m20 __asm__("$f10") = sx * sz;
			work.trig[1] = cy;
			register s32 z0 __asm__("$5");
			FLOAT_BITS_ORDERED(z0, z0f);
			register s32 y0 __asm__("$6");
			FLOAT_BITS_ORDERED(y0, undoX);
			register s128 high0 __asm__("$8");
			MMI_ASM("pextlw %0, %1, %2" : "=r"(high0) : "r"(zeroA), "r"(z0));
			neg = neg * sx;
			register s32 uy __asm__("$5");
			FLOAT_BITS_ORDERED(uy, undoY);
			float prodX = cxsy * cz;
			work.trig[0] = sy;
			undoX = cy * sx;
			work.trig[0] = sz;

			register s32 x0 __asm__("$7");
			FLOAT_BITS_REG(x0, xx);
			s128 low0 = wordsMergeLowNew(y0, x0);
			cxsy = prodX + m20;
			s128 row0 = wordsJoinLow(high0, low0);
			neg = neg + m21;
			register s32 y1 __asm__("$9");
			FLOAT_BITS_ORDERED(y1, rotatedY);
			s128 col = row0;
			register s32 x1 __asm__("$10");
			FLOAT_BITS_ORDERED(x1, rotatedX);
			VU0_ASM("vmulax.xyzw ACC, %0, %1x" : : "j"(col), "j"(output));
			register s128 low1 __asm__("$2") = wordsMergeLow(y1, x1);
			register s32 z1 __asm__("$12") = floatBits(undoX);
			undoX = cx * cy;
			s128 high1;
			MMI_ASM("pextlw %0, %1, %2" : "=r"(high1) : "r"(zeroB), "r"(z1));
			register s128 row1 __asm__("$7");
			MMI_ASM("pcpyld %0, %1, %2" : "=r"(row1) : "r"(high1), "r"(low1));
			register s32 y2 __asm__("$6");
			FLOAT_BITS_ORDERED(y2, neg);
			register s32 x2 __asm__("$9");
			FLOAT_BITS_ORDERED(x2, cxsy);
			col = row1;
			s128 low2 = wordsMergeLow(y2, x2);
			accMaddY(col, output);
			register s32 z2 __asm__("$9");
			FLOAT_BITS_ORDERED(z2, undoX);
			s128 high2 = wordsMergeLow(zeroB, z2);
			undoZ = -undoZ;
			register s128 row2 __asm__("$6") = wordsJoinLow(high2, low2);
			s128 uz = vecFromFloatFree(undoZ);
			col = vecFromBits(row2);
			work.trig[1] = cz;
			accMaddZ(col, output);
			work.rows[0] = row0;
			last = accMaddW(last, output);
			work.rows[1] = row1;
			{
				s128 xp = vecSinCos(sc);
				work.result = last;
				sc = vecFromBits(uy);
				register float sx __asm__("$f12") = vecLowFloatOrdered(xp);
				register s128 yp __asm__("$5") = vecSinCos(sc);
				s128 xc = wordsYzx(xp);
				register float sy __asm__("$f13") = vecLowFloatOrdered(yp);
				sc = uz;
				register s128 zp __asm__("$4") = vecSinCos(sc);
				register float sxsy __asm__("$f4") = sx * sy;
				s128 zc;
				MMI_ASM("prot3w %0, %1" : "=r"(zc) : "r"(zp));
				register float sz __asm__("$f9") = vecLowFloatOrdered(zp);
				register float cz __asm__("$f10") = vecLowFloatOrdered(zc);
				register float cx __asm__("$f11") = vecLowFloatOrdered(xc);
				register s128 yc __asm__("$2");
				MMI_ASM("prot3w %0, %1" : "=r"(yc) : "r"(yp));
				register float m11 __asm__("$f21") = sxsy * sz;
				register float cy __asm__("$f8") = vecLowFloatOrdered(yc);
				register float z0f __asm__("$f2") = -sy;
				register float cxsy __asm__("$f5") = cx * sy;
				register float m21 __asm__("$f17") = cxsy * sz;

				output = vecCopy(last);
				work.trig[0] = sx;
				work.trig[1] = cx;
				register float m10 __asm__("$f19") = cx * sz;
				work.trig[0] = sy;
				work.trig[1] = cy;
				register float yy __asm__("$f7") = cx * cz;
				work.trig[0] = sz;
				work.trig[1] = cz;
				float yx = cy * sz;
				register float xx __asm__("$f3") = cy * cz;
				sxsy = cz * sxsy;
				register float neg __asm__("$f6") = -cz;
				vecStoreGpr((s128 &)work.rows[2], row2);
				register s32 z0 __asm__("$4");
				FLOAT_BITS_ORDERED(z0, z0f);
				sxsy = sxsy - m10;
				s128 high0 = wordsMergeLowNew(zeroB, z0);
				yy = yy + m11;
				work.tilt[1] = angle;
				register s32 y0 __asm__("$9");
				FLOAT_BITS_ORDERED(y0, yx);
				register s32 x0 __asm__("$10");
				FLOAT_BITS_ORDERED(x0, xx);
				neg = neg * sx;
				s128 low0 = wordsMergeLowNew(y0, x0);
				cxsy = cxsy * cz;
				s128 row0 = wordsJoinLow(high0, low0);
				register float m20 __asm__("$f15") = sx * sz;
				register s32 zeroC __asm__("$10") = 0;
				yx = cy * sx;
				register s128 col __asm__("vf1") = row0;
				register s32 y1 __asm__("$11");
				FLOAT_BITS_ORDERED(y1, yy);
				accMulX(col, output);
				register s32 x1 __asm__("$12");
				FLOAT_BITS_ORDERED(x1, sxsy);
				s128 low1 = wordsMergeLowNewFree(y1, x1);
				cxsy = cxsy + m20;
				neg = neg + m21;
				work.angles[2] = undoZ;
				register s32 z1 __asm__("$11");
				FLOAT_BITS_ORDERED(z1, yx);
				s128 high1 = wordsMergeLow(zeroC, z1);
				yx = cx * cy;
				s128 row1 = wordsJoinLow(high1, low1);
				register s32 y2 __asm__("$12");
				FLOAT_BITS_ORDERED(y2, neg);
				register s32 x2 __asm__("$10");
				FLOAT_BITS_ORDERED(x2, cxsy);
				register s32 zeroD __asm__("$11") = 0;
				register s128 low2 __asm__("$2") = wordsMergeLow(y2, x2);
				col = row1;
				register s32 z2 __asm__("$12");
				FLOAT_BITS_ORDERED(z2, yx);
				accMaddY(col, output);
				s128 high2 = wordsMergeLow(zeroD, z2);
				register s128 tail __asm__("vf1") = work.rows[3];
				register s128 row2 __asm__("$3") = wordsJoinLow(high2, low2);
				work.rows[0] = row0;
				s128 col2 = row2;
				work.rows[1] = row1;
				accMaddZ(col2, output);
				work.rows[2] = row2;
				tail = accMaddW(tail, output);
				work.result = tail;
				output = vecCopy(tail);
				result = output;
			}
		}
	}
	s128 rotated = wordsYzx(result);
	float y = vecLowFloatOrdered(rotated);
	float x = vecLowFloatOrdered(result);
	return FastArcTan(x, y);
}

GAME_SECTION(AddGravity) void AddGravity(Hero *hero, vec4 &result, vec4 &vector, float gravity)
{
	s128 work[2];
	vec4 vGrav[2];
	vec4 ret[2];
	s32 mode = hero->gravityType;
	switch (mode) {
	case 0: {
		s128 v = vector.v;
		register s128 r __asm__("vf2") = result.v;
		float raw;
		FLOAT_BITS_ORDERED(raw, gravity);
		r = vecCopyZFree(r, v);
		register long bits __asm__("$2") = *(s32 *)&raw;
		result.v = r;
		VU0_ASM("qmtc2.ni %1, %0" : "=j"(v) : "r"(bits) : "memory");
		r = vecSubZ(r, v);
		result.v = r;
		break;
	}
	case 1: {
		register s128 axis __asm__("vf4") = hero->ground.normal.v;
		s128 bits;
		FLOAT_BITS_ORDERED(bits, -gravity);
		register s128 sum __asm__("vf1");
		sum = vecOne();
		register s128 factor __asm__("vf3");
		factor = bits;
		ret[0].v = axis;
		register s128 sq __asm__("vf2");
		sq = vecSquare(axis);
		s128 acc;
		acc = accSum2Free(sq);
		VU0_ASM("vmaddz.x %0, %0, %1z" : "+j"(sum) : "j"(sq), "j"(acc));
		qRsqrt(factor, sum);
		s64 len;
		len = vecBits(sum);
		work[0] = sum;
		if (len) {
			VU0_ASM("vwaitq\n\tvmulq.xyz %0, %0, Q" : "+j"(axis));
			ret[0].v = axis;
		} else {
			register s128 zero __asm__("vf2") = ((volatile vec4 &)ret[0]).v;
			zero = vecZero3();
			ret[0].v = zero;
		}
		ScaleRelativeXY(hero, vGrav[0], vector, 0.0f);
		ScaleRelativeZ(hero, result, result, 0.0f);
		s128 r = result.v;
		s128 z = vGrav[0].v;
		r = vecAdd3Free(r, z);
		((volatile vec4 &)result).v = r;
		register s128 delta __asm__("vf5") = ((volatile vec4 &)ret[0]).v;
		r = vecAdd3(r, delta);
		result.v = r;
		break;
	}
	case 2: {
		register s128 axis __asm__("vf4") = hero->ground.gravity.v;
		s128 bits;
		FLOAT_BITS_ORDERED(bits, gravity);
		register s128 sum __asm__("vf1");
		sum = vecOne();
		register s128 factor __asm__("vf3");
		ret[1].v = axis;
		factor = bits;
		register s128 sq __asm__("vf2");
		sq = vecSquare(axis);
		s128 acc;
		acc = accSum2Free(sq);
		VU0_ASM("vmaddz.x %0, %0, %1z" : "+j"(sum) : "j"(sq), "j"(acc));
		qRsqrt(factor, sum);
		s64 len;
		len = vecBits(sum);
		work[0] = sum;
		if (len) {
			VU0_ASM("vwaitq\n\tvmulq.xyz %0, %0, Q" : "+j"(axis));
			ret[1].v = axis;
		} else {
			register s128 zero __asm__("vf6") = ret[1].v;
			zero = vecClear3Free(zero);
			ret[1].v = zero;
		}
		ScaleRelativeXY(hero, vGrav[1], vector, 0.0f);
		ScaleRelativeZ(hero, result, result, 0.0f);
		s128 r = result.v;
		register s128 z __asm__("vf2") = vGrav[1].v;
		VU0_OP("vadd.xyz %0, %0, %1" : "+j"(r) : "j"(z));
		result.v = r;
		register s128 delta __asm__("vf2") = ret[1].v;
		VU0_OP("vadd.xyz %0, %0, %1" : "+j"(r) : "j"(delta));
		result.v = r;
		break;
	}
	}
}

GAME_SECTION(GetHeroRelativePolarVector) void GetHeroRelativePolarVector(Hero *hero, vec4 &pos, float radius, float angle, float zOfs, s32 addHeroPos)
{
	vec4 saved[1];
	register s128 radians __asm__("$8"); FLOAT_BITS_REG(radians, angle);
	vec4 *dst = &pos;
	register s128 vu __asm__("vf15");
	vu = radians;
	s128 zw;
	MMI_OP("addiu $7, $0, 0\n\taddiu $5, $0, 0\n\tpextlw %0, $7, $5" : "=r"(zw) : : "$7", "$5");

	register s128 trig __asm__("$8");
	VU0_OP("vcallms %2\n\tqmfc2.i %0, %1" : "=r"(trig), "+j"(vu) : "i"(VU0_SIN_COS));
	register s128 v __asm__("vf1") = ((volatile vec4 *)dst)->v;
	float sine, cosine __asm__("$f2");
	s128 co;
	sine = vecLowFloat(trig);
	co = wordsYzxFree(trig);
	HERO_READ_COSINE(cosine, co);
	float rad = radius;
	register float y __asm__("$f0") = sine * rad;
	float x = cosine * rad;
	((volatile float *)saved)[0] = sine;
	register s32 by __asm__("$5");
	FLOAT_BITS_REG(by, y);
	register float bx __asm__("$10") = x;
	register s128 xy __asm__("$2");
	MMI_ASM("pextlw %0, %1, %2" : "=r"(xy) : "r"(by), "r"(bx));
	zw = wordsJoinLowFree(zw, xy);
	register s32 raw __asm__("$7");
	FLOAT_BITS_ORDERED(raw, zOfs);
	register s128 polar __asm__("vf2");
	polar = zw;
	register s32 bits __asm__("$5") = raw;
	VU0_ASM("vmove.xyz %0, %1" : "+j"(v) : "j"(polar));

	mtx4 *m = &hero->mtx;
	register s128 dir __asm__("vf3");
	dir = v;
	VU0_ASM("qmtc2.ni %1, %0" : "=j"(polar) : "r"(bits));
	VU0_ASM("vaddx.z %0, vf0, %1x" : "+j"(dir) : "j"(polar));
	dst->v = dir;
	((volatile float *)saved)[1] = cosine;
	register s128 a __asm__("vf1") = hero->mtx.m_v0.v;
	register s128 b __asm__("vf2") = m->m_v1.v;
	s128 acc;
	VU0_ASM("vmulax.xyzw ACC, %1, %2x" : "=j"(acc) : "j"(a), "j"(dir) : "memory");
	register s128 c __asm__("vf1") = m->m_v2.v;
	VU0_ASM("vmadday.xyzw ACC, %1, %2y" : "+j"(acc) : "j"(b), "j"(dir) : "memory");
	s128 d = m->m_v3.v;
	acc = accMaddZ(acc, c, dir);
	d = accMaddWRow(d, dir, acc);
	saved[0].v = d;
	dst->v = d;
	if (addHeroPos) {
		s128 base = hero->pos.v;
		d = vecAdd3Free(d, base);
		dst->v = d;
	}
}

GAME_SECTION(ForwardThrust) void ForwardThrust(Hero *owner, vec4 &result, vec4 &vector, float magnitude)
{
	typedef struct thrustWork {
		/* 0x00 */ union {
			/* 0x00 */ volatile float trig[2];
			/* 0x00 */ volatile s128 output;
		};
		/* 0x10 */ volatile s128 matrix[4];
	} thrustWork_t;
	thrustWork_t work;
	Hero *hero = owner;
	s32 mode = hero->gravityType;
	vec4 *dst = &result;
	switch (mode) {
	case 0: {
		s128 v = vector.v;
		dst->v = v;
		MobyInstance *m = ((volatile Hero *)hero)->pMoby;
		float yaw = m->rot.z;
		register s128 raw __asm__("$4");
		FLOAT_BITS_ORDERED(raw, yaw);
		s128 sc;
		sc = raw;
		register s128 pair __asm__("$4");
		pair = vecSinCos(sc);
		register s128 tmp __asm__("$2");
		MMI_ASM("prot3w %0,%1" : "=r"(tmp) : "r"(pair));
		float sine = vecLowFloatOrdered(pair);
		float cosine = vecLowFloat(tmp);

		register float x __asm__("$f0") = cosine * magnitude;
		work.trig[0] = sine;
		register float y __asm__("$f1") = sine * magnitude;
		work.trig[1] = cosine;
		register s32 by __asm__("$6");
		FLOAT_BITS_REG(by, y);
		register s32 bx __asm__("$5");
		FLOAT_BITS_REG(bx, x);
		tmp = wordsMergeLow(by, bx);
		tmp = wordsClearHigh(tmp);
		register s128 off __asm__("vf2");
		off = tmp;
		VU0_OP("vadd.xy %0,%0,%1" : "+j"(v) : "j"(off));
		dst->v = v;
		break;
	}
	case 1:
	case 2: {
		float initial = 0.0f;
		register s128 pack __asm__("$3");
		s32 zeroW = fastZeroOrdered();
		s32 zeroZ = fastZeroOrdered();
		pack = wordsMergeLowNewFree(zeroW, zeroZ);
		register s128 raw0 __asm__("$7");
		FLOAT_BITS_ORDERED(raw0, initial);
		MobyInstance *m = hero->pMoby;
		register s128 sc __asm__("vf15");
		sc = raw0;
		s128 src = vector.v;
		register s128 pair0 __asm__("$7");
		pair0 = vecSinCos(sc);
		vec4f *rot = &m->rot;
		register s128 tmp __asm__("$2");
		register float sine __asm__("$f1"), cosine __asm__("$f0");
		MMI_ASM("prot3w %0,%2\n\tmtc1 %2,%1" : "=r"(tmp), "=f"(sine) : "r"(pair0));
		cosine = vecLowFloat(tmp);
		work.trig[0] = sine;
		((float *)work.trig)[1] = cosine;
		sine = sine * magnitude;
		cosine = cosine * magnitude;
		register s32 wideZero __asm__("$10") = 0;
		float rx = m->rot.x;
		s128 up;
		// The partial vmove below preserves the W lane copied from vf1.
		s128 base;
		up = vecCopy(base);

		register s32 by __asm__("$4");
		FLOAT_BITS_ORDERED(by, sine);
		register s32 bx __asm__("$8");
		FLOAT_BITS_ORDERED(bx, cosine);
		tmp = wordsMergeLow(by, bx);
		s128 raw;
		FLOAT_BITS_ORDERED(raw, rx);
		MMI_ASM("pcpyld %0,%0,%1" : "+r"(pack) : "r"(tmp));
		sc = raw;
		register s128 mag __asm__("vf4");
		mag = pack;
		register s128 pair __asm__("$4");
		VU0_ASM("vcallms %2\n\tqmfc2.i %0,%1" : "=r"(pair), "+j"(sc) : "i"(VU0_SIN_COS));
		VU0_ASM("vmove.xyz %0,%1" : "+j"(up) : "j"(mag));
		tmp = wordsYzx(pair);
		register float sx __asm__("$f9") = vecLowFloatOrdered(pair);
		register float cx __asm__("$f6") = vecLowFloatOrdered(tmp);
		work.trig[0] = sx;
		work.trig[1] = cx;
		float ry = rot->y;
		register s128 rawY __asm__("$3");
		FLOAT_BITS_ORDERED(rawY, ry);
		sc = rawY;
		register s128 pairY __asm__("$3");
		pairY = vecSinCos(sc);
		register float sy __asm__("$f0"), cy __asm__("$f3");
		MMI_ASM("prot3w %0,%2\n\tmtc1 %2,%1" : "=r"(tmp), "=f"(sy) : "r"(pairY));
		cy = vecLowFloat(tmp);
		work.trig[0] = sy;
		((float *)work.trig)[1] = cy;
		register float sxsy __asm__("$f5") = sx * sy;
		register float cxsy __asm__("$f8") = cx * sy;
		float rz = rot->z;
		sy = -sy;
		register s32 rb __asm__("$4");
		FLOAT_BITS_ORDERED(rb, rz);
		s32 zero = 0;
		float cz1 = cy * sx;
		sc = vecFromBits(rb);
		register s32 pz __asm__("$7");
		FLOAT_BITS_ORDERED(pz, sy);
		register s128 tail __asm__("$4");
		tail = vecSinCos(sc);
		s128 a;
		a = wordsMergeLow(zero, pz);
		register float sz __asm__("$f7") = vecLowFloat(tail);
		MMI_ASM("prot3w %0,%1" : "=r"(tmp) : "r"(tail));
		register s32 z1 __asm__("$8");
		FLOAT_BITS_ORDERED(z1, cz1);
		float cz2 = cx * cy;
		register float cz __asm__("$f0") = vecLowFloat(tmp);
		float m11 = sxsy * sz;
		work.trig[1] = cz;
		float m10 = cx * sz;

		s128 b;
		b = wordsMergeLow(zero, z1);
		register float m21 __asm__("$f1") = cxsy * sz;
		VU0_ASM("sqc2 vf0,%0" : "=m"(work.matrix[3]));
		float neg = -cz;
		work.trig[0] = sz;
		sxsy = cz * sxsy;
		cx = cx * cz;
		s128 last = work.matrix[3];
		cxsy = cxsy * cz;
		cz = cy * cz;
		cy = cy * sz;
		register s32 z2 __asm__("$7");
		FLOAT_BITS_ORDERED(z2, cz2);
		register s128 c __asm__("$4");
		MMI_ASM("pextlw %0,%1,%2" : "=r"(c) : "r"(wideZero), "r"(z2));
		neg = neg * sx;
		register s32 y0 __asm__("$8");
		FLOAT_BITS_ORDERED(y0, cy);
		register s32 x0 __asm__("$10");
		FLOAT_BITS_ORDERED(x0, cz);
		sxsy = sxsy - m10;
		tmp = wordsMergeLow(y0, x0);
		cx = cx + m11;
		MMI_ASM("pcpyld %0,%0,%1" : "+r"(a) : "r"(tmp));
		sx = sx * sz;
		mag = a;
		register s32 x1 __asm__("$10");
		FLOAT_BITS_ORDERED(x1, sxsy);
		accMulX(mag, up);
		register s32 y1 __asm__("$2");
		FLOAT_BITS_ORDERED(y1, cx);
		cxsy = cxsy + sx;
		register s128 second __asm__("$3");
		second = wordsMergeLow(y1, x1);
		neg = neg + m21;
		MMI_ASM("pcpyld %0,%0,%1" : "+r"(b) : "r"(second));
		mag = vecFromBits(b);
		work.matrix[0] = a;
		register s32 x2 __asm__("$10");
		FLOAT_BITS_ORDERED(x2, cxsy);
		accMaddY(mag, up);
		register s32 y2 __asm__("$3");
		FLOAT_BITS_ORDERED(y2, neg);
		tmp = wordsMergeLow(y2, x2);
		work.matrix[1] = b;
		MMI_ASM("pcpyld %0,%0,%1" : "+r"(c) : "r"(tmp));
		work.matrix[2] = c;
		mag = c;
		VU0_ASM("vmaddaz.xyzw ACC,%0,%1z" : : "j"(mag), "j"(up));
		last = accMaddWRow(last, up);
		src = vecAdd3Free(src, last);
		dst->v = src;
		VU0_ASM("sqc2 %1,%0" : "=m"(work.output) : "j"(last));
		break;
	}
	}
}

GAME_SECTION(VerticalThrust) void VerticalThrust(Hero *hero, vec4 &result, vec4 &vector, float magnitude)
{
	typedef struct verticalThrustFrame {
		/* 0x00 */ volatile s128 matrix[4];
		/* 0x40 */ union {
			/* 0x00 */ volatile float trig[2];
			/* 0x00 */ volatile s128 output;
		};
	} verticalThrustFrame_t;

	verticalThrustFrame_t work;
	vec4 *dst = &result;
	s32 mode = hero->gravityType;
	register float value __asm__("$5") = magnitude;
	switch (mode) {
	case 0: {
		s128 v = vector.v;
		register float word __asm__("$2") = value;
		s128 u;
		VU0_OP("qmtc2.ni %1, %0" : "=j"(u) : "r"(word));
		dst->v = v;
		v = vecAddZFree(v, u);
		dst->v = v;
		break;
	}
	case 1:
	case 2: {
		MobyInstance *m = ((volatile Hero *)hero)->pMoby;
		register float word __asm__("$2") = value;
		register s128 mag __asm__("vf4");
		// Keep the magnitude in $2 through the delay slot scheduling pass.
		VU0_ASM("qmtc2.ni %1, %0" : "=j"(mag) : "e"(word));

		// Rotate the vertical offset into world space using the moby orientation.
		register s32 wideZero __asm__("$10") = 0;
		register float rx __asm__("$f0") = m->rot.x;
		s128 up;
		VU0_ASM("qmtc2.ni $0, %0" : "=j"(up));
		register s128 raw __asm__("$5");
		FLOAT_BITS_ORDERED(raw, rx);
		s128 src = vector.v;
		s128 sc;
		sc = vecFromBits(raw);
		vec4f *rot = &m->rot;
		register s128 pair __asm__("$5");
		pair = vecSinCos(sc);
		up = vecSetZ(up, mag);
		register s128 tmp __asm__("$2");
		MMI_ASM("prot3w %0, %1" : "=r"(tmp) : "r"(pair));
		float sx = vecLowFloatOrdered(pair);
		register float cx __asm__("$f6") = vecLowFloatOrdered(tmp);
		work.trig[0] = sx;
		work.trig[1] = cx;

		float ry = rot->y;
		FLOAT_BITS_ORDERED(raw, ry);
		sc = raw;
		pair = vecSinCos(sc);
		float sy;
		MMI_ASM("prot3w %0, %2\n\tmtc1 %2, %1" : "=&r"(tmp), "=f"(sy) : "r"(pair));
		register float cy __asm__("$f3") = vecLowFloat(tmp);
		work.trig[0] = sy;
		work.trig[1] = cy;

		register float sxsy __asm__("$f5") = sx * sy;
		register float cxsy __asm__("$f8") = cx * sy;
		s32 zero = 0;
		float rz = rot->z;
		sy = -sy;
		register s32 rb __asm__("$4");
		FLOAT_BITS_REG(rb, rz);
		register float cz2 __asm__("$f4") = cx * cy;
		register float cz1 __asm__("$f1") = cy * sx;
		sc = vecFromBits(rb);
		register s32 pz __asm__("$7");
		FLOAT_BITS_ORDERED(pz, sy);
		register s128 tail __asm__("$4");
		tail = vecSinCos(sc);

		s128 a;
		a = wordsMergeLow(zero, pz);
		float sz = vecLowFloat(tail);
		MMI_ASM("prot3w %0, %1" : "=r"(tmp) : "r"(tail));
		register s32 z1 __asm__("$8");
		FLOAT_BITS_ORDERED(z1, cz1);
		register float cz __asm__("$f0") = vecLowFloat(tmp);
		float m11 = sxsy * sz;
		float m10 = cx * sz;
		work.trig[1] = cz;
		register float m21 __asm__("$f1") = cxsy * sz;
		s128 b;
		b = wordsMergeLow(zero, z1);
		register float neg __asm__("$f2") = -cz;
		VU0_ASM("sqc2 vf0, %0" : "=m"(work.matrix[3]));
		sxsy = cz * sxsy;
		work.trig[0] = sz;
		cx = cx * cz;
		cxsy = cxsy * cz;
		s128 last = work.matrix[3];
		cz = cy * cz;
		cy = cy * sz;

		register s32 z2 __asm__("$7");
		FLOAT_BITS_ORDERED(z2, cz2);
		register s128 c __asm__("$4");
		MMI_ASM("pextlw %0, %1, %2" : "=r"(c) : "r"(wideZero), "r"(z2));
		neg = neg * sx;
		register s32 y0 __asm__("$8");
		FLOAT_BITS_ORDERED(y0, cy);
		register s32 x0 __asm__("$10");
		FLOAT_BITS_ORDERED(x0, cz);
		sxsy = sxsy - m10;
		tmp = wordsMergeLow(y0, x0);
		cx = cx + m11;
		MMI_ASM("pcpyld %0, %0, %1" : "+r"(a) : "r"(tmp));
		sx = sx * sz;
		mag = a;
		register s32 x1 __asm__("$10");
		FLOAT_BITS_ORDERED(x1, sxsy);

		accMulX(mag, up);
		register s32 y1 __asm__("$2");
		FLOAT_BITS_ORDERED(y1, cx);
		cxsy = cxsy + sx;
		register s128 second __asm__("$3");
		second = wordsMergeLow(y1, x1);
		neg = neg + m21;
		MMI_ASM("pcpyld %0, %0, %1" : "+r"(b) : "r"(second));
		mag = vecFromBits(b);
		work.matrix[0] = a;
		register s32 x2 __asm__("$10");
		FLOAT_BITS_ORDERED(x2, cxsy);
		accMaddY(mag, up);
		register s32 y2 __asm__("$3");
		FLOAT_BITS_ORDERED(y2, neg);
		tmp = wordsMergeLow(y2, x2);
		work.matrix[1] = b;
		MMI_ASM("pcpyld %0, %0, %1" : "+r"(c) : "r"(tmp));
		work.matrix[2] = c;
		mag = c;
		VU0_ASM("vmaddaz.xyzw ACC, %0, %1z" : : "j"(mag), "j"(up));
		last = accMaddWRow(last, up);
		src = vecAdd3Free(src, last);
		dst->v = src;
		VU0_ASM("sqc2 %1, %0" : "=m"(work.output) : "j"(last));
		break;
	}
	}
}

void CancelGravity(Hero *, vec4 &, vec4 &) __asm__("CancelGravity");

GAME_SECTION(CancelGravity) void CancelGravity(Hero *hero, vec4 &result, vec4 &vector)
{
	vec4 tmp[2], normal;
	s32 mode = hero->gravityType;
	switch (mode) {
	case 0: {
		s128 v = vector.v;
		s32 zero = fastZero();
		s128 z;
		z = vecFromBitsFree(zero);
		result.v = v;
		v = vecSetZ(v, z);
		result.v = v;
		break;
	}
	case 1: {
		// Normalize the ground normal before removing the component along it.
		s128 n = hero->ground.normal.v;
		s128 sum;
		sum = vecOne();
		register s128 sq __asm__("vf3");
		sq = vecSquare(n);
		s128 one;
		VU0_ASM("vmove.xyzw %0, %1\n\tvadday.x ACC, %2, %2y" : "=j"(one) : "j"(sum), "j"(sq));
		vec4 *p = &normal;
		sum = accAddZ(sum, sq);
		normal.v = n;
		s32 len;
		len = vecBits(sum);
		tmp[0].v = sum;
		qInvSqrt(sum);
		if (len) {
			qWait();
			s128 unit = p->v;
			unit = qScale3(unit);
			p->v = unit;
		} else {
			s128 zero;
			zero = vecZero3();
			tmp[1].v = zero;
			normal.v = zero;
		}
		s128 v = vector.v;
		s128 axis = normal.v;
		s128 dot;
		dot = vecProduct(axis, v);
		dot = vecSum3Self(dot, one);
		s128 raw;
		raw = dot;
		float scale = vecLowFloatOrdered(raw);
		tmp[0].v = dot;
		float bits;
		FLOAT_BITS_ORDERED(bits, scale);
		register long factor __asm__("$2") = *(s32 *)&bits;
		VU0_ASM("qmtc2.ni %1, %0" : "=j"(dot) : "r"(factor));
		axis = vecScale3(axis, dot);
		v = vecSub3(v, axis);
		result.v = v;
		break;
	}
	case 2: {
		// The gravity vector already supplies the projection axis.
		s128 axis = hero->ground.gravity.v;
		s128 dot;
		dot = vecOneFree();
		s128 v = vector.v;
		s128 prod;
		prod = vecProductFree(axis, v);
		dot = vecSum3(dot, prod);
		s128 raw;
		raw = dot;
		float scale = vecLowFloatOrdered(raw);
		tmp[0].v = dot;
		float bits;
		FLOAT_BITS_ORDERED(bits, scale);
		register long factor __asm__("$2") = *(s32 *)&bits;
		VU0_ASM("qmtc2.ni %1, %0" : "=j"(dot) : "r"(factor));
		axis = vecScale3Free(axis, dot);
		v = vecSub3Free(v, axis);
		result.v = v;
		break;
	}
	}
}

GAME_SECTION(RelativeXYComponent) float RelativeXYComponent(Hero *hero, vec4 &vector)
{
	typedef struct groundFrame {
		/* 0x00 */ union {
			/* 0x00 */ float trig[4];
			/* 0x00 */ volatile s128 output;
		};
		/* 0x10 */ s128 result;
		/* 0x20 */ volatile s128 matrix[4];
		/* 0x60 */ volatile s128 inv[4];
	} groundFrame_t;
	groundFrame_t work;
	s32 mode = hero->gravityType;
	// Preserve the pointer bits in $6 while $5 takes the homogeneous origin.
	typedef union vectorAddress {
		/* 0x00 */ vec4 *ptr;
		/* 0x00 */ float bits;
	} vectorAddress_t;
	register float arg __asm__("$6") = ({ vectorAddress_t u; u.ptr = &vector; u.bits; });
	register s128 len __asm__("vf1");
	switch (mode) {
	case 0: {
		len = ({ vectorAddress_t u; u.bits = arg; u.ptr; })->v;
		len = vecSquare(len);
		len = vecSum2(len);
		qSqrt(len);
		work.output = len;
		qWait();
		goto finish;
	}
	case 1:
	case 2: {
		// Build the inverse rotation and measure XY in the local gravity frame.
		s32 wideZero = 0;
		MobyInstance *m = hero->pMoby;
		s128 src = ({ vectorAddress_t u; u.bits = arg; u.ptr; })->v;
		float rx = m->rot.x;
		s128 origin;
		VU0_ASM("qmfc2.ni %0, vf0" : "=r"(origin));
		register s128 raw __asm__("$6");
		FLOAT_BITS_ORDERED(raw, rx);
		s128 sc;
		vec4f *rot = &m->rot;
		register s128 pair __asm__("$6");
		sc = raw;
		pair = vecSinCos(sc);
		register s128 tmp __asm__("$2");
		MMI_ASM("prot3w %0, %1" : "=r"(tmp) : "r"(pair));
		register float sx __asm__("$f9") = vecLowFloatOrdered(pair);
		register float cx __asm__("$f4") = vecLowFloatOrdered(tmp);
		work.trig[0] = sx;
		work.trig[1] = cx;

		float ry = rot->y;
		FLOAT_BITS_ORDERED(raw, ry);
		sc = raw;
		pair = vecSinCos(sc);
		float sy;
		MMI_ASM("prot3w %0, %2\n\tmtc1 %2, %1" : "=&r"(tmp), "=f"(sy) : "r"(pair));
		float cy = vecLowFloat(tmp);
		work.trig[0] = sy;
		work.trig[1] = cy;

		register float sxsy __asm__("$f3") = sx * sy;
		register float cxsy __asm__("$f5") = cx * sy;
		register s32 zero __asm__("$2") = 0;
		float rz = rot->z;
		sy = -sy;
		register s32 rb __asm__("$6");
		FLOAT_BITS_ORDERED(rb, rz);
		register float cz1 __asm__("$f2") = cy * sx;
		sc = vecFromBits(rb);
		register s32 pz __asm__("$7");
		float cz2 = cx * cy;
		pz = floatBits(sy);
		register s128 tail __asm__("$6");
		tail = vecSinCos(sc);

		s128 a;
		MMI_ASM("pextlw %0, %1, %2" : "=r"(a) : "r"(zero), "r"(pz));
		register float sz __asm__("$f8") = vecLowFloat(tail);
		MMI_ASM("prot3w %0, %1" : "=r"(tmp) : "r"(tail));
		register s32 z1 __asm__("$10");
		FLOAT_BITS_ORDERED(z1, cz1);
		register float cz __asm__("$f0") = vecLowFloat(tmp);

		register float m11 __asm__("$f10") = sxsy * sz;
		register float neg __asm__("$f1") = -cz;
		register s128 b __asm__("$7");
		b = wordsMergeLow(wideZero, z1);
		float m10 = cx * sz;
		((volatile groundFrame_t*)&work)->trig[1] = cz;
		sxsy = cz * sxsy;
		work.inv[3] = origin;
		cx = cx * cz;
		work.trig[0] = sz;
		register float m21 __asm__("$f11") = cxsy * sz;
		VU0_OP("sqc2 vf0, %0" : "=m"(work.matrix[3]));
		neg = neg * sx;
		cxsy = cxsy * cz;
		sx = sx * sz;
		sxsy = sxsy - m10;
		cx = cx + m11;
		register s32 z2 __asm__("$4");
		FLOAT_BITS_ORDERED(z2, cz2);

		register s128 c __asm__("$6");
		c = wordsMergeLowFree(wideZero, z2);
		cxsy = cxsy + sx;
		neg = neg + m21;
		register s32 y0 __asm__("$9");
		FLOAT_BITS_ORDERED(y0, cx);
		register s32 x0 __asm__("$10");
		FLOAT_BITS_ORDERED(x0, sxsy);
		tmp = wordsMergeLow(y0, x0);
		cz = cy * cz;
		MMI_ASM("pcpyld %0, %0, %1" : "+r"(b) : "r"(tmp));
		register s32 y1 __asm__("$9");
		FLOAT_BITS_ORDERED(y1, neg);
		register s32 x1 __asm__("$10");
		FLOAT_BITS_ORDERED(x1, cxsy);
		cy = cy * sz;
		tmp = wordsMergeLow(y1, x1);
		MMI_ASM("pcpyld %0, %0, %1" : "+r"(c) : "r"(tmp));
		register s128 last __asm__("$3");
		register s32 x2 __asm__("$4");
		FLOAT_BITS_ORDERED(x2, cz);
		work.inv[1] = b;
		register s32 y2 __asm__("$2");
		FLOAT_BITS_ORDERED(y2, cy);
		last = wordsMergeLow(y2, x2);
		work.inv[2] = c;
		MMI_ASM("pcpyld %0, %0, %1" : "+r"(a) : "r"(last));
		s128 lo;
		lo = wordsMergeLow(origin, c);
		register s128 lo2 __asm__("$2");
		lo2 = wordsMergeLow(b, a);
		s128 hi;
		hi = wordsMergeHigh(origin, c);
		register s128 t0 __asm__("$9");
		t0 = wordsJoinLow(lo, lo2);
		s128 hi2;
		hi2 = wordsMergeHigh(b, a);
		register s128 col __asm__("vf1");
		col = t0;
		register s128 t1 __asm__("$4");
		MMI_ASM("pcpyud %0, %1, %2" : "=r"(t1) : "r"(lo2), "r"(lo));
		VU0_ASM("vmulax.xyzw ACC, %0, %1x" : : "j"(col), "j"(src));
		s128 t2;
		t2 = wordsJoinLow(hi, hi2);
		col = t1;
		s128 t3;
		t3 = wordsJoinHigh(hi, hi2);
		VU0_ASM("vmadday.xyzw ACC, %0, %1y" : : "j"(col), "j"(src));
		work.inv[0] = a;
		col = t2;
		work.matrix[0] = a;
		accMaddZ(col, src);
		work.matrix[1] = b;
		col = t3;
		work.matrix[2] = c;
		src = accMaddWSelf(src, col);
		work.inv[0] = t0;
		len = vecSquare(src);
		work.output = src;
		len = vecSum2(len);
		work.inv[1] = t1;
		qSqrt(len);
		work.inv[2] = t2;
		work.inv[3] = t3;
		work.output = len;
		qWait();
	}
finish:
	{
		len = qRead();
		s128 bits;
		bits = len;
		float length = vecLowFloatOrdered(bits);
		work.result = len;
		return length;
	}
	default: return 0.0f;
	}
}


GAME_SECTION(RelativeZComponent) float RelativeZComponent(Hero *hero, vec4 &v)
{
	s32 mode = hero->gravityType;
	switch (mode) {
	case 0:
		return ((volatile vec4f *)&v)->z;
	case 1:
	case 2: {
		mtx4 *m = &hero->invMtx;
		s128 input = v.v;
		register s128 a __asm__("vf1") = hero->invMtx.m_v0.v;
		s128 acc;
		VU0_OP("vmulax.xyzw ACC, %1, %2x" : "=j"(acc) : "j"(a), "j"(input) : "memory");
		register s128 b __asm__("vf2") = m->m_v1.v;
		register s128 c __asm__("vf1") = m->m_v2.v;
		VU0_OP("vmadday.xyzw ACC, %1, %2y" : "+j"(acc) : "j"(b), "j"(input));
		VU0_OP("vmaddaz.xyzw ACC, %1, %2z" : "+j"(acc) : "j"(c), "j"(input));
		s128 out;
		out = accAddWFree(input, acc);

		register s128 raw __asm__("$2");
		raw = out;
		register s128 z __asm__("$3");
		MMI_OP("pextuw %0, $0, %1" : "=r"(z) : "r"(raw));
		return vecLowFloat(z);
	}
	default:
		return 0.0f;
	}
}

GAME_SECTION(ScaleRelativeZ) void ScaleRelativeZ(Hero *hero, vec4 &out, vec4 &v, float scale)
{
	vec4 saved[1];
	s32 mode = hero->gravityType;
	register float raw __asm__("$3") = scale;
	switch (mode) {
	case 0: {
		s128 p = v.v;
		register long bits __asm__("$2") = ({ union { s32 i; float f; } u; u.f = raw; u.i; });
		s128 factor;
		VU0_ASM("qmtc2.ni %1, %0" : "=j"(factor) : "r"(bits));
		out.v = p;
		p = vecSetZFree(p, factor);
		out.v = p;
		break;
	}
	case 1:
	case 2: {
		register long zero __asm__("$0");
		register long bits __asm__("$3") = ({ union { s32 i; float f; } u; u.f = raw; u.i; }) + zero;
		mtx4 *m2 = &hero->invMtx;
		register s128 input __asm__("vf3");
		register s128 a2 __asm__("vf2");
		VU0_OP("lqc2 %0, %2\n\tlqc2 %1, %3" : "=j"(input), "=j"(a2) : "m"(v.v), "m"(hero->invMtx.m_v0.v) : "memory");
		register s128 b2 __asm__("vf1");
		b2 = *(volatile s128 *)&m2->m_v1.v;
		s128 acc2;
		acc2 = accMulXToken(a2, input);
		register s128 c2 __asm__("vf4");
		c2 = *(volatile s128 *)&m2->m_v2.v;
		VU0_ASM("vmadday.xyzw ACC, %1, %2y" : "+j"(acc2) : "j"(b2), "j"(input) : "memory");
		register s128 d2 __asm__("vf2");
		d2 = *(volatile s128 *)&m2->m_v3.v;
		acc2 = accMaddZ(acc2, c2, input);
		d2 = accMaddWRow(d2, input, acc2);

		s128 factor;
		VU0_ASM("qmtc2.ni %1, %0" : "=j"(factor) : "r"(bits));
		register s128 changed __asm__("vf3") = d2;
		mtx4 *m1 = &hero->mtx;
		changed = vecSetZFree(changed, factor);
		saved[0].v = d2;
		out.v = changed;

		register s128 a1 __asm__("vf1");
		a1 = vecLoad(hero->mtx.m_v0.v);
		register s128 b1 __asm__("vf2");
		VU0_ASM("lqc2 %0, 0x10(%1)" : "=j"(b1) : "r"(m1), "m"(m1->m_v1.v));
		s128 acc1;
		VU0_ASM("vmulax.xyzw ACC, %1, %2x" : "=j"(acc1) : "j"(a1), "j"(changed) : "memory");
		register s128 c1 __asm__("vf4");
		VU0_ASM("lqc2 %0, 0x20(%1)" : "=j"(c1) : "r"(m1), "m"(m1->m_v2.v));
		acc1 = accMaddY(acc1, b1, changed);
		register s128 d1 __asm__("vf1");
		VU0_ASM("lqc2 %0, 0x30(%1)" : "=j"(d1) : "r"(m1), "m"(m1->m_v3.v));
		acc1 = accMaddZ(acc1, c1, changed);
		d1 = accMaddWRow(d1, changed, acc1);

		out.v = d1;
		saved[0].v = d1;
	}
	}
}

GAME_SECTION(ScaleRelativeXY) void ScaleRelativeXY(Hero *hero, vec4 &out, vec4 &v, float scale)
{
	vec4 saved[2];
	s32 mode = hero->gravityType;
	switch (mode) {
	case 0: {
		// Set the horizontal length while retaining the vertical component.
		s128 src = v.v;
		register s128 factor __asm__("vf2");
		factor = vecFromFloat(scale);
		register s128 changed __asm__("vf4");
		register s128 sq __asm__("vf1");
		changed = src;
		VU0_ASM("vmul.xyzw %0, %1, %1" : "=j"(sq) : "j"(changed));
		sq = vecSum2(sq);
		qRsqrt(factor, sq);
		s64 len;
		len = vecBits(sq);
		saved[0].v = sq;
		if (len) {
			qWait();
			changed = src;
			changed = qScale2(changed);
			out.v = changed;
		} else {
			changed = vecZero2();
			out.v = changed;
		}
		break;
	}
	case 1:
	case 2: {
		s128 input = v.v;
		register s128 bits __asm__("$3");
		// Measure the horizontal component in the hero's local frame.
		register mtx4 *m2 __asm__("$2") = &hero->invMtx;
		register s128 a2 __asm__("vf2");
		a2 = hero->invMtx.m_v0.v;
		FLOAT_BITS_ORDERED(bits, scale);
		register s128 b2 __asm__("vf1");
		VU0_ASM("lqc2 %0, 0x10(%1)" : "=j"(b2) : "r"(m2), "m"(m2->m_v1.v));
		s128 acc2;
		acc2 = accMulXToken(a2, input);
		register s128 c2 __asm__("vf4");
		VU0_ASM("lqc2 %0, 0x20(%1)" : "=j"(c2) : "r"(m2), "m"(m2->m_v2.v));
		acc2 = accMaddYFree(acc2, b2, input);
		register s128 d2 __asm__("vf2");
		VU0_ASM("lqc2 %0, 0x30(%1)" : "=j"(d2) : "r"(m2), "m"(m2->m_v3.v));
		acc2 = accMaddZFree(acc2, c2, input);
		VU0_ASM("vmaddw.xyzw %0, %0, %1w" : "+j"(d2) : "j"(input), "j"(acc2));

		register s128 factor __asm__("vf4");
		factor = bits;
		s128 src;
		src = vecCopy(d2);
		saved[0].v = d2;
		register s128 changed __asm__("vf5");
		register s128 sq __asm__("vf1");
		changed = src;
		VU0_ASM("vmul.xyzw %0, %1, %1" : "=j"(sq) : "j"(changed));
		out.v = d2;
		sq = vecSum2Free(sq);
		VU0_ASM("vrsqrt Q, %0x, %1x" : : "j"(factor), "j"(sq));
		s64 len;
		len = vecBits(sq);
		saved[0].v = sq;
		if (len) {
			qWait();
			changed = src;
			changed = qScale2(changed);
			out.v = changed;
		} else {
			changed = vecZero2();
			out.v = changed;
		}

		// Return the scaled vector to world space.
		mtx4 *m1 = &hero->mtx;
		register s128 a1 __asm__("vf1") = hero->mtx.m_v0.v;
		register s128 b1 __asm__("vf2") = m1->m_v1.v;
		s128 acc1;
		VU0_ASM("vmulax.xyzw ACC, %1, %2x" : "=j"(acc1) : "j"(a1), "j"(changed) : "memory");
		register s128 c1 __asm__("vf3") = m1->m_v2.v;
		acc1 = accMaddY(acc1, b1, changed);
		register s128 d1 __asm__("vf1") = m1->m_v3.v;
		acc1 = accMaddZ(acc1, c1, changed);
		d1 = accMaddWRow(d1, changed, acc1);

		out.v = d1;
		saved[0].v = d1;
	}
	}
}

GAME_SECTION(MulScalarRelativeZ) void MulScalarRelativeZ(Hero *hero, vec4 &out, vec4 &v, float scale)
{
	vec4 saved[1];
	s32 mode = hero->gravityType;
	register float raw __asm__("$3") = scale;
	switch (mode) {
	case 0: {
		s128 p = v.v;
		register long bits __asm__("$2") = ({ union { s32 i; float f; } u; u.f = raw; u.i; });
		s128 factor;
		VU0_ASM("qmtc2.ni %1, %0" : "=j"(factor) : "r"(bits));
		out.v = p;
		p = vecMulZFree(p, factor);
		out.v = p;
		break;
	}
	case 1:
	case 2: {
		register long zero __asm__("$0");
		register long bits __asm__("$3") = ({ union { s32 i; float f; } u; u.f = raw; u.i; }) + zero;
		mtx4 *m2 = &hero->invMtx;
		register s128 input __asm__("vf3");
		register s128 a2 __asm__("vf2");
		VU0_OP("lqc2 %0, %2\n\tlqc2 %1, %3" : "=j"(input), "=j"(a2) : "m"(v.v), "m"(hero->invMtx.m_v0.v) : "memory");
		register s128 b2 __asm__("vf1");
		b2 = *(volatile s128 *)&m2->m_v1.v;
		s128 acc2;
		acc2 = accMulXToken(a2, input);
		register s128 c2 __asm__("vf4");
		c2 = *(volatile s128 *)&m2->m_v2.v;
		VU0_ASM("vmadday.xyzw ACC, %1, %2y" : "+j"(acc2) : "j"(b2), "j"(input) : "memory");
		register s128 d2 __asm__("vf2");
		d2 = *(volatile s128 *)&m2->m_v3.v;
		acc2 = accMaddZ(acc2, c2, input);
		d2 = accMaddWRow(d2, input, acc2);

		s128 factor;
		VU0_ASM("qmtc2.ni %1, %0" : "=j"(factor) : "r"(bits));
		register s128 changed __asm__("vf3") = d2;
		mtx4 *m1 = &hero->mtx;
		changed = vecMulZFree(changed, factor);
		saved[0].v = d2;
		out.v = changed;

		register s128 a1 __asm__("vf1");
		a1 = vecLoad(hero->mtx.m_v0.v);
		register s128 b1 __asm__("vf2");
		VU0_ASM("lqc2 %0, 0x10(%1)" : "=j"(b1) : "r"(m1), "m"(m1->m_v1.v));
		s128 acc1;
		VU0_ASM("vmulax.xyzw ACC, %1, %2x" : "=j"(acc1) : "j"(a1), "j"(changed) : "memory");
		register s128 c1 __asm__("vf4");
		VU0_ASM("lqc2 %0, 0x20(%1)" : "=j"(c1) : "r"(m1), "m"(m1->m_v2.v));
		acc1 = accMaddY(acc1, b1, changed);
		register s128 d1 __asm__("vf1");
		VU0_ASM("lqc2 %0, 0x30(%1)" : "=j"(d1) : "r"(m1), "m"(m1->m_v3.v));
		acc1 = accMaddZ(acc1, c1, changed);
		d1 = accMaddWRow(d1, changed, acc1);

		out.v = d1;
		saved[0].v = d1;
	}
	}
}

GAME_SECTION(MulScalarRelativeXY) void MulScalarRelativeXY(Hero *hero, vec4 &out, vec4 &v, float scale)
{
	typedef union scaleBits {
		/* 0x00 */ float value;
		/* 0x00 */ s32 bits;
	} scaleBits_t;

	vec4 saved[1];
	s32 mode = hero->gravityType;
	register float raw __asm__("$7") = scale;
	switch (mode) {
	case 0: {
		register s32 bx __asm__("$2") = ({ scaleBits_t scalar; scalar.value = raw; scalar.bits; });
		register s128 p __asm__("vf1") = out.v;
		s128 x;
		VU0_ASM("qmtc2.ni %1, %0" : "=j"(x) : "e"(bx));
		register float by __asm__("$3") = raw;
		VU0_ASM("vmulx.x %0, %0, %1x" : "+j"(p) : "j"(x));
		s128 y;
		VU0_ASM("qmtc2.ni %1, %0" : "=j"(y) : "e"(by));
		out.v = p;
		p = vecMulY(p, y);
		out.v = p;
		break;
	}
	case 1:
	case 2: {
		register s128 input __asm__("vf3") = v.v;
		mtx4 *m2 = &hero->invMtx;
		register s128 a2 __asm__("vf2");
		a2 = hero->invMtx.m_v0.v;
		register s32 bits __asm__("$3") = ({ scaleBits_t scalar; scalar.value = raw; scalar.bits; });
		register s128 b2 __asm__("vf1") = m2->m_v1.v;
		s128 acc2;
		VU0_ASM("vmulax.xyzw ACC, %1, %2x" : "=j"(acc2) : "j"(a2), "j"(input) : "memory");
		register s128 c2 __asm__("vf4") = m2->m_v2.v;
		VU0_ASM("vmadday.xyzw ACC, %1, %2y" : "+j"(acc2) : "j"(b2), "j"(input) : "memory");
		register s128 d2 __asm__("vf2") = m2->m_v3.v;
		acc2 = accMaddZ(acc2, c2, input);
		d2 = accMaddWRow(d2, input, acc2);

		s128 factor;
		VU0_ASM("qmtc2.ni %1, %0" : "=j"(factor) : "e"(bits));
		register s128 horiz __asm__("vf1") = d2;
		register float bitsY __asm__("$2") = raw;
		horiz = vecMulXFree(horiz, factor);
		out.v = d2;
		VU0_ASM("qmtc2.ni %1, %0" : "=j"(factor) : "e"(bitsY));
		register s128 changed __asm__("vf3") = horiz;
		register mtx4 *m1 __asm__("$2") = &hero->mtx;
		VU0_ASM("vmulx.y %0, %0, %1x" : "+j"(changed) : "j"(factor) : "memory");
		saved[0].v = d2;
		out.v = changed;
		register s128 a1 __asm__("vf1");
		a1 = vecLoad(hero->mtx.m_v0.v);
		register s128 b1 __asm__("vf2");
		VU0_ASM("lqc2 %0, 0x10(%1)" : "=j"(b1) : "r"(m1), "m"(m1->m_v1.v));
		s128 acc1;
		VU0_ASM("vmulax.xyzw ACC, %1, %2x" : "=j"(acc1) : "j"(a1), "j"(changed) : "memory");
		register s128 c1 __asm__("vf4");
		VU0_ASM("lqc2 %0, 0x20(%1)" : "=j"(c1) : "r"(m1), "m"(m1->m_v2.v));
		acc1 = accMaddY(acc1, b1, changed);
		register s128 d1 __asm__("vf1");
		VU0_ASM("lqc2 %0, 0x30(%1)" : "=j"(d1) : "r"(m1), "m"(m1->m_v3.v));
		acc1 = accMaddZ(acc1, c1, changed);
		d1 = accMaddWRow(d1, changed, acc1);

		out.v = d1;
		saved[0].v = d1;
	}
	}
}

float GetJumpPeak(Hero *, vec4 &, vec4 &, float, s32 *) __asm__("GetJumpPeak");
GAME_SECTION(GetJumpPeak) float GetJumpPeak(Hero *hero, vec4 &position, vec4 &velocity, float gravity, s32 *outTicks)
{
	vec4 *pos = &position;
	register u32 velReg __asm__("$16") = (u32)&velocity;
	vec4 *vel = (vec4 *)velReg;
	register u32 ticksReg __asm__("$18") = (u32)outTicks;
	s32 *ticks = (s32 *)ticksReg;
	float peak;
	switch (hero->gravityType) {
	case 0: {
		float z = ((vec4f *)vel)->z;
		s32 peakTime = (s32)(z / gravity);
		peak = ((vec4f *)pos)->z + z * peakTime - ((peakTime * peakTime + peakTime) >> 1) * gravity;
		if (ticks) *ticks = peakTime;
		return peak;
	}
	case 1:
	case 2: {
		s32 peakTime = (s32)(RelativeZComponent(hero, *vel) / gravity);
		if (ticks) *ticks = peakTime;
		// Retail loads the half-step into $1 before reading the two Z components.
		register float raw __asm__("$1") = 0.5f;
		float half;
		VEC_LOW_ORDERED(half, raw);
		float speedZ = ((vec4f *)vel)->z;
		register float posZ __asm__("$f1") = ((vec4f *)pos)->z;
		return posZ + speedZ * half;
	}
	default:
		return 0.0f;
	}
}


GAME_SECTION(Slope) float Slope(Hero *hero, vec4 &v)
{
	vec4 work[2];
	float z;
	s32 mode = hero->gravityType;
	switch (mode) {
		case 0: {
			s128 direction = v.v;
			register s128 sq __asm__("vf2");
			sq = vecSquareFree(direction);
			sq = vecSum2(sq);
			s128 raw;
			raw = direction;
			qSqrt(sq);
			s128 high;
			high = wordsZFirst(raw);
			z = vecLowFloat(high);
			work[0].v = sq;
			qWait();
			break;
		}
		case 1:
		case 2: {
			register s128 input __asm__("vf3") = v.v;
			mtx4 *matrix = &hero->invMtx;
			register s128 axisX __asm__("vf1") = hero->invMtx.m_v0.v;
			register s128 axisY __asm__("vf2") = matrix->m_v1.v;
			s128 acc;
			VU0_OP("vmulax.xyzw ACC, %1, %2x" : "=j"(acc) : "j"(axisX), "j"(input) : "memory");
			register s128 axisZ __asm__("vf4") = matrix->m_v2.v;
			acc = accMaddY(acc, axisY, input);
			register s128 direction __asm__("vf1") = matrix->m_v3.v;
			acc = accMaddZ(acc, axisZ, input);
			direction = accMaddWRow(direction, input, acc);
			s128 sq;
			sq = vecSquare(direction);
			((volatile vec4 *)work)[0].v = direction;
			sq = vecSum2(sq);
			s128 raw;
			raw = direction;
			s128 high;
			high = wordsZFirstFree(raw);
			z = vecLowFloat(high);
			qSqrt(sq);
			work[0].v = sq;
			qWait();
			break;
		}
		default:
			goto zero;
	}
	{
		register s128 len __asm__("vf1");
		len = qRead();
		s128 bits;
		bits = len;
		float xy = vecLowFloatOrdered(bits);
		work[1].v = len;
		return FastArcTan(z, xy);
	}
zero:
	return 0.0f;
}

s32 WalkToPosStatus(Hero *) __asm__("WalkToPosStatus");

GAME_SECTION(WalkToPosStatus) s32 WalkToPosStatus(Hero *hero)
{
	s32 state = hero->state;
	if (state != HERO_STATE_IDLE_TO_POS) {
		if (state < HERO_STATE_JUMP_TO_POS) {
			if (state < HERO_STATE_WALK_TO_POS)
				goto inactive;
			goto active;
		} else {
			if (state != HERO_STATE_JUMP_TO_POS)
				goto inactive;
			return 1;
		}
	} else {
		return 2;
	}
active:
	return 1;
inactive:
	return 0;
}

GAME_SECTION(IsFPSModeActive) s32 IsFPSModeActive(Hero *hero)
{
	if (!bootSettings.FirstPersonModeOn[hero->mpIndex]) return 0;
	if (hero->timers.noFpsCamTimer || gameMode == 2 || gameMode == 6) return 0;
	if (hero->isLocal && hero->camera->pCurrentUpdCam && hero->camera->pCurrentUpdCam->type == 5) return 0;
	if (hero->state == 0x71 || hero->state == 0x31 || hero->state == 0x1c || hero->state == 0x8e || hero->state == 0x8f) return 0;
	return bootSettings.FirstPersonModeOn[hero->mpIndex];
}

float OrganicDelt(float &, float, float &, float, float, float) __asm__("OrganicDelt");
void FPS_SetCamera(Hero *) __asm__("FPS_SetCamera");
GAME_SECTION(FPS_SetCamera) void FPS_SetCamera(Hero *hero)
{
	union {
		/* 0x00 */ s128 temp;
		/* 0x00 */ float trig[4];
	} work;
	vec4 lenOut[1], saved[1];

	if (hero->fps.camHeroOfs == 0.0f) hero->fps.camHeroOfs = 1.15f;
	float a1 = NtscPalAccelPerSecAdjuster;
	float ma = 32.0f;
	float s1 = NtscPalSpeedPerSecAdjuster;
	float ms = 64.0f;
	a1 *= ma;
	s1 *= ms;
	float factor = hero->heroSpeedAdjuster;
	float accel = a1 * factor;
	float speed = s1 * factor;
	float ideal;
	if (hero->fps.active == 1) ideal = 2.0f;
	else {
		if (((hero->state == HERO_STATE_CROUCH || hero->state == HERO_STATE_THROW_ATTACK) && hero->fps.active == 2) || hero->lookAndCrouch) ideal = 0.6f;
		else ideal = 1.15f;
		if (hero->stateType == HERO_TYPE_LEDGE) ideal = 1.75f;
	}
	hero->fps.camEffVel = hero->move.actual;
	s128 ones;
	s32 enable = 1;
	s32 active = hero->fps.active;
	ones = vecOneFree();
	if (active != enable) goto update;
	goto checkGround;

resetHeight:
	hero->fps.ignoreGroundHeight = 0;
	goto update;

checkGround:
	{
		if (hero->stateType != HERO_TYPE_JUMP) goto resetHeight;
		if (hero->state == HERO_STATE_MOON_JUMP) goto reset;
		if (hero->state == HERO_STATE_LEDGE_JUMP) goto resetHeight;
		if (hero->ground.dist < 3.5f && !hero->fps.ignoreGroundHeight) {
			if (hero->track.pMoby) {
				register s128 vel __asm__("$2") = hero->track.prevVel.v;
				register s128 tmp __asm__("$3");
				tmp = wordsYzxFree(vel);
				register float y __asm__("$f2") = vecLowFloatOrdered(tmp);
				float x = vecLowFloatOrdered(vel);
				float xy = x + y;
				MMI_OP("pextuw %0, $0, %1" : "=r"(tmp) : "r"(vel));
				float z = vecLowFloatOrdered(tmp);
				z = fastAbs(z);
				xy = fastAbs(xy);
				if (!(xy < z)) enable = 0;
				s32 keep = enable ^ 1;
				if (!keep) goto update;
			}
			vec4 *actual = &hero->move.actual;
			register vec4 *src __asm__("$6") = actual;
			ScaleRelativeZ(hero, hero->fps.camEffVel, *src, 0.0f);
			float vz = RelativeZComponent(hero, *actual);
			float ht = hero->fps.camHeroOfs;
			s128 unit;
			VU0_OP("vmaxw.xyzw %0, vf0, vf0w" : "=j"(unit));
			s128 pos = hero->pos.v;
			s128 delta;
			delta = vecLoadFree(hero->ground.point.v);
			ht -= vz;
			delta = vecSub3(delta, pos);
			delta = vecSquare(delta);
			accSum2(delta);
			hero->fps.camHeroOfs = ht;
			unit = accAddZ(unit, delta);
			qSqrt(unit);
			work.temp = unit;
			qWait();
			VU0_ASM("vaddq.x %0, vf0, Q" : "=j"(delta));
			float threshold = 1.0f;
			s128 bits;
			bits = delta;
			float dist = vecLowFloat(bits);
			lenOut[0].v = delta;
			VU0_OP("vmaxw.xyzw %0, vf0, vf0w" : "=j"(ones));
			if (dist > threshold) dist = hero->ground.dist;
			ideal = 2.0f - dist;
		} else hero->fps.ignoreGroundHeight = 1;
		goto update;
reset:
		hero->fps.ignoreGroundHeight = 0;
		ones = vecOne();
	}
update:
	saved[0].v = ones;
	OrganicDelt(hero->fps.camHeroOfs, ideal, hero->fps.camHeroOfsSpeed, accel, accel, speed);
	register mtx3 *world __asm__("$3") = hero->fps.fVars.pWorldMtx;
	s128 axis = world->m_v2.v;
	ones = saved[0].v;
	s128 scale;
	scale = vecFromFloatFree(hero->fps.camHeroOfs);
	register s128 off __asm__("vf3") = axis;
	register s128 sum __asm__("vf1");
	VU0_ASM("vmul.xyzw %0, %1, %1" : "=j"(sum) : "j"(off));
	sum = vecSum3Self(sum, ones);
	qRsqrt(scale, sum);
	s32 check;
	check = vecBits(sum);
	work.temp = sum;
	if (check) {
		qWait();
		off = axis;
		off = qScale3(off);
	} else  off = vecZero3();
	s128 pos = hero->pos.v;
	s32 sand = HERO_TYPE_QUICKSAND;
	scale = vecCopy(off);
	s32 state = hero->stateType;
	scale = vecAdd3(scale, pos);
	pos = scale;
	hero->fps.camPos.v = pos;
	if (state == sand || hero->state == HERO_STATE_QUICKSAND_JUMP) {
		register s32 v __asm__("$3") = floatBits(hero->ground.quicksandHeight + 0.75f);
		register long bits __asm__("$2") = v;
		VU0_ASM("qmtc2.ni %1, %0" : "=j"(scale) : "r"(bits));
		pos = vecMaxZ(pos, scale);
		hero->fps.camPos.v = pos;
	}
	float yrot = hero->fps.fVars.y_rot;
	if (yrot > 0.0f) {
		float ratio = 1.57079637f;
		register s32 raw __asm__("$3");
		s128 vu;
		VU0_OP("mfc1 %0, %2\n\tqmtc2.ni %0, %1" : "=r"(raw), "=j"(vu) : "f"(yrot));
		// Keep the gain load and division on the same line for SN scheduling.
		float gain = 0.45f; ratio = yrot / ratio;
		register s128 trig __asm__("$3");
		trig = vecSinCos(vu);
		register s128 tmp __asm__("$2");
		MMI_ASM("prot3w %0, %1" : "=r"(tmp) : "r"(trig));
		float sn = vecLowFloatOrdered(trig);
		register float cs __asm__("$f1") = vecLowFloatOrdered(tmp);
		register s32 sb __asm__("$6");
		FLOAT_BITS_ORDERED(sb, sn);
		s32 zero = 0;
		work.trig[0] = sn;
		trig = wordsMergeLowFree(zero, sb);
		work.trig[1] = cs;
		register s32 cb __asm__("$4");
		FLOAT_BITS_ORDERED(cb, cs);
		ratio *= gain;
		tmp = wordsMergeLow(zero, cb);
		register s128 packed __asm__("$5");
		MMI_ASM("pcpyld %0, %1, %2" : "=r"(packed) : "r"(trig), "r"(tmp));
		register s128 a __asm__("vf5") = hero->fps.fVars.mtx.m_v0.v;
		off = vecFromBits(packed);
		mtx3 *m = &hero->fps.fVars.mtx;
		register s32 r __asm__("$6");
		FLOAT_BITS_ORDERED(r, ratio);
		register long bits __asm__("$2") = r;
		register s128 b __asm__("vf1");
		VU0_OP("lqc2 %0, 0x10(%1)" : "=j"(b) : "r"(m), "m"(m->m_v1.v));
		VU0_ASM("qmtc2.ni %1, %0" : "=j"(scale) : "r"(bits));
		off = vecScale3(off, scale);
		register s128 c __asm__("vf4");
		VU0_OP("lqc2 %0, 0x20(%1)" : "=j"(c) : "r"(m), "m"(m->m_v2.v));
		accMulX(a, off);
		scale = hero->fps.camPos.v;
		VU0_ASM("vmadday.xyzw ACC, %0, %1y" : : "j"(b), "j"(off));
		accMaddZ(c, off);
		b = accAddW(off);
		VU0_ASM("vadd.xyz %0, %0, %1" : "+j"(scale) : "j"(b));
		hero->fps.camPos.v = scale;
	}
}

GAME_SECTION(FPS_ResetCameraHeight) void FPS_ResetCameraHeight(Hero *hero)
{
	if (hero->fps.active == 1) {
		hero->fps.camHeroOfs = 2.0f;
		return;
	}
	float height;
	if (((hero->state == 4 || hero->state == 21) && hero->fps.active == 2) || hero->lookAndCrouch)
		height = 0.6f;
	else height = 1.15f;
	hero->fps.camHeroOfs = height;
	if (hero->stateType == 3) hero->fps.camHeroOfs = 1.75f;
}

void ToggleFPSMode(Hero *, s32) __asm__("ToggleFPSMode");
GAME_SECTION(ToggleFPSMode) void ToggleFPSMode(Hero *hero, s32 type)
{
	if (!type) {
		bootSettings.FirstPersonModeOn[hero->mpIndex] = 0;
		hero->fps.fVars.ext_pos_ofs.v = 0;
		*(s128 *)&hero->fps.fVars.ext_rot_ofs = 0;
		hero->fps.camHeroOfs = 1.15f;
		hero->fps.fVars.max_y_rot = 1.553343f;
		hero->fps.fVars.flags |= 1;
		hero->fps.fVars.min_y_rot = -1.553343f;
		hero->fps.active = 0;
		hero->lockOn.strafing = 0;
	} else {
		vec4 lenSq[1], tmp[1], dir[1];
		register s128 one __asm__("vf2");
		one = vecOneFree();
		vec4 *ptr = dir;
		register s128 v __asm__("vf1") = hero->camera->uMtx.m_v0.v;
		register s128 square __asm__("vf3");
		square = vecSquare(v);
		s128 acc;
		acc = accSum2Free(square);
		VU0_ASM("vmaddz.x %0, %0, %1z" : "+j"(one) : "j"(square), "j"(acc));
		dir[0].v = v;
		s32 bits;
		bits = vecBitsFree(one);
		lenSq[0].v = one;
		qInvSqrt(one);
		if (bits) {
			qWait();
			VU0_ASM("lqc2 %0, 0(%1)" : "=j"(v) : "r"(ptr) : "memory");
			v = qScale3Free(v);
			ptr->v = v;
		} else {
			v = vecZero3Free();
			tmp[0].v = v;
			dir[0].v = v;
		}
		hero->fps.fVars.ext_pos_ofs.v = 0;
		*(s128 *)&hero->fps.fVars.ext_rot_ofs = 0;
		hero->fps.camDir = dir[0];
		hero->fps.fVars.flags &= ~1;
		switch (type) {
		case 2:
			bootSettings.FirstPersonModeOn[hero->mpIndex] = type;
			hero->fps.active = type;
			if (*(volatile s32 *)&SphericalWorld) {
				hero->fps.fVars.max_y_rot = 1.2217305f;
				hero->fps.fVars.min_y_rot = -1.2217305f;
			} else {
				hero->fps.fVars.max_y_rot = 1.553343f;
				hero->fps.fVars.min_y_rot = -1.553343f;
			}
			hero->fps.camHeroOfs = 1.15f;
			break;
		case 1: {
			bootSettings.FirstPersonModeOn[hero->mpIndex] = type;
			hero->fps.active = type;
			{
				s128 axis;
				s128 amount;
				float ext;
				if (*(volatile s32 *)&Level == 1) {
					s128 raw;
					HERO_FPS_OFFSET(raw, axis, hero->fps.fVars.ext_pos_ofs.v);
					amount = raw;
					ext = 6.0f;
				} else {
					u32 raw = 0xc0c00000;
					axis = ((volatile Hero *)hero)->fps.fVars.ext_pos_ofs.v;
					amount = vecFromBits(raw);
					ext = 6.0f;
				}
				axis = vecSetX(axis, amount);
				vecStore(hero->fps.fVars.ext_pos_ofs.v, axis);
				hero->fps.fVars.ext_extension = ext;
			}
			register s32 raw __asm__("$2") = fastZero();
			register s128 axis __asm__("vf1");
			axis = vecLoad(hero->fps.fVars.ext_pos_ofs.v);
			s128 amount;
			VU0_OP("qmtc2.ni %1, %0" : "=j"(amount) : "r"(raw) : "memory");
			axis = vecSetZFree(axis, amount);
			hero->fps.fVars.ext_pos_ofs.v = axis;
			hero->fps.fVars.max_y_rot = 1.2217305f;
			hero->fps.fVars.min_y_rot = -1.2217305f;
			hero->fps.camHeroOfs = 2.0f;
			break;
		}
		}
	}
}

GAME_SECTION(PlayGetHitSound) void PlayGetHitSound(Hero *hero)
{
	s32 sound;
	switch (hero->pMoby->oClass) {
	case 0x251d:
	case 0x2581:
		sound = 0x26;
		break;
	case 0x251e:
	case 0x2582:
		sound = 0x27;
		break;
	case 0x251f:
	case 0x2583:
		sound = 0x28;
		break;
	case 0x2520:
	case 0x2584:
		sound = 0x29;
		break;
	case 0x2521:
	case 0x2585:
		sound = 0x2a;
		break;
	case 0x2522:
	case 0x2586:
		sound = 0x2b;
		break;
	case 0x2523:
	case 0x2587:
		sound = 0x2c;
		break;
	case 0x2524:
	case 0x2588:
		sound = 0x2d;
		break;
	case 0x2525:
	case 0x2589:
		sound = 0x2e;
		break;
	case 0x2526:
	case 0x258a:
		sound = 0x2f;
		break;
	case 0x2527:
	case 0x258b:
		sound = 0x30;
		break;
	case 0x2528:
	case 0x258c:
		sound = 0x31;
		break;
	case 0x2529:
	case 0x258d:
		sound = 0x32;
		break;
	case 0x252a:
	case 0x258e:
		sound = 0x33;
		break;
	case 0x252b:
	case 0x258f:
		sound = 0x34;
		break;
	case 0x252c:
	case 0x2590:
		sound = 0x35;
		break;
	case 0x252d:
	case 0x2591:
		sound = 0x36;
		break;
	case 0x252e:
	case 0x2592:
		sound = 0x37;
		break;
	case 0x252f:
	case 0x2593:
		sound = 0x38;
		break;
	case 0x23f7:
	case 0x251c:
	case 0x2580:
		sound = 0x13;
		break;
	default:
		sound = 0x13;
		break;
	}
	sound_MobyPlay(sound, 0, hero->pMoby);
}

GAME_SECTION(func_00525BF8) void GetPlayerInput(Hero *)
{
}

GAME_SECTION(CalcProgressToNextHpLevel) float CalcProgressToNextHpLevel(Hero *hero)
{
	return SubLerp(HeroSave.xp, hero->baseExperience, hero->currentAcumXp);
}

GAME_SECTION(DeleteGadgets) void DeleteGadgets(Hero *hero)
{
	for (s32 i = 0; i < 6; ++i) KillGadget(hero, i, gsFrame);
}

GAME_SECTION(QueueRespawnHelpMess) void QueueRespawnHelpMess(Hero *hero)
{
	if (g_gameType != 1) return;
	if (!mp_IsHelpPlayed(hero, 0)) mp_PlayHelp(hero, 0);
	else if (!mp_IsHelpPlayed(hero, 2) && !mp_IsHelpPlayed(hero, 3)) mp_PlayControllerHelp(hero, 2, 3);
	else if (!mp_IsHelpPlayed(hero, 1)) mp_PlayHelp(hero, 1);
	else if (!mp_IsHelpPlayed(hero, 4) && g_NW_GameOptions->gameFlags[9]) mp_PlayHelp(hero, 4);
	else if (Level % 10 < 6 && !mp_IsHelpPlayed(hero, 5) && (u8)g_NW_GameSettings->gameRules != 2) mp_PlayHelp(hero, 5);
	else if (Level % 10 < 6 && !mp_IsHelpPlayed(hero, 20) && (u8)g_NW_GameSettings->gameRules != 2) mp_PlayHelp(hero, 20);
}

GAME_SECTION(GetStartWeaponGadgetId) s32 GetStartWeaponGadgetId(Hero *hero)
{
	s32 gadgetOrderPreference[8] = {2, 3, 7, 5, 6, 4, 15, 8};
	s32 gadgetID = 1;
	for (s32 i = 0; i < 8; ++i) {
		if (GB_IsWeaponEnabled(gadgetOrderPreference[i])) {
			gadgetID = gadgetOrderPreference[i];
			break;
		}
	}
	return gadgetID;
}

GAME_SECTION(GiveMeRandomWeapons) void GiveMeRandomWeapons(Hero *hero, s32 numWeapons)
{
	s32 i;
	s32 numRandWeapons = 8;
	s32 numSwap = MB_rand(4) + 3;
	for (i = 0; i < numSwap && i < numRandWeapons; ++i) {
		s32 tmp = randWeapons[i];
		s32 idx = i < 3 ? MB_rand(5) + 3 : MB_rand(numRandWeapons);
		idx %= numRandWeapons;
		randWeapons[i] = randWeapons[idx];
		randWeapons[idx] = tmp;
	}
	s32 numEnabled = 0;
	for (i = 0; i < numRandWeapons; ++i) {
		if (GB_IsWeaponEnabled(randWeapons[i])) {
			MakeGadgetAvailable(hero, randWeapons[i], 0, 1);
			if (hero->isLocal) AddToQuickSelect(((s32 (**)(Hero *))hero->__vtable)[19](hero), randWeapons[i], -1);
			if (!numEnabled || randWeapons[i] == 2) RequestGadgetEquip(hero, randWeapons[i]);
			if (++numEnabled == numWeapons) break;
		}
	}
	if (!numEnabled) {
		s32 startWeaponGadgetId = GetStartWeaponGadgetId(hero);
		MakeGadgetAvailable(hero, startWeaponGadgetId, 0, 1);
		RequestGadgetEquip(hero, startWeaponGadgetId);
	}
}

void Camera_resetToFollow(s32, bool) __asm__("Camera_resetToFollow");
bool Help_QueueMessageEveryNTimes(s16, s16, s32, s32) __asm__("Help_QueueMessageEveryNTimes");
MobyInstance *SpawnMoby_3709(MobyInstance *, s32, s32) __asm__("SpawnMoby_3709");
void M3709_MakeHeroControlled(MobyInstance *, s32) __asm__("M3709_MakeHeroControlled");
void HandleEvent(Hero *, guberEvent_t *) __asm__("HandleEvent");

static inline void readByte(guberEvent_t *event, u8 &value) { read(event, (char *)&value, 1); }

typedef struct update3709 {
	/* 0x000 */ SubVars subVars;
	/* 0x050 */ TargetVars tVars;
	/* 0x0e0 */ MoveVars_V2 mVars;
	/* 0x290 */ FlashVars fVars;
	/* 0x2a0 */ moby *pMorphed;
	/* 0x2a4 */ s32 lifetime;
	/* 0x2a8 */ float origScale;
	/* 0x2ac */ float morphScale;
	/* 0x2b0 */ s32 death;
	/* 0x2b4 */ s32 formerPlayerIdx;
	/* 0x2b8 */ s32 iSoundLoopHandle;
	/* 0x2bc */ s32 flameOn;
	/* 0x2c0 */ moby *pTargetMoby;
	/* 0x2c4 */ s32 pad[2];
	/* 0x2d0 */ vec4 target;
} update3709_t;
typedef char checkCritterSize[sizeof(update3709_t) == 0x2e0 ? 1 : -1];
typedef char checkCritterDeath[(s32)&((update3709_t *)0)->death == 0x2b0 ? 1 : -1];

static inline void spawnCritter(Hero *hero, s32 duration, s32 type)
{
	s32 owner;
	MobyInstance *animal;
	if (g_gameType == 1 && hero->isLocal)
		Help_QueueMessageEveryNTimes(0x2992, 0x309, 3, 2);
	animal = SpawnMoby_3709(hero->pMoby, duration, type);
	owner = hero->mpIndex;
	hero->pSheepMoby = animal;
	M3709_MakeHeroControlled(animal, owner);
	hero->hitPoints = 1.0f;
}

GAME_SECTION(HandleEvent) void HandleEvent(Hero *hero, guberEvent_t *event)
{
	switch (event->netEvent.eventID) {
	case 5:
	case 7:
	case 8:
	case 9: {
		if (hero->stateType == HERO_TYPE_DEATH || hero->pSheepMoby)
			return;
		u8 who, secs;
		readByte(event, who);
		readByte(event, secs);
		TargetVars *target = MB_getTargetVars(hero->pMoby);
		target->morphoraySpecial = 3;
		if (hero->isLocal) {
			s128 pos = hero->pos.v;
			AddGravity(hero, hero->pos, hero->pos, -0.7f);
			SpawnBackpack(hero);
			hero->pos.v = pos;
		}
		WeaponStripMe(hero);
		((s32 (*)(Hero *, s32, s32, bool, bool))((void **)hero->__vtable)[15])(hero, HERO_STATE_VEHICLE, 1, true, true);
		hero->camera->camHeroData.critterMode = 1;
		hero->gravityType = 0;
		hero->desiredCam = 0;
		if (hero->isLocal)
			Camera_resetToFollow(((s32 (*)(Hero *))((void **)hero->__vtable)[19])(hero), true);
		hero->invisible = 1;
		hero->rot.x = 0.0f;
		hero->rot.y = 0.0f;
		hero->thrust.actual = 0.0f;
		s32 duration = secs * 60;
		((void (*)(Hero *))((void **)hero->__vtable)[14])(hero);
		if (event->netEvent.eventID == 5) {
			spawnCritter(hero, duration, 1);
		} else if (event->netEvent.eventID == 8) {
			spawnCritter(hero, duration, 0);
		} else if (event->netEvent.eventID == 9) {
			spawnCritter(hero, duration, 3);
		} else {
			spawnCritter(hero, duration, 2);
		}

		target = MB_getTargetVars(hero->pMoby);
		if (target)
			target->morphoraySpecial = 3;
		break;
	}
	case 6: {
		u8 resurrect, fall;
		readByte(event, resurrect);
		readByte(event, fall);
		TargetVars *target = MB_getTargetVars(hero->pMoby);
		if (target)
			target->morphoraySpecial = 1;
		MobyInstance *sheep = hero->pSheepMoby;
		if (sheep && sheep->state != 0xfe && sheep->state != 0xfd && sheep->pVar) {
			update3709_t *critter = (update3709_t *)sheep->pVar;
			if (resurrect)
				critter->death = 2;
			else if (fall)
				critter->death = 3;
			else
				critter->death = 1;
		}
		hero->pSheepMoby = 0;
		break;
	}
	}
}

GAME_SECTION(CreateSheepDeathEvent) void CreateSheepDeathEvent(Hero *hero, bool res, bool fall)
{
	if (!EventExists(hero, 6)) {
		guberEvent_t *event = CreateEvent(hero, 6, 0, 0);
		u8 data = res;
		write(event, (char *)&data, 1);
		data = fall;
		write(event, (char *)&data, 1);
	}
}

GAME_SECTION(IsPlayerLinkHealthy) bool IsPlayerLinkHealthy(Hero *hero)
{
	bool healthy = false;
	if (g_nwInfo.onlyLocalPlayers) return true;
	if (gameMode == 15) return true;
	if (hero) {
		if (hero->isLocal) {
			healthy = true;
			if (g_nwInfo.NumClients > 1 && g_nwInfo.m_LastUdpPacketReceivedFromAnyone < g_nwInfo.NetFrameTime - 2000) {
				if (g_GameControllerData.timeStart > 0) healthy = false;
			}
		} else {
			s32 idx = (u8)g_nwInfo.m_ClientIndexRemapper[hero->pNetPlayer->netClientIndex];
			s32 timeDT = g_nwInfo.NetFrameTime - g_nwInfo.m_LastUdpPacketReceived[idx];
			if (timeDT <= 1500) healthy = true;
		}
	}
	return healthy;
}

extern MobyInstance *DynamicNetBogeysList[] __asm__("CollMobyList+576");

static inline s128 fpsDot3(s128 a, s128 b, s128 one) { return vecSum3Self(vecMul4(a, b), one); }

static inline bool fpsSameTeam(Guber *obj, s32 team)
{
	return ((bool (**)(Guber *, s32))obj->__vtable)[7](obj, team);
}

// Address CollOutput.ip directly for the collision retry.
extern vec4 fpsHitPoint[] __asm__("CollOutput+32");
// The previous function returns at 0x526510. ResetHero points eight bytes past this orphaned epilogue.
JUNK_ASM(func_00526518, "\taddiu $29, $29, 0x70\n\tnop\n");
void mpFPSCam_NetTargeting(FpsCamVars &) __asm__("mpFPSCam_NetTargeting");
/* Not byte-exact yet: 2 instruction words differ from retail. */
GAME_SECTION(mpFPSCam_NetTargeting) void mpFPSCam_NetTargeting(FpsCamVars &cam)
{
	typedef struct fpsTargets {
		/* 0x000 */ s128 sum;
		/* 0x010 */ s128 length;
		/* 0x020 */ MobyInstance *candidates[16];
		/* 0x060 */ vec4 points[16];
		/* 0x160 */ float blend[16];
		/* 0x1a0 */ vec4 end;
		/* 0x1b0 */ MobyInstance *previous;
		/* 0x1c0 */ vec4 point;
		/* 0x1d0 */ s128 one;
	} fpsTargets_t;
	fpsTargets_t work;
	register MobyInstance *prev __asm__("$2") = cam.pTarget;
	work.previous = prev;
	register s32 team __asm__("$2") = cam.allegiance;
	s32 mask = team == 0 ? 0x10 : (team ^ 1) == 0 ? 8 : 0;
	register s128 forward __asm__("vf5") = cam.mtx.m_v0.v;
	register s128 initialOne __asm__("vf1") = vecOne();
	float range = cam.range;
	work.one = initialOne;
	register s128 dir __asm__("vf4") = forward;
	s32 rangeBits;
	FLOAT_BITS_ORDERED(rangeBits, range);
	s128 square = vecCopy(dir);
	register s128 num __asm__("vf3") = vecFromBits(rangeBits);
	register s128 squared __asm__("vf2") = vecSquareNew(square);
	cam.pTarget = 0;
	accSum2(squared);
	cam.target_blend_fac = 0;
	s128 sq = accAddZ(initialOne, squared);
	qRsqrt(num, sq);
	register s128 bits __asm__("$2") = vecToGpr(sq);
	work.sum = sq;
	if ((s64)bits) {
		qWait();
		dir = qScale3(vecCopy(forward));
		work.end.v = dir;
	} else {
		dir = vecZero3();
		work.end.v = dir;
	}
	bool hit = false;
	s32 flags = 0;
	s32 pass = 0;
	work.end.v = vecAdd3(dir, cam.pos.v);

	for (; CollLine_Fix(&cam.pos, &work.end, flags, cam.pExcludeMoby, 0) && pass < 2; ++pass) {
		bool skip = false;
		MobyInstance *m = CollOutput.pMoby;
		if (m && (m->modeBits & 0x1000)) {
			s32 triggers = m->triggers & mask;
			skip = triggers != 0;
			if (!skip) {
				Guber *obj = GetObject(m);
				if (obj) {
					skip = true;
					if (!fpsSameTeam(obj, cam.allegiance)) {
						register s32 close __asm__("$3") = 1;
						s128 from = cam.pos.v;
						s128 target = vecSub3(CollOutput.pMoby->pos.v, from);
						register s128 targetOne __asm__("vf1") = static_cast<volatile s128 &>(work.one);
						target = vecSquareSelf(target);
						Hero *heroPtr = (Hero *)cam.pHero;
						target = vecSum3Self(target, targetOne);
						static_cast<volatile s128 &>(work.sum) = target;
						float targetDist = vecLowFloatOrdered(vecToGpr(target));
						s128 heroOne = work.one;
						s128 heroOffset = vecSub3(heroPtr->pos.v, from);
						heroOffset = vecSquareSelf(heroOffset);
						heroOffset = vecSum3Self(heroOffset, heroOne);
						float heroDist = vecLowFloatOrdered(vecToGprFree(heroOffset));
						work.sum = heroOffset;
						if (!(targetDist < heroDist))
							close = 0;
						s32 block = close ? skip : 0;
						if (!block && !mpFPSCam_NetTargetingAnnoyingSpecialCases(heroPtr, CollOutput.pMoby, obj)) {
							cam.pTarget = CollOutput.pMoby;
							cam.target_blend_fac = 1.0f;
							skip = false;
						}
					}
				}
			}
		}
		if (skip && !pass) {
			s128 delta = vecSub3(cam.pos.v, fpsHitPoint[0].v);
			register s128 one __asm__("vf5") = work.one;
			s128 value = vecSquareSelf(delta);
			float threshold = 25.0f;
			value = vecSum3SelfFree(value, one);
			float distance = vecLowFloat(vecToGpr(value));
			work.sum = value;
			if (distance < threshold) {
				flags = 2;
				continue;
			}
		}
		cam.aim_pos.v = fpsHitPoint[0].v;
		hit = true;
		break;
	}
	if (!hit)
		cam.aim_pos.v = work.end.v;

	if (!cam.pTarget && cam.range != 0.0f) {
		float best = 37000000.0f;
		float limit = FastCos(cam.max_target_angle * (GameCamera[cam.cam_slot].fov.ideal / 1.1100293f));

		s32 count = 0;
		// Retail spins before scanning and again for undrawn candidates.
		for (s32 wait = 15; wait != -1; --wait) {
		}

		for (s32 i = 0; i < 256; ++i) {
			register MobyInstance **list __asm__("$3") = DynamicNetBogeysList;
			MobyInstance *m = list[i];
			if (!m || !m->collData || m == cam.pExcludeMoby)
				continue;
			if ((u8)g_NW_GameSettings->gameRules != 2 && (m->triggers & mask))
				continue;
			if (!m->drawn) {
				if (g_gameType != 1 || !((u8 *)g_NW_GameOptions->gameFlags)[0x32] ||
				    !g_NW_GameOptions->gameFlags[0x34] || m->oClass == 0x10c2)
					continue;
				for (s32 wait = 9; wait >= 0; --wait) {
				}
			}
			TargetVars *target = MB_getTargetVars(m);
			if (!target)
				continue;
			u32 height;
			__builtin_memcpy(&height, &target->targetHeight, sizeof(height));
			register u32 raw __asm__("$4") = height;
			register s128 high __asm__("$3");
			MMI_ASM("pextlw %0,$0,%1" : "=r"(high) : "r"(raw));
			register s128 x __asm__("vf1");
			VU0_ASM("lqc2 %0,%1" : "=j"(x) : "m"(m->rMtx.m_v0.v));
			register s32 z0 __asm__("$6") = fastZeroOrdered();
			register s32 z1 __asm__("$5") = fastZeroOrdered();
			register s128 low __asm__("$2");
			MMI_ASM("pextlw %0, %1, %2" : "=r"(low) : "r"(z1), "r"(z0));
			s128 from = cam.pos.v;
			register s128 pair __asm__("$4") = wordsJoinLow(high, low);
			s128 unit = work.one;
			s128 axis;
			VU0_ASM("qmtc2.ni %1,%0" : "=j"(axis) : "r"(pair));
			register mtx3 *matrix __asm__("$4") = &m->rMtx;
			accMulX(x, axis);
			register s128 y __asm__("vf2") = vecLoad(matrix->m_v1.v);
			s128 z = vecLoad(matrix->m_v2.v);
			accMaddY(y, axis);
			accMaddZ(z, axis);
			s128 origin = m->pos.v;
			register s128 displacement __asm__("vf1");
			VU0_ASM("vmaddw.xyzw %0,vf0,%1w" : "=j"(displacement) : "j"(axis));
			work.point.v = vecAdd3(displacement, origin);
			s128 delta = vecCopy(vecSub3(work.point.v, from));
			register s128 v __asm__("vf2") = vecSum3Self(vecSquare(delta), unit);
			qSqrt(v);
			static_cast<volatile s128 &>(work.sum) = v;
			s128 length = qWaitRead();
			float range = cam.range;
			float dist = vecLowFloatOrdered(vecToGpr(length));
			work.length = length;
			if (range < dist)
				continue;
			float one = 1.0f;
			s128 forwardAxis = vecLoad(cam.mtx.m_v0.v);
			float scale = one / dist;
			register s32 scaleBits __asm__("$3");
			FLOAT_BITS_ORDERED(scaleBits, scale);
			register s64 bits __asm__("$2") = scaleBits;
			s128 factor;
			VU0_ASM("qmtc2.ni %1,%0" : "=j"(factor) : "r"(bits));
			delta = vecScale3(delta, factor);
			register s128 value __asm__("vf1");
			VU0_ASM("vmul.xyzw %0,%1,%2" : "=j"(value) : "j"(delta), "j"(forwardAxis));
			value = vecSum3Self(value, unit);
			float dot = vecLowFloatOrdered(vecToGpr(value));
			work.sum = value;
			if (dot < limit)
				continue;
			float blend = (dot - limit) / (1.0f - limit);
			float score = dist + (dist + dist) * (1.0f - blend);
			Guber *obj = GetObject(m);
			if (obj && cam.pHero && fpsSameTeam(obj, ((Hero *)cam.pHero)->mpTeam))
				continue;
			if (!(score < best))
				continue;
			if (obj && mpFPSCam_NetTargetingAnnoyingSpecialCases((Hero *)cam.pHero, m, obj))
				continue;
			best = score;
			work.candidates[count] = m;
			register s128 vpoint __asm__("$2") = work.point.v;
			*(s128 *)&work.points[count] = vpoint;
			work.blend[count] = blend;
			++count;
			register s32 space __asm__("$2") = count < 16;
			if (!space)
				break;
		}
		// Try the best score first, then fall back to earlier visible candidates.
		s32 i = count - 1;
		if (i >= 0) {
			s128 unit = work.one;
			s32 slot = i * sizeof(MobyInstance *);
			for (; i >= 0; slot -= (s32)sizeof(MobyInstance *), --i) {
				s128 from = vecLoad(cam.pos.v);
				register s32 pointOffset __asm__("$4") = i * sizeof(vec4);
				register s128 offset __asm__("vf2");
				VU0_ASM("lqc2 %0,%1" : "=j"(offset) : "m"(*(s128 *)&work.points[i]));
				s32 close = 1;
				offset = vecSub3(offset, from);
				Hero *player = (Hero *)cam.pHero;
				s128 value = vecSum3Self(vecSquareSelf(offset), unit);
				static_cast<volatile s128 &>(work.sum) = value;
				float targetDist = vecLowFloatOrdered(vecToGpr(value));
				s128 playerDelta = vecSub3(player->pos.v, from);
				value = vecSum3Self(vecSquareSelf(playerDelta), unit);
				float heroDist = vecLowFloatOrdered(vecToGpr(value));
				work.sum = value;
				if (!(targetDist < heroDist))
					close = 0;
				s64 check = close;
				if (check)
					continue;
				register u8 *pointBase __asm__("$5") = (u8 *)&work.points;
				register s32 collisionFlags __asm__("$6") = 0;
				s32 blocked =
				    CollLine_Fix(&cam.pos, (vec4 *)(pointBase + pointOffset), collisionFlags, cam.pExcludeMoby, 0);
				u8 *candidates = (u8 *)&work.candidates;
				if (blocked && CollOutput.pMoby != (*(MobyInstance **)(candidates + slot))) {
					register s32 candidateClass __asm__("$2") = 0x109f;
					if ((*(MobyInstance **)(candidates + slot))->oClass != candidateClass || !CollOutput.pMoby)
						continue;
					register s32 collisionClass __asm__("$2") = 0x109e;
					if (CollOutput.pMoby->oClass != collisionClass)
						continue;
				}
				u8 *entry = slot + (u8 *)&work;
				cam.pTarget = (*(MobyInstance **)(candidates + slot));
				cam.target_blend_fac = *(float *)(entry + (u32) & ((fpsTargets_t *)0)->blend);
				break;
			}
		}
	}
	if (cam.pTarget) {
		register MobyInstance *current __asm__("$2") = cam.pTarget;
		if (current == work.previous) {
			s128 pos;
			VU0_ASM("lqc2 %0,%2(%1)" : "=j"(pos) : "r"(current), "i"((u32) & ((MobyInstance *)0)->pos));
			register s128 previous __asm__("vf3");
			VU0_ASM("lqc2 %0,%1" : "=j"(previous) : "m"(cam.target_last_pos.v));
			s128 velocity = vecSub3(pos, previous);
			register s128 v __asm__("vf2") = vecSquareNew(velocity);
			cam.target_vel.v = velocity;
			accSum2(v);
			v = accAddZSelf(v, work.one);
			qSqrt(v);
			static_cast<volatile s128 &>(work.sum) = v;
			register s128 length __asm__("vf1") = qWaitRead();
			float maxSpeed = 0.2f;
			float speed = vecLowFloatOrdered(vecToGpr(length));
			work.length = length;
			if (speed > maxSpeed) {
				register s128 dir __asm__("vf4") = cam.target_vel.v;
				register s128 one __asm__("vf5") = work.one;
				register s128 num __asm__("vf2") = vecFromBits(floatBits(maxSpeed));
				register s128 square __asm__("vf3") = vecCopy(dir);

				register s128 sq __asm__("vf1") = vecSum3Self(vecSquareNew(square), one);
				qRsqrt(num, sq);
				register s128 bits __asm__("$2") = vecToGpr(sq);
				work.sum = sq;
				if ((s64)bits) {
					qWait();
					square = qScale3(vecCopy(dir));
					cam.target_vel.v = square;
				} else {
					square = vecZero3();
					cam.target_vel.v = square;
				}
			}
		}
		cam.target_last_pos.v = cam.pTarget->pos.v;
	} else {
		vecStoreZero(cam.target_vel.v);
	}
}

GAME_SECTION(mpFPSCam_NetTargetingAnnoyingSpecialCases) bool mpFPSCam_NetTargetingAnnoyingSpecialCases(Hero *pHero, MobyInstance *pMoby, Guber *pObj)
{
	if (pMoby->oClass == 0x109d && ((bool (**)(Guber *, s32))pObj->__vtable)[7](pObj, -1)) return true;
	if (MB_isCrate(pMoby)) return true;
	if (pMoby->oClass == 0x253a && pHero->gadgets[0].id != 13) return true;
	return false;
}

GAME_SECTION(mp_IsHelpPlayed) s32 mp_IsHelpPlayed(Hero *pHero, s32 mess)
{
	if (!pHero->isLocal) return 1;
	if ((u8)bootSettings.HelpTextOn <= 0) return 1;
	s32 &disconnect = gShowNetworkDisconnectError;
	if (disconnect) return 1;
	s32 index = mess / 32;
	s32 bit = mess % 32;
	s32 slot = ((s32 (**)(Hero *))pHero->__vtable)[19](pHero);
	return mpProfiles[mpProfileUsed[slot]].help_data[index] & (1 << bit);
}

GAME_SECTION(mp_MarkHelpPlayed) void mp_MarkHelpPlayed(Hero *pHero, s32 mess)
{
	if (!pHero->isLocal) return;
	s32 index = mess / 32;
	s32 bit = mess % 32;
	s32 slot = ((s32 (**)(Hero *))pHero->__vtable)[19](pHero);
	mpProfiles[mpProfileUsed[slot]].help_data[index] |= 1 << bit;
}

struct Help_QueueItem { // 0x18
	/* 0x00 */ int id : 16;
	/* 0x02 */ int flag : 14;
	/* 0x03 */ int priority : 2;
	/* 0x04 */ void *pMoby;
	/* 0x08 */ float min_volume;
	/* 0x0c */ float max_volume;
	/* 0x10 */ float min_range;
	/* 0x14 */ float max_range;
};
struct Help_QueueData {
	/* 0x00 */ short head;
	/* 0x02 */ short tail;
	/* 0x04 */ short count;
	/* 0x08 */ Help_QueueItem queue[16];
};
extern HelpDef Help __asm__("Help");
extern Help_QueueData HelpQueue __asm__("HelpQueue");

extern const s32 mpHelpMessageTags[] __asm__("D_3D3E48");
GAME_SECTION(mp_PlayHelp) void mp_PlayHelp(Hero *pHero, s32 mess)
{
	if ((!g_gameType && !g_gameRules) || (u8)bootSettings.HelpTextOn <= 0 ||
		!pHero->isLocal || worldUpdateTime < 10 || Help.state == 1 || HelpQueue.count > 0) return;
	Help.message_flg = mpHelpMessageTags[mess * 2 + 1];
	Help.message_id = mpHelpMessageTags[mess * 2];
	mp_MarkHelpPlayed(pHero, mess);
}

GAME_SECTION(mp_PlayControllerHelp) void mp_PlayControllerHelp(Hero *hero, s32 mess, s32 altMess)
{
	if (bootSettings.FirstPersonModeOn[hero->mpIndex]) mp_PlayHelp(hero, altMess);
	else mp_PlayHelp(hero, mess);
	mp_MarkHelpPlayed(hero, mess);
}

GAME_SECTION(InitGadgetBox) void InitGadgetBox(Hero *hero)
{
	GadgetBox *box;
	if (g_gameType == 1) {
		box = &g_HeroGadgetBox[hero->mpIndex];
		Init(box);
	} else {
		box = g_HeroGadgetBox;
		if (!box->initialized) {
			Init(box);
			MakeAvailable(box, 2, 0, 0, 0);
			MakeAvailable(box, 3, 0, 0, 0);
			MakeAvailable(box, 12, 0, 0, 0);
			if (!g_gameType && g_gameRules == 1) MakeAvailable(box, 7, 0, 0, 0);
			MakeAvailable(box, 14, 0, 0, 0);
			MakeAvailable(box, 1, 0, 0, 0);
			s32 &difficulty = TN_difficultyLevel;
			if (difficulty > 2) AddPoolMod(box, MOD_BSC_IMPACT, -1, 0);
			else AddPoolMod(box, MOD_BSC_AMMO, -1, 0);
		}
	}
	hero->pGadgetBox = box;
}

GAME_SECTION(IsOnHoverBike) bool IsOnHoverBike(Hero *hero)
{
	if (hero->pVehicle && hero->pVehicle->pInterface->iVehicleType == 6) return true;
	return false;
}

// Retail checks four words starting here, beyond the prototype's two slots.
// The last two saved bytes likewise overlap tempWeapons[0..1].
extern s32 g_LastGadgetEquipped[] __attribute__((section(".sdata")));
void CleanTemporaryWeapons(Hero *) __asm__("CleanTemporaryWeapons");
GAME_SECTION(CleanTemporaryWeapons) void CleanTemporaryWeapons(Hero *hero)
{
	s32 replacement = 2;
	long saved = 2;

	for (s32 i = 0; i < 4; ++i) {
		if (HeroSave.tempWeapons[i]) {
			if (g_LastGadgetEquipped[i] == HeroSave.tempWeapons[i]) g_LastGadgetEquipped[i] = replacement;
			if (hero->assGadgets[0] == HeroSave.tempWeapons[i]) hero->assGadgets[0] = replacement;
			u8 &lastEquipped = ((u8 *)&HeroSave)[0x27 + i];
			if (lastEquipped == HeroSave.tempWeapons[i]) lastEquipped = saved;
			if (hero->gadgets[0].id == HeroSave.tempWeapons[i]) {
				RequestGadgetEquip(hero, 2);
				hero->desiredGadgets[0] = 0;
			}
			HudAmmo_ClearGadgets(i);
			if (hero->desiredGadgets[0] == HeroSave.tempWeapons[i]) hero->desiredGadgets[0] = 0;
			if (hero->hudGadgets[0] == HeroSave.tempWeapons[i]) {
				hero->hudGadgets[0] = replacement;
				hero->desiredGadgets[0] = 0;
			}
			DeactivateBasicMods(hero->pGadgetBox, HeroSave.tempWeapons[i], true);
			SetGadgetLevel(hero->pGadgetBox, HeroSave.tempWeapons[i], -1);
		}
	}
}

GAME_SECTION(VoidTemporaryWeaponList) void VoidTemporaryWeaponList(Hero *)
{
	for (s32 i = 0; i < 4; ++i) HeroSave.tempWeapons[i] = 0;
}

GAME_SECTION(IsWeaponTemp) bool IsWeaponTemp(Hero *hero, s32 weapon)
{
	for (s32 i = 0; i < 4; ++i) {
		if (HeroSave.tempWeapons[i] && HeroSave.tempWeapons[i] == weapon) return true;
	}
	return false;
}

GAME_SECTION(FriendlyToTeam) bool FriendlyToTeam(Hero *hero, s32 team)
{
	s32 ownTeam = hero->mpTeam;
	bool result = false;
	if (ownTeam != 10) {
		register s16 equal __asm__("$2") = ownTeam == team;
		result = equal;
	}
	return result;
}

GAME_SECTION(GetTeam___dupe2) s32 GetTeam(Hero *hero) { return hero->mpTeam; }

GAME_SECTION(InitInstance___dupe3) void InitInstance(Hero *hero) {}

GAME_SECTION(GetMoby) MobyInstance *GetMoby(Hero *hero) { return hero->pMoby; }

GAME_SECTION(GetVehicleMoby) MobyInstance *GetVehicleMoby(Hero *hero) { return 0; }

GAME_SECTION(getSlot) s32 getSlot(Hero *hero) { return -1; }

GAME_SECTION(IsMyLookCamDisabled) bool IsMyLookCamDisabled(Hero *hero)
{
	return Cam4_IsLookCamDisabled(hero->camera->pCurrentUpdCam->gameCamIdx);
}

GAME_SECTION(AllowRemoteLedgeGrab) bool AllowRemoteLedgeGrab(Hero *hero) { return true; }

GAME_SECTION(AllowRemoteDeath) bool AllowRemoteDeath(Hero *hero, s32 state) { return true; }

// Retained post-return instructions. Keep these after the compiler-owned data sections.
JUNK_ASM(func_00512D00, "\taddiu $29, $29, 0x30\n\tnop\n");
JUNK_ASM(func_005133B0, "\taddiu $29, $29, 0xc0\n\tnop\n\taddiu $29, $29, 0x320\n\tnop\n\tsh $2, 0x25c0($4)\n\tnop\n");
JUNK_ASM(func_00513568, "\taddiu $29, $29, 0xc0\n\tnop\n");
JUNK_ASM(func_00513AA8, "\taddiu $29, $29, 0xf0\n\tnop\n\tnop\n\tnop\n");
JUNK_ASM(func_00514A50, "\taddiu $29, $29, 0x70\n\tnop\n");
JUNK_ASM(func_00514A88, "\taddiu $29, $29, 0xc0\n\tnop\n\taddiu $29, $29, 0x50\n\tnop\n\taddiu $29, $29, 0xd0\n\tnop\n");
JUNK_ASM(func_00515710, "\taddiu $29, $29, 0x90\n\tnop\n");
JUNK_ASM(func_00515738, "\tsltiu $2, $2, 0x2\n\tnop\n");
JUNK_ASM(func_00515788, "\tdaddu $2, $0, $0\n\tnop\n");
JUNK_ASM(func_005165E0, "\tdaddu $2, $9, $0\n\tnop\n\taddiu $29, $29, 0x20\n\tnop\n\taddiu $29, $29, 0x60\n\tnop\n");
JUNK_ASM(func_00516AA8, "\taddiu $29, $29, 0x10\n\tnop\n\taddiu $29, $29, 0xa0\n\tnop\n");
JUNK_ASM(func_00517AE8, "\taddiu $29, $29, 0x20\n\tnop\n");
JUNK_ASM(func_005185C8, "\taddiu $29, $29, 0xf0\n\tnop\n");
JUNK_ASM(func_00519950, "\taddiu $29, $29, 0x10\n\tnop\n");
JUNK_ASM(func_0051AE10, "\taddiu $2, $0, 0x2\n\tnop\n\taddiu $2, $0, 0x2\n\tnop\n\taddiu $2, $0, 0x2\n\tnop\n");
JUNK_ASM(func_0051AEF0, "\taddiu $29, $29, 0x10\n\tnop\n");
JUNK_ASM(func_0051B128, "\taddiu $29, $29, 0x40\n\tnop\n");
JUNK_ASM(func_0051BC68, "\taddiu $29, $29, 0x10\n\tnop\n");
JUNK_ASM(func_0051D5F8, "\taddiu $29, $29, 0x40\n\tnop\n");
JUNK_ASM(func_0051D660, "\taddiu $29, $29, 0x30\n\tnop\n");
JUNK_ASM(func_0051FB68, "\taddiu $29, $29, 0xd0\n\tnop\n\taddiu $29, $29, 0x90\n\tnop\n\taddiu $29, $29, 0x40\n\tnop\n");
JUNK_ASM(func_0051FDB8, "\taddiu $29, $29, 0x40\n\tnop\n");
JUNK_ASM(func_00521068, "\taddiu $29, $29, 0x80\n\tnop\n\taddiu $29, $29, 0x60\n\tnop\n");
JUNK_ASM(func_00522920, "\taddiu $29, $29, 0x20\n\tnop\n");
JUNK_ASM(func_00522E30, "\taddiu $29, $29, 0x20\n\tnop\n");
JUNK_ASM(func_00525118, "\taddiu $29, $29, 0x20\n\tnop\n");
JUNK_ASM(func_00525170, "\taddiu $29, $29, 0x180\n\tnop\n\taddiu $29, $29, 0x160\n\tnop\n\taddiu $29, $29, 0xb0\n\tnop\n\tsh $2, 0x34($5)\n\tnop\n");
JUNK_ASM(func_00525908, "\taddiu $29, $29, 0xd0\n\tnop\n");
JUNK_ASM(func_00525C38, "\taddiu $29, $29, 0x20\n\tnop\n\taddiu $29, $29, 0x20\n\tnop\n\tsw $2, 0x38($4)\n\tnop\n\taddiu $29, $29, 0x40\n\tnop\n");
JUNK_ASM(func_00525CA8, "\taddiu $29, $29, 0x10\n\tnop\n");
JUNK_ASM(func_00526468, "\taddiu $29, $29, 0x30\n\tnop\n");
JUNK_ASM(func_00527048, "\taddiu $29, $29, 0xa0\n\tnop\n");
JUNK_ASM(func_005273B8, "\tsw $0, 0x1780($4)\n\tnop\n\tlw $2, 0x22f0($2)\n\tnop\n\tlw $2, 0x2318($2)\n\tnop\n\tdaddu $2, $0, $0\n\tnop\n\taddiu $29, $29, 0x10\n\tnop\n\taddiu $29, $29, 0x10\n\tnop\n");
JUNK_ASM(func_005273F8, "\taddiu $29, $29, 0x10\n\tnop\n\taddiu $29, $29, 0x10\n\tnop\n\tswc1 $f12, 0x8c4($4)\n\tnop\n\tswc1 $f12, 0x974($4)\n\tnop\n\tswc1 $f12, 0xa24($4)\n\tnop\n\tswc1 $f12, 0xad4($4)\n\tnop\n");
JUNK_ASM(func_00527458, "\tsltu $2, $0, $2\n\tnop\n\taddiu $29, $29, 0x40\n\tnop\n\tdaddu $2, $4, $0\n\tnop\n\tdaddu $2, $5, $0\n\tnop\n");
