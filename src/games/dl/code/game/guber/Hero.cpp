#include "common.h"
#include "game_section.h"
#include "game_vu0.h"
#include "Hero.h"
#include "../update/moby4244.h"
#include "../tuning.h"
#include "RemoteHero.h"
#include "Vehicle.h"
#include "../network/nwObjects.h"
#include "../network/nw.h"
#include "../gameglobals.h"
#include "../sound.h"

#include "GadgetBox.h"
#include "GameController.h"
#include "GuberEvent.h"
#include "../mobyanim_c.h"

s32 PeekGadgetEvent(GadgetBox *, u8, bool, bool, tNW_Player *, s32, GadgetEvent *) __asm__("PeekGadgetEvent___dupe2");
s32 GetGadgetEvent(GadgetBox *, u8, u8, bool, bool, tNW_Player *, s32, GadgetEvent *) __asm__("FUN_00548b00");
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
bool RequestGadgetEquip(Hero *, s32) __asm__("FUN_00522868");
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
void MakeAvailable(GadgetBox *, s32, s32, s32, s32) __asm__("FUN_00548df8");
void MPUpgradeGadget(GadgetBox *, s32, MobyInstance *) __asm__("MPUpgradeGadget");
void AddToQuickSelect(s32, s32, s32) __asm__("AddToQuickSelect");
void MakeGadgetAvailable(Hero *, s32, s32, s32) __asm__("FUN_00522af8");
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
void WeaponStripMe(Hero *) __asm__("FUN_0051a638");
struct part;
part *SpawnPart_045(vec4 &, float, float *, s32, float) __asm__("SpawnPart_045");
s128 MB_RandomizeVectorRange(float, float) __asm__("MB_RandomizeVectorRange");
void SpawnWaterRings(Hero *, s32, s32) __asm__("SpawnWaterRings");
s32 HudAmmo_GetMainGadget(s32) __asm__("HudAmmo_GetMainGadget");
void DropFlag(Hero *, bool) __asm__("DropFlag");
float SubLerp(float, float, float) __asm__("SubLerp");
float CalcProgressToNextHpLevel(Hero *) __asm__("FUN_00525c00");
void VoidTemporaryWeaponList(Hero *) __asm__("FUN_00527310");
extern s32 TN_difficultyLevel;
extern GadgetBox g_HeroGadgetBox[];
void Init(GadgetBox *) __asm__("Init___dupe38");
void AddPoolMod(GadgetBox *, modBasicType_e, s32, s32) __asm__("AddPoolMod");
void InitGadgetBox(Hero *) __asm__("FUN_00527050");
bool DeactivateBasicMod(GadgetBox *, s32, modBasicType_e, bool) __asm__("FUN_0054a4a0");
void SetGadgetLevel(GadgetBox *, s32, s32) __asm__("FUN_00547c90");
bool DeactivateBasicMods(GadgetBox *, s32, bool) __asm__("FUN_0054a580");
u64 HasGadget(GadgetBox *, s32) __asm__("HasGadget");
void nwVoiceEnableGlobalChat(s32) __asm__("nwVoiceEnableGlobalChat");
void UnconvertJuggernaut(Hero *) __asm__("FUN_00516140");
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

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", IsTired);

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

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", InitTweakers);

GAME_SECTION(PlayJumpLandSound) void PlayJumpLandSound(Hero *hero)
{
	PlayFootStep(hero, hero->hotspots.groundType, 0, 1, 50);
	QueueSound(hero, 28, 7, 0);
}

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", PlayFootStep);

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

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", MapToMoby);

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

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", GetAnimScaledVal);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", RotateAroundPoint);

void RotateAroundPoint(Hero *, vec4, float, float, float) __asm__("RotateAroundPoint");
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

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", SpawnWaterWake);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", SpawnWaterDrops);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", SpawnWaterBubbles);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", SpawnWaterSplash);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", SpawnLavaAssParticles);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", CheckWall);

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

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", ComputeTargetScore);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", ComputeTargetScoreSpherical);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", GetAutoTargetMoby);

GAME_SECTION(SendConvertToJuggernaut) void SendConvertToJuggernaut(Hero *hero)
{
	u8 player_index = hero->mpIndex;
	if (!g_nwInfo.onlyLocalPlayers) NetSendApplicationMessage((u8)g_nwInfo.m_RussiaHouseTransportFlagHack | 0x40, g_nwInfo.MyConnectionIndex, -1, g_NetMessageId[11], 1, (const void *)&player_index);
	GB_ConvertToJuggernautMsgCB(0, 0, 0, &player_index);
}

GAME_SECTION(FUN_00516140) void UnconvertJuggernaut(Hero *hero)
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

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", ConvertToJuggernaut);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", FUN_005165f8);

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

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", KillGadget);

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

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", WhoHitMe);

GAME_SECTION(ResetWhoHitMe) void ResetWhoHitMe(Hero *hero)
{
	hero->pWhoHitMe = 0;
	hero->lastDamagedMeOwnerUID = kInvalidUID;
	hero->lastDamagedMeGadgetId = -1;
}

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", UpdateReactionEffects);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", FUN_005185d0);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", FUN_005198b8);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", Death);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", FUN_0051a110);

GAME_SECTION(FUN_0051a638) void WeaponStripMe(Hero *hero)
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

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", SpawnBackpack);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", FUN_0051a998);

GAME_SECTION(MobyIsWrench) s32 MobyIsWrench(Hero *hero, MobyInstance *moby)
{
	if (!moby) return 0;
	return moby->oClass == 0x23fa;
}

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", OutsideStrafeDirTolerance);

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

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", GetIdealThrustFromPad);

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

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", Turn3D);

GAME_SECTION(Turn) void Turn(Hero *hero, float gain, float damp, float limit, s32 turnDir)
{
	if (hero->state != 63 && hero->fps.active && (hero->firing || PadRingBitsOn(0x28, 2, 0, hero->pPad)) && hero->gadgets[0].id != 1) {
		gain = gain >? (NtscPalAccelAdjuster * 0.2f * hero->heroSpeedAdjuster);
		limit = limit >? (NtscPalSpeedPerSecAdjuster * 52.35988f * hero->heroSpeedAdjuster);
	}
	if (hero->gravityType) Turn3D(hero, gain, damp, limit, turnDir);
	else hero->turn.diff = AccelDeltAng(hero->rot.z, hero->turn.ideal, hero->turn.speed, gain, damp, limit, turnDir);
}

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", GunTurnWalk);

GAME_SECTION(ThrustModeAccel) void ThrustModeAccel(Hero *hero, float accel, float decel)
{
	if (hero->thrust.actual < hero->thrust.ideal) Delt(hero->thrust.actual, hero->thrust.ideal, accel);
	else Delt(hero->thrust.actual, hero->thrust.ideal, decel);
}

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", ThrustToMotion);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", ThrustToMotion___dupe2);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", WallSloopMotion);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", KneeBumpMotion);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", GetGroundCollTestVecs);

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

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", ScaleMotion);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", JumpTranslation);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", JumpThrustGrav);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", JumpTurnTrans);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", SetAttackRot);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", SetBankTwistSway);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", GetHeroRelativeGroundAngs);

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

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", ZRotDiffSpherical);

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

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", EdgeStop);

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

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", SurfBob);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", JumpOrSnapJumpCheck);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", FUN_00521818);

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

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", JumpLandTransitions);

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

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", CheckFloorOkAhead);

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

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", HandleLockon);

GAME_SECTION(FUN_00522868) bool RequestGadgetEquip(Hero *hero, s32 rootID)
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

GAME_SECTION(FUN_00522af8) void MakeGadgetAvailable(Hero *hero, s32 rootID, s32 level, s32 iSlot)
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

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", MakeInvisible);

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

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", AddGravity);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", GetHeroRelativePolarVector);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", ForwardThrust);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", VerticalThrust);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", CancelGravity);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", RelativeXYComponent);

float RelativeZComponent(Hero *, vec4 &) __asm__("RelativeZComponent");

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

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", ScaleRelativeZ);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", ScaleRelativeXY);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", MulScalarRelativeZ);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", MulScalarRelativeXY);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", GetJumpPeak);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", Slope);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", WalkToPosStatus);

GAME_SECTION(IsFPSModeActive) s32 IsFPSModeActive(Hero *hero)
{
	if (!bootSettings.FirstPersonModeOn[hero->mpIndex]) return 0;
	if (hero->timers.noFpsCamTimer || gameMode == 2 || gameMode == 6) return 0;
	if (hero->isLocal && hero->camera->pCurrentUpdCam && hero->camera->pCurrentUpdCam->type == 5) return 0;
	if (hero->state == 0x71 || hero->state == 0x31 || hero->state == 0x1c || hero->state == 0x8e || hero->state == 0x8f) return 0;
	return bootSettings.FirstPersonModeOn[hero->mpIndex];
}

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", FPS_SetCamera);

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

GAME_SECTION(FUN_00525c00) float CalcProgressToNextHpLevel(Hero *hero)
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

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", mp_PlayHelp);

GAME_SECTION(mp_PlayControllerHelp) void mp_PlayControllerHelp(Hero *hero, s32 mess, s32 altMess)
{
	if (bootSettings.FirstPersonModeOn[hero->mpIndex]) mp_PlayHelp(hero, altMess);
	else mp_PlayHelp(hero, mess);
	mp_MarkHelpPlayed(hero, mess);
}

GAME_SECTION(FUN_00527050) void InitGadgetBox(Hero *hero)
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
void CleanTemporaryWeapons(Hero *) __asm__("FUN_005271e8");
GAME_SECTION(FUN_005271e8) void CleanTemporaryWeapons(Hero *hero)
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

GAME_SECTION(FUN_00527310) void VoidTemporaryWeaponList(Hero *)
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
