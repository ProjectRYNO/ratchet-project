// Uncomment a draft to test its C++ implementation in this object.
// #define GUBER_DRAFT_DO_BEHAVIOR_SWING

#include "common.h"
#include "game_section.h"
#include "game_vu0.h"
#include "../mathfunc_inline.h"
#include "../fastfunc.h"
#include "Hero.h"
#include "HeroMath.h"
#include "../mathutil.h"
#include "../sound.h"
#include "HeroInitBodyState.h"
#include "../gameglobals.h"
MobyInstance *CreateMoby(s32, s32) __asm__("CreateMoby");
void PostUpdateMoby(MobyInstance *) __asm__("PostUpdateMoby");
s16 sound_MobyPlay(u32, u32, MobyInstance *) __asm__("sound_MobyPlay");
s128 VecLimitLen2(s128, float) __asm__("VecLimitLen2");
void SurfBob(Hero *) __asm__("SurfBob");
extern float NtscPalSpeedAdjuster;
void DoBehavior_IceCube(Hero *) __asm__("DoBehavior_IceCube");

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/HeroBehavior", DoBehavior);

extern HeroAttackDef PlayerAttackDefs[11];
extern s32 SphericalWorld;
extern float NtscPalSpeedPerSecAdjuster;
extern float NtscPalAccelPerSecAdjuster;
extern float NtscPalAccelAdjuster;
float Delt(float &, float, float) __asm__("Delt");
float FastSubRots(float, float) __asm__("FastSubRots");
float ZRotDiffSpherical(Hero *, vec4 &, s32) __asm__("ZRotDiffSpherical");
void Turn(Hero *, float, float, float, s32) __asm__("Turn");
void SetAttackRot(Hero *, float, float, float) __asm__("SetAttackRot");
void ThrustModeAccel(Hero *, float, float) __asm__("ThrustModeAccel");
void ThrustToMotion(Hero *, vec4 &) __asm__("ThrustToMotion___dupe2");
void ThrustToMotion(Hero *, float) __asm__("ThrustToMotion");
void AddGravity(Hero *, vec4 &, vec4 &, float) __asm__("AddGravity");
s32 EdgeStop(Hero *, float, float, float) __asm__("EdgeStop");
extern s32 PlayerWalkStartFrames[2] __asm__("D_220BC0");
void SpawnWaterRings(Hero *, s32, s32) __asm__("SpawnWaterRings");
void GetIdealThrustFromPad(Hero *, float, s32) __asm__("GetIdealThrustFromPad");
s32 IdleCycleFiringTransition(Hero *) __asm__("IdleCycleFiringTransition");
s32 CoreIdle(Hero *, s32) __asm__("CoreIdle");
void TransAnim(Hero *, s32, s32, float, s32) __asm__("TransAnim");
void ScaleAnim(Hero *, float, float, float, float) __asm__("ScaleAnim");
void ApplyTaper(Hero *, float) __asm__("ApplyTaper");
u64 HasGadget(GadgetBox *, s32) __asm__("HasGadget");
void KneeBumpMotion(Hero *, s32) __asm__("KneeBumpMotion");
void WallSloopMotion(Hero *) __asm__("WallSloopMotion");
void DoBehavior_NonMoving(Hero *) __asm__("DoBehavior_NonMoving");
GAME_SECTION(DoBehavior_NonMoving) void DoBehavior_NonMoving(Hero *hero)
{
	if ((hero->previousState == HERO_STATE_DEATH_FALL || hero->previousState == HERO_STATE_DEATH_NO_FALL) && hero->state == HERO_STATE_WAIT_FOR_RESURRECT) {
		((void (**)(Hero *))hero->__vtable)[14](hero);
		return;
	}

	if (hero->inShallowWater) SpawnWaterRings(hero, 15, 30);
	EdgeStop(hero, 3.7f, 0.0f, 0.35f);

	if (bootSettings.FirstPersonModeOn[hero->mpIndex] || (({
		u8 looking = 0;
		if (hero->state == HERO_STATE_LOOK || hero->state == HERO_STATE_TARGETING || hero->lookAndThrowWrench || hero->lookAndGetHit)
			looking = 1;
		s64 result = (u8)looking;
		result;
	}) && (hero->invisible || !hero->isLocal))) {
		hero->turn.idealVec = hero->fps.fVars.mtx.m_v0;
		hero->turn.ideal = hero->fps.fVars.z_rot;
	} else if (hero->lockOn.strafing) {
		hero->turn.idealVec = hero->camUMtx.m_v0;
		hero->turn.ideal = hero->camRot.z;
	} else GetIdealThrustFromPad(hero, 1.0f, 0);

	if (hero->state == HERO_STATE_SKID && IdleCycleFiringTransition(hero)) return;
	if (!hero->lookAndThrowWrench && !hero->timers.noInput &&
		(hero->state == HERO_STATE_CROUCH || hero->state == HERO_STATE_LOOK || hero->state == HERO_STATE_TARGETING || hero->lookAndCrouch)) {
		if (hero->state == HERO_STATE_CROUCH) {
			Turn(hero, NtscPalAccelAdjuster * 0.002f * hero->heroSpeedAdjuster,
				NtscPalAccelAdjuster * 0.07f * hero->heroSpeedAdjuster,
				NtscPalSpeedPerSecAdjuster * 6.981317f * hero->heroSpeedAdjuster, 0);
		} else {
			Turn(hero, NtscPalAccelAdjuster * 0.037f * hero->heroSpeedAdjuster,
				NtscPalAccelAdjuster * 0.13f * hero->heroSpeedAdjuster,
				NtscPalSpeedPerSecAdjuster * 12.217304f * hero->heroSpeedAdjuster, 0);
		}
		if (fastAbs(hero->turn.speed) > NtscPalSpeedPerSecAdjuster * 0.34906584f * hero->heroSpeedAdjuster) {
			s32 anim = 6;
			if (hero->pMoby->animSeqId != anim && hero->anim.mayaFrm >= 21.0f) {
				s32 interp = 8;
				if (hero->hitPoints == 1.0f) interp = 12;
				if (hero->prePreviousState == HERO_STATE_GLOVE_ATTACK || hero->previousState == HERO_STATE_GLOVE_ATTACK) interp = 15;
				if (hero->prePreviousState == HERO_STATE_THROW_SHURIKEN || hero->previousState == HERO_STATE_THROW_SHURIKEN) interp = 15;
				if (hero->previousState == HERO_STATE_COMBO_ATTACK || hero->previousState == HERO_STATE_FLAIL_ATTACK) interp = 13;
				if (hero->prePreviousState == HERO_STATE_FALL || hero->prePreviousState == HERO_STATE_SWING_FALL) interp = 18;
				if (hero->prePreviousType == HERO_TYPE_JUMP && hero->jump.land_timer > 5) interp = 13;
				if (anim == 6) TransAnim(hero, 6, PlayerWalkStartFrames[0], interp, 0);
				else TransAnim(hero, 6, 0, interp, 0);
				float speed = fastAbs(hero->turn.speed);
				float rate = NtscPalSpeedPerSecAdjuster * 3.3161256f * hero->heroSpeedAdjuster; float scale = speed / rate;
				hero->anim.speed = (scale >? 0.55f) <? 2.5f;
			}
		} else if (hero->turn.speed == 0.0f && !hero->firing && hero->pMoby->animSeqId != CoreIdle(hero, 0)) {
			TransAnim(hero, CoreIdle(hero, 0), 0, 7.0f, 0);
		}
	}

	hero->thrust.ideal = 0.0f;
	float decel;
	if (hero->state == HERO_STATE_SKID) {
		decel = NtscPalAccelPerSecAdjuster * 27.0f * hero->heroSpeedAdjuster * ((hero->move.ascent + 1.0f) <? 1.0f);
		hero->skidDecel = decel;
		float timeToStop = hero->move.speed2D / decel;
		if (timeToStop > 5.0f && hero->pMoby->animSeqT < 5.5f) {
			ScaleAnim(hero, 13.0f, timeToStop, 0.5f, -1.0f);
			hero->anim.speed = hero->anim.speed <? 1.1f;
		} else if (hero->pMoby->animSeqT > 6.5f) hero->anim.speed = 1.0f;
	} else if (hero->state == HERO_STATE_CROUCH || hero->lookAndCrouch) {
		decel = NtscPalAccelPerSecAdjuster * 27.0f * hero->heroSpeedAdjuster;
	} else {
		decel = NtscPalAccelPerSecAdjuster * 17.7f * hero->heroSpeedAdjuster;
	}

	vec4 *initial = &hero->move.behavior;
	ThrustModeAccel(hero, 0.0f, decel);
	register vec4 *result __asm__("$2") = initial;
	vec4 *behavior = result;
	register s128 zero __asm__("$0");
	hero->move.behavior.v = zero;
	ApplyTaper(hero, decel);

	if (hero->hotspots.magnetic && HasGadget(hero->pGadgetBox, 18)) {
		if (hero->ground.dist > 0.2f)
			AddGravity(hero, *behavior, hero->move.actualFromBehavior, NtscPalAccelPerSecAdjuster * 22.0f * hero->heroSpeedAdjuster);
		else {
			AddGravity(hero, *behavior, *behavior, NtscPalAccelPerSecAdjuster * 54.0f * hero->heroSpeedAdjuster);
			if (hero->ground.pMoby) {
				hero->ground.dist = 0.0f;
				hero->pos = hero->ground.point;
				hero->ground.offGood = 0;
			}
		}
	} else {
		KneeBumpMotion(hero, 0);
		if (hero->ground.offGood) {
			if (hero->state != HERO_STATE_DEATH_NO_FALL) {
				AddGravity(hero, *behavior, hero->move.actualFromBehaviorGrav, NtscPalAccelPerSecAdjuster * 25.0f * hero->heroSpeedAdjuster);
				WallSloopMotion(hero);
			}
		} else if (hero->state != HERO_STATE_DEATH_NO_FALL)
			AddGravity(hero, *behavior, *behavior, NtscPalAccelPerSecAdjuster * 54.0f * hero->heroSpeedAdjuster);
	}
}

void SpawnWaterWake(Hero *, s32, s32) __asm__("SpawnWaterWake");
void SpawnWaterDrops(Hero *, s32, s32) __asm__("SpawnWaterDrops");
void SpawnWaterBubbles(Hero *, s32, s32, s32) __asm__("SpawnWaterBubbles");
s32 HandGadgetID(Hero *) __asm__("HandGadgetID");
s32 PadRingBitsOn(s32, s32, s32 *, PAD *) __asm__("PadRingBitsOn");
float PadRingAng(s32, PAD *) __asm__("PadRingAng");
float FastDiffRots(float, float) __asm__("FastDiffRots");
void GetIdealThrustForWalk(Hero *) __asm__("GetIdealThrustForWalk");
float ForwardComponent(Hero *, s128) __asm__("ForwardComponent");
void HandleStrafeMovement(Hero *) __asm__("HandleStrafeMovement");
void GunTurnWalk(Hero *) __asm__("GunTurnWalk");
void SetBankTwistSway(Hero *) __asm__("SetBankTwistSway");
void DoBehavior_Walk(Hero *) __asm__("DoBehavior_Walk");

#define WALK_STRAFING(h) \
	(((h)->lockOn.strafing || ((h)->fps.active == 1 && PadRingBitsOn(0x28, 2, 0, (h)->pPad) && \
		HandGadgetID(h) != 1 && HandGadgetID(h) != 15)) && (h)->state != HERO_STATE_CHARGE_JUMP)

GAME_SECTION(DoBehavior_Walk) void DoBehavior_Walk(Hero *hero)
{
	bool water = false;
	if (hero->hotspots.water && hero->waterDepth < 0.25f) water = true;
	if (hero->inShallowWater || water) {
		if (hero->move.speed2D > NtscPalSpeedPerSecAdjuster * hero->heroSpeedAdjuster) SpawnWaterWake(hero, 0, 2);
		if (hero->move.speed2D > NtscPalSpeedPerSecAdjuster * 0.5f * hero->heroSpeedAdjuster) {
			SpawnWaterRings(hero, 40, 5);
			SpawnWaterDrops(hero, 2, 4);
		}
		SpawnWaterBubbles(hero, 5, 2, 0);
	}

	if (!WALK_STRAFING(hero)) {
		if (hero->move.speed2D < NtscPalSpeedPerSecAdjuster * 1.7f * hero->heroSpeedAdjuster) {
			hero->walk.ideal_motion = 1;
			if (fastAbs(hero->turn.diff) > 2.0943952f && hero->stickStrength == 1.0f) hero->walk.qturning = 1;
		}
		float ang = PadRingAng(1, hero->pPad);
		float prev = PadRingAng(7, hero->pPad);
		if (FastDiffRots(ang, prev) > 1.9198622f && fastAbs(hero->turn.diff) > 1.2217305f && hero->stickStrength == 1.0f) {
			hero->walk.qturning = 1;
			hero->walk.ideal_motion = 1;
		}
		if (fastAbs(hero->turn.diff) < 0.08726646f) hero->walk.ideal_motion = 0;
	}

	if (hero->timers.timeSinceStrafe < 3 && fastAbs(hero->turn.diff) > 1.5707964f && hero->lockOn.strafingBack) {
		hero->walk.qturning = 1;
		hero->walk.ideal_motion = 1;
	}
	if (hero->walk.qturning && fastAbs(hero->turn.diff) < 0.06981317f) hero->walk.qturning = 0;

	if (hero->stickStrength < 0.2f) {
		if (hero->walk.idealAngSet) hero->walk.qturning = 1;
		hero->turn.idealVec = hero->walk.idealTurnVec;
		hero->turn.ideal = hero->walk.idealTurnAng;
		hero->thrust.ideal = 0.0f;
	} else {
		GetIdealThrustForWalk(hero);
		s32 id = -1;
		if (hero->gadgets[0].state == 2) id = hero->gadgets[0].id;
		if (id == 1 && (hero->analogStickStrength == 1.0f || hero->walk.idealAngSet) && !hero->cycleFiring) {
			hero->walk.idealTurnVec = hero->turn.idealVec;
			hero->walk.idealTurnAng = hero->turn.ideal;
			hero->walk.idealAngSet = 1;
		} else {
			hero->walk.idealTurnVec = hero->mtx.m_v0;
			hero->walk.idealTurnAng = hero->rot.z;
		}
	}

	if (hero->wind.speed > 0.0f) {
		float sum = hero->thrust.ideal + ForwardComponent(hero, hero->wind.vel.v);
		((volatile Hero *)hero)->thrust.ideal = sum;
		float scale = ((volatile float &)NtscPalSpeedPerSecAdjuster);
		register s128 zero __asm__("$0");
		((volatile Hero *)hero)->wind.vel.v = zero;
		hero->thrust.ideal = sum >? (scale * 0.7f * hero->heroSpeedAdjuster);
	}

	float factor = 1.0f;
	if (WALK_STRAFING(hero)) HandleStrafeMovement(hero);
	else {
		hero->lockOn.strafeRot = hero->rot.z;
		hero->lockOn.strafeIdealVec = hero->mtx.m_v0;
		if (hero->subState == 1 && !hero->walk.qturning && !hero->cycleFiring) {
			Turn(hero, NtscPalAccelAdjuster * 0.037f * hero->heroSpeedAdjuster,
				NtscPalAccelAdjuster * 0.13f * hero->heroSpeedAdjuster,
				NtscPalSpeedPerSecAdjuster * 12.217304f * hero->heroSpeedAdjuster, 0);
		} else {
			float delta = fastAbs(hero->turn.diff);
			if ((hero->stickStrength < 0.9f || (hero->cycleFiring && !hero->walk.qturning)) && delta > 0.7853982f) factor = 0.0f;
			GunTurnWalk(hero);
		}
	}

	SetBankTwistSway(hero);
	if (hero->walk.qturning) {
		float limit = NtscPalSpeedPerSecAdjuster * 7.25f * hero->heroSpeedAdjuster - NtscPalSpeedPerSecAdjuster * 5.5f * hero->heroSpeedAdjuster * fastAbs(hero->turn.diff) / 3.1415927f;
		hero->thrust.ideal = hero->thrust.ideal <? (limit >? 0.0f);
	}

	float accel = NtscPalAccelPerSecAdjuster * 37.0f * hero->heroSpeedAdjuster * factor;
	float decel = NtscPalAccelPerSecAdjuster * 30.0f * hero->heroSpeedAdjuster;
	if (hero->walk.qturning) {
		hero->thrust.ideal *= ((2.6179938f - hero->turn.diff) <? 1.0f) >? 0.2f;
		decel = ((volatile float &)NtscPalAccelPerSecAdjuster) * 17.0f * hero->heroSpeedAdjuster;
	}
	float diff = fastAbs(hero->turn.diff);
	if (hero->stickStrength < 0.75f && diff > 0.61086524f) hero->thrust.ideal *= (1.0f - diff * 0.4f) >? 0.0f;
	ThrustModeAccel(hero, accel, decel);

	if (hero->walk.ideal_motion || WALK_STRAFING(hero)) {
		if (!hero->gravityType) ThrustToMotion(hero, WALK_STRAFING(hero) ? hero->lockOn.strafeRot : hero->turn.ideal);
		else if (WALK_STRAFING(hero)) ThrustToMotion(hero, hero->lockOn.strafeIdealVec);
		else ThrustToMotion(hero, hero->turn.idealVec);
	} else ThrustToMotion(hero, 99999.0f);

	KneeBumpMotion(hero, 0);
	if (hero->timers.edgeStop) EdgeStop(hero, 5.0f, 0.2f, 0.35f);
	if (hero->ground.offGood) {
		AddGravity(hero, hero->move.behavior, hero->move.actualFromBehaviorGrav, NtscPalAccelPerSecAdjuster * 25.0f * hero->heroSpeedAdjuster);
		WallSloopMotion(hero);
	} else AddGravity(hero, hero->move.behavior, hero->move.behavior, NtscPalAccelPerSecAdjuster * 54.0f * hero->heroSpeedAdjuster);
}

typedef struct collDamIn {
	/* 0x00 */ vec4 momentum;
	/* 0x10 */ MobyInstance *pMoby;
	/* 0x14 */ s32 damageFlags;
	/* 0x18 */ u8 damageClass;
	/* 0x19 */ u8 damageStrength;
	/* 0x1a */ u16 damageIndex;
	/* 0x1c */ float damageHp;
	/* 0x20 */ s32 flags;
	/* 0x24 */ float damageHeroHp;
	/* 0x28 */ s32 shotUID;
	/* 0x2c */ s32 pad[1];
} collDamIn_t;

extern s32 g_gameType;
extern Hero *g_Hero[];
extern MobyInstance *CollMobyList[];
struct WaterTile;
extern WaterTile *WaterTiles;
extern s32 WaterTileCnt;
void WaterTile_PutDrop(WaterTile *, s32, float, float, float, float, s32) __asm__("WaterTile_PutDrop");
void FUN_00415f40(MobyInstance *, Hero *, s32) __asm__("FUN_00415f40");
void SpawnWaterSplash(Hero *, s32, s32, s32) __asm__("SpawnWaterSplash");
s32 CollMobysSphere_Fix(vec4 *, float, s32, MobyInstance *, collDamIn_t *) __asm__("CollMobysSphere_Fix");
s32 CollLine_Fix(vec4 *, vec4 *, s32, MobyInstance *, s32) __asm__("CollLine_Fix");
void VerticalThrust(Hero *, vec4 &, vec4 &, float) __asm__("VerticalThrust");
void ForwardThrust(Hero *, vec4 &, vec4 &, float) __asm__("ForwardThrust");
void JumpTurnTrans(Hero *) __asm__("JumpTurnTrans");
float RelativeZComponent(Hero *, vec4 &) __asm__("RelativeZComponent");
void UpdateMotionBlur(MotionBlur &, s32) __asm__("UpdateMotionBlur");
s32 MB_isCrate(MobyInstance *) __asm__("MB_isCrate");
// The two by-value vectors use 128-bit argument registers.
void CollDamageMobyDirect(MobyInstance *, MobyInstance *, s32, float, s128,
						  s128) __asm__("CollDamageMobyDirect___dupe2");
void SpawnLavaAssParticles(Hero *) __asm__("SpawnLavaAssParticles");
void JumpThrustGrav(Hero *) __asm__("JumpThrustGrav");

void DoBehavior_Jump(Hero *) __asm__("DoBehavior_Jump");

GAME_SECTION(DoBehavior_Jump) void DoBehavior_Jump(Hero *hero)
{
	volatile vec4 work[2];
	volatile vec4 near, far, pos;
	vec4 velocity;
	if (hero->jump.onIce && hero->hotspots.ice)
		hero->thrust.ideal = hero->thrust.actual;
	else if (hero->state == HERO_STATE_JUMP_TO_POS) {
		hero->thrust.ideal = hero->thrust.actual;
		if (hero->jump.land_timer)
			hero->thrust.ideal =
				hero->thrust.ideal <? ((volatile float &)NtscPalSpeedPerSecAdjuster) * 7.25f * hero->heroSpeedAdjuster;
	} else {
		if (hero->jump.land_timer)
			GetIdealThrustFromPad(hero, NtscPalSpeedPerSecAdjuster * 7.25f * hero->heroSpeedAdjuster, 0);
		GetIdealThrustFromPad(hero, hero->jump.maxXySpeed, 0);
	}
	if (!g_gameType) {
		register float zero __asm__("$f0") = 0;
		float vz = ((float *)&hero->move.behavior)[2];
		if (vz <= zero) {
			s32 n = CollMobysSphere_Fix(&hero->pos, 0.05f, 1, hero->pMoby, 0);
			for (s32 i = 0; i < n; i++) {
				MobyInstance *m = CollMobyList[i];
				s32 available = 1;
				if (!m || m->state == 0xfe || m->state == 0xfd || m->oClass != 0x1099)
					continue;
				// The final retail preload reads the adjacent ObjectList word, then exits without using it.
				Hero *other = g_Hero[0];
				for (s32 j = 0; j < 10; other = *(Hero **)((u32)g_Hero + (++j) * sizeof(*g_Hero))) {
					if (!other)
						continue;
					MobyInstance *g = (MobyInstance *)other->gadgets[0].pMoby;
					if (g && g->state != 0xfe && g->state != 0xfd && other->gadgets[0].id == 6 && g->pVar &&
						*(MobyInstance **)g->pVar == m) {
						available = 0;
						break;
					}
				}
				if (available)
					FUN_00415f40(m, hero, 0);
			}
		}
	}
	if (hero->state == HERO_STATE_WATER_JUMP) {
		if (hero->timers.state == 20) {
			SpawnWaterSplash(hero, 3, 16, 1);
			if (WaterTiles) {
				s128 pair = hero->pos.v;
				s128 tmp;
				float x, y;
				MMI_OP("prot3w %0, %2\n\tmtc1 %0,%1" : "=r"(tmp), "=f"(y) : "r"(pair));
				x = vecLowFloat(pair);
				WaterTile_PutDrop(WaterTiles, WaterTileCnt, x, y, 0.4f, 0.35f, 0);
			}
		}
		if (hero->anim.mayaFrm >= 4 && hero->anim.mayaFrm <= 7)
			SpawnWaterBubbles(hero, 7, 0, 0);
	}
	if (hero->timers.state == hero->jump.pushOffTime)
		hero->jump.takeoffPos.v = hero->pos.v;
	if (hero->jump.land_timer || (hero->timers.state < hero->jump.pushOffTime && hero->state != HERO_STATE_FLIP_JUMP &&
								  hero->state != HERO_STATE_CHARGE_JUMP && hero->state != HERO_STATE_JINK_JUMP &&
								  hero->state != HERO_STATE_WALL_JUMP && hero->state != HERO_STATE_LEDGE_JUMP)) {
		Turn(hero, NtscPalAccelAdjuster * 0.015f * hero->heroSpeedAdjuster,
			 NtscPalAccelAdjuster * 0.2f * hero->heroSpeedAdjuster,
			 NtscPalSpeedPerSecAdjuster * 15.009831f * hero->heroSpeedAdjuster, 0);
		float tmpThrust = hero->thrust.actual;
		if (hero->jump.land_timer > 1)
			hero->thrust.actual *= 0.4f;
		if (WALK_STRAFING(hero))
			ThrustToMotion(hero, hero->lockOn.strafeRot);
		else
			ThrustToMotion(hero, 99999.0f);
		hero->thrust.actual = tmpThrust;
		if (hero->jump.land_timer != 1)
			ThrustModeAccel(hero, hero->jump.accel, hero->jump.decel);
		if (hero->jump.land_timer && hero->pPad->handsOffStick && hero->ground.stickLanding)
			hero->thrust.actual = 0;
		if (hero->jump.land_timer)
			ApplyTaper(hero, hero->jump.decel);
		float runAdjust = hero->heroSpeedAdjuster;
		if (hero->state == HERO_STATE_RUN_JUMP && hero->timers.state < hero->jump.pushOffTime + 4)
			ForwardThrust(hero, hero->move.behavior, hero->move.behavior,
						  NtscPalAccelPerSecAdjuster * 16.0f * runAdjust * hero->timers.state);
		if (hero->state == HERO_STATE_LONG_JUMP && hero->timers.state < 34)
			ForwardThrust(hero, hero->move.behavior, hero->move.behavior,
						  NtscPalAccelPerSecAdjuster * 53.0f * hero->heroSpeedAdjuster * hero->timers.state);
		if (hero->timers.state < 10 && hero->stickStrength > 0.2f) {
			near.v = hero->pos.v;
			VerticalThrust(hero, (vec4 &)near, (vec4 &)near, 0.5f);
			ForwardThrust(hero, (vec4 &)far, (vec4 &)near, 0.95f);
			if (CollLine_Fix((vec4 *)&near, (vec4 *)&far, 4, hero->pMoby, 0))
				hero->jump.minForwardThrust = 1;
		}
	} else {
		JumpTurnTrans(hero);
		if (hero->state == HERO_STATE_WATER_JUMP) {
			s128 len = hero->move.behavior.v;
			len = vecSquareFree(len);
			len = vecSum2(len);
			qSqrt(len);
			work[0].v = len;
			qWait();
			float scale = ((volatile float &)NtscPalSpeedPerSecAdjuster);
			len = qRead();
			float lenXY;
			s128 tmp;
			VU0_OP("qmfc2.ni %0,%2\n\tmtc1 %0,%1" : "=r"(tmp), "=f"(lenXY) : "j"(len));
			work[1].v = len;
			float amount = scale * 3.7f * hero->heroSpeedAdjuster;
			s128 src = hero->move.behavior.v;
			register s128 dst __asm__("vf3");
			register s128 sq __asm__("vf2");
			VU0_ASM("vmove.xyzw %0,%2\n\tvmul.xyzw %1,%0,%0\n\tvaddy.x %1,%1,%1y" : "=&j"(dst), "=j"(sq) : "j"(src));
			float speed = lenXY <? amount;
			s64 mag;
			mag = vecBits(sq);
			register s32 input __asm__("$2");
			input = floatBits(speed);
			work[0].v = sq;
			VU0_ASM("qmtc2.ni %1,%0\n\tvrsqrt Q,%0x,%2x" : "=j"(len) : "r"(input), "j"(sq));
			if (mag) {
				qWait();
				dst = src;
				dst = qScale2(dst);
				hero->move.behavior.v = dst;
			} else {
				dst = vecZero2();
				hero->move.behavior.v = dst;
			}
		}
	}
	float height = hero->ground.height;
	if (hero->jump.camHeight < height)
		hero->jump.camHeight =
			hero->jump.camHeight + NtscPalSpeedPerSecAdjuster * 6.0f * hero->heroSpeedAdjuster <? height;
	float cam = hero->jump.camHeight;
	float z = ((float *)&hero->pos)[2];
	s32 lower = z < cam;
	if ((u8)lower)
		hero->jump.camHeight = ((float *)&hero->pos)[2];
	if (hero->timers.state > hero->jump.pushOffTime && RelativeZComponent(hero, hero->move.behavior) < 0.001f &&
		(!hero->jump.useNonParabAscent || hero->timers.state > hero->jump.nonParab.endThrustTime) &&
		hero->timers.state > 17) {
		hero->jump.descend = 1;
		if (hero->jump.nonParab.descendGravity != 0)
			hero->jump.gravity = hero->jump.nonParab.descendGravity;
	}
	SetBankTwistSway(hero);
	if ((!hero->isLocal || hero->fps.active != 2) &&
		(hero->state == HERO_STATE_CHARGE_JUMP || hero->state == HERO_STATE_ROCKET_JUMP))
		UpdateMotionBlur(hero->motionBlur, hero->timers.state < 13 ? 0 : 2);
	if ((!hero->isLocal || hero->fps.active != 2) && hero->state == HERO_STATE_MOON_JUMP)
		UpdateMotionBlur(hero->motionBlur, hero->timers.state < 14 ? 0 : 2);
	if (hero->state == HERO_STATE_CHARGE_JUMP && hero->timers.state >= 9 && hero->anim.mayaFrm < 28) {
		register s32 yBits __asm__("$5") = fastZeroOrdered();
		register s32 xBits __asm__("$4") = 0x3f4ccccd;
		register s128 lo __asm__("$3");
		MMI_ASM("pextlw %0,%1,%2" : "=r"(lo) : "r"(yBits), "r"(xBits));
		register s32 wBits __asm__("$7") = fastZeroOrdered();
		register s32 zBits __asm__("$6") = 0x3e99999a;
		register s128 hi __asm__("$2");
		MMI_ASM("pextlw %0,%1,%2" : "=r"(hi) : "r"(wBits), "r"(zBits));
		register s128 packed __asm__("$4");
		packed = wordsJoinLow(hi, lo);
		register vec4 *mtx __asm__("$6") = (vec4 *)&hero->mtx;
		s128 off;
		VU0_ASM("qmtc2.ni %1,%0" : "=j"(off) : "r"(packed));
		float radius = 0.9f;
		VU0_ASM("sqc2 %1,%0" : "=m"(pos.v) : "j"(off));
		vec4 *center = (vec4 *)&pos;
		s32 mask = 0;
		collDamIn_t *hit = 0;
		s128 x = mtx[0].v;
		register s128 y __asm__("vf1");
		VU0_OP("lqc2 %0,16(%1)" : "=j"(y) : "r"(mtx), "m"(mtx[1].v));
		accMulX(x, off);
		x = mtx[2].v;
		VU0_ASM("vmadday.xyzw ACC,%0,%1y" : : "j"(y), "j"(off));
		y = mtx[3].v;
		accMaddZ(x, off);
		x = hero->pos.v;
		y = accMaddWRow(y, off);
		pos.v = y;
		volatile vec4 &ip = *(volatile vec4 *)work;
		ip.v = y;
		VU0_ASM("vadd.xyz %0,%0,%1" : "+j"(y) : "j"(x));
		((vec4 &)pos).v = y;
		s32 hitCnt = CollMobysSphere_Fix(center, radius, mask, hero->pMoby, hit);
		if (hitCnt) {
			register s128 initial __asm__("$2") = hero->move.actual.v;
			((volatile vec4 &)velocity).v = initial;
			y = velocity.v;
			register s32 multiplier __asm__("$2") = 0x40e00000;
			VU0_ASM("qmtc2.ni %1,%0" : "=j"(off) : "r"(multiplier));
			y = vecScale3Free(y, off);
			velocity.v = y;
			for (s32 i = 0; i < hitCnt; i++) {
				if (MB_isCrate(CollMobyList[i])) {
					register MobyInstance *a __asm__("$4") = CollMobyList[i];
					register MobyInstance *b __asm__("$5") = hero->pMoby;
					register s128 vel __asm__("$8") = velocity.v;
					CollDamageMobyDirect(a, b, 0x800, 1.0f, hero->pos.v, vel);
				}
			}
		}
	}
	if (hero->state == HERO_STATE_LAVA_JUMP) {
		register float rate __asm__("$f0") = NtscPalSpeedPerSecAdjuster;
		if (!hero->jump.descend) {
			float vz;
			HERO_LOAD_FLOAT_ORDERED(vz, ((vec4f *)&hero->move.behavior)->z);
			float coeff = 1.5f;
			register float adjust __asm__("$f1") = hero->heroSpeedAdjuster;
			s32 rising;
			if (rate * coeff * adjust < vz)
				rising = 1;
			else
				rising = ({
					union {
						float f;
						s32 i;
					} u;
					u.i = 0;
					register float bit __asm__("$2") = u.f;
					u.f = bit;
					u.i;
				});
			if ((u8)rising)
				SpawnLavaAssParticles(hero);
		}
	}
	JumpThrustGrav(hero);
}

#undef WALK_STRAFING

#ifdef GUBER_DRAFT_DO_BEHAVIOR_SWING
// Nonmatching C++ draft. Keep the retail fallback until linked bytes match.
float FastAddRots(float, float) __asm__("FastAddRots");
float AccelDeltAng(float &, float, float &, float, float, float, s32) __asm__("AccelDeltAng");
float FastArcTan(float, float) __asm__("FastArcTan");
float AccelDelt(float &, float, float &, float, float, float) __asm__("AccelDelt");
void DoBehavior_Swing(Hero *) __asm__("DoBehavior_Swing");

static inline float swingScalar(s128 v)
{
	return vecLowFloatOrdered(vecToGpr(v));
}

static inline s128 swingRow(float x,float y,float z)
{
	return wordsJoinLow(wordsMergeLow(0,floatBits(z)),wordsMergeLow(floatBits(y),floatBits(x)));
}



#define swingUnit(v,size,one,tmp) \
	({ \
	s128 inputVector=(v);s128 sq=vecSum3(one,vecSquare(inputVector)); \
	s128 scale=vecFromFloat(size); \
	s32 bits=vecBits(sq); \
	vecStore(tmp,sq); qRsqrt(scale,sq); \
	bits?qWaitScale3(vecCopy(inputVector)):vecZero3(); \
	})

#define swingLen(v,one,tmp,xy) \
	({ \
	s128 sq=vecSquare(v); \
	sq=xy?vecSum2(sq):vecSum3(one,sq); \
	qSqrt(sq); \
	vecStore(tmp[0],sq); \
	s128 len=qWaitRead(); \
	vecStore(tmp[1],len); \
	swingScalar(len); \
	})

#define swingDir(angle,speed,trig) \
	({ \
	float magnitude=(speed); s128 pair=vecSinCos(vecFromFloat(angle)); \
	float x=vecLowFloatOrdered(wordsYzx(pair)),y=vecLowFloatOrdered(pair); \
	trig[0]=y; \
	trig[1]=x; \
	vecFromBits(wordsJoinLow(wordsMergeLow(0,0),wordsMergeLow(floatBits(y*magnitude),floatBits(x*magnitude)))); \
	})


register s128 swingZero __asm__("$0");
GAME_SECTION(DoBehavior_Swing) void DoBehavior_Swing(Hero *h)
{
	typedef struct swingWork {
		/* 0x00 */ vec4f ang;
		/* 0x10 */ vec4f rot;
		/* 0x20 */ union {
			/* 0x00 */ volatile float trig[4];
			/* 0x00 */ volatile s128 transformed;
		};
		/* 0x30 */ volatile s128 rows[4];
		/* 0x70 */ volatile s128 inverse[4];
		/* 0xb0 */ s128 temp[2];
		/* 0xd0 */ s128 normal;
		/* 0xe0 */ float maxSpeed;
		/* 0xe4 */ float speed;
		/* 0xf0 */ vec4 thrust;
		/* 0x100 */ vec4 offset;
		/* 0x110 */ vec4 boost;
		/* 0x120 */ volatile s128 one;
	} swingWork_t;
	swingWork_t w;
	if ((h->anim.flags&2) && h->pMoby->animSeqId==31) {
		TransAnim(h,32,10,12.0f,0);
		h->anim.speed=0.3f;
	}

	register MobyInstance *m __asm__("$3")=h->swing.pTarget;

	float oldZ=((volatile float*)&h->move.behavior)[2];
	if (!m || !m->pVar) return;
	if (*(s32 *)((u8 *)m->pVar+0x34)) {
		float z=m->rot.z;
		if (FastDiffRots(z,h->rot.z)>90.0f) z=FastAddRots(z,3.1415927f);
		AccelDeltAng(h->swing.forwardAng,z,h->swing.alignRotSpeed,NtscPalAccelAdjuster*0.02f*h->heroSpeedAdjuster,NtscPalAccelAdjuster*0.3f*h->heroSpeedAdjuster,0,0);
	}
	*(volatile float *)&h->turn.ideal=h->swing.forwardAng;
	Turn(h,NtscPalAccelAdjuster*0.02f*h->heroSpeedAdjuster,NtscPalAccelAdjuster*0.3f*h->heroSpeedAdjuster,NtscPalSpeedPerSecAdjuster*4.712389f*h->heroSpeedAdjuster,0);
	{
	MobyInstance *target=h->swing.pTarget;
	register s128 one __asm__("vf1")=vecOneFree();
	s128 pos0=h->pos.v;
	register s128 *normal __asm__("$3")=&w.normal;
	register s128 dir __asm__("vf4")=vecSub3(target->pos.v,pos0);
	w.one=one;
	register s128 squared __asm__("vf2")=vecSquare(dir);
	*normal=dir;
	one=vecSum3(one,squared);
	s32 valid=vecBits(one);
	*(volatile s128 *)&w.rot=one;
	qInvSqrt(one);
	if (valid) {
		qWait();
		*normal=qScale3(*normal);
	} else {
		s128 zero=vecZero3();vecStore(w.normal,zero);w.transformed=zero;
	}
	}
	*(volatile s128 *)&w.rot=swingZero;
	register s32 value __asm__("$3")=0x3e6b851f;
	register s128 minZ __asm__("vf1");VU0_ASM("qmtc2.ni %1,%0":"=j"(minZ):"r"(value));
	register s32 zero __asm__("$10")=0;
	register float rx __asm__("$f0")=((volatile float *)&w.rot)[0];
	register s128 vfzero __asm__("vf0");
	register s128 unit __asm__("$8")=vecToGpr(vfzero);
	register s32 xb __asm__("$4");FLOAT_BITS_ORDERED(xb,rx);
	register float ry __asm__("$f1")=((volatile float *)&w.rot)[1];
	register s128 sc __asm__("vf15")=vecFromBits(xb);
	register s32 yb __asm__("$5");FLOAT_BITS_ORDERED(yb,ry);
	register s128 px __asm__("$4");VU0_ASM("vcallms %2\n\tqmfc2.i %0,%1":"=r"(px),"+j"(sc):"i"(VU0_SIN_COS));
	register float rz __asm__("$f14")=h->rot.z;
	sc=vecFromBits(yb);
	register s32 zb __asm__("$6");FLOAT_BITS_ORDERED(zb,rz);
	register s128 py __asm__("$5");VU0_ASM("vcallms %2\n\tqmfc2.i %0,%1":"=r"(py),"+j"(sc):"i"(VU0_SIN_COS));
	register s128 xc __asm__("$2")=wordsYzx(px);
	sc=vecFromBits(zb);
	register float sx __asm__("$f10")=vecLowFloatOrdered(px);
	register s128 pz __asm__("$6");VU0_ASM("vcallms %2\n\tqmfc2.i %0,%1":"=r"(pz),"+j"(sc):"i"(VU0_SIN_COS));
	register float cx __asm__("$f7")=vecLowFloatOrdered(xc);
	register float sy __asm__("$f8")=vecLowFloatOrdered(py);
	register s128 zc __asm__("$2")=wordsYzx(pz);
	register float sxsy __asm__("$f1")=sx*sy;
	register float cz __asm__("$f5")=vecLowFloatOrdered(zc);
	register float cxsy __asm__("$f4")=cx*sy;
	register float sz __asm__("$f2")=vecLowFloatOrdered(pz);
	register float neg __asm__("$f6")=-cz; register s128 yc __asm__("$2")=wordsYzx(py);
	w.trig[1]=cx;
	register float cy __asm__("$f3")=vecLowFloatOrdered(yc);
	w.trig[0]=sx;
	w.trig[0]=sy; w.trig[1]=cy;
	w.trig[0]=sz; w.trig[1]=cz;
	register s128 n __asm__("vf4")=vecMaxZ(w.normal,minZ);
	w.inverse[3]=unit;
	w.rot.z=rz;
	s128 az;MMI_OP("pextlw %0,%1,%2":"=r"(az):"r"(zero),"r"(floatBits(-sy)));s128 a=wordsJoinLow(az,wordsMergeLow(floatBits(cy*sz),floatBits(cy*cz)));
	s128 b=wordsJoinLow(wordsMergeLow(zero,floatBits(cy*sx)), wordsMergeLow(floatBits(cx*cz+sxsy*sz),floatBits(cz*sxsy-cx*sz)));
	s128 c=wordsJoinLow(wordsMergeLow(zero,floatBits(cx*cy)), wordsMergeLow(floatBits(neg*sx+cxsy*sz),floatBits(cxsy*cz+sx*sz)));
	s128 d=unit;
	w.rows[3]=vfzero;
	s128 ab=wordsMergeLow(b,a),cd=wordsMergeLow(d,c);
	s128 hi=wordsMergeHigh(b,a),end=wordsMergeHigh(d,c);
	s128 x=wordsJoinLow(cd,ab),y=wordsJoinHigh(cd,ab),z=wordsJoinLow(end,hi);
	w.inverse[2]=c;
	w.inverse[0]=a; w.inverse[1]=b;
	w.rows[0]=a; w.rows[1]=b;
	accMulX(x,n); accMaddY(y,n); accMaddZ(z,n);
	register s128 local __asm__("vf1")=accMaddW(d,n);
	w.inverse[1]=y; w.inverse[2]=z; w.rows[2]=c;
	w.inverse[0]=x; w.inverse[3]=wordsJoinHigh(end,hi);
	w.transformed=local;
	s128 result=local;s128 rawX=vecToGpr(result);s128 raw=vecToGpr(result);
	float lx=vecLowFloatOrdered(rawX),lz=vecLowFloatOrdered(wordsZFirst(raw));
	((volatile float *)&w.ang)[0]=-FastArcTan(fastSqrt(lx*lx+lz*lz),vecLowFloatOrdered(wordsYzx(raw)));
	float pitch=FastArcTan(lz,lx);
	AccelDeltAng(h->rot.y,pitch,h->rotSpeed.y,NtscPalAccelAdjuster*0.04f*h->heroSpeedAdjuster,NtscPalAccelAdjuster*0.2f*h->heroSpeedAdjuster,NtscPalSpeedPerSecAdjuster*9.599311f*h->heroSpeedAdjuster,0);
	AccelDeltAng(h->rot.x,((volatile float *)&w.ang)[0],h->rotSpeed.x,NtscPalAccelAdjuster*0.04f*h->heroSpeedAdjuster,NtscPalAccelAdjuster*0.2f*h->heroSpeedAdjuster,NtscPalSpeedPerSecAdjuster*9.599311f*h->heroSpeedAdjuster,0);
	register s32 below __asm__("$18")=((float*)&h->pos)[2]<((float*)&h->swing.pTarget->pos)[2];
	if (h->swing.connected && below && h->timers.state>=41 && h->stickStrength>0.25f) {
		GetIdealThrustFromPad(h,1,0);
		float speed=NtscPalSpeedPerSecAdjuster*0.21f*h->heroSpeedAdjuster*h->stickStrength;
		float limit=NtscPalSpeedPerSecAdjuster*5.0f*h->heroSpeedAdjuster;
		h->move.behavior.v=vecAdd3(h->move.behavior.v,vecCopyXyzFree(vecLoadFree(w.thrust.v),swingDir(h->turn.ideal,speed <? limit,w.trig)));
	}
	if (h->swing.connected) {
		s128 diff=vecSub3(h->pos.v,h->swing.pTarget->pos.v);
		if (swingLen(diff,w.one,w.temp,true)<h->swing.idealRadius*1.57f || h->ground.dist>1.5f) {
			AddGravity(h,h->move.behavior,h->move.actual,NtscPalAccelPerSecAdjuster*40.0f*h->heroSpeedAdjuster*h->heroSpeedAdjuster);
			if (h->swing.firstSwing && RelativeZComponent(h,h->move.behavior)>0)
				AddGravity(h,h->move.behavior,h->move.behavior,NtscPalAccelPerSecAdjuster*57.0f*h->heroSpeedAdjuster);
		}
		float speed=swingLen(h->move.behavior.v,w.one,w.temp,false);
		s128 reverse=vecScale3(h->move.behavior.v,vecFromBits((s32)0xbf800000));
		h->move.behavior.v=vecAdd3(h->move.behavior.v,swingUnit(reverse,speed*(NtscPalSpeedPerSecAdjuster*0.015f*h->heroSpeedAdjuster),vecOne(),w.temp[0]));
	}
	m=h->swing.pTarget;
	if (m && m->pVar) {
		w.maxSpeed=swingLen(h->move.behavior.v,w.one,w.temp,false);
		float max=*(float *)((u8 *)m->pVar+0xc)*h->heroSpeedAdjuster;
		if (max<w.maxSpeed) {
			Delt(w.maxSpeed,max,NtscPalAccelPerSecAdjuster*15.0f*h->heroSpeedAdjuster);
			h->move.behavior.v=swingUnit(h->move.behavior.v,w.maxSpeed,w.one,w.temp[0]);
		}
	}
	float side=FastAddRots(h->rot.z,-1.5707964f);
	s128 pos=vecAdd3(vecCopyXyzFree(vecLoadFree(w.offset.v),swingDir(side,0.15f,w.trig)),h->pos.v);
	s128 delta=vecSub3(vecAdd3(pos,h->move.behavior.v),h->swing.pTarget->pos.v);
	register s128 radial __asm__("$17")=vecToGpr(swingUnit(delta,h->swing.curCableLen,w.one,w.temp[0]));
	float old=h->swing.curCableLen;
	h->move.behavior.v=vecSub3(vecAdd3(h->swing.pTarget->pos.v,radial),pos);
	AccelDelt(h->swing.curCableLen,h->swing.idealRadius,h->swing.radialSpeed,h->swing.radialGain,h->swing.radialDamp,h->swing.radialLimit);
	if (h->swing.curCableLen<swingLen(radial,w.one,w.temp,false))
		h->pos.v=vecAdd3(h->pos.v,swingUnit(radial,h->swing.curCableLen-old,w.one,w.temp[0]));
	if (h->swing.firstSwing && below) {
		w.speed=swingLen(h->move.behavior.v,w.one,w.temp,true);
		float min=NtscPalSpeedPerSecAdjuster*14.0f*h->heroSpeedAdjuster;
		if (w.speed<min) {
			AccelDelt(w.speed,min,h->swing.firstSwingSpeed,NtscPalAccelAdjuster*0.047f*h->heroSpeedAdjuster,NtscPalAccelAdjuster*0.3f*h->heroSpeedAdjuster,0);
			h->move.behavior.v=vecAdd3(h->move.behavior.v,vecCopyXyzFree(vecLoadFree(w.boost.v),swingDir(h->swing.forwardAng,h->swing.firstSwingSpeed,w.trig)));
		}
	}
	if (h->swing.connected && h->ground.offGood && ((oldZ<0 && ((float*)&h->move.behavior)[2]>0) || h->swing.animScaleQueued))
		h->swing.firstSwing=0;
}
#undef swingUnit
#undef swingLen
#undef swingDir
#else // GUBER_DRAFT_DO_BEHAVIOR_SWING
INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/HeroBehavior", DoBehavior_Swing);
#endif

void DoBehavior_JumpAttack(Hero *) __asm__("DoBehavior_JumpAttack");
float RelativeXYComponent(Hero *, vec4 &) __asm__("RelativeXYComponent");
void ScaleRelativeXY(Hero *, vec4 &, vec4 &, float) __asm__("ScaleRelativeXY");
void ScaleRelativeZ(Hero *, vec4 &, vec4 &, float) __asm__("ScaleRelativeZ");
float GetGadgetDamage(GadgetBox *, s32, s32, s32) __asm__("GetGadgetDamage");
void SetCollDamIn(collDamIn_t &, MobyInstance *, s32, float, vec4) __asm__("SetCollDamIn");
s32 MayaFrameTrigger(Hero *, float) __asm__("MayaFrameTrigger");
s32 actuator_dbgplaywave(u32, PAD *) __asm__("actuator_dbgplaywave");
GAME_SECTION(DoBehavior_JumpAttack) void DoBehavior_JumpAttack(Hero *hero)
{
	typedef struct jumpAttackScratch {
		/* 0x00 */ vec4 work[2];
		/* 0x20 */ collDamIn_t dam;
		/* 0x50 */ vec4 vecToTarget;
		/* 0x60 */ vec4 p0;
		/* 0x70 */ float z;
		/* 0x80 */ volatile vec4 temp;
	} jumpAttackScratch_t;
	jumpAttackScratch_t scratch;
	if (hero->anim.interping || hero->anim.mayaFrm < PlayerAttackDefs[hero->attack.id].etcTransFrm)
		hero->gadgets[0].unEquipTimer = 2;
	hero->thrust.ideal = 0.0f;
	s32 hazard = 0;
	if (hero->hotspots.lava || hero->hotspots.quicksand || hero->hotspots.deathsand || hero->ground.dist > 4.0f)
		hazard = 1;

	if (hero->attack.pMoby) {
		register Hero *hp __asm__("$4") = hero;
		s128 target = hero->attack.pMoby->pos.v;
		s128 pos;
		pos = vecLoad(hero->pos.v);
		vec4 *tp = &scratch.vecToTarget;
		target = vecSub3(target, pos);
		scratch.vecToTarget.v = target;
		float dist = RelativeXYComponent(hp, *tp);
		if ((dist > 2.0f && dist < 5.0f) || hazard)
			hero->thrust.ideal = NtscPalSpeedPerSecAdjuster * 4.5f * hero->heroSpeedAdjuster;
		float acc = NtscPalAccelPerSecAdjuster * 25.0f * hero->heroSpeedAdjuster;
		ThrustModeAccel(hero, acc, acc);
		s128 input = hero->mtx.m_v0.v;
		register s128 vec __asm__("vf4");
		s128 sum;
		s128 factor;
		sum = vecOneFree();
		float force = hero->thrust.actual;
		s128 bits;
		FLOAT_BITS_ORDERED(bits, force);
		vec = input;
		factor = bits;
		register s128 prod __asm__("vf2");
		VU0_OP("vmul.xyzw %0,%1,%1" : "=j"(prod) : "j"(vec));
		accSum2(prod);
		sum = accAddZ(sum, prod);
		qRsqrt(factor, sum);
		s64 ok;
		ok = vecBits(sum);
		scratch.work[0].v = sum;
		if (ok) {
			vec = qWaitScale3(input);
		} else {
			vec = vecZero3();
		}

		register float zero __asm__("$f12") = 0.0f;
		VU0_OP("sqc2 %1,%0" : "=m"(scratch.temp.v) : "j"(vec));
		Hero *me = hero;

		ScaleRelativeXY(me, hero->move.behavior, hero->move.behavior, zero);
		s128 curr = hero->move.behavior.v;
		vec = scratch.temp.v;
		curr = vecAdd3Free(curr, vec);
		hero->move.behavior.v = curr;
	} else {
		if (hazard && hero->timers.state < 70)
			hero->thrust.ideal = NtscPalSpeedPerSecAdjuster * 4.5f * hero->heroSpeedAdjuster;
		float acc = NtscPalAccelPerSecAdjuster;
		Hero *owner = hero;
		float mult = 15.0f;

		float speed = hero->heroSpeedAdjuster;
		acc = acc * mult;

		acc = acc * speed;
		ThrustModeAccel(owner, acc, acc);
		float scale = hero->thrust.actual;
		owner = hero;

		ScaleRelativeXY(owner, hero->move.behavior, hero->move.behavior, scale);
	}
	if (hero->attack.rotSet || hero->attack.pMoby) {
		float rot = hero->attack.rot;
		Hero *me = hero;
		s128 ideal = hero->attack.idealVec.v;
		s32 turnDir = 0;
		hero->turn.ideal = rot;
		hero->turn.idealVec.v = ideal;
		float gain = 0.05f;
		float damp = *(volatile float *)&NtscPalAccelAdjuster;
		float frac = 0.2f;
		float limit = NtscPalSpeedPerSecAdjuster;
		gain = damp * gain;
		float maximum = 16.929693f;
		damp = damp * frac;
		float speed = hero->heroSpeedAdjuster;
		limit = limit * maximum;
		Turn(me, gain * speed, damp * speed, limit * speed, turnDir);
	} else if (hero->anim.mayaFrm < 25.0f) {
		SetAttackRot(hero, 8.0f, 1.04719758f, 1.04719758f);
	}
	float adjust = NtscPalSpeedPerSecAdjuster;
	register float initial __asm__("$f2") = 7.7f;
	float dist = hero->ground.dist;
	float threshold = 2.25f;
	adjust = adjust * initial;
	register float speed __asm__("$f1") = hero->heroSpeedAdjuster;
	float initVel = adjust * speed;
	float speed2 = speed;
	if (dist > threshold)
		initVel *= 0.5f;
	else if (dist > 1.8f)
		initVel *= 0.7f;
	float acc = NtscPalAccelPerSecAdjuster;
	float initAcc = acc * 150.0f * speed2;
	if (!hero->anim.interping && hero->anim.mayaFrm > 23.5f) {
		register s128 zeroBits __asm__("$0");
		register float zero __asm__("$f0");
		zero = vecLowFloatOrdered(zeroBits);
		s32 falling = 0;
		if (((vec4f *)&hero->move.actual)->z < zero)
			falling = hero->ground.offGood != 0;
		if ((u8)falling) {
			register vec4 *dest __asm__("$6") = &scratch.p0;
			register float rawPos __asm__("$6") = ({
				union {
					vec4 *p;
					float f;
				} u;
				u.p = dest;
				u.f;
			});
			vec4 *pt = (vec4 *)({
				union {
					float f;
					s32 i;
				} u;
				u.f = rawPos;
				u.i;
			});
			scratch.p0 = hero->pos;
			Hero *actor = hero;
			vec4 *src = dest;
			AddGravity(actor, *src, *dest, 0.5f);
			s128 input = hero->mtx.m_v0.v;
			register s128 vec __asm__("vf4");
			s128 sum;
			s128 factor;
			sum = vecOneFree();
			float force = 2.0f;
			s128 bits;
			FLOAT_BITS_ORDERED(bits, force);
			vec = input;
			factor = bits;
			register s128 prod __asm__("vf2");
			VU0_OP("vmul.xyzw %0,%1,%1" : "=j"(prod) : "j"(vec));
			accSum2(prod);
			sum = accAddZ(sum, prod);
			qRsqrt(factor, sum);
			s64 ok;
			ok = vecBits(sum);
			scratch.work[0].v = sum;
			if (ok) {
				vec = qWaitScale3(input);
			} else {
				vec = vecZero3();
			}
			scratch.temp.v = vec;
			collDamIn_t *hit = &scratch.dam;
			float damage = GetGadgetDamage(hero->pGadgetBox, 1, 1, (s32)hero->damageMultipler);
			vec = scratch.temp.v;
			s128 raw = vec;
			vec4 arg;
			arg.v = raw;
			SetCollDamIn(*hit, hero->pMoby, 0x800, damage, arg);
			s32 bitsW = 0x45afdf66;
			register float rawW __asm__("$3") = ({
				union {
					s32 x;
					float f;
				} u;
				u.x = bitsW;
				u.f;
			});
			u64 upper = (u64)({
												   union {
													   s32 x;
													   float f;
												   } u;
												   u.f = rawW;
												   u.x;
											   })
											   << 32;
			s128 m;
			m = vecLoad(scratch.dam.momentum.v);
			register MobyInstance *target __asm__("$6") = hero->pMoby;
			register s128 packet __asm__("$2");
			MMI_OP("pcpyld %0,%1,$0" : "=r"(packet) : "r"(upper));
			s128 w;
			w = packet;
			s32 strength = 1;
			m = vecCopyWFree(m, w);
			register s32 idx __asm__("$3") = 0x47;
			scratch.dam.momentum.v = m;
			scratch.dam.damageStrength = strength;
			scratch.dam.damageIndex = idx;
			scratch.dam.damageClass = 0;
			CollMobysSphere_Fix(pt, 0.4f, 0x1000, target, hit);
		}
	}
	if (MayaFrameTrigger(hero, 25.7f)) {
		actuator_dbgplaywave(25, hero->pPad);
		hero->timers.noShockAbort = 50;
	}
	if (hero->timers.state < 9) {
		scratch.z = RelativeZComponent(hero, hero->move.behavior);
		Delt(scratch.z, initVel, initAcc);
		ScaleRelativeZ(hero, hero->move.behavior, hero->move.behavior, scratch.z);
	} else if (({
				   s32 time = 14;
				   hero->timers.state > time;
			   })) {
		AddGravity(hero, hero->move.behavior, hero->move.behavior,
				   NtscPalAccelPerSecAdjuster * 130.0f * hero->heroSpeedAdjuster);
		if (RelativeZComponent(hero, hero->move.behavior) < 0.0f)
			hero->attack.descend = 1.0f;
		float limit = NtscPalSpeedPerSecAdjuster * -37.0f * hero->heroSpeedAdjuster;
		if (SphericalWorld)
			limit = NtscPalSpeedPerSecAdjuster * -70.0f * hero->heroSpeedAdjuster;
		if (RelativeZComponent(hero, hero->move.behavior) < limit)
			ScaleRelativeZ(hero, hero->move.behavior, hero->move.behavior, limit);
	}
}

void DoBehavior_ComboAttack(Hero *) __asm__("DoBehavior_ComboAttack");
GAME_SECTION(DoBehavior_ComboAttack) void DoBehavior_ComboAttack(Hero *hero)
{
	s128 work[2];
	if (hero->anim.interping || hero->anim.mayaFrm < PlayerAttackDefs[hero->attack.id].stopDamFrm)
		hero->gadgets[0].unEquipTimer = 2;
	HeroAttackDef *def = &PlayerAttackDefs[hero->attack.id];
	hero->thrust.ideal = 0.0f;
	if (hero->attack.pMoby && hero->timers.state < 4) {
		register s128 v __asm__("vf1") = hero->attack.pMoby->pos.v;
		register s128 pos __asm__("vf2") = hero->pos.v;
		v = vecSub3Free(v, pos);
		v = vecSquareFree(v);
		v = vecSum2Free(v);
		qSqrt(v);
		work[0] = v;
		v = qWaitRead();
		s32 spherical = SphericalWorld;
		s128 bits;
		bits = v;
		float dist = vecLowFloatOrdered(bits);
		work[1] = v;
		if (spherical) {
			MobyInstance *m = hero->attack.pMoby;
			pos = vecOneFree();
			register s128 self __asm__("vf3") = hero->pos.v;
			v = vecLoad(m->pos.v);
			VU0_ASM("vsub.xyz %0, %0, %1" : "+j"(v) : "j"(self));
			v = vecSquare(v);
			accSum2(v);
			VU0_ASM("vmaddz.x %0, %0, %1z" : "+j"(pos) : "j"(v));
			qSqrt(pos);
			work[0] = pos;
			VU0_ASM("vwaitq\n\tvaddq.x %0, vf0, Q" : "=j"(v));
			work[1] = v;
			s128 bits2;
			bits2 = v;
			dist = vecLowFloatOrdered(bits2);
		}
		dist = (dist - 0.5f) >? 0.0f;
		float nominal, thresh __asm__("$f3"), maxFactor __asm__("$f4");
		if (def->stage == 0) {
			nominal = 0.75f;
			thresh = 0.8f;
			maxFactor = 4.0f;
		} else if (def->stage == 1) {
			nominal = 0.6f;
			thresh = 1.7f;
			maxFactor = 4.0f;
		} else {
			nominal = 1.3f;
			thresh = 1.7f;
			maxFactor = 1.9f;
		}
		dist -= nominal;
		float threshold = thresh + 3.0f;
		if (fastAbs(dist) < threshold) {
			float factor = (dist / 0.9f) <? maxFactor;
			if (factor > 1.0f)
				hero->attack.speedFactor = factor;
		}
	}
	switch (def->stage) {
	case 0:
		if (hero->anim.mayaFrm < 20.0f)
			hero->thrust.ideal = NtscPalSpeedPerSecAdjuster * 4.75f * hero->heroSpeedAdjuster * hero->attack.speedFactor;
		break;
	case 1:
		if (hero->anim.interping || hero->anim.mayaFrm < 12.0f) {
			if (hero->anim.mayaFrm > 10.0f)
				hero->thrust.ideal = NtscPalSpeedPerSecAdjuster * 3.25f * hero->heroSpeedAdjuster * hero->attack.speedFactor;
			else if (hero->anim.mayaFrm > 7.0f)
				hero->thrust.ideal = NtscPalSpeedPerSecAdjuster * 4.75f * hero->heroSpeedAdjuster * hero->attack.speedFactor;
			else hero->thrust.ideal = NtscPalSpeedPerSecAdjuster * 5.95f * hero->heroSpeedAdjuster * hero->attack.speedFactor;
		}
		break;
	case 2:
		if (hero->anim.interping || hero->anim.mayaFrm < 12.0f)
			hero->thrust.ideal = NtscPalSpeedPerSecAdjuster * 3.95f * hero->heroSpeedAdjuster * hero->attack.speedFactor;
		break;
	}
	Delt(hero->anim.speed, 1.0f, 0.2f);
	if (hero->attack.rotSet || hero->attack.pMoby) {
		float delta;
		if (hero->gravityType)
			delta = ZRotDiffSpherical(hero, hero->attack.idealVec, 0);
		else delta = FastSubRots(hero->attack.rot, hero->rot.z);
		float abs = fastAbs(delta);
		if (def->stage == 1 && delta > 0.0f)
			hero->anim.speed = 1.0f / (abs + 1.0f);
		float rot = hero->attack.rot;
		Hero *me = hero;
		s128 ideal = hero->attack.idealVec.v;
		s32 turnDir = 0;
		hero->turn.ideal = rot;
		hero->turn.idealVec.v = ideal;
		float gain = 0.05f;
		float damp = *(volatile float*)&NtscPalAccelAdjuster;
		float frac = 0.2f;
		float limit = NtscPalSpeedPerSecAdjuster;
		gain = damp * gain;
		float maximum = 16.929693f;
		damp = damp * frac;
		float speed = hero->heroSpeedAdjuster;
		limit = limit * maximum;
		Turn(me, gain * speed, damp * speed, limit * speed, turnDir);
	} else {
		s32 rotOk = 1;
		if (def->stage == 1 && !hero->anim.interping && hero->anim.mayaFrm > 7.0f)
			rotOk = 0;
		if (rotOk)
			SetAttackRot(hero, 5.0f, 0.785398185f, 0.785398185f);
	}
	float acc = NtscPalAccelPerSecAdjuster;
	float speed = hero->heroSpeedAdjuster;
	ThrustModeAccel(hero, acc * 37.0f * speed, acc * 28.0f * speed);
	if (hero->attack.rotSet) {
		if (hero->gravityType)
			ThrustToMotion(hero, hero->attack.idealVec);
		else ThrustToMotion(hero, hero->attack.rot);
	} else ThrustToMotion(hero, 99999.0f);
	if (hero->ground.offGood)
		AddGravity(hero, hero->move.behavior, hero->move.actualFromBehaviorGrav, NtscPalAccelPerSecAdjuster * 25.0f * hero->heroSpeedAdjuster);
	else AddGravity(hero, hero->move.behavior, hero->move.behavior, NtscPalAccelPerSecAdjuster * 54.0f * hero->heroSpeedAdjuster);
	EdgeStop(hero, 3.7f, 0.0f, 0.35f);
}

void DoBehavior_FlailAttack(Hero *) __asm__("DoBehavior_FlailAttack");
s32 NumModActive(GadgetBox *, s32, s32) __asm__("NumModActive");
GAME_SECTION(DoBehavior_FlailAttack) void DoBehavior_FlailAttack(Hero *hero)
{
	s128 work[2];
	HeroAttackDef *def = &PlayerAttackDefs[hero->attack.id];
	hero->thrust.ideal = 0.0f;
	if (hero->attack.pMoby && hero->timers.state < 4) {
		register s128 v __asm__("vf1") = hero->attack.pMoby->pos.v;
		register s128 pos __asm__("vf2") = hero->pos.v;
		v = vecSub3Free(v, pos);
		v = vecSquareFree(v);
		v = vecSum2Free(v);
		qSqrt(v);
		work[0] = v;
		v = qWaitRead();
		s32 spherical = SphericalWorld;
		s128 bits;
		bits = v;
		float dist = vecLowFloatOrdered(bits);
		work[1] = v;
		if (spherical) {
			MobyInstance *m = hero->attack.pMoby;
			pos = vecOneFree();
			register s128 self __asm__("vf3") = hero->pos.v;
			v = vecLoad(m->pos.v);
			VU0_ASM("vsub.xyz %0, %0, %1" : "+j"(v) : "j"(self));
			v = vecSquare(v);
			accSum2(v);
			VU0_ASM("vmaddz.x %0, %0, %1z" : "+j"(pos) : "j"(v));
			qSqrt(pos);
			work[0] = pos;
			VU0_ASM("vwaitq\n\tvaddq.x %0, vf0, Q" : "=j"(v));
			work[1] = v;
			s128 bits2;
			bits2 = v;
			dist = vecLowFloatOrdered(bits2);
		}
		dist = (dist - 0.5f) >? 0.0f;
		float nominal, thresh __asm__("$f3"), maxFactor __asm__("$f4");
		if (def->stage == 0) {
			nominal = 0.75f;
			thresh = 0.8f;
			maxFactor = 4.0f;
		} else if (def->stage == 1) {
			nominal = 0.6f;
			thresh = 1.7f;
			maxFactor = 4.0f;
		} else {
			nominal = 1.3f;
			thresh = 1.7f;
			maxFactor = 1.9f;
		}
		dist -= nominal;
		float threshold = thresh + 4.5f;
		if (fastAbs(dist) < threshold) {
			float factor = (dist / 0.9f) <? maxFactor;
			if (factor > 1.0f)
				hero->attack.speedFactor = factor;
		}
	}
	switch (def->stage) {
	case 0:
		if (hero->anim.mayaFrm < 18.0f)
			hero->thrust.ideal = NtscPalSpeedPerSecAdjuster * 4.4f * hero->heroSpeedAdjuster * hero->attack.speedFactor;
		break;
	case 1:
		if (hero->anim.interping || hero->anim.mayaFrm < 9.0f) {
			if (hero->anim.mayaFrm > 8.0f)
				hero->thrust.ideal = NtscPalSpeedPerSecAdjuster * 3.0f * hero->heroSpeedAdjuster * hero->attack.speedFactor;
			else if (hero->anim.mayaFrm > 7.0f)
				hero->thrust.ideal = NtscPalSpeedPerSecAdjuster * 4.5f * hero->heroSpeedAdjuster * hero->attack.speedFactor;
			else hero->thrust.ideal = NtscPalSpeedPerSecAdjuster * 5.7f * hero->heroSpeedAdjuster * hero->attack.speedFactor;
		}
		break;
	case 3:
		if (hero->anim.interping || hero->anim.mayaFrm < 12.0f)
			hero->thrust.ideal = NtscPalSpeedPerSecAdjuster * 3.7f * hero->heroSpeedAdjuster * hero->attack.speedFactor;
		break;
	}
	float targetSpeed = 1.0f;
	if (hero->pMoby->animSeqId == 0x30 && hero->anim.mayaFrm >= 9.0f && hero->anim.mayaFrm <= 15.0f)
		targetSpeed = 0.7f;
	s32 iNumFlailSpeedMods = NumModActive(hero->pGadgetBox, 15, 1);
	if (iNumFlailSpeedMods) {
		float factor = iNumFlailSpeedMods;
		float scale = 0.05f;
		float one = 1.0f;
		factor = factor * scale;
		factor = factor + one;
		targetSpeed = targetSpeed * factor;
	}
	Delt(hero->anim.speed, targetSpeed, 0.25f);
	if (hero->attack.rotSet || hero->attack.pMoby) {
		float delta;
		if (hero->gravityType)
			delta = ZRotDiffSpherical(hero, hero->attack.idealVec, 0);
		else delta = FastSubRots(hero->attack.rot, hero->rot.z);
		float abs = fastAbs(delta);
		if (def->stage == 1 && delta > 0.0f)
			hero->anim.speed = 1.0f / (abs + 1.0f);
		float rot = hero->attack.rot;
		Hero *me = hero;
		s128 ideal = hero->attack.idealVec.v;
		s32 turnDir = 0;
		hero->turn.ideal = rot;
		hero->turn.idealVec.v = ideal;
		float gain = 0.05f;
		float damp = *(volatile float*)&NtscPalAccelAdjuster;
		float frac = 0.2f;
		float limit = NtscPalSpeedPerSecAdjuster;
		gain = damp * gain;
		float maximum = 16.929693f;
		damp = damp * frac;
		float speed = hero->heroSpeedAdjuster;
		limit = limit * maximum;
		Turn(me, gain * speed, damp * speed, limit * speed, turnDir);
	} else {
		s32 rotOk = 1;
		if ((def->stage == 1 && !hero->anim.interping && hero->anim.mayaFrm > 7.0f)
			|| (def->stage == 2 && g_gameType == 1))
			rotOk = 0;
		if (rotOk)
			SetAttackRot(hero, 7.5f, 1.134464f, 0.9599311f);
	}
	float acc = NtscPalAccelPerSecAdjuster;
	float speed = hero->heroSpeedAdjuster;
	ThrustModeAccel(hero, acc * 37.0f * speed, acc * 28.0f * speed);
	if (hero->attack.rotSet) {
		if (hero->gravityType)
			ThrustToMotion(hero, hero->attack.idealVec);
		else ThrustToMotion(hero, hero->attack.rot);
	} else ThrustToMotion(hero, 99999.0f);
	if (hero->ground.offGood)
		AddGravity(hero, hero->move.behavior, hero->move.actualFromBehaviorGrav, NtscPalAccelPerSecAdjuster * 25.0f * hero->heroSpeedAdjuster);
	else AddGravity(hero, hero->move.behavior, hero->move.behavior, NtscPalAccelPerSecAdjuster * 54.0f * hero->heroSpeedAdjuster);
	EdgeStop(hero, 3.7f, 0.0f, 0.35f);
}

GAME_SECTION(DoBehavior_IceCube) void DoBehavior_IceCube(Hero *hero)
{
	if (!hero->surf.pIceCube) {
		hero->surf.pIceCube = CreateMoby(0x52a, 1);
		if (hero->surf.pIceCube) {
			hero->surf.pIceCube->pos = hero->pos;
			*(s128 *)&hero->surf.pIceCube->rot = *(s128 *)&hero->rot;
			hero->surf.pIceCube->drawDist = 0x40;
			hero->surf.pIceCube->drawn = 1;
			hero->surf.pIceCube->updateDist = 0;
			hero->surf.pIceCube->alpha = 0;
			hero->surf.pIceCube->modeBits |= 0x800;
			hero->surf.pIceCube->modeBits2 &= 0xfff7;
			PostUpdateMoby(hero->surf.pIceCube);
			sound_MobyPlay(0, 0, hero->surf.pIceCube);
		}
	}
	if (hero->surf.pIceCube) {
		hero->surf.pIceCube->alpha += (s32)(NtscPalSpeedAdjuster * 5.0f * hero->heroSpeedAdjuster);
		hero->surf.pIceCube->alpha = hero->surf.pIceCube->alpha <? 0x80;
		hero->surf.pIceCube->pos = hero->pMoby->pos;
		*(s128 *)&hero->surf.pIceCube->rot = *(s128 *)&hero->pMoby->rot;
		PostUpdateMoby(hero->surf.pIceCube);
	}
	s128 v = hero->move.behavior.v;
	register s128 tmp __asm__("vf2");
	tmp = vecFromBitsFree(fastZero());
	VU0_OP("vaddx.z %0, vf0, %1x" : "+j"(v) : "j"(tmp));
	tmp = vecSquareNew(v);
	hero->move.behavior.v = v;
	VU0_ASM("vaddy.x %0, %0, %0y\n\tnop\n\tnop\n\tvsqrt Q, %0x" : "+j"(tmp));
	volatile vec4 square; vec4f length;
	square.v = tmp;
	v = qWaitRead();
	float damp = 0.92f;
	float len;
	VU0_ASM("qmfc2.ni %0, %1" : "=r"(len) : "j"(v));
	((vec4 *)&length)->v = v;
	s128 behavior = hero->move.behavior.v;
	hero->move.behavior.v = VecLimitLen2(behavior, len * damp);
	SurfBob(hero);
}

extern MathUtilities MU __asm__("D_222010");
extern float swimAnim[30] __asm__("D_3D41F8");
extern s32 worldUpdateTime;
s32 MB_randRangeInt(s32, s32) __asm__("MB_randRangeInt");
float FastAddRots(float, float) __asm__("FastAddRots");
float AccelDeltAng(float &, float, float &, float, float, float, s32) __asm__("AccelDeltAng");
s32 MB_rand(s32) __asm__("MB_rand");
void PlayLoopSound(Hero *, s32, MobyInstance *, s32) __asm__("PlayLoopSound");
void sound_Kill(s32) __asm__("sound_Kill");
float GetAnimScaledVal(Hero *, float *, s32) __asm__("GetAnimScaledVal");
float FastCos(float) __asm__("FastCos");
SoundData *sound_GetChannelFromHandle(s16) __asm__("sound_GetChannelFromHandle");
s32 FastDecTimer(s16 &) __asm__("FastDecTimer___dupe2");
s32 FastDecTimer(s32 &) __asm__("FastDecTimer");
void GetMobyJointWorld(MobyInstance *, s32, vec4 &) __asm__("GetMobyJointWorld");
struct part;
part *SpawnPart_034(vec4 &, vec4 &, float, float, s32) __asm__("SpawnPart_034");
void DoBehavior_Swim(Hero *) __asm__("DoBehavior_Swim");

#define SPD(k) (NtscPalSpeedPerSecAdjuster * (k) * hero->heroSpeedAdjuster)
#define ACC(k) (NtscPalAccelPerSecAdjuster * (k) * hero->heroSpeedAdjuster)
#define ADJ(k) (NtscPalAccelAdjuster * (k) * hero->heroSpeedAdjuster)
GAME_SECTION(DoBehavior_Swim) void DoBehavior_Swim(Hero *hero)
{
	volatile vec4 work[2];
	volatile vec4 pos, vel;
	volatile vec4 secondPos, secondVel;
	if (hero->state == HERO_STATE_CHARGEUNDER) {
		PlayLoopSound(hero, 5, hero->pMoby, 15);
		actuator_dbgplaywave(22, hero->pPad);
	} else {
		MobyInstance *moby = hero->pMoby;
		SoundData *ch = sound_GetChannelFromHandle(hero->loopingSounds[5]);
		if (ch && moby == ch->pMoby && ch->status) {
			sound_Kill(hero->loopingSounds[5]);
			hero->loopingSounds[5] = -1;
		}
	}
	if (hero->swim.plunge_bubbles) {
		FastDecTimer(hero->swim.plunge_bubbles);
		s32 bubble_cnt = hero->swim.plunge_bubbles >> 2;
		SpawnWaterBubbles(hero, bubble_cnt <? 8, 0, 0);
	}
	if (hero->state == 50 && !hero->anim.interping && hero->anim.mayaFrm > 0.f && hero->anim.mayaFrm < 10.f)
		SpawnWaterBubbles(hero, 4, 1, 0);
	if (hero->state == 51 && hero->previousState == HERO_STATE_CHARGEUNDER && hero->timers.state < 15)
		SpawnWaterBubbles(hero, (20 - hero->timers.state) / 3 + 1, 1, 0);
	if (hero->subState == 1) {
		if (hero->timers.state == 1) {
			SpawnWaterSplash(hero, 3, 16, 0);
			WaterTile *water = WaterTiles;
			if (water) {
				register s32 flags __asm__("$6") = 0;
				s128 packed = hero->pos.v;
				s32 tiles = WaterTileCnt;
				register s128 ybits __asm__("$3");
				ybits = wordsYzxFree(packed);
				float y;
				VEC_LOW_ORDERED(y, ybits);
				float amount = .4f;
				float x = vecLowFloat(packed);
				float rate = -.3f;
				WaterTile_PutDrop(water, tiles, x, y, amount, rate, flags);
			}
			hero->swim.plunge_bubbles = 70;
		}
		if (++hero->swim.diveTime > 40)
			hero->subState = 0;
	}
	register float low __asm__("$f1") = 0.69813168f;
	float high = 1.22173047f;
	register float lo __asm__("$f15") = SPD(low);
	float hi = SPD(high);
	float acc = ADJ(.015f);
	float friction = ADJ(.2f);
	float rate = lo + (hi - lo) * (hero->pPad->analog[11] >? hero->pPad->analog[10]);
	float pitch = 0.f;
	if ((*(u64 *)&hero->pPad->bits & 0xc0) == 0x80 || hero->subState == 1) {
		pitch = (hero->pPad->analog[11] * 1.5f <? 1.f) >? .2f;
		if (hero->pPad->term_id != 121) {
			hero->swim.padUpTime = 0;
			hero->swim.padDownTime = (s16)(hero->swim.padDownTime + hero->heroSpeedAdjuster);
			pitch = (hero->swim.padDownTime * .5f / 20.f + .5f) <? 1.f;
		}
		if (hero->subState == 1)
			pitch = pitch >? .35f;
		pitch *= 1.36135685f;
	} else if (hero->pPad->bits & 0x40) {
		pitch = (hero->pPad->analog[10] * 1.5f <? 1.f) >? .2f;
		if (hero->pPad->term_id != 121) {
			hero->swim.padDownTime = 0;
			hero->swim.padUpTime = (s16)(hero->swim.padUpTime + hero->heroSpeedAdjuster);
			pitch = (hero->swim.padUpTime * .5f / 20.f + .5f) <? 1.f;
		}
		pitch *= -1.36135685f;
	} else
		hero->swim.padDownTime = hero->swim.padUpTime = 0;
	if (hero->pPad->bits & 0x40) {
		++hero->swim.riseTimer;
		if (hero->pPad->analog[10] > .75f)
			++hero->swim.solidRiseTimer;
		else
			hero->swim.solidRiseTimer = 0;
	} else
		hero->swim.solidRiseTimer = hero->swim.riseTimer = 0;
	if (hero->pPad->bitsOn & 0x40) {
		if (worldUpdateTime - hero->swim.timeRiseLastPressed < 70)
			++hero->swim.riseTapCnt;
		hero->swim.timeRiseLastPressed = worldUpdateTime;
	}
	if (hero->swim.riseTimer > 70)
		hero->swim.riseTapCnt = 0;
	if (hero->pPad->bits & 0x80)
		hero->swim.riseTapCnt = 0;
	if (hero->state == 51)
		pitch = 0.f;
	float oldPitch = hero->rot.y;
	AccelDeltAng(hero->rot.y, pitch, hero->swim.pitchSpeed, acc, friction, rate, 0);
	float delta = FastSubRots(hero->rot.y, oldPitch);
	GetIdealThrustFromPad(hero, 1.f, 0);
	Turn(hero, ADJ(.007f), ADJ(.08f), SPD(5.23598766f), 0);
	hero->swim.yawSpeed = hero->turn.speed;
	FastDecTimer(hero->swim.minSwimTimer);
	if (hero->subState == 1)
		hero->thrust.ideal = SPD(6.f);
	else if (hero->state == HERO_STATE_CHARGEUNDER) {
		if (hero->pPad->bits & 10)
			hero->thrust.ideal = SPD(7.f);
		else
			hero->thrust.ideal = SPD(7.f) * .4f;
	} else
		hero->thrust.ideal = SPD(3.f);
	float str = hero->stickStrength;
	if (hero->pPad->bits & 0xc0 || hero->subState == 1)
		str = str >? 1.f;
	if (hero->stickStrength > .15f) {
		if (hero->state == HERO_STATE_CHARGEUNDER)
			str = str >? .4f;
		else
			str = str >? .35f;
	}
	if (hero->state != HERO_STATE_CHARGEUNDER || !(hero->pPad->bits & 10))
		hero->thrust.ideal *= str;
	if (FastDecTimer(hero->swim.bubbleTimer)) {
		vec4 *joint = (vec4 *)&pos;
		GetMobyJointWorld(hero->pMoby, 4, *joint);
		MobyInstance *object = hero->pMoby;
		register s32 yBits __asm__("$6") = fastZeroOrdered();
		register s32 xBits __asm__("$5") = 0x3ecccccd;
		register s128 lo __asm__("$3");
		MMI_ASM("pextlw %0,%1,%2" : "=r"(lo) : "r"(yBits), "r"(xBits));
		register s32 wBits __asm__("$8") = fastZeroOrdered();
		register s32 zBits __asm__("$7") = fastZeroOrdered();
		register s128 hi __asm__("$2");
		MMI_ASM("pextlw %0,%1,%2" : "=r"(hi) : "r"(wBits), "r"(zBits));
		float speed = 1.5f;
		register s128 packed __asm__("$5");
		packed = wordsJoinLow(hi, lo);

		s128 v;
		s128 x = ((vec4 *)&object->rMtx)[0].v;
		VU0_ASM("qmtc2.ni %1,%0" : "=j"(v) : "r"(packed));
		mtx3 *matrix = &object->rMtx;
		vec4 *m = (vec4 *)matrix;
		float scale = ((volatile float &)NtscPalSpeedPerSecAdjuster);
		register s128 y __asm__("vf4");
		register s128 one __asm__("vf3");
		accMulX(x, v);
		y = m[1].v;
		one = vecOne();
		s128 z = m[2].v;
		accMaddY(y, v);
		scale *= speed;
		accMaddZ(z, v);
		speed = hero->heroSpeedAdjuster;
		VU0_ASM("vmaddw.xyzw %0,vf0,%0w" : "+j"(v));
		z = vecSquare(v);
		s128 actual = hero->move.actual.v;
		scale *= speed;
		x = pos.v;
		s128 amount;
		FLOAT_BITS_ORDERED(amount, scale);
		one = vecSum3Free(one, z);
		y = amount;
		x = vecAdd3(x, v);
		register s128 cpy __asm__("vf6");
		pos.v = x;
		cpy = v;
		VU0_ASM("nop\n\tnop\n\tvrsqrt Q,%0x,%1x" : : "j"(y), "j"(one));
		vel.v = actual;
		s32 mag;
		mag = vecBits(one);
		((vec4 &)work[0]).v = one;
		if (mag) {
			qWait();
			VU0_ASM("vmove.xyzw %0,%1\n\tvmulq.xyz %0,%0,Q" : "=j"(z) : "j"(cpy));
		} else
			VU0_ASM("vmove.xyzw %0,%1\n\tvsub.xyz %0,vf0,vf0" : "=j"(z) : "j"(v));
		float up = NtscPalSpeedPerSecAdjuster;
		register u32 color __asm__("$6") = 0x88a0a0a0;
		float adjust = ((volatile Hero *)hero)->heroSpeedAdjuster;
		register vec4 *center __asm__("$4") = joint;
		up += up;
		up *= adjust;
		x = vel.v;
		x = vecAdd3Free(x, z);
		float size = 25200.f;
		((vec4 &)vel).v = x;
		x = ((vec4 &)vel).v;
		register vec4 *speedVec __asm__("$5") = (vec4 *)&vel;
		float water = -1.f;
		register s32 rise __asm__("$3");
		FLOAT_BITS_ORDERED(rise, up);
		register long risebits __asm__("$2") = rise;
		VU0_ASM("qmtc2.ni %1,%0" : "=j"(z) : "r"(risebits));
		x = vecAddZ(x, z);
		((vec4 &)vel).v = x;
		SpawnPart_034(*center, *speedVec, size, water, color);
		s32 min, max;
		if (MB_rand(100) < 40.f) {
			min = 4;
			max = 11;
		} else {
			min = 40;
			max = 90;
		}
		hero->swim.bubbleTimer = MB_randRangeInt(min, max);
	}
	if (hero->state == HERO_STATE_CHARGEUNDER)
		FastDecTimer(hero->swim.chargeBubbleTimer);
	if (hero->state == HERO_STATE_CHARGEUNDER)
		ThrustModeAccel(hero, ACC(13.f), ACC(8.f));
	else
		ThrustModeAccel(hero, ACC(7.f), ACC(4.f));
	float basePitch = hero->rot.y;
	register s32 chargeState __asm__("$16") = 52;
	register s128 zero __asm__("$0");
	float zeroArg;
	zeroArg = vecLowFloatOrdered(zero);
	float pitchArg = -basePitch;
	float elev = FastAddRots(pitchArg, zeroArg);
	if (hero->state == chargeState)
		hero->move.behavior.v = MU.GetVectorSphere(hero->thrust.actual, hero->rot.z, elev);
	else if (hero->state == 50) {
		float speed = hero->thrust.actual * GetAnimScaledVal(hero, swimAnim, 30) * 5.f;
		if (hero->previousState == chargeState && hero->timers.state < 15)
			speed = speed >? SPD(4.5f);
		hero->move.behavior.v = MU.GetVectorSphere(speed, hero->rot.z, elev);
	} else if (hero->state == 51) {
		s128 sq = hero->move.taper.v;
		s128 sum;
		sum = vecOne();
		sq = vecSquareFree(sq);
		VU0_ASM("vadday.x ACC,%1,%1y\n\tvmaddz.x %0,%0,%1z\n\tnop\n\tnop\n\tvsqrt Q,%0x" : "+j"(sum) : "j"(sq));
		((vec4 &)work[0]).v = sum;
		qWait();
		s128 one;
		one = vecOne();
		struct swimMeasurement {
			/* 0x00 */ float len;
			/* 0x10 */ vec4 units;
		} measurement;
		s32 lenBits;
		sq = qRead();
		measurement.units.v = one;
		register s32 prev __asm__("$3");
		HERO_SWIM_LENGTH_STATE(lenBits, prev, sq, hero->previousState);
		measurement.len = ({
			union {
				float f;
				s32 i;
			} u;
			u.i = lenBits;
			u.f;
		});
		((vec4 &)work[1]).v = sq;
		register s32 charge __asm__("$2") = HERO_STATE_CHARGEUNDER;
		if (prev == charge)
			Delt((float &)measurement.len, 0.f, ACC(8.f));
		else
			Delt((float &)measurement.len, 0.f, ACC(4.f));
		register s128 orig __asm__("vf4") = hero->move.taper.v;
		s32 length;
		FLOAT_BITS_ORDERED(length, measurement.len);
		one = measurement.units.v;
		register s128 out __asm__("vf3");
		out = orig;

		sum = vecFromBits(length);
		VU0_ASM("vmul.xyzw %0,%1,%1" : "=j"(sq) : "j"(out));
		VU0_ASM("vadday.x ACC,%0,%0y\n\tvmaddz.x %0,%1,%0z\n\tnop\n\tnop\n\tvrsqrt Q,%2x,%0x" : "+j"(sq) : "j"(one),
				"j"(sum));
		s32 mag;
		mag = vecBits(sq);
		((vec4 &)work[0]).v = sq;
		if (mag) {
			qWait();
			VU0_ASM("vmove.xyzw %0,%1\n\tvmulq.xyz %0,%0,Q" : "=j"(out) : "j"(orig));
		} else
			out = vecZero3Free();
		hero->move.taper.v = out;
		hero->move.behavior.v = out;
	}
	KneeBumpMotion(hero, 0);
	float cosine = FastCos(elev);
	float roll = hero->swim.yawSpeed * cosine * -7.f;
	AccelDeltAng(hero->rot.x, roll, hero->swim.bankSpeed, .007f, .17f, SPD(1.22173047f), 0);

	float pitchMod = delta * 47.f;
	float maxPitch = .87266463f;
	float z = roll * 1.5f;
	register float x __asm__("$f5") = roll * 1.4f;
	register float factor __asm__("$f3") = 1.1f;
	float minPitch = -.87266463f;
	pitchMod = pitchMod <? maxPitch;
	roll *= factor;
	pitchMod = pitchMod >? minPitch;
	float y = delta * 40.f;
	float damp = .22f;
	float damp2 = .2f;
	float g = .03f;
	float g1 = .009f;
	float g2 = .04f;
	float g3 = .02f;
	hero->tweaker[4].target.z = roll;
	hero->tweaker[5].target.z = roll;
	hero->tweaker[2].gain = g2;
	hero->tweaker[3].gain = g3;
	hero->tweaker[1].damp = damp;
	hero->tweaker[2].damp = damp2;
	hero->tweaker[3].damp = damp2;
	hero->tweaker[1].target.z = z;
	hero->tweaker[1].target.x = x;
	hero->tweaker[1].target.y = pitchMod;
	hero->tweaker[4].gain = g;
	hero->tweaker[4].damp = damp;
	hero->tweaker[4].target.y = y;
	hero->tweaker[5].gain = g;
	hero->tweaker[5].damp = damp;
	hero->tweaker[5].target.y = y;
	hero->tweaker[1].gain = g1;
}
#undef SPD
#undef ACC
#undef ADJ
