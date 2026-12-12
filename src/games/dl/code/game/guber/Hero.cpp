#include "common.h"
#include "game_section.h"
#include "Hero.h"
#include "RemoteHero.h"
#include "Vehicle.h"
#include "../network/nwObjects.h"
#include "../network/nw.h"
#include "../gameglobals.h"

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

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", CoreIdle);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", GetJuggSafeTeam);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", DecHitPoints);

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

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", ResetTweakers);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", InitTweakers);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", func_00512D00);

GAME_SECTION(PlayJumpLandSound) void PlayJumpLandSound(Hero *hero)
{
	PlayFootStep(hero, hero->hotspots.groundType, 0, 1, 50);
	QueueSound(hero, 28, 7, 0);
}

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", PlayFootStep);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", FeetSounds);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", KillLoopingSounds);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", UpdateCameraData);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", PosEffects);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", RotEffects);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", func_005133B0);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", MapToMoby);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", func_00513568);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", GetPadFly);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", ScaleAnim);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", GetAnimScaledVal);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", RotateAroundPoint);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", RotateAroundCG);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", func_00513AA8);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", SpawnWaterRings);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", SpawnWaterWake);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", SpawnWaterDrops);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", SpawnWaterBubbles);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", SpawnWaterSplash);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", SpawnLavaAssParticles);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", CheckWall);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", func_00514A50);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", ClearIdleTweakVals);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", func_00514A88);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", UpdateLedge);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", CheckGrindAtPos);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", func_00515710);

GAME_SECTION(HandGadgetID) s32 HandGadgetID(Hero *hero)
{
	if (hero->gadgets[0].state == 2) return hero->gadgets[0].id;
	return -1;
}

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", func_00515738);

GAME_SECTION(IsSwimming) s32 IsSwimming(Hero *hero)
{
	if (hero->stateType == 17 || hero->stateType == 18 || hero->state == 106 || hero->state == 129 || hero->state == 117 || hero->state == 116) return 1;
	return 0;
}

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", func_00515788);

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

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", FUN_00516140);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", ConvertToJuggernaut);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", func_005165E0);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", FUN_005165f8);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", EndFiringAnim);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", func_00516AA8);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", KillGadget);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", FUN_00516c30);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", func_00517AE8);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", ZeroMovement);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", ScaleGetHitMomentum);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", WhoHitMe);

GAME_SECTION(ResetWhoHitMe) void ResetWhoHitMe(Hero *hero)
{
	hero->pWhoHitMe = 0;
	hero->lastDamagedMeOwnerUID = kInvalidUID;
	hero->lastDamagedMeGadgetId = -1;
}

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", UpdateReactionEffects);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", func_005185C8);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", FUN_005185d0);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", FUN_005198b8);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", func_00519950);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", Death);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", FUN_0051a110);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", FUN_0051a638);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", DeIceMe);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", SpawnBackpack);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", FUN_0051a998);

GAME_SECTION(MobyIsWrench) s32 MobyIsWrench(Hero *hero, MobyInstance *moby)
{
	if (!moby) return 0;
	return moby->oClass == 0x23fa;
}

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", func_0051AE10);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", OutsideStrafeDirTolerance);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", func_0051AEF0);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", StrafeTurnTowardCam);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", HandleStrafeMovement);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", func_0051B128);

GAME_SECTION(MayaFrameTrigger) s32 MayaFrameTrigger(Hero *hero, float frame)
{
	if (frame < hero->anim.mayaFrm && hero->anim.mayaFrm - frame <= hero->anim.mayaFrmDelt) return 1;
	return 0;
}

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", GetIdealThrustFromPad);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", GetIdealThrustForWalk);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", Turn3D_XYZ);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", Turn3D);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", Turn);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", func_0051BC68);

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

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", func_0051D5F8);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", ForwardComponent);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", func_0051D660);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", ScaleMotion);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", JumpTranslation);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", JumpThrustGrav);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", JumpTurnTrans);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", SetAttackRot);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", SetBankTwistSway);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", GetHeroRelativeGroundAngs);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", func_0051FB68);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", ApplyTaper);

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

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", func_0051FDB8);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", Warp);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", EdgeStop);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", SpawnLavaDeathParts);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", ThrowWrench);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", func_00521068);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", GetSnapJumpSnapWindow);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", GetSnapJumpDir);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", UpdateStateHistory);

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

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", StateChangeIsLegal);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", SurfBob);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", JumpOrSnapJumpCheck);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", FUN_00521818);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", GetSpecialIdle);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", JumpLandTransitions);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", CrouchJumpTransitions);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", CheckFloorOkAhead);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", IdleCycleFiringTransition);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", HandleLockon);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", FUN_00522868);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", func_00522920);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", QueueGadgetEvent);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", PeekGadgetEvent);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", GetGadgetEvent);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", GB_DisplayHelpMsgs);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", FUN_00522af8);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", DropFlag);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", PlayBackpackIdle);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", TransBackpackAnim);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", GetBackpackAnim);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", func_00522E30);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", TransAnim);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", IsLoopingAnim);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", SnapAnim);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", PredictLand);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", MakeInvisible);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", MakeVisible);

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

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", RelativeZComponent);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", ScaleRelativeZ);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", ScaleRelativeXY);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", MulScalarRelativeZ);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", MulScalarRelativeXY);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", GetJumpPeak);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", Slope);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", func_00525118);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", WalkToPosStatus);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", func_00525170);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", IsFPSModeActive);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", FPS_SetCamera);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", FPS_ResetCameraHeight);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", ToggleFPSMode);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", func_00525908);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", PlayGetHitSound);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", func_00525BF8);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", FUN_00525c00);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", func_00525C38);

GAME_SECTION(DeleteGadgets) void DeleteGadgets(Hero *hero)
{
	for (s32 i = 0; i < 6; ++i) KillGadget(hero, i, gsFrame);
}

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", func_00525CA8);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", QueueRespawnHelpMess);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", GetStartWeaponGadgetId);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", GiveMeRandomWeapons);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", HandleEvent);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", CreateSheepDeathEvent);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", func_00526468);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", IsPlayerLinkHealthy);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", func_00526518);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", mpFPSCam_NetTargetingAnnoyingSpecialCases);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", mp_IsHelpPlayed);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", mp_MarkHelpPlayed);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", mp_PlayHelp);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", mp_PlayControllerHelp);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", func_00527048);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", FUN_00527050);

GAME_SECTION(IsOnHoverBike) bool IsOnHoverBike(Hero *hero)
{
	if (hero->pVehicle && hero->pVehicle->pInterface->iVehicleType == 6) return true;
	return false;
}

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", FUN_005271e8);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", FUN_00527310);

GAME_SECTION(IsWeaponTemp) bool IsWeaponTemp(Hero *hero, s32 weapon)
{
	for (s32 i = 0; i < 4; ++i) {
		if (HeroSave.tempWeapons[i] && HeroSave.tempWeapons[i] == weapon) return true;
	}
	return false;
}

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", FriendlyToTeam);

GAME_SECTION(GetTeam___dupe2) s32 GetTeam(Hero *hero) { return hero->mpTeam; }

GAME_SECTION(InitInstance___dupe3) void InitInstance(Hero *hero) {}

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", func_005273B8);

GAME_SECTION(GetMoby) MobyInstance *GetMoby(Hero *hero) { return hero->pMoby; }

GAME_SECTION(GetVehicleMoby) MobyInstance *GetVehicleMoby(Hero *hero) { return 0; }

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", func_005273F8);

GAME_SECTION(getSlot) s32 getSlot(Hero *hero) { return -1; }

GAME_SECTION(IsMyLookCamDisabled) bool IsMyLookCamDisabled(Hero *hero)
{
	return Cam4_IsLookCamDisabled(hero->camera->pCurrentUpdCam->gameCamIdx);
}

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Hero", func_00527458);

GAME_SECTION(AllowRemoteLedgeGrab) bool AllowRemoteLedgeGrab(Hero *hero) { return true; }

GAME_SECTION(AllowRemoteDeath) bool AllowRemoteDeath(Hero *hero, s32 state) { return true; }
