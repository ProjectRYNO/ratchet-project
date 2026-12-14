#include "common.h"
#include "game_section.h"
#include "game_vu0.h"
#include "Hero.h"
#include "HeroMath.h"
#include "../mathutil.h"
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
bool QueueGadgetEvent(GadgetBox *, u8, PAD *, bool, s32, u8, s16, u8, MobyInstance *, tNW_GadgetEventMessage *) __asm__("FUN_00548620");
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

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", ResetHero);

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
		register MobyInstance *m __asm__("$2") = hero->gadgets[1].pMoby;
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
	register s32 off __asm__("$2") = hero->timers.collOff;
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
	register u32 flags __asm__("$8") = hero->anim.flags;
	register s32 idx __asm__("$7") = (s32)frame;
	register float rounded __asm__("$f1");
	HERO_WORD_TO_FRAME(rounded, integral);
	float fraction = frame - rounded;
	float delta = hero->anim.mayaFrmDelt;
	register s32 wrapped __asm__("$4") = (idx + prev) % tableLen;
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
	register s128 arg __asm__("$5") = point.v;

	register s32 zero __asm__("$7") = 0;
	register vec4f *rot __asm__("$3") = &hero->rot;
	register s128 pivot __asm__("vf9");
	VU0_OP("qmtc2.ni %1, %0" : "=j"(pivot) : "r"(arg) : "memory");
	register s128 sc __asm__("vf15");
	register float rx __asm__("$f0") = hero->rot.x;
	register float out __asm__("$5") = ({ union { vec4f *v; float i; } u; u.v = rot; u.i; });
	register s32 rxBits __asm__("$4");
	FLOAT_BITS_REG(rxBits, rx);
	register s32 xBits __asm__("$10");
	FLOAT_BITS_ORDERED(xBits, xrot);
	VU0_ASM("qmtc2.ni %1, %0" : "=j"(sc) : "r"(rxBits));
	register s32 yBits __asm__("$12");
	FLOAT_BITS_ORDERED(yBits, yrot);
	register s128 rxPair __asm__("$4");
	VU0_ASM("vcallms %2\n\tqmfc2.i %0, %1" : "=r"(rxPair), "+j"(sc) : "i"(VU0_SIN_COS));
	register s32 zBits __asm__("$13");
	FLOAT_BITS_ORDERED(zBits, zrot);
	register s128 rxCos __asm__("$2");
	MMI_ASM("prot3w %0, %1" : "=r"(rxCos) : "r"(rxPair));
	register float sx __asm__("$f9") = vecLowFloatOrdered(rxPair);
	float cx = vecLowFloat(rxCos);
	work.trig[0] = sx;
	work.trig[1] = cx;
	register volatile s128 *matrix __asm__("$4") = work.matrix;
	register float ry __asm__("$f0") = rot->y;
	register s32 ryBits __asm__("$6");
	FLOAT_BITS_ORDERED(ryBits, ry);
	VU0_ASM("qmtc2.ni %1, %0" : "=j"(sc) : "r"(ryBits));
	register s128 ryPair __asm__("$6");
	VU0_ASM("vcallms %2\n\tqmfc2.i %0, %1" : "=r"(ryPair), "+j"(sc) : "i"(VU0_SIN_COS));
	register s128 ryCos __asm__("$2");
	MMI_ASM("prot3w %0, %1" : "=r"(ryCos) : "r"(ryPair));
	register float sy __asm__("$f0") = vecLowFloatOrdered(ryPair);
	register float cy __asm__("$f3") = vecLowFloat(ryCos);
	work.trig[0] = sy;
	work.trig[1] = cy;
	register float sxsy __asm__("$f5") = sx * sy;
	register float cxsy __asm__("$f6") = cx * sy;
	register float rz __asm__("$f1") = rot->z;
	sy = -sy;
	register s32 rzBits __asm__("$6");
	FLOAT_BITS_ORDERED(rzBits, rz);
	register float z2 __asm__("$f4") = cx * cy;
	register float z1 __asm__("$f1") = cy * sx;
	VU0_ASM("qmtc2.ni %1, %0" : "=j"(sc) : "r"(rzBits));
	register s32 z0Bits __asm__("$11");
	FLOAT_BITS_ORDERED(z0Bits, sy);
	register s128 rzPair __asm__("$6");
	VU0_ASM("vcallms %2\n\tqmfc2.i %0, %1" : "=r"(rzPair), "+j"(sc) : "i"(VU0_SIN_COS));
	register s128 a __asm__("$8");
	MMI_ASM("pextlw %0, %1, %2" : "=r"(a) : "r"(zero), "r"(z0Bits));
	register float sz __asm__("$f8") = vecLowFloatOrdered(rzPair);
	register s128 rzCos __asm__("$2");
	MMI_ASM("prot3w %0, %1" : "=r"(rzCos) : "r"(rzPair));
	register s32 z1Bits __asm__("$14");
	FLOAT_BITS_ORDERED(z1Bits, z1);
	register float cz __asm__("$f0") = vecLowFloat(rzCos);
	register float m11 __asm__("$f11") = sxsy * sz;
	register float m10 __asm__("$f10") = cx * sz;
	work.trig[1] = cz;
	register float m21 __asm__("$f1") = cxsy * sz;
	register s128 b __asm__("$7");
	MMI_ASM("pextlw %0, %1, %2" : "=r"(b) : "r"(zero), "r"(z1Bits));
	register float neg __asm__("$f2") = -cz;
	register s32 wideZero __asm__("$11") = 0;
	sxsy = cz * sxsy;
	VU0_ASM("qmtc2.ni %1, %0" : "=j"(sc) : "r"(xBits));
	cx = cx * cz;
	VU0_ASM("sqc2 vf0, %0" : "=m"(work.matrix[3]));
	cxsy = cxsy * cz;
	work.trig[0] = sz;
	cz = cy * cz;
	VU0_ASM("sqc2 vf0, %0" : "=m"(work.delta[3]));
	cy = cy * sz;
	register s128 last __asm__("vf3") = work.matrix[3];
	register s32 z2Bits __asm__("$14");
	FLOAT_BITS_ORDERED(z2Bits, z2);
	register s128 c __asm__("$6");
	MMI_ASM("pextlw %0, %1, %2" : "=r"(c) : "r"(wideZero), "r"(z2Bits));
	neg = neg * sx;
	sxsy = sxsy - m10;
	register s128 dLast __asm__("vf12") ; VU0_ASM("lqc2 %0, %1" : "=j"(dLast) : "m"(work.delta[3]));
	cx = cx + m11;
	sx = sx * sz;
	register s32 y0 __asm__("$11");
	FLOAT_BITS_ORDERED(y0, cy);
	register s32 x0 __asm__("$14");
	FLOAT_BITS_ORDERED(x0, cz);
	register s128 xy0 __asm__("$2");
	MMI_ASM("pextlw %0, %1, %2" : "=r"(xy0) : "r"(y0), "r"(x0));
	cxsy = cxsy + sx;
	register s128 r0 __asm__("$3");
	MMI_ASM("pcpyld %0, %1, %2" : "=r"(r0) : "r"(a), "r"(xy0));
	neg = neg + m21;
	register s128 v0 __asm__("vf8");
	VU0_ASM("qmtc2.ni %1, %0" : "=j"(v0) : "r"(r0));
	register s32 y1 __asm__("$8");
	FLOAT_BITS_ORDERED(y1, cx);
	register s32 x1 __asm__("$14");
	FLOAT_BITS_ORDERED(x1, sxsy);
	VU0_ASM("vmulax.xyzw ACC, %0, %1x" : : "j"(v0), "j"(pivot));
	register s128 xy1 __asm__("$3");
	MMI_ASM("pextlw %0, %1, %2" : "=r"(xy1) : "r"(y1), "r"(x1));
	work.matrix[0] = v0;
	register s128 r1 __asm__("$2");
	MMI_ASM("pcpyld %0, %1, %2" : "=r"(r1) : "r"(b), "r"(xy1));
	register s128 v1 __asm__("vf7");
	VU0_ASM("qmtc2.ni %1, %0" : "=j"(v1) : "r"(r1));
	register s32 y2 __asm__("$3");
	FLOAT_BITS_ORDERED(y2, neg);
	register s32 x2 __asm__("$7");
	FLOAT_BITS_ORDERED(x2, cxsy);
	VU0_ASM("vmadday.xyzw ACC, %0, %1y" : : "j"(v1), "j"(pivot));
	register s128 xy2 __asm__("$2");
	MMI_ASM("pextlw %0, %1, %2" : "=r"(xy2) : "r"(y2), "r"(x2));
	work.matrix[1] = v1;
	register s128 r2 __asm__("$8");
	MMI_ASM("pcpyld %0, %1, %2" : "=r"(r2) : "r"(c), "r"(xy2));
	register s128 v2 __asm__("vf6");
	VU0_ASM("qmtc2.ni %1, %0" : "=j"(v2) : "r"(r2));
	VU0_ASM("vmaddaz.xyzw ACC, %0, %1z" : : "j"(v2), "j"(pivot));
	work.matrix[2] = v2;
	register s128 before __asm__("vf11");
	VU0_ASM("vmaddw.xyzw %0, %1, %2w" : "=j"(before) : "j"(last), "j"(pivot));
	register s128 xPair __asm__("$10");
	VU0_ASM("vcallms %2\n\tqmfc2.i %0, %1" : "=r"(xPair), "+j"(sc) : "i"(VU0_SIN_COS));
	work.before = before;
	VU0_ASM("qmtc2.ni %1, %0" : "=j"(sc) : "r"(yBits));
	register float dx __asm__("$f6") = vecLowFloatOrdered(xPair);
	register s128 yPair __asm__("$12");
	VU0_ASM("vcallms %2\n\tqmfc2.i %0, %1" : "=r"(yPair), "+j"(sc) : "i"(VU0_SIN_COS));
	register s128 xCos __asm__("$6");
	MMI_ASM("prot3w %0, %1" : "=r"(xCos) : "r"(xPair));
	VU0_ASM("qmtc2.ni %1, %0" : "=j"(sc) : "r"(zBits));
	register s128 yCos __asm__("$3");
	MMI_ASM("prot3w %0, %1" : "=r"(yCos) : "r"(yPair));
	register s128 zPair __asm__("$13");
	VU0_ASM("vcallms %2\n\tqmfc2.i %0, %1" : "=r"(zPair), "+j"(sc) : "i"(VU0_SIN_COS));
	register float ey __asm__("$f8") = vecLowFloatOrdered(yCos);
	register s128 zCos __asm__("$2");
	MMI_ASM("prot3w %0, %1" : "=r"(zCos) : "r"(zPair));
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
	MMI_ASM("pextlw %0, %1, %2" : "=r"(dXY) : "r"(py), "r"(px));
	register float n __asm__("$f3") = -ez;
	register s128 dR __asm__("$10");
	MMI_ASM("pcpyld %0, %1, %2" : "=r"(dR) : "r"(dA), "r"(dXY));
	dxdy = dxdy - u;
	register s128 d0 __asm__("vf4");
	VU0_ASM("qmtc2.ni %1, %0" : "=j"(d0) : "r"(dR));
	register s32 by __asm__("$11");
	FLOAT_BITS_ORDERED(by, p);
	VU0_ASM("vmulax.xyzw ACC, %0, %1x" : : "j"(v0), "j"(d0));
	u = ey * dx;
	register s32 zero2 __asm__("$8") = 0;
	p = w * dz;
	VU0_ASM("vmadday.xyzw ACC, %0, %1y" : : "j"(v1), "j"(d0));
	n = n * dx;
	VU0_ASM("vmaddaz.xyzw ACC, %0, %1z" : : "j"(v2), "j"(d0));
	w = w * ez;
	register s128 row0 __asm__("vf13");
	VU0_ASM("vmaddw.xyzw %0, %1, %2w" : "=j"(row0) : "j"(last), "j"(d0));
	dx = dx * dz;
	work.trig[0] = xrot;
	register s32 bx __asm__("$14");
	FLOAT_BITS_ORDERED(bx, dxdy);
	ex = ex * ey;
	register s128 bxy __asm__("$3");
	MMI_ASM("pextlw %0, %1, %2" : "=r"(bxy) : "r"(by), "r"(bx));
	register s32 bz __asm__("$10");
	FLOAT_BITS_ORDERED(bz, u);
	register s128 bzw __asm__("$2");
	MMI_ASM("pextlw %0, %1, %2" : "=r"(bzw) : "r"(zero2), "r"(bz));
	n = n + p;
	w = w + dx;
	register s128 bRow __asm__("$11");
	MMI_ASM("pcpyld %0, %1, %2" : "=r"(bRow) : "r"(bzw), "r"(bxy));
	register s32 cZbits __asm__("$14");
	FLOAT_BITS_ORDERED(cZbits, ex);
	register s128 d1 __asm__("vf2");
	VU0_ASM("qmtc2.ni %1, %0" : "=j"(d1) : "r"(bRow));
	register s128 czw __asm__("$3");
	MMI_ASM("pextlw %0, %1, %2" : "=r"(czw) : "r"(zero2), "r"(cZbits));
	VU0_ASM("vmulax.xyzw ACC, %0, %1x" : : "j"(v0), "j"(d1));
	register s32 cYbits __asm__("$6");
	FLOAT_BITS_ORDERED(cYbits, n);
	VU0_ASM("vmadday.xyzw ACC, %0, %1y" : : "j"(v1), "j"(d1));
	register s32 cXbits __asm__("$7");
	FLOAT_BITS_ORDERED(cXbits, w);
	VU0_ASM("vmaddaz.xyzw ACC, %0, %1z" : : "j"(v2), "j"(d1));
	register s128 cxy __asm__("$2");
	MMI_ASM("pextlw %0, %1, %2" : "=r"(cxy) : "r"(cYbits), "r"(cXbits));
	register s128 row1 __asm__("vf10");
	VU0_ASM("vmaddw.xyzw %0, %1, %2w" : "=j"(row1) : "j"(last), "j"(d1));
	register s128 cRow __asm__("$8");
	MMI_ASM("pcpyld %0, %1, %2" : "=r"(cRow) : "r"(czw), "r"(cxy));
	work.trig[1] = yrot;
	register s128 d2 __asm__("vf1");
	VU0_ASM("qmtc2.ni %1, %0" : "=j"(d2) : "r"(cRow));
	work.trig[2] = zrot;
	VU0_ASM("vmulax.xyzw ACC, %0, %1x" : : "j"(v0), "j"(d2));
	work.delta[2] = d2;
	VU0_ASM("vmadday.xyzw ACC, %0, %1y" : : "j"(v1), "j"(d2));
	work.pair[0] = dz;
	VU0_ASM("vmaddaz.xyzw ACC, %0, %1z" : : "j"(v2), "j"(d2));
	work.pair[1] = ez;
	register s128 row2 __asm__("vf5");
	VU0_ASM("vmaddw.xyzw %0, %1, %2w" : "=j"(row2) : "j"(last), "j"(d2));
	work.delta[0] = d0;
	VU0_ASM("vmulax.xyzw ACC, %0, %1x" : : "j"(v0), "j"(dLast));
	work.delta[1] = d1;
	VU0_ASM("vmadday.xyzw ACC, %0, %1y" : : "j"(v1), "j"(dLast));
	work.matrix[0] = row0;
	VU0_ASM("vmaddaz.xyzw ACC, %0, %1z" : : "j"(v2), "j"(dLast));
	work.matrix[1] = row1;
	VU0_ASM("vmaddw.xyzw %0, %1, %2w" : "=j"(last) : "j"(last), "j"(dLast));
	work.matrix[2] = row2;
	VU0_ASM("vmulax.xyzw ACC, %0, %1x" : : "j"(row0), "j"(pivot));
	work.matrix[3] = last;
	VU0_ASM("vmadday.xyzw ACC, %0, %1y" : : "j"(row1), "j"(pivot));
	VU0_ASM("vmaddaz.xyzw ACC, %0, %1z" : : "j"(row2), "j"(pivot));
	VU0_ASM("vmaddw.xyzw %0, %1, %2w" : "=j"(last) : "j"(last), "j"(pivot));
	work.after = last;
	VU0_ASM("vsub.xyz %0, %0, %1" : "+j"(before) : "j"(last));
	register s128 pos __asm__("vf1") = hero->pos.v;
	VU0_ASM("vadd.xyz %0, %0, %1" : "+j"(pos) : "j"(before));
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
	VU0_OP("vaddx.z %0, vf0, %1x" : "+j"(pivot) : "j"(offset));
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
		VU0_ASM("lqc2 %0, %1" : "=j"(v) : "m"(hero->pos.v));
		s32 height = *(s32 *)&hero->ground.waterHeight;
		register s128 offset __asm__("vf2");
		VU0_ASM("qmtc2.ni %1, %0" : "=j"(offset) : "r"(tmp));
		float low = 0.4f;
		VU0_ASM("vadd.xyz %0, %0, %1" : "+j"(v) : "j"(offset));
		float high = 0.6f;
		pos.v = v;
		register s128 z __asm__("vf2");
		VU0_ASM("qmtc2.ni %1, %0" : "=j"(z) : "r"(height));
		VU0_OP("vaddx.z %0, vf0, %1x" : "+j"(v) : "j"(z));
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
		register s32 i __asm__("$17") = 0;
		register vec4 *pVel __asm__("$21") = &data.vel;
		register vec4 *pPos __asm__("$20") = &data.pos;
		register float *water __asm__("$19") = &hero->ground.waterHeight;
		do {
			float rot;
			if (!i) rot = FastAddRots(hero->rot.z, 0.785398f);
			else rot = FastSubRots(hero->rot.z, 0.785398f);

			register float forwardScale __asm__("$f2") = NtscPalSpeedPerSecAdjuster;
			register s32 angleBits __asm__("$3");
			FLOAT_BITS_ORDERED(angleBits, rot);
			register float wakeScale __asm__("$f1") = 0.6f;
			register s128 sinCosVu __asm__("vf15");
			VU0_ASM("qmtc2.ni %1, %0" : "=j"(sinCosVu) : "r"(angleBits));
			register float speed __asm__("$f4") = hero->heroSpeedAdjuster;
			register s128 wakePair __asm__("$3");
			VU0_ASM("vcallms %2\n\tqmfc2.i %0, %1" : "=r"(wakePair), "+j"(sinCosVu) : "i"(VU0_SIN_COS));
			wakeScale = forwardScale * wakeScale;
			register float forwardSpeed __asm__("$f0") = 1.5f;
			register s128 tmp __asm__("$2");
			MMI_ASM("prot3w %0, %1" : "=r"(tmp) : "r"(wakePair));
			register float sine __asm__("$f5") = vecLowFloatOrdered(wakePair);
			forwardScale = forwardScale * forwardSpeed;
			register float cosine __asm__("$f6") = vecLowFloatOrdered(tmp);
			wakeScale = wakeScale * speed;

			register float heading __asm__("$f3") = hero->rot.z;
			register s32 headingBits __asm__("$7");
			FLOAT_BITS_ORDERED(headingBits, heading);
			register s128 upper __asm__("$6");
			MMI_ASM("addiu $2, $0, 0\n\tpextlw %0, $0, $2" : "=r"(upper) : : "$2");
			forwardScale = forwardScale * speed;
			VU0_ASM("qmtc2.ni %1, %0" : "=j"(sinCosVu) : "r"(headingBits));
			register float y __asm__("$f0") = sine * wakeScale;
			register s128 headingPair __asm__("$7");
			VU0_ASM("vcallms %2\n\tqmfc2.i %0, %1" : "=r"(headingPair), "+j"(sinCosVu) : "i"(VU0_SIN_COS));
			wakeScale = cosine * wakeScale;
			MMI_ASM("prot3w %0, %1" : "=r"(tmp) : "r"(headingPair));
			register float headingCos __asm__("$f3") = vecLowFloatOrdered(tmp);

			register s128 scale __asm__("vf2") = data.distance.v;
			register s32 by __asm__("$9");
			FLOAT_BITS_ORDERED(by, y);
			register s32 bx __asm__("$8");
			FLOAT_BITS_ORDERED(bx, wakeScale);
			register float headingSin __asm__("$f1") = vecLowFloatOrdered(headingPair);
			register s128 lo __asm__("$3");
			MMI_ASM("pextlw %0, %1, %2" : "=r"(lo) : "r"(by), "r"(bx));
			y = headingSin * forwardScale;
			register s128 packet __asm__("$2");
			MMI_ASM("pcpyld %0, %1, %2" : "=r"(packet) : "r"(upper), "r"(lo));
			forwardScale = headingCos * forwardScale;

			register s128 v __asm__("vf3");
			VU0_ASM("qmtc2.ni %1, %0" : "=j"(v) : "r"(packet));
			register s128 offset __asm__("vf1");
			VU0_ASM("vmove.xyzw %0, %1" : "=j"(offset) : "j"(v));
			register float maxSize __asm__("$f13") = 0.5f;
			VU0_ASM("vmulx.xyz %0, %0, %1x" : "+j"(offset) : "j"(scale));

			register s32 fy __asm__("$7");
			FLOAT_BITS_ORDERED(fy, y);
			register s32 fx __asm__("$5");
			FLOAT_BITS_ORDERED(fx, forwardScale);
			register s128 p __asm__("vf2") = hero->pos.v;
			MMI_ASM("pextlw %0, %1, %2" : "=r"(packet) : "r"(fy), "r"(fx));
			VU0_ASM("vadd.xyz %0, %0, %1" : "+j"(p) : "j"(offset));
			MMI_ASM("pcpyld %0, %0, %1" : "+r"(upper) : "r"(packet));
			data.vel.v = v;
			VU0_ASM("qmtc2.ni %1, %0" : "=j"(offset) : "r"(upper));

			register s32 heightBits __asm__("$2") = *(s32 *)&hero->ground.waterHeight;
			VU0_ASM("vsub.xyz %0, %0, %1" : "+j"(v) : "j"(offset));
			data.pos.v = p;
			VU0_ASM("qmtc2.ni %1, %0" : "=j"(offset) : "r"(heightBits));
			((volatile float *)data.trig)[0] = sine;
			VU0_ASM("vaddx.z %0, vf0, %1x" : "+j"(p) : "j"(offset));
			((volatile float *)data.trig)[1] = cosine;
			register float minSize __asm__("$f12") = 0.4f;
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
		VU0_ASM("qmtc2.ni %1, %0" : "=j"(offsetVu) : "r"(offset));
		register float dz __asm__("$f1") = 0.1f;
		register s32 eight __asm__("$3") = 0x41000000;
		register s128 position __asm__("vf1");
		VU0_ASM("lqc2 %0, %1" : "=j"(position) : "m"(hero->pos.v));
		vec4 *pPos = &pos;
		z += dz;
		VU0_ASM("vadd.xyz %0, %0, %1" : "+j"(position) : "j"(offsetVu));
		VU0_ASM("qmtc2.ni %1, %0" : "=j"(offsetVu) : "r"(eight));
		register s128 actual __asm__("vf2") = hero->move.actual.v;
		VU0_ASM("vmulx.xyz %0, %0, %1x" : "+j"(actual) : "j"(offsetVu));
		register s32 heightBits __asm__("$3");
		FLOAT_BITS_ORDERED(heightBits, z);
		register s64 heightWord __asm__("$2") = heightBits;
		VU0_ASM("vadd.xyz %0, %0, %1" : "+j"(position) : "j"(actual));
		pos.v = position;
		register s128 height __asm__("vf2");
		VU0_ASM("qmtc2.ni %1, %0" : "=j"(height) : "r"(heightWord));
		VU0_ASM("vaddx.z %0, vf0, %1x" : "+j"(position) : "j"(height));
		pos.v = position;

		float angle = MB_randRot();
		float adjust = NtscPalSpeedPerSecAdjuster;
		float speed = hero->heroSpeedAdjuster;
		float magnitude = MB_randRange(adjust * 0.0f * speed, adjust * minVerticalSpeed * speed);
		register s32 angleBits __asm__("$5");
		FLOAT_BITS_ORDERED(angleBits, angle);
		float adjust2 = NtscPalSpeedPerSecAdjuster;
		register s128 sinCosVu __asm__("vf15");
		VU0_ASM("qmtc2.ni %1, %0" : "=j"(sinCosVu) : "r"(angleBits));
		float maxVerticalSpeed = 6.5f;
		register s128 pair __asm__("$5");
		VU0_ASM("vcallms %2\n\tqmfc2.i %0, %1" : "=r"(pair), "+j"(sinCosVu) : "i"(VU0_SIN_COS));
		float low = adjust2 * minVerticalSpeed;
		register s128 rot __asm__("$3");
		MMI_ASM("prot3w %0, %1" : "=r"(rot) : "r"(pair));

		// Reload both values after the random speed calculation.
		register s128 move __asm__("$2") = ((volatile Hero *)hero)->move.actual.v;
		register float speed2 __asm__("$f12") = ((volatile Hero *)hero)->heroSpeedAdjuster;
		register float cosine __asm__("$f20") = vecLowFloatOrdered(rot);
		register float momentum __asm__("$f4") = 0.75f;
		register float high __asm__("$f13") = adjust2 * maxVerticalSpeed;
		register float sine __asm__("$f2") = vecLowFloatOrdered(pair);
		// Extract the two horizontal components of the actual movement.
		register s128 rotatedMove __asm__("$4");
		register float dx __asm__("$f1");
		register float dy __asm__("$f3");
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
		register vec4 *pVel __asm__("$17") = &vel;
		register s32 ybits __asm__("$6");
		FLOAT_BITS_ORDERED(ybits, y);
		register s128 xy __asm__("$3");
		MMI_ASM("pextlw %0, %1, %2" : "=r"(xy) : "r"(ybits), "r"(xbits));
		float zbits = vz;
		register s128 xyz __asm__("$2");
		MMI_OP("pextlw %0, $0, %1" : "=r"(xyz) : "r"(zbits));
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

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", SpawnWaterBubbles);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", SpawnWaterSplash);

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
		register vec4 *point __asm__("$16") = &pos;
		point->v = hero->pos.v;
		float angle = FastAddRots(hero->rot.z, 1.57079637f);
		float speed = hero->heroSpeedAdjuster;
		float adjust = NtscPalSpeedPerSecAdjuster;
		register float radius __asm__("$f0") = MB_randRange2(adjust * 0.2f * speed, adjust * 0.7f * speed);
		register s32 raw __asm__("$3");
		FLOAT_BITS_ORDERED(raw, angle);
		float accel = NtscPalAccelPerSecAdjuster;
		register s128 sc __asm__("vf15");
		VU0_ASM("qmtc2.ni %1, %0" : "=j"(sc) : "r"(raw));
		register float gravity __asm__("$f1") = -8.0f;
		register s128 pair __asm__("$3");
		VU0_ASM("vcallms %2\n\tqmfc2.i %0, %1" : "=r"(pair), "+j"(sc) : "i"(VU0_SIN_COS));
		register float heroSpeed __asm__("$f3") = hero->heroSpeedAdjuster;
		register float sine __asm__("$f4") = vecLowFloat(pair);
		register s128 tmp __asm__("$2");
		MMI_ASM("prot3w %0, %1" : "=r"(tmp) : "r"(pair));
		accel = accel * gravity;
		register float cosine __asm__("$f5") = vecLowFloat(tmp);
		register float y __asm__("$f1") = sine * radius;
		register s128 upper __asm__("$3");
		MMI_ASM("addiu $5, $0, 0\n\taddiu $4, $0, 0\n\tpextlw %0, $5, $4" : "=r"(upper) :  : "$5", "$4");
		radius = cosine * radius;
		register s128 v __asm__("vf1");
		VU0_ASM("lqc2 %0, %1" : "=j"(v) : "m"(vel.v));
		accel = accel * heroSpeed;
		register float size __asm__("$f12") = -1.0f;
		register s32 by __asm__("$4");
		FLOAT_BITS_ORDERED(by, y);
		register s32 bx __asm__("$5");
		FLOAT_BITS_ORDERED(bx, radius);
		MMI_ASM("pextlw %0, %1, %2" : "=r"(tmp) : "r"(by), "r"(bx));
		register s128 bits __asm__("$0");
		register float zero __asm__("$f13");
		VEC_LOW_ORDERED(zero, bits);
		MMI_ASM("pcpyld %0, %0, %1" : "+r"(upper) : "r"(tmp));
		register vec4 *partVel __asm__("$5") = &vel;
		register s128 off __asm__("vf2");
		VU0_ASM("qmtc2.ni %1, %0" : "=j"(off) : "r"(upper));
		trig[0] = sine;
		register s32 w __asm__("$3");
		FLOAT_BITS_ORDERED(w, accel);
		VU0_ASM("vmove.xyz %0, %1" : "+j"(v) : "j"(off));
		register u64 packed __asm__("$2") = (u64)w << 32;
		vel.v = v;
		MMI_ASM("pcpyld %0, %1, $0" : "=r"(tmp) : "r"(packed));
		register vec4 *partPos __asm__("$4") = point;
		VU0_ASM("qmtc2.ni %1, %0" : "=j"(off) : "r"(tmp));
		register s32 color __asm__("$6") = 0;
		VU0_ASM("vmove.w %0, %1" : "+j"(v) : "j"(off));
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
		register vec4 *sparkPos __asm__("$22") = &pos2;
		register vec4 *sparkVel __asm__("$21") = &vel2;
		register s32 i __asm__("$19") = 56;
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
			register s128 diff __asm__("vf1") = near.v;
			register s128 len __asm__("vf3");
			VU0_OP("vmaxw.xyzw %0, vf0, vf0w" : "=j"(len));
			vec4 *ip = &CollOutput.ip;
			register s128 pos __asm__("vf2") = ip->v;
			VU0_OP("vsub.xyz %0, %0, %1" : "+j"(diff) : "j"(pos));
			VU0_OP("vmul.xyzw %0, %0, %0" : "+j"(diff));
			s128 accLength;
			VU0_OP("vadday.x ACC, %1, %1y" : "=j"(accLength) : "j"(diff));
			VU0_ASM("vmaddz.x %0, %0, %1z" : "+j"(len) : "j"(diff), "j"(accLength));
			VU0_ASM("vsqrt Q, %0x" : : "j"(len));
			work[0].v = len;
			VU0_ASM("vwaitq\n\tvaddq.x %0, vf0, Q" : "=j"(diff));
			register s32 bits __asm__("$3");
			VU0_ASM("qmfc2.ni %0, %1" : "=r"(bits) : "j"(diff));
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

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", UpdateLedge);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", CheckGrindAtPos);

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
	register float range __asm__("$f23") = rangeArg;
	register float maxAngDiffThresh __asm__("$f24") = angleLimit;
	register float maxElvDiffThresh __asm__("$f25") = elevationLimit;
	s128 work[2];
	outOfRange = 0;
	register s128 pos __asm__("$16") = hero->pos.v;
	if (hero->state == HERO_STATE_JUMP_ATTACK) {
		register s32 h __asm__("$2") = *(s32 *)&hero->ground.height;
		register s128 v __asm__("vf1");
		VU0_ASM("qmtc2.ni %1, %0" : "=j"(v) : "r"(pos));
		register s128 w __asm__("vf2");
		VU0_ASM("qmtc2.ni %1, %0" : "=j"(w) : "r"(h));
		VU0_ASM("vaddx.z %0, vf0, %1x" : "+j"(v) : "j"(w));
		pos = v;
	}

	// Compare the full three-dimensional distance against the range.
	register float dist __asm__("$f22");
	{
		register s128 target __asm__("vf3") = m->pos.v;
		register s128 one __asm__("vf2");
		VU0_ASM("vmaxw.xyzw %0, vf0, vf0w" : "=j"(one));
		register s128 v __asm__("vf1") = pos;
		VU0_OP("vsub.xyz %0, %0, %1" : "+j"(v) : "j"(target));
		VU0_ASM("vmul.xyzw %0, %0, %0" : "+j"(v));
		VU0_ASM("vadday.x ACC, %0, %0y" : : "j"(v));
		VU0_ASM("vmaddz.x %0, %0, %1z" : "+j"(one) : "j"(v));
		VU0_ASM("vsqrt Q, %0x" : : "j"(one));
		work[0] = one;
		VU0_ASM("vwaitq" : : "m"(work[0]));
		VU0_ASM("vaddq.x %0, vf0, Q" : "=j"(v));
		register s128 bits __asm__("$2");
		VU0_ASM("qmfc2.ni %0, %1" : "=r"(bits) : "j"(v));
		dist = vecLowFloatOrdered(bits);
		work[1] = v;
	}
	if (dist > range)
		outOfRange = 1;

	register float total __asm__("$f21");
	float angle;
	register float elev __asm__("$f1");
	{
		register s128 t __asm__("$2") = m->pos.v;
		register float x __asm__("$f0") = vecLowFloatOrdered(pos);
		register s128 r __asm__("$3");
		MMI_ASM("prot3w %0, %1" : "=r"(r) : "r"(t));
		register float ty __asm__("$f1") = vecLowFloatOrdered(r);
		register float tx __asm__("$f12") = vecLowFloatOrdered(t);
		MMI_ASM("prot3w %0, %1" : "=r"(r) : "r"(pos));
		register float y __asm__("$f13") = vecLowFloat(r);
		tx = tx - x;
		y = ty - y;
		register float yawDiff __asm__("$f0") = FastDiffRots(FastArcTan(tx, y), aimingAngZ);

		register s128 t2 __asm__("vf2") = m->pos.v;
		total = yawDiff;
		register s128 v __asm__("vf1") = pos;
		angle = total;
		VU0_OP("vsub.xyz %0, %0, %1" : "+j"(v) : "j"(t2));
		VU0_ASM("vmul.xyzw %0, %0, %0" : "+j"(v));
		VU0_ASM("vaddy.x %0, %0, %0y" : "+j"(v));
		VU0_ASM("vsqrt Q, %0x" : : "j"(v));
		work[0] = v;
		VU0_ASM("vwaitq" : : "m"(work[0]));
		register float dz __asm__("$f13") = ((vec4f *)&m->pos)->z;
		register s128 bits __asm__("$2");
		MMI_ASM("pextuw %0, $0, %1" : "=r"(bits) : "r"(pos));
		float hz = vecLowFloatOrdered(bits);
		dz = dz - hz;
		VU0_ASM("vaddq.x %0, vf0, Q" : "=j"(v));
		VU0_ASM("qmfc2.ni %0, %1" : "=r"(bits) : "j"(v));
		register float xy __asm__("$f12") = vecLowFloatOrdered(bits);
		work[1] = v;
		elev = FastDiffRots(FastArcTan(xy, dz), 0.0f);
	}

	// For camera aiming, combine the horizontal and vertical angle errors.
	if (hero->state == HERO_STATE_LOOK || hero->state == HERO_STATE_TARGETING || hero->lookAndThrowWrench) {
		register s128 t __asm__("$2") = m->pos.v;
		register s128 cam __asm__("$3") = hero->camPos.v;
		register s128 ry __asm__("$4");
		MMI_ASM("prot3w %0, %1" : "=r"(ry) : "r"(t));
		register float ty __asm__("$f1") = vecLowFloatOrdered(ry);
		register s128 cy __asm__("$5");
		MMI_ASM("prot3w %0, %1" : "=r"(cy) : "r"(cam));
		register float y __asm__("$f13") = vecLowFloatOrdered(cy);
		register float tx __asm__("$f0") = vecLowFloatOrdered(t);
		register float x __asm__("$f12") = vecLowFloatOrdered(cam);
		angle = FastDiffRots(FastArcTan(tx - x, ty - y), hero->camRot.z);

		register s128 tgt __asm__("vf2") = m->pos.v;
		register s128 v __asm__("vf1") = hero->camPos.v;
		VU0_OP("vsub.xyz %0, %0, %1" : "+j"(v) : "j"(tgt));
		VU0_ASM("vmul.xyzw %0, %0, %0" : "+j"(v));
		VU0_ASM("vaddy.x %0, %0, %0y" : "+j"(v));
		VU0_ASM("vsqrt Q, %0x" : : "j"(v));
		work[0] = v;
		VU0_ASM("vwaitq" : : "m"(work[0]));
		register float tz __asm__("$f0") = ((vec4f *)&m->pos)->z;
		register float dz __asm__("$f13") = ((vec4f *)&hero->camPos)->z;
		dz = tz - dz;
		VU0_ASM("vaddq.x %0, vf0, Q" : "=j"(v));
		register s128 bits __asm__("$2");
		VU0_ASM("qmfc2.ni %0, %1" : "=r"(bits) : "j"(v));
		register float xy __asm__("$f12") = vecLowFloatOrdered(bits);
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
		register float extra __asm__("$f0") = range * 0.8f;
		score += extra;
	}
	return score;
}

float ComputeTargetScoreSpherical(Hero *, MobyInstance *, vec4 &, float, float, float, s32 &, mtx4 &) __asm__("ComputeTargetScoreSpherical");

GAME_SECTION(ComputeTargetScoreSpherical) float ComputeTargetScoreSpherical(Hero *hero, MobyInstance *m, vec4 &aim, float rangeArg, float angleLimit, float elevationLimit, s32 &outOfRange, mtx4 &inv)
{
	register float range __asm__("$f25") = rangeArg;
	register float maxAngDiffThresh __asm__("$f23") = angleLimit;
	register float maxElvDiffThresh __asm__("$f24") = elevationLimit;
	s128 work[2];
	outOfRange = 0;
	register s128 pos __asm__("vf4") = hero->pos.v;
	if (hero->state == HERO_STATE_JUMP_ATTACK && hero->ground.height > 0.0f)
		pos = hero->ground.point.v;

	// Compare the full three-dimensional distance against the range.
	register float dist __asm__("$f22");
	{
		register s128 target __asm__("vf3") = m->pos.v;
		register s128 one __asm__("vf2");
		VU0_ASM("vmaxw.xyzw %0, vf0, vf0w" : "=j"(one));
		register s128 v __asm__("vf1");
		VU0_ASM("vmove.xyzw %0, %1" : "=j"(v) : "j"(pos));
		VU0_OP("vsub.xyz %0, %0, %1" : "+j"(v) : "j"(target));
		VU0_ASM("vmul.xyzw %0, %0, %0" : "+j"(v));
		VU0_ASM("vadday.x ACC, %0, %0y" : : "j"(v));
		VU0_ASM("vmaddz.x %0, %0, %1z" : "+j"(one) : "j"(v));
		VU0_ASM("vsqrt Q, %0x" : : "j"(one));
		work[0] = one;
		VU0_ASM("vwaitq" : : "m"(work[0]));
		VU0_ASM("vaddq.x %0, vf0, Q" : "=j"(v));
		register s128 bits __asm__("$2");
		VU0_ASM("qmfc2.ni %0, %1" : "=r"(bits) : "j"(v));
		dist = vecLowFloatOrdered(bits);
		work[1] = v;
	}
	if (dist > range)
		outOfRange = 1;

	register float total __asm__("$f21");
	float angle;
	register float elev __asm__("$f1");
	{
		// Transform the target offset and aim vector into the hero frame.
		register s128 vec __asm__("vf3") = m->pos.v;
		register mtx4 *mat __asm__("$2") = &hero->invMtx;
		VU0_ASM("vsub.xyz %0, %0, %1" : "+j"(vec) : "j"(pos));
		register s128 row __asm__("vf5") = hero->invMtx.m_v0.v;
		register s128 out __asm__("vf2");
		VU0_ASM("lqc2 %0, 0x10(%1)" : "=j"(out) : "r"(mat), "m"(mat->m_v1.v));
		VU0_ASM("vmulax.xyzw ACC, %0, %1x" : : "j"(row), "j"(vec));
		register s128 last __asm__("vf1");
		VU0_ASM("lqc2 %0, 0x20(%1)" : "=j"(last) : "r"(mat), "m"(mat->m_v2.v));
		VU0_ASM("vmadday.xyzw ACC, %0, %1y" : : "j"(out), "j"(vec));
		VU0_ASM("vmaddaz.xyzw ACC, %0, %1z" : : "j"(last), "j"(vec));
		VU0_ASM("lqc2 %0, 0x30(%1)" : "=j"(out) : "r"(mat), "m"(mat->m_v3.v));
		VU0_ASM("vmaddw.xyzw %0, %0, %1w" : "+j"(out) : "j"(vec));
		pos = aim.v;
		work[0] = out;
		VU0_ASM("vmulax.xyzw ACC, %0, %1x" : : "j"(row), "j"(pos));
		register s128 local __asm__("$17") = out;
		register s128 ry __asm__("$3");
		MMI_ASM("prot3w %0, %1" : "=r"(ry) : "r"(local));
		register float ty __asm__("$f13") = vecLowFloatOrdered(ry);
		register float tx __asm__("$f12") = vecLowFloatOrdered(local);
		VU0_ASM("lqc2 %0, 0x10(%1)" : "=j"(vec) : "r"(mat), "m"(mat->m_v1.v));
		VU0_ASM("lqc2 %0, 0x20(%1)" : "=j"(last) : "r"(mat), "m"(mat->m_v2.v));
		VU0_ASM("vmadday.xyzw ACC, %0, %1y" : : "j"(vec), "j"(pos));
		VU0_ASM("lqc2 %0, 0x30(%1)" : "=j"(out) : "r"(mat), "m"(mat->m_v3.v));
		VU0_ASM("vmaddaz.xyzw ACC, %0, %1z" : : "j"(last), "j"(pos));
		VU0_ASM("vmaddw.xyzw %0, %1, %2w" : "=j"(last) : "j"(out), "j"(pos));
		register s128 localAim __asm__("$16") = last;
		work[0] = localAim;
		float yaw = FastArcTan(tx, ty);

		register s128 ay __asm__("$2");
		float y;
		MMI_OP("prot3w %0, %2\n\tmtc1 %0, %1" : "=r"(ay), "=f"(y) : "r"(localAim));
		register float x __asm__("$f12") = vecLowFloat(localAim);
		register float diff __asm__("$f0") = FastDiffRots(yaw, FastArcTan(x, y));

		register s128 t __asm__("vf2");
		VU0_OP("qmtc2.ni %1, %0" : "=j"(t) : "r"(local));
		total = diff;
		register s128 v __asm__("vf1");
		VU0_OP("vmul.xyzw %0, %1, %1" : "=j"(v) : "j"(t));
		angle = total;
		VU0_ASM("vaddy.x %0, %0, %0y" : "+j"(v));
		VU0_ASM("vsqrt Q, %0x" : : "j"(v));
		work[0] = v;
		VU0_ASM("vwaitq" : : "m"(work[0]));
		VU0_ASM("vaddq.x %0, vf0, Q" : "=j"(v));
		register s128 zbits __asm__("$2");
		MMI_ASM("pextuw %0, $0, %1" : "=r"(zbits) : "r"(local));
		register float dz __asm__("$f13") = vecLowFloatOrdered(zbits);
		register s128 bits __asm__("$3");
		VU0_ASM("qmfc2.ni %0, %1" : "=r"(bits) : "j"(v));
		register float xy __asm__("$f12") = vecLowFloatOrdered(bits);
		work[1] = v;
		elev = FastArcTan(xy, dz);
	}

	// For camera aiming, combine the horizontal and vertical angle errors.
	if (hero->state == HERO_STATE_LOOK || hero->state == HERO_STATE_TARGETING || hero->lookAndThrowWrench) {
		register s128 origin __asm__("vf2") = hero->camPos.v;
		register s128 vec __asm__("vf4") = m->pos.v;
		VU0_ASM("vsub.xyz %0, %0, %1" : "+j"(vec) : "j"(origin));
		register s128 row __asm__("vf1") = inv.m_v0.v;
		VU0_ASM("vmulax.xyzw ACC, %0, %1x" : : "j"(row), "j"(vec));
		origin = inv.m_v1.v;
		register s128 third __asm__("vf3") = inv.m_v2.v;
		VU0_ASM("vmadday.xyzw ACC, %0, %1y" : : "j"(origin), "j"(vec));
		VU0_ASM("vmaddaz.xyzw ACC, %0, %1z" : : "j"(third), "j"(vec));
		row = inv.m_v3.v;
		VU0_ASM("vmaddw.xyzw %0, %0, %1w" : "+j"(row) : "j"(vec));
		register s128 cam __asm__("$16") = row;
		VU0_ASM("sqc2 %1, %0" : "=m"(work[0]) : "j"(row));
		register s128 ry __asm__("$2");
		MMI_ASM("prot3w %0, %1" : "=r"(ry) : "r"(cam));
		register float ty __asm__("$f13") = vecLowFloatOrdered(ry);
		register float tx __asm__("$f12") = vecLowFloatOrdered(cam);
		register float diff __asm__("$f0") = FastArcTan(tx, ty);

		register s128 t __asm__("vf3");
		VU0_OP("qmtc2.ni %1, %0" : "=j"(t) : "r"(cam));
		angle = diff;
		register s128 v __asm__("vf1");
		VU0_OP("vmul.xyzw %0, %1, %1" : "=j"(v) : "j"(t));
		VU0_ASM("vaddy.x %0, %0, %0y" : "+j"(v));
		VU0_ASM("vsqrt Q, %0x" : : "j"(v));
		work[0] = v;
		VU0_ASM("vwaitq" : : "m"(work[0]));
		VU0_ASM("vaddq.x %0, vf0, Q" : "=j"(v));
		register s128 zbits __asm__("$2");
		MMI_ASM("pextuw %0, $0, %1" : "=r"(zbits) : "r"(cam));
		register float dz __asm__("$f13") = vecLowFloatOrdered(zbits);
		register s128 bits __asm__("$3");
		VU0_ASM("qmfc2.ni %0, %1" : "=r"(bits) : "j"(v));
		register float xy __asm__("$f12") = vecLowFloatOrdered(bits);
		work[1] = v;
		elev = FastArcTan(xy, dz);
		total = angle + elev;
		angle = angle >? elev;
	}

	if (maxAngDiffThresh > 0.0f && angle > maxAngDiffThresh)
		outOfRange = 1;
	if (maxElvDiffThresh > 0.0f && elev > maxElvDiffThresh)
		outOfRange = 1;

	register float penalty __asm__("$f0") = total * dist;
	register float score __asm__("$f20") = dist + penalty;
	if (MB_isCrate(m)) {
		register float extra __asm__("$f0") = range * 0.8f;
		score += extra;
	}
	return score;
}

extern MobyInstance *MobyTargetableList[];
TargetVars *MB_getTargetVars(MobyInstance *) __asm__("MB_getTargetVars");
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
	register MobyInstance *best __asm__("$20") = 0;
	register float minScore __asm__("$f24") = 100000000.0f;

	// Transpose the camera rotation for spherical targeting.
	if (hero->gravityType) {
		register s128 a __asm__("$4") = hero->camUMtx.m_v0.v;
		register mtx3 *cam __asm__("$8") = &hero->camUMtx;
		register s128 d __asm__("$6");
		VU0_ASM("qmfc2.ni %0, vf0" : "=r"(d));
		w.inv.m_v0.v = a;
		register s128 b __asm__("$2");
		MMI_ASM("lq %0, 0x10(%1)" : "=r"(b) : "r"(cam), "m"(cam->m_v1.v));
		register s128 hi __asm__("$5");
		MMI_ASM("pextuw %0, %1, %2" : "=r"(hi) : "r"(b), "r"(a));
		w.inv.m_v1.v = b;
		MMI_ASM("pextlw %0, %1, %0" : "+r"(a) : "r"(b));
		register s128 c __asm__("$3");
		MMI_ASM("lq %0, 0x20(%1)" : "=r"(c) : "r"(cam), "m"(cam->m_v2.v));
		register s128 hi2 __asm__("$7");
		MMI_ASM("pextuw %0, %1, %2" : "=r"(hi2) : "r"(d), "r"(c));
		MMI_ASM("pextlw %0, %1, %2" : "=r"(b) : "r"(d), "r"(c));
		register s128 col1 __asm__("$8");
		register s128 col3 __asm__("$9");
		MMI_ASM("pcpyud %0, %1, %2" : "=r"(col1) : "r"(a), "r"(b));
		MMI_ASM("pcpyud %0, %1, %2" : "=r"(col3) : "r"(hi), "r"(hi2));
		w.inv.m_v2.v = c;
		MMI_ASM("pcpyld %0, %1, %0" : "+r"(a) : "r"(b));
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
		VU0_OP("vmaxw.xyzw %0, vf0, vf0w" : "=j"(init));
		w.ones.v = init;
		VU0_OP("vsub.xyz %0, vf0, vf0" : "=j"(init));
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
			register float score __asm__("$f20");
			if (hero->gravityType)
				score = ComputeTargetScoreSpherical(hero, m, aimingVec, range, maxAngDiffThresh, maxElvDiffThresh, w.outOfRange, w.inv);
			else
				score = ComputeTargetScore(hero, m, aimingAngZ, range, maxAngDiffThresh, maxElvDiffThresh, w.outOfRange);
			if (!w.outOfRange && score < minScore) {
				if (reqLineOfSight) {
					// Normalize the target up vector before testing the sight line.
					register vec4 *direction __asm__("$3") = &w.dir;
					w.near.v = hero->cg.v;
					register s128 delta __asm__("vf1") = m->rMtx.m_v2.v;
					register s128 sq __asm__("vf2");
					VU0_ASM("vmul.xyzw %0, %1, %1\n\tvadday.x ACC, %0, %0y" : "=j"(sq) : "j"(delta));
					w.dir.v = delta;
					delta = w.ones.v;
					VU0_ASM("vmaddz.x %0, %1, %0z" : "+j"(sq) : "j"(delta));
					register s32 bits __asm__("$2");
					VU0_ASM("qmfc2.ni %0, %1" : "=r"(bits) : "j"(sq));
					w.lengths[0] = sq;
					VU0_ASM("vrsqrt Q, vf0w, %0x" : : "j"(sq));
					if (bits) {
						VU0_ASM("vwaitq" : : : "memory");
						delta = direction->v;
						VU0_ASM("vmulq.xyz %0, %0, Q" : "+j"(delta));
						direction->v = delta;
					} else {
						register s128 fallback __asm__("$2") = w.zero.v;
						w.dir.v = fallback;
						w.lengths[1] = fallback;
					}
					sq = w.dir.v;
					w.far.v = sq;
					delta = m->pos.v;
					VU0_OP("vadd.xyz %0, %0, %1" : "+j"(sq) : "j"(delta));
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
MobyInstance *s_pJuggieSoundMoby __asm__("D_220BB0") GAME_GP_DATA = 0;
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
		VU0_OP("vmaxw.xyzw %0, vf0, vf0w" : "=j"(one));
		hero->tweaker[4].manip.scale.v = one;
		scale[0].v = one;
		hero->tweaker[5].manip.scale.v = one;
	}
}

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", FUN_00516c30);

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
s32 D_220BB8 GAME_GP_DATA = 0;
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
		register float damage __asm__("$f20") = 0.0f;
		def = GetModPostFXDefDirectly(7);
		TargetVars *target = MB_getTargetVars(hero->pMoby);
		if (target) {
			register float hp __asm__("$f1") = target->maxHitPoints;
			register float time __asm__("$f0") = def.sFXtimer;
			register float factor __asm__("$f2") = def.fDamage;
			damage = (hp * factor) / (time / 30.0f - 1.0f);
		}
		if (((s32)hero->pMoby + worldUpdateTime) % 20 == 0) {
			register s32 scaleBits __asm__("$2") = 0x41200000;
			MMI_OP("sq %1, %0" : "=m"(particles.radius.v) : "r"(scaleBits));
			MB_StartColorFlash(hero->pMoby, 1, 0x80308010, 0);
			CollDamageMobyDirect(hero->pMoby, hero->pAcidDamager, 0xa01, hero->pMoby->pos.v, 0, damage);
			hero->useAcidDamagerGadgetId = 1;
			register MobyInstance *m __asm__("$20") = hero->pMoby;
			particles.position.v = MB_GetRandomShadowSurfacePoint(m, -1);
			register vec4 *vel __asm__("$22") = &particles.velocity;
			register vec4 *pos __asm__("$21") = &particles.position;
			{
				vec4 *v = vel;
				for (register s32 i __asm__("$18") = 47; i >= 0; --i) {
					MB_randSphere(*v, 0.05f, 0.075f);
					register s128 offset __asm__("vf1");
					VU0_ASM("lqc2 %0, %1" : "=j"(offset) : "m"(particles.velocity.v));
					register s32 low __asm__("$4") = 10;
					register s128 scale __asm__("vf3");
					VU0_ASM("lqc2 %0, %1" : "=j"(scale) : "m"(particles.radius.v));
					register s32 high __asm__("$5") = 30;
					register s128 origin __asm__("vf2") = m->pos.v;
					VU0_ASM("vmulx.xyz %0, %0, %1x" : "+j"(offset) : "j"(scale));
					VU0_ASM("vadd.xyz %0, %0, %1" : "+j"(offset) : "j"(origin));
					particles.position.v = offset;
					register s32 frames __asm__("$16") = MB_randRangeInt(low, high);
					s32 rotation = MB_randRangeInt(-1, -3);
					register u8 *p __asm__("$16") = (u8 *)SpawnPart_097(*pos, *v, frames, 0x5a182, rotation, 0x70, 0, 105000.0f, 210000.0f, 0.0016666667f, 0);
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
					register s128 offset __asm__("vf1");
					VU0_ASM("lqc2 %0, %1" : "=j"(offset) : "m"(particles.velocity.v));
					register s32 low __asm__("$4") = 10;
					register s128 scale __asm__("vf3");
					VU0_ASM("lqc2 %0, %1" : "=j"(scale) : "m"(particles.radius.v));
					register s32 high __asm__("$5") = 30;
					register s128 origin __asm__("vf2") = m->pos.v;
					VU0_ASM("vmulx.xyz %0, %0, %1x" : "+j"(offset) : "j"(scale));
					VU0_ASM("vadd.xyz %0, %0, %1" : "+j"(offset) : "j"(origin));
					particles.position.v = offset;
					register s32 frames __asm__("$16") = MB_randRangeInt(low, high);
					s32 rotation = MB_randRangeInt(-1, -3);
					register u8 *p __asm__("$16") = (u8 *)SpawnPart_097(*pos, *v, frames, 0x5a182, rotation, 0x40, 0, 81900.0f, 58800.0f, 0.0016666667f, 0);
					if (p) {
						p[3] = MB_rand(2) ? 0x48 : 0x44;
						p[2] = *PartClassTexs[105];
					}
				}
			}
		}
	}
	register bool flatten __asm__("$16");
	if (hero->pMoby->collDamage != 255) {
		register s32 index __asm__("$2") = hero->pMoby->collDamage;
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
			register MobyInstance *next __asm__("$3") = m->pParent;
			if (next) {
				m = next->pParent;
				if (m) {
					register MobyInstance *next __asm__("$3") = m->pParent;
					if (next) {
						m = next->pParent;
						if (m) {
							register MobyInstance *next __asm__("$3") = m->pParent;
							if (next) {
								m = next->pParent;
								if (m) {
									register MobyInstance *next __asm__("$3") = m->pParent;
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

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", FUN_005185d0);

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
	MMI_ASM("lq %0, %1" : "=r"(v) : "m"(getHitMomentum.v));
	register s128 tmp __asm__("$4");
	register float z __asm__("$f2");
	MMI_OP("pextuw %0, $0, %2\n\tmtc1 %0, %1" : "=r"(tmp), "=f"(z) : "r"(v));
	register tNW_Info *info __asm__("$3") = &g_nwInfo;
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
			register s128 p __asm__("vf2") = who->pos.v;
			register s128 v __asm__("vf1") = m->pos.v;
			VU0_OP("vsub.xyz %0, %0, %1" : "+j"(v) : "j"(p));
			VU0_ASM("vmul.xyzw %0, %0, %0" : "+j"(v));
			VU0_ASM("vaddy.x %0, %0, %0y" : "+j"(v));
			VU0_ASM("vsqrt Q, %0x" : : "j"(v));
			work[0].v = v;
			VU0_ASM("vwaitq" : : "m"(work[0]));
			VU0_ASM("vaddq.x %0, vf0, Q" : "=j"(v));
			register s128 raw __asm__("$2");
			VU0_ASM("qmfc2.ni %0, %1" : "=r"(raw) : "j"(v));
			float dist = vecLowFloat(raw);
			work[1].v = v;
			if (dist <= 15.0f) {
				if (vars[0x2e4] != 10) msg.deathData |= 1;
				killNearEnemyBase = true;
				break;
			}
		}

		if (killNearEnemyBase) {
			register s32 frame __asm__("$3") = ((volatile tNW_Info &)g_nwInfo).NetFrameTime;
			register s32 elapsed __asm__("$2") = frame - hero->lastHackTime;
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
		register s128 v __asm__("$2") = hero->pos.v;
		register s128 z __asm__("$5");
		register s128 y __asm__("$5");
		register s128 z2 __asm__("$6");
		register s128 y2 __asm__("$2");
		MMI_OP("pextuw %0, $0, %1" : "=r"(z) : "r"(v));
		register float pz __asm__("$f4");
		VEC_LOW_ORDERED(pz, z);
		s128 g = hero->ground.gravity.v;
		MMI_OP("prot3w %0, %1" : "=r"(y) : "r"(v));
		register float py __asm__("$f1");
		VEC_LOW_ORDERED(py, y);
		register float px __asm__("$f0");
		VEC_LOW_ORDERED(px, v);
		MMI_OP("pextuw %0, $0, %1" : "=r"(z2) : "r"(g));
		register float gz __asm__("$f5");
		VEC_LOW_ORDERED(gz, z2);
		MMI_OP("prot3w %0, %1" : "=r"(y2) : "r"(g));
		register float gy __asm__("$f3");
		VEC_LOW_ORDERED(gy, y2);
		register float gx __asm__("$f2");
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
	register s32 snapToAxis __asm__("$3") = 1;
	register float y __asm__("$f0") = -hero->stickInput.y;
	register s32 xBits __asm__("$7") = *(s32 *)&hero->stickInput.x;
	register s32 yBits __asm__("$8");
	FLOAT_BITS_REG(yBits, y);
	register s128 xy __asm__("$2");
	MMI_OP("pextlw %0, %1, %2" : "=r"(xy) : "r"(yBits), "r"(xBits));
	register s128 stick __asm__("$16");
	MMI_OP("pcpyld %0, $0, %1" : "=r"(stick) : "r"(xy));
	register s128 v __asm__("vf1") = stick;

	// Ignore small input on the other axis near the four cardinal directions.
	if (mode == snapToAxis) {
		float absY = fastAbs(HERO_PAD_Y(stick));
		s32 onAxisY = 0;
		if (absY > 0.7f && fastAbs(vecLowFloatOrdered(stick)) < 0.12f) onAxisY = 1;
		if ((u8)onAxisY) {
			register s32 zero __asm__("$2") = fastZeroOrdered();
			register s128 f __asm__("vf2");
			VU0_ASM("qmtc2.ni %1, %0" : "=j"(f) : "r"(zero));
			VU0_ASM("vaddx.x %0, vf0, %1x" : "+j"(v) : "j"(f));
			stick = v;
		}
		float absX = fastAbs(vecLowFloatOrdered(stick));
		s32 onAxisX = 0;
		if (absX > 0.7f && fastAbs(HERO_PAD_Y(stick)) < 0.12f) onAxisX = 1;
		if ((u8)onAxisX) {
			register s32 zero __asm__("$2") = fastZeroOrdered();
			register s128 input __asm__("vf3") = stick;
			register s128 f __asm__("vf1");
			VU0_ASM("qmtc2.ni %1, %0" : "=j"(f) : "r"(zero));
			VU0_ASM("vaddx.y %0, vf0, %1x" : "+j"(input) : "j"(f));
			stick = input;
		}
	}

	// Limit the stick magnitude before transforming the direction.
	register s128 input __asm__("vf2") = stick;
	register s128 sq __asm__("vf1");
	VU0_ASM("vmul.xyzw %0, %1, %1" : "=j"(sq) : "j"(input));
	VU0_ASM("vaddy.x %0, %0, %0y" : "+j"(sq));
	VU0_ASM("vsqrt Q, %0x" : : "j"(sq));
	work[0].v = sq;
	VU0_ASM("vwaitq\n\tvaddq.x %0, vf0, Q" : "=j"(sq));
	float limit = 1.0f;
	register s128 raw __asm__("$2");
	VU0_ASM("qmfc2.ni %0, %1" : "=r"(raw) : "j"(sq));
	float length = vecLowFloat(raw);
	work[1].v = sq;
	if (length > limit) {
		register float inv __asm__("$3");
		FLOAT_BITS_ORDERED(inv, limit / length);
		register s32 bits __asm__("$2") = ({union { /* 0x00 */ float f; /* 0x00 */ s32 i; } u; u.f = inv; u.i;});
		VU0_ASM("qmtc2.ni %1, %0" : "=j"(sq) : "e"(bits));
		VU0_ASM("vmulx.xyz %0, %0, %1x" : "+j"(input) : "j"(sq));
		stick = input;
	}
	register float centre __asm__("$f1") = 0.0f;
	float stickX = vecLowFloatOrdered(stick);
	s32 atRest = 0;
	if (stickX == centre && HERO_PAD_Y(stick) == centre) atRest = 1;
	if ((u8)atRest) {
		*(s32 *)&hero->thrust.ideal = 0;
		if (hero->gravityType) hero->turn.ideal = RelativeZAngle(hero);
		else hero->turn.ideal = hero->rot.z;
		register MobyInstance *mob __asm__("$4") = hero->pMoby;
		register s32 zeroY __asm__("$6") = fastZeroOrdered();
		register s32 one __asm__("$5") = 0x3f800000;
		register s128 lo __asm__("$3");
		MMI_ASM("pextlw %0, %1, %2" : "=r"(lo) : "r"(zeroY), "r"(one));
		register s32 zeroW __asm__("$8") = fastZeroOrdered();
		register s32 zeroZ __asm__("$7") = fastZeroOrdered();
		register s128 hi __asm__("$2");
		MMI_ASM("pextlw %0, %1, %2" : "=r"(hi) : "r"(zeroW), "r"(zeroZ));
		register s128 unit __asm__("$5");
		MMI_ASM("pcpyld %0, %1, %2" : "=r"(unit) : "r"(hi), "r"(lo));
		register s128 a __asm__("vf1") = mob->rMtx.m_v0.v;
		register s128 src __asm__("vf2") = unit;
		register mtx3 *m __asm__("$4") = &mob->rMtx;
		VU0_ASM("vmulax.xyzw ACC, %0, %1x" : : "j"(a), "j"(src));
		register s128 b __asm__("vf3");
		VU0_ASM("lqc2 %0, 0x10(%1)" : "=j"(b) : "r"(m), "m"(m->m_v1.v));
		register s128 c __asm__("vf4");
		VU0_ASM("lqc2 %0, 0x20(%1)" : "=j"(c) : "r"(m), "m"(m->m_v2.v));
		VU0_ASM("vmadday.xyzw ACC, %0, %1y" : : "j"(b), "j"(src));
		VU0_ASM("vmaddaz.xyzw ACC, %0, %1z" : : "j"(c), "j"(src));
		VU0_ASM("vmaddw.xyzw %0, vf0, %1w" : "=j"(a) : "j"(src));
		hero->turn.idealVec.v = a;
		return;
	}
	register float py __asm__("$f21") = HERO_PAD_Y(stick);
	register float px __asm__("$f20") = vecLowFloatOrdered(stick);
	hero->turn.ideal = FastArcTan(-py, -px);
	if ((hero->lockOn.strafing || (hero->fps.active == 1 && PadRingBitsOn(0x28, 2, 0, hero->pPad) && HandGadgetID(hero) != 1 && HandGadgetID(hero) != 15)) && hero->state != 16) {
		float angle = FastArcTan(px, py);
		register s32 dir __asm__("$18") = 2;
		if (FastDiffRots(angle, 1.57079637f) < 1.04719758f) dir = 3;
		else if (FastDiffRots(angle, 0.0f) < 0.7853982f) dir = 1;
		else if (FastDiffRots(angle, 3.14159265f) < 0.7853982f) dir = 0;
		hero->lockOn.strafingDir = dir;
		if (dir == 3 && hero->stickStrength > 0.05f) hero->lockOn.strafingBack = 1;
		else hero->lockOn.strafingBack = 0;
	}

	// Transform the stick from camera space to the local ground plane.
	float rot = FastAddRots(hero->turn.ideal, hero->camRot.z);
	register float dx __asm__("$f1") = HERO_PAD_Y(stick);
	register float dy __asm__("$f2") = vecLowFloatOrdered(stick);
	dx = -dx;
	register s128 offset __asm__("vf4");
	VU0_ASM("qmtc2.ni %1, %0" : "=j"(offset) : "r"(stick));
	dy = -dy;
	register s32 z __asm__("$4") = fastZeroOrdered();
	register s128 axis __asm__("vf2");
	VU0_ASM("qmtc2.ni %1, %0" : "=j"(axis) : "r"(z));
	hero->turn.ideal = rot;
	register float bx __asm__("$7");
	FLOAT_BITS_ORDERED(bx, dx);
	register Hero *target __asm__("$4") = hero;
	register s32 xword __asm__("$2") = ({union {float f; s32 i;} u; u.f=bx; u.i;});
	register float flat __asm__("$f12"); register s128 zeroReg __asm__("$0"); flat=vecLowFloatOrdered(zeroReg);
	register s128 val __asm__("vf1");
	VU0_ASM("qmtc2.ni %1, %0" : "=j"(val) : "e"(xword));
	register float by __asm__("$2") = dy;
	VU0_ASM("vaddx.x %0, vf0, %1x" : "+j"(offset) : "j"(val));
	register s32 yword __asm__("$3") = ({union {float f; s32 i;} u; u.f=by; u.i;});
	VU0_ASM("qmtc2.ni %1, %0" : "=j"(val) : "e"(yword));
	register s32 w __asm__("$5") = fastZeroOrdered();
	register s64 zw __asm__("$2") = (s64)w << 32;
	register s128 packed __asm__("$2");
	MMI_ASM("pcpyld %0, %1, $0" : "=r"(packed) : "r"(zw));
	VU0_ASM("vaddx.y %0, vf0, %1x" : "+j"(offset) : "j"(val));
	register s128 high __asm__("vf3") = packed;
	VU0_ASM("vaddx.z %0, vf0, %1x" : "+j"(offset) : "j"(axis));
	VU0_ASM("vmove.w %0, %1" : "+j"(offset) : "j"(high));
	register mtx3 *cam __asm__("$3") = &hero->camUMtx;
	register s128 row __asm__("vf1");
	VU0_ASM("lqc2 %0, %1" : "=j"(row) : "m"(hero->camUMtx.m_v0.v));
	register vec4 *ideal __asm__("$5") = &hero->turn.idealVec;
	register s128 second __asm__("vf2");
	VU0_ASM("lqc2 %0, 0x10(%1)" : "=j"(second) : "r"(cam), "m"(cam->m_v1.v));
	VU0_ASM("vmulax.xyzw ACC, %0, %1x" : : "j"(row), "j"(offset));
	VU0_ASM("lqc2 %0, 0x20(%1)" : "=j"(row) : "r"(cam), "m"(cam->m_v2.v));
	VU0_ASM("vmadday.xyzw ACC, %0, %1y" : : "j"(second), "j"(offset));
	VU0_ASM("vmaddaz.xyzw ACC, %0, %1z" : : "j"(row), "j"(offset));
	register vec4 *srcVec __asm__("$6") = ideal;
	VU0_ASM("vmaddw.xyzw %0, vf0, %1w" : "=j"(row) : "j"(offset));
	hero->turn.idealVec.v = row;
	work[3].v = offset;
	ScaleRelativeZ(target, *ideal, *srcVec, flat);
	register s128 dirVec __asm__("vf1") = hero->turn.idealVec.v;
	register s128 sum __asm__("vf2");
	VU0_ASM("vmaxw.xyzw %0, vf0, vf0w" : "=j"(sum));
	register s128 prod __asm__("vf3");
	VU0_ASM("vmul.xyzw %0, %1, %1" : "=j"(prod) : "j"(dirVec));
	register vec4 *p __asm__("$3") = &work[2];
	VU0_ASM("vadday.x ACC, %0, %0y" : : "j"(prod));
	offset = work[3].v;
	VU0_ASM("vmaddz.x %0, %0, %1z" : "+j"(sum) : "j"(prod));
	work[2].v = dirVec;
	register s64 len __asm__("$2");
	VU0_ASM("qmfc2.ni %0, %1" : "=r"(len) : "j"(sum));
	work[0].v = sum;
	VU0_ASM("vrsqrt Q, vf0w, %0x" : : "j"(sum));
	if (len) {
		VU0_ASM("vwaitq" : : : "memory");
		register s128 unit __asm__("vf1") = p->v;
		VU0_ASM("vmulq.xyz %0, %0, Q" : "+j"(unit));
		p->v = unit;
	} else {
		register s128 zero __asm__("vf1");
		VU0_ASM("vsub.xyz %0, vf0, vf0" : "=j"(zero));
		VU0_ASM("sqc2 %1, %0" : "=m"(work[2].v) : "j"(zero));
		work[1].v = zero;
	}
	register s128 norm __asm__("$2") = work[2].v;
	VU0_ASM("vmul.xyzw %0, %1, %1" : "=j"(sq) : "j"(offset));
	VU0_ASM("vaddy.x %0, %0, %0y" : "+j"(sq));
	hero->turn.idealVec.v = norm;
	VU0_ASM("vsqrt Q, %0x" : : "j"(sq));
	work[0].v = sq;
	VU0_ASM("vwaitq\n\tvaddq.x %0, vf0, Q" : "=j"(sq));
	VU0_ASM("qmfc2.ni %0, %1" : "=r"(raw) : "j"(sq));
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

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", Turn3D_XYZ);

void Turn3D_XYZ(Hero *, float, float, float) __asm__("Turn3D_XYZ");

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
	register float zero __asm__("$f20");
	register s128 bits __asm__("$0");
	zero = vecLowFloat(bits);
	vec4 saved[1];
	s128 out = turn3DTransform(&hero->invMtx, &hero->turn.idealVec);
	register s128 raw __asm__("$2");
	VU0_OP("qmfc2.ni %0, %1" : "=r"(raw) : "j"(out));
	register s128 y __asm__("$3");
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
	register s128 result __asm__("$2");
	if (hero->gravityType) {
		vec4 saved[1];
		register float angle __asm__("$f0") = 0.0f;
		register s32 w __asm__("$4") = fastZeroOrdered();
		register s32 z __asm__("$2") = fastZeroOrdered();
		register s128 zw __asm__("$3");
		MMI_ASM("pextlw %0, %1, %2" : "=r"(zw) : "r"(w), "r"(z));
		register s32 radians __asm__("$5") = floatBits(angle);
		register s128 a __asm__("vf1") = hero->mtx.m_v0.v;
		register s128 vu __asm__("vf15");
		VU0_ASM("qmtc2.ni %1, %0" : "=j"(vu) : "r"(radians));
		mtx4 *m = &hero->mtx;
		register s128 trig __asm__("$5");
		VU0_ASM("vcallms %2\n\tqmfc2.i %0, %1" : "=r"(trig), "+j"(vu) : "i"(VU0_SIN_COS));
		register s128 co __asm__("$2");
		MMI_ASM("prot3w %0, %1" : "=r"(co) : "r"(trig));
		register float sine __asm__("$f2");
		VEC_LOW_ORDERED(sine, trig);
		register float cosine __asm__("$f3") = vecLowFloat(co);
		register float y __asm__("$f1") = sine * thrust;
		register float x __asm__("$f0") = cosine * thrust;
		((float *)saved)[0] = sine;
		((float *)saved)[1] = cosine;
		register s32 by __asm__("$7");
		FLOAT_BITS_REG(by, y);
		register s32 bx __asm__("$8") = floatBits(x);
		register s128 xy __asm__("$2");
		MMI_ASM("pextlw %0, %1, %2" : "=r"(xy) : "r"(by), "r"(bx));
		register s128 c __asm__("vf4") = m->m_v2.v;
		MMI_ASM("pcpyld %0, %0, %1" : "+r"(zw) : "r"(xy));
		register s128 polar __asm__("vf3");
		VU0_ASM("qmtc2.ni %1, %0" : "=j"(polar) : "r"(zw));
		register s128 dir __asm__("vf2");
		VU0_ASM("vmove.xyz %0, %1" : "=j"(dir) : "j"(polar));
		register s128 b __asm__("vf3") = m->m_v1.v;
		s128 acc;
		VU0_ASM("vmulax.xyzw ACC, %1, %2x" : "=j"(acc) : "j"(a), "j"(dir));
		VU0_ASM("vmadday.xyzw ACC, %1, %2y" : "+j"(acc) : "j"(b), "j"(dir));
		register s128 d __asm__("vf1") = m->m_v3.v;
		VU0_ASM("vmaddaz.xyzw ACC, %1, %2z" : "+j"(acc) : "j"(c), "j"(dir));
		VU0_ASM("vmaddw.xyzw %0, %0, %1w" : "+j"(d) : "j"(dir), "j"(acc));
		VU0_ASM("qmfc2.ni %0, %1" : "=r"(result) : "j"(d));
		saved[0].v = d;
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
	register s128 vec __asm__("vf4");
	register s128 factor __asm__("vf3");
	register s128 input __asm__("vf5") = idealVec.v;
	VU0_OP("vmaxw.xyzw %0, vf0, vf0w" : "=j"(sum));
	float force = hero->thrust.actual;
	s32 bits = floatBits(force);
	VU0_OP("vmove.xyzw %0, %1" : "=j"(vec) : "j"(input));
	VU0_ASM("qmtc2.ni %1, %0" : "=j"(factor) : "r"(bits));
	register s128 prod __asm__("vf2");
	VU0_OP("vmul.xyzw %0, %1, %1" : "=j"(prod) : "j"(vec));
	register s128 accLength __asm__("vf6");
	VU0_OP("vadday.x ACC, %1, %1y" : "=j"(accLength) : "j"(prod));
	VU0_ASM("vmaddz.x %0, %0, %1z" : "+j"(sum) : "j"(prod), "j"(accLength));
	VU0_ASM("vrsqrt Q, %1x, %0x" : : "j"(sum), "j"(factor));
	s64 result;
	VU0_ASM("qmfc2.ni %0, %1" : "=r"(result) : "j"(sum));
	work[0].v = sum;
	if (result) {
		VU0_ASM("vwaitq\n\tvmove.xyzw %0, %1\n\tvmulq.xyz %0, %0, Q" : "=j"(vec) : "j"(input));
		hero->move.behavior.v = vec;
	} else {
		VU0_ASM("vsub.xyz %0, vf0, vf0" : "=j"(vec));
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
	register s128 n __asm__("vf1") = hero->coll.normal.v;
	register s128 sq __asm__("vf2");
	VU0_OP("vmul.xyzw %0, %1, %1" : "=j"(sq) : "j"(n));
	VU0_ASM("vaddy.x %0, %0, %0y" : "+j"(sq));
	register s128 raw __asm__("$3");
	VU0_ASM("qmfc2.ni %0, %1" : "=r"(raw) : "j"(n));
	VU0_ASM("vsqrt Q, %0x" : : "j"(sq));
	register s128 z __asm__("$2");
	MMI_ASM("pextuw %0, $0, %1" : "=r"(z) : "r"(raw));
	register float nz __asm__("$f12");
	VEC_LOW_ORDERED(nz, z);
	tmp[0] = sq;
	VU0_ASM("vwaitq\n\tvaddq.x %0, vf0, Q" : "=j"(n));
	register s128 xy __asm__("$2");
	VU0_ASM("qmfc2.ni %0, %1" : "=r"(xy) : "j"(n));
	register float mag __asm__("$f13");
	VEC_LOW_ORDERED(mag, xy);
	tmp[1] = n;
	if (FastArcTan(nz, mag) >= 0.87266463f) {
		register s128 src __asm__("vf4") = hero->coll.normal.v;
		register s32 bits __asm__("$2") = fastZero();
		register s128 sum __asm__("vf1");
		VU0_ASM("qmtc2.ni %1, %0" : "=j"(sum) : "r"(bits));
		register vec4 *p __asm__("$3") = &normal;
		register s128 v __asm__("vf2");
		VU0_ASM("vmove.xyzw %0, %1" : "=j"(v) : "j"(src));
		VU0_ASM("vaddx.z %0, vf0, %1x" : "+j"(v) : "j"(sum));
		normal.v = src;
		register s128 prod __asm__("vf3");
		VU0_ASM("vmul.xyzw %0, %1, %1" : "=j"(prod) : "j"(v) : "memory");
		VU0_ASM("vmaxw.xyzw %0, vf0, vf0w" : "=j"(sum));
		VU0_ASM("vadday.x ACC, %0, %0y" : : "j"(prod));
		normal.v = v;
		VU0_ASM("vmaddz.x %0, %0, %1z" : "+j"(sum) : "j"(prod) : "memory");
		register s64 len __asm__("$2");
		VU0_ASM("qmfc2.ni %0, %1" : "=r"(len) : "j"(sum));
		tmp[0] = sum;
		VU0_ASM("vrsqrt Q, vf0w, %0x" : : "j"(sum));
		if (len) {
			VU0_ASM("vwaitq" : : : "memory");
			register s128 unit __asm__("vf1") = p->v;
			VU0_ASM("vmulq.xyz %0, %0, Q" : "+j"(unit));
			p->v = unit;
		} else {
			register s128 zero __asm__("vf1");
			VU0_ASM("vsub.xyz %0, vf0, vf0" : "=j"(zero));
			tmp[1] = zero;
			normal.v = zero;
		}

		// Remove motion into the wall before applying the downward acceleration.
		register s128 move __asm__("$5") = hero->move.behavior.v;
		register float mx __asm__("$f2");
		mx = vecLowFloat(move);
		register float neg __asm__("$f2") = -mx;
		register s128 plane __asm__("$4") = normal.v;
		register s128 py __asm__("$3");
		MMI_ASM("prot3w %0, %1" : "=r"(py) : "r"(plane));
		register float ny __asm__("$f0");
		VEC_LOW_ORDERED(ny, py);
		register float nx __asm__("$f3");
		VEC_LOW_ORDERED(nx, plane);
		register s128 my __asm__("$2");
		MMI_OP("prot3w %0, %1" : "=r"(my) : "r"(move));
		register float vy __asm__("$f1");
		VEC_LOW_ORDERED(vy, my);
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
			VU0_ASM("vadd.xyz %0, %0, %1" : "+j"(factor) : "j"(shift));
			((volatile vec4 &)normal).v = shift;
			hero->move.behavior.v = factor;
			float accel = (*(volatile float *)&NtscPalAccelPerSecAdjuster) * force * speed;
			register s32 rawDrop __asm__("$3") = floatBits(accel + accel);
			register s32 dropBits __asm__("$2") = rawDrop;
			VU0_ASM("qmtc2.ni %1, %0" : "=j"(shift) : "r"(dropBits));
			VU0_ASM("vsubx.z %0, %0, %1x" : "+j"(factor) : "j"(shift));
			hero->move.behavior.v = factor;
		}
	}
}

extern s32 worldUpdateTime;
extern u8 D_220BA8;
s32 CollHotspot() __asm__("CollHotspot");
float Slope(Hero *, vec4 &) __asm__("Slope");
void KneeBumpMotion(Hero *, s32) __asm__("KneeBumpMotion");
GAME_SECTION(KneeBumpMotion) void KneeBumpMotion(Hero *hero, s32 force)
{
	vec4 work[9];
	float speed = RelativeXYComponent(hero, hero->move.behavior);
	if (speed < NtscPalSpeedPerSecAdjuster * 0.1f * hero->heroSpeedAdjuster) return;
	if (!hero->isLocal && D_220BA8 && (hero->mpIndex & 7) != (worldUpdateTime & 7) && hero->bSphereVis < 0 && !hero->attack.pGunPointMoby) return;
	register float height __asm__("$f1") = 0.37f;
	register float dist __asm__("$f20") = 0.5f;
	if ((u32)(hero->stateType - 17) < 2) {
		height = 0.0f;
		dist = 0.7f;
	}

	register s32 y __asm__("$5") = fastZeroOrdered();
	register s32 x __asm__("$3") = fastZeroOrdered();
	register s128 xy __asm__("$4");
	MMI_ASM("pextlw %0, %1, %2" : "=r"(xy) : "r"(y), "r"(x));
	register float ratio __asm__("$f0") = 0.3f;
	register s32 w __asm__("$3") = 0;
	register s32 z __asm__("$5");
	FLOAT_BITS_ORDERED(z,height);
	register s128 zw __asm__("$2");
	MMI_ASM("pextlw %0, %1, %2" : "=r"(zw) : "r"(w), "r"(z));
	ratio = height * ratio;
	register s128 upper __asm__("$7");
	MMI_ASM("pcpyld %0, %1, %2" : "=r"(upper) : "r"(zw), "r"(xy));
	register mtx4 *m __asm__("$3") = &hero->mtx;
	register s128 high __asm__("vf2");
	VU0_ASM("qmtc2.ni %1, %0" : "=j"(high) : "r"(upper));
	register s32 w2 __asm__("$8") = 0;
	work[6].v = high;
	register s32 lowBits __asm__("$7");
	FLOAT_BITS_ORDERED(lowBits,ratio);
	MMI_ASM("pextlw %0, %1, %2" : "=r"(zw) : "r"(w2), "r"(lowBits));
	register s128 axis __asm__("vf6") = hero->mtx.m_v0.v;
	register s128 lower __asm__("$8");
	MMI_ASM("pcpyld %0, %1, %2" : "=r"(lower) : "r"(zw), "r"(xy));
	register s128 a __asm__("vf1");
	VU0_ASM("lqc2 %0, 0x10(%1)" : "=j"(a) : "r"(m), "m"(m->m_v1.v));
	VU0_ASM("vmulax.xyzw ACC, %0, %1x" : : "j"(axis), "j"(high));
	register s128 b __asm__("vf3");
	VU0_ASM("lqc2 %0, 0x20(%1)" : "=j"(b) : "r"(m), "m"(m->m_v2.v));
	VU0_ASM("vmadday.xyzw ACC, %0, %1y" : : "j"(a), "j"(high));
	VU0_ASM("lqc2 %0, 0x30(%1)" : "=j"(a) : "r"(m), "m"(m->m_v3.v));
	VU0_ASM("vmaddaz.xyzw ACC, %0, %1z" : : "j"(b), "j"(high));
	VU0_ASM("vmaddw.xyzw %0, %0, %1w" : "+j"(a) : "j"(high));
	register s128 low __asm__("vf3") = lower;
	work[0].v = a;
	VU0_ASM("vmulax.xyzw ACC, %0, %1x" : : "j"(axis), "j"(low));
	work[6].v = a;
	register s128 pos __asm__("vf5") = hero->pos.v;
	VU0_ASM("vadd.xyz %0, %0, %1" : "+j"(a) : "j"(pos));
	VU0_ASM("sqc2 %1, %0" : "=m"(work[4].v) : "j"(low));
	work[6].v = a;
	VU0_ASM("lqc2 %0, 0x10(%1)" : "=j"(high) : "r"(m), "m"(m->m_v1.v));
	register s128 c __asm__("vf4");
	VU0_ASM("lqc2 %0, 0x20(%1)" : "=j"(c) : "r"(m), "m"(m->m_v2.v));
	VU0_ASM("vmadday.xyzw ACC, %0, %1y" : : "j"(high), "j"(low));
	VU0_ASM("lqc2 %0, 0x30(%1)" : "=j"(a) : "r"(m), "m"(m->m_v3.v));
	VU0_ASM("vmaddaz.xyzw ACC, %0, %1z" : : "j"(c), "j"(low));
	VU0_ASM("vmaddw.xyzw %0, %0, %1w" : "+j"(a) : "j"(low));
	work[4].v = a;
	work[0].v = a;
	VU0_ASM("vadd.xyz %0, %0, %1" : "+j"(a) : "j"(pos));
	work[4].v = a;
	register vec4 *end __asm__("$18");
	if (!force) {
		a = hero->move.behavior.v;
		VU0_ASM("vmul.xyzw %0, %0, %0" : "+j"(a));
		VU0_ASM("vaddy.x %0, %0, %0y" : "+j"(a));
		VU0_ASM("vsqrt Q, %0x" : : "j"(a));
		work[1].v = a;
		VU0_ASM("vwaitq\n\tvaddq.x %0, vf0, Q" : "=j"(a));
		float cutoff = 0.01f;
		register s128 len __asm__("$2");
		VU0_ASM("qmfc2.ni %0, %1" : "=r"(len) : "j"(a));
		float mag = vecLowFloat(len);
		work[2].v = a;
		if (!(mag < cutoff)) goto moving;
	}
	{
		register s128 src __asm__("vf5");
		VU0_ASM("vmove.xyzw %0, %1" : "=j"(src) : "j"(axis));
		register s128 ones __asm__("vf1");
		VU0_ASM("vmaxw.xyzw %0, vf0, vf0w" : "=j"(ones));
		register s32 amount __asm__("$2");
		FLOAT_BITS_ORDERED(amount,dist);
		work[8].v = ones;
		register s128 mag __asm__("vf3");
		register s128 direction __asm__("vf4");
		VU0_ASM("vmove.xyzw %0, %1" : "=j"(direction) : "j"(src));
		VU0_ASM("qmtc2.ni %1, %0" : "=j"(mag) : "r"(amount));
		register s128 squared __asm__("vf2");
		VU0_ASM("vmul.xyzw %0, %1, %1" : "=j"(squared) : "j"(direction));
		VU0_ASM("vadday.x ACC, %0, %0y" : : "j"(squared));
		VU0_ASM("vmaddz.x %0, %0, %1z" : "+j"(ones) : "j"(squared));
		VU0_ASM("vrsqrt Q, %0x, %1x" : : "j"(mag), "j"(ones));
		register s64 length __asm__("$2");
		VU0_ASM("qmfc2.ni %0, %1" : "=r"(length) : "j"(ones));
		work[0].v = ones;
		if (length) {
			VU0_ASM("vwaitq\n\tvmove.xyzw %0, %1\n\tvmulq.xyz %0, %0, Q" : "=j"(direction) : "j"(src));
			src = hero->mtx.m_v0.v;
		} else {
			VU0_ASM("vsub.xyz %0, vf0, vf0" : "=j"(direction));
			src = hero->mtx.m_v0.v;
		}
		register float farther __asm__("$f0") = 1.4f;
		register s128 unit __asm__("vf2") = work[8].v;
		register s128 dir __asm__("vf3");
		VU0_ASM("vmove.xyzw %0, %1" : "=j"(dir) : "j"(src));
		farther = dist * farther;
		VU0_ASM("vmul.xyzw %0, %1, %1" : "=j"(a) : "j"(dir));
		register s32 factor __asm__("$2");
		FLOAT_BITS_ORDERED(factor,farther);
		VU0_ASM("vadday.x ACC, %0, %0y" : : "j"(a));
		work[3].v = direction;
		VU0_ASM("vmaddz.x %0, %1, %0z" : "+j"(a) : "j"(unit));
		VU0_ASM("qmtc2.ni %1, %0" : "=j"(unit) : "r"(factor));
		work[0].v = a;
		VU0_ASM("vrsqrt Q, %0x, %1x" : : "j"(unit), "j"(a));
		VU0_ASM("qmfc2.ni %0, %1" : "=r"(length) : "j"(a));
		if (length) {
			VU0_ASM("vwaitq\n\tvmove.xyzw %0, %1\n\tvmulq.xyz %0, %0, Q" : "=j"(dir) : "j"(src));
			work[5].v = dir;
		} else {
			VU0_ASM("vsub.xyz %0, vf0, vf0" : "=j"(dir));
			work[5].v = dir;
		}
		end = &work[3];
		goto probe;
	}
moving:
	{
		register vec4 *dest __asm__("$2") = &work[3];
		register float addr __asm__("$18")=({union { /* 0x00 */ vec4 *p; /* 0x00 */ float i; } u; u.p=dest;u.i;});
		ScaleRelativeZ(hero, *dest, hero->move.behavior, 0.0f);
		end = ({union { /* 0x00 */ vec4 *p; /* 0x00 */ float i; } u; u.i=addr;u.p;});
		register s128 src __asm__("vf5") = work[3].v;
		register s128 ones __asm__("vf1");
		VU0_ASM("vmaxw.xyzw %0, vf0, vf0w" : "=j"(ones));
		register s32 amount __asm__("$2");
		FLOAT_BITS_ORDERED(amount,dist);
		work[8].v = ones;
		register s128 mag __asm__("vf3");
		register s128 direction __asm__("vf4");
		VU0_ASM("qmtc2.ni %1, %0" : "=j"(mag) : "r"(amount));
		VU0_ASM("vmove.xyzw %0, %1" : "=j"(direction) : "j"(src));
		register s128 squared __asm__("vf2");
		VU0_ASM("vmul.xyzw %0, %1, %1" : "=j"(squared) : "j"(direction));
		VU0_ASM("vadday.x ACC, %0, %0y" : : "j"(squared));
		VU0_ASM("vmaddz.x %0, %0, %1z" : "+j"(ones) : "j"(squared));
		VU0_ASM("vrsqrt Q, %0x, %1x" : : "j"(mag), "j"(ones));
		register s64 length __asm__("$2");
		VU0_ASM("qmfc2.ni %0, %1" : "=r"(length) : "j"(ones));
		work[0].v = ones;
		if (length) {
			VU0_ASM("vwaitq\n\tvmove.xyzw %0, %1\n\tvmulq.xyz %0, %0, Q" : "=j"(direction) : "j"(src));
		} else {
			VU0_ASM("vsub.xyz %0, vf0, vf0" : "=j"(direction));
		}
		register float longScale __asm__("$2") = 1.4f;
		VU0_ASM("sqc2 %1, %0" : "=m"(work[3].v) : "j"(direction));
		VU0_ASM("qmtc2.ni %1, %0" : "=j"(mag) : "r"(longScale));
		VU0_ASM("vmulx.xyz %0, %0, %1x" : "+j"(direction) : "j"(mag));
		work[5].v = direction;
	}
probe:
	register s128 nearEnd __asm__("vf2") = work[3].v;
	register s32 hotspot __asm__("$16") = -1;
	register s128 farEnd __asm__("vf3");
	VU0_ASM("lqc2 %0, %1" : "=j"(farEnd) : "m"(work[5].v));
	register vec4 *from __asm__("$4")=&work[4];
	register s128 top __asm__("vf4");
	VU0_ASM("lqc2 %0, %1" : "=j"(top) : "m"(work[6].v));
	register vec4 *to __asm__("$5")=&work[5];
	register s128 bottom __asm__("vf1") = work[4].v;
	VU0_ASM("vadd.xyz %0, %0, %1" : "+j"(nearEnd) : "j"(top));
	register MobyInstance *mob __asm__("$7") = hero->pMoby;
	VU0_ASM("vadd.xyz %0, %0, %1" : "+j"(farEnd) : "j"(bottom));
	work[3].v = nearEnd;
	work[5].v = farEnd;
	if (CollLine_Fix(from,to, 2, mob, 0) && CollOutput.poly > 0) hotspot = CollHotspot();
	register float slope __asm__("$f20") = 0.0f;
	if (CollLine_Fix(&work[6], end, 2, hero->pMoby, 0) && CollOutput.poly > 0) slope = Slope(hero,CollOutput.normal);
	if (slope >= 0.87266463f || hotspot == 8 || hotspot == 12) {
		register COLLOUTPUT *coll __asm__("$16") = &CollOutput;
		hero->coll.pBumpMoby = coll->pMoby;
		register vec4 *normal __asm__("$18") = &coll->normal;
		ScaleRelativeZ(hero,*normal,*normal,0.0f);
		register s128 v __asm__("vf1") = coll->normal.v;
		register vec4 *p __asm__("$3") = &work[7];
		register s128 sq __asm__("vf2");
		VU0_ASM("vmul.xyzw %0, %1, %1" : "=j"(sq) : "j"(v));
		VU0_ASM("vadday.x ACC, %0, %0y" : : "j"(sq));
		work[7].v = v;
		v = work[8].v;
		VU0_ASM("vmaddz.x %0, %1, %0z" : "+j"(sq) : "j"(v));
		register s64 len __asm__("$2");
		VU0_ASM("qmfc2.ni %0, %1" : "=r"(len) : "j"(sq));
		work[0].v = sq;
		VU0_ASM("vrsqrt Q, vf0w, %0x" : : "j"(sq));
		if (len) {
			VU0_ASM("vwaitq" : : : "memory");
			register s128 unit __asm__("vf1") = p->v;
			VU0_ASM("vmulq.xyz %0, %0, Q" : "+j"(unit));
			p->v = unit;
		} else {
			register s128 zero __asm__("vf1");
			VU0_ASM("vsub.xyz %0, vf0, vf0" : "=j"(zero));
			VU0_ASM("sqc2 %1, %0" : "=m"(work[7].v) : "j"(zero));
			work[1].v = zero;
		}
		register s128 norm __asm__("$3") = work[7].v;
		vec4 *push = &CollOutput.normal;
		register float zero __asm__("$f0") = 0.0f;
		normal->v = norm;
		register s128 n __asm__("vf2") = push->v;
		register s128 movement __asm__("vf1") = hero->move.behavior.v;
		VU0_ASM("vmul.xyzw %0, %1, %0" : "+j"(movement) : "j"(n));
		register s128 ones __asm__("vf3") = work[8].v;
		VU0_ASM("vadday.x ACC, %0, %0y" : : "j"(movement));
		VU0_ASM("vmaddz.x %0, %1, %0z" : "+j"(movement) : "j"(ones));
		register s128 dot __asm__("$2");
		VU0_ASM("qmfc2.ni %0, %1" : "=r"(dot) : "j"(movement));
		float speed = vecLowFloatOrdered(dot);
		work[0].v = movement;
		if (speed < zero) {
			register float neg __asm__("$3");
			FLOAT_BITS_ORDERED(neg,-speed);
			register s32 bits __asm__("$2") = ({union { /* 0x00 */ float f; /* 0x00 */ s32 i; } u;u.f=neg;u.i;});
			VU0_ASM("qmtc2.ni %1, %0" : "=j"(movement) : "e"(bits));
			VU0_ASM("vmulx.xyz %0, %0, %1x" : "+j"(n) : "j"(movement));
			push->v = n;
			movement = hero->move.behavior.v;
			VU0_ASM("vadd.xyz %0, %0, %1" : "+j"(movement) : "j"(n));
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
		register s128 one __asm__("vf6");
		register s128 ofs __asm__("vf2");
		{
			register s128 vec __asm__("vf4");
			if (*(volatile s32 *)&SphericalWorld) {
				register s128 input __asm__("vf5") = hero->ground.gravity.v;
				register s128 factor __asm__("vf3");
				register s128 prod __asm__("vf2");
				register s128 sum __asm__("vf1");
				VU0_ASM("vmaxw.xyzw %0, vf0, vf0w" : "=j"(sum));
				VU0_OP("vmove.xyzw %0, %1" : "=j"(one) : "j"(sum));
				register s32 bits __asm__("$2");
				FLOAT_BITS_ORDERED(bits, -botHeight);
				VU0_OP("vmove.xyzw %0, %1" : "=j"(vec) : "j"(input));
				VU0_ASM("qmtc2.ni %1, %0" : "=j"(factor) : "r"(bits));
				VU0_OP("vmul.xyzw %0, %1, %1" : "=j"(prod) : "j"(vec));
				s128 acc;
				VU0_OP("vadday.x ACC, %1, %1y" : "=j"(acc) : "j"(prod));
				VU0_ASM("vmaddz.x %0, %0, %1z" : "+j"(sum) : "j"(prod), "j"(acc));
				VU0_ASM("vrsqrt Q, %1x, %0x" : : "j"(sum), "j"(factor));
				s64 result;
				VU0_ASM("qmfc2.ni %0, %1" : "=r"(result) : "j"(sum));
				work[0] = sum;
				if (!result) goto zeroBottom;
				VU0_ASM("vwaitq" : : "j"(input));
				vec = input;
			} else {
				register s128 input __asm__("vf5") = hero->pMoby->rMtx.m_v2.v;
				register s128 factor __asm__("vf3");
				register s128 prod __asm__("vf1");
				register s128 sum __asm__("vf2");
				VU0_OP("vmaxw.xyzw %0, vf0, vf0w" : "=j"(sum));
				VU0_OP("vmove.xyzw %0, %1" : "=j"(one) : "j"(sum));
				register s32 bits __asm__("$2") = floatBits(botHeight);
				VU0_ASM("qmtc2.ni %1, %0" : "=j"(factor) : "r"(bits));
				VU0_OP("vmove.xyzw %0, %1" : "=j"(vec) : "j"(input));
				VU0_OP("vmul.xyzw %0, %1, %1" : "=j"(prod) : "j"(vec));
				s128 acc;
				VU0_OP("vadday.x ACC, %1, %1y" : "=j"(acc) : "j"(prod));
				VU0_ASM("vmaddz.x %0, %0, %1z" : "+j"(sum) : "j"(prod), "j"(acc));
				VU0_ASM("vrsqrt Q, %1x, %0x" : : "j"(sum), "j"(factor));
				s64 result;
				VU0_ASM("qmfc2.ni %0, %1" : "=r"(result) : "j"(sum));
				work[0] = sum;
				if (!result) goto zeroBottom;
				VU0_ASM("vwaitq" : : "j"(input));
				vec = input;
			}
			VU0_OP("vmulq.xyz %0, %0, Q" : "+j"(vec));
			ofs = vec;
			goto doneBottom;
		zeroBottom:
			VU0_OP("vsub.xyz %0, vf0, vf0" : "=j"(vec));
			ofs = vec;
		doneBottom:
			register s128 pos __asm__("vf1") = hero->pos.v;
			VU0_OP("vadd.xyz %0, %0, %1" : "+j"(pos) : "j"(ofs));
			bot.v = pos;
		}
		{
			register s128 vec __asm__("vf3");
			if (*(volatile s32 *)&SphericalWorld) {
				s128 input = hero->ground.gravity.v;
				register s128 factor __asm__("vf2");
				register s128 prod __asm__("vf1");
				register s32 bits __asm__("$2");
				FLOAT_BITS_ORDERED(bits, -topHeight);
				VU0_ASM("qmtc2.ni %1, %0" : "=j"(factor) : "r"(bits));
				VU0_OP("vmove.xyzw %0, %1" : "=j"(vec) : "j"(input));
				VU0_OP("vmul.xyzw %0, %1, %1" : "=j"(prod) : "j"(vec));
				s128 acc;
				VU0_OP("vadday.x ACC, %1, %1y" : "=j"(acc) : "j"(prod));
				VU0_ASM("vmaddz.x %0, %1, %0z" : "+j"(prod) : "j"(one), "j"(acc));
				VU0_ASM("vrsqrt Q, %1x, %0x" : : "j"(prod), "j"(factor));
				s64 result;
				VU0_ASM("qmfc2.ni %0, %1" : "=r"(result) : "j"(prod));
				work[0] = prod;
				if (!result) goto zeroTop;
				VU0_ASM("vwaitq" : : "j"(input));
				vec = input;
			} else {
				MobyInstance *moby = hero->pMoby;
				register s128 factor __asm__("vf2");
				register s128 prod __asm__("vf1");
				register s32 bits __asm__("$2") = floatBits(topHeight);
				VU0_ASM("qmtc2.ni %1, %0" : "=j"(factor) : "r"(bits) : "memory");
				register s128 input __asm__("vf4") = moby->rMtx.m_v2.v;
				VU0_OP("vmove.xyzw %0, %1" : "=j"(vec) : "j"(input));
				VU0_OP("vmul.xyzw %0, %1, %1" : "=j"(prod) : "j"(vec));
				s128 acc;
				VU0_OP("vadday.x ACC, %1, %1y" : "=j"(acc) : "j"(prod));
				VU0_ASM("vmaddz.x %0, %1, %0z" : "+j"(prod) : "j"(one), "j"(acc));
				VU0_ASM("vrsqrt Q, %1x, %0x" : : "j"(prod), "j"(factor));
				s64 result;
				VU0_ASM("qmfc2.ni %0, %1" : "=r"(result) : "j"(prod));
				work[0] = prod;
				if (!result) goto zeroTop;
				VU0_ASM("vwaitq" : : "j"(input));
				vec = input;
			}
			VU0_OP("vmulq.xyz %0, %0, Q" : "+j"(vec));
			ofs = vec;
			goto doneTop;
		zeroTop:
			VU0_OP("vsub.xyz %0, vf0, vf0" : "=j"(vec));
			ofs = vec;
		doneTop:
			register s128 pos __asm__("vf1") = hero->pos.v;
			VU0_OP("vadd.xyz %0, %0, %1" : "+j"(pos) : "j"(ofs));
			top.v = pos;
		}
		CollLineValidate(top, bot);
	} else {
		register s128 pos __asm__("vf2") = hero->pos.v;
		register s32 b __asm__("$3");
		FLOAT_BITS_ORDERED(b, botHeight);
		register s32 lo __asm__("$2") = b;
		register s32 t __asm__("$6") = floatBits(topHeight);
		register s128 botPos __asm__("vf1");
		VU0_OP("vmove.xyzw %0, %1" : "=j"(botPos) : "j"(pos));
		register s32 zero __asm__("$3") = fastZero();
		register s128 factor __asm__("vf3");
		VU0_ASM("qmtc2.ni %1, %0" : "=j"(factor) : "r"(lo));
		register s32 hi __asm__("$4") = t;
		bot.v = pos;
		VU0_ASM("vaddx.z %0, %0, %1x" : "+j"(botPos) : "j"(factor) : "memory");
		bot.v = botPos;
		VU0_ASM("qmtc2.ni %1, %0" : "=j"(factor) : "r"(zero) : "memory");
		VU0_ASM("vmaxx.z %0, %0, %1x" : "+j"(botPos) : "j"(factor));
		bot.v = botPos;
		top.v = pos;
		VU0_ASM("qmtc2.ni %1, %0" : "=j"(botPos) : "r"(hi) : "memory");
		VU0_OP("vaddx.z %0, %0, %1x" : "+j"(pos) : "j"(botPos));
		top.v = pos;
	}
}

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", GetGroundInfo);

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
	VU0_OP("qmtc2.ni %1, %0" : "=j"(initial) : "r"(v));
	s128 zero;
	MMI_OP("por %0, $0, $0" : "=r"(zero));
	frame.forward.v = zero;
	frame.saved.v = initial;
	ForwardThrust(hero, frame.forward, frame.forward, 1.0f);
	register s128 f __asm__("vf2") = frame.forward.v;
	register s128 sum __asm__("vf1");
	VU0_OP("vmaxw.xyzw %0, vf0, vf0w" : "=j"(sum));
	s128 product = frame.saved.v;
	VU0_OP("vmul.xyzw %0, %0, %1" : "+j"(product) : "j"(f));
	VU0_OP("vadday.x ACC, %1, %1y\n\tvmaddz.x %0, %0, %1z" : "+j"(sum) : "j"(product));
	float bits = vecLowFloat(sum);
	frame.dot.v = sum;
	return bits;
}

void ScaleMotion(Hero *, float) __asm__("ScaleMotion");
GAME_SECTION(ScaleMotion) void ScaleMotion(Hero *hero, float scale)
{
	float scaled = hero->thrust.actual * scale;
	register s128 factor __asm__("vf1");
	// The EE zero register supplies the 64-bit zero for the scalar transfer.
	register long zero __asm__("$0");
	register s32 raw __asm__("$2");
	FLOAT_BITS_REG(raw, scale);
	register long bits __asm__("$2") = raw + zero;
	VU0_ASM("qmtc2.ni %1, %0" : "=j"(factor) : "e"(bits));
	register s128 actual __asm__("vf6") = hero->move.actual.v;
	register s128 behavior __asm__("vf4") = hero->move.actualFromBehavior.v;
	VU0_ASM("vmulx.xyz %0, %0, %1x" : "+j"(actual) : "j"(factor));
	register s128 gravity __asm__("vf5") = hero->move.actualFromBehaviorGrav.v;
	VU0_ASM("vmulx.xyz %0, %0, %1x" : "+j"(behavior) : "j"(factor));
	register s128 movement __asm__("vf3") = hero->move.behavior.v;
	VU0_ASM("vmulx.xyz %0, %0, %1x" : "+j"(gravity) : "j"(factor));
	register s128 taper __asm__("vf2") = hero->move.taper.v;
	VU0_ASM("vmulx.xyz %0, %0, %1x" : "+j"(movement) : "j"(factor));
	VU0_ASM("vmulx.xyz %0, %0, %1x" : "+j"(taper) : "j"(factor));
	hero->thrust.actual = scaled;
	hero->move.actual.v = actual;
	hero->move.actualFromBehavior.v = behavior;
	hero->move.actualFromBehaviorGrav.v = gravity;
	VU0_ASM("sqc2 %1, %0" : "=m"(hero->move.behavior.v) : "j"(movement));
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
		register float angle __asm__("$f3") = hero->turn.ideal;
		float thrust = hero->thrust.ideal;
		if (hero->stateType == HERO_TYPE_JUMP && hero->jump.minForwardThrust && hero->coll.contact)
			thrust = NtscPalSpeedPerSecAdjuster * 5.0f * hero->heroSpeedAdjuster;
		if (hero->ground.stickLanding && hero->state == HERO_STATE_DOUBLE_JUMP)
			thrust = thrust <? (NtscPalSpeedPerSecAdjuster * hero->heroSpeedAdjuster);
		register s32 angleBits __asm__("$5");
		FLOAT_BITS_ORDERED(angleBits, angle);
		register s32 w __asm__("$4") = fastZeroOrdered();
		register s32 z __asm__("$2") = fastZeroOrdered();
		register s128 zw __asm__("$3");
		MMI_ASM("pextlw %0, %1, %2" : "=r"(zw) : "r"(w), "r"(z));
		register s128 sc __asm__("vf15");
		VU0_ASM("qmtc2.ni %1, %0" : "=j"(sc) : "r"(angleBits));
		register s128 target __asm__("vf2");
		VU0_ASM("lqc2 %0, %1" : "=j"(target) : "m"(work[3].v));
		register s128 pair __asm__("$5");
		VU0_ASM("vcallms %2\n\tqmfc2.i %0, %1" : "=r"(pair), "+j"(sc) : "i"(VU0_SIN_COS));
		register s128 motion __asm__("vf1") = hero->move.behavior.v;
		register s128 tmp __asm__("$2");
		MMI_ASM("prot3w %0, %1" : "=r"(tmp) : "r"(pair));
		register float sine __asm__("$f2") = vecLowFloatOrdered(pair);
		register float cosine __asm__("$f3") = vecLowFloat(tmp);
		register float y __asm__("$f1") = sine * thrust;
		register float x __asm__("$f0") = cosine * thrust;
		((float *)work)[0] = sine;
		((float *)work)[1] = cosine;
		register s32 yBits __asm__("$6");
		FLOAT_BITS_REG(yBits, y);
		register s32 xBits __asm__("$7");
		FLOAT_BITS_REG(xBits, x);
		MMI_ASM("pextlw %0, %1, %2" : "=r"(tmp) : "r"(yBits), "r"(xBits));
		MMI_ASM("pcpyld %0, %0, %1" : "+r"(zw) : "r"(tmp));
		register s128 input __asm__("vf3");
		VU0_ASM("qmtc2.ni %1, %0" : "=j"(input) : "r"(zw));
		VU0_ASM("vmove.xyz %0, %1" : "+j"(target) : "j"(input));
		VU0_ASM("vmove.xyzw %0, %1" : "=j"(input) : "j"(target));
		VU0_ASM("vmove.z %0, %1" : "+j"(input) : "j"(motion));
		work[3].v = target;
		VU0_ASM("vmul.xyzw %0, %0, %1" : "+j"(motion) : "j"(input));
		VU0_ASM("vmul.xyzw %0, %1, %1" : "=j"(target) : "j"(input));
		VU0_ASM("vaddy.x %0, %0, %0y" : "+j"(motion));
		VU0_ASM("vaddy.x %0, %0, %0y" : "+j"(target));
		VU0_ASM("qmfc2.ni %0, %1" : "=r"(tmp) : "j"(motion));
		register float dot __asm__("$f0") = vecLowFloatOrdered(tmp);
		VU0_ASM("vsqrt Q, %0x" : : "j"(target));
		register float neg __asm__("$f2") = -dot;
		work[3].v = input;
		work[0].v = motion;
		work[1].v = target;
		VU0_ASM("vwaitq" : : : "memory");
		VU0_ASM("lqc2 %0, %1" : "=j"(motion) : "m"(hero->move.behavior.v));
		VU0_ASM("vaddq.x %0, vf0, Q" : "=j"(target));
		VU0_ASM("vmul.xyzw %0, %0, %0" : "+j"(motion));
		VU0_ASM("qmfc2.ni %0, %1" : "=r"(tmp) : "j"(target));
		register float len __asm__("$f4") = vecLowFloatOrdered(tmp);
		VU0_ASM("vaddy.x %0, %0, %0y" : "+j"(motion));
		register float lenTest __asm__("$f0") = len;
		VU0_ASM("vsqrt Q, %0x" : : "j"(motion));
		work[2].v = target;
		work[0].v = motion;
		VU0_ASM("vwaitq" : : : "memory");
		register float zero __asm__("$f1") = 0.0f;
		VU0_ASM("vaddq.x %0, vf0, Q" : "=j"(motion));
		VU0_ASM("qmfc2.ni %0, %1" : "=r"(tmp) : "j"(motion));
		register float speed __asm__("$f3") = vecLowFloatOrdered(tmp);
		work[1].v = motion;
		if (lenTest == zero || speed == zero) neg = zero;
		else {
			neg /= len;
			neg /= speed;
		}
		if (hero->state == HERO_STATE_SKYDIVE) neg = neg + 0.5f;
		else neg = (neg + 1.0f) * 1.5f;
		VU0_ASM("lqc2 %0, %1" : "=j"(motion) : "m"(hero->move.behavior.v));
		VU0_ASM("lqc2 %0, %1" : "=j"(target) : "m"(work[3].v));
		register float maxScale __asm__("$f0") = 3.0f;
		VU0_ASM("vsub.xyz %0, %0, %1" : "+j"(target) : "j"(motion));
		register float minScale __asm__("$f1") = 1.0f;
		VU0_ASM("vmul.xyzw %0, %1, %1" : "=j"(motion) : "j"(target));
		neg = neg <? maxScale;
		VU0_ASM("vaddy.x %0, %0, %0y" : "+j"(motion));
		neg = neg >? minScale;
		VU0_ASM("vsqrt Q, %0x" : : "j"(motion));
		accel *= neg;
		work[3].v = target;
		work[0].v = motion;
		VU0_ASM("vwaitq\n\tvaddq.x %0, vf0, Q" : "=j"(motion));
		VU0_ASM("qmfc2.ni %0, %1" : "=r"(tmp) : "j"(motion));
		float delta = vecLowFloatOrdered(tmp);
		work[1].v = motion;
		if (delta > accel) {
			register s128 src __asm__("vf4");
			VU0_ASM("lqc2 %0, %1" : "=j"(src) : "m"(work[3].v));
			register s32 bits __asm__("$2");
			FLOAT_BITS_ORDERED(bits, accel);
			VU0_ASM("qmtc2.ni %1, %0" : "=j"(target) : "r"(bits));
			VU0_ASM("vmove.xyzw %0, %1" : "=j"(input) : "j"(src));
			VU0_ASM("vmul.xyzw %0, %1, %1" : "=j"(motion) : "j"(input));
			VU0_ASM("vaddy.x %0, %0, %0y" : "+j"(motion));
			VU0_ASM("vrsqrt Q, %0x, %1x" : : "j"(target), "j"(motion));
			register s64 length __asm__("$2");
			VU0_ASM("qmfc2.ni %0, %1" : "=r"(length) : "j"(motion));
			work[0].v = motion;
			if (length) {
				VU0_ASM("vwaitq\n\tvmove.xyzw %0, %1\n\tvmulq.xy %0, %0, Q" : "=j"(input) : "j"(src));
				work[3].v = input;
			} else {
				VU0_ASM("vsub.xy %0, vf0, vf0" : "+j"(input));
				work[3].v = input;
			}
		}
		VU0_ASM("lqc2 %0, %1" : "=j"(target) : "m"(hero->move.behavior.v));
		register Hero *owner __asm__("$4") = hero;
		motion = work[3].v;
		VU0_ASM("vadd.xyz %0, %0, %1" : "+j"(target) : "j"(motion));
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
		register float dist __asm__("$f20") = hero->thrust.ideal;
		ScaleRelativeZ(hero, *dest, work[4], 0.0f);
		register s128 src __asm__("vf5") = work[3].v;
		register s128 ones __asm__("vf1");
		VU0_ASM("vmaxw.xyzw %0, vf0, vf0w" : "=j"(ones));
		register s32 amount __asm__("$2");
		FLOAT_BITS_ORDERED(amount, dist);
		work[6].v = ones;
		register s128 mag __asm__("vf3");
		register s128 direction __asm__("vf4");
		VU0_ASM("qmtc2.ni %1, %0" : "=j"(mag) : "r"(amount));
		VU0_ASM("vmove.xyzw %0, %1" : "=j"(direction) : "j"(src));
		register s128 squared __asm__("vf2");
		VU0_ASM("vmul.xyzw %0, %1, %1" : "=j"(squared) : "j"(direction));
		VU0_ASM("vadday.x ACC, %0, %0y" : : "j"(squared));
		VU0_ASM("vmaddz.x %0, %0, %1z" : "+j"(ones) : "j"(squared));
		VU0_ASM("vrsqrt Q, %0x, %1x" : : "j"(mag), "j"(ones));
		register s64 length __asm__("$2");
		VU0_ASM("qmfc2.ni %0, %1" : "=r"(length) : "j"(ones));
		work[0].v = ones;
		if (length) {
			VU0_ASM("vwaitq\n\tvmove.xyzw %0, %1\n\tvmulq.xyz %0, %0, Q" : "=j"(direction) : "j"(src));
		} else {
			VU0_ASM("vsub.xyz %0, vf0, vf0" : "=j"(direction));
		}
		register s128 bitsZero __asm__("$0");
		register float zero __asm__("$f22") = vecLowFloatOrdered(bitsZero);
		register vec4 *current __asm__("$16") = &hero->move.behavior;
		register vec4 *plane __asm__("$5") = &work[5];
		VU0_ASM("sqc2 %1, %0" : "=m"(work[3].v) : "j"(direction));
		register vec4 *cur __asm__("$6") = current;
		register float flat __asm__("$f12") = zero;
		register Hero *player __asm__("$4") = hero;
		ScaleRelativeZ(player, *plane, *cur, flat);
		register s128 desired __asm__("vf2");
		VU0_ASM("lqc2 %0, %1" : "=j"(desired) : "m"(work[3].v));
		register Hero *owner __asm__("$4") = hero;
		register s128 velocity __asm__("vf1");
		VU0_ASM("lqc2 %0, %1" : "=j"(velocity) : "m"(work[5].v));
		register vec4 *goal __asm__("$5") = adjust;
		VU0_ASM("vmul.xyzw %0, %0, %1" : "+j"(velocity) : "j"(desired));
		VU0_ASM("vadday.x ACC, %0, %0y" : : "j"(velocity));
		desired = work[6].v;
		VU0_ASM("vmaddz.x %0, %1, %0z" : "+j"(velocity) : "j"(desired));
		register s128 word __asm__("$2");
		VU0_ASM("qmfc2.ni %0, %1" : "=r"(word) : "j"(velocity));
		register float dot __asm__("$f0") = vecLowFloatOrdered(word);
		work[0].v = velocity;
		dist = -dot;
		register float len __asm__("$f21") = RelativeXYComponent(owner, *goal);
		float speed = RelativeXYComponent(hero, *current);
		if (len == zero || speed == zero) dist = zero;
		else {
			dist /= len;
			dist /= speed;
		}
		float lower = 1.0f;
		register Hero *self __asm__("$4") = hero;
		register float coeff __asm__("$f2") = 1.5f;
		register vec4 *dst __asm__("$5") = adjust;
		dist += lower;
		register float upper __asm__("$f1") = 3.0f;
		VU0_ASM("lqc2 %0, %1" : "=j"(velocity) : "m"(work[3].v));
		register vec4 *source __asm__("$6") = adjust;
		desired = hero->move.behavior.v;
		dist *= coeff;
		VU0_ASM("vsub.xyz %0, %0, %1" : "+j"(velocity) : "j"(desired));
		register float reset __asm__("$f12") = 0.0f;
		VU0_ASM("sqc2 %1, %0" : "=m"(work[3].v) : "j"(velocity));
		dist = (dist <? upper) >? lower;
		ScaleRelativeZ(self, *dst, *source, reset);
		accel *= dist;
		if (RelativeXYComponent(hero, *adjust) > accel) ScaleRelativeXY(hero, *adjust, *adjust, accel);
		VU0_ASM("lqc2 %0, %1" : "=j"(desired) : "m"(work[3].v));
		VU0_ASM("lqc2 %0, %1" : "=j"(velocity) : "m"(hero->move.behavior.v));
		float forward = hero->move.forwardSpeed;
		VU0_ASM("vadd.xyz %0, %0, %1" : "+j"(velocity) : "j"(desired));
		strafe = hero->lockOn.strafing;
		VU0_ASM("sqc2 %1, %0" : "=m"(hero->move.behavior.v) : "j"(velocity));
		hero->thrust.actual = forward;
		break;
	}
	default:
		return;
	}
	if ((strafe || (hero->fps.active == 1 && PadRingBitsOn(0x28, 2, 0, hero->pPad) && HandGadgetID(hero) != 1 && HandGadgetID(hero) != 15)) && hero->state != HERO_STATE_CHARGE_JUMP)
		hero->thrust.actual = hero->move.speed2D;
}

float RelativeZComponent(Hero *, vec4 &) __asm__("RelativeZComponent");
void VerticalThrust(Hero *, vec4 &, vec4 &, float) __asm__("VerticalThrust");
void JumpThrustGrav(Hero *) __asm__("JumpThrustGrav");
GAME_SECTION(JumpThrustGrav) void JumpThrustGrav(Hero *hero)
{
	vec4 work[4];
	float value;
	if (hero->state != HERO_STATE_LEDGE_JUMP || hero->timers.state >= 2) {
		if (hero->timers.state < hero->jump.pushOffTime) {
			register vec4 *v __asm__("$16") = &hero->move.behavior;
			ScaleRelativeZ(hero, *v, *v, 0.0f);
			AddGravity(hero, *v, *v, NtscPalAccelPerSecAdjuster * 48.0f * hero->heroSpeedAdjuster);
		} else if (hero->jump.land_timer) {
			register vec4 *v __asm__("$16") = &hero->move.behavior;
			ScaleRelativeZ(hero, *v, *v, 0.0f);
			AddGravity(hero, *v, *v, NtscPalAccelPerSecAdjuster * 54.0f * hero->heroSpeedAdjuster);
		} else {
			register vec4 *v __asm__("$16") = &hero->move.behavior;
			AddGravity(hero, *v, *v, hero->jump.gravity);
			float speed = RelativeZComponent(hero, *v);
			speed = speed >? -hero->jump.maxFallSpeed;
			ScaleRelativeZ(hero, *v, *v, speed);
		}
	}
	if (hero->state == HERO_STATE_DOUBLE_JUMP) {
		float rate = NtscPalSpeedPerSecAdjuster;
		register Hero *owner __asm__("$4") = hero;
		register float coeff __asm__("$f1") = 7.0f;
		register vec4 *delta __asm__("$5") = &work[1];
		register s128 b __asm__("vf2");
		VU0_ASM("lqc2 %0, %1" : "=j"(b) : "m"(hero->jump.takeoffPos.v));
		rate *= coeff;
		register float adjust __asm__("$f2") = hero->heroSpeedAdjuster;
		register s128 a __asm__("vf1") = hero->pos.v;
		VU0_ASM("vsub.xyz %0, %0, %1" : "+j"(a) : "j"(b));
		VU0_ASM("sqc2 %1, %0" : "=m"(work[1].v) : "j"(a));
		float speed = rate * adjust;
		float h = RelativeZComponent(owner, *delta);
		register s32 w __asm__("$7") = fastZeroOrdered();
		register s32 z __asm__("$6") = 0x3f800000;
		register s128 zw __asm__("$2");
		MMI_ASM("pextlw %0, %1, %2" : "=r"(zw) : "r"(w), "r"(z));
		register s32 y __asm__("$5") = fastZeroOrdered();
		register s32 x __asm__("$4") = fastZeroOrdered();
		register s128 xy __asm__("$3");
		MMI_ASM("pextlw %0, %1, %2" : "=r"(xy) : "r"(y), "r"(x));
		register s128 point __asm__("$4");
		MMI_ASM("pcpyld %0, %1, %2" : "=r"(point) : "r"(zw), "r"(xy));
		register s128 axis __asm__("vf5") = hero->mtx.m_v0.v;
		register s128 low __asm__("vf3");
		VU0_ASM("qmtc2.ni %1, %0" : "=j"(low) : "r"(point));
		register mtx4 *m __asm__("$9") = &hero->mtx;
		work[2].v = low;
		VU0_ASM("vmulax.xyzw ACC, %0, %1x" : : "j"(axis), "j"(low));
		y = fastZeroOrdered();
		x = 0x402ccccd;
		MMI_ASM("pextlw %0, %1, %2" : "=r"(zw) : "r"(y), "r"(x));
		register float height __asm__("$f21") = h;
		MMI_ASM("pcpyld %0, %1, %2" : "=r"(point) : "r"(zw), "r"(xy));
		register vec4 *end __asm__("$5") = &work[3];
		VU0_ASM("lqc2 %0, 0x10(%1)" : "=j"(a) : "r"(m), "m"(m->m_v1.v));
		register s32 flags __asm__("$6") = 2;
		VU0_ASM("lqc2 %0, 0x20(%1)" : "=j"(b) : "r"(m), "m"(m->m_v2.v));
		VU0_ASM("vmadday.xyzw ACC, %0, %1y" : : "j"(a), "j"(low));
		VU0_ASM("lqc2 %0, 0x30(%1)" : "=j"(a) : "r"(m), "m"(m->m_v3.v));
		VU0_ASM("vmaddaz.xyzw ACC, %0, %1z" : : "j"(b), "j"(low));
		register s128 pos __asm__("vf6") = hero->pos.v;
		VU0_ASM("vmaddw.xyzw %0, %0, %1w" : "+j"(a) : "j"(low));
		work[0].v = a;
		register MobyInstance *except __asm__("$7") = 0;
		work[2].v = a;
		register s32 option __asm__("$8") = 0;
		register s128 high __asm__("vf4");
		VU0_ASM("qmtc2.ni %1, %0" : "=j"(high) : "r"(point));
		VU0_ASM("vadd.xyz %0, %0, %1" : "+j"(a) : "j"(pos));
		work[3].v = high;
		VU0_ASM("vmulax.xyzw ACC, %0, %1x" : : "j"(axis), "j"(high));
		work[2].v = a;
		register vec4 *start __asm__("$4") = &work[2];
		VU0_ASM("lqc2 %0, 0x10(%1)" : "=j"(a) : "r"(m), "m"(m->m_v1.v));
		VU0_ASM("lqc2 %0, 0x20(%1)" : "=j"(b) : "r"(m), "m"(m->m_v2.v));
		VU0_ASM("vmadday.xyzw ACC, %0, %1y" : : "j"(a), "j"(high));
		VU0_ASM("lqc2 %0, 0x30(%1)" : "=j"(a) : "r"(m), "m"(m->m_v3.v));
		VU0_ASM("vmaddaz.xyzw ACC, %0, %1z" : : "j"(b), "j"(high));
		VU0_ASM("vmaddw.xyzw %0, %0, %1w" : "+j"(a) : "j"(high));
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
			register vec4 *v __asm__("$16") = &hero->move.behavior;
			value = RelativeZComponent(hero, *v);
			if (value < speed) Delt(value, speed, NtscPalAccelPerSecAdjuster * 150.0f * hero->heroSpeedAdjuster);
			ScaleRelativeZ(hero, *v, *v, value);
		}
		return;
	}
	register s32 first __asm__("$16") = hero->jump.up_thrust == 0.0f && hero->jump.up_thrust_total == 0.0f;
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
		register float ptr __asm__("$6") = ({ union { /* 0x00 */ float f; /* 0x00 */ HeroJumpNonParab *p; } u; u.p = &hero->jump.nonParab; u.f; });
		HeroJumpNonParab *np = ({ union { /* 0x00 */ float f; /* 0x00 */ HeroJumpNonParab *p; } u; u.f = ptr; u.p; });
		register float adjust __asm__("$f0") = hero->heroSpeedAdjuster;
		register float frame __asm__("$f1") = np->thrustStageTimer;
		register vec4 *v __asm__("$8") = &hero->move.behavior;
		frame += adjust;
		register float word __asm__("$f0");
		HERO_FRAME_TO_WORD(word, frame);
		s32 timer;
		FLOAT_BITS_REG(timer, word);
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

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", JumpTurnTrans);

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
		register s128 to __asm__("$2") = target->pos.v;
		register s128 from __asm__("$3") = hero->pos.v;
		register s128 ty __asm__("$4");
		MMI_ASM("prot3w %0, %1" : "=r"(ty) : "r"(to));
		register float y1 __asm__("$f1") = vecLowFloatOrdered(ty);
		register float x1 __asm__("$f0") = vecLowFloat(to);
		register s128 fy __asm__("$5");
		MMI_ASM("prot3w %0, %1" : "=r"(fy) : "r"(from));
		float y2 = vecLowFloatOrdered(fy);
		float x2 = vecLowFloat(from);
		hero->attack.rot = FastArcTan(x1 - x2, y1 - y2);
		register s128 origin __asm__("vf2") = hero->pos.v;
		register s128 delta __asm__("vf1") = target->pos.v;
		VU0_OP("vsub.xyz %0, %0, %1" : "+j"(delta) : "j"(origin));
		hero->attack.idealVec.v = delta;
		hero->attack.pMoby = target;
		if (hero->isLocal) hero->attack.pGunPointMoby = target;
	} else {
		hero->attack.rot = idealAng;
		hero->attack.idealVec = idealVec;
	}
	ScaleRelativeZ(hero, hero->attack.idealVec, hero->attack.idealVec, 0.0f);
}

float FastSin(float) __asm__("FastSin");
float FastCos(float) __asm__("FastCos");
void SetBankTwistSway(Hero *) __asm__("SetBankTwistSway");
GAME_SECTION(SetBankTwistSway) void SetBankTwistSway(Hero *hero)
{
	if ((hero->lockOn.strafing || (hero->fps.active == 1 && PadRingBitsOn(0x28, 2, 0, hero->pPad) && HandGadgetID(hero) != 1 && HandGadgetID(hero) != 15)) && hero->state != 16 &&
		hero->stickStrength > 0.15f && hero->state != 11 && hero->state != 100 && hero->state != 103 && !hero->lockOn.strafingBack) {
		register float gain __asm__("$f1") = *(volatile float *)&NtscPalAccelAdjuster;
		gain *= 0.037f;
		register float speed __asm__("$f2") = hero->heroSpeedAdjuster;
		register float damp __asm__("$f4") = 0.27f;
		register float coeff __asm__("$f3") = 0.025f;
		hero->tweaker[0].gain = gain * speed;
		hero->tweaker[0].damp = *(volatile float *)&NtscPalAccelAdjuster * damp * speed;
		hero->tweaker[1].gain = *(volatile float *)&NtscPalAccelAdjuster * coeff * speed;
		hero->tweaker[1].damp = *(volatile float *)&NtscPalAccelAdjuster * damp * speed;
		register float diff __asm__("$f1");
		if (hero->gravityType) diff = ZRotDiffSpherical(hero, hero->lockOn.strafeIdealVec, 0);
		else diff = FastSubRots(hero->lockOn.strafeRot, hero->rot.z);
		hero->tweaker[0].target.z = diff;
		hero->tweaker[1].target.z = -diff;
		return;
	}
	register s32 two __asm__("$19") = 2;
	if (hero->state == two) {
		register float damp __asm__("$f1") = 0.2f;
		register float gain __asm__("$f0") = 0.04f;
		register float head __asm__("$f2") = 0.02f;
		hero->tweaker[0].gain = gain;
		hero->tweaker[0].damp = damp;
		hero->tweaker[1].gain = gain;
		hero->tweaker[1].damp = damp;
		hero->tweaker[2].gain = gain;
		hero->tweaker[2].damp = damp;
		hero->tweaker[3].gain = head;
		hero->tweaker[3].damp = damp;
		if (hero->subState == 1) {
			register float turn __asm__("$f2") = hero->turn.speed;
			register float factor __asm__("$f1") = 17.0f;
			register float diff __asm__("$f0") = *(volatile float *)&hero->turn.diff;
			register float angle __asm__("$f8") = fastAbs(diff);
			register float bank __asm__("$f7") = turn * factor;
			register float scale __asm__("$f0") = 3.0f;
			register float negative __asm__("$f9") = -angle;
			bank = (bank <? 1.4f) >? -1.4f;
			bank = (bank <? (angle * scale)) >? (negative * scale);
			if (hero->walk.qturning) {
				register float accel __asm__("$f1") = *(volatile float *)&NtscPalAccelAdjuster;
				register float dampRate __asm__("$f4") = 0.3f;
				register float d __asm__("$f2") = accel * dampRate;
				register float speed __asm__("$f5") = hero->heroSpeedAdjuster;
				register float gainRate __asm__("$f0") = 0.055f;
				accel *= gainRate;
				register float maxBank __asm__("$f3") = 1.1f;
				register float minBank __asm__("$f0") = -1.1f;
				d *= speed;
				bank = bank <? maxBank;
				accel *= speed;
				bank = bank >? minBank;
				register float g __asm__("$f6") = 0.07f;
				bank = bank <? angle;
				hero->tweaker[1].damp = d;
				bank = bank >? negative;
				hero->tweaker[1].gain = accel;
				register float rate __asm__("$f0") = *(volatile float *)&NtscPalAccelAdjuster;
				dampRate = rate * dampRate;
				rate *= g;
				hero->tweaker[3].damp = dampRate * speed;
				hero->tweaker[3].gain = rate * speed;
			}
			hero->tweaker[0].target.x = -bank * 0.11f;
			if (hero->walk.qturning) hero->tweaker[0].target.x *= 0.25f;
			register float rollScale __asm__("$f1") = 0.31f;
			float ratio = hero->move.speed2D / (NtscPalSpeedPerSecAdjuster * 5.7f * hero->heroSpeedAdjuster);
			hero->tweaker[1].target.z = bank * rollScale;
			hero->tweaker[0].target.x *= (ratio <? 1.0f) >? 0.0f;
			if (hero->walk.qturning) hero->tweaker[1].target.z = 0.0f;
			register float rate __asm__("$f2") = -0.15f;
			register float magnitude __asm__("$f1") = fastAbs(bank);
			register float z __asm__("$f0") = 0.7f;
			register float x __asm__("$f3") = 0.16f;
			register float y __asm__("$f4") = magnitude * rate;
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
			register float turn __asm__("$f2") = diff;
			register float half __asm__("$f0") = 0.5f;
			register float cap __asm__("$f3") = 0.8f;
			float bank = turn * half;
			register float floor __asm__("$f1") = -0.8f;
			register float scale __asm__("$f2") = 1.25f;
			register float factor __asm__("$f4") = 0.25f;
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
		register float multiplier __asm__("$f1") = 1.6f;
		register float bank __asm__("$f0") = hero->turn.diff;
		bank *= multiplier;
		register float cap __asm__("$f3") = 1.25f;
		register float floor __asm__("$f4") = -1.25f;
		register float pitchScale __asm__("$f10") = 0.2f;
		register float leanScale __asm__("$f7") = 0.52f;
		bank = bank <? cap;
		register float twistScale __asm__("$f2") = 1.2f;
		bank = bank >? floor;
		register float roll __asm__("$f12") = 0.58f;
		register float tilt __asm__("$f1") = -bank;
		float magnitude = fastAbs(bank);
		float pitch = magnitude * pitchScale;
		register float swayScale __asm__("$f11") = -0.28f;
		register float twist __asm__("$f2") = bank * twistScale;
		register float chin __asm__("$f4") = 0.16f;
		tilt *= leanScale;
		register float maxTilt __asm__("$f6") = 0.28f;
		register float maxTwist __asm__("$f7") = 0.6f;
		roll = bank * roll;
		pitch = pitch <? pitchScale;
		magnitude *= chin;
		tilt = tilt <? maxTilt;
		twist = twist <? maxTwist;
		register float minTwist __asm__("$f8") = -0.6f;
		bank *= swayScale;
		register float minPitch __asm__("$f9") = -0.2f;
		tilt = tilt >? swayScale;
		register float damp __asm__("$f4") = 0.08f;
		twist = twist >? minTwist;
		register float slow __asm__("$f7") = 0.008f;
		pitch = pitch >? minPitch;
		register float gain __asm__("$f10") = 0.015f;
		register float fast __asm__("$f6") = 0.1f;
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
		register float bank __asm__("$f0") = hero->turn.diff;
		register float multiplier __asm__("$f1") = 0.7f;
		bank *= multiplier;
		register float twist __asm__("$f2") = 1.2f;
		register float floor __asm__("$f3") = -1.2f;
		register float leanScale __asm__("$f7") = 0.52f;
		register float chin __asm__("$f4") = 0.16f;
		bank = bank <? twist;
		register float roll __asm__("$f9") = 0.58f;
		bank = bank >? floor;
		register float swayScale __asm__("$f5") = -0.28f;
		register float tilt __asm__("$f1") = -bank;
		register float magnitude __asm__("$f8") = fastAbs(bank);
		twist = bank * twist;
		register float maxTwist __asm__("$f3") = 0.6f;
		magnitude *= chin;
		register float maxTilt __asm__("$f6") = 0.28f;
		tilt *= leanScale;
		register float minTwist __asm__("$f4") = -0.6f;
		roll = bank * roll;
		twist = twist <? maxTwist;
		twist = twist >? minTwist;
		bank *= swayScale;
		tilt = tilt <? maxTilt;
		register float damp __asm__("$f3") = 0.25f;
		register float gain __asm__("$f10") = 0.015f;
		tilt = tilt >? swayScale;
		register float baseGain __asm__("$f7") = 0.017f;
		register float baseDamp __asm__("$f6") = 0.33f;
		register float slow __asm__("$f4") = 0.008f;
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
			register float angle __asm__("$f21") = FastSubRots(hero->turn.ideal, hero->rot.z);
			register float strength __asm__("$f20") = hero->stickStrength;
			strength *= 0.61086524f;
			hero->tweaker[0].target.x = -FastSin(angle) * strength;
			register float y __asm__("$f0") = FastAddRots(hero->tweaker[0].target.y, FastCos(angle) * strength);
			register float x __asm__("$f2") = hero->tweaker[0].target.x;
			x = x <? 0.47123888f;
			y = y <? 0.47123888f;
			x = x >? -0.47123888f;
			y = y >? -0.47123888f;
			hero->tweaker[0].target.x = x;
			hero->tweaker[0].target.y = y;
		}
		register float armGain __asm__("$f1") = 0.025f;
		register float armDamp __asm__("$f0") = 0.37f;
		hero->tweaker[8].gain = armGain;
		hero->tweaker[8].damp = armDamp;
		hero->tweaker[9].gain = armGain;
		hero->tweaker[9].damp = armDamp;
		register s32 left __asm__("$18") = 1;
		register s32 right __asm__("$17") = 1;
		register s32 hand __asm__("$2") = hero->handGadgetType;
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
		register float vertical __asm__("$f0") = ((volatile vec4f *)&hero->move.actual)->z;
		register float arm __asm__("$f4") = FastAddRots(vertical * armScale, 0.29670596f);
		if (left) {
			hero->tweaker[8].target.z = -0.34906584f;
			hero->tweaker[8].target.x = (-arm <? 0.61086524f) >? -0.61086524f;
		}
		if (right) {
			register float side __asm__("$f0") = 0.61086524f;
			register float limit __asm__("$f1") = -0.61086524f;
			side = arm <? side;
			register float offset __asm__("$f2") = 0.34906584f;
			side = side >? limit;
			hero->tweaker[9].target.z = offset;
			hero->tweaker[9].target.x = side;
		}
		hero->tweaker[3].target.y = (-((volatile vec4f *)&hero->move.actual)->z * 7.7f <? 0.6457718f) >? -0.6457718f;
	} else if (hero->stateType == two || hero->stateType == 4) {
		float bank = (hero->turn.diff <? 1.4f) >? -1.4f;
		register float twist __asm__("$f4") = bank * 0.29f;
		register float sway __asm__("$f5") = bank * -0.27f;
		register float scale __asm__("$f3") = 0.87f;
		register float damp __asm__("$f2") = 0.2f;
		bank *= scale;
		register float gain __asm__("$f1") = 0.04f;
		register float head __asm__("$f3") = 0.02f;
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
	register s128 origin __asm__("$7");
	VU0_OP("qmfc2.ni %0, vf0" : "=r"(origin));
	register MobyInstance *m __asm__("$3") = hero->pMoby;
	register s128 src __asm__("vf1") = vector.v;
	register float rx __asm__("$f0") = m->rot.x;

	register s32 raw __asm__("$4");
	FLOAT_BITS_ORDERED(raw, rx);
	register s128 sc __asm__("vf15");
	register vec4f *rot __asm__("$3") = &m->rot;
	VU0_ASM("qmtc2.ni %1, %0" : "=j"(sc) : "r"(raw));
	register s128 pair __asm__("$4");
	VU0_ASM("vcallms %2\n\tqmfc2.i %0, %1" : "=r"(pair), "+j"(sc) : "i"(VU0_SIN_COS));
	register s128 tmp __asm__("$2");
	MMI_ASM("prot3w %0, %1" : "=r"(tmp) : "r"(pair));
	register float sx __asm__("$f9") = vecLowFloatOrdered(pair);
	register float cx __asm__("$f4") = vecLowFloatOrdered(tmp);
	work.trig[0] = sx;
	work.trig[1] = cx;

	register float ry __asm__("$f0") = rot->y;
	FLOAT_BITS_ORDERED(raw, ry);
	VU0_ASM("qmtc2.ni %1, %0" : "=j"(sc) : "r"(raw));
	VU0_ASM("vcallms %2\n\tqmfc2.i %0, %1" : "=r"(pair), "+j"(sc) : "i"(VU0_SIN_COS));
	float sy;
	MMI_ASM("prot3w %0, %2\n\tmtc1 %2, %1" : "=&r"(tmp), "=f"(sy) : "r"(pair));
	register float cy __asm__("$f6") = vecLowFloat(tmp);
	work.trig[0] = sy;
	work.trig[1] = cy;

	register float sxsy __asm__("$f3") = sx * sy;
	register float cxsy __asm__("$f5") = cx * sy;
	register s32 zero __asm__("$2") = 0;
	register float rz __asm__("$f1") = rot->z;
	sy = -sy;
	register s32 rb __asm__("$5");
	FLOAT_BITS_ORDERED(rb, rz);
	register float cz1 __asm__("$f2") = cy * sx;
	VU0_ASM("qmtc2.ni %1, %0" : "=j"(sc) : "r"(rb));
	register s32 pz __asm__("$6");
	register float cz2 __asm__("$f7") = cx * cy;
	FLOAT_BITS_ORDERED(pz, sy);
	register s128 tail __asm__("$5");
	VU0_ASM("vcallms %2\n\tqmfc2.i %0, %1" : "=r"(tail), "+j"(sc) : "i"(VU0_SIN_COS));

	register s128 a __asm__("$8");
	MMI_ASM("pextlw %0, %1, %2" : "=r"(a) : "r"(zero), "r"(pz));
	register float sz __asm__("$f8") = vecLowFloat(tail);
	MMI_ASM("prot3w %0, %1" : "=r"(tmp) : "r"(tail));
	register s32 z1 __asm__("$10");
	FLOAT_BITS_ORDERED(z1, cz1);
	register float cz __asm__("$f0") = vecLowFloat(tmp);

	register float m11 __asm__("$f10") = sxsy * sz;
	register float neg __asm__("$f1") = -cz;
	register s128 b __asm__("$6");
	MMI_ASM("pextlw %0, %1, %2" : "=r"(b) : "r"(wideZero), "r"(z1));
	register float m10 __asm__("$f2") = cx * sz;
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
	MMI_ASM("pextlw %0, %1, %2" : "=r"(c) : "r"(wideZero), "r"(z2));
	neg = neg + m21;
	register s32 y0 __asm__("$9");
	FLOAT_BITS_ORDERED(y0, cx);
	register s32 x0 __asm__("$10");
	FLOAT_BITS_ORDERED(x0, sxsy);
	MMI_ASM("pextlw %0, %1, %2" : "=r"(tmp) : "r"(y0), "r"(x0));
	cz = cy * cz;
	MMI_ASM("pcpyld %0, %0, %1" : "+r"(b) : "r"(tmp));
	register s32 y1 __asm__("$9");
	FLOAT_BITS_ORDERED(y1, neg);
	register s32 x1 __asm__("$10");
	FLOAT_BITS_ORDERED(x1, cxsy);
	cy = cy * sz;
	MMI_ASM("pextlw %0, %1, %2" : "=r"(tmp) : "r"(y1), "r"(x1));
	MMI_ASM("pcpyld %0, %0, %1" : "+r"(c) : "r"(tmp));
	register s128 last __asm__("$3");
	register s32 x2 __asm__("$4");
	FLOAT_BITS_ORDERED(x2, cz);
	work.inv[1] = b;
	register s32 y2 __asm__("$2");
	FLOAT_BITS_ORDERED(y2, cy);
	MMI_ASM("pextlw %0, %1, %2" : "=r"(last) : "r"(y2), "r"(x2));
	work.inv[2] = c;
	MMI_ASM("pcpyld %0, %0, %1" : "+r"(a) : "r"(last));
	register s128 lo __asm__("$4");
	MMI_ASM("pextlw %0, %1, %2" : "=r"(lo) : "r"(origin), "r"(c));
	register s128 lo2 __asm__("$2");
	MMI_ASM("pextlw %0, %1, %2" : "=r"(lo2) : "r"(b), "r"(a));
	register s128 hi __asm__("$7");
	MMI_ASM("pextuw %0, %1, %2" : "=r"(hi) : "r"(origin), "r"(c));
	register s128 t0 __asm__("$9");
	MMI_ASM("pcpyld %0, %1, %2" : "=r"(t0) : "r"(lo), "r"(lo2));
	register s128 hi2 __asm__("$3");
	MMI_ASM("pextuw %0, %1, %2" : "=r"(hi2) : "r"(b), "r"(a));
	register s128 col __asm__("vf2");
	VU0_ASM("qmtc2.ni %1, %0" : "=j"(col) : "r"(t0));
	register s128 t1 __asm__("$4");
	MMI_ASM("pcpyud %0, %1, %2" : "=r"(t1) : "r"(lo2), "r"(lo));
	VU0_ASM("vmulax.xyzw ACC, %0, %1x" : : "j"(col), "j"(src));
	register s128 t2 __asm__("$2");
	MMI_ASM("pcpyld %0, %1, %2" : "=r"(t2) : "r"(hi), "r"(hi2));
	VU0_ASM("qmtc2.ni %1, %0" : "=j"(col) : "r"(t1));
	register s128 t3 __asm__("$7");
	MMI_ASM("pcpyud %0, %1, %2" : "=r"(t3) : "r"(hi2), "r"(hi));
	VU0_ASM("vmadday.xyzw ACC, %0, %1y" : : "j"(col), "j"(src));
	work.inv[0] = a;
	VU0_ASM("qmtc2.ni %1, %0" : "=j"(col) : "r"(t2));
	work.matrix[0] = a;
	VU0_ASM("vmaddaz.xyzw ACC, %0, %1z" : : "j"(col), "j"(src));
	work.matrix[1] = b;
	VU0_ASM("qmtc2.ni %1, %0" : "=j"(col) : "r"(t3));
	work.matrix[2] = c;
	VU0_ASM("vmaddw.xyzw %0, %1, %0w" : "+j"(src) : "j"(col));
	work.inv[0] = t0;
	work.output = src;
	work.inv[1] = t1;
	work.inv[2] = t2;
	register float x __asm__("$f12") = work.trig[0];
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
		VU0_OP("vadd.xyz %0, %0, %1" : "+j"(behavior) : "j"(hero->move.taper.v));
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
	register s128 b __asm__("vf1") = m->m_v1.v;
	VU0_OP("vmadday.xyzw ACC, %1, %2y" : "+j"(acc) : "j"(b), "j"(input) : "memory");
	register s128 c __asm__("vf2") = m->m_v2.v;
	register s128 d __asm__("vf1") = m->m_v3.v;
	VU0_OP("vmaddaz.xyzw ACC, %1, %2z" : "+j"(acc) : "j"(c), "j"(input));
	register s128 out __asm__("vf2");
	VU0_OP("vmaddw.xyzw %0, %1, %2w" : "=j"(out) : "j"(d), "j"(input), "j"(acc));
	register s128 raw __asm__("$2");
	VU0_OP("qmfc2.ni %0, %1" : "=r"(raw) : "j"(out));
	register s128 y __asm__("$3");
	MMI_OP("prot3w %0, %1" : "=r"(y) : "r"(raw));
	float yy = vecLowFloatOrdered(y);
	float xx = vecLowFloat(raw);
	saved[0].v = raw;
	float angle = FastArcTan(xx, yy);
	return SubRots(angle, 0.0f, turnDir);
}

GAME_SECTION(PlaySound) s32 PlaySound(Hero *hero, s32 sound, s32 flags)
{
	return sound_MobyPlay(sound, flags, hero->pMoby);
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

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", Warp);

void ScaleMotion(Hero *, float) __asm__("ScaleMotion");
s32 EdgeStop(Hero *, float, float, float) __asm__("EdgeStop");

GAME_SECTION(EdgeStop) s32 EdgeStop(Hero *hero, float lookAhead, float minForwardDist, float lookDown)
{
	vec4 top, bot;
	if (RelativeXYComponent(hero, hero->move.behavior) == 0.0f) return 0;
	if (hero->stickStrength > 0.5f && hero->stateType != HERO_TYPE_ATTACK && !hero->timers.edgeStop && !hero->hotspots.magnetic) return 0;
	if (hero->ground.offGood && hero->state != HERO_STATE_CHARGE) return 0;
	register float zero __asm__("$f21") = 0.0f;
	register s32 raw __asm__("$3");
	FLOAT_BITS_ORDERED(raw, lookAhead);
	register s64 bits __asm__("$2") = raw;
	register s128 move __asm__("vf1") = hero->move.behavior.v;
	register s128 factor __asm__("vf2");
	VU0_OP("qmtc2.ni %1, %0" : "=j"(factor) : "r"(bits));
	VU0_OP("vmulx.xyz %0, %0, %1x" : "+j"(move) : "j"(factor));
	top.v = move;
	if (minForwardDist > zero && RelativeXYComponent(hero, top) < minForwardDist) {
		ScaleRelativeXY(hero, top, top, zero);
		ForwardThrust(hero, top, top, minForwardDist);
	}
	ScaleRelativeZ(hero, top, top, 0.0f);
	s32 screech = 1;
	register vec4 *other __asm__("$16") = &bot;
	register s128 origin __asm__("vf2") = hero->pos.v;
	register s128 end __asm__("vf1") = top.v;
	VU0_OP("vadd.xyz %0, %0, %1" : "+j"(end) : "j"(origin));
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

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", SpawnLavaDeathParts);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", ThrowWrench);

static inline u8 noSnapWindow()
{
	return 0;
}

GAME_SECTION(GetSnapJumpSnapWindow) s32 GetSnapJumpSnapWindow(Hero *hero)
{
	register s32 window __asm__("$16") = 12;
	register s32 dir __asm__("$3") = GetSnapJumpDir(hero);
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
	register s128 v __asm__("vf1") = hero->pos.v;
	register s128 z __asm__("vf2");
	VU0_OP("qmtc2.ni %1, %0" : "=j"(z) : "r"(bits));
	VU0_OP("vaddx.z %0, vf0, %1x" : "+j"(v) : "j"(z));
	hero->pos.v = v;
}

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", JumpOrSnapJumpCheck);

extern const float walkSpeedLimits[2][4] __asm__("PlayerWalkSpeedTable");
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
			register s32 newState __asm__("$4") = hero->subState;
			if (old != newState) {
				register s32 t __asm__("$7") = (s32)hero->pMoby->animSeqT;
				register MobySeq *oldSeq __asm__("$5") = hero->pMoby->pClass->seqs[old + 6];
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
	register s128 move __asm__("$2") = hero->move.actual.v;
	register s128 rot __asm__("$3");
	MMI_ASM("prot3w %0, %1" : "=r"(rot) : "r"(move));
	register float y __asm__("$f13") = vecLowFloatOrdered(rot);
	register float x __asm__("$f12") = vecLowFloatOrdered(move);
	if (FastDiffRots(FastArcTan(x, y), hero->rot.z) > 0.5235988f)
		return 0;

	// Probe three quarters of a collision radius in front of the hero.
	register float heading __asm__("$f0") = hero->rot.z;
	register u64 rise __asm__("$6") = 0x3ef0a3d7;
	register s32 bits __asm__("$3");
	FLOAT_BITS_ORDERED(bits, heading);
	float d = hero->coll.radius;
	register float scale __asm__("$f0") = 0.75f;
	register s128 sc __asm__("vf15");
	VU0_ASM("qmtc2.ni %1, %0" : "=j"(sc) : "r"(bits));
	register s128 pair __asm__("$3");
	VU0_ASM("vcallms %2\n\tqmfc2.i %0, %1" : "=r"(pair), "+j"(sc) : "i"(VU0_SIN_COS));
	register s128 p __asm__("vf2");
	VU0_ASM("lqc2 %0, %1" : "=j"(p) : "m"(hero->pos.v));
	d = d * scale;
	register s128 tmp __asm__("$2");
	MMI_ASM("prot3w %0, %1" : "=r"(tmp) : "r"(pair));
	register float sine __asm__("$f2") = vecLowFloatOrdered(pair);
	register float cosine __asm__("$f3") = vecLowFloatOrdered(tmp);
	top.v = p;
	register s32 fall __asm__("$3") = 0x3f800000;
	register float dy __asm__("$f0") = sine * d;
	register s128 step __asm__("vf3");
	VU0_ASM("qmtc2.ni %1, %0" : "=j"(step) : "r"(rise));
	register float dx __asm__("$f1") = cosine * d;
	register s32 mask __asm__("$6") = 2;
	register MobyInstance *m __asm__("$7") = hero->pMoby;
	register s32 yb __asm__("$9");
	FLOAT_BITS_ORDERED(yb, dy);
	register s32 xb __asm__("$8");
	FLOAT_BITS_ORDERED(xb, dx);
	MMI_ASM("pextlw %0, %1, %2" : "=r"(tmp) : "r"(yb), "r"(xb));
	trig[0] = sine;
	MMI_ASM("pcpyld %0, $0, %0" : "+r"(tmp));
	trig[1] = cosine;

	// Cast from 0.47 above the probe point to 1.0 below it.
	register s128 hi __asm__("vf1");
	VU0_ASM("qmtc2.ni %1, %0" : "=j"(hi) : "r"(tmp));
	register vec4 *a __asm__("$4") = &top;
	VU0_ASM("vadd.xy %0, %0, %1" : "+j"(p) : "j"(hi));
	register vec4 *b __asm__("$5") = &bot;
	VU0_ASM("vmove.xyzw %0, %1" : "=j"(hi) : "j"(p));
	register s32 flags __asm__("$8") = 0;
	VU0_ASM("vaddx.z %0, %0, %1x" : "+j"(hi) : "j"(step));
	top.v = p;
	bot.v = p;
	VU0_ASM("qmtc2.ni %1, %0" : "=j"(step) : "r"(fall));
	VU0_OP("vsubx.z %0, %0, %1x" : "+j"(p) : "j"(step));
	top.v = hi;
	bot.v = p;

	if (CollLine_Fix(a, b, mask, m, flags)) {
		register volatile vec4f *ip __asm__("$2") = (vec4f *)&CollOutput.ip;
		register float dz __asm__("$f2") = ((vec4f *)&hero->pos)->z;
		float limit = 0.37f;
		register float hz __asm__("$f0") = ip->z;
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
	register s128 pos __asm__("vf3") = initial->pos.v;
	register s128 sum __asm__("vf2");
	VU0_OP("vmaxw.xyzw %0, vf0, vf0w" : "=j"(sum));
	register s128 delta __asm__("vf1") = hero->pos.v;
	VU0_OP("vsub.xyz %0, %0, %1" : "+j"(delta) : "j"(pos));
	VU0_OP("vmul.xyzw %0, %0, %0" : "+j"(delta));
	s128 accLength;
	VU0_OP("vadday.x ACC, %1, %1y" : "=j"(accLength) : "j"(delta));
	VU0_ASM("vmaddz.x %0, %0, %1z" : "+j"(sum) : "j"(delta), "j"(accLength));
	VU0_ASM("vsqrt Q, %0x" : : "j"(sum));
	square.v = sum;
	VU0_ASM("vwaitq\n\tvaddq.x %0, vf0, Q" : "=j"(delta));
	register float limit __asm__("$f1") = 30.0f; float dist;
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

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", PredictLand);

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

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", RelativeZAngle);

GAME_SECTION(AddGravity) void AddGravity(Hero *hero, vec4 &result, vec4 &vector, float gravity)
{
	s128 work[2];
	vec4 vGrav[2];
	vec4 ret[2];
	s32 mode = hero->gravityType;
	switch (mode) {
	case 0: {
		register s128 v __asm__("vf1") = vector.v;
		register s128 r __asm__("vf2") = result.v;
		register float raw __asm__("$3");
		FLOAT_BITS_ORDERED(raw, gravity);
		VU0_ASM("vmove.z %0, %1" : "+j"(r) : "j"(v));
		register long bits __asm__("$2") = *(s32 *)&raw;
		result.v = r;
		VU0_ASM("qmtc2.ni %1, %0" : "=j"(v) : "r"(bits) : "memory");
		VU0_ASM("vsubx.z %0, %0, %1x" : "+j"(r) : "j"(v));
		result.v = r;
		break;
	}
	case 1: {
		register s128 axis __asm__("vf4") = hero->ground.normal.v;
		register s32 bits __asm__("$2");
		FLOAT_BITS_ORDERED(bits, -gravity);
		register s128 sum __asm__("vf1");
		VU0_ASM("vmaxw.xyzw %0, vf0, vf0w" : "=j"(sum));
		register s128 factor __asm__("vf3");
		VU0_ASM("qmtc2.ni %1, %0" : "=j"(factor) : "r"(bits));
		ret[0].v = axis;
		register s128 sq __asm__("vf2");
		VU0_ASM("vmul.xyzw %0, %1, %1" : "=j"(sq) : "j"(axis) : "memory");
		s128 acc;
		VU0_OP("vadday.x ACC, %1, %1y" : "=j"(acc) : "j"(sq));
		VU0_ASM("vmaddz.x %0, %0, %1z" : "+j"(sum) : "j"(sq), "j"(acc));
		VU0_ASM("vrsqrt Q, %1x, %0x" : : "j"(sum), "j"(factor));
		s64 len;
		VU0_ASM("qmfc2.ni %0, %1" : "=r"(len) : "j"(sum));
		work[0] = sum;
		if (len) {
			VU0_ASM("vwaitq\n\tvmulq.xyz %0, %0, Q" : "+j"(axis));
			ret[0].v = axis;
		} else {
			register s128 zero __asm__("vf2") = ((volatile vec4 &)ret[0]).v;
			VU0_ASM("vsub.xyz %0, vf0, vf0" : "+j"(zero));
			ret[0].v = zero;
		}
		ScaleRelativeXY(hero, vGrav[0], vector, 0.0f);
		ScaleRelativeZ(hero, result, result, 0.0f);
		register s128 r __asm__("vf1") = result.v;
		register s128 z __asm__("vf2") = vGrav[0].v;
		VU0_OP("vadd.xyz %0, %0, %1" : "+j"(r) : "j"(z));
		((volatile vec4 &)result).v = r;
		register s128 delta __asm__("vf5") = ((volatile vec4 &)ret[0]).v;
		VU0_OP("vadd.xyz %0, %0, %1" : "+j"(r) : "j"(delta));
		result.v = r;
		break;
	}
	case 2: {
		register s128 axis __asm__("vf4") = hero->ground.gravity.v;
		register s32 bits __asm__("$2");
		FLOAT_BITS_ORDERED(bits, gravity);
		register s128 sum __asm__("vf1");
		VU0_ASM("vmaxw.xyzw %0, vf0, vf0w" : "=j"(sum));
		register s128 factor __asm__("vf3");
		VU0_ASM("qmtc2.ni %1, %0" : "=j"(factor) : "r"(bits));
		ret[1].v = axis;
		register s128 sq __asm__("vf2");
		VU0_ASM("vmul.xyzw %0, %1, %1" : "=j"(sq) : "j"(axis) : "memory");
		s128 acc;
		VU0_OP("vadday.x ACC, %1, %1y" : "=j"(acc) : "j"(sq));
		VU0_ASM("vmaddz.x %0, %0, %1z" : "+j"(sum) : "j"(sq), "j"(acc));
		VU0_ASM("vrsqrt Q, %1x, %0x" : : "j"(sum), "j"(factor));
		s64 len;
		VU0_ASM("qmfc2.ni %0, %1" : "=r"(len) : "j"(sum));
		work[0] = sum;
		if (len) {
			VU0_ASM("vwaitq\n\tvmulq.xyz %0, %0, Q" : "+j"(axis));
			ret[1].v = axis;
		} else {
			register s128 zero __asm__("vf6") = ret[1].v;
			VU0_ASM("vsub.xyz %0, vf0, vf0" : "+j"(zero));
			ret[1].v = zero;
		}
		ScaleRelativeXY(hero, vGrav[1], vector, 0.0f);
		ScaleRelativeZ(hero, result, result, 0.0f);
		register s128 r __asm__("vf1") = result.v;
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

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", GetHeroRelativePolarVector);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", ForwardThrust);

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
	register s32 mode __asm__("$2") = hero->gravityType;
	register float value __asm__("$5") = magnitude;
	switch (mode) {
	case 0: {
		register s128 v __asm__("vf1") = vector.v;
		register float word __asm__("$2") = value;
		register s128 u __asm__("vf2");
		VU0_OP("qmtc2.ni %1, %0" : "=j"(u) : "r"(word));
		dst->v = v;
		VU0_OP("vaddx.z %0, %0, %1x" : "+j"(v) : "j"(u));
		dst->v = v;
		break;
	}
	case 1:
	case 2: {
		register MobyInstance *m __asm__("$3") = ((volatile Hero *)hero)->pMoby;
		register float word __asm__("$2") = value;
		register s128 mag __asm__("vf4");
		// Keep the magnitude in $2 through the delay slot scheduling pass.
		VU0_ASM("qmtc2.ni %1, %0" : "=j"(mag) : "e"(word));

		// Rotate the vertical offset into world space using the moby orientation.
		register s32 wideZero __asm__("$10") = 0;
		register float rx __asm__("$f0") = m->rot.x;
		register s128 up __asm__("vf2");
		VU0_ASM("qmtc2.ni $0, %0" : "=j"(up));
		register s32 raw __asm__("$5");
		FLOAT_BITS_ORDERED(raw, rx);
		register s128 src __asm__("vf3") = vector.v;
		register s128 sc __asm__("vf15");
		VU0_ASM("qmtc2.ni %1, %0" : "=j"(sc) : "r"(raw));
		register vec4f *rot __asm__("$3") = &m->rot;
		register s128 pair __asm__("$5");
		VU0_ASM("vcallms %2\n\tqmfc2.i %0, %1" : "=r"(pair), "+j"(sc) : "i"(VU0_SIN_COS));
		VU0_ASM("vaddx.z %0, vf0, %1x" : "+j"(up) : "j"(mag));
		register s128 tmp __asm__("$2");
		MMI_ASM("prot3w %0, %1" : "=r"(tmp) : "r"(pair));
		register float sx __asm__("$f9") = vecLowFloatOrdered(pair);
		register float cx __asm__("$f6") = vecLowFloatOrdered(tmp);
		work.trig[0] = sx;
		work.trig[1] = cx;

		register float ry __asm__("$f0") = rot->y;
		FLOAT_BITS_ORDERED(raw, ry);
		VU0_ASM("qmtc2.ni %1, %0" : "=j"(sc) : "r"(raw));
		VU0_ASM("vcallms %2\n\tqmfc2.i %0, %1" : "=r"(pair), "+j"(sc) : "i"(VU0_SIN_COS));
		register float sy __asm__("$f0");
		MMI_ASM("prot3w %0, %2\n\tmtc1 %2, %1" : "=&r"(tmp), "=f"(sy) : "r"(pair));
		register float cy __asm__("$f3") = vecLowFloat(tmp);
		work.trig[0] = sy;
		work.trig[1] = cy;

		register float sxsy __asm__("$f5") = sx * sy;
		register float cxsy __asm__("$f8") = cx * sy;
		register s32 zero __asm__("$5") = 0;
		register float rz __asm__("$f1") = rot->z;
		sy = -sy;
		register s32 rb __asm__("$4");
		FLOAT_BITS_REG(rb, rz);
		register float cz2 __asm__("$f4") = cx * cy;
		register float cz1 __asm__("$f1") = cy * sx;
		VU0_ASM("qmtc2.ni %1, %0" : "=j"(sc) : "r"(rb));
		register s32 pz __asm__("$7");
		FLOAT_BITS_ORDERED(pz, sy);
		register s128 tail __asm__("$4");
		VU0_ASM("vcallms %2\n\tqmfc2.i %0, %1" : "=r"(tail), "+j"(sc) : "i"(VU0_SIN_COS));

		register s128 a __asm__("$6");
		MMI_ASM("pextlw %0, %1, %2" : "=r"(a) : "r"(zero), "r"(pz));
		register float sz __asm__("$f7") = vecLowFloat(tail);
		MMI_ASM("prot3w %0, %1" : "=r"(tmp) : "r"(tail));
		register s32 z1 __asm__("$8");
		FLOAT_BITS_ORDERED(z1, cz1);
		register float cz __asm__("$f0") = vecLowFloat(tmp);
		register float m11 __asm__("$f11") = sxsy * sz;
		register float m10 __asm__("$f10") = cx * sz;
		work.trig[1] = cz;
		register float m21 __asm__("$f1") = cxsy * sz;
		register s128 b __asm__("$5");
		MMI_ASM("pextlw %0, %1, %2" : "=r"(b) : "r"(zero), "r"(z1));
		register float neg __asm__("$f2") = -cz;
		VU0_ASM("sqc2 vf0, %0" : "=m"(work.matrix[3]));
		sxsy = cz * sxsy;
		work.trig[0] = sz;
		cx = cx * cz;
		cxsy = cxsy * cz;
		register s128 last __asm__("vf1") = work.matrix[3];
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
		MMI_ASM("pextlw %0, %1, %2" : "=r"(tmp) : "r"(y0), "r"(x0));
		cx = cx + m11;
		MMI_ASM("pcpyld %0, %0, %1" : "+r"(a) : "r"(tmp));
		sx = sx * sz;
		VU0_ASM("qmtc2.ni %1, %0" : "=j"(mag) : "r"(a));
		register s32 x1 __asm__("$10");
		FLOAT_BITS_ORDERED(x1, sxsy);

		VU0_ASM("vmulax.xyzw ACC, %0, %1x" : : "j"(mag), "j"(up));
		register s32 y1 __asm__("$2");
		FLOAT_BITS_ORDERED(y1, cx);
		cxsy = cxsy + sx;
		register s128 second __asm__("$3");
		MMI_ASM("pextlw %0, %1, %2" : "=r"(second) : "r"(y1), "r"(x1));
		neg = neg + m21;
		MMI_ASM("pcpyld %0, %0, %1" : "+r"(b) : "r"(second));
		VU0_ASM("qmtc2.ni %1, %0" : "=j"(mag) : "r"(b));
		work.matrix[0] = a;
		register s32 x2 __asm__("$10");
		FLOAT_BITS_ORDERED(x2, cxsy);
		VU0_ASM("vmadday.xyzw ACC, %0, %1y" : : "j"(mag), "j"(up));
		register s32 y2 __asm__("$3");
		FLOAT_BITS_ORDERED(y2, neg);
		MMI_ASM("pextlw %0, %1, %2" : "=r"(tmp) : "r"(y2), "r"(x2));
		work.matrix[1] = b;
		MMI_ASM("pcpyld %0, %0, %1" : "+r"(c) : "r"(tmp));
		VU0_ASM("qmtc2.ni %1, %0" : "=j"(mag) : "r"(c));
		work.matrix[2] = c;
		VU0_ASM("vmaddaz.xyzw ACC, %0, %1z" : : "j"(mag), "j"(up));
		VU0_ASM("vmaddw.xyzw %0, %0, %1w" : "+j"(last) : "j"(up));
		VU0_OP("vadd.xyz %0, %0, %1" : "+j"(src) : "j"(last));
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
		register s128 v __asm__("vf1") = vector.v;
		register s32 zero __asm__("$2") = fastZero();
		register s128 z __asm__("vf2");
		VU0_ASM("qmtc2.ni %1, %0" : "=j"(z) : "r"(zero));
		result.v = v;
		VU0_ASM("vaddx.z %0, vf0, %1x" : "+j"(v) : "j"(z) : "memory");
		result.v = v;
		break;
	}
	case 1: {
		// Normalize the ground normal before removing the component along it.
		register s128 n __asm__("vf2") = hero->ground.normal.v;
		register s128 sum __asm__("vf1");
		VU0_ASM("vmaxw.xyzw %0, vf0, vf0w" : "=j"(sum));
		register s128 sq __asm__("vf3");
		VU0_ASM("vmul.xyzw %0, %1, %1" : "=j"(sq) : "j"(n));
		register s128 one __asm__("vf4");
		VU0_ASM("vmove.xyzw %0, %1\n\tvadday.x ACC, %2, %2y" : "=j"(one) : "j"(sum), "j"(sq));
		register vec4 *p __asm__("$3") = &normal;
		VU0_ASM("vmaddz.x %0, %0, %1z" : "+j"(sum) : "j"(sq));
		normal.v = n;
		register s32 len __asm__("$2");
		VU0_ASM("qmfc2.ni %0, %1" : "=r"(len) : "j"(sum));
		tmp[0].v = sum;
		VU0_ASM("vrsqrt Q, vf0w, %0x" : : "j"(sum));
		if (len) {
			VU0_ASM("vwaitq" : : : "memory");
			register s128 unit __asm__("vf1") = p->v;
			VU0_ASM("vmulq.xyz %0, %0, Q" : "+j"(unit));
			p->v = unit;
		} else {
			register s128 zero __asm__("vf1");
			VU0_ASM("vsub.xyz %0, vf0, vf0" : "=j"(zero));
			tmp[1].v = zero;
			normal.v = zero;
		}
		register s128 v __asm__("vf3") = vector.v;
		register s128 axis __asm__("vf2") = normal.v;
		register s128 dot __asm__("vf1");
		VU0_ASM("vmul.xyzw %0, %1, %2" : "=j"(dot) : "j"(axis), "j"(v));
		VU0_ASM("vadday.x ACC, %0, %0y\n\tvmaddz.x %0, %1, %0z" : "+j"(dot) : "j"(one));
		register s128 raw __asm__("$2");
		VU0_ASM("qmfc2.ni %0, %1" : "=r"(raw) : "j"(dot));
		register float scale __asm__("$f0") = vecLowFloatOrdered(raw);
		tmp[0].v = dot;
		register float bits __asm__("$3");
		FLOAT_BITS_ORDERED(bits, scale);
		register long factor __asm__("$2") = *(s32 *)&bits;
		VU0_ASM("qmtc2.ni %1, %0" : "=j"(dot) : "r"(factor));
		VU0_ASM("vmulx.xyz %0, %0, %1x" : "+j"(axis) : "j"(dot));
		VU0_ASM("vsub.xyz %0, %0, %1" : "+j"(v) : "j"(axis));
		result.v = v;
		break;
	}
	case 2: {
		// The gravity vector already supplies the projection axis.
		register s128 axis __asm__("vf4") = hero->ground.gravity.v;
		register s128 dot __asm__("vf1");
		VU0_ASM("vmaxw.xyzw %0, vf0, vf0w" : "=j"(dot));
		register s128 v __asm__("vf3") = vector.v;
		register s128 prod __asm__("vf2");
		VU0_ASM("vmul.xyzw %0, %1, %2" : "=j"(prod) : "j"(axis), "j"(v));
		VU0_ASM("vadday.x ACC, %1, %1y\n\tvmaddz.x %0, %0, %1z" : "+j"(dot) : "j"(prod));
		register s128 raw __asm__("$2");
		VU0_ASM("qmfc2.ni %0, %1" : "=r"(raw) : "j"(dot));
		register float scale __asm__("$f0") = vecLowFloatOrdered(raw);
		tmp[0].v = dot;
		register float bits __asm__("$3");
		FLOAT_BITS_ORDERED(bits, scale);
		register long factor __asm__("$2") = *(s32 *)&bits;
		VU0_ASM("qmtc2.ni %1, %0" : "=j"(dot) : "r"(factor));
		VU0_ASM("vmulx.xyz %0, %0, %1x" : "+j"(axis) : "j"(dot));
		VU0_ASM("vsub.xyz %0, %0, %1" : "+j"(v) : "j"(axis));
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
		VU0_ASM("vmul.xyzw %0, %0, %0" : "+j"(len));
		VU0_ASM("vaddy.x %0, %0, %0y" : "+j"(len));
		VU0_ASM("vsqrt Q, %0x" : : "j"(len));
		work.output = len;
		VU0_ASM("vwaitq" : : "m"(work.output));
		goto finish;
	}
	case 1:
	case 2: {
		// Build the inverse rotation and measure XY in the local gravity frame.
		register s32 wideZero __asm__("$9") = 0;
		register MobyInstance *m __asm__("$3") = hero->pMoby;
		register s128 src __asm__("vf2") = ({ vectorAddress_t u; u.bits = arg; u.ptr; })->v;
		register float rx __asm__("$f0") = m->rot.x;
		register s128 origin __asm__("$5");
		VU0_ASM("qmfc2.ni %0, vf0" : "=r"(origin));
		register s32 raw __asm__("$6");
		FLOAT_BITS_ORDERED(raw, rx);
		register s128 sc __asm__("vf15");
		register vec4f *rot __asm__("$3") = &m->rot;
		VU0_ASM("qmtc2.ni %1, %0" : "=j"(sc) : "r"(raw));
		register s128 pair __asm__("$6");
		VU0_ASM("vcallms %2\n\tqmfc2.i %0, %1" : "=r"(pair), "+j"(sc) : "i"(VU0_SIN_COS));
		register s128 tmp __asm__("$2");
		MMI_ASM("prot3w %0, %1" : "=r"(tmp) : "r"(pair));
		register float sx __asm__("$f9") = vecLowFloatOrdered(pair);
		register float cx __asm__("$f4") = vecLowFloatOrdered(tmp);
		work.trig[0] = sx;
		work.trig[1] = cx;

		register float ry __asm__("$f0") = rot->y;
		FLOAT_BITS_ORDERED(raw, ry);
		VU0_ASM("qmtc2.ni %1, %0" : "=j"(sc) : "r"(raw));
		VU0_ASM("vcallms %2\n\tqmfc2.i %0, %1" : "=r"(pair), "+j"(sc) : "i"(VU0_SIN_COS));
		float sy;
		MMI_ASM("prot3w %0, %2\n\tmtc1 %2, %1" : "=&r"(tmp), "=f"(sy) : "r"(pair));
		register float cy __asm__("$f6") = vecLowFloat(tmp);
		work.trig[0] = sy;
		work.trig[1] = cy;

		register float sxsy __asm__("$f3") = sx * sy;
		register float cxsy __asm__("$f5") = cx * sy;
		register s32 zero __asm__("$2") = 0;
		register float rz __asm__("$f1") = rot->z;
		sy = -sy;
		register s32 rb __asm__("$6");
		FLOAT_BITS_ORDERED(rb, rz);
		register float cz1 __asm__("$f2") = cy * sx;
		VU0_ASM("qmtc2.ni %1, %0" : "=j"(sc) : "r"(rb));
		register s32 pz __asm__("$7");
		register float cz2 __asm__("$f7") = cx * cy;
		FLOAT_BITS_ORDERED(pz, sy);
		register s128 tail __asm__("$6");
		VU0_ASM("vcallms %2\n\tqmfc2.i %0, %1" : "=r"(tail), "+j"(sc) : "i"(VU0_SIN_COS));

		register s128 a __asm__("$8");
		MMI_ASM("pextlw %0, %1, %2" : "=r"(a) : "r"(zero), "r"(pz));
		register float sz __asm__("$f8") = vecLowFloat(tail);
		MMI_ASM("prot3w %0, %1" : "=r"(tmp) : "r"(tail));
		register s32 z1 __asm__("$10");
		FLOAT_BITS_ORDERED(z1, cz1);
		register float cz __asm__("$f0") = vecLowFloat(tmp);

		register float m11 __asm__("$f10") = sxsy * sz;
		register float neg __asm__("$f1") = -cz;
		register s128 b __asm__("$7");
		MMI_ASM("pextlw %0, %1, %2" : "=r"(b) : "r"(wideZero), "r"(z1));
		register float m10 __asm__("$f2") = cx * sz;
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
		MMI_ASM("pextlw %0, %1, %2" : "=r"(c) : "r"(wideZero), "r"(z2));
		cxsy = cxsy + sx;
		neg = neg + m21;
		register s32 y0 __asm__("$9");
		FLOAT_BITS_ORDERED(y0, cx);
		register s32 x0 __asm__("$10");
		FLOAT_BITS_ORDERED(x0, sxsy);
		MMI_ASM("pextlw %0, %1, %2" : "=r"(tmp) : "r"(y0), "r"(x0));
		cz = cy * cz;
		MMI_ASM("pcpyld %0, %0, %1" : "+r"(b) : "r"(tmp));
		register s32 y1 __asm__("$9");
		FLOAT_BITS_ORDERED(y1, neg);
		register s32 x1 __asm__("$10");
		FLOAT_BITS_ORDERED(x1, cxsy);
		cy = cy * sz;
		MMI_ASM("pextlw %0, %1, %2" : "=r"(tmp) : "r"(y1), "r"(x1));
		MMI_ASM("pcpyld %0, %0, %1" : "+r"(c) : "r"(tmp));
		register s128 last __asm__("$3");
		register s32 x2 __asm__("$4");
		FLOAT_BITS_ORDERED(x2, cz);
		work.inv[1] = b;
		register s32 y2 __asm__("$2");
		FLOAT_BITS_ORDERED(y2, cy);
		MMI_ASM("pextlw %0, %1, %2" : "=r"(last) : "r"(y2), "r"(x2));
		work.inv[2] = c;
		MMI_ASM("pcpyld %0, %0, %1" : "+r"(a) : "r"(last));
		register s128 lo __asm__("$4");
		MMI_ASM("pextlw %0, %1, %2" : "=r"(lo) : "r"(origin), "r"(c));
		register s128 lo2 __asm__("$2");
		MMI_ASM("pextlw %0, %1, %2" : "=r"(lo2) : "r"(b), "r"(a));
		register s128 hi __asm__("$5");
		MMI_ASM("pextuw %0, %1, %2" : "=r"(hi) : "r"(origin), "r"(c));
		register s128 t0 __asm__("$9");
		MMI_ASM("pcpyld %0, %1, %2" : "=r"(t0) : "r"(lo), "r"(lo2));
		register s128 hi2 __asm__("$3");
		MMI_ASM("pextuw %0, %1, %2" : "=r"(hi2) : "r"(b), "r"(a));
		register s128 col __asm__("vf1");
		VU0_ASM("qmtc2.ni %1, %0" : "=j"(col) : "r"(t0));
		register s128 t1 __asm__("$4");
		MMI_ASM("pcpyud %0, %1, %2" : "=r"(t1) : "r"(lo2), "r"(lo));
		VU0_ASM("vmulax.xyzw ACC, %0, %1x" : : "j"(col), "j"(src));
		register s128 t2 __asm__("$2");
		MMI_ASM("pcpyld %0, %1, %2" : "=r"(t2) : "r"(hi), "r"(hi2));
		VU0_ASM("qmtc2.ni %1, %0" : "=j"(col) : "r"(t1));
		register s128 t3 __asm__("$5");
		MMI_ASM("pcpyud %0, %1, %2" : "=r"(t3) : "r"(hi2), "r"(hi));
		VU0_ASM("vmadday.xyzw ACC, %0, %1y" : : "j"(col), "j"(src));
		work.inv[0] = a;
		VU0_ASM("qmtc2.ni %1, %0" : "=j"(col) : "r"(t2));
		work.matrix[0] = a;
		VU0_ASM("vmaddaz.xyzw ACC, %0, %1z" : : "j"(col), "j"(src));
		work.matrix[1] = b;
		VU0_ASM("qmtc2.ni %1, %0" : "=j"(col) : "r"(t3));
		work.matrix[2] = c;
		VU0_ASM("vmaddw.xyzw %0, %1, %0w" : "+j"(src) : "j"(col));
		work.inv[0] = t0;
		VU0_ASM("vmul.xyzw %0, %1, %1" : "=j"(len) : "j"(src));
		work.output = src;
		VU0_ASM("vaddy.x %0, %0, %0y" : "+j"(len));
		work.inv[1] = t1;
		VU0_ASM("vsqrt Q, %0x" : : "j"(len));
		work.inv[2] = t2;
		work.inv[3] = t3;
		work.output = len;
		VU0_ASM("vwaitq" : : "m"(work.output));
	}
finish:
	{
		VU0_ASM("vaddq.x %0, vf0, Q" : "=j"(len));
		register s128 bits __asm__("$2");
		VU0_ASM("qmfc2.ni %0, %1" : "=r"(bits) : "j"(len));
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
		register s128 input __asm__("vf3") = v.v;
		register s128 a __asm__("vf1") = hero->invMtx.m_v0.v;
		s128 acc;
		VU0_OP("vmulax.xyzw ACC, %1, %2x" : "=j"(acc) : "j"(a), "j"(input) : "memory");
		register s128 b __asm__("vf2") = m->m_v1.v;
		register s128 c __asm__("vf1") = m->m_v2.v;
		VU0_OP("vmadday.xyzw ACC, %1, %2y" : "+j"(acc) : "j"(b), "j"(input));
		VU0_OP("vmaddaz.xyzw ACC, %1, %2z" : "+j"(acc) : "j"(c), "j"(input));
		register s128 out __asm__("vf1");
		VU0_OP("vmaddw.xyzw %0, vf0, %1w" : "=j"(out) : "j"(input), "j"(acc));

		register s128 raw __asm__("$2");
		VU0_OP("qmfc2.ni %0, %1" : "=r"(raw) : "j"(out));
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
		register s128 p __asm__("vf1") = v.v;
		register long bits __asm__("$2") = ({ union { s32 i; float f; } u; u.f = raw; u.i; });
		register s128 factor __asm__("vf2");
		VU0_ASM("qmtc2.ni %1, %0" : "=j"(factor) : "r"(bits));
		out.v = p;
		VU0_ASM("vaddx.z %0, vf0, %1x" : "+j"(p) : "j"(factor) : "memory");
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
		VU0_OP("lqc2 %0, 0x10(%1)" : "=j"(b2) : "r"(m2), "m"(m2->m_v1.v));
		s128 acc2;
		VU0_ASM("vmulax.xyzw ACC, %1, %2x" : "=j"(acc2) : "j"(a2), "j"(input) : "memory");
		register s128 c2 __asm__("vf4");
		VU0_ASM("lqc2 %0, 0x20(%1)" : "=j"(c2) : "r"(m2), "m"(m2->m_v2.v));
		VU0_ASM("vmadday.xyzw ACC, %1, %2y" : "+j"(acc2) : "j"(b2), "j"(input) : "memory");
		register s128 d2 __asm__("vf2");
		VU0_ASM("lqc2 %0, 0x30(%1)" : "=j"(d2) : "r"(m2), "m"(m2->m_v3.v));
		VU0_ASM("vmaddaz.xyzw ACC, %1, %2z" : "+j"(acc2) : "j"(c2), "j"(input));
		VU0_ASM("vmaddw.xyzw %0, %0, %1w" : "+j"(d2) : "j"(input), "j"(acc2));

		register s128 factor __asm__("vf1");
		VU0_ASM("qmtc2.ni %1, %0" : "=j"(factor) : "r"(bits));
		register s128 changed __asm__("vf3") = d2;
		register mtx4 *m1 __asm__("$2") = &hero->mtx;
		VU0_ASM("vaddx.z %0, vf0, %1x" : "+j"(changed) : "j"(factor));
		saved[0].v = d2;
		out.v = changed;

		register s128 a1 __asm__("vf1");
		VU0_ASM("lqc2 %0, %1" : "=j"(a1) : "m"(hero->mtx.m_v0.v));
		register s128 b1 __asm__("vf2");
		VU0_ASM("lqc2 %0, 0x10(%1)" : "=j"(b1) : "r"(m1), "m"(m1->m_v1.v));
		s128 acc1;
		VU0_ASM("vmulax.xyzw ACC, %1, %2x" : "=j"(acc1) : "j"(a1), "j"(changed) : "memory");
		register s128 c1 __asm__("vf4");
		VU0_ASM("lqc2 %0, 0x20(%1)" : "=j"(c1) : "r"(m1), "m"(m1->m_v2.v));
		VU0_ASM("vmadday.xyzw ACC, %1, %2y" : "+j"(acc1) : "j"(b1), "j"(changed) : "memory");
		register s128 d1 __asm__("vf1");
		VU0_ASM("lqc2 %0, 0x30(%1)" : "=j"(d1) : "r"(m1), "m"(m1->m_v3.v));
		VU0_ASM("vmaddaz.xyzw ACC, %1, %2z" : "+j"(acc1) : "j"(c1), "j"(changed));
		VU0_ASM("vmaddw.xyzw %0, %0, %1w" : "+j"(d1) : "j"(changed), "j"(acc1));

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
		register s128 src __asm__("vf3") = v.v;
		register s32 bits __asm__("$2");
		FLOAT_BITS_ORDERED(bits, scale);
		register s128 factor __asm__("vf2");
		VU0_ASM("qmtc2.ni %1, %0" : "=j"(factor) : "r"(bits));
		register s128 changed __asm__("vf4");
		VU0_ASM("vmove.xyzw %0, %1" : "=j"(changed) : "j"(src));
		register s128 sq __asm__("vf1");
		VU0_ASM("vmul.xyzw %0, %1, %1" : "=j"(sq) : "j"(changed));
		VU0_ASM("vaddy.x %0, %0, %0y" : "+j"(sq));
		VU0_ASM("vrsqrt Q, %0x, %1x" : : "j"(factor), "j"(sq));
		register s64 len __asm__("$2");
		VU0_ASM("qmfc2.ni %0, %1" : "=r"(len) : "j"(sq));
		saved[0].v = sq;
		if (len) {
			VU0_ASM("vwaitq" : : : "memory");
			VU0_ASM("vmove.xyzw %0, %1" : "=j"(changed) : "j"(src));
			VU0_ASM("vmulq.xy %0, %0, Q" : "+j"(changed));
			out.v = changed;
		} else {
			VU0_ASM("vsub.xy %0, vf0, vf0" : "+j"(changed));
			out.v = changed;
		}
		break;
	}
	case 1:
	case 2: {
		register s128 input __asm__("vf3") = v.v;
		register s32 bits __asm__("$3");
		// Measure the horizontal component in the hero's local frame.
		register mtx4 *m2 __asm__("$2") = &hero->invMtx;
		register s128 a2 __asm__("vf2");
		VU0_ASM("lqc2 %0, %1" : "=j"(a2) : "m"(hero->invMtx.m_v0.v));
		FLOAT_BITS_ORDERED(bits, scale);
		register s128 b2 __asm__("vf1");
		VU0_ASM("lqc2 %0, 0x10(%1)" : "=j"(b2) : "r"(m2), "m"(m2->m_v1.v));
		s128 acc2;
		VU0_ASM("vmulax.xyzw ACC, %1, %2x" : "=j"(acc2) : "j"(a2), "j"(input) : "memory");
		register s128 c2 __asm__("vf4");
		VU0_ASM("lqc2 %0, 0x20(%1)" : "=j"(c2) : "r"(m2), "m"(m2->m_v2.v));
		VU0_ASM("vmadday.xyzw ACC, %1, %2y" : "+j"(acc2) : "j"(b2), "j"(input) : "memory");
		register s128 d2 __asm__("vf2");
		VU0_ASM("lqc2 %0, 0x30(%1)" : "=j"(d2) : "r"(m2), "m"(m2->m_v3.v));
		VU0_ASM("vmaddaz.xyzw ACC, %1, %2z" : "+j"(acc2) : "j"(c2), "j"(input));
		VU0_ASM("vmaddw.xyzw %0, %0, %1w" : "+j"(d2) : "j"(input), "j"(acc2));

		register s128 factor __asm__("vf4");
		VU0_ASM("qmtc2.ni %1, %0" : "=j"(factor) : "r"(bits));
		register s128 src __asm__("vf3");
		VU0_ASM("vmove.xyzw %0, %1" : "=j"(src) : "j"(d2));
		saved[0].v = d2;
		register s128 changed __asm__("vf5");
		VU0_ASM("vmove.xyzw %0, %1" : "=j"(changed) : "j"(src));
		register s128 sq __asm__("vf1");
		VU0_ASM("vmul.xyzw %0, %1, %1" : "=j"(sq) : "j"(changed));
		out.v = d2;
		VU0_ASM("vaddy.x %0, %0, %0y" : "+j"(sq));
		VU0_ASM("vrsqrt Q, %0x, %1x" : : "j"(factor), "j"(sq));
		register s64 len __asm__("$2");
		VU0_ASM("qmfc2.ni %0, %1" : "=r"(len) : "j"(sq));
		saved[0].v = sq;
		if (len) {
			VU0_ASM("vwaitq" : : : "memory");
			VU0_ASM("vmove.xyzw %0, %1" : "=j"(changed) : "j"(src));
			VU0_ASM("vmulq.xy %0, %0, Q" : "+j"(changed));
			out.v = changed;
		} else {
			VU0_ASM("vsub.xy %0, vf0, vf0" : "+j"(changed));
			out.v = changed;
		}

		// Return the scaled vector to world space.
		mtx4 *m1 = &hero->mtx;
		register s128 a1 __asm__("vf1") = hero->mtx.m_v0.v;
		register s128 b1 __asm__("vf2") = m1->m_v1.v;
		s128 acc1;
		VU0_ASM("vmulax.xyzw ACC, %1, %2x" : "=j"(acc1) : "j"(a1), "j"(changed) : "memory");
		register s128 c1 __asm__("vf3") = m1->m_v2.v;
		VU0_ASM("vmadday.xyzw ACC, %1, %2y" : "+j"(acc1) : "j"(b1), "j"(changed) : "memory");
		register s128 d1 __asm__("vf1") = m1->m_v3.v;
		VU0_ASM("vmaddaz.xyzw ACC, %1, %2z" : "+j"(acc1) : "j"(c1), "j"(changed));
		VU0_ASM("vmaddw.xyzw %0, %0, %1w" : "+j"(d1) : "j"(changed), "j"(acc1));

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
		register s128 p __asm__("vf1") = v.v;
		register long bits __asm__("$2") = ({ union { s32 i; float f; } u; u.f = raw; u.i; });
		register s128 factor __asm__("vf2");
		VU0_ASM("qmtc2.ni %1, %0" : "=j"(factor) : "r"(bits));
		out.v = p;
		VU0_ASM("vmulx.z %0, %0, %1x" : "+j"(p) : "j"(factor) : "memory");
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
		VU0_OP("lqc2 %0, 0x10(%1)" : "=j"(b2) : "r"(m2), "m"(m2->m_v1.v));
		s128 acc2;
		VU0_ASM("vmulax.xyzw ACC, %1, %2x" : "=j"(acc2) : "j"(a2), "j"(input) : "memory");
		register s128 c2 __asm__("vf4");
		VU0_ASM("lqc2 %0, 0x20(%1)" : "=j"(c2) : "r"(m2), "m"(m2->m_v2.v));
		VU0_ASM("vmadday.xyzw ACC, %1, %2y" : "+j"(acc2) : "j"(b2), "j"(input) : "memory");
		register s128 d2 __asm__("vf2");
		VU0_ASM("lqc2 %0, 0x30(%1)" : "=j"(d2) : "r"(m2), "m"(m2->m_v3.v));
		VU0_ASM("vmaddaz.xyzw ACC, %1, %2z" : "+j"(acc2) : "j"(c2), "j"(input));
		VU0_ASM("vmaddw.xyzw %0, %0, %1w" : "+j"(d2) : "j"(input), "j"(acc2));

		register s128 factor __asm__("vf1");
		VU0_ASM("qmtc2.ni %1, %0" : "=j"(factor) : "r"(bits));
		register s128 changed __asm__("vf3") = d2;
		register mtx4 *m1 __asm__("$2") = &hero->mtx;
		VU0_ASM("vmulx.z %0, %0, %1x" : "+j"(changed) : "j"(factor));
		saved[0].v = d2;
		out.v = changed;

		register s128 a1 __asm__("vf1");
		VU0_ASM("lqc2 %0, %1" : "=j"(a1) : "m"(hero->mtx.m_v0.v));
		register s128 b1 __asm__("vf2");
		VU0_ASM("lqc2 %0, 0x10(%1)" : "=j"(b1) : "r"(m1), "m"(m1->m_v1.v));
		s128 acc1;
		VU0_ASM("vmulax.xyzw ACC, %1, %2x" : "=j"(acc1) : "j"(a1), "j"(changed) : "memory");
		register s128 c1 __asm__("vf4");
		VU0_ASM("lqc2 %0, 0x20(%1)" : "=j"(c1) : "r"(m1), "m"(m1->m_v2.v));
		VU0_ASM("vmadday.xyzw ACC, %1, %2y" : "+j"(acc1) : "j"(b1), "j"(changed) : "memory");
		register s128 d1 __asm__("vf1");
		VU0_ASM("lqc2 %0, 0x30(%1)" : "=j"(d1) : "r"(m1), "m"(m1->m_v3.v));
		VU0_ASM("vmaddaz.xyzw ACC, %1, %2z" : "+j"(acc1) : "j"(c1), "j"(changed));
		VU0_ASM("vmaddw.xyzw %0, %0, %1w" : "+j"(d1) : "j"(changed), "j"(acc1));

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
		register s128 x __asm__("vf2");
		VU0_ASM("qmtc2.ni %1, %0" : "=j"(x) : "e"(bx));
		register float by __asm__("$3") = raw;
		VU0_ASM("vmulx.x %0, %0, %1x" : "+j"(p) : "j"(x));
		register s128 y __asm__("vf3");
		VU0_ASM("qmtc2.ni %1, %0" : "=j"(y) : "e"(by));
		out.v = p;
		VU0_ASM("vmulx.y %0, %0, %1x" : "+j"(p) : "j"(y) : "memory");
		out.v = p;
		break;
	}
	case 1:
	case 2: {
		register s128 input __asm__("vf3") = v.v;
		mtx4 *m2 = &hero->invMtx;
		register s128 a2 __asm__("vf2");
		VU0_ASM("lqc2 %0, %1" : "=j"(a2) : "m"(hero->invMtx.m_v0.v));
		register s32 bits __asm__("$3") = ({ scaleBits_t scalar; scalar.value = raw; scalar.bits; });
		register s128 b2 __asm__("vf1") = m2->m_v1.v;
		s128 acc2;
		VU0_ASM("vmulax.xyzw ACC, %1, %2x" : "=j"(acc2) : "j"(a2), "j"(input) : "memory");
		register s128 c2 __asm__("vf4") = m2->m_v2.v;
		VU0_ASM("vmadday.xyzw ACC, %1, %2y" : "+j"(acc2) : "j"(b2), "j"(input) : "memory");
		register s128 d2 __asm__("vf2") = m2->m_v3.v;
		VU0_ASM("vmaddaz.xyzw ACC, %1, %2z" : "+j"(acc2) : "j"(c2), "j"(input));
		VU0_ASM("vmaddw.xyzw %0, %0, %1w" : "+j"(d2) : "j"(input), "j"(acc2));

		register s128 factor __asm__("vf4");
		VU0_ASM("qmtc2.ni %1, %0" : "=j"(factor) : "e"(bits));
		register s128 horiz __asm__("vf1") = d2;
		register float bitsY __asm__("$2") = raw;
		VU0_OP("vmulx.x %0, %0, %1x" : "+j"(horiz) : "j"(factor));
		out.v = d2;
		VU0_ASM("qmtc2.ni %1, %0" : "=j"(factor) : "e"(bitsY));
		register s128 changed __asm__("vf3") = horiz;
		register mtx4 *m1 __asm__("$2") = &hero->mtx;
		VU0_ASM("vmulx.y %0, %0, %1x" : "+j"(changed) : "j"(factor) : "memory");
		saved[0].v = d2;
		out.v = changed;
		register s128 a1 __asm__("vf1");
		VU0_ASM("lqc2 %0, %1" : "=j"(a1) : "m"(hero->mtx.m_v0.v));
		register s128 b1 __asm__("vf2");
		VU0_ASM("lqc2 %0, 0x10(%1)" : "=j"(b1) : "r"(m1), "m"(m1->m_v1.v));
		s128 acc1;
		VU0_ASM("vmulax.xyzw ACC, %1, %2x" : "=j"(acc1) : "j"(a1), "j"(changed) : "memory");
		register s128 c1 __asm__("vf4");
		VU0_ASM("lqc2 %0, 0x20(%1)" : "=j"(c1) : "r"(m1), "m"(m1->m_v2.v));
		VU0_ASM("vmadday.xyzw ACC, %1, %2y" : "+j"(acc1) : "j"(b1), "j"(changed) : "memory");
		register s128 d1 __asm__("vf1");
		VU0_ASM("lqc2 %0, 0x30(%1)" : "=j"(d1) : "r"(m1), "m"(m1->m_v3.v));
		VU0_ASM("vmaddaz.xyzw ACC, %1, %2z" : "+j"(acc1) : "j"(c1), "j"(changed));
		VU0_ASM("vmaddw.xyzw %0, %0, %1w" : "+j"(d1) : "j"(changed), "j"(acc1));

		out.v = d1;
		saved[0].v = d1;
	}
	}
}

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", GetJumpPeak);


GAME_SECTION(Slope) float Slope(Hero *hero, vec4 &v)
{
	vec4 work[2];
	float z;
	s32 mode = hero->gravityType;
	switch (mode) {
		case 0: {
			register s128 direction __asm__("vf1") = v.v;
			register s128 sq __asm__("vf2");
			VU0_ASM("vmul.xyzw %0, %1, %1" : "=j"(sq) : "j"(direction));
			VU0_ASM("vaddy.x %0, %0, %0y" : "+j"(sq));
			register s128 raw __asm__("$3");
			VU0_ASM("qmfc2.ni %0, %1" : "=r"(raw) : "j"(direction));
			VU0_ASM("vsqrt Q, %0x" : : "j"(sq));
			register s128 high __asm__("$2");
			MMI_ASM("pextuw %0, $0, %1" : "=r"(high) : "r"(raw));
			z = vecLowFloat(high);
			work[0].v = sq;
			VU0_ASM("vwaitq" : : "m"(work[0].v));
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
			VU0_OP("vmadday.xyzw ACC, %1, %2y" : "+j"(acc) : "j"(axisY), "j"(input) : "memory");
			register s128 direction __asm__("vf1") = matrix->m_v3.v;
			VU0_OP("vmaddaz.xyzw ACC, %1, %2z" : "+j"(acc) : "j"(axisZ), "j"(input));
			VU0_OP("vmaddw.xyzw %0, %0, %1w" : "+j"(direction) : "j"(input), "j"(acc));
			register s128 sq __asm__("vf2");
			VU0_ASM("vmul.xyzw %0, %1, %1" : "=j"(sq) : "j"(direction));
			((volatile vec4 *)work)[0].v = direction;
			VU0_ASM("vaddy.x %0, %0, %0y" : "+j"(sq));
			register s128 raw __asm__("$3");
			VU0_ASM("qmfc2.ni %0, %1" : "=r"(raw) : "j"(direction));
			register s128 high __asm__("$2");
			MMI_ASM("pextuw %0, $0, %1" : "=r"(high) : "r"(raw));
			z = vecLowFloat(high);
			VU0_ASM("vsqrt Q, %0x" : : "j"(sq));
			work[0].v = sq;
			VU0_ASM("vwaitq" : : "m"(work[0].v));
			break;
		}
		default:
			goto zero;
	}
	{
		register s128 len __asm__("vf1");
		VU0_ASM("vaddq.x %0, vf0, Q" : "=j"(len));
		s128 bits;
		VU0_ASM("qmfc2.ni %0, %1" : "=r"(bits) : "j"(len));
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
	register float a1 __asm__("$f1") = NtscPalAccelPerSecAdjuster;
	register float ma __asm__("$f3") = 32.0f;
	register float s1 __asm__("$f0") = NtscPalSpeedPerSecAdjuster;
	register float ms __asm__("$f4") = 64.0f;
	a1 *= ma;
	s1 *= ms;
	register float factor __asm__("$f2") = hero->heroSpeedAdjuster;
	register float accel __asm__("$f20") = a1 * factor;
	register float speed __asm__("$f21") = s1 * factor;
	register float ideal __asm__("$f12");
	if (hero->fps.active == 1) ideal = 2.0f;
	else {
		if (((hero->state == HERO_STATE_CROUCH || hero->state == HERO_STATE_THROW_ATTACK) && hero->fps.active == 2) || hero->lookAndCrouch) ideal = 0.6f;
		else ideal = 1.15f;
		if (hero->stateType == HERO_TYPE_LEDGE) ideal = 1.75f;
	}
	hero->fps.camEffVel = hero->move.actual;
	register s128 ones __asm__("vf5");
	register s32 enable __asm__("$4") = 1;
	register s32 active __asm__("$3") = hero->fps.active;
	VU0_OP("vmaxw.xyzw %0, vf0, vf0w" : "=j"(ones));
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
				MMI_OP("prot3w %0, %1" : "=r"(tmp) : "r"(vel));
				register float y __asm__("$f2") = vecLowFloatOrdered(tmp);
				register float x __asm__("$f1") = vecLowFloatOrdered(vel);
				register float xy __asm__("$f1") = x + y;
				MMI_OP("pextuw %0, $0, %1" : "=r"(tmp) : "r"(vel));
				register float z __asm__("$f0") = vecLowFloatOrdered(tmp);
				z = fastAbs(z);
				xy = fastAbs(xy);
				if (!(xy < z)) enable = 0;
				register s32 keep __asm__("$2") = enable ^ 1;
				if (!keep) goto update;
			}
			register vec4 *actual __asm__("$16") = &hero->move.actual;
			register vec4 *src __asm__("$6") = actual;
			ScaleRelativeZ(hero, hero->fps.camEffVel, *src, 0.0f);
			register float vz __asm__("$f0") = RelativeZComponent(hero, *actual);
			register float ht __asm__("$f1") = hero->fps.camHeroOfs;
			register s128 unit __asm__("vf2");
			VU0_OP("vmaxw.xyzw %0, vf0, vf0w" : "=j"(unit));
			register s128 pos __asm__("vf3") = hero->pos.v;
			register s128 delta __asm__("vf1");
			VU0_OP("lqc2 %0, %1" : "=j"(delta) : "m"(hero->ground.point.v));
			ht -= vz;
			VU0_ASM("vsub.xyz %0, %0, %1" : "+j"(delta) : "j"(pos));
			VU0_ASM("vmul.xyzw %0, %0, %0" : "+j"(delta));
			VU0_ASM("vadday.x ACC, %0, %0y" : : "j"(delta));
			hero->fps.camHeroOfs = ht;
			VU0_ASM("vmaddz.x %0, %0, %1z" : "+j"(unit) : "j"(delta));
			VU0_ASM("vsqrt Q, %0x" : : "j"(unit));
			work.temp = unit;
			VU0_ASM("vwaitq" : : "m"(work.temp));
			VU0_ASM("vaddq.x %0, vf0, Q" : "=j"(delta));
			register float threshold __asm__("$f0") = 1.0f;
			register s128 bits __asm__("$2");
			VU0_ASM("qmfc2.ni %0, %1" : "=r"(bits) : "j"(delta));
			register float dist __asm__("$f12") = vecLowFloat(bits);
			lenOut[0].v = delta;
			VU0_OP("vmaxw.xyzw %0, vf0, vf0w" : "=j"(ones));
			if (dist > threshold) dist = hero->ground.dist;
			ideal = 2.0f - dist;
		} else hero->fps.ignoreGroundHeight = 1;
		goto update;
reset:
		hero->fps.ignoreGroundHeight = 0;
		VU0_ASM("vmaxw.xyzw %0, vf0, vf0w" : "=j"(ones));
	}
update:
	saved[0].v = ones;
	OrganicDelt(hero->fps.camHeroOfs, ideal, hero->fps.camHeroOfsSpeed, accel, accel, speed);
	register mtx3 *world __asm__("$3") = hero->fps.fVars.pWorldMtx;
	register s128 axis __asm__("vf4") = world->m_v2.v;
	register s32 amount __asm__("$2") = floatBits(hero->fps.camHeroOfs);
	ones = saved[0].v;
	register s128 scale __asm__("vf2");
	VU0_ASM("qmtc2.ni %1, %0" : "=j"(scale) : "r"(amount));
	register s128 off __asm__("vf3") = axis;
	register s128 sum __asm__("vf1");
	VU0_ASM("vmul.xyzw %0, %1, %1" : "=j"(sum) : "j"(off));
	VU0_ASM("vadday.x ACC, %0, %0y" : : "j"(sum));
	VU0_ASM("vmaddz.x %0, %1, %0z" : "+j"(sum) : "j"(ones));
	VU0_ASM("vrsqrt Q, %0x, %1x" : : "j"(scale), "j"(sum));
	register s32 check __asm__("$2");
	VU0_ASM("qmfc2.ni %0, %1" : "=r"(check) : "j"(sum));
	work.temp = sum;
	if (check) {
		VU0_ASM("vwaitq");
		off = axis;
		VU0_ASM("vmulq.xyz %0, %0, Q" : "+j"(off));
	} else  VU0_ASM("vsub.xyz %0, vf0, vf0" : "=j"(off));
	register s128 pos __asm__("vf1") = hero->pos.v;
	register s32 sand __asm__("$3") = HERO_TYPE_QUICKSAND;
	VU0_ASM("vmove.xyzw %0, %1" : "=j"(scale) : "j"(off));
	register s32 state __asm__("$2") = hero->stateType;
	VU0_ASM("vadd.xyz %0, %0, %1" : "+j"(scale) : "j"(pos));
	VU0_ASM("vmove.xyzw %0, %1" : "=j"(pos) : "j"(scale));
	hero->fps.camPos.v = pos;
	if (state == sand || hero->state == HERO_STATE_QUICKSAND_JUMP) {
		register s32 v __asm__("$3") = floatBits(hero->ground.quicksandHeight + 0.75f);
		register long bits __asm__("$2") = v;
		VU0_ASM("qmtc2.ni %1, %0" : "=j"(scale) : "r"(bits));
		VU0_ASM("vmaxx.z %0, %0, %1x" : "+j"(pos) : "j"(scale));
		hero->fps.camPos.v = pos;
	}
	register float yrot __asm__("$f1") = hero->fps.fVars.y_rot;
	if (yrot > 0.0f) {
		register float ratio __asm__("$f2") = 1.57079637f;
		register s32 raw __asm__("$3");
		register s128 vu __asm__("vf15");
		VU0_OP("mfc1 %0, %2\n\tqmtc2.ni %0, %1" : "=r"(raw), "=j"(vu) : "f"(yrot));
		// Keep the gain load and division on the same line for SN scheduling.
		register float gain __asm__("$f3") = 0.45f; ratio = yrot / ratio;
		register s128 trig __asm__("$3");
		VU0_ASM("vcallms %2\n\tqmfc2.i %0, %1" : "=r"(trig), "+j"(vu) : "i"(VU0_SIN_COS));
		register s128 tmp __asm__("$2");
		MMI_ASM("prot3w %0, %1" : "=r"(tmp) : "r"(trig));
		register float sn __asm__("$f0") = vecLowFloatOrdered(trig);
		register float cs __asm__("$f1") = vecLowFloatOrdered(tmp);
		register s32 sb __asm__("$6");
		FLOAT_BITS_ORDERED(sb, sn);
		register s32 zero __asm__("$2") = 0;
		work.trig[0] = sn;
		MMI_OP("pextlw %0, %1, %2" : "=r"(trig) : "r"(zero), "r"(sb));
		work.trig[1] = cs;
		register s32 cb __asm__("$4");
		FLOAT_BITS_ORDERED(cb, cs);
		ratio *= gain;
		MMI_ASM("pextlw %0, %1, %2" : "=r"(tmp) : "r"(zero), "r"(cb));
		register s128 packed __asm__("$5");
		MMI_ASM("pcpyld %0, %1, %2" : "=r"(packed) : "r"(trig), "r"(tmp));
		register s128 a __asm__("vf5") = hero->fps.fVars.mtx.m_v0.v;
		VU0_ASM("qmtc2.ni %1, %0" : "=j"(off) : "r"(packed));
		register mtx3 *m __asm__("$3") = &hero->fps.fVars.mtx;
		register s32 r __asm__("$6");
		FLOAT_BITS_ORDERED(r, ratio);
		register long bits __asm__("$2") = r;
		register s128 b __asm__("vf1");
		VU0_OP("lqc2 %0, 0x10(%1)" : "=j"(b) : "r"(m), "m"(m->m_v1.v));
		VU0_ASM("qmtc2.ni %1, %0" : "=j"(scale) : "r"(bits));
		VU0_ASM("vmulx.xyz %0, %0, %1x" : "+j"(off) : "j"(scale));
		register s128 c __asm__("vf4");
		VU0_OP("lqc2 %0, 0x20(%1)" : "=j"(c) : "r"(m), "m"(m->m_v2.v));
		VU0_ASM("vmulax.xyzw ACC, %0, %1x" : : "j"(a), "j"(off));
		scale = hero->fps.camPos.v;
		VU0_ASM("vmadday.xyzw ACC, %0, %1y" : : "j"(b), "j"(off));
		VU0_ASM("vmaddaz.xyzw ACC, %0, %1z" : : "j"(c), "j"(off));
		VU0_ASM("vmaddw.xyzw %0, vf0, %1w" : "=j"(b) : "j"(off));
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

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", ToggleFPSMode);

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

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", HandleEvent);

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

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", func_00526518);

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
	register bool result __asm__("$4") = false;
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
