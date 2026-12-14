#include "common.h"
#include "game_section.h"
#include "Hero.h"
#include "HeroInitBodyState.h"
#include "RemoteHero.h"
#include "LocalHero.h"
#include "GadgetBox.h"
#include "GameController.h"
#include "../network/nw.h"
#include "../fastfunc.h"
#include "game_vu0.h"
#include "../gameglobals.h"
struct WaterTile;
extern WaterTile *WaterTiles;
extern s32 WaterTileCnt;
extern s32 g_gameType;
void EndFiringAnim(Hero *) __asm__("EndFiringAnim");
s32 MB_randRangeInt(s32, s32) __asm__("MB_randRangeInt");
void ClearIdleTweakVals(Hero *) __asm__("ClearIdleTweakVals");
s32 CoreIdle(Hero *, s32) __asm__("CoreIdle");
void TransAnim(Hero *, s32, s32, float, s32) __asm__("TransAnim");
void ScaleMotion(Hero *, float) __asm__("ScaleMotion");
void PlayGetHitSound(Hero *) __asm__("PlayGetHitSound");
void DecHitPoints(Hero *, float) __asm__("DecHitPoints");
s128 VecLimitLen3(s128, float) __asm__("VecLimitLen3");
void KillLongSounds(Hero *) __asm__("KillLongSounds");
s32 PlaySound(Hero *, s32, s32) __asm__("PlaySound");
void ToggleFPSMode(Hero *, s32) __asm__("ToggleFPSMode");
void SpawnWaterSplash(Hero *, s32, s32, s32) __asm__("SpawnWaterSplash");
void WaterTile_PutDrop(WaterTile *, s32, float, float, float, float, s32) __asm__("WaterTile_PutDrop");
#include "../mobyutil.h"

typedef struct update4246 {
	/* 0x00 */ s16 targeting;
	/* 0x02 */ s16 shotTimer;
	/* 0x04 */ float spawnTimer;
	/* 0x08 */ float init_FOV;
	/* 0x0c */ float FOV;
	/* 0x10 */ float fRailTspeed[2];
	/* 0x18 */ float fRailT[2];
	/* 0x20 */ s32 pointlight;
	/* 0x24 */ s32 pointlightTimer;
	/* 0x28 */ s32 actuatorIdx;
	/* 0x2c */ char cPointedAtMoby;
	/* 0x2d */ char cZoomSoundPlayed;
	/* 0x2e */ s16 targetTimer;
	/* 0x30 */ moby *pTarget;
	/* 0x34 */ s16 shotFXTimer;
	/* 0x36 */ u8 cZoomMode;
	/* 0x37 */ char cWasInLookModeLastFrame;
	/* 0x38 */ u8 cRailAlpha[2];
	/* 0x3a */ u8 cRailTex[2];
	/* 0x3c */ u8 cRailSTtimer[2];
	/* 0x3e */ char cRailST[2];
	/* 0x40 */ Hero *pUser;
	/* 0x50 */ vec4 fireDir;
	/* 0x60 */ u8 earlyDrawn;
} update4246_t;

extern COLL_DAM_OUT CollDamage[64];
extern s32 g_gameType;
extern s32 g_gameRules;
extern s32 mf_activeMissionIndex;
extern s32 Level;
extern vec4 ZeroVec __attribute__((section(".sdata")));
void ScaleMotion(Hero *, float) __asm__("ScaleMotion");
s32 actuator_dbgplaywave(u32, PAD *) __asm__("actuator_dbgplaywave");
s128 VecLimitLen3(s128, float) __asm__("VecLimitLen3");
COLL_DAM_OUT *_MB_damage(MobyInstance *, s32, s32) __asm__("_MB_damage");
void DecHitPoints(Hero *, float) __asm__("DecHitPoints");
void TransAnim(Hero *, s32, s32, float, s32) __asm__("TransAnim");
void PlayGetHitSound(Hero *) __asm__("PlayGetHitSound");
float GetGroundZ(s128, s32, float, moby *, float) __asm__("GetGroundZ");
s32 PlaySound(Hero *, s32, s32) __asm__("PlaySound");
void ToggleFPSMode(Hero *, s32) __asm__("ToggleFPSMode");
s32 CoreIdle(Hero *, s32) __asm__("CoreIdle");
void DeleteMotionBlur(MotionBlur &) __asm__("DeleteMotionBlur");
void EndFiringAnim(Hero *) __asm__("EndFiringAnim");
void DeletePointLight(s32) __asm__("DeletePointLight");
bool IsOnHoverBike(Hero *) __asm__("IsOnHoverBike");
bool Help_QueueMessageOnce(s16, s16, s32) __asm__("Help_QueueMessageOnce");
s32 MobyIsWrench(Hero *, MobyInstance *) __asm__("MobyIsWrench");
void MB_transAnim(MobyInstance *, s32, float, s32) __asm__("MB_transAnim");
extern HeroAttackDef PlayerAttackDefs[11];
extern HelpDatum HelpDataMisc[16];
extern u32 TotalPlayTime;
extern float NtscPalSpeedPerSecAdjuster;
void SetAttackRot(Hero *, float, float, float) __asm__("SetAttackRot");
bool QueueGadgetEvent(Hero *, u8, s32, s16, u8, tNW_GadgetEventMessage *) __asm__("QueueGadgetEvent");
void GadgetAmmoSub(GadgetBox *, s32, s32) __asm__("GadgetAmmoSub");
s32 PadRingBitsOn(s32, s32, s32 *, PAD *) __asm__("PadRingBitsOn");
s32 HandGadgetID(Hero *) __asm__("HandGadgetID");
float ZRotDiffSpherical(Hero *, vec4 &, s32) __asm__("ZRotDiffSpherical");
float FastDiffRots(float, float) __asm__("FastDiffRots");
float FastAddRots(float, float) __asm__("FastAddRots");
s16 sound_MobyPlay(u32, u32, MobyInstance *) __asm__("sound_MobyPlay");
extern s32 SphericalCageMatch;
extern float NtscPalAccelPerSecAdjuster;
extern float NtscPalSpeedPerSecAdjuster;
void *MobyGetInterface(s32, s32, s32) __asm__("MobyGetInterface___dupe2");
void PlayFootStep(Hero *, s32, s32, s32, s32) __asm__("PlayFootStep");
void CreateMotionBlur(MobyInstance *, MotionBlur &) __asm__("CreateMotionBlur");
void AddMotionBlurElem(MotionBlur &, s32, s32, float) __asm__("AddMotionBlurElem");
void ScaleRelativeZ(Hero *, vec4 &, vec4 &, float) __asm__("ScaleRelativeZ");
s32 CheckStateHistory(Hero *, s32, s32) __asm__("CheckStateHistory");
// D23: retail loads the thrust table address in one la expansion.
extern u8 HeliPackThrustTable[1] __asm__("D_220D30");
extern u8 PlayerRunJumpTable[25] __asm__("D_3D3878");
float RotZRingVal(Hero *, s32) __asm__("RotZRingVal");
s32 GetSnapJumpDir(Hero *) __asm__("GetSnapJumpDir");
s32 HandGadgetID(Hero *) __asm__("HandGadgetID");
s32 PadRingBitsOn(s32, s32, s32 *, PAD *) __asm__("PadRingBitsOn");
void GetIdealThrustFromPad(Hero *, float, s32) __asm__("GetIdealThrustFromPad");
#include "../path.h"
extern float NtscPalAccelPerSecAdjuster;
extern float NtscPalAccelAdjuster;
extern float NtscPalSpeedPerSecAdjuster;
extern s32 g_gameType;
float MB_randRange2(float, float) __asm__("MB_randRange2");
float FastAddRots(float, float) __asm__("FastAddRots");
float FastDiffRots(float, float) __asm__("FastDiffRots");
void GetPathPoint(Path *, vec4 &, s32 &, float &, float, s32) __asm__("GetPathPoint");
s32 StepPathNode(Path *, s32, s32, s32) __asm__("StepPathNode");

static inline float bigY(s128 v)
{
	s128 y;
	MMI_OP("prot3w %0, %1" : "=r"(y) : "r"(v));
	return vecLowFloat(y);
}
static inline float bigZ(s128 v)
{
	s128 z;
	MMI_OP("pextuw %0, $0, %1" : "=r"(z) : "r"(v));
	return vecLowFloat(z);
}
void FPS_ResetCameraHeight(Hero *) __asm__("FPS_ResetCameraHeight");
s32 IdleCycleFiringTransition(Hero *) __asm__("IdleCycleFiringTransition");
float RelativeXYComponent(Hero *, vec4 &) __asm__("RelativeXYComponent");
float FastArcTan(float, float) __asm__("FastArcTan");
extern s32 PlayerWalkStartFrames[2] __asm__("D_220BC0");
s32 IsTired(Hero *) __asm__("IsTired");
void GetIdealThrustFromPad(Hero *, float, s32) __asm__("GetIdealThrustFromPad");
float FastDiffRots(float, float) __asm__("FastDiffRots");
void GrindRailAttach(GadgetBox *, MobyInstance *, MobyInstance *) __asm__("GrindRailAttach");
extern tNW_Info g_nwInfo;
extern u32 playerStateMessageId[] __asm__("D_002120F8");
s32 NetSendApplicationMessage(u8, HDME, s32, u32, s32, const void *) __asm__("NetSendApplicationMessage");
s32 StateChangeIsLegal(Hero *, s32, s32) __asm__("StateChangeIsLegal");
void UpdateStateHistory(Hero *) __asm__("UpdateStateHistory");
void DeleteMotionBlur(MotionBlur &) __asm__("DeleteMotionBlur");
void actuator_dbgstopwave(PAD *) __asm__("actuator_dbgstopwave");
s32 IsSwimming(Hero *) __asm__("IsSwimming");
void KillLoopingSounds(Hero *) __asm__("KillLoopingSounds");
bool GrindRailIsAttached(GadgetBox *, MobyInstance *) __asm__("GrindRailIsAttached");
void GrindRailDetach(GadgetBox *, MobyInstance *) __asm__("GrindRailDetach");
static inline float bodyY(s128 v)
{
	s128 t;
	MMI_OP("prot3w %0, %1" : "=r"(t) : "r"(v));
	return vecLowFloat(t);
}

static inline float bodyZ(s128 v)
{
	s128 t;
	MMI_OP("pextuw %0, $0, %1" : "=r"(t) : "r"(v));
	return vecLowFloat(t);
}

s32 InitBodyState(Hero *, s32, s32, bool, bool) __asm__("InitBodyState");

static inline float netY(s128 v)
{
	s128 t;
	MMI_ASM("prot3w %0, %1" : "=r"(t) : "r"(v) : "memory");
	return vecLowFloat(t);
}

static inline s32 belowHeight(float z, float height)
{
	return z < height;
}

static inline s32 splashActive(s32 below)
{
	return (u8)below;
}

// Empty asm statements keep SN from moving independent operations across
// retail scheduling boundaries. They emit no instructions.
GAME_SECTION(InitBodyState) s32 InitBodyState(Hero *hero, s32 state, s32 anim_switch, bool force, bool playDeathSound)
{
	if (!force && !StateChangeIsLegal(hero, state, anim_switch)) return 0;
	MobyInstance *pMoby = hero->pMoby;
	UpdateStateHistory(hero);
	s32 oldSubState = hero->subState;
	u8 oldWrenchOnly = hero->wrenchOnly;
	u8 oldForceSwingSwitch = hero->forceSwingSwitch;
	hero->state = state;
	hero->subState = 0;
	if (hero->invisible == 1) hero->invisible = 0;
	hero->gadgetsOff = 0;
	hero->lookAndThrowWrench = 0;
	hero->earlyThrowAbort = 0;
	hero->lookAndGetHit = 0;
	s32 looking = hero->state == HERO_STATE_LOOK || hero->state == HERO_STATE_TARGETING;
	if (!(u8)looking) hero->lookAndCrouch = 0;
	if (hero->state == HERO_STATE_IDLE_TO_POS) hero->walkToPos.walkToTeleport = 0;
	hero->pMoby->collActive = 0;
	hero->externalUpdate = 0;
	hero->wrenchOnly = 0;
	hero->spawnBoltsToMe = 0;
	hero->hideWeapon = 0;
	if (hero->ground.onGood) hero->forceSwingSwitch = 0;
	DeleteMotionBlur(hero->motionBlur);
	if (!hero->timers.noShockAbort) actuator_dbgstopwave(hero->pPad);
	hero->eyes.blink_frequency = 0;
	switch (state) {
	case HERO_STATE_IDLE:
		hero->stateType = HERO_TYPE_IDLE;
		hero->desiredCam = 0;
		if (hero->gadgets[0].id == 3) EndFiringAnim(hero);
		hero->headIdle.timer = MB_randRangeInt(50, 100);
		ClearIdleTweakVals(hero);
		hero->move.taper = hero->move.actualFromBehavior;
		if (hero->hotspots.noStand && !hero->ground.offAny) {
			((void (*)(Hero *, s32, s32, s32, s32))((void **)hero->__vtable)[15])(hero, 0x78, 1, 0, 1);
			return 0;
		}
		hero->eyes.blink_frequency = 0x68;
		if (anim_switch) TransAnim(hero, CoreIdle(hero, 0), 0, -1.0f, 0);
		break;
	case HERO_STATE_TAUNT_SQUAT:
		hero->move.taper = hero->move.actualFromBehavior;
		hero->stateType = HERO_TYPE_IDLE;
		hero->desiredCam = 0;
		if (hero->hotspots.noStand && !hero->ground.offAny) {
			((void (*)(Hero *, s32, s32, s32, s32))((void **)hero->__vtable)[15])(hero, 0x78, 1, 0, 1);
			return 0;
		}
		TransAnim(hero, 0x58, 0, -4.0f, 0);
		break;
	case HERO_STATE_TAUNT_ASSPOINT:
		hero->move.taper = hero->move.actualFromBehavior;
		hero->stateType = HERO_TYPE_IDLE;
		hero->desiredCam = 0;
		if (hero->hotspots.noStand && !hero->ground.offAny) {
			((void (*)(Hero *, s32, s32, s32, s32))((void **)hero->__vtable)[15])(hero, 0x78, 1, 0, 1);
			return 0;
		}
		TransAnim(hero, 0x59, 0, -4.0f, 0);
		break;
	case HERO_STATE_TAUNT_ASSRUB:
		hero->move.taper = hero->move.actualFromBehavior;
		hero->stateType = HERO_TYPE_IDLE;
		hero->desiredCam = 0;
		if (hero->hotspots.noStand && !hero->ground.offAny) {
			((void (*)(Hero *, s32, s32, s32, s32))((void **)hero->__vtable)[15])(hero, 0x78, 1, 0, 1);
			return 0;
		}
		TransAnim(hero, 0x5a, 0, -4.0f, 0);
		break;
	case HERO_STATE_IDLE_TO_POS: {
		hero->stateType = HERO_TYPE_IDLE;
		hero->desiredCam = 0;
		register s128 zero __asm__("$0");
		hero->move.taper.v = zero;
		ScaleMotion(hero, 0.0f);
		hero->eyes.blink_frequency = 0x68;
		if (anim_switch) TransAnim(hero, CoreIdle(hero, 0), 0, -1.0f, 0);
		break;
	}
	case HERO_STATE_DEATH:
	case HERO_STATE_DEATH_NO_FALL:
		if (!hero->isLocal) hero->timers.endDeathEarly = 10;
		hero->stateType = HERO_TYPE_DEATH;
		hero->move.taper = hero->move.actualFromBehavior;
		hero->deathWasCalled = 0;
		hero->desiredCam = 0;
		if (anim_switch) {
			TransAnim(hero, 0x3a, 0, 12.0f, 0x18);
			PlayGetHitSound(hero);
		}
		break;
	case HERO_STATE_ELECTRIC_DEATH:
		hero->desiredCam = 0;
		hero->stateType = HERO_TYPE_DEATH;
		DecHitPoints(hero, 50.0f);
		hero->move.taper = hero->move.actualFromBehavior;
		hero->move.taper.v = VecLimitLen3(hero->move.taper.v, 0.058333337f);
		if (anim_switch) TransAnim(hero, 0x3b, 0, 12.0f, 0);
		break;
	case HERO_STATE_ELECTRIC_GET_HIT:
		hero->desiredCam = 0;
		hero->stateType = HERO_TYPE_GET_HIT;
		((void (*)(Hero *))((void **)hero->__vtable)[14])(hero);
		KillLongSounds(hero);
		if (anim_switch) TransAnim(hero, 0x3b, 0, 12.0f, 0);
		break;
	case HERO_STATE_ICEWATER_FREEZE: {
		hero->desiredCam = 0;
		hero->stateType = HERO_TYPE_DEATH;
		DecHitPoints(hero, 50.0f);
		register float water __asm__("$f1") = ((volatile Hero *)hero)->ground.waterHeight;
		register float speed __asm__("$f0") = ((volatile vec4f *)&hero->move.actual)->z;
		register float offset __asm__("$f3") = 0.37f;
		register float z __asm__("$f2") = ((volatile vec4f *)&hero->pos)->z;
		register float scale __asm__("$f4") = 0.2f;
		__asm__("");
		register s32 only __asm__("$2") = 1;
		__asm__("");
		register float height __asm__("$f1") = water - offset;
		register float limit __asm__("$f5") = -0.116666675f;
		register float rate __asm__("$f0") = speed * scale;
		hero->wrenchOnly = only;
		hero->surf.surfHeightSpeed = 0.0f;
		float depth = z - height;
		((volatile Hero *)hero)->surf.surfHeight = height;
		register float clamped __asm__("$f0") = rate >? limit;
		hero->surf.sinkRate = clamped;
		hero->surf.sinkDepth = depth;
		if (anim_switch) TransAnim(hero, 0x4b, 0, 11.0f, 0);
		break;
	}
	case HERO_STATE_DEATHSAND_SINK:
		hero->stateType = HERO_TYPE_QUICKSAND;
		hero->timers.collOff = 10000;
		hero->desiredCam = 0;
		if ((volatile s32 &)g_gameType == 1) PlaySound(hero, 0x3e, 0);
		else PlaySound(hero, 0x2b, 0);
		hero->eyes.blink_frequency = 0x68;
		if (anim_switch) TransAnim(hero, 0x39, 0, 8.0f, 0);
		break;
	case HERO_STATE_WAIT_FOR_RESURRECT: {
		hero->stateType = HERO_TYPE_DEATH;
		hero->desiredCam = 0;
		if (bootSettings.FirstPersonModeOn[hero->mpIndex] == 2) ToggleFPSMode(hero, 1);
		register s128 original __asm__("$2") = hero->pos.v;
		float x = vecLowFloat(original);
		s128 pos = original;
		register s32 outside __asm__("$3") = 0;
		if (x < 2.0f || x > 1021.0f ||
			bodyY(pos) < 2.0f || bodyY(pos) > 1021.0f ||
			bodyZ(pos) < 2.0f || bodyZ(pos) > 1021.0f) outside = 1;
		register s32 flag __asm__("$2") = (u8)outside;
		if (flag) {
			register s128 vx __asm__("vf1");
			register s128 vy __asm__("vf3");
			register s128 vz __asm__("vf2");
			VU0_OP("qmtc2.ni %1, %0" : "=j"(vx) : "r"(pos));
			register s32 bound2 __asm__("$4") = 0x40000000;
			register float bound0 __asm__("$2") = 2.0f;
			VU0_OP("qmtc2.ni %1, %0" : "=j"(vz) : "r"(bound0));
			register long bound4 __asm__("$2") = 0x40000000;
			VU0_OP("vmaxx.x %0, %0, %1x" : "+j"(vx) : "j"(vz));
			register float bound1 __asm__("$3") = 1021.0f;
			VU0_OP("qmtc2.ni %1, %0" : "=j"(vz) : "r"(bound1));
			VU0_ASM("vmove.xyzw %0, %1" : "=j"(vy) : "j"(vx));
			register long bound3 __asm__("$3") = 0x447f4000;
			VU0_ASM("sqc2 %1, %0" : "=m"(hero->pos.v) : "j"(vx));
			VU0_ASM("vminix.x %0, %0, %1x" : "+j"(vy) : "j"(vz));
			((volatile vec4 *)&hero->pos)->v = vy;
			VU0_OP("vmove.xyzw %0, %1" : "=j"(vz) : "j"(vy));
			VU0_OP("qmtc2.ni %1, %0" : "=j"(vx) : "r"(bound2));
			VU0_ASM("vmaxx.y %0, %0, %1x" : "+j"(vz) : "j"(vx));
			hero->pos.v = vz;
			VU0_ASM("qmtc2.ni %1, %0" : "=j"(vy) : "r"(bound3));
			VU0_OP("vminix.y %0, %0, %1x" : "+j"(vz) : "j"(vy));
			VU0_OP("vmove.xyzw %0, %1" : "=j"(vx) : "j"(vz));
			VU0_OP("qmtc2.ni %1, %0" : "=j"(vy) : "r"(bound4));
			VU0_OP("vmaxx.z %0, %0, %1x" : "+j"(vx) : "j"(vy));
			hero->pos.v = vx;
			register float bound5 __asm__("$2") = 1021.0f;
			VU0_OP("qmtc2.ni %1, %0" : "=j"(vz) : "r"(bound5));
			VU0_OP("vminix.z %0, %0, %1x" : "+j"(vx) : "j"(vz));
			hero->pos.v = vx;
		}
		break;
	}
	case HERO_STATE_IDLESURF: {
		hero->stateType = HERO_TYPE_SURF;
		hero->wrenchOnly = 1;
		hero->desiredCam = 0;
		hero->swim.plunge_bubbles = 0;
		if (hero->previousType == HERO_TYPE_SWIM) {
			SpawnWaterSplash(hero, 3, 10, 0);
			register s32 flags __asm__("$6");
			register WaterTile *water __asm__("$4") = WaterTiles;
			if (water) {
				flags = 0;
				register s128 p __asm__("$2") = hero->pos.v;
				register s32 tiles __asm__("$5") = WaterTileCnt;
				register s128 ybits __asm__("$3");
				MMI_ASM("prot3w %0, %1" : "=r"(ybits) : "r"(p) : "memory");
				register float y __asm__("$f13");
				VEC_LOW_ORDERED(y, ybits);
				register float amount __asm__("$f14") = 0.4f;
				register float x __asm__("$f12") = vecLowFloat(p);
				register float rate __asm__("$f15") = 0.3f;
				WaterTile_PutDrop(water, tiles, x, y, amount, rate, flags);
			}
		} else {
			register float plungeLimit __asm__("$f0") = -0.008333334f;
			if (((vec4f *)&hero->move.actual)->z < plungeLimit) {
				s32 count = (s32)(fastAbs(((vec4f *)&hero->move.actual)->z) * 300.0f);
				SpawnWaterSplash(hero, 3, count <? 40, 1);
				register s32 flags __asm__("$6") = 0;
				register WaterTile *water __asm__("$4") = WaterTiles;
				if (water) {
					register s128 p __asm__("$2") = hero->pos.v;
					register s32 tiles __asm__("$5") = WaterTileCnt;
					register s128 ybits __asm__("$3");
					MMI_OP("prot3w %0, %1" : "=r"(ybits) : "r"(p) : "memory");
					register float y __asm__("$f13");
					VEC_LOW_ORDERED(y, ybits);
					register float amount __asm__("$f14") = 0.5f;
					register float x __asm__("$f12") = vecLowFloat(p);
					register float rate __asm__("$f15") = -0.4f;
					WaterTile_PutDrop(water, tiles, x, y, amount, rate, flags);
				}
				hero->swim.plunge_bubbles = 75;
			}
		}
		register float drag __asm__("$f1") = 0.37f;
		register s32 bits __asm__("$2");
		register float water __asm__("$f4") = hero->ground.waterHeight;
		register float depth __asm__("$f2") = ((vec4f *)&hero->pos)->z;
		register float speed __asm__("$f0") = ((volatile vec4f *)&hero->move.actual)->z;
		depth -= water;
		register s128 motion __asm__("vf1");
		VU0_ASM("lqc2 %0, %1" : "=j"(motion) : "m"(hero->move.actualFromBehavior.v));
		register float level __asm__("$f3") = -0.12f;
		register float rate __asm__("$f0") = speed * drag;
		bits = fastZero();
		register float cap __asm__("$f1") = -0.116666675f;
		depth -= level;
		hero->surf.sinkRate = rate >? cap;
		hero->surf.sinkDepth = depth;
		hero->surf.surfHeight = water;
		((volatile Hero *)hero)->surf.minSwimTimer = 0;
		hero->surf.surfHeightSpeed = 0.0f;
		register s128 taper __asm__("vf2");
		register s128 zero __asm__("vf3");
		VU0_OP("vmove.xyzw %0, %1" : "=j"(taper) : "j"(motion));
		VU0_OP("qmtc2.ni %1, %0" : "=j"(zero) : "r"(bits));
		VU0_OP("vaddx.z %0, vf0, %1x" : "+j"(taper) : "j"(zero));
		hero->move.taper.v = taper;
		hero->move.taper.v = VecLimitLen3(hero->move.taper.v, 0.09166667f);
		hero->eyes.blink_frequency = 0x68;
		if (anim_switch) TransAnim(hero, 0x18, 0, 22.0f, 0);
		break;
	}
	case HERO_STATE_SWIMSURF:
		hero->stateType = HERO_TYPE_SURF;
		hero->wrenchOnly = 1;
		hero->surf.minSwimTimer = 45;
		hero->eyes.blink_frequency = 0x68;
		hero->desiredCam = 0;
		hero->swim.buoyancySpeed = 0.0f;
		if (anim_switch) TransAnim(hero, 0x19, 0, 17.0f, 0);
		break;
	case HERO_STATE_LOOK:
		hero->desiredCam = 4;
		hero->stateType = HERO_TYPE_IDLE;
		if (hero->previousType == HERO_TYPE_CROUCH) hero->lookAndCrouch = 1;
		FPS_ResetCameraHeight(hero);
		if (!hero->cycleFiring) {
			s32 anim = CoreIdle(hero, 1);
			if (hero->pMoby->animSeqId != anim && anim_switch) TransAnim(hero, anim, 0, 18.0f, 0);
		}
		break;
	case HERO_STATE_WALK:
	case HERO_STATE_WADE: {
		hero->stateType = HERO_TYPE_WALK;
		hero->desiredCam = 0;
		if (hero->previousType != HERO_TYPE_JUMP && hero->prePreviousType != HERO_TYPE_JUMP)
			hero->thrust.actual = RelativeXYComponent(hero, hero->move.actualFromBehavior);
		float thrust = hero->thrust.actual <? 0.116666675f;
		hero->walk.idealAngSet = 0;
		hero->walk.qturning = 0;
		hero->walk.idealTurnVec = hero->mtx.m_v0;
		hero->walk.idealTurnAng = hero->rot.z;
		hero->thrust.actual = thrust;
		GetIdealThrustFromPad(hero, 1.0f, 0);
		if (FastDiffRots(hero->rot.z, hero->turn.ideal) > 1.57079637f
				&& (hero->previousType == HERO_TYPE_JUMP || hero->previousState == HERO_STATE_SKID || hero->prePreviousState == HERO_STATE_SKID))
			hero->thrust.actual = 0.0f;
		hero->eyes.blink_frequency = 0x68;
		if (hero->hotspots.noStand && (!hero->ground.offAny || hero->ground.dist < 0.3f)) {
			((void (*)(Hero *, s32, s32, s32, s32))((void **)hero->__vtable)[15])(hero, 0x78, 1, 0, 1);
			return 0;
		}
		if (hero->inShallowWater || hero->state == HERO_STATE_WADE) {
			hero->state = HERO_STATE_WADE;
			TransAnim(hero, ((s32 *)hero->pMoby->pClass)[0x74 / 4] == 0 ? 6 : 11, 0, 8.0f, 0);
			break;
		}
		hero->subState = 0;
		hero->walk.ideal_motion = 0;
		hero->walk.long_trans = 0;
		if (anim_switch) {
			s32 frames = 8;
			if (IsTired(hero)) frames = 12;
			if (hero->prePreviousState == HERO_STATE_GLOVE_ATTACK || hero->previousState == HERO_STATE_GLOVE_ATTACK) frames = 15;
			if (hero->prePreviousState == HERO_STATE_THROW_SHURIKEN || hero->previousState == HERO_STATE_THROW_SHURIKEN) frames = 15;
			if (hero->previousState == HERO_STATE_COMBO_ATTACK || hero->previousState == HERO_STATE_FLAIL_ATTACK) frames = 13;
			if (hero->prePreviousState == HERO_STATE_FALL || hero->prePreviousState == HERO_STATE_SWING_FALL) frames = 18;
			if (hero->prePreviousType == HERO_TYPE_JUMP && hero->jump.land_timer >= 6) frames = 13;
			if (hero->stickStrength > 0.18f) hero->subState = -1;
			register s32 step __asm__("$2") = hero->subState;
			s32 animID = step + 6;
			s32 slot = 1;
			if (step >= 0) slot = step;
			s32 &transition = PlayerWalkStartFrames[slot];
			TransAnim(hero, animID, transition, frames, 0);
			s32 nextAnim = hero->subState + 6;
			if (hero->gadgets[0].id == 2 && nextAnim == 7)
				TransAnim(hero, 0x56, transition, frames, 0);
		}
		break;
	}
	case HERO_STATE_CHARGE: {
		s32 frames;
		hero->stateType = HERO_TYPE_CHARGE;
		hero->eyes.blink_frequency = 0x68;
		hero->move.behavior = hero->move.actual;
		hero->desiredCam = 0;
		hero->charge.hitEdge = 0;
		if (hero->gadgets[1].id != 0x11) {
			hero->preemptedGadgets[1] = hero->gadgets[1].id;
			hero->hudGadgets[1] = 0x11;
		}
		frames = -2;
		if (anim_switch) {
			TransAnim(hero, 0x17, 0, frames, 0);
		}
		break;
	}
	case HERO_STATE_WALK_TO_POS: {
		register s128 v __asm__("vf1");
		VU0_ASM("lqc2 %0, %1" : "=j"(v) : "m"(hero->move.actualFromBehavior.v));
		VU0_OP("vmul.xyzw %0, %0, %0" : "+j"(v));
		hero->stateType = HERO_TYPE_WALK;
		VU0_ASM("vaddy.x %0, %0, %0y" : "+j"(v));
		hero->desiredCam = 0;
		VU0_ASM("nop\n\tnop\n\tvsqrt Q, %0x" : : "j"(v));
		vec4 lengths[2];
		lengths[0].v = v;
		VU0_ASM("vwaitq\n\tvaddq.x %0, vf0, Q" : "=j"(v));
		((volatile u8 &)hero->gadgetsOff) = 1;
		register s32 speed __asm__("$4");
		VU0_OP("qmfc2.ni %0, %1" : "=r"(speed) : "j"(v));
		*(volatile s32 *)&hero->thrust.actual = (s32)speed;
		lengths[1].v = v;
		EndFiringAnim(hero);
		if (anim_switch) {
			TransAnim(hero, hero->subState + 6, PlayerWalkStartFrames[hero->subState], 8.0f, 0);
			s32 nextAnim = 6 + hero->subState;
			if (hero->gadgets[0].id == 2 && nextAnim == 7)
				TransAnim(hero, 0x56, PlayerWalkStartFrames[hero->subState], 8.0f, 0);
		}
		break;
	}
	case HERO_STATE_SKID:
		hero->stateType = HERO_TYPE_WALK;
		hero->move.taper = hero->move.actualFromBehavior;
		hero->desiredCam = 0;
		if (hero->hotspots.noStand && !hero->ground.offAny) {
			((void (*)(Hero *, s32, s32, s32, s32))((void **)hero->__vtable)[15])(hero, 0x78, 1, 0, 1);
			return 0;
		}
		if (IdleCycleFiringTransition(hero)) return 0;
		if (anim_switch) {
			s32 anim = 10;
			float frame = hero->anim.mayaFrm;
			if ((pMoby->animSeqId == 7 || pMoby->animSeqId == 0x56)
					&& frame > 3.0f && frame < 16.0f) anim = 9;
			TransAnim(hero, anim, 4, 9.0f, 0);
		}
		break;
	case HERO_STATE_SKID_TO_POS:
		hero->desiredCam = 0;
		hero->stateType = HERO_TYPE_WALK;
		hero->thrust.actual = RelativeXYComponent(hero, hero->move.actualFromBehavior);
		hero->move.taper = hero->move.actualFromBehavior;
		if (anim_switch) {
			s32 anim = 10;
			float frame = hero->anim.mayaFrm;
			if ((pMoby->animSeqId == 7 || pMoby->animSeqId == 0x56)
					&& frame > 3.0f && frame < 16.0f) anim = 9;
			TransAnim(hero, anim, 4, 9.0f, 0);
		}
		break;
	case HERO_STATE_PULLSHOT_ATTACH: {
		register HERO_TYPE_ENUM type __asm__("$2") = HERO_TYPE_PULL;
		register MobyInstance *anchor __asm__("$4") = hero->pullShot.pTarget;
		hero->desiredCam = 0;
		hero->stateType = type;
		register s128 pos __asm__("$3") = ((volatile vec4 *)&hero->pos)->v;
		register s128 target __asm__("$2") = ((volatile vec4 *)&anchor->pos)->v;
		register s128 tmp __asm__("$5");
		MMI_ASM("prot3w %0, %1" : "=r"(tmp) : "r"(pos));
		float py = vecLowFloat(tmp);
		s128 other;
		MMI_ASM("prot3w %0, %1" : "=r"(other) : "r"(target));
		float y = vecLowFloat(other) - py;
		float x = vecLowFloat(target) - vecLowFloat(pos);
		hero->turn.ideal = FastArcTan(x, y);
		hero->pullShot.connected = 0;
		if (anim_switch) TransAnim(hero, 0x21, 2, 5.0f, 0);
		break;
	}
	case HERO_STATE_PULLSHOT_PULL:
		hero->stateType = HERO_TYPE_PULL;
		hero->gadgetsOff = 1;
		hero->desiredCam = 0;
		break;
	case HERO_STATE_GRAPPLE_SHOOT: {
		register HERO_TYPE_ENUM type __asm__("$2") = HERO_TYPE_GRAPPLE;
		__asm__("");
		hero->desiredCam = 7;
		__asm__("");
		register MobyInstance *anchor __asm__("$4") = hero->grapple.pTarget;
		hero->stateType = type;
		register s128 pos __asm__("$3") = ((volatile vec4 *)&hero->pos)->v;
		register s128 target __asm__("$2") = ((volatile vec4 *)&anchor->pos)->v;
		register s128 tmp __asm__("$5");
		MMI_ASM("prot3w %0, %1" : "=r"(tmp) : "r"(pos));
		float py = vecLowFloat(tmp);
		s128 other;
		MMI_ASM("prot3w %0, %1" : "=r"(other) : "r"(target));
		register float ty __asm__("$f13") = vecLowFloatOrdered(other);
		register float tx __asm__("$f0") = vecLowFloatOrdered(target);
		float y = ty - py;
		register float px __asm__("$f12") = vecLowFloat(pos);
		float x = tx - px;
		hero->turn.ideal = FastArcTan(x, y);
		if (hero->previousState == HERO_STATE_GRIND_JUMP) hero->move.taper = hero->move.behavior;
		MobyInstance *rail = hero->ground.pMoby;
		GadgetBox *box = hero->pGadgetBox;
		if (rail && rail->oClass == 0x206b && FastDiffRots(hero->rot.z, rail->rot.z) < 0.785398185f) {
			MobyInstance *gun = hero->gadgets[0].pMoby;
			if (gun && gun->oClass == 0x20f7) GrindRailAttach(box, gun, rail);
			else GrindRailDetach(box, rail);
			hero->pLastGrindRail = rail;
		}
		if (anim_switch) TransAnim(hero, 0x21, 2, 5.0f, 0);
		break;
	}
	case HERO_STATE_GRAPPLE_PULL:
		hero->stateType = HERO_TYPE_GRAPPLE;
		hero->desiredCam = 7;
		hero->gadgetsOff = 1;
		hero->grapple.speed = 0.0f;
		hero->grapple.straightenOut = 0;
		if (anim_switch) TransAnim(hero, 0x22, 0, 10.0f, 0);
		break;
	case HERO_STATE_GRAPPLE_PULL_VEHICLE: {
		hero->stateType = HERO_TYPE_GRAPPLE;
		hero->desiredCam = 7;
		register s128 sum __asm__("vf3");
		VU0_OP("vmaxw.xyzw %0, vf0, vf0w" : "=j"(sum));
		hero->gadgetsOff = 1;
		hero->grapple.speed = 0.0f;
		hero->grapple.straightenOut = 0;
		register s128 distance __asm__("vf1") = hero->pos.v;
		register s128 target __asm__("vf2") = hero->grapple.pTarget->pos.v;
		VU0_ASM("vsub.xyz %0, %0, %1" : "+j"(distance) : "j"(target));
		VU0_ASM("vmul.xyzw %0, %0, %0" : "+j"(distance));
		VU0_ASM("vadday.x ACC, %1, %1y\n\tvmaddz.x %0, %0, %1z\n\tnop\n\tnop\n\tvsqrt Q, %0x"
			: "+j"(sum) : "j"(distance));
		vec4 lengths[2];
		lengths[0].v = sum;
		VU0_ASM("vwaitq\n\tvaddq.x %0, vf0, Q" : "=j"(distance));
		register s32 len __asm__("$6");
		VU0_ASM("qmfc2.ni %0, %1" : "=r"(len) : "j"(distance));
		*(s32 *)&hero->grapple.cableLen = (s32)len;
		lengths[1].v = distance;
		if (anim_switch) TransAnim(hero, 0x22, 1, 5.0f, 0);
		break;
	}
	case HERO_STATE_SWING: {
		hero->stateType = HERO_TYPE_SWING;
		hero->desiredCam = 7;
		u8 enabled = 1;
		hero->swing.pTarget = hero->swing.pNextTarget;
		hero->swing.connected = 0;
		hero->swing.radialSpeed = 0.0f;
		hero->swing.animScaleQueued = 0;
		hero->swing.firstSwing = enabled;
		hero->gadgetsOff = enabled;
		hero->swing.firstSwingSpeed = 0.0f;
		hero->swing.alignRotSpeed = 0.0f;
		hero->swing.radialGain = ((volatile float &)NtscPalAccelAdjuster) * 0.025f * hero->heroSpeedAdjuster;
		hero->swing.radialDamp = ((volatile float &)NtscPalAccelAdjuster) * 0.33f * hero->heroSpeedAdjuster;
		hero->swing.radialLimit = ((volatile float &)NtscPalSpeedPerSecAdjuster) * 11.0f * hero->heroSpeedAdjuster;
		hero->timers.noSwing = 0x28;
		register s128 zero __asm__("$0");
		*(s128 *)&hero->rotSpeed = zero;
		if (hero->swing.pTarget) {
			float *params = (float *)hero->swing.pTarget->pVar;
			float radial = ((volatile float &)hero->swing.radialSpeed);
			hero->swing.idealRadius = params[1];
			float speed = params[4];
			if (speed == radial) speed = params[3];
			params[5] = speed;
			speed = params[9];
			if (speed) hero->swing.radialGain = speed;
			float value10 = params[10];
			if (value10) hero->swing.radialDamp = value10;
			float value11 = params[11];
			if (value11) hero->swing.radialLimit = value11;
			register s128 pos __asm__("$3") = hero->pos.v;
			register s128 target __asm__("$2") = hero->swing.pTarget->pos.v;
			register s128 tmp __asm__("$5");
			MMI_ASM("prot3w %0, %1" : "=r"(tmp) : "r"(pos));
			float py = vecLowFloat(tmp);
			s128 other;
			MMI_ASM("prot3w %0, %1" : "=r"(other) : "r"(target));
			register float ty __asm__("$f13") = vecLowFloatOrdered(other);
			register float tx __asm__("$f0") = vecLowFloatOrdered(target);
			float y = ty - py;
			register float px __asm__("$f12") = vecLowFloat(pos);
			float x = tx - px;
			hero->swing.forwardAng = FastArcTan(x, y);
			register s128 sum __asm__("vf3");
			VU0_OP("vmaxw.xyzw %0, vf0, vf0w" : "=j"(sum));
			register s128 distance __asm__("vf1") = hero->pos.v;
			register s128 targetPos __asm__("vf2") = hero->swing.pTarget->pos.v;
			VU0_ASM("vsub.xyz %0, %0, %1" : "+j"(distance) : "j"(targetPos));
			VU0_ASM("vmul.xyzw %0, %0, %0" : "+j"(distance));
			VU0_ASM("vadday.x ACC, %1, %1y\n\tvmaddz.x %0, %0, %1z\n\tnop\n\tnop\n\tvsqrt Q, %0x"
				: "+j"(sum) : "j"(distance));
			vec4 lengths[2];
			lengths[0].v = sum;
			VU0_ASM("vwaitq\n\tvaddq.x %0, vf0, Q" : "=j"(distance));
			lengths[1].v = distance;
			register s32 len __asm__("$7");
			VU0_ASM("qmfc2.ni %0, %1" : "=r"(len) : "j"(distance) : "memory");
			*(s32 *)&hero->swing.curCableLen = (s32)len;
		}
		hero->swing.gravity = ((volatile float &)NtscPalAccelPerSecAdjuster) * 27.0f * hero->heroSpeedAdjuster;
		if (hero->previousType == HERO_TYPE_JUMP) hero->swing.gravity = hero->jump.gravity;
		else if (hero->previousType == HERO_TYPE_FALL) hero->swing.gravity = hero->fall.gravity;
		if (anim_switch) {
			TransAnim(hero, 0x1f, 0, 11.0f, 0);
			hero->anim.speed = 0.7f;
		}
		break;
	}
	case HERO_STATE_SWING_FALL: {
		hero->stateType = HERO_TYPE_FALL;
		hero->desiredCam = 7;
		hero->move.behavior = hero->move.actualFromBehavior;
		register s128 zero __asm__("$0");
		*(s128 *)&hero->rotSpeed = zero;
		if (anim_switch) TransAnim(hero, 0x14, 0, 15.0f, 0);
		break;
	}
	case HERO_STATE_GRIND: {
		hero->stateType = HERO_TYPE_GRIND;
		hero->desiredCam = 3;
		hero->eyes.blink_frequency = 0x68;
		hero->grind.pathDir = 1;
		hero->grind.EOPtime = 0;
		hero->grind.noGroundTime = 0;
		hero->grind.heroAngOfs = 0.0f;
		hero->grind.animDir = 0;
		if (hero->previousType != HERO_TYPE_GRIND) {
			hero->grind.slopeSpeed = 0.0f;
			hero->grind.leanDir = -1;
			hero->grind.userSpeed = 0.0f;
		}
		vec4 lengths[2];
		struct pathSample {
			/* 0x00 */ vec4 forwardPos;
			/* 0x10 */ s32 curNode;
			/* 0x14 */ float curSegLen;
			/* 0x20 */ vec4 norm;
		} sample;
		sample.curNode = hero->grind.curNode;
		sample.curSegLen = hero->grind.curSegLen;
		hero->grind.twirlRot = 0.0f;
		hero->grind.twirlRotSpeed = 0.0f;
		hero->grind.twirlCamOn = 0;
		hero->grind.grappleTrigger = 0;
		hero->grind.onRamp = 0;
		hero->grind.rampTrigger = 0;
		hero->grind.rampJumpQueued = 0;
		GetPathPoint(hero->grind.pPath, sample.forwardPos, sample.curNode, sample.curSegLen, 1.0f, hero->grind.wrap);
		register s128 one __asm__("vf2");
		register s128 initial __asm__("vf4");
		s128 dir;
		register s128 delta __asm__("vf1");
		register s128 temp __asm__("vf3");
		temp = hero->pos.v;
		VU0_ASM("vmaxw.xyzw %0, vf0, vf0w" : "=j"(one));
		register s128 forward __asm__("vf1") = sample.forwardPos.v;
		VU0_ASM("vsub.xyz %0, %0, %1" : "+j"(forward) : "j"(temp));
		VU0_ASM("vmove.xyzw %0, %1" : "=j"(initial) : "j"(forward));

		VU0_ASM("vmove.xyzw %0, %1" : "=&j"(dir) : "j"(initial));
		VU0_ASM("vmul.xyzw %0, %1, %1" : "=j"(delta) : "j"(dir));
		VU0_ASM("vadday.x ACC, %1, %1y\n\tvmaddz.x %0, %0, %1z\n\tnop\n\tnop\n\tvsqrt Q, %0x" : "+j"(one) : "j"(delta));
		lengths[0].v = one;
		VU0_ASM("vwaitq\n\tvaddq.x %0, vf0, Q" : "=j"(delta));
		register float minLen __asm__("$f1") = 0.001f;
		s128 magnitude = delta;
		lengths[1].v = delta;
		register s128 unit __asm__("vf5");
		VU0_OP("vmaxw.xyzw %0, vf0, vf0w" : "=j"(unit));
		if (vecLowFloat(magnitude) > minLen) {
			register s128 sq __asm__("vf1");
			s32 bits;

			VU0_ASM("vmul.xyzw %0, %1, %1" : "=j"(sq) : "j"(initial));
			register vec4 *norm __asm__("$3") = &sample.norm;
			VU0_ASM("vadday.x ACC, %0, %0y" : : "j"(sq) : "memory");
			norm->v = initial;
			VU0_ASM("vmaddz.x %0, %1, %0z" : "+j"(sq) : "j"(unit));
			VU0_ASM("qmfc2.ni %0, %1" : "=r"(bits) : "j"(sq));
			lengths[0].v = sq;
			VU0_ASM("nop\n\tnop\n\tvrsqrt Q, vf0w, %0x" : : "j"(sq));
			if ((s32)bits) {
				VU0_ASM("vwaitq");
				s128 scaled;
				VU0_ASM("lqc2 %0, 0(%1)\n\tvmulq.xyz %0, %0, Q" : "=j"(scaled) : "r"(norm) : "memory");
				norm->v = scaled;
			} else {
				VU0_ASM("vsub.xyz %0, vf0, vf0" : "=j"(sq));
				VU0_ASM("sqc2 %1, %0" : "=m"(sample.norm.v) : "j"(sq));
				lengths[1].v = sq;
			}
			dir = sample.norm.v;
			if (((volatile s32 &)hero->previousType) != HERO_TYPE_GRIND) {
				VU0_ASM("vmul.xyzw %0, %1, %2" : "=j"(sq) : "j"(hero->move.actual.v), "j"(dir));
				VU0_ASM("vadday.x ACC, %0, %0y" : : "j"(sq));
				VU0_ASM("vmaddz.x %0, %1, %0z" : "+j"(sq) : "j"(unit));
				lengths[0].v = sq;
				register s32 userSpeed __asm__("$8");
				VU0_OP("qmfc2.ni %0, %1" : "=r"(userSpeed) : "j"(sq) : "memory");
				*(s32 *)&hero->grind.userSpeed = userSpeed;
			}
		}
		if (hero->grind.pTarget) {
			register s128 pos __asm__("$3") = ((volatile vec4 *)&hero->pos)->v;
			register s128 target __asm__("$2") = ((volatile vec4 *)&hero->grind.pTarget->pos)->v;
			register s128 tmp __asm__("$5");
			MMI_ASM("prot3w %0, %1" : "=r"(tmp) : "r"(pos));
			register float py __asm__("$f13") = vecLowFloat(tmp);
			s128 other;
			MMI_ASM("prot3w %0, %1" : "=r"(other) : "r"(target));
			register float targetY __asm__("$f1") = vecLowFloat(other);
			float y = targetY - py;
			register float posX __asm__("$f12") = vecLowFloat(pos);
			register float targetX __asm__("$f0") = vecLowFloat(target);
			float x = targetX - posX;
			float angle = FastArcTan(x, y);
			register s128 facingBits __asm__("$9");
			VU0_OP("qmfc2.ni %0, %1" : "=r"(facingBits) : "j"(dir));
			register s128 fy __asm__("$2");
			MMI_ASM("prot3w %0, %1" : "=r"(fy) : "r"(facingBits));
			register float facingY __asm__("$f13") = vecLowFloat(fy);
			register float facingX __asm__("$f12") = vecLowFloat(facingBits);
			float facing = FastArcTan(facingX, facingY);
			if (FastDiffRots(angle, FastAddRots(hero->grind.heroAngOfs, facing)) > 1.5707964f) {
				hero->grind.heroAngOfs = 1.5707964f;
				hero->grind.animDir = 1;
			}
		}
		s32 next = StepPathNode(hero->grind.pPath, hero->grind.curNode, hero->grind.pathDir, hero->grind.wrap);
		vec4 *nextPos = &hero->grind.pPath->nodes[next];
		register s128 node __asm__("vf1") = nextPos->v;
		VU0_ASM("vsub.xyz %0, %0, %1" : "+j"(node) : "j"(hero->pos.v));
		s128 line;
		VU0_OP("qmfc2.ni %0, %1" : "=r"(line) : "j"(node));
		register s128 ly __asm__("$2");
		MMI_ASM("prot3w %0, %1" : "=r"(ly) : "r"(line));
		float lineY = vecLowFloat(ly);
		float pathAngle = FastArcTan(vecLowFloat(line), lineY);
		register s128 startLine __asm__("vf2");
		VU0_ASM("qmtc2.ni %1, %0" : "=j"(startLine) : "r"(line));
		hero->grind.ang = pathAngle;
		register s128 flat __asm__("vf1");
		VU0_ASM("vmul.xyzw %0, %1, %1" : "=j"(flat) : "j"(startLine));
		VU0_ASM("vaddy.x %0, %0, %0y" : "+j"(flat));
		VU0_ASM("nop\n\tnop\n\tvsqrt Q, %0x" : : "j"(flat));
		lengths[0].v = flat;
		VU0_ASM("vwaitq\n\tvaddq.x %0, vf0, Q" : "=j"(flat));
		register s128 lz __asm__("$2");
		MMI_ASM("pextuw %0, $0, %1" : "=r"(lz) : "r"(line));
		float lineZ = vecLowFloat(lz);
		register s128 flatBits __asm__("$3");
		VU0_ASM("qmfc2.ni %0, %1" : "=r"(flatBits) : "j"(flat));
		lengths[1].v = flat;
		hero->grind.slope = FastArcTan(vecLowFloat(flatBits), lineZ);
		if (FastDiffRots(hero->grind.ang, hero->camera->rot.z) > 1.5707964f) hero->grind.heroAngOfs = 3.1415927f;
		if (anim_switch) TransAnim(hero, 0x6b, 0, 6.0f, 0);
		break;
	}
	case HERO_STATE_GRIND_HIT: {
		hero->stateType = HERO_TYPE_GRIND;
		hero->desiredCam = 0;
		if (!hero->grind.EOPtime) {
			if (hero->grind.cdo) {
				DecHitPoints(hero, hero->grind.cdo->damageHp);
				hero->grind.cdo = 0;
			} else if (Level == 0xe) DecHitPoints(hero, 10.0f);
			else DecHitPoints(hero, 3.0f);
		}
		PlaySound(hero, 0x14, 0);
		if (hero->hitPoints <= 0.0f) {
			register s128 move __asm__("$2") = hero->move.behavior.v;
			register s128 tmp __asm__("$3");
			MMI_ASM("prot3w %0, %1" : "=r"(tmp) : "r"(move));
			register float my __asm__("$f13") = vecLowFloatOrdered(tmp);
			float mx = vecLowFloatOrdered(move);
			float angle = FastArcTan(mx, my);
			angle = FastAddRots(angle, 3.1415927f);
			angle = FastAddRots(angle, MB_randRange2(0.5235988f, 0.61086524f));
			register s128 trig __asm__("$5");
			register s128 sinCosVu __asm__("vf15");
			register s32 rad __asm__("$5") = floatBits(angle);
			register s128 high __asm__("$3");
			VU0_OP("qmtc2.ni %3, %1\n\tvcallms %4\n\tqmfc2.i %0, %1\n\taddiu $4, $0, 0\n\taddiu $2, $0, 0\n\tpextlw %2, $4, $2" : "=r"(trig), "=j"(sinCosVu), "=r"(high) : "r"(rad), "i"(VU0_SIN_COS) : "$2", "$4");
			float speed = ((volatile float &)hero->grind.speed) * 0.7f;
			register s128 ty __asm__("$2");
			MMI_ASM("prot3w %0, %1" : "=r"(ty) : "r"(trig));
			register float x __asm__("$f2") = vecLowFloat(trig);
			register float y __asm__("$f3") = vecLowFloat(ty);
			register s128 motion __asm__("vf1");
			VU0_ASM("lqc2 %0, %1" : "=j"(motion) : "m"(hero->move.actualFromBehavior.v));
			register s128 z __asm__("vf3");
			register s32 up __asm__("$5") = 0x3d99999a;
			__asm__("");
			vec4f sinCos;
			register s128 xy __asm__("$2");
			register s128 movement __asm__("vf2");
			register s32 xBits __asm__("$8");
			register s32 yBits __asm__("$9");
			register float xs __asm__("$f0") = x * speed;
			__asm__("");
			register s32 time __asm__("$4") = ((volatile Hero *)hero)->grind.EOPtime;
			register float ys __asm__("$f1") = y * speed;
			sinCos.x = x;
			((volatile vec4f &)sinCos).y = y;
			__asm__("");
			VU0_OP("qmtc2.ni %1, %0" : "=j"(z) : "r"(up));
			FLOAT_BITS_REG(xBits, xs);
			register s32 early __asm__("$4") = time < 0x10;
			FLOAT_BITS_ORDERED(yBits, ys);
			MMI_OP("pextlw %0, %1, %2" : "=r"(xy) : "r"(xBits), "r"(yBits));
			MMI_OP("pcpyld %0, %0, %1" : "+r"(high) : "r"(xy));
			VU0_OP("qmtc2.ni %1, %0" : "=j"(movement) : "r"(high));
			VU0_OP("vmove.xyz %0, %1" : "+j"(motion) : "j"(movement));
			hero->move.actualFromBehavior.v = motion;
			VU0_OP("vaddx.z %0, vf0, %1x" : "+j"(motion) : "j"(z));
			hero->move.actualFromBehavior.v = motion;
			if (!early) hero->hitPoints = hero->hitPoints >? 2.0f;
			hero->pMoby->collDamage = 0xff;
			typedef s32 (*initFn)(Hero *, s32, s32, bool, bool);
			((initFn *)hero->__vtable)[15](hero, HERO_STATE_GET_HIT, 1, false, true);
			hero->timers.noGrind = 0x96;
			hero->timers.noLedge = 0x46;
			return 0;
		}
		hero->timers.postHitInvinc = 0x78;
		if (((volatile s32 &)g_gameType) != 1 && !bootSettings.FirstPersonModeOn[hero->mpIndex])
			hero->timers.postHitInvinc = 0xb4;
		register float launchSpeed __asm__("$2") = 0.1833333373f;
		register s128 behavior __asm__("vf1");
		register s128 zero __asm__("vf2");
		register s128 z __asm__("vf3");
		VU0_OP("qmtc2.ni %1, %0" : "=j"(zero) : "rJ"(0));
		VU0_ASM("qmtc2.ni %1, %0" : "=j"(z) : "r"(launchSpeed));
		register float cap __asm__("$f2") = 0.041666668f;
		register float user __asm__("$f0") = hero->grind.userSpeed;
		VU0_OP("vmove.xyzw %0, %1" : "=j"(behavior) : "j"(zero));
		VU0_OP("vaddx.z %0, vf0, %1x" : "+j"(behavior) : "j"(z));
		register s128 bits __asm__("$3");
		hero->grind.getHitSpeed = cap;
		VU0_OP("qmfc2.ni %0, %1" : "=r"(bits) : "j"(behavior) : "memory");
		user = user <? cap;
		register s128 hi __asm__("$2");
		MMI_OP("pextuw %0, $0, %1" : "=r"(hi) : "r"(bits));
		float launch = vecLowFloatOrdered(hi);
		register s128 motion __asm__("vf1");
		VU0_ASM("lqc2 %0, %1" : "=j"(motion) : "m"(hero->move.actualFromBehavior.v));
		register s32 vertical __asm__("$4");
		FLOAT_BITS_ORDERED(vertical, launch);
		register s32 speedZ __asm__("$2") = vertical;
		hero->grind.userSpeed = user;
		hero->grind.slopeSpeed = 0.0f;
		VU0_OP("qmtc2.ni %1, %0" : "=j"(z) : "r"(speedZ));
		VU0_OP("vaddx.z %0, vf0, %1x" : "+j"(motion) : "j"(z));
		register s128 clear __asm__("$0");
		hero->move.actual.v = clear;
		VU0_ASM("sqc2 %1, %0" : "=m"(hero->move.actualFromBehavior.v) : "j"(motion));
		hero->move.behavior.v = bits;
		if (anim_switch) TransAnim(hero, 0x34, 2, -3.0f, 0);
		break;
	}
	case HERO_STATE_LEDGE_GRAB: {
		register s32 camera __asm__("$2") = 0xd;
		((volatile s32 &)hero->desiredCam) = camera;
		float height = ((volatile vec4f *)&hero->pos)->z;
		((volatile Hero *)hero)->stateType = HERO_TYPE_LEDGE;
		__asm__ volatile("" : : : "memory");
		s32 jumpType = HERO_TYPE_JUMP;
		__asm__ volatile("" : : "r"(jumpType) : "memory");
		((volatile u8 &)hero->forceSwingSwitch) = 0;
		float gravity = ((volatile float &)NtscPalAccelPerSecAdjuster) * 22.0f * hero->heroSpeedAdjuster;
		hero->ledge.camHeight = height;
		hero->ledge.gravity = gravity;
		if (hero->previousType == jumpType) {
			hero->ledge.gravity = hero->jump.gravity;
			hero->ledge.camHeight = hero->jump.camHeight;
		}
		hero->hideWeapon = 1;
		hero->gadgetsOff = 1;
		if (hero->gadgets[0].id == 3) EndFiringAnim(hero);
		if (anim_switch) {
			if (hero->move.speed2D > 0.058333337f) TransAnim(hero, 0x46, 0, 9.0f, 0);
			else TransAnim(hero, 0x46, 1, 11.0f, 0);
		}
		if (hero->isLocal) {
			LocalHero *local = (LocalHero *)hero;
			tNW_PlayerStateMessage msg;
			tNW_Info *nw = &g_nwInfo;
			register s128 pos __asm__("$2") = ((volatile vec4 *)&hero->pos)->v;
			register u8 index __asm__("$4") = *(volatile u8 *)&hero->mpIndex;
			register u8 seq __asm__("$6") = local->curPadMsgSequenceNum;
			register s128 zb __asm__("$3");
			MMI_ASM("pextuw %0, $0, %1" : "=r"(zb) : "r"(pos));
			float z;
			VEC_LOW_STORED(z, zb);
			register u8 frame __asm__("$5") = *(volatile u8 *)&local->curPadMsgFrame;
			register float x __asm__("$f1") = vecLowFloat(pos);
			register float rx __asm__("$f4") = ((volatile Hero *)hero)->rot.x;
			register s128 yb __asm__("$7");
			MMI_ASM("prot3w %0, %1" : "=r"(yb) : "r"(pos) : "memory");
			float y;
			VEC_LOW_STORED(y, yb);
			register u8 stateByte __asm__("$3") = 0x17;
			register float ry __asm__("$f3") = hero->rot.y;
			register float rz __asm__("$f2") = hero->rot.z;
			s32 onlyLocal = nw->onlyLocalPlayers;
			msg.netPlayerIndex = index;
			msg.newState = stateByte;
			msg.seqNum = seq;
			msg.frame = frame;
			msg.pos.x = x;
			msg.pos.y = y;
			msg.pos.z = z;
			msg.rot.x = rx;
			msg.rot.y = ry;
			msg.rot.z = rz;
			if (!onlyLocal)
				NetSendApplicationMessage((u8)nw->m_RussiaHouseTransportFlagHack, nw->MyConnectionIndex, -1, playerStateMessageId[0], sizeof(msg), &msg);
		}
		break;
	}
	case HERO_STATE_LEDGE_IDLE:
		hero->stateType = HERO_TYPE_LEDGE;
		hero->desiredCam = 0xd;
		hero->hideWeapon = 1;
		hero->gadgetsOff = 1;
		hero->eyes.blink_frequency = 0x68;
		if (anim_switch) TransAnim(hero, 0x47, 0, 6.0f, 0);
		break;
	case HERO_STATE_LEDGE_TRAVERSE_LEFT:
		hero->stateType = HERO_TYPE_LEDGE;
		hero->desiredCam = 0xd;
		hero->hideWeapon = 1;
		hero->gadgetsOff = 1;
		if (anim_switch) TransAnim(hero, 0x49, 0, 6.0f, 0);
		break;
	case HERO_STATE_LEDGE_TRAVERSE_RIGHT:
		hero->stateType = HERO_TYPE_LEDGE;
		hero->desiredCam = 0xd;
		hero->hideWeapon = 1;
		hero->gadgetsOff = 1;
		if (anim_switch) TransAnim(hero, 0x4a, 0, 6.0f, 0);
		break;
	case HERO_STATE_SLOPESLIDE:
		hero->stateType = HERO_TYPE_FALL;
		hero->move.behavior = hero->move.actualFromBehavior;
		hero->desiredCam = 0;
		if (anim_switch) TransAnim(hero, 0x14, 0, 18.0f, 0);
		break;
	case HERO_STATE_FALL:
	case HERO_STATE_DEATH_FALL:
		hero->stateType = HERO_TYPE_FALL;
		hero->desiredCam = 0;
		if (hero->state == HERO_STATE_DEATH_FALL) hero->stateType = HERO_TYPE_DEATH;
		hero->fall.gravity = ((volatile float &)NtscPalAccelPerSecAdjuster) * 22.0f * hero->heroSpeedAdjuster;
		hero->fall.xyDecel = ((volatile float &)NtscPalAccelPerSecAdjuster) * 7.0f * hero->heroSpeedAdjuster;
		if (hero->state == HERO_STATE_DEATH_FALL) {
			if (playDeathSound) {
				s16 oClass = hero->pMoby->oClass;
				if (oClass == 0x251c || oClass == 0x2580 || oClass == 0x23f7)
					hero->deathFallChannel = PlaySound(hero, 0xe, 0x20);
				hero->fall.xRotSpeedIdeal = MB_randRange2(0.052359883f, 0.072722055f);
				hero->fall.yRotSpeedIdeal = MB_randRange2(0.052359883f, 0.072722055f);
			} else {
				hero->fall.gravity = 0.0f;
				hero->subState = 8;
				float accel = ((volatile float &)NtscPalAccelPerSecAdjuster);
				hero->fall.xRotSpeedIdeal = 0.0f;
				hero->fall.yRotSpeedIdeal = 0.0f;
				hero->fall.xyDecel = accel * 7.0f * hero->heroSpeedAdjuster;
			}
		}
		hero->eyes.blink_frequency = 0x68;
		hero->move.behavior.v = hero->move.actualFromBehavior.v;
		hero->subState = 0;
		if (anim_switch) {
			if (hero->ground.dist > 1.75f) {
				TransAnim(hero, 0x14, 0, 12.0f, 0);
				hero->subState = 1;
			} else TransAnim(hero, 0x14, 0, 10.0f, 0);
		}
		break;
	case HERO_STATE_SKYDIVE: {
		register HERO_TYPE_ENUM kind __asm__("$2") = HERO_TYPE_SKYDIVE;
		hero->stateType = kind;
		hero->desiredCam = 0;
		register s128 stopped __asm__("$2");
		MMI_ASM("por %0, $0, $0" : "=r"(stopped));
		hero->move.behavior.v = stopped;
		if (anim_switch) TransAnim(hero, 0x6f, 0, 7.0f, 0);
		break;
	}
	case HERO_STATE_GLIDE: {
		hero->stateType = HERO_TYPE_GLIDE;
		hero->eyes.blink_frequency = 0x68;
		hero->desiredCam = 0;
		float speed = ((volatile float &)NtscPalSpeedPerSecAdjuster) * 4.5f * hero->heroSpeedAdjuster;
		if (hero->move.speed > speed) ScaleMotion(hero, speed / hero->move.speed);
		hero->glideDescentRate = 0.0f;
		hero->move.behavior.v = hero->move.actual.v;
		s32 ticks = -2;
		if (anim_switch) {
			TransAnim(hero, 0x6e, 0, (float)ticks, 0);
		}
		break;
	}
	case HERO_STATE_JUMP:
	case HERO_STATE_RUN_JUMP:
	case HERO_STATE_LONG_JUMP:
	case HERO_STATE_FLIP_JUMP:
	case HERO_STATE_JINK_JUMP:
	case HERO_STATE_ROCKET_JUMP:
	case HERO_STATE_DOUBLE_JUMP:
	case HERO_STATE_HELI_JUMP:
	case HERO_STATE_CHARGE_JUMP:
	case HERO_STATE_WALL_JUMP:
	case HERO_STATE_WATER_JUMP:
	case HERO_STATE_LEDGE_JUMP:
	case HERO_STATE_GRIND_JUMP:
	case HERO_STATE_GRIND_SWITCH_JUMP:
	case HERO_STATE_LAVA_JUMP:
	case HERO_STATE_GRIND_JUMP_TURN:
	case HERO_STATE_JUMP_TO_POS:
	case HERO_STATE_QUICKSAND_JUMP:
	case HERO_STATE_MAGNE_JUMP:
	case HERO_STATE_MOON_JUMP: {
		if (hero->state != HERO_STATE_MOON_JUMP && hero->ground.pMoby && (hero->ground.onGood || hero->ground.offGood < 6)) {
			typedef s32 (*jumpPadCheck)(MobyInstance *);
			jumpPadCheck *pad = (jumpPadCheck *)MobyGetInterface(hero->ground.pMoby->oClass, 4, 4);
			if (pad && (*pad)(hero->ground.pMoby)) {
				register MobyInstance *platform __asm__("$2") = hero->ground.pMoby;
				register float posZ __asm__("$f1") = ((volatile vec4f *)&hero->pos)->z;
				float groundZ = ((volatile vec4f *)&platform->pos)->z;
				register float delta __asm__("$f1") = posZ - groundZ;
				register s32 mode __asm__("$3") = g_gameType;
				register s32 multiplayer __asm__("$2") = 1;
				if (mode != multiplayer || delta <= 3.0f) {
					((void (*)(Hero *, s32, s32, s32, s32))((void **)hero->__vtable)[15])(hero, 0x83, 1, 0, 1);
					return 0;
				}
			}
		}
		if (hero->hotspots.noStand && hero->timers.stuck < 15 && (!hero->ground.offAny || hero->ground.dist < 1.0f)) {
			((void (*)(Hero *, s32, s32, s32, s32))((void **)hero->__vtable)[15])(hero, 0x78, 1, 0, 1);
			return 0;
		}
		if (hero->state != HERO_STATE_MAGNE_JUMP && hero->ground.magnetic == 1 && state != HERO_STATE_DOUBLE_JUMP && state != HERO_STATE_LAVA_JUMP && !SphericalCageMatch) {
			((void (*)(Hero *, s32, s32, s32, s32))((void **)hero->__vtable)[15])(hero, 0x70, 1, 0, 1);
			return 0;
		}
		if (hero->previousState == HERO_STATE_WALL_JUMP && !hero->wallJumpHeightFactor) ++hero->wallJumpChainCnt;
		else hero->wallJumpChainCnt = 0;
		if (hero->timers.noJumps) {
			hero->state = hero->previousState;
			hero->subState = oldSubState;
			hero->timers.state = hero->previousStateTimer;
			return 0;
		}
		hero->stateType = HERO_TYPE_JUMP;
		if (state == HERO_STATE_GRIND_JUMP || state == HERO_STATE_GRIND_SWITCH_JUMP || state == HERO_STATE_GRIND_JUMP_TURN) hero->desiredCam = 3;
		else hero->desiredCam = 0x50;
		if (hero->state == HERO_STATE_JUMP || hero->state == HERO_STATE_HELI_JUMP || hero->state == HERO_STATE_ROCKET_JUMP ||
			(hero->state == HERO_STATE_FLIP_JUMP && hero->previousType != HERO_TYPE_JUMP) || hero->state == HERO_STATE_JUMP_TO_POS) {
			s32 groundType = hero->hotspots.groundType;
			PlayFootStep(hero, groundType, 0, 0, 30);
			PlayFootStep(hero, groundType, 1, 0, 30);
		}
		hero->move.behavior = hero->move.actualFromBehavior;
		if (hero->state != HERO_STATE_WATER_JUMP && hero->hotspots.water) {
			register float water __asm__("$f0") = ((volatile Hero *)hero)->ground.waterHeight;
			register float z __asm__("$f2") = ((vec4f *)&hero->pos)->z;
			__asm__ volatile("" : : "f"(z));
			register float offset __asm__("$f1") = 0.5f;
			if (splashActive(belowHeight(z, water + offset))) SpawnWaterSplash(hero, 3, 16, 0);
		}
		{
			register Hero *actor __asm__("$4") = hero;
			register s32 current __asm__("$2") = hero->state;
			HERO_STATE_ENUM check = HERO_STATE_QUICKSAND_JUMP;
			if (current == check) PlaySound(actor, 8, 0);
		}
		float camHeight = ((vec4f *)&hero->pos)->z;
		((volatile Hero *)hero)->jump.descend = 0;
		// Keep the jump reset constants in $2-$5 after the position load and descend reset.
		__asm__ volatile("" : : "m"(hero->pos.v), "m"(hero->jump.descend) : "$2", "$3", "$4", "$5");
		((volatile Hero *)hero)->jump.camHeight = camHeight;
		((volatile Hero *)hero)->jump.land_timer = 0;
		{ float &adjustment = NtscPalAccelPerSecAdjuster; hero->jump.gravity = adjustment * 29.7f * hero->heroSpeedAdjuster; }
		hero->jump.up_thrust = 0.0f;
		hero->jump.up_thrust_total = 0.0f;
		hero->jump.useNonParabAscent = 0;
		hero->jump.nonParab.thrustStageIndex = -1;
		{ float &adjustment = NtscPalAccelPerSecAdjuster; hero->jump.accel = adjustment * 20.0f * hero->heroSpeedAdjuster; }
		{ float &adjustment = NtscPalAccelPerSecAdjuster; hero->jump.decel = adjustment * 11.0f * hero->heroSpeedAdjuster; }
		((volatile Hero *)hero)->jump.minTimeToFall = 70;
		hero->jump.onIce = hero->hotspots.ice;
		hero->jump.bailoutSafetyTime = 80;
		((volatile Hero *)hero)->jump.fallThresh = 2.5f;
		hero->jump.minForwardThrust = 0;
		hero->jump.gloveAttackOk = 0;
		hero->jump.flipJumpOk = 0;
		hero->jump.doubleJumpOk = 0;
		hero->jump.minTimeToGlide = 0;
		hero->jump.animMayaScale = 0.5f;
		{ float &adjustment = NtscPalSpeedPerSecAdjuster; hero->jump.maxXySpeed = adjustment * 7.25f * hero->heroSpeedAdjuster * hero->movementSpeedModifier; }
		hero->jump.nonParab.descendGravity = 0.0f;
		{ float &adjustment = NtscPalSpeedPerSecAdjuster; hero->jump.turnSpeed = adjustment * 15.009831f * hero->heroSpeedAdjuster; }
		{ float &adjustment = NtscPalSpeedPerSecAdjuster; hero->jump.maxFallSpeed = adjustment * 50.0f * hero->heroSpeedAdjuster; }
		hero->jump.noGlide = 0;
		hero->wallJumpAngLimiter = 0;

		if (hero->state == HERO_STATE_JUMP || hero->state == HERO_STATE_JUMP_TO_POS) {
			hero->jump.ideal_height = 1.42f;
			hero->jump.pushOffTime = 1;
			hero->jump.coll_bot = 0.6f;
			hero->jump.peakFrm = 18.0f;
			hero->jump.landFrm = 27.0f;
			hero->jump.gameLandFrm = 19.0f;
			hero->jump.maxHeight = 2.7f;
			hero->jump.minHeight = 1.42f;
			hero->jump.maxUpTime = 17;
			hero->jump.gloveAttackOk = 1;
			hero->jump.doubleJumpOk = hero->jump.flipJumpOk = 1;
			hero->jump.nonParab.descendGravity = hero->jump.gravity * 1.17f;
		} else if (hero->state == HERO_STATE_MOON_JUMP) {
			hero->move.actual.v = 0;
			hero->move.behavior.v = 0;
			// The EE sq at 0x1784 clears the aligned quadword containing thrust.
			*(s128 *)&hero->thrust.actual = 0;
			hero->move.forwardSpeed = 0.0f;
			hero->jump.ideal_height = hero->moonJumpIdealHeight;
			hero->jump.minTimeToGlide = 1200;
			hero->jump.pushOffTime = 1;
			hero->jump.coll_bot = 0.6f;
			hero->jump.peakFrm = 18.0f;
			hero->jump.landFrm = 27.0f;
			hero->jump.gameLandFrm = 19.0f;
			hero->jump.maxHeight = hero->moonJumpIdealHeight + 0.5f;
			hero->jump.minHeight = hero->moonJumpIdealHeight;
			hero->jump.maxUpTime = 17;
			hero->jump.bailoutSafetyTime = 400;
			hero->jump.fallThresh = 300.0f;
			hero->jump.gravity = hero->moonJumpGravity * 0.00027777778f;
			hero->jump.minTimeToFall = 1200;
			hero->jump.maxXySpeed = hero->movementSpeedModifier * 0.116666675f;
			if (hero->isLocal && hero->fps.active != 2) {
				CreateMotionBlur(hero->pMoby, hero->motionBlur);
				AddMotionBlurElem(hero->motionBlur, 70, 2, 0.0f);
				AddMotionBlurElem(hero->motionBlur, 35, 4, 0.0f);
				AddMotionBlurElem(hero->motionBlur, 17, 6, 0.0f);
			}
		} else if (hero->state == HERO_STATE_WATER_JUMP) {
			hero->jump.ideal_height = 0.1f;
			hero->jump.pushOffTime = 2;
			hero->jump.coll_bot = 0.6f;
			hero->jump.peakFrm = 18.0f;
			hero->jump.landFrm = 28.0f;
			hero->jump.gameLandFrm = 14.0f;
			hero->jump.maxHeight = 0.2f;
			hero->jump.minHeight = 0.1f;
			hero->jump.maxUpTime = 10;
			hero->jump.doubleJumpOk = 1;
			if (hero->waterDepth < 1.25f) {
				hero->jump.pushOffTime = 5;
				hero->jump.maxHeight = 1.98f;
				hero->jump.minHeight = 1.95f;
				hero->jump.ideal_height = 1.95f;
			} else {
				ScaleRelativeZ(hero, hero->move.behavior, hero->move.behavior, hero->jump.up_thrust);
				hero->jump.pushOffTime = 5;
				hero->jump.maxHeight = 1.98f;
				hero->jump.minHeight = 1.95f;
				hero->jump.ideal_height = 1.95f;
			}
			hero->wrenchOnly = 1;
		} else if (hero->state == HERO_STATE_LAVA_JUMP) {
			hero->jump.ideal_height = 5.5f;
			hero->jump.pushOffTime = 5;
			hero->jump.coll_bot = 0.6f;
			hero->jump.peakFrm = 18.0f;
			hero->jump.landFrm = 35.0f;
			hero->jump.gameLandFrm = 17.5f;
			hero->jump.maxHeight = 5.55f;
			hero->jump.minHeight = 5.5f;
			hero->jump.maxUpTime = 2;
			hero->jump.bailoutSafetyTime = 120;
			hero->jump.noGlide = 1;
			DecHitPoints(hero, 1.0f);
			if (CheckStateHistory(hero, 0x38, 120) || hero->hitPoints == 0.0f) {
				if (++hero->quicksand.timesFallen > 2 || hero->hitPoints == 0.0f) {
					if (hero->pMoby->pClass->seqs[0x39])
						((void (*)(Hero *, s32, s32, s32, s32))((void **)hero->__vtable)[15])(hero, 0x7b, 1, 0, 1);
					else
						((void (*)(Hero *, s32, s32, s32, s32))((void **)hero->__vtable)[15])(hero, 0x39, 1, 0, 1);
					return 0;
				}
			} else hero->quicksand.timesFallen = 0;
			hero->jump.minTimeToFall = 150;
			{ float &adjustment = NtscPalAccelPerSecAdjuster; hero->jump.gravity = adjustment * 15.0f * hero->heroSpeedAdjuster; }
			hero->jump.particleTimer = 5;
			hero->jump.particleTimer2 = 4;
		} else if (hero->state == HERO_STATE_QUICKSAND_JUMP) {
			hero->stateType = HERO_TYPE_QUICKSAND;
			float extra = (u8)belowHeight(((vec4f *)&hero->pos)->z, hero->ground.quicksandHeight) ? hero->ground.quicksandHeight - ((vec4f *)&hero->pos)->z : hero->jump.up_thrust;
			hero->jump.ideal_height = extra + 1.7f;
			hero->jump.pushOffTime = 5;
			hero->jump.coll_bot = 0.6f;
			hero->jump.peakFrm = 18.0f;
			hero->jump.landFrm = 30.0f;
			hero->jump.gameLandFrm = 12.0f;
			hero->jump.maxHeight = extra + 1.75f;
			hero->jump.minHeight = extra + 1.7f;
			hero->jump.maxUpTime = 19;
			hero->jump.noGlide = 1;
		} else if (hero->state == HERO_STATE_GRIND_JUMP || hero->state == HERO_STATE_GRIND_JUMP_TURN) {
			hero->jump.ideal_height = 2.4f;
			if (hero->state == HERO_STATE_GRIND_JUMP_TURN) hero->jump.ideal_height = 1.0f;
			hero->jump.pushOffTime = 5;
			hero->jump.coll_bot = 0.8f;
			hero->jump.peakFrm = 18.0f;
			hero->jump.landFrm = 28.0f;
			hero->jump.gameLandFrm = 14.0f;
			hero->jump.maxHeight = 2.45f;
			hero->jump.minHeight = 2.4f;
			if (hero->state == HERO_STATE_GRIND_JUMP_TURN) {
				hero->jump.maxHeight = 1.5f;
				hero->jump.minHeight = 1.0f;
			}
			hero->jump.maxUpTime = 17;
			hero->stateType = HERO_TYPE_GRIND;
			{ float &adjustment = NtscPalAccelPerSecAdjuster; hero->jump.gravity = adjustment * 27.0f * hero->heroSpeedAdjuster; }
			hero->grind.useRampJumpTarget = 0;
		} else if (hero->state == HERO_STATE_GRIND_SWITCH_JUMP) {
			hero->jump.ideal_height = 2.5f;
			hero->jump.pushOffTime = 2;
			hero->jump.coll_bot = 0.8f;
			hero->jump.peakFrm = 18;
			hero->jump.landFrm = 31;
			hero->jump.gameLandFrm = 14;
			hero->jump.maxHeight = 2.55f;
			hero->jump.minHeight = 2.5f;
			hero->jump.maxUpTime = 10;
			hero->stateType = HERO_TYPE_GRIND;
			{ float &adjustment = NtscPalAccelPerSecAdjuster; hero->jump.gravity = adjustment * 24.0f * hero->heroSpeedAdjuster; }
			hero->grind.useRampJumpTarget = 0;
		} else if (hero->state == HERO_STATE_RUN_JUMP) {
			hero->jump.ideal_height = 1.42f;
			hero->jump.coll_bot = 0.6f;
			hero->jump.peakFrm = 18;
			hero->jump.landFrm = 27;
			hero->jump.gameLandFrm = 8.5f;
			hero->jump.maxHeight = 2.7f;
			hero->jump.minHeight = 1.42f;
			hero->jump.maxUpTime = 17;
			hero->jump.pushOffTime = 1;
			{ float &adjustment = NtscPalSpeedPerSecAdjuster; hero->jump.maxXySpeed = adjustment * 7.25f * hero->heroSpeedAdjuster * hero->movementSpeedModifier; }
			hero->jump.gloveAttackOk = 1;
			hero->jump.flipJumpOk = 1;
			hero->jump.doubleJumpOk = 1;
		} else if (hero->state == HERO_STATE_MAGNE_JUMP) {
			hero->jump.ideal_height = 2.7f;
			hero->jump.pushOffTime = 5;
			hero->jump.coll_bot = 0.6f;
			hero->jump.peakFrm = 18;
			hero->jump.landFrm = 30;
			hero->jump.gameLandFrm = 12;
			hero->jump.maxHeight = 2.75f;
			hero->jump.minHeight = 2.7f;
			hero->jump.maxUpTime = 5;
			hero->jump.gloveAttackOk = 1;
			hero->jump.noGlide = 1;
			hero->jump.flipJumpOk = 0;
			hero->jump.doubleJumpOk = 0;
		} else if (hero->state == HERO_STATE_LONG_JUMP) {
			hero->jump.ideal_height = 1.9f;
			hero->jump.pushOffTime = 5;
			hero->jump.coll_bot = 0.6f;
			hero->jump.peakFrm = 18;
			hero->jump.landFrm = 29;
			hero->jump.gameLandFrm = 10;
			hero->jump.maxHeight = 1.95f;
			hero->jump.minHeight = 1.9f;
			hero->jump.maxUpTime = 14;
			{ float &adjustment = NtscPalAccelPerSecAdjuster; hero->jump.gravity = adjustment * 11.0f * hero->heroSpeedAdjuster; }
			hero->jump.flipJumpOk = 1;
			hero->jump.bailoutSafetyTime = 120;
			hero->jump.minTimeToFall = 90;
			hero->jump.minTimeToGlide = 70;
		} else if (hero->state == HERO_STATE_CHARGE_JUMP) {
			hero->jump.ideal_height = 1.5f;
			hero->jump.pushOffTime = 5;
			hero->jump.coll_bot = 0.8f;
			hero->jump.peakFrm = 18;
			hero->jump.landFrm = 30;
			hero->jump.gameLandFrm = 11;
			hero->jump.maxHeight = 1.55f;
			hero->jump.minHeight = 1.5f;
			hero->jump.maxUpTime = 1;
			actuator_dbgplaywave(0x14, hero->pPad);
			hero->jump.ideal_height = 0.4f;
			hero->jump.minHeight = 0.4f;
			hero->jump.maxHeight = 0.9f;
			if ((!hero->isLocal || hero->fps.active != 2) && hero->move.externalSpeed < 0.33333334f) {
				CreateMotionBlur(hero->pMoby, hero->motionBlur);
				AddMotionBlurElem(hero->motionBlur, 40, 2, 0.0f);
				AddMotionBlurElem(hero->motionBlur, 20, 4, 0.0f);
				AddMotionBlurElem(hero->motionBlur, 10, 6, 0.0f);
			}
			hero->jump.flipJumpOk = 1;
			{ float &adjustment = NtscPalSpeedPerSecAdjuster; hero->jump.nonParab.chargeJumpThrust = adjustment * 11.5f * hero->heroSpeedAdjuster; }
			if (hero->ground.dist > 1.4f)
				{ float &adjustment = NtscPalSpeedPerSecAdjuster; hero->jump.nonParab.chargeJumpThrust = adjustment * 5.7f * hero->heroSpeedAdjuster; }
				{ float &adjustment = NtscPalAccelPerSecAdjuster; hero->jump.gravity = adjustment * 8.5f * hero->heroSpeedAdjuster; }
				{ float &adjustment = NtscPalAccelPerSecAdjuster; hero->jump.accel = adjustment * 44.0f * hero->heroSpeedAdjuster; }
				{ float &adjustment = NtscPalAccelPerSecAdjuster; hero->jump.decel = adjustment * 50.0f * hero->heroSpeedAdjuster; }
		} else if (hero->state == HERO_STATE_LEDGE_JUMP) {
			hero->jump.pushOffTime = 2;
			hero->jump.coll_bot = 0.85f;
			hero->jump.peakFrm = 16;
			hero->jump.landFrm = 24;
			hero->jump.gameLandFrm = 7;
			hero->jump.maxHeight = 2.05f;
			hero->jump.ideal_height = 2;
			hero->jump.minHeight = 2;
			hero->jump.maxUpTime = 1;
			hero->jump.animMayaScale = 1;
			hero->jump.ledgeJumpSpeed = 0;
			{ float &adjustment = NtscPalAccelPerSecAdjuster; hero->jump.gravity = adjustment * 25.0f * hero->heroSpeedAdjuster; }
			hero->jump.noGlide = 1;
			hero->hideWeapon = 1;
			hero->gadgetsOff = 1;
			hero->jump.flipJumpOk = 1;
		} else if (hero->state == HERO_STATE_ROCKET_JUMP) {
			hero->jump.ideal_height = 4;
			hero->jump.pushOffTime = 9;
			hero->jump.coll_bot = 0.6f;
			hero->jump.peakFrm = 26;
			hero->jump.landFrm = 38;
			hero->jump.gameLandFrm = 18;
			hero->jump.maxHeight = 4.07f;
			hero->jump.minHeight = 4;
			hero->jump.maxUpTime = 14;
			actuator_dbgplaywave(0x14, hero->pPad);
			hero->jump.bailoutSafetyTime = 120;
			hero->jump.fallThresh = 4.5f;
			{ float &adjustment = NtscPalSpeedPerSecAdjuster; hero->jump.maxXySpeed = adjustment * 1.9f * hero->heroSpeedAdjuster * hero->movementSpeedModifier; }
			hero->jump.minTimeToGlide = 37;
			if ((!hero->isLocal || hero->fps.active != 2) && hero->move.externalSpeed < 0.33333334f) {
				CreateMotionBlur(hero->pMoby, hero->motionBlur);
				AddMotionBlurElem(hero->motionBlur, 40, 3, 0.0f);
				AddMotionBlurElem(hero->motionBlur, 20, 5, 0.0f);
			}
			hero->jump.flipJumpOk = 1;
		} else if (hero->state == HERO_STATE_HELI_JUMP) {
			hero->jump.pushOffTime = 9;
			hero->jump.coll_bot = 0.6f;
			hero->jump.peakFrm = 50;
			hero->jump.landFrm = 64;
			hero->jump.gameLandFrm = 28;
			hero->jump.maxHeight = 1.7f;
			hero->jump.ideal_height = 1.65f;
			hero->jump.minHeight = 1.65f;
			hero->jump.maxUpTime = 5;
			hero->jump.fallThresh = 4.5f;
			hero->jump.bailoutSafetyTime = 130;
			{ float &adjustment = NtscPalSpeedPerSecAdjuster; hero->jump.maxXySpeed = adjustment * 3.3f * hero->heroSpeedAdjuster * hero->movementSpeedModifier; }
			hero->jump.minTimeToGlide = 85;
			hero->timers.noLedge = 70;
			hero->jump.useNonParabAscent = 1;
			if (bootSettings.PalMode) hero->jump.nonParab.startThrustTime = 34;
			else hero->jump.nonParab.startThrustTime = 35;
			hero->jump.nonParab.endThrustTime = hero->jump.nonParab.startThrustTime + 36;
			s32 timeToPeak = 86;
			HeroNPJumpThrustStage *table = (HeroNPJumpThrustStage *)HeliPackThrustTable;
			register s32 flip __asm__("$3") = 1;
			hero->jump.nonParab.thrustStartFrm = 29.0f;
			hero->jump.nonParab.peakFrm = 50.0f;
			hero->jump.nonParab.timeToPeakFrm = timeToPeak;
			hero->jump.nonParab.thrustTable = table;
			hero->jump.flipJumpOk = flip;
		} else if (hero->state == HERO_STATE_DOUBLE_JUMP) {
			float height = 0.7f;
			if (hero->ground.dist < 2.0f) height += (2.5f - hero->ground.dist) * 0.5f;
			hero->jump.ideal_height = height;
			hero->jump.pushOffTime = -1;
			hero->jump.coll_bot = 0.6f;
			hero->jump.peakFrm = 16.0f;
			hero->jump.landFrm = 30.0f;
			hero->jump.gameLandFrm = 22.0f;
			hero->jump.maxHeight = height + 0.05f;
			hero->jump.minHeight = height;
			hero->jump.maxUpTime = 14;
			hero->jump.animMayaScale = 1.0f;
			hero->jump.maxXySpeed = hero->movementSpeedModifier * 0.079166673f;
			hero->jump.minTimeToGlide = 30;
		} else if (hero->state == HERO_STATE_FLIP_JUMP) {
			hero->jump.ideal_height = 3.2f;
			hero->jump.pushOffTime = 1;
			hero->jump.coll_bot = 0.6f;
			hero->jump.peakFrm = 18;
			hero->jump.landFrm = 30;
			hero->jump.gameLandFrm = 22;
			hero->jump.maxHeight = 3.25f;
			hero->jump.minHeight = 3.2f;
			hero->jump.maxUpTime = 14;
			hero->jump.fallThresh = 4.5f;
			hero->jump.minTimeToFall = 50;
			hero->jump.animMayaScale = 1;
			hero->jump.noGlide = 1;
			hero->jump.snapJumpForwardAng = RotZRingVal(hero, 10);
			hero->jump.snapJumpForwardVec = hero->mtx.m_v0;
			hero->jump.snapJumpDir = GetSnapJumpDir(hero);
			hero->jump.snapJumpThrustAng = hero->turn.ideal;
			hero->jump.snapJumpThrustVec = hero->turn.idealVec;
			if (hero->move.speed2D > 0.025000002f) hero->jump.snapJumpRunThrust = hero->move.speed2D;
			else hero->jump.snapJumpRunThrust = 0.0f;
			hero->jump.snapJumpSpeed = 0.0f;
			hero->jump.gloveAttackOk = 1;
			if ((hero->lockOn.strafing || (hero->fps.active == 1 && PadRingBitsOn(0x28, 2, 0, hero->pPad) &&
					HandGadgetID(hero) != 1 && HandGadgetID(hero) != 15)) &&
					hero->state != HERO_STATE_CHARGE_JUMP && hero->stickStrength > 0.3f) {
				GetIdealThrustFromPad(hero, hero->thrust.ideal, 0);
				hero->jump.snapJumpThrustAng = hero->turn.ideal;
				hero->jump.snapJumpThrustVec = hero->lockOn.strafeIdealVec;
				hero->jump.snapJumpSpeed = 0.083333336f;
				hero->jump.strafingFlip = 1;
			} else hero->jump.strafingFlip = 0;
			hero->jump.flipJumpOk = 1;
		}
		if (hero->jump.fallThresh == 0.0f) hero->jump.fallThresh = hero->jump.ideal_height * 1.5f;
		if (!anim_switch) break;
		if (hero->state == HERO_STATE_JUMP || hero->state == HERO_STATE_JUMP_TO_POS) TransAnim(hero, 0xe, 1, -4.0f, 0);
		else if (hero->state == HERO_STATE_MAGNE_JUMP) TransAnim(hero, 0xe, 0, 5.0f, 0);
		else if (hero->state == HERO_STATE_MOON_JUMP) TransAnim(hero, 0xe, 0, 5.0f, 0);
		else if (hero->state == HERO_STATE_WATER_JUMP) TransAnim(hero, 0x1a, 1, -4.0f, 0);
		else if (hero->state == HERO_STATE_LAVA_JUMP) TransAnim(hero, 0x38, 0, 4.0f, 0);
		else if (hero->state == HERO_STATE_QUICKSAND_JUMP) TransAnim(hero, 0xe, 0, 5.0f, 0);
		else if (hero->state == HERO_STATE_GRIND_JUMP) TransAnim(hero, 0x6d, 5, 5.0f, 0);
		else if (hero->state == HERO_STATE_GRIND_JUMP_TURN) TransAnim(hero, 0x6d, 5, 5.0f, 0);
		else if (hero->state == HERO_STATE_GRIND_SWITCH_JUMP) {
			vec4 dir;
			vec4 lengths[2];
			s32 anim = 0x11;
			register s128 dest __asm__("vf3") = hero->grind.closestPointSwitch.v;
			register s128 unit __asm__("vf2");
			VU0_OP("vmaxw.xyzw %0, vf0, vf0w" : "=j"(unit));
			register s128 delta __asm__("vf1") = hero->grind.closestPoint.v;
			VU0_OP("vsub.xyz %0, %0, %1" : "+j"(delta) : "j"(dest));
			register s128 ones __asm__("vf5") = unit;
			VU0_ASM("vmul.xyzw %0, %1, %1" : "=j"(dest) : "j"(delta));
			dir.v = delta;
			VU0_ASM("vadday.x ACC, %0, %0y" : : "j"(dest));
			vec4 *direction = &dir;
			VU0_ASM("vmaddz.x %0, %0, %1z" : "+j"(unit) : "j"(dest));
			s32 bits;
			VU0_ASM("qmfc2.ni %0, %2\n\tsqc2 %2, %1\n\tnop\n\tnop\n\tvrsqrt Q, vf0w, %2x"
				: "=r"(bits), "=m"(lengths[0].v) : "j"(unit));
			if (bits) {
				VU0_ASM("vwaitq" : : : "memory");
				VU0_ASM("lqc2 %0, 0(%1)\n\tvmulq.xyz %0, %0, Q" : "=j"(delta), "+r"(direction) : : "memory");
				direction->v = delta;
			} else {
				VU0_OP("vsub.xyz %0, vf0, vf0" : "=j"(delta));
				lengths[1].v = delta;
				dir.v = delta;
			}
			delta = dir.v;
			unit = hero->pMoby->rMtx.m_v1.v;
			VU0_OP("vmul.xyzw %0, %0, %1" : "+j"(delta) : "j"(unit));
			VU0_OP("vadday.x ACC, %0, %0y\n\tvmaddz.x %0, %1, %0z" : "+j"(delta) : "j"(ones));
			float dot;
			VU0_OP("qmfc2.ni %0, %1" : "=r"(dot), "+j"(delta));
			lengths[0].v = delta;
			if (dot < 0.0f) anim = 0x12;
			TransAnim(hero, anim, 0, 5.0f, 0);
		} else if (hero->state == HERO_STATE_RUN_JUMP) {
			s32 frame = (s32)hero->anim.mayaFrm;
			s32 anim = 0xc;
			if (pMoby->animSeqId == 7 || pMoby->animSeqId == 0x56) anim = PlayerRunJumpTable[frame];
			TransAnim(hero, anim, 0, 5.0f, 0);
		} else if (hero->state == HERO_STATE_LONG_JUMP) TransAnim(hero, 0x71, 0, 5.0f, 0);
		else if (hero->state == HERO_STATE_CHARGE_JUMP) {
			if (hero->previousType == HERO_TYPE_JUMP || (hero->previousState == HERO_STATE_CROUCH && hero->timers.state < 7)) {
				TransAnim(hero, 0x16, 0, 8.0f, 0);
				hero->jump.pushOffTime += 3;
			} else TransAnim(hero, 0x16, 0, 5.0f, 0);
		} else if (hero->state == HERO_STATE_LEDGE_JUMP) TransAnim(hero, 0x48, 2, 3.0f, 0);
		else if (hero->state == HERO_STATE_ROCKET_JUMP) TransAnim(hero, 0x70, 0, 5.0f, 0);
		else if (hero->state == HERO_STATE_DOUBLE_JUMP) {
			if (GetSnapJumpDir(hero) == -1) TransAnim(hero, 0x10, 3, 7.0f, 0);
			else TransAnim(hero, 0xf, 3, 7.0f, 0);
			hero->anim.speed = 0.8f;
		} else if (hero->state == HERO_STATE_HELI_JUMP) TransAnim(hero, 0x72, 0, 5.0f, 0);
		else if (hero->state == HERO_STATE_FLIP_JUMP) {
			s32 anim = hero->jump.snapJumpDir + 0x11;
			if (hero->previousType == HERO_TYPE_JUMP) {
				TransAnim(hero, anim, 1, 4.0f, 0);
				hero->jump.pushOffTime = 1;
			} else TransAnim(hero, anim, 0, 5.0f, 0);
		}
		break;
	}
	case HERO_STATE_COMBO_ATTACK:
	case HERO_STATE_JUMP_ATTACK:
	case HERO_STATE_THROW_ATTACK:
	case HERO_STATE_GLOVE_ATTACK:
	case HERO_STATE_THROW_SHURIKEN:
	case HERO_STATE_FLAIL_ATTACK:
		hero->stateType = HERO_TYPE_ATTACK;
		if (state != HERO_STATE_THROW_SHURIKEN) hero->desiredCam = 0;
		hero->attack.speedFactor = 1.0f;
		hero->attack.rotSet = 0;
		hero->attack.pMoby = 0;
		hero->attack.soundPlayed = 0;
		switch (hero->state) {
		case HERO_STATE_JUMP_ATTACK: {
			HelpDatum *misc = HelpDataMisc;
			HelpDatum *msg = &misc[11];
			u16 timesUsed = misc[11].timesUsed;
			if (timesUsed < 0xffff) misc[11].timesUsed = timesUsed + 1;
			u32 now = TotalPlayTime;
			if (msg->lastTime < now) msg->lastTime = now;
			msg->level_die = msg->level_die | (1 << ((Level - 1) % 20)) | 0x80000000;
			hero->preemptedGadgets[0] = 0;
			hero->desiredCam = 0x50;
			hero->attack.id = 4;
			SetAttackRot(hero, 8.0f, 1.0471976f, -1.0f);
			hero->attack.descend = 0.0f;
			if (anim_switch) {
				s32 ticks = 11;
				if (hero->previousState == HERO_STATE_FLIP_JUMP && hero->previousStateTimer < 42) ticks = 17;
				if (hero->isLocal) {
					if (g_gameType == 1) QueueGadgetEvent(hero, 8, -1, -1, 0, 0);
					else if (hero->gadgets[0].id == 15) GadgetAmmoSub(hero->pGadgetBox, 15, 1);
				}
				s32 frame = 4;
				TransAnim(hero, 0x2b, frame, (float)ticks, 0);
				MobyInstance *wrench = hero->gadgets[0].state == 2 ? hero->gadgets[0].pMoby : 0;
				if (MobyIsWrench(hero, wrench)) MB_transAnim(wrench, 10, (float)frame, ticks + 2);
			}
			break;
		}
		case HERO_STATE_THROW_ATTACK:
			hero->preemptedGadgets[0] = 0;
			hero->attack.id = 3;
			SetAttackRot(hero, 14.0f, 0.5235988f, -1.0f);
			hero->attack.throwAttackDamageID = !hero->attack.throwAttackDamageID;
			if ((hero->lockOn.strafing || (hero->fps.active == 1 && PadRingBitsOn(0x28, 2, 0, hero->pPad) && HandGadgetID(hero) != 1 && HandGadgetID(hero) != 15)) && hero->state != HERO_STATE_CHARGE_JUMP) {
				hero->attack.rotSet = 1;
				hero->attack.rot = hero->rot.z;
			}
			if (anim_switch) {
				s32 ticks = hero->pMoby->animSeqId == 0x2d ? 3 : 5;
				if (hero->previousState == HERO_STATE_LOOK && !hero->lookAndThrowWrench) ticks = 17;
				TransAnim(hero, 0x2d, 0, (float)ticks, 0);
			}
			break;
		case HERO_STATE_THROW_SHURIKEN:
			hero->attack.id = 3;
			if (anim_switch) {
				s32 ticks = hero->pMoby->animSeqId == 0x2d ? 3 : 10;
				if (hero->previousState == HERO_STATE_LOOK) ticks = 17;
				TransAnim(hero, 0x2d, 0, (float)ticks, 0);
			}
			break;
		case HERO_STATE_COMBO_ATTACK: {
			s32 stage = 0;
			hero->preemptedGadgets[0] = 0;
			if (hero->gadgets[0].id == 15) break;
			HeroAttackDef *def = &PlayerAttackDefs[hero->attack.id];
			if (((hero->previousState == HERO_STATE_COMBO_ATTACK || hero->previousState == HERO_STATE_FLAIL_ATTACK) && hero->anim.mayaFrm < def->endComboFrm)
					|| ((hero->prePreviousState == HERO_STATE_COMBO_ATTACK || hero->prePreviousState == HERO_STATE_FLAIL_ATTACK) && hero->timers.state + hero->previousStateTimer < 27))
				stage = (def->stage + 1) % 3;
			hero->attack.id = stage;
			SetAttackRot(hero, 5.0f, 0.7853982f, 0.7853982f);
			if (!anim_switch) break;
			s32 frame, ticks;
			if (stage == 0) {
				if (hero->isLocal && g_gameType == 1) QueueGadgetEvent(hero, 8, -1, -1, 0, 0);
				frame = 3;
				ticks = 5;
			} else if (stage == 1) {
				if (hero->isLocal && g_gameType == 1) QueueGadgetEvent(hero, 8, -1, -1, 0, 0);
				frame = 2;
				ticks = 7;
			} else {
				if (hero->isLocal && g_gameType == 1) QueueGadgetEvent(hero, 8, -1, -1, 0, 0);
				frame = 4;
				ticks = 7;
			}
			if (hero->attack.rotSet && stage < 2) {
				float diff = hero->gravityType ? ZRotDiffSpherical(hero, hero->attack.idealVec, 0) : FastDiffRots(hero->attack.rot, hero->rot.z);
				ticks += (s32)(diff * 1.5f);
			}
			frame /= 2;
			if (stage != 2) TransAnim(hero, stage + 0x28, frame, (float)ticks, 0);
			else TransAnim(hero, 0x2a, frame, (float)ticks, 0);
			MobyInstance *wrench = hero->gadgets[0].state == 2 ? hero->gadgets[0].pMoby : 0;
			if (MobyIsWrench(hero, wrench)) MB_transAnim(wrench, stage + 3, (float)frame, ticks);
			break;
		}
		case HERO_STATE_FLAIL_ATTACK: {
			HeroAttackDef *def = &PlayerAttackDefs[hero->attack.id];
			hero->preemptedGadgets[0] = 0;
			s32 stage = 1;
			if (((hero->previousState == HERO_STATE_COMBO_ATTACK || hero->previousState == HERO_STATE_FLAIL_ATTACK) && hero->anim.mayaFrm < def->endComboFrm)
					|| ((hero->prePreviousState == HERO_STATE_COMBO_ATTACK || hero->prePreviousState == HERO_STATE_FLAIL_ATTACK) && hero->timers.state + hero->previousStateTimer < 27)
					|| (hero->previousState == HERO_STATE_FLAIL_ATTACK && def->stage == 2))
				stage = (def->stage + 1) % 4;
			if (g_gameType != 1) stage = 3;
			if (stage == 2 && hero->gadgets[0].equippedTime < 10) stage = 3;
			hero->attack.id = stage + 7;
			if (*(volatile s32 *)&g_gameType != 1 || hero->previousState != HERO_STATE_FLAIL_ATTACK) SetAttackRot(hero, 5.0f, 0.7853982f, 0.7853982f);
			if (!anim_switch) break;
			s32 frame, ticks;
			if (stage == 0) {
				if (hero->isLocal) QueueGadgetEvent(hero, 8, -1, -1, 0, 0);
				frame = 30;
				ticks = 5;
			} else if (stage == 1) {
				if (hero->isLocal) QueueGadgetEvent(hero, 8, -1, -1, 0, 0);
				frame = 10;
				ticks = 5;
			} else if (stage == 2) {
				frame = 4;
				ticks = 7;
			} else {
				if (hero->isLocal) QueueGadgetEvent(hero, 8, -1, -1, 0, 0);
				frame = 4;
				ticks = 5;
			}
			if (hero->attack.rotSet && stage < 2) {
				float diff = hero->gravityType ? ZRotDiffSpherical(hero, hero->attack.idealVec, 0) : FastDiffRots(hero->attack.rot, hero->rot.z);
				ticks += (s32)(diff * 1.5f);
			}
			if (stage == 0) sound_MobyPlay(0, 0, hero->gadgets[0].pMoby);
			else if (stage == 1) sound_MobyPlay(1, 0, hero->gadgets[0].pMoby);
			else if (stage == 3) sound_MobyPlay(2, 0, hero->gadgets[0].pMoby);
			frame /= 2;
			if (stage != 2 && stage != 3) TransAnim(hero, stage + 0x2f, frame, (float)ticks, 0);
			else if (stage == 2) TransAnim(hero, 0x32, frame, 15.0f, 0);
			else TransAnim(hero, 0x33, frame, (float)ticks, 0);
			break;
		}
		}
		break;
	case HERO_STATE_MAGNE_ATTACK: {
		hero->stateType = HERO_TYPE_ATTACK;
		hero->attack.soundPlayed = 0;
		if (hero->previousState == HERO_STATE_MAGNE_ATTACK) hero->attack.id = PlayerAttackDefs[hero->attack.id].stage == 0 ? 6 : 5;
		else hero->attack.id = 5;
		s32 stage = PlayerAttackDefs[hero->attack.id].stage;
		if (anim_switch) {
			s32 frame = stage == 0;
			TransAnim(hero, stage + 0x28, frame, 5.0f, 0);
			MobyInstance *wrench = hero->gadgets[0].state == 2 ? hero->gadgets[0].pMoby : 0;
			if (MobyIsWrench(hero, wrench)) MB_transAnim(wrench, stage + 12, (float)frame, 5);
		}
		break;
	}
	case HERO_STATE_GRIND_ATTACK:
		hero->stateType = HERO_TYPE_GRIND;
		hero->attack.soundPlayed = 0;
		if (hero->previousState == HERO_STATE_GRIND_ATTACK) hero->attack.id = !hero->attack.id;
		else hero->attack.id = 0;
		if (anim_switch) {
			s32 frame = 0;
			TransAnim(hero, hero->attack.id + 0x6a, frame, 4.0f, 0);
			MobyInstance *wrench = hero->gadgets[0].state == 2 ? hero->gadgets[0].pMoby : 0;
			if (MobyIsWrench(hero, wrench)) MB_transAnim(wrench, hero->attack.id + 12, (float)frame, 4);
		}
		break;
	case HERO_STATE_JUMP_BOUNCE: {
		hero->desiredCam = 0;
		hero->stateType = HERO_TYPE_BOUNCE;
		float angle = FastAddRots(hero->rot.z, 3.14159265f);
		register s128 direction __asm__("vf1") = hero->mtx.m_v0.v;
		register s128 scale __asm__("vf2");
		VU0_OP("qmtc2.ni %1, %0" : "=j"(scale) : "r"(0xbf800000));
		VU0_OP("vmulx.xyz %0, %0, %1x" : "+j"(direction) : "j"(scale));
		((volatile Hero *)hero)->attack.bounceAng = angle;
		hero->attack.bounceVec.v = direction;
		actuator_dbgplaywave(0x1b, hero->pPad);
		hero->thrust.actual = NtscPalSpeedPerSecAdjuster * 9.0f * hero->heroSpeedAdjuster;
		if (anim_switch) {
			TransAnim(hero, 0x2c, 5, 8.0f, 8);
			PlayGetHitSound(hero);
		}
		break;
	}
	case HERO_STATE_GET_HIT: {
		s32 oldCam = hero->desiredCam;
		hero->desiredCam = 0;
		hero->stateType = HERO_TYPE_GET_HIT;
		ScaleMotion(hero, 5.0f);
		actuator_dbgplaywave(0x12, hero->pPad);
		if (hero->previousState == HERO_STATE_TARGETING || hero->previousState == HERO_STATE_LOOK || hero->fps.active == 2) {
			if (!hero->timers.screenFlashRed) hero->timers.screenFlashRed = 18;
			if (hero->previousState == HERO_STATE_TARGETING || hero->previousState == HERO_STATE_LOOK) {
				hero->desiredCam = oldCam;
				hero->lookAndGetHit = 1;
			}
		}
		hero->timers.clankRedEye = 45;
		hero->move.behavior.v = hero->move.actualFromBehavior.v;
		hero->move.behavior.v = VecLimitLen3(hero->move.behavior.v, 0.116666675f);
		MobyInstance *hitMoby = hero->pMoby;
		COLL_DAM_OUT *damage;
		if (hitMoby->collDamage == 0xff || CollDamage[hitMoby->collDamage].pMoby != hitMoby) damage = 0;
		else damage = _MB_damage(CollDamage[hitMoby->collDamage].pMoby, 1, 0);
		if (damage) DecHitPoints(hero, damage->damageHp);
		else DecHitPoints(hero, 0.0f);
		hero->timers.postHitInvinc = 47;
		s32 &gameType = g_gameType;
		if (gameType != 1 && !bootSettings.FirstPersonModeOn[hero->mpIndex]) hero->timers.postHitInvinc = 70;
		if (anim_switch) {
			TransAnim(hero, 0x34, 3, -3.0f, 0x18);
			PlayGetHitSound(hero);
		}
		break;
	}
	case HERO_STATE_GET_FLATTENED: {
		float height = GetGroundZ(hero->pos.v, 0, 0.5f, 0, 32.0f);
		register HERO_TYPE_ENUM kind __asm__("$3") = HERO_TYPE_DEATH;
		register s128 v __asm__("vf1") = hero->pos.v;
		register s128 z __asm__("vf2");
		hero->stateType = kind;
		hero->desiredCam = 0;
		// Keep the height in $4 through the vector add so SN copies it into $2 for qmtc2.
		register float vertical __asm__("$4") = height + 0.005f;
		register float bits __asm__("$2") = vertical;
		VU0_OP("qmtc2.ni %1, %0" : "=j"(z) : "r"(bits));
		VU0_OP("vaddx.z %0, vf0, %1x" : "+j"(v) : "j"(z), "r"(vertical));
		hero->pos.v = v;
		ScaleMotion(hero, 0.5f);
		hero->timers.collOff = 10000;
		hero->gadgetsOff = 1;
		actuator_dbgplaywave(0x12, hero->pPad);
		hero->hitPoints = 0.0f;
		hero->timers.postHitInvinc = 47;
		s32 &gameType = g_gameType;
		if (gameType != 1 && !bootSettings.FirstPersonModeOn[hero->mpIndex]) hero->timers.postHitInvinc = 70;
		if (anim_switch) TransAnim(hero, 0x35, 1, -3.0f, 0);
		break;
	}
	case HERO_STATE_QUICKSAND_SINK:
		hero->desiredCam = 0;
		hero->stateType = HERO_TYPE_QUICKSAND;
		++hero->quicksand.timesFallen;
		PlaySound(hero, 7, 0);
		hero->thrust.ideal = 0.0f;
		hero->eyes.blink_frequency = 104;
		hero->thrust.actual = 0.0f;
		hero->track.pMoby = 0;
		if (anim_switch) TransAnim(hero, 0x39, 0, 8.0f, 0);
		break;
	case HERO_STATE_LAVA_DEATH:
		hero->desiredCam = 0;
		hero->hitPoints = 0.0f;
		hero->stateType = HERO_TYPE_DEATH;
		hero->timers.collOff = 10000;
		hero->ground.quicksandHeight = hero->ground.height;
		PlaySound(hero, 7, 0);
		if (anim_switch) TransAnim(hero, 0x39, 0, 8.0f, 0);
		break;
	case HERO_STATE_MAGIC_TELEPORT: {
		hero->desiredCam = 0;
		hero->stateType = HERO_TYPE_DEATH;
		DecHitPoints(hero, hero->maxHP * 0.1f);
		if (bootSettings.FirstPersonModeOn[hero->mpIndex] == 2) ToggleFPSMode(hero, 1);
		hero->move.behavior.v = ZeroVec.v;
		if (hero->state != HERO_STATE_LAVA_DEATH) hero->timers.resurrectWait = 40;
		if (g_gameType != 1) PlaySound(hero, 0x29, 0x10);
		else PlaySound(hero, 0x3a, 0x10);
		if (anim_switch) TransAnim(hero, 0, 0, 8.0f, 0);
		break;
	}
	case HERO_STATE_VISIBOMB:
		hero->stateType = HERO_TYPE_BUSY;
		hero->desiredCam = 0;
		hero->gadgetsOff = 1;
		TransAnim(hero, CoreIdle(hero, 0), 0, 10.0f, 0);
		break;
	case HERO_STATE_TARGETING:
		hero->desiredCam = 0x51;
		hero->stateType = HERO_TYPE_IDLE;
		if (hero->previousType == HERO_TYPE_CROUCH) hero->lookAndCrouch = 1;
		if (!hero->lookAndCrouch && hero->pMoby->animSeqId != CoreIdle(hero, 0))
			TransAnim(hero, CoreIdle(hero, 0), 0, 5.0f, 0);
		break;
	case HERO_STATE_GUN_WAITING:
		hero->desiredCam = 0;
		hero->stateType = HERO_TYPE_BUSY;
		TransAnim(hero, CoreIdle(hero, 0), 0, 10.0f, 0);
		break;
	case HERO_STATE_CUT_SCENE:
		hero->desiredCam = 0;
		hero->coll.contact = 0;
		hero->coll.pContactMoby = 0;
		hero->chargeDoubleTapTimer = 0;
		hero->stateType = HERO_TYPE_BUSY;
		hero->wrenchOnly = 1;
		hero->externalUpdate = 1;
		hero->gadgetsOff = 1;
		DeleteMotionBlur(hero->wrenchMotionBlur);
		EndFiringAnim(hero);
		if (anim_switch) TransAnim(hero, CoreIdle(hero, 0), 0, 10.0f, 0);
		break;
	case HERO_STATE_VEHICLE: {
		hero->coll.contact = 0;
		hero->coll.pContactMoby = 0;
		hero->chargeDoubleTapTimer = 0;
		hero->stateType = HERO_TYPE_BUSY;
		hero->wrenchOnly = 1;
		hero->externalUpdate = 1;
		hero->gadgetsOff = 1;
		DeleteMotionBlur(hero->wrenchMotionBlur);
		MobyInstance *gun = hero->gadgets[0].pMoby;
		if (gun && gun->oClass == 0x1096 && hero->gadgets[0].id == 5) {
			update4246_t *vars = (update4246_t *)gun->pVar;
			if (vars->pointlight >= 0) DeletePointLight(vars->pointlight);
			vars->pointlight = -1;
		}
		if (anim_switch) {
			if (IsOnHoverBike(hero) && g_gameType != 1) TransAnim(hero, 0x23, 0, 10.0f, 0);
			else TransAnim(hero, 0x24, 0, -1.0f, 0);
		}
		break;
	}
	case HERO_STATE_TURRET_DRIVER: {
		s32 &gameType = g_gameType;
		hero->stateType = HERO_TYPE_BUSY;
		if (gameType == 1) hero->wrenchOnly = 1;
		hero->forceWrenchSwitch = 1;
		hero->externalUpdate = 1;
		hero->gadgetsOff = 1;
		DeleteMotionBlur(hero->wrenchMotionBlur);
		if (anim_switch) TransAnim(hero, 0x4c, 0, 11.0f, 0);
		break;
	}
	case HERO_STATE_BOLT_CRANK: {
		if (!g_gameType && !g_gameRules && (Level != 1 || mf_activeMissionIndex != 0x25))
			Help_QueueMessageOnce(0x2930, 0x2a7, 2);
		hero->stateType = HERO_TYPE_BUSY;
		hero->wrenchOnly = 1;
		hero->gadgetsOff = 1;
		s32 frame = 2;
		TransAnim(hero, 0x1b, frame, 8.0f, 0);
		MobyInstance *wrench = hero->gadgets[0].pMoby;
		if (MobyIsWrench(hero, wrench)) MB_transAnim(wrench, 0xb, (float)frame, 0xd);
		break;
	}
	case HERO_STATE_VENDOR_BOOTH:
	case HERO_STATE_NPC:
		hero->stateType = HERO_TYPE_NPC;
		hero->gadgetsOff = 1;
		DeleteMotionBlur(hero->wrenchMotionBlur);
		EndFiringAnim(hero);
		if (anim_switch) TransAnim(hero, CoreIdle(hero, 0), 0, -1.0f, 0);
		break;
	}
	if (bootSettings.FirstPersonModeOn[hero->mpIndex] == 2) {
		if (hero->stateType == HERO_TYPE_DEATH) {
			if (hero->fps.active == 2) {
				hero->fps.fVars.ext_extension = hero->fps.fVars.ext_extension <? 1.5f;
				ToggleFPSMode(hero, 1);
			}
		} else if (hero->fps.active != 2) ToggleFPSMode(hero, 2);
	}
	if (oldWrenchOnly && !hero->wrenchOnly) hero->restoreGadgetFlags[0] = 1;
	if (oldForceSwingSwitch && !hero->forceSwingSwitch) hero->restoreGadgetFlags[0] = 1;
	if (hero->flagMoby) hero->restoreGadgetFlags[0] = 0;
	if (!hero->ground.magnetic && hero->gadgets[1].id == 0x12 && hero->preemptedGadgets[1])
		hero->restoreGadgetFlags[1] = 1;
	if (hero->stateType == HERO_TYPE_DEATH || hero->state == HERO_STATE_DEATHSAND_SINK) {
		hero->forceSwingSwitch = 0;
		if (hero->isLocal && hero->state != HERO_STATE_WAIT_FOR_RESURRECT) {
			LocalHero *local = (LocalHero *)hero;
			tNW_PlayerStateMessage msg;
			tNW_Info *nw = &g_nwInfo;
			register s128 pos __asm__("$2") = ((volatile vec4 *)&hero->pos)->v;
			register u8 index __asm__("$5") = *(volatile u8 *)&hero->mpIndex;
			register s128 zb __asm__("$3");
			MMI_ASM("pextuw %0, $0, %1" : "=r"(zb) : "r"(pos));
			float z = vecLowFloat(zb);
			u8 stateByte = hero->state;
			register u8 seq __asm__("$4") =  local->curPadMsgSequenceNum;
			register float x __asm__("$f1") = vecLowFloat(pos);
			register u8 frame __asm__("$3") = local->curPadMsgFrame;
			register s128 yb __asm__("$7");
			MMI_ASM("prot3w %0, %1" : "=r"(yb) : "r"(pos));
			float y;
			VEC_LOW_STORED(y, yb);
			register float rx __asm__("$f2") = hero->rot.x;
			register float ry __asm__("$f3") = hero->rot.y;
			register float rz __asm__("$f4") = hero->rot.z;
			s32 onlyLocal = nw->onlyLocalPlayers;
			msg.netPlayerIndex = index;
			msg.newState = stateByte;
			msg.seqNum = seq;
			msg.frame = frame;
			msg.pos.x = x;
			msg.pos.y = y;
			msg.pos.z = z;
			msg.rot.x = rx;
			msg.rot.y = ry;
			msg.rot.z = rz;
			if (!onlyLocal)
				NetSendApplicationMessage((u8)nw->m_RussiaHouseTransportFlagHack, nw->MyConnectionIndex, -1, playerStateMessageId[0], sizeof(msg), &msg);
		}
		EndFiringAnim(hero);
		MobyInstance *rail = hero->ground.pMoby;
		hero->gadgetsOff = 1;
		if (rail && rail->oClass == 0x206b && GrindRailIsAttached(hero->pGadgetBox, rail)) {
			GrindRailDetach(hero->pGadgetBox, rail);
		} else if (hero->pLastGrindRail && GrindRailIsAttached(hero->pGadgetBox, hero->pLastGrindRail)
				&& hero->state != HERO_STATE_GRAPPLE_SHOOT && hero->state != HERO_STATE_GRAPPLE_PULL) {
			GrindRailDetach(hero->pGadgetBox, hero->pLastGrindRail);
			hero->pLastGrindRail = 0;
		}
	}
	if (!IsSwimming(hero) || hero->stateType == HERO_TYPE_SURF) {
		register float water __asm__("$f0") = hero->ground.waterHeight;
		s32 above = ((vec4f *)&hero->camPos)->z > water || hero->stateType == HERO_TYPE_IDLE;
		if ((u8)above) hero->camera->CamUnderWater = 0;
	}
	if (hero->stateType != hero->previousType) KillLoopingSounds(hero);
	hero->timers.state = 0;
	hero->timers.subState = 0;
	if (hero->stateType != hero->previousType) hero->timers.stateType = 0;
	hero->timers.animState = 0;
	return 1;
}

extern Hero *g_Hero[10];
extern GameData g_GameControllerData;
s32 GetJuggSafeTeam(Hero *) __asm__("GetJuggSafeTeam");
bool IsPlayerLinkHealthy(Hero *) __asm__("IsPlayerLinkHealthy");
bool GB_VehicleIsHeroInDeadVehicle(Hero *) __asm__("GB_VehicleIsHeroInDeadVehicle");
void CheckForSquattingYourAss(Hero *) __asm__("CheckForSquattingYourAss");

// Keep these constants at the comparisons instead of saving them across calls.
#define SQUAT_STATE(value) ({ register s32 id __asm__("$2") = (value); id; })
#define SQUAT_LIMIT(value) ({ register float limit __asm__("$f0") = (value); limit; })

GAME_SECTION(CheckForSquattingYourAss) void CheckForSquattingYourAss(Hero *hero)
{
	bool checkGangSquats = false;
	s32 numGangSquatters = 0;
	Hero **slot = g_Hero;
	register s32 i __asm__("$20") = 9;
	s16 *squats = g_GameControllerData.playerStats.squats;
	vec4 work[2];
	register s128 one __asm__("vf1");
	VU0_OP("vmaxw.xyzw %0, vf0, vf0w" : "=j"(one));
	work[1].v = one;

	do {
		Hero *other = *slot;
		if (!other || other == hero) continue;

		register s128 p __asm__("vf2") = other->pos.v;
		register Hero *test __asm__("$4") = other;
		register s128 d __asm__("vf1") = hero->pos.v;
		VU0_OP("vsub.xyz %0, %0, %1" : "+j"(d) : "j"(p));
		VU0_ASM("vmul.xyzw %0, %0, %0" : "+j"(d));
		register s128 ones __asm__("vf2") = work[1].v;
		VU0_OP("vadday.x ACC, %0, %0y\n\tvmaddz.x %0, %1, %0z" : "+j"(d) : "j"(ones));
		register s128 raw __asm__("$2");
		VU0_OP("qmfc2.ni %0, %1" : "=r"(raw) : "j"(d));
		register float distSq __asm__("$f20") = vecLowFloatOrdered(raw);
		work[0].v = d;

		if (GetJuggSafeTeam(test) != GetJuggSafeTeam(hero)) {
			float hp = other->hitPoints;
			if ((hp <= SQUAT_LIMIT(0.0f) || other->state == SQUAT_STATE(HERO_STATE_DEATH) ||
				other->state == SQUAT_STATE(HERO_STATE_QUICKSAND_SINK) ||
				other->state == SQUAT_STATE(HERO_STATE_DROWN) ||
				other->state == SQUAT_STATE(HERO_STATE_DEATH_FALL) ||
				other->state == SQUAT_STATE(HERO_STATE_DEATHSAND_SINK) ||
				other->state == SQUAT_STATE(HERO_STATE_LAVA_DEATH) ||
				other->state == SQUAT_STATE(HERO_STATE_ICEWATER_FREEZE) ||
				other->state == SQUAT_STATE(HERO_STATE_ELECTRIC_DEATH) ||
				other->state == SQUAT_STATE(HERO_STATE_DEATH_NO_FALL) ||
				other->state == SQUAT_STATE(HERO_STATE_WAIT_FOR_RESURRECT) ||
				GB_VehicleIsHeroInDeadVehicle(other)) &&
				IsPlayerLinkHealthy(other) && distSq < SQUAT_LIMIT(2.25f)) {
				checkGangSquats = true;
				++squats[hero->mpIndex];
			}
		} else if (GetJuggSafeTeam(*slot) == GetJuggSafeTeam(hero) && distSq < SQUAT_LIMIT(6.25f)) {
			++numGangSquatters;
		}
	} while (++slot, --i >= 0);

	if (checkGangSquats && numGangSquatters > 0)
		g_GameControllerData.playerStats.squats[hero->mpIndex] += numGangSquatters;
}

#undef SQUAT_STATE
#undef SQUAT_LIMIT
