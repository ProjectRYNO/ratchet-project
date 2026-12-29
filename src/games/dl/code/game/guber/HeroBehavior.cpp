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

float FastAddRots(float, float) __asm__("FastAddRots");
float AccelDeltAng(float &, float, float &, float, float, float, s32) __asm__("AccelDeltAng");
float FastArcTan(float, float) __asm__("FastArcTan");
float AccelDelt(float &, float, float &, float, float, float) __asm__("AccelDelt");
void DoBehavior_Swing(Hero *) __asm__("DoBehavior_Swing");

static inline float swingScalar(s128 v)
{
	return vecLowFloatOrdered(vecToGpr(v));
}

// Bind the result directly when the inline helper would choose a different register.
#define BEHAVIOR_SIN_COS(pair, angle) \
	VU0_ASM("vcallms %2\n\tqmfc2.i %0, %1" : "=r"(pair), "+j"(angle) : "i"(VU0_SIN_COS))
#define SWING_MERGE_LOW(result, hi, lo) \
	MMI_ASM("pextlw %0, %1, %2" : "=r"(result) : "r"(hi), "r"(lo))

register s128 swingZero __asm__("$0");
/* Not byte-exact yet: 7 instruction words differ from retail. */
GAME_SECTION(DoBehavior_Swing) void DoBehavior_Swing(Hero *h)
{
	typedef struct swingWork {
		/* 0x00 */ vec4f ang;
		/* 0x10 */ vec4f rot;
		/* 0x20 */ union {
			/* 0x00 */ volatile float trig[4];
			/* 0x00 */ volatile s128 transformed;
		};
		/* 0x30 */ s128 rows[4];
		/* 0x70 */ s128 inverse[4];
		/* 0xb0 */ s128 temp[2];
		/* 0xd0 */ s128 normal;
		/* 0xe0 */ float maxSpeed;
		/* 0xe4 */ float speed;
		/* 0xf0 */ vec4 thrust;
		/* 0x100 */ vec4 offset;
		/* 0x110 */ vec4 boost;
		/* 0x120 */ volatile s128 one;
		/* 0x130 */ s128 savedCable;
	} swingWork_t;
	swingWork_t w;
	if ((h->anim.flags & 2) && h->pMoby->animSeqId == 31) {
		TransAnim(h, 32, 10, 12.0f, 0);
		h->anim.speed = 0.3f;
	}

	MobyInstance *m = h->swing.pTarget;

	float oldZ = ((volatile float *)&h->move.behavior)[2];
	if (!m || !m->pVar)
		return;
	if (*(s32 *)((u8 *)m->pVar + 0x34)) {
		float z = m->rot.z;
		if (FastDiffRots(z, h->rot.z) > 90.0f)
			z = FastAddRots(z, 3.1415927f);
		AccelDeltAng(h->swing.forwardAng, z, h->swing.alignRotSpeed, NtscPalAccelAdjuster * 0.02f * h->heroSpeedAdjuster,
					 NtscPalAccelAdjuster * 0.3f * h->heroSpeedAdjuster, 0, 0);
	}
	*(volatile float *)&h->turn.ideal = h->swing.forwardAng;
	Turn(h, NtscPalAccelAdjuster * 0.02f * h->heroSpeedAdjuster, NtscPalAccelAdjuster * 0.3f * h->heroSpeedAdjuster,
		 NtscPalSpeedPerSecAdjuster * 4.712389f * h->heroSpeedAdjuster, 0);
	{
		// Normalize the direction to the swing target.
		MobyInstance *target = h->swing.pTarget;
		s128 one = vecOneFree();
		register s128 pos0 __asm__("vf3");
		VU0_OP("lqc2 %0,%1" : "=j"(pos0) : "m"(h->pos.v));
		register s128 *normal __asm__("$3") = &w.normal;
		register s128 dir __asm__("vf4") = vecSub3(target->pos.v, pos0);
		w.one = one;
		s128 squared = vecSquare(dir);
		*normal = dir;
		one = vecSum3(one, squared);
		s32 valid = vecBits(one);
		*(volatile s128 *)&w.rot = one;
		qInvSqrt(one);
		if (valid) {
			qWait();
			*normal = qScale3(*normal);
		} else {
			s128 zero = vecZero3();
			vecStore(w.normal, zero);
			w.transformed = zero;
		}
	}

	// Build the yaw rotation and transpose it to transform the direction into local space.
	*(volatile s128 *)&w.rot = swingZero;
	register s64 value __asm__("$3") = 0x3e6b851f; // 0.23f
	s128 minZ;
	VU0_ASM("qmtc2.ni %1,%0" : "=j"(minZ) : "r"(value));
	register s32 zero __asm__("$10") = 0;
	register float rx __asm__("$f0") = ((volatile float *)&w.rot)[0];
	register s128 vfzero __asm__("vf0");
	s128 unit = vecToGpr(vfzero);
	register s32 xb __asm__("$4");
	FLOAT_BITS_ORDERED(xb, rx);
	register float ry __asm__("$f1") = ((volatile float *)&w.rot)[1];
	register s128 sc __asm__("vf15") = vecFromBits(xb);
	register s32 yb __asm__("$5");
	FLOAT_BITS_ORDERED(yb, ry);
	register s128 px __asm__("$4");
	BEHAVIOR_SIN_COS(px, sc);
	float rz = h->rot.z;
	sc = vecFromBits(yb);
	register s32 zb __asm__("$6");
	FLOAT_BITS_ORDERED(zb, rz);
	register s128 py __asm__("$5");
	BEHAVIOR_SIN_COS(py, sc);
	s128 xc = wordsYzx(px);
	sc = vecFromBits(zb);
	float sx = vecLowFloatOrdered(px);
	register s128 pz __asm__("$6");
	BEHAVIOR_SIN_COS(pz, sc);
	register float cx __asm__("$f7") = vecLowFloatOrdered(xc);
	float sy = vecLowFloatOrdered(py);
	s128 zc = wordsYzx(pz);
	register float sxsy __asm__("$f1") = sx * sy;
	float cz = vecLowFloatOrdered(zc);
	register float cxsy __asm__("$f4") = cx * sy;
	register float sz __asm__("$f2") = vecLowFloatOrdered(pz);
	float neg = -cz;
	s128 yc = wordsYzx(py);
	float my = sxsy * sz;
	w.trig[1] = cx;
	float mx = cx * sz;
	float nz = cxsy * sz;
	float cy = vecLowFloatOrdered(yc);
	w.trig[0] = sx;
	neg = neg * sx;
	register float yy __asm__("$f0") = cx * cz;
	sxsy = cz * sxsy;
	yy += my;
	sxsy -= mx;
	w.trig[0] = sy;
	w.trig[1] = cy;
	register float nx __asm__("$f9") = sx * sz;
	w.trig[0] = sz;
	cxsy = cxsy * cz;
	w.trig[1] = cz;
	s128 normalZ = static_cast<volatile s128 &>(w.normal);
	s128 n = vecMaxZ(normalZ, minZ);
	neg += nz;
	cxsy += nx;
	static_cast<volatile s128 &>(w.inverse[3]) = unit;
	*(volatile float *)&w.rot.z = rz;
	vecStore(w.rows[3], vfzero);
	float product = cx * cy;
	s32 below = 1;
	float factor = 0.04f;
	sy = -sy;

	// Pack the three rotation rows, each with a zero W component.
	register s32 bx __asm__("$6");
	FLOAT_BITS_ORDERED(bx, sxsy);
	register s32 by __asm__("$4");
	FLOAT_BITS_ORDERED(by, yy);
	register s32 cyBits __asm__("$7");
	FLOAT_BITS_ORDERED(cyBits, neg);
	s128 blo = wordsMergeLow(by, bx);
	register s32 cxBits __asm__("$9");
	FLOAT_BITS_ORDERED(cxBits, cxsy);
	float axVal = cy * cz;
	s128 clo = wordsMergeLow(cyBits, cxBits);
	sz = cy * sz;
	register s32 czBits __asm__("$6");
	FLOAT_BITS_ORDERED(czBits, product);
	register s32 azBits __asm__("$9");
	FLOAT_BITS_ORDERED(azBits, sy);
	s128 chi;
	SWING_MERGE_LOW(chi, zero, czBits);
	cy = cy * sx;
	s128 ahi;
	SWING_MERGE_LOW(ahi, zero, azBits);
	register s128 c __asm__("$7") = wordsJoinLow(chi, clo);
	register s32 ay __asm__("$10");
	FLOAT_BITS_ORDERED(ay, sz);
	register s32 ax __asm__("$3");
	FLOAT_BITS_ORDERED(ax, axVal);
	s128 alo = wordsMergeLowNew(ay, ax);
	vecStoreGpr(w.inverse[2], c);
	register s32 bz __asm__("$9");
	FLOAT_BITS_ORDERED(bz, cy);
	register s32 zeroB __asm__("$6") = 0;
	s128 bhi;
	SWING_MERGE_LOW(bhi, zeroB, bz);
	register s128 a __asm__("$4") = wordsJoinLow(ahi, alo);
	s128 b = wordsJoinLow(bhi, blo);

	// Interleave the rows to form the columns of the inverse rotation.
	s128 cd = wordsMergeLow(unit, c);
	s128 ab = wordsMergeLow(b, a);
	s128 hi = wordsMergeHigh(b, a);
	register s128 x __asm__("$9") = wordsJoinLow(cd, ab);
	s128 end = wordsMergeHigh(unit, c);
	register s128 y __asm__("$6") = wordsJoinHigh(cd, ab);
	s128 col0 = vecFromBits(x);
	register s128 z __asm__("$2") = wordsJoinLow(end, hi);
	s128 col1 = vecFromBits(y);
	accMulX(col0, n);
	s128 d = wordsJoinHigh(end, hi);
	accMaddY(col1, n);
	register s128 col2 __asm__("vf3") = vecFromBits(z);
	accMaddZ(col2, n);
	register s128 col3 __asm__("vf5");
	VU0_ASM("qmtc2.ni %1,%0" : "=j"(col3) : "r"(d));
	register s128 local __asm__("vf1") = accMaddW(col3, n);
	static_cast<volatile s128 &>(w.inverse[0]) = a;
	register s128 result __asm__("vf4") = vecCopy(local);
	vecStoreGpr(w.inverse[1], b);
	vecStoreGpr(w.rows[0], a);
	register s128 rawX __asm__("$5");
	VU0_ASM("qmfc2.ni %0,%1" : "=r"(rawX) : "j"(result));
	vecStoreGpr(w.rows[1], b);
	register s128 raw __asm__("$10") = vecToGpr(result);
	register float lx __asm__("$f21") = vecLowFloatOrdered(rawX);
	register s128 zz __asm__("$5");
	MMI_ASM("pextuw %0,$0,%1" : "=r"(zz) : "r"(raw));
	register float lz __asm__("$f20") = vecLowFloatOrdered(zz);
	float planar = lx * lx;
	float z2 = lz * lz;
	register s128 yyVec __asm__("$5");
	MMI_ASM("prot3w %0,%1" : "=r"(yyVec) : "r"(raw));
	float ly = vecLowFloatOrdered(yyVec);
	vecStoreGpr(w.inverse[1], y);
	vecStoreGpr(w.inverse[2], z);
	planar += z2;
	vecStoreGpr(w.rows[2], c);
	vecStoreGpr(w.inverse[0], x);
	float xy = fastSqrt(planar);
	vecStoreGpr(w.inverse[3], d);
	*(s128 *)&w.transformed = local;
	w.ang.x = -FastArcTan(xy, ly);
	float pitch = FastArcTan(lz, lx);
	((volatile float *)&w.ang)[1] = pitch;

	register float damping __asm__("$f20") = 0.2f;
	register float limit __asm__("$f21") = 9.599311f;
	AccelDeltAng(h->rot.y, pitch, h->rotSpeed.y, NtscPalAccelAdjuster * factor * h->heroSpeedAdjuster,
				 NtscPalAccelAdjuster * damping * h->heroSpeedAdjuster, NtscPalSpeedPerSecAdjuster * limit * h->heroSpeedAdjuster,
				 0);
	register float accel __asm__("$f13") = NtscPalAccelAdjuster;
	AccelDeltAng(h->rot.x, ((volatile float *)&w.ang)[0], h->rotSpeed.x, accel * factor * h->heroSpeedAdjuster,
				 (damping = accel * damping) * h->heroSpeedAdjuster, NtscPalSpeedPerSecAdjuster * limit * h->heroSpeedAdjuster,
				 0);

	if (!(((vec4f *)&h->pos)->z < ((vec4f *)&h->swing.pTarget->pos)->z))
		below = 0;
	if (h->swing.connected && below && h->timers.state >= 41 && h->stickStrength > 0.25f) {
		GetIdealThrustFromPad(h, 1, 0);
		float adj = NtscPalSpeedPerSecAdjuster;
		register s32 pad1 __asm__("$4") = fastZeroOrdered();
		s32 pad2 = fastZeroOrdered();
		s128 hi;
		SWING_MERGE_LOW(hi, pad1, pad2);
		float rate = h->heroSpeedAdjuster;
		register float speed __asm__("$f2") = adj * 0.21f;
		float angle = *(volatile float *)&h->turn.ideal;
		adj *= 5.0f;
		float strength = *(volatile float *)&h->stickStrength;
		speed *= rate;
		register s32 angleBits __asm__("$4");
		FLOAT_BITS_ORDERED(angleBits, angle);
		register s128 trig __asm__("vf15") = vecFromBits(angleBits);
		register s128 move __asm__("vf1") = h->move.behavior.v;
		register s128 pair __asm__("$4");
		BEHAVIOR_SIN_COS(pair, trig);
		adj *= rate;
		speed *= strength;
		register float x __asm__("$f1") = vecLowFloatOrdered(wordsYzx(pair));
		float y = vecLowFloatOrdered(pair);
		w.trig[0] = y;
		float magnitude = speed <? adj;
		w.trig[1] = x;
		y *= magnitude;
		register s128 push __asm__("vf2") = w.thrust.v;
		x *= magnitude;
		register s32 yBits __asm__("$6");
		FLOAT_BITS_ORDERED(yBits, y);
		register s32 xBits __asm__("$7");
		FLOAT_BITS_ORDERED(xBits, x);
		s128 low = wordsMergeLowNew(yBits, xBits);
		hi = wordsJoinLow(hi, low);
		s128 thrust = vecFromBits(hi);
		s128 v = vecCopyXyzFree(push, thrust);
		h->move.behavior.v = vecAdd3(move, v);
	}

	if (h->swing.connected) {
		s32 applyGravity = 0;
		s128 diff = vecSub3(h->pos.v, h->swing.pTarget->pos.v);
		s128 sq = vecSum2(vecSquare(diff));
		qSqrt(sq);
		vecStore(w.temp[0], sq);
		qWait();
		float radius = h->swing.idealRadius;
		s128 len = qRead();
		register float length __asm__("$f2") = vecLowFloat(vecToGprFree(len));
		float threshold = radius * 1.57f;
		w.temp[1] = len;
		if (length < threshold || h->ground.dist > 1.5f)
			applyGravity = 1;
		if ((u8)applyGravity) {
			AddGravity(h, h->move.behavior, h->move.actual,
					   NtscPalAccelPerSecAdjuster * 40.0f * h->heroSpeedAdjuster * h->heroSpeedAdjuster);
			if (h->swing.firstSwing && RelativeZComponent(h, h->move.behavior) > 0)
				AddGravity(h, h->move.behavior, h->move.behavior, NtscPalAccelPerSecAdjuster * 57.0f * h->heroSpeedAdjuster);
		}
		{
			s128 squared = vecSquare(h->move.behavior.v);
			register s128 one __asm__("vf5") = w.one;
			squared = vecSum3Self(squared, one);
			qSqrt(squared);
			vecStore(w.temp[0], squared);
			qWait();
			register float rate __asm__("$f0") = NtscPalSpeedPerSecAdjuster;
			register float drag __asm__("$f2") = 0.015f;
			register s128 neg __asm__("vf6");
			VU0_ASM("qmtc2.ni %1,%0" : "=j"(neg) : "r"((s32)0xbf800000));
			float adjust = h->heroSpeedAdjuster;
			s128 len = qRead();
			rate = rate * drag;
			s128 reverse = h->move.behavior.v;
			reverse = vecScale3(reverse, neg);
			register s128 raw __asm__("$3");
			VU0_ASM("qmfc2.ni %0,%1" : "=r"(raw) : "j"(len));
			float speed = vecLowFloatOrdered(raw);

			squared = vecSquare(reverse);
			register s128 sq __asm__("vf2") = vecOne();
			float scale = rate * adjust;
			sq = vecSum3(sq, squared);

			register s128 direction __asm__("vf5") = vecCopy(reverse);
			*(volatile s128 *)&w.temp[1] = len;
			s32 valid = vecBits(sq);
			speed *= scale;
			vecStore(w.temp[0], sq);
			s128 bits;
			// Keep these on one line. A debug label between transfers makes EE as insert a nop.
			FLOAT_BITS_ORDERED(bits, speed); VU0_ASM("vrsqrt Q, %0x, %1x" : : "j"(bits), "j"(sq));
			s128 damp = reverse;
			if (valid) {
				damp = qWaitScale3(direction);
			} else {
				// Clear XYZ while retaining the original W lane.
				damp = vecClear3Free(damp);
			}
			h->move.behavior.v = vecAdd3(h->move.behavior.v, damp);
		}
	}

	// The target can set a limit on swing speed.
	MobyInstance *object = h->swing.pTarget;
	register void *vars __asm__("$2");
	if (object && (vars = object->pVar)) {
		s128 sq = vecSum3Self(vecSquare(h->move.behavior.v), w.one);
		qSqrt(sq);
		vecStore(w.temp[0], sq);
		qWait();
		float adj = h->heroSpeedAdjuster;
		s128 len = qRead();
		s128 raw = vecToGpr(len);
		w.maxSpeed = vecLowFloatOrdered(raw);
		*(volatile s128 *)&w.temp[1] = len;
		float max = *(float *)((u8 *)vars + 0xc) * adj;
		if (max < w.maxSpeed) {
			Delt(w.maxSpeed, max, NtscPalAccelPerSecAdjuster * 15.0f * h->heroSpeedAdjuster);
			s128 move = h->move.behavior.v;
			s32 bits;
			FLOAT_BITS_ORDERED(bits, w.maxSpeed);
			register s128 one __asm__("vf5") = w.one;
			register s128 dir __asm__("vf3") = vecCopy(move);
			register s128 scale __asm__("vf2") = vecFromBitsFree(bits);
			s128 sq = vecSquareNew(dir);
			sq = vecSum3Self(sq, one);
			qRsqrt(scale, sq);
			s32 valid = vecBits(sq);
			w.temp[0] = sq;
			dir = valid ? qWaitScale3(move) : vecZero3();
			h->move.behavior.v = dir;
		}
	}

	// Account for the lateral offset of the cable attachment.
	float side = FastAddRots(h->rot.z, -1.5707964f);
	{
		register s32 angleBits __asm__("$4");
		FLOAT_BITS_ORDERED(angleBits, side);
		float amount = 0.15f;
		register s128 trig __asm__("vf15") = vecFromBits(angleBits);
		s128 origin = h->pos.v;
		register s32 pad1 __asm__("$4") = fastZeroOrdered();
		register s32 pad2 __asm__("$2") = fastZeroOrdered();
		register s128 hi __asm__("$3");
		SWING_MERGE_LOW(hi, pad1, pad2);
		s128 pos = w.offset.v;
		register s128 pair __asm__("$4");
		BEHAVIOR_SIN_COS(pair, trig);
		register s128 one __asm__("vf6") = w.one;
		float y = vecLowFloatOrdered(pair);
		s128 yzx = wordsYzx(pair);
		register float dy __asm__("$f0") = y * amount;
		register float x __asm__("$f3") = vecLowFloatOrdered(yzx);
		register float dx __asm__("$f1") = x * amount;
		((float *)w.trig)[0] = y;
		w.trig[1] = x;
		register s32 yBits __asm__("$6");
		FLOAT_BITS_REG(yBits, dy);
		register s32 xBits __asm__("$7");
		FLOAT_BITS_REG(xBits, dx);
		s128 low = wordsMergeLowNew(yBits, xBits);
		float curLen = *(volatile float *)&h->swing.curCableLen;
		s128 shift = vecFromBitsFree(wordsJoinLow(hi, low));
		s32 lengthBits;
		FLOAT_BITS_REG(lengthBits, curLen);
		pos = vecCopyXyzFree(pos, shift);
		s128 endpoint = h->swing.pTarget->pos.v;
		pos = vecAdd3(pos, origin);
		s128 behavior = vecLoad(h->move.behavior.v);
		s128 delta = vecCopy(pos);
		s128 length = vecFromBitsFree(lengthBits);
		delta = vecAdd3(delta, behavior);
		delta = vecSub3(delta, endpoint);
		register s128 sq __asm__("vf1") = vecSquare(delta);
		s128 copy = vecCopy(delta);
		sq = vecSum3Self(sq, one);
		qRsqrt(length, sq);
		s32 valid = vecBits(sq);
		w.temp[0] = sq;
		if (valid)
			sq = qWaitScale3(copy);
		else {
			sq = vecCopy(delta);
			VU0_ASM("vsub.xyz %0,vf0,vf0" : "+j"(sq));
		}

		MobyInstance *anchor = h->swing.pTarget;
		s128 radial = vecToGpr(sq);
		register s128 cable0 __asm__("vf4");
		VU0_ASM("qmtc2.ni %1,%0" : "=j"(cable0) : "r"(radial));
		s128 cable = cable0;
		float old = h->swing.curCableLen;
		s128 anchorPos = vecLoad(anchor->pos.v);
		float *lengthPtr = &h->swing.curCableLen;
		s128 end = vecAdd3(anchorPos, cable);
		float radius = h->swing.idealRadius;
		s128 move = vecSub3(end, pos);
		vecStore(h->move.behavior.v, move);
		w.savedCable = cable;
		AccelDelt(*lengthPtr, radius, h->swing.radialSpeed, h->swing.radialGain, h->swing.radialDamp,
				  h->swing.radialLimit);
		register s128 restored __asm__("vf4") = static_cast<volatile s128 &>(w.savedCable);
		sq = vecSquareNew(restored);
		float newLength = *lengthPtr;
		accSum2(sq);
		sq = accAddZSelf(sq, w.one);
		float change = newLength - old;
		qSqrt(sq);
		vecStore(w.temp[0], sq);
		sq = qWaitRead();
		float current = vecLowFloat(vecToGprFree(sq));
		w.temp[1] = sq;
		if (h->swing.curCableLen < current) {
			cable = vecFromBits(radial);
			s32 bits;
			FLOAT_BITS_ORDERED(bits, change);
			s128 direction = vecCopy(cable);
			s128 scale = vecFromBitsFree(bits);
			sq = vecSquareNew(direction);
			register s128 lastOne __asm__("vf5") = w.one;
			sq = vecSum3Self(sq, lastOne);
			qRsqrt(scale, sq);
			s32 good = vecBits(sq);
			w.temp[0] = sq;
			direction = good ? qWaitScale3(cable) : vecZero3();
			h->pos.v = vecAdd3(h->pos.v, direction);
		}

		if (h->swing.firstSwing && below) {
			float rate = NtscPalSpeedPerSecAdjuster * 14.0f;
			s128 v = h->move.behavior.v;
			v = vecSquare(v);
			float adj = h->heroSpeedAdjuster;
			v = vecSum2(v);
			qSqrt(v);
			vecStore(w.temp[0], v);
			float min = rate * adj;
			v = qWaitRead();
			float currentSpeed = swingScalar(v);
			vecStore(w.temp[1], v);
			w.speed = currentSpeed;
			if (w.speed < min) {
				AccelDelt(w.speed, min, h->swing.firstSwingSpeed, NtscPalAccelAdjuster * 0.047f * h->heroSpeedAdjuster,
						  NtscPalAccelAdjuster * 0.3f * h->heroSpeedAdjuster, 0);
				register float angle __asm__("$f2") = h->swing.forwardAng;
				register s32 pad1 __asm__("$4") = fastZeroOrdered();
				s32 pad2 = fastZeroOrdered();
				s128 hi;
				SWING_MERGE_LOW(hi, pad1, pad2);
				register s32 angleBits __asm__("$4");
				FLOAT_BITS_ORDERED(angleBits, angle);
				register float magnitude __asm__("$f1") = h->swing.firstSwingSpeed;
				register s128 trig __asm__("vf15") = vecFromBits(angleBits);
				register s128 push __asm__("vf2") = w.boost.v;
				register s128 pair __asm__("$4");
				BEHAVIOR_SIN_COS(pair, trig);
				register s128 current __asm__("vf1") = h->move.behavior.v;
				register float y __asm__("$f2") = vecLowFloatOrdered(pair);
				float x = vecLowFloat(wordsYzx(pair));
				w.trig[1] = x;
				float dx = x * magnitude;
				register float dy __asm__("$f0") = y * magnitude;
				((float *)w.trig)[0] = y;
				register s32 yBits __asm__("$6");
				FLOAT_BITS_ORDERED(yBits, dy);
				register s32 xBits __asm__("$7");
				FLOAT_BITS_ORDERED(xBits, dx);
				s128 low = wordsMergeLowNew(yBits, xBits);
				hi = wordsJoinLow(hi, low);
				s128 shift = vecFromBits(hi);
				push = vecCopyXyzFree(push, shift);
				h->move.behavior.v = vecAdd3(current, push);
			}
		}

		if (h->swing.connected && h->ground.offGood) {
			s32 stop = 0;
			if ((oldZ < 0 && ((vec4f *)&h->move.behavior)->z > 0) || h->swing.animScaleQueued)
				stop = 1;
			if ((u8)stop)
				h->swing.firstSwing = 0;
		}
	}
}

#undef SWING_MERGE_LOW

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

#include "RemoteHero.h"
#include "GadgetBox.h"
extern GrindPath *GrindPaths;
extern s32 GrindPathCnt __attribute__((section(".data")));
s32 DamageSphereAtPos(MobyInstance *, vec4, float, s32, float, float, s32, s32, s32) __asm__("DamageSphereAtPos");
extern GAMECAMERA GameCamera[];
extern vec4 ZeroVec;
extern float PlayerWalkSpeedTable[2][4];
extern float ledgeTravel[15] __asm__("D_3D4270");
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
float AccelDelt(vec4 &, vec4 &, float &, float, float, float) __asm__("AccelDelt___dupe2");
float MB_randRange(float, float) __asm__("MB_randRange");
s128 VecLimitLen3(s128, float) __asm__("VecLimitLen3");
void GetPadFly(Hero *, vec4f &, vec4f &, float) __asm__("GetPadFly");
bool IsOnHoverBike(Hero *hero) __asm__("IsOnHoverBike");
void RotateAroundCG(Hero *, float, float, float) __asm__("RotateAroundCG");
float MB_randRange2(float, float) __asm__("MB_randRange2");
void SpawnPart_025(vec4 &, vec4 &, s32, float, float) __asm__("SpawnPart_025");
s32 UpdateLedge(Hero *, vec4 &, vec4f &, HeroLedge *) __asm__("UpdateLedge");
s32 NearestPointOnPath(Path *, vec4 &, vec4 &, s32 &, float &, float, s32, float, float) __asm__("NearestPointOnPath");
void Warp(Hero *, vec4 &, vec4f &, s32, s32, s32, bool, bool) __asm__("Warp");
void Turn3D_XYZ(Hero *, float, float, float) __asm__("Turn3D_XYZ");
void JumpTranslation(Hero *, float) __asm__("JumpTranslation");
float FastSin(float) __asm__("FastSin");
float SubRots(float, float, s32) __asm__("SubRots");
void SpawnLavaDeathParts(Hero *) __asm__("SpawnLavaDeathParts");
void ThrowWrench(Hero *) __asm__("ThrowWrench");
s32 SolveQuad(float, float, float, float &, float &) __asm__("SolveQuad");
void CancelGravity(Hero *, vec4 &, vec4 &) __asm__("CancelGravity");
s32 GetPathPoint(Path *, vec4 &, s32 &, float &, float, s32) __asm__("GetPathPoint");
s32 StepPathNode(Path *, s32, s32, s32) __asm__("StepPathNode");
s16 sound_MobyPlay(u32, u32, MobyInstance *, s32) __asm__("sound_MobyPlay___dupe2");
int MB_isMorph(MobyInstance *) __asm__("MB_isMorph");
float DeltAng(float &, float, float, int) __asm__("DeltAng");

static inline void behaviorStoreWork(s128 value)
{
	volatile vec4 work;
	work.v = value;
}
static inline float behaviorLen3(s128 a, s128 one = vecOne())
{
	s128 sq = vecSum3(one, vecSquare(a));
	qSqrt(sq);
	volatile vec4 work[2];
	work[0].v = sq;
	register s128 len __asm__("vf1") = qWaitRead();
	float result = vecLowFloat(vecToGpr(len));
	work[1].v = len;
	return result;
}
static inline float behaviorAngle(s128 a)
{
	s128 v = vecToGpr(a);
	return FastArcTan(vecXFloat(v), vecYFloat(v));
}
static inline float behaviorDot(s128 a, s128 b)
{
	return vecLowFloat(vecToGpr(vecSum3(vecOne(), vecMul4(a, b))));
}
static inline s128 behaviorVector(float angle, float length)
{
	s128 pair = vecSinCos(vecFromFloat(angle));
	return vecFromBits(wordsJoinLow(
	    wordsMergeLow(0, 0), wordsMergeLow(floatBits(vecXFloat(pair) * length), floatBits(vecYFloat(pair) * length))));
}

static inline void storeGrindPosition(Hero *hero, s128 position)
{
	vecStore(hero->pos.v, position);
}

static inline s128 behaviorCross(s128 a, s128 b)
{
	VU0_ASM("vopmula.xyz ACC, %0, %1" : : "j"(a), "j"(b));
	s128 result = vecCopy(b);
	VU0_ASM("vopmsub.xyz %0, %1, %2" : "+j"(result) : "j"(b), "j"(a));
	return result;
}
static inline u8 behaviorLooking(Hero *h)
{
	return h->state == HERO_STATE_LOOK || h->state == HERO_STATE_TARGETING || h->lookAndThrowWrench || h->lookAndGetHit;
}
void DoBehavior(Hero *) __asm__("DoBehavior");
static inline float waterHitLimit(vec4 &motion)
{
	s32 bits = fastZeroOrdered();
	s128 current = vecLoad(motion.v);
	s128 zero = vecFromBits(bits);
	s128 flat = vecSetZ(current, zero);
	s128 sq = vecSquare(flat);
	motion.v = flat;
	sq = vecSum2(sq);
	vec4 work[2];
	qSqrt(sq);
	vecStore(work[0].v, sq);
	s128 len = qWaitRead();
	float rate = 0.92f;
	float length = vecLowFloat(vecToGpr(len));
	work[1].v = len;
	return length * rate;
}

static inline s128 behaviorZeroZW()
{
	register s32 w __asm__("$4") = fastZeroOrdered();
	s32 z = fastZeroOrdered();
	s128 zw;
	MMI_ASM("pextlw %0, %1, %2" : "=r"(zw) : "r"(w), "r"(z));
	return zw;
}

static inline s128 saveGrindLength(s128 &dst, s128 len)
{
	s128 unit = vecOne();
	dst = len;
	return unit;
}

/* Not byte-exact yet: 89 instruction words differ from retail. */
GAME_SECTION(DoBehavior) void DoBehavior(Hero *self)
{
	register Hero *h __asm__("$19") = self;
	MobyInstance *pMoby = h->pMoby;
	s32 subState = h->subState;
	s32 seqState = pMoby->animSeqId;
	vec4 taperLengthSq;
	vec4 vectorScratch;
	s128 correction;
	s128 impact;
	s128 taperUnit;
	vec4 stride;
	s128 grappleUnit;
	s128 ledgeUnit;
	s128 savedUnit;
	float *height;
	float heightScale;
	float heightZ;
	register float heightSpeed __asm__("$f1");
	register float heightRate __asm__("$f13");
	vec4 *gravitySource;
	register vec4 *gravityMotion __asm__("$5");
	register Hero *gravityHero __asm__("$4");
	vec4 *sinkMotion;
	register float gravity __asm__("$f12");
	register float gravityScale __asm__("$f0");
	float fallSpeed;
	register float fallScale __asm__("$f1");
	float maxFallSpeed;
	vec4 *fallMotion;
	register s128 haltMotion __asm__("$2");
	register s128 sinkVector __asm__("vf1");
	register s32 sinkBits __asm__("$2");
	switch (h->state) {
	case HERO_STATE_WAIT_FOR_RESURRECT: {
		if (h->previousState == HERO_STATE_ICEWATER_FREEZE) {
			DoBehavior_IceCube(h);
			break;
		}
		h->timers.collOff = 2;
		if (h->previousState == HERO_STATE_DEATH_FALL || h->previousState == HERO_STATE_DEATHSAND_SINK ||
		    h->previousState == HERO_STATE_LAVA_DEATH || h->previousState == HERO_STATE_QUICKSAND_SINK)
			((void (**)(Hero *))h->__vtable)[14](h);
		else
			DoBehavior_NonMoving(h);
	} break;
	case HERO_STATE_IDLE:
	case HERO_STATE_LOOK:
	case HERO_STATE_SKID:
	case HERO_STATE_CROUCH:
	case HERO_STATE_VISIBOMB:
	case HERO_STATE_TARGETING:
	case HERO_STATE_GUN_WAITING:
	case HERO_STATE_DEATH:
	case HERO_STATE_MAGNE_ATTACK:
	case HERO_STATE_ELECTRIC_DEATH:
	case HERO_STATE_DEATH_NO_FALL:
	case HERO_STATE_TAUNT_SQUAT:
	case HERO_STATE_TAUNT_ASSPOINT:
	case HERO_STATE_TAUNT_ASSRUB: {
		DoBehavior_NonMoving(h);
	} break;
	case HERO_STATE_ICEWATER_FREEZE: {
		DoBehavior_IceCube(h);
	} break;
	case HERO_STATE_SWIMUNDER:
	case HERO_STATE_IDLEUNDER:
	case HERO_STATE_CHARGEUNDER: {
		DoBehavior_Swim(h);
	} break;
	case HERO_STATE_GET_HIT_UNDER: {
		SpawnWaterBubbles(h, (10 - h->timers.state / 3) <? 8, 0, 0);
		s32 bits = fastZeroOrdered();
		s128 current = vecLoad(h->move.behavior.v);
		s128 zero = vecFromBits(bits);
		s128 flat = vecSetZ(current, zero);
		register s128 sq __asm__("vf2") = vecSquare(flat);
		h->move.behavior.v = flat;
		sq = vecSum2(sq);
		vec4 work[2];
		qSqrt(sq);
		vecStore(work[0].v, sq);
		s128 len = qWaitRead();
		float rate = 0.92f;
		float length = vecLowFloat(vecToGpr(len));
		work[1].v = len;
		float limit = length * rate;
		h->move.behavior.v = VecLimitLen2(h->move.behavior.v, limit);
		KneeBumpMotion(h, 0);
	} break;
	case HERO_STATE_GET_HIT_SURF: {
		SpawnWaterRings(h, 15, 30);
		float limit = waterHitLimit(h->move.behavior);
		h->move.behavior.v = VecLimitLen2(h->move.behavior.v, limit);
		KneeBumpMotion(h, 0);
		SurfBob(h);
	} break;
	case HERO_STATE_DROWN:
	case HERO_STATE_ELECTRIC_DEATH_UNDER: {
		vec4 work[2];
		float speed;
		float rate;
		register float decel __asm__("$f0");
		{
			s128 velocity = vecLoad(h->move.taper.v);
			s128 speedSq = vecSum3(vecOne(), vecSquare(velocity));
			qSqrt(speedSq);
			vecStore(taperLengthSq.v, speedSq);
			s128 len = qWaitRead();
			rate = NtscPalAccelPerSecAdjuster;
			decel = 4.f;
			union {
				s32 bits;
				float value;
			} result;
			result.bits = vecBits(len);
			speed = result.value;
			vecStore(vectorScratch.v, len);
		}
		register float adjust __asm__("$f1") = h->heroSpeedAdjuster;
		Delt(speed, 0.f, rate * decel * adjust);
		register s128 taper __asm__("vf5") = vecLoad(h->move.taper.v);
		register s128 unit __asm__("vf1") = vecOne();
		s128 magnitude = vecFromFloat(speed);
		taperUnit = unit;
		register s128 input __asm__("vf4");
		VU0_ASM("vmove.xyzw %0, %1" : "=j"(input) : "j"(taper));
		s128 num = vecFromBits(magnitude);
		s128 square = vecSquareNew(input);
		register s128 sq __asm__("vf1") = vecSum3(unit, square);
		qRsqrt(num, sq);
		s32 valid = vecBits(sq);
		work[0].v = sq;
		register s128 scaled __asm__("vf4") = valid ? qWaitScale3(taper) : vecZero3();
		h->move.behavior.v = h->move.taper.v = scaled;
		if (FastDecTimer(h->swim.bubbleTimer) == 2) {
			vec4 pos, vel;
			vec4 *point = &pos;
			GetMobyJointWorld(h->pMoby, 4, *point);
			MobyInstance *object = h->pMoby;
			register s32 offY __asm__("$6") = fastZeroOrdered();
			register s32 offX __asm__("$5") = 0x3ecccccd; // 0.4f along local X
			register s128 xy __asm__("$3");
			MMI_ASM("pextlw %0, %1, %2" : "=r"(xy) : "r"(offY), "r"(offX));
			register s32 offW __asm__("$8") = fastZeroOrdered();
			register s32 offZ __asm__("$7") = fastZeroOrdered();
			register s128 zw __asm__("$2");
			MMI_ASM("pextlw %0, %1, %2" : "=r"(zw) : "r"(offW), "r"(offZ));
			float speedScale = 1.5f;
			register s128 packed __asm__("$5");
			MMI_ASM("pcpyld %0, %1, %2" : "=r"(packed) : "r"(zw), "r"(xy));
			s128 x = object->rMtx.m_v0.v;
			register s128 local __asm__("vf4") = vecFromBits(packed);
			mtx3 &matrix = object->rMtx;
			float rate = NtscPalSpeedPerSecAdjuster;
			accMulX(x, local);
			s128 y = matrix.m_v1.v;
			register s128 z __asm__("vf3") = vecLoad(matrix.m_v2.v);
			accMaddY(y, local);
			rate *= speedScale;
			accMaddZ(z, local);
			register s128 zero __asm__("vf0");
			float scale = h->heroSpeedAdjuster;
			s128 offset = accMaddW(zero, local);
			register s128 offsetSq __asm__("vf1") = vecSquare(offset);
			s128 actual = h->move.actual.v;
			rate *= scale;
			s128 origin = pos.v;
			s32 rateBits;
			FLOAT_BITS_ORDERED(rateBits, rate);
			VU0_ASM("vadday.x ACC, %0, %0y" : : "j"(offsetSq));
			register s128 one __asm__("vf6") = taperUnit;
			s128 magnitude = vecFromBits(rateBits);
			VU0_ASM("vmaddz.x %0, %1, %0z" : "+j"(offsetSq) : "j"(one));
			register s128 position __asm__("vf2") = origin;
			position = vecAdd3(position, offset);
			// Keep the copy and vrsqrt on one line to avoid an extra assembler nop.
			register s128 direction __asm__("vf5") = vecCopy(offset); VU0_ASM("vrsqrt Q, %0x, %1x" : : "j"(magnitude), "j"(offsetSq));
			pos.v = position;
			s32 validOffset = vecBits(offsetSq);
			vel.v = actual;
			work[0].v = offsetSq;
			s128 push = validOffset ? qWaitScale3(direction) : vecClear3Free(offset);
			float up = NtscPalSpeedPerSecAdjuster;
			register u32 color __asm__("$6") = 0x88a0a0a0;
			float adjust = h->heroSpeedAdjuster;
			register vec4 *center __asm__("$4") = point;
			up += up;
			up *= adjust;
			s128 velocity = vecAdd3Free(vel.v, push);
			vel.v = velocity;
			float size = 25200.f;
			vec4 *speedVec = &vel;
			float water = -1.f;
			register s32 upBits __asm__("$3");
			FLOAT_BITS_REG(upBits, up);
			register s32 risebits __asm__("$2") = upBits;
			register s128 rise __asm__("vf2");
			VU0_ASM("qmtc2.ni %1,%0" : "=j"(rise) : "r"(risebits));
			vel.v = vecAddZFree(velocity, rise);
			SpawnPart_034(*center, *speedVec, size, water, color);
			if (h->timers.state < 40)
				h->swim.bubbleTimer = MB_randRangeInt(2, 5) + h->timers.state / 5;
			else if (h->timers.state >= 71)
				h->swim.bubbleTimer = MB_randRangeInt(10, 20);
		}
		*(volatile float *)&h->swim.buoyancySpeed = h->swim.buoyancySpeed <? 0.f;
		Delt(h->swim.buoyancySpeed, -(NtscPalSpeedPerSecAdjuster * 1.5f * h->heroSpeedAdjuster),
		     NtscPalAccelPerSecAdjuster * 1.5f * h->heroSpeedAdjuster);
		union {
			float value;
			s32 bits;
		} buoyancy;
		buoyancy.value = h->swim.buoyancySpeed;
		sinkBits = buoyancy.bits;
		sinkVector = h->move.behavior.v;
		goto setSinkSpeed;
	}
	case HERO_STATE_SWIMSURF:
	case HERO_STATE_IDLESURF: {
		if (h->state == HERO_STATE_IDLESURF)
			SpawnWaterRings(h, 15, 30);
		if (h->move.speed2D > NtscPalSpeedPerSecAdjuster * 1.5f * h->heroSpeedAdjuster)
			SpawnWaterDrops(h, 4, 12);
		if (h->state == HERO_STATE_SWIMSURF && h->move.speed2D > NtscPalSpeedPerSecAdjuster * h->heroSpeedAdjuster)
			SpawnWaterWake(h, 0, 1);
		if (h->swim.plunge_bubbles) {
			s32 count = --h->swim.plunge_bubbles >> 3;
			SpawnWaterBubbles(h, count <? 6, 0, 0);
		}
		*(volatile float *)&h->anim.speed = 0.6f;
		GetIdealThrustFromPad(h, NtscPalSpeedPerSecAdjuster * 3.f * h->heroSpeedAdjuster, 0);
		if (!h->pPad->handsOffStick)
			h->thrust.ideal = h->thrust.ideal >? NtscPalSpeedPerSecAdjuster * 3.f * h->heroSpeedAdjuster * 0.5f;
		Turn(h, NtscPalAccelAdjuster * 0.007f * h->heroSpeedAdjuster,
		     NtscPalAccelAdjuster * 0.08f * h->heroSpeedAdjuster,
		     NtscPalSpeedPerSecAdjuster * 5.2359877f * h->heroSpeedAdjuster, 0);
		FastDecTimer(h->surf.minSwimTimer);
		if (h->state == HERO_STATE_SWIMSURF) {
			if (h->pPad->handsOffStick && h->surf.minSwimTimer)
				h->thrust.ideal = NtscPalSpeedPerSecAdjuster * 3.f * h->heroSpeedAdjuster;
			if (fastAbs(h->turn.diff) > 0.7853982f)
				h->thrust.ideal = 0.f;
			ThrustModeAccel(h, NtscPalAccelPerSecAdjuster * 4.f * h->heroSpeedAdjuster,
			                NtscPalAccelPerSecAdjuster * 5.f * h->heroSpeedAdjuster);
			float scale = GetAnimScaledVal(h, swimAnim, 30);
			float actual = h->thrust.actual;
			s128 zw = behaviorZeroZW();
			register s32 angleBits __asm__("$4");
			FLOAT_BITS_ORDERED(angleBits, h->rot.z);
			float speed = actual * scale;
			float multiplier = 5.5f;
			register s128 pair __asm__("$4");
			register s128 arg __asm__("vf15") = vecFromBits(angleBits);
			BEHAVIOR_SIN_COS(pair, arg);
			register s128 current __asm__("vf1");
			VU0_ASM("lqc2 %0, %1" : "=j"(current) : "m"(h->move.behavior.v));
			speed *= multiplier;
			register float cosine __asm__("$f1") = vecLowFloatOrdered(wordsYzx(pair));
			float sine = vecXFloat(pair);
			volatile float trig[2];
			trig[0] = sine;
			trig[1] = cosine;
			sine *= speed;
			cosine *= speed;
			register s32 x __asm__("$6");
			register s32 y __asm__("$7");
			FLOAT_BITS_ORDERED(x, sine);
			FLOAT_BITS_ORDERED(y, cosine);
			s128 motion = vecFromBits(wordsJoinLow(zw, wordsMergeLowNew(x, y)));
			h->move.behavior.v = vecCopyXyzFree(current, motion);
		} else {
			h->thrust.actual = 0.f;
			vecStoreZero(h->move.behavior.v);
		}
		if (h->state == HERO_STATE_SWIMSURF && !h->anim.interping && h->anim.mayaFrm > 0.f && h->anim.mayaFrm < 10.f)
			SpawnWaterBubbles(h, 4, 1, 0);
		ApplyTaper(h, NtscPalAccelPerSecAdjuster * 4.2f * h->heroSpeedAdjuster);
		KneeBumpMotion(h, 0);
		SurfBob(h);
	} break;
	case HERO_STATE_WALK:
	case HERO_STATE_WADE: {
		DoBehavior_Walk(h);
	} break;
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
	case HERO_STATE_LAVA_JUMP:
	case HERO_STATE_JUMP_TO_POS:
	case HERO_STATE_QUICKSAND_JUMP:
	case HERO_STATE_MAGNE_JUMP:
	case HERO_STATE_MOON_JUMP: {
		DoBehavior_Jump(h);
	} break;
	case HERO_STATE_COMBO_ATTACK: {
		DoBehavior_ComboAttack(h);
	} break;
	case HERO_STATE_FLAIL_ATTACK: {
		DoBehavior_FlailAttack(h);
	} break;
	case HERO_STATE_MAGIC_TELEPORT: {
		if (h->timers.resurrectWait) {
			float frames = h->timers.resurrectWait - 40;
			float duration = 20.f;
			float ratio;
			if ((ratio = frames / duration) >= -0.2f) {
				float t = ratio <? 1.f;
				float half = 0.5f;
				float xy = t >? half;
				float depth = t >? 0.9f;
				h->mtxFxActive = 1;
				h->mtxFxScale.x = xy;
				h->mtxFxScale.z = depth;
				h->mtxFxScale.y = xy;
			}
		}
		haltMotion = ZeroVec.v;
		h->move.behavior.v = haltMotion;
		break;
	}
	case HERO_STATE_GLOVE_ATTACK: {
		s32 looking;
		if (bootSettings.FirstPersonModeOn[h->mpIndex] ||
		    ((looking = h->state == HERO_STATE_LOOK || h->state == HERO_STATE_TARGETING ||
		                 h->lookAndThrowWrench || h->lookAndGetHit, (u8)looking) &&
		     (h->invisible || !h->isLocal))) {
			h->turn.idealVec = h->fps.fVars.mtx.m_v0;
			h->turn.ideal = h->fps.fVars.z_rot;
		} else if (h->lockOn.strafing) {
			h->turn.idealVec = h->camUMtx.m_v0;
			h->turn.ideal = h->camRot.z;
		}
		Turn(h, NtscPalAccelAdjuster * .037f * h->heroSpeedAdjuster,
		     NtscPalAccelAdjuster * .13f * h->heroSpeedAdjuster,
		     static_cast<volatile float &>(NtscPalSpeedPerSecAdjuster) * 12.217304f * h->heroSpeedAdjuster, 0);
	} break;
	case HERO_STATE_CHARGE: {
		h->chargeDelayTimer = 30;
		MobyInstance *source = h->pMoby;
		PlayLoopSound(h, 4, source, 13);
		actuator_dbgplaywave(22, h->pPad);
		GetIdealThrustFromPad(h, 1.f, 0);
		*(volatile float *)&h->thrust.ideal = h->movementSpeedModifier * 11.5f * NtscPalSpeedPerSecAdjuster * h->heroSpeedAdjuster;
		vec4f fly;
		GetPadFly(h, fly, *(vec4f *)&h->charge.padWindUp, NtscPalAccelAdjuster * 0.17f * h->heroSpeedAdjuster);
		float angle = NtscPalSpeedPerSecAdjuster * 1.2217305f * h->heroSpeedAdjuster * h->stickStrength * fly.x;
		if (!SphericalWorld && h->timers.state < 60)
			h->thrust.ideal = h->movementSpeedModifier * 30.f * NtscPalSpeedPerSecAdjuster * h->heroSpeedAdjuster;
		s32 duration = 50;
		if (h->timers.state < duration)
			angle *= h->timers.state / (float)duration;
		if (h->stickStrength > 0.2f)
			Turn3D_XYZ(h, 0.f, 0.f, angle);
		ThrustModeAccel(h, h->movementSpeedModifier * 100.f * NtscPalAccelPerSecAdjuster * h->heroSpeedAdjuster,
		                h->movementSpeedModifier * 15.f * NtscPalAccelPerSecAdjuster * h->heroSpeedAdjuster);
		ThrustToMotion(h, 99999.f);
		*(volatile float *)&h->turn.ideal = h->lockOn.strafeRot = h->rot.z;
		if (SphericalWorld) {
			vec4 target = h->ground.point;
			AddGravity(h, target, target, -0.17f);
			AccelDelt(h->pos, target, h->charge.groundSpeed, NtscPalAccelAdjuster * 0.04f * h->heroSpeedAdjuster,
			          NtscPalAccelAdjuster * 0.3f * h->heroSpeedAdjuster,
			          NtscPalSpeedPerSecAdjuster * 7.5f * h->heroSpeedAdjuster);
		} else
			AccelDelt(((vec4f *)&h->pos)->z, h->ground.height + 0.17f, h->charge.groundSpeed,
			          NtscPalAccelAdjuster * 0.04f * h->heroSpeedAdjuster,
			          NtscPalAccelAdjuster * 0.3f * h->heroSpeedAdjuster,
			          NtscPalSpeedPerSecAdjuster * 7.5f * h->heroSpeedAdjuster);
		vec4 collisionVector;
		float radius = 0.57f;
		register float amount __asm__("$2") = 3.f;
		register s128 factor __asm__("vf3");
		VU0_OP("qmtc2.ni %1, %0" : "=j"(factor) : "r"(amount));
		s128 advance = vecLoadFree(h->move.actual.v);
		s128 origin = vecLoad(h->cg.v);
		advance = vecScale3(advance, factor);
		collisionVector.v = advance;
		collisionVector.v = vecAdd3Free(advance, origin);
		s32 n = CollMobysSphere_Fix(&collisionVector, radius, 0, h->pMoby, 0);
		if (n) {
			register s128 actual __asm__("$2") = h->move.actual.v;
			impact = actual;
			register s128 motion __asm__("vf1") = impact;
			register s32 distance __asm__("$2") = 0x40e00000;
			s128 reach = vecFromBitsV0Free(distance);
			motion = vecScale3Free(motion, reach);
			impact = motion;
			for (s32 i = 0; i < n; i++) {
				MobyInstance **entry = &CollMobyList[i];
				MobyInstance *&m = *entry;
				if (MB_isCrate(m) || MB_isMorph(m) || m->oClass == 0x1080 || m->oClass == 0x10aa ||
				    m->oClass == 0x10ad || m->oClass == 0x10ae)
					CollDamageMobyDirect(m, h->pMoby, 0x800, 1.f, h->pos.v, impact);
			}
		}
		if (h->fps.active == 1)
			h->timers.noFpsCamTimer = 2;
		register float damp3 __asm__("$f6") = 0.27f;
		float gain3 = 0.03f;
		float lean = (angle * 27.f <? 1.7f) >? - 1.7f;
		h->tweaker[0].damp = NtscPalAccelAdjuster * 0.3f * h->heroSpeedAdjuster;
		h->tweaker[0].gain = NtscPalAccelAdjuster * 0.017f * h->heroSpeedAdjuster;
		float accel2 = *(volatile float *)&NtscPalAccelAdjuster;
		*(volatile float *)&h->tweaker[2].damp = accel2 * 0.3f * h->heroSpeedAdjuster;
		*(volatile float *)&h->tweaker[2].gain = accel2 * 0.025f * h->heroSpeedAdjuster;
		float accel3 = NtscPalAccelAdjuster;
		h->tweaker[0].target.x = -lean;
		h->tweaker[2].target.z = h->tweaker[3].target.z = lean * 0.5f;
		*(volatile float *)&h->tweaker[3].damp = accel3 * damp3 * h->heroSpeedAdjuster;
		*(volatile float *)&h->tweaker[3].gain = accel3 * gain3 * h->heroSpeedAdjuster;
		if (static_cast<volatile s32 &>(g_gameType) != 1 && h->mpIndex < 2)
			++ST_PlayerStatistics[h->mpIndex].timeChargeBooting;
	} break;
	case HERO_STATE_GRIND:
	case HERO_STATE_GRIND_JUMP:
	case HERO_STATE_GRIND_SWITCH_JUMP:
	case HERO_STATE_GRIND_ATTACK:
	case HERO_STATE_GRIND_HIT:
	case HERO_STATE_GRIND_JUMP_TURN: {
		if (!(h->state == HERO_STATE_GRIND_JUMP || h->state == HERO_STATE_GRIND_JUMP_TURN ||
		      h->state == HERO_STATE_GRIND_SWITCH_JUMP || h->state == HERO_STATE_GRIND_HIT)) {
			MobyInstance *source = h->pMoby;
			PlayLoopSound(h, 0, source, 0);
		} else {
			MobyInstance *m = h->pMoby;
			SoundData *sound = sound_GetChannelFromHandle(h->loopingSounds[0]);
			if (sound && m == sound->pMoby && sound->status) {
				sound_Kill(h->loopingSounds[0]);
				h->loopingSounds[0] = -1;
			}
		}
		DamageSphereAtPos(h->pMoby, h->pos, 1.3f, 0x400000, 1.f, 1.f, 0, 1, 0);
		if (h->state == HERO_STATE_GRIND || h->state == HERO_STATE_GRIND_ATTACK) {
			vec4 pos = h->pos;
			vec4 *source = &pos;
			float angle = FastAddRots(h->grind.ang, MB_randRange2(0.f, 0.5235988f));
			float speed = MB_randRange(NtscPalSpeedPerSecAdjuster * 4.f * h->heroSpeedAdjuster,
			                           NtscPalSpeedPerSecAdjuster * 7.f * h->heroSpeedAdjuster);
			vec4 vel;
			register float rate __asm__("$f12") = NtscPalSpeedPerSecAdjuster;
			register s32 angleBits __asm__("$3");
			FLOAT_BITS_ORDERED(angleBits, angle);
			register float high __asm__("$f13") = 5.f;
			s128 radians = vecFromBits(angleBits);
			float low = 3.f;
			register s128 pair __asm__("$3");
			register s128 arg __asm__("vf15") = radians;
			BEHAVIOR_SIN_COS(pair, arg);
			float maxUp = rate * high;
			s128 rotated = wordsYzx(pair);
			register float sine __asm__("$f3") = vecLowFloatOrdered(pair);
			rate *= low;
			register float x __asm__("$f1") = sine * speed;
			register float cosine __asm__("$f4") = vecLowFloatOrdered(rotated);
			register float y __asm__("$f0") = cosine * speed;
			register s32 wBits __asm__("$5") = fastZeroOrdered();
			register s32 zBits __asm__("$4") = fastZeroOrdered();
			register s128 zw __asm__("$2");
			MMI_ASM("pextlw %0,%1,%2" : "=r"(zw) : "r"(wBits), "r"(zBits));
			register vec4 *velocity __asm__("$16") = &vel;
			float adjust = h->heroSpeedAdjuster;
			register s32 xBits __asm__("$4");
			register s32 yBits __asm__("$5");
			FLOAT_BITS_ORDERED(xBits, x);
			FLOAT_BITS_ORDERED(yBits, y);
			register s128 xy __asm__("$3");
			MMI_ASM("pextlw %0,%1,%2" : "=r"(xy) : "r"(xBits), "r"(yBits));
			rate *= adjust;
			maxUp *= adjust;
			s128 xyz = vecFromBits(wordsJoinLowFree(zw, xy));
			register s128 zeroBits __asm__("$0");
			volatile float trig[2];
			trig[0] = sine;
			velocity->v = vecCopyXyzFree(vecFromBits(zeroBits), xyz);
			trig[1] = cosine;
			float up = MB_randRange(rate, maxUp);
			register vec4 *start __asm__("$4") = source;
			register s32 upBits __asm__("$3");
			FLOAT_BITS_ORDERED(upBits, up);
			register s128 raised __asm__("vf1") = velocity->v;
			register s128 height __asm__("vf2") = vecFromBitsV0Free(upBits);
			VU0_OP("vaddx.z %0, $vf0, %1x" : "+j"(raised) : "j"(height));
			register float gravity __asm__("$f1") = -(NtscPalAccelPerSecAdjuster * 30.f * h->heroSpeedAdjuster);
			velocity->v = raised;
			register s32 gBits __asm__("$7");
			FLOAT_BITS_REG(gBits, gravity);
			register u64 packed __asm__("$2") = (u64)(u32)gBits << 32;
			s128 gravityBits;
			MMI_OP("pcpyld %0, %1, $0" : "=r"(gravityBits) : "r"(packed));
			velocity->v = vecCopyWFree(raised, vecFromBitsFree(gravityBits));
			SpawnPart_025(*start, *velocity, 0, -1.f, 0.f);
		}
		bool hand = GadgetBox::GetGadgetDef(h->gadgets[0].id, 0).handGadgetType != 0;
		if (h->gadgets[0].id == 14)
			hand = false;
		bool firing = hand && h->cycleFiring;
		NearestPointOnPath(h->grind.pPath, h->pos, h->grind.closestPoint, h->grind.curNode, h->grind.curSegLen, 999.f,
		                   h->grind.wrap, 2.f, 2.5f);
		if (h->grind.switching)
			NearestPointOnPath(h->grind.pSwitchPath, h->pos, h->grind.closestPointSwitch, h->grind.switchCurNode,
			                   h->grind.switchCurSegLen, 999.f, h->grind.switchWrap, 2.f, 2.5f);
		bool airborne = h->ground.dist > 1.0699999f && h->state != HERO_STATE_GRIND_JUMP &&
		                h->state != HERO_STATE_GRIND_JUMP_TURN && h->state != HERO_STATE_GRIND_HIT &&
		                !h->grind.switching && h->timers.stateType > 30;
		if (airborne)
			h->grind.noGroundTime += h->heroSpeedAdjuster;
		else
			h->grind.noGroundTime = 0;
		if (h->grind.EOPtime)
			h->grind.EOPtime += h->heroSpeedAdjuster;
		if (h->grind.EOPtime || airborne) {
			h->move.behavior = h->move.actualFromBehavior;
			if (h->state == HERO_STATE_GRIND_JUMP || h->state == HERO_STATE_GRIND_SWITCH_JUMP ||
			    h->state == HERO_STATE_GRIND_JUMP_TURN)
				JumpThrustGrav(h);
			else {
				s32 slow;
				{
					s128 sq = vecSum2(vecSquare(h->move.behavior.v));
					qSqrt(sq);
					vec4 work[2];
					vecStore(work[0].v, sq);
					qWait();
					float rate = NtscPalSpeedPerSecAdjuster;
					s128 len = qRead();
					float limit = 2.5f;
					float length = vecLowFloat(vecToGpr(len));
					register float adjust __asm__("$f2") = h->heroSpeedAdjuster;
					vecStore(work[1].v, len);
					slow = length < rate * limit * adjust;
				}
				if ((u8)slow) {
					Delt(h->thrust.actual, NtscPalSpeedPerSecAdjuster * 4.f * h->heroSpeedAdjuster,
					     NtscPalAccelPerSecAdjuster * 40.f * h->heroSpeedAdjuster);
					register float heading __asm__("$f2") = h->grind.ang;
					s128 zw = behaviorZeroZW();
					register s32 angleBits __asm__("$4");
					FLOAT_BITS_ORDERED(angleBits, heading);
					register float speed __asm__("$f1") = h->thrust.actual;
					s128 radians = vecFromBits(angleBits);
					register s128 motion __asm__("vf1") = h->move.behavior.v;
					register s128 pair __asm__("$4");
					register s128 arg __asm__("vf15") = radians;
					BEHAVIOR_SIN_COS(pair, arg);
					register float sine __asm__("$f2") = vecLowFloatOrdered(pair);
					float cosine = vecYFloat(pair);
					register float x __asm__("$f0") = sine * speed;
					register float y __asm__("$f1") = cosine * speed;
					// Retail also stores the grind direction components in the sin/cos scratch space.
					volatile float trig[2];
					trig[0] = sine;
					trig[1] = cosine;
					register s32 xBits __asm__("$6");
					register s32 yBits __asm__("$7");
					FLOAT_BITS_REG(xBits, x);
					FLOAT_BITS_REG(yBits, y);
					s128 direction = vecFromBits(wordsJoinLow(zw, wordsMergeLowNew(xBits, yBits)));
					h->move.behavior.v = vecCopyXy(motion, direction);
				}
				register s128 motion __asm__("vf1") = h->move.behavior.v;
				float gravity = NtscPalAccelPerSecAdjuster * 22.f * h->heroSpeedAdjuster;
				register s32 gravityBits __asm__("$3");
				FLOAT_BITS_ORDERED(gravityBits, gravity);
				h->move.behavior.v = vecSubZFree(motion, vecFromBitsV0Free(gravityBits));
			}
			break;
		}
		vec4 next, other;
		float step = h->grind.speed * h->grind.pathDir;
		if (h->state == HERO_STATE_GRIND_HIT)
			step = h->grind.getHitSpeed * h->grind.pathDir;
		GetPathPoint(h->grind.pPath, next, h->grind.curNode, h->grind.curSegLen, step, h->grind.wrap);
		if (h->grind.switching)
			GetPathPoint(h->grind.pSwitchPath, other, h->grind.switchCurNode, h->grind.switchCurSegLen, step,
			             h->grind.switchWrap);
		if (h->timers.stateType >= 91) {
			s32 node = h->grind.curNode;
			float lookAhead = h->move.speed * 30.f;
			vec4 p = h->pos;
			float seg = h->grind.curSegLen;
			s32 end = GetPathPoint(h->grind.pPath, p, node, seg, lookAhead, h->grind.wrap);
			vec4 q = h->pos;
			node = h->grind.curNode;
			seg = h->grind.curSegLen;
			end |= GetPathPoint(h->grind.pPath, q, node, seg, lookAhead + 0.1f, h->grind.wrap);
			if ((!end || h->grind.wrap) && h->state == HERO_STATE_GRIND) {
				float angle = FastArcTan(vecXFloat(q.v) - vecXFloat(p.v), vecYFloat(q.v) - vecYFloat(p.v));
				float lean = FastSubRots(h->grind.ang, angle) * 0.47f;
				lean = (lean <? 0.7853982f) >? -0.7853982f;
				h->tweaker[0].gain = 0.03f;
				h->tweaker[0].damp = 0.2f;
				if (h->grind.animDir)
					h->tweaker[0].target.y = -lean;
				else
					h->tweaker[0].target.y = lean;
			}
		}
		if (h->state != HERO_STATE_GRIND_JUMP && h->state != HERO_STATE_GRIND_JUMP_TURN &&
		    h->state != HERO_STATE_GRIND_HIT && h->state != HERO_STATE_GRIND_SWITCH_JUMP) {
			s128 sq = vecSum2(vecSquare(h->move.actual.v));
			qSqrt(sq);
			vec4 work[2];
			vecStore(work[0].v, sq);
			qWait();
			s128 len = qRead();
			float dz = ((vec4f *)&h->move.actual)->z;
			register s128 bits __asm__("$3");
			VU0_ASM("qmfc2.ni %0, %1" : "=r"(bits) : "j"(len));
			float speed = vecLowFloatOrdered(bits);
			vec4 &length = work[1];
			length.v = len;
			h->tweaker[0].target.x = FastArcTan(speed, dz);
		}
		if (hand) {
			h->tweaker[3].damp = NtscPalAccelAdjuster * 0.3f * h->heroSpeedAdjuster;
			h->tweaker[3].gain = NtscPalAccelAdjuster * 0.017f * h->heroSpeedAdjuster;
			float accel1 = *(volatile float *)&NtscPalAccelAdjuster;
			h->tweaker[1].gain = accel1 * 0.027f * h->heroSpeedAdjuster;
			h->tweaker[1].damp = accel1 * 0.3f * h->heroSpeedAdjuster;
			float accel2 = *(volatile float *)&NtscPalAccelAdjuster;
			h->tweaker[2].gain = accel2 * 0.027f * h->heroSpeedAdjuster;
			h->tweaker[2].damp = accel2 * 0.3f * h->heroSpeedAdjuster;
			if (h->state == HERO_STATE_GRIND_JUMP_TURN)
				h->tweaker[2].damp = h->tweaker[2].gain =
				    *(volatile float *)&NtscPalAccelAdjuster * 0.5f * h->heroSpeedAdjuster;
			h->tweaker[2].target.z = FastSubRots(h->camera->rot.z, h->rot.z);
		}
		s32 nextIndex = StepPathNode(h->grind.pPath, h->grind.curNode, h->grind.pathDir, h->grind.wrap);
		__typeof__(h->grind.pPath) pathNext = h->grind.pPath;
		s128 previous = vecLoadFree(next.v);
		register s32 upcoming __asm__("$16") = nextIndex;
		u32 nodeBase = nextIndex * sizeof(vec4) + (u32)pathNext;
		s128 one = vecOne();
		s128 node = vecLoad(*(s128 *)(nodeBase + sizeof(Path)));
		s128 ahead = vecSub3(node, previous);
		float distance;
		register s128 unit __asm__("vf3");
		float threshold;
		{
			s128 sq = vecSum3(one, vecSquare(ahead));
			qSqrt(sq);
			vec4 work[2];
			work[0].v = sq;
			s128 len = qWaitRead();
			threshold = 0.001f;
			distance = vecLowFloatOrdered(vecToGpr(len));
			unit = saveGrindLength(work[1].v, len);
			savedUnit = unit;
		}
		if (distance < threshold) {
			register s64 pathCount __asm__("$2") = GrindPathCnt;
			register s32 paths __asm__("$2") = pathCount;
			s32 i = 0;
			register s32 linked __asm__("$9") = false;
			if (paths > 0) {
				register s32 offset __asm__("$7") = upcoming * sizeof(vec4);
				s32 count = paths;
				register float cutoff __asm__("$f3") = 0.25f;
				register float limit __asm__("$f2") = 0.9f;
				do {
					GrindPath &candidate = GrindPaths[i];
					if (candidate.inactive)
						continue;
					register __typeof__(h->grind.pPath) src __asm__("$3") = static_cast<__typeof__(h->grind.pPath) volatile &>(h->grind.pPath);
					register float heroZ __asm__("$f1") = ((volatile vec4f *)&h->pos)->z;
					s128 endPoint = vecLoadFree(*(s128 *)((u8 *)src->nodes + offset));
					register __typeof__(candidate.pPath) nextPath __asm__("$4") = static_cast<__typeof__(candidate.pPath) volatile &>(candidate.pPath);
					s128 delta = vecSub3(nextPath->nodes[0].v, endPoint);
					s128 squared = vecSum3Self(vecSquare(delta), unit);
					behaviorStoreWork(squared);
					register float d __asm__("$f0") = vecLowFloat(vecToGprFree(squared));
					register __typeof__(candidate.pPath) path __asm__("$3") = candidate.pPath;
					float dz = heroZ - ((vec4f *)path->nodes)->z;
					if (d < cutoff && dz < limit) {
						h->grind.pPath = path;
						((void (**)(Hero *, s32, s32, s32, s32))h->__vtable)[15](h, HERO_STATE_GRIND, 1, 0, 1);
						linked = true;
						break;
					}
				} while (++i < count);
			}
			if (!linked && h->grind.curNode == upcoming) {
				h->grind.EOPtime = 1;
				break;
			}
		} else {
			register s128 xy __asm__("$3");
			VU0_ASM("qmfc2.ni %0,%1" : "=r"(xy) : "j"(ahead));
			float angle = FastArcTan(vecXFloat(xy), vecYFloat(xy));
			s128 squared = vecSquare(ahead);
			h->grind.ang = angle;
			s128 sum = vecSum2(squared);
			qSqrt(sum);
			vec4 work[2];
			work[0].v = sum;
			register s128 len __asm__("vf1") = qWaitRead();
			register s128 xyz __asm__("$4");
			VU0_OP("qmfc2.ni %0,%1" : "=r"(xyz) : "j"(ahead));
			float height = vecLowFloatOrdered(wordsZFirst(xyz));
			register float speed __asm__("$f12") = vecLowFloat(vecToGpr(len));
			s128 &result = work[1].v;
			result = len;
			h->grind.slope = FastArcTan(speed, height);
		}
		h->turn.ideal = FastAddRots(h->grind.ang, h->grind.heroAngOfs);
		if (h->state != HERO_STATE_GRIND_JUMP_TURN)
			h->grind.turnDir = 0;
		Turn(h, NtscPalAccelAdjuster * 0.015f * h->heroSpeedAdjuster,
		     NtscPalAccelAdjuster * 0.15f * h->heroSpeedAdjuster,
		     NtscPalSpeedPerSecAdjuster * 6.2831855f * h->heroSpeedAdjuster, h->grind.turnDir);
		if (((h->state == HERO_STATE_GRIND_JUMP || h->state == HERO_STATE_GRIND_SWITCH_JUMP ||
		      h->state == HERO_STATE_GRIND_JUMP_TURN) &&
		     !h->jump.land_timer) ||
		    h->state == HERO_STATE_GRIND_HIT) {
			if (h->grind.useRampJumpTarget) {
				float turn = FastArcTan(vecXFloat(h->grind.rampTarget.v) - vecXFloat(h->pos.v),
				                        vecYFloat(h->grind.rampTarget.v) - vecYFloat(h->pos.v));
				if (FastDiffRots(h->rot.z, turn) < 1.5707964f) {
					h->turn.ideal = turn;
					float accel = static_cast<volatile float &>(NtscPalAccelAdjuster);
					Turn(h, accel * 0.04f * h->heroSpeedAdjuster,
					     accel * 0.2f * h->heroSpeedAdjuster,
					     NtscPalSpeedPerSecAdjuster * 6.2831855f * h->heroSpeedAdjuster, 0);
				}
			}
			register s128 railNext __asm__("vf2") = next.v;
			if (h->grind.switching && h->grind.switchTime <= 48) {
				register s32 oldTick __asm__("$3") = h->grind.switchTime;
				register s32 tick __asm__("$5") = oldTick + 1;
				register float start __asm__("$f1") = (float)oldTick;
				float duration = 48.f;
				float finish = (float)tick;
				s128 end = vecLoad(next.v);
				register s32 clamp __asm__("$6") = 0;
				start /= duration;
				s128 begin = vecLoad(other.v);
				finish /= duration;
				h->grind.switchTime = tick;
				s128 offset = vecSub3(vecCopy(end), begin);
				s128 diff = vecCopy(offset);
				register s32 startBits __asm__("$7");
				FLOAT_BITS_ORDERED(startBits, start);
				register s32 finishBits __asm__("$8");

				register s32 fromBits __asm__("$3") = startBits;
				FLOAT_BITS_ORDERED(finishBits, finish);
				register s32 toBits __asm__("$2") = finishBits;
				register s128 fromScale __asm__("vf6");
				register s128 toScale __asm__("vf3");
				VU0_OP("qmtc2.ni %1, %0" : "=j"(fromScale) : "r"(fromBits));
				VU0_OP("qmtc2.ni %1, %0" : "=j"(toScale) : "r"(toBits));
				s128 before = vecScale3Free(offset, fromScale);
				register s128 prev __asm__("$2") = vecToGpr(before);
				s128 after = vecScale3(diff, toScale);
				register s128 upper __asm__("$4");
				MMI_OP("pextuw %0, $0, %1" : "=r"(upper) : "r"(prev));
				float beforeZ = vecLowFloat(upper);
				s128 current = vecLoad(h->pos.v);
				register s128 rail __asm__("$2") = h->grind.closestPoint.v;

				s128 target = vecAdd3(begin, after);
				register s128 railHigh __asm__("$3");
				MMI_OP("pextuw %0, $0, %1" : "=r"(railHigh) : "r"(rail));
				float railZ = vecLowFloat(railHigh);
				register s32 dzBits __asm__("$2");
				float dz = vecZFloat(vecToGpr(after)) - beforeZ;
				s128 rise = vecSub3Free(end, vecFromBitsFree(rail));
				register s128 riseGpr __asm__("$4") = vecToGpr(rise);
				FLOAT_BITS_ORDERED(dzBits, dz);
				register s32 liftBits __asm__("$3") = dzBits;
				s128 lift;
				VU0_ASM("qmtc2.ni %1, %0" : "=j"(lift) : "r"(liftBits));
				register float height __asm__("$f1") = vecZFloat(riseGpr);
				register s32 heightBits __asm__("$3");
				FLOAT_BITS_REG(heightBits, height);
				register s128 adjusted __asm__("vf3") = vecAddZ(current, lift);
				register s128 position __asm__("vf2");
				VU0_OP("vmove.xyzw %0, %1" : "=j"(position) : "j"(adjusted));
				s128 change = vecSub3Free(target, adjusted);
				s128 correction = vecFromBitsV0Free(heightBits);
				position = vecAddZFree(position, correction);
				register s128 motion __asm__("vf1") = vecLoad(h->move.behavior.v);
				register s128 posGpr __asm__("$3");
				VU0_OP("qmfc2.ni %0, %1" : "=r"(posGpr) : "j"(position));
				VU0_ASM("vmove.x %0, %1" : "+j"(motion) : "j"(change));
				float posZ = vecZFloat(posGpr);
				h->move.behavior.v = motion;
				storeGrindPosition(h, position);
				VU0_ASM("vmove.y %0, %1" : "+j"(motion) : "j"(change));
				vecStore(h->move.behavior.v, motion);
				if (posZ < railZ)
					clamp = tick <= 48;
				register s32 apply __asm__("$2") = (u8)clamp;
				if (apply) {
					register s32 railBits __asm__("$4");
					FLOAT_BITS_REG(railBits, railZ);
					s128 floor = vecFromBitsV0Free(railBits);
					VU0_OP("vmaxx.z %0, %0, %1x" : "+j"(position) : "j"(floor));
					h->pos.v = position;
				}
			} else {
				s32 zeroBits = fastZero();
				s128 delta = vecSub3(railNext, h->grind.closestPoint.v);
				register s128 motion __asm__("vf1") = vecLoad(h->move.behavior.v);
				register s128 deltaV __asm__("$4");
				VU0_ASM("qmfc2.ni %0, %1" : "=r"(deltaV) : "j"(delta));
				VU0_ASM("vmove.x %0, %1" : "+j"(motion) : "j"(delta));
				float deltaZ = vecZFloat(deltaV);
				vecStore(h->move.behavior.v, motion);
				register s32 deltaBits __asm__("$5");
				FLOAT_BITS_ORDERED(deltaBits, deltaZ);
				VU0_ASM("vmove.y %0, %1" : "+j"(motion) : "j"(delta));
				register s128 pos __asm__("vf3") = h->pos.v;
				register s128 rise __asm__("vf5") = vecFromBitsV0Free(deltaBits);
				VU0_ASM("vaddx.z %0, %0, %1x" : "+j"(pos) : "j"(rise));
				h->move.behavior.v = motion;
				register s128 zero __asm__("vf6");
				VU0_ASM("qmtc2.ni %1, %0" : "=j"(zero) : "r"(zeroBits));
				s128 relative = vecSub3(h->grind.closestPoint.v, pos);
				h->pos.v = pos;
				register s128 center __asm__("vf4") = vecSetZ(relative, zero);
				register s128 squared __asm__("vf1") = vecSquareNew(center);
				register s128 saved __asm__("$3") = vecToGpr(center);
				accSum2(squared);
				register s128 lengthSq __asm__("vf1") = accAddZSelf(squared, savedUnit);
				qSqrt(lengthSq);
				vec4 work[2];
				vecStore(work[0].v, lengthSq);
				qWait();
				float adjust = h->heroSpeedAdjuster;
				register s128 len __asm__("vf1") = qRead();
				register float rate __asm__("$f2") = NtscPalSpeedPerSecAdjuster;
				register float dist __asm__("$f1") = vecLowFloatOrdered(vecToGpr(len));
				vecStore(work[1].v, len);
				register float max __asm__("$f2") = rate * adjust;
				s32 limit = dist > max;
				if ((u8)limit) {
					center = vecFromBits(saved);
					register s32 factorBits __asm__("$2");
					FLOAT_BITS_ORDERED(factorBits, max);
					register s128 input __asm__("vf3") = vecCopy(center);
					register s128 factor __asm__("vf2") = vecFromBits(factorBits);
					register s128 square __asm__("vf1") = vecSquareNew(input);
					s128 unit = savedUnit;
					accSum2(square);
					s128 sq = accAddZSelf(square, unit);
					qRsqrt(factor, sq);
					s32 valid = vecBits(sq);
					work->v = sq;
					register s128 scaled __asm__("vf3") = valid ? qWaitScale3(center) : vecZero3();
					center = scaled;
				}
				VU0_ASM("vadd.xy %0, %0, %1" : "+j"(h->pos.v) : "j"(center));
			}
			if (h->state == HERO_STATE_GRIND_HIT) {
				register s128 movement __asm__("vf1") = h->move.behavior.v;
				register s32 bits __asm__("$3");
				FLOAT_BITS_ORDERED(bits, NtscPalAccelPerSecAdjuster * 23.f * h->heroSpeedAdjuster);
				h->move.behavior.v = vecSubZ(movement, vecFromBitsV0Free(bits));
			} else
				JumpThrustGrav(h);
		} else {
			h->grind.switching = 0;
			float aim = 0.f;
			float speed = *(volatile float *)&NtscPalSpeedPerSecAdjuster * 14.f * h->heroSpeedAdjuster;
			if (h->stickStrength > 0.2f && firing) {
				GetIdealThrustFromPad(h, 1.f, 0);
				    aim = (FastSubRots(h->turn.ideal, h->grind.ang) <? 0.7853982f) >? - 0.7853982f;
			}
			AccelDeltAng(h->grind.aimDirOfs, aim, h->grind.aimDirSpeed,
			             NtscPalAccelAdjuster * 0.015f * h->heroSpeedAdjuster,
			             NtscPalAccelAdjuster * 0.3f * h->heroSpeedAdjuster, 0.f, 0);
			Delt(h->grind.userSpeed, speed, NtscPalAccelPerSecAdjuster * 17.f * h->heroSpeedAdjuster);
			s32 node = h->grind.curNode;
			float seg = h->grind.curSegLen;
			vec4 p = h->pos;
			GetPathPoint(h->grind.pPath, p, node, seg, 0.3f, h->grind.wrap);
			float slope;
			{
				s128 sq = vecSum2(vecSquare(vecSub3(h->grind.closestPoint.v, p.v)));
				qSqrt(sq);
				vec4 work[2];
				work[0].v = sq;
				qWait();
				float top = ((vec4f *)&p)->z;
				register float rise __asm__("$f13") = top - ((vec4f *)&h->grind.closestPoint)->z;
				s128 len = qRead();
				float distance = vecLowFloat(vecToGpr(len));
				s128 &result = work[1].v;
				result = len;
				slope = FastArcTan(distance, rise);
			}
			float boost;
			register float zero __asm__("$f12") = 0.f;
			if (slope > zero) {
				boost = slope * 1.9098593f * (NtscPalSpeedPerSecAdjuster * (-2.5f) * h->heroSpeedAdjuster);
				if (slope > 0.2617994f)
					h->grind.leanDir = 0;
				else if (slope < 0.13962634f && h->grind.leanDir == 0)
					h->grind.leanDir = -1;
			} else {
				boost = -slope * 2.864789f * (NtscPalSpeedPerSecAdjuster * 8.f * h->heroSpeedAdjuster);
				if (slope < -0.19198622f)
					h->grind.leanDir = 1;
				else if (slope > -0.12217305f && h->grind.leanDir == 1)
					h->grind.leanDir = -1;
			}
			if (h->grind.slopeSpeed < boost)
				Delt(h->grind.slopeSpeed, boost, NtscPalAccelPerSecAdjuster * 9.f * h->heroSpeedAdjuster);
			else
				Delt(h->grind.slopeSpeed, boost,
				     (NtscPalAccelPerSecAdjuster + NtscPalAccelPerSecAdjuster) * h->heroSpeedAdjuster);
			register float stopped __asm__("$f5") = 0.f;
			float userSpeed = h->grind.userSpeed;
			float initialAdjust = h->heroSpeedAdjuster;
			h->grind.slopeSpeed = (h->grind.slopeSpeed <? NtscPalSpeedPerSecAdjuster * 14.f * initialAdjust) >?
								  NtscPalSpeedPerSecAdjuster * (-2.5f) * initialAdjust;
			h->move.behavior.v = vecSub3Free(next.v, h->grind.closestPoint.v);
			float combinedSpeed = userSpeed + h->grind.slopeSpeed;
			s128 offset = vecSub3Free(h->grind.closestPoint.v, h->pos.v);
			register float cap __asm__("$f0") = 7.f;
			s128 delta = vecToGpr(offset);
			h->grind.speed = combinedSpeed >? stopped;
			correction = vecFromBitsFree(delta);
			register s128 squared __asm__("vf1") = vecSquareNew(correction);
			accSum2(squared);
			register float rate __asm__("$f15") = NtscPalSpeedPerSecAdjuster;
			register s128 unitScale __asm__("vf4") = savedUnit;
			rate *= cap;
			VU0_ASM("vmaddz.x %0, %1, %0z" : "+j"(squared) : "j"(unitScale));
			s128 sq = squared;
			qSqrt(sq);
			vec4 work[2];
			vecStore(work[0].v, sq);
			float limit = rate * initialAdjust;
			qWait();
			register float accel __asm__("$f14") = NtscPalAccelAdjuster;
			register s128 initialLength __asm__("vf1") = qRead();
			register float gainRate __asm__("$f13") = 0.03f;
			float result = vecLowFloat(vecToGpr(initialLength));
			register float dampRate __asm__("$f1") = 0.3f;
			float distance = -result;
			zero = 0.f;
			gainRate = accel * gainRate;
			accel *= dampRate;
			register float adjust __asm__("$f2") = h->heroSpeedAdjuster;
			vecStore(work[1].v, initialLength);
			float gain = gainRate * adjust;
			register float damp __asm__("$f14") = accel * adjust;
			AccelDelt(distance, zero, h->grind.centeringSpeed, gain, damp, limit);
			s128 axis;
			VU0_OP("vmaxw.xyzw %0, vf0, vf0w" : "=j"(axis));
			register s128 lengthSq __asm__("vf1") = vecSum3(axis, vecSquareFree(correction));
			qSqrt(lengthSq);
			vecStore(work[0].v, lengthSq);
			qWait();
			register float centerRate __asm__("$f1") = h->grind.centeringSpeed;
			register s128 len __asm__("vf1") = qRead();
			float length = vecLowFloat(vecToGpr(len));
			vecStore(work[1].v, len);
			h->grind.centeringSpeed = centerRate <? length;
			s128 position;
			if (h->grind.centeringSpeed < length) {
				register s128 source __asm__("vf4") = vecFromBits(delta);
				s32 speedBits;
				FLOAT_BITS_ORDERED(speedBits, h->grind.centeringSpeed);
				register s128 input __asm__("vf3") = vecCopy(source);
				register s128 magnitude __asm__("vf2") = vecFromBits(speedBits);
				s128 square = vecSquareNew(input);
				s128 unit = savedUnit;
				accSum2(square);
				s128 sq = accAddZSelf(square, unit);
				qRsqrt(magnitude, sq);
				s32 valid = vecBits(sq);
				s128 &result = work[0].v;
				result = sq;
				register s128 scaled __asm__("vf3") = valid ? qWaitScale3(source) : vecZero3();
				correction = scaled;
				position = h->pos.v;
			} else {
				position = h->pos.v;
			}
			s128 pos = vecAdd3Free(position, correction);
			float railZ = ((vec4f *)&h->grind.closestPoint)->z;
			s32 below = 0;
			register s128 bits __asm__("$4");
			VU0_ASM("qmfc2.ni %0, %1" : "=r"(bits) : "j"(pos));
			register s128 upper __asm__("$2") = wordsZFirst(bits);
			h->pos.v = pos;
			if (vecLowFloat(upper) < railZ && h->ground.dist < 1.f)
				below = 1;
			if ((u8)below) {
				register s32 height __asm__("$5");
				float railHeight = ((vec4f *)&h->grind.closestPoint)->z;
				register s128 current __asm__("vf1");
				VU0_ASM("lqc2 %0, %1" : "=j"(current) : "m"(h->pos.v));
				FLOAT_BITS_ORDERED(height, railHeight);
				h->pos.v = vecMaxZ(current, vecFromBitsV0Free(height));
			}
		}
		if (h->state == HERO_STATE_GRIND_ATTACK && h->timers.state < 20) {
			float attackUnit = 1.f;
			float angle = FastAddRots(h->grind.ang, MB_randRange2(0.34906584f, 0.61086524f));
			vec4 vel, pos;
			register s32 angleBits __asm__("$6");
			FLOAT_BITS_ORDERED(angleBits, angle);
			register s128 zw __asm__("$3") = wordsMergeLowNew(fastZeroOrdered(), fastZeroOrdered());
			register s128 radians __asm__("vf15") = vecFromBits(angleBits);
			register s128 zeroBits __asm__("$0");
			register s128 momentum __asm__("vf1") = vecFromBits(zeroBits);
			register s128 pair __asm__("$6");
			BEHAVIOR_SIN_COS(pair, radians);
			MobyInstance *source = h->pMoby;
			s128 cosineBits = wordsYzx(pair);
			register float sine __asm__("$f0") = vecLowFloatOrdered(pair);
			register float cosine __asm__("$f1") = vecLowFloatOrdered(cosineBits);
			register s32 x __asm__("$8");
			FLOAT_BITS_ORDERED(x, sine);
			register s32 y __asm__("$9");
			FLOAT_BITS_ORDERED(y, cosine);
			collDamIn_t hit;
			collDamIn_t *damage = &hit;
			s128 xy = wordsMergeLowNew(x, y);
			register collDamIn_t *arg __asm__("$4") = damage;
			register s128 packed __asm__("$3");
			MMI_ASM("pcpyld %0, %1, %2" : "=r"(packed) : "r"(zw), "r"(xy));
			register s32 flags __asm__("$6") = 0x800;
			register s128 direction __asm__("vf2") = vecFromBits(packed);
			float trig[2];
			register float strength __asm__("$f12") = attackUnit;
			VU0_ASM("vmove.xyz %0, %1" : "+j"(momentum) : "j"(direction));
			trig[0] = sine;
			vel.v = vecToGpr(momentum);
			*(trig + 1) = cosine;
			SetCollDamIn(*arg, source, flags, strength, vel);
			s128 origin = vecLoadFree(h->pos.v);
			register float lift __asm__("$2") = 0.6f;
			register MobyInstance *hitMoby __asm__("$6") = h->pMoby;
			register s128 elevation __asm__("vf3");
			VU0_ASM("qmtc2.ni %1, %0" : "=j"(elevation) : "r"(lift));
			register float radius __asm__("$f12") = attackUnit;
			register collDamIn_t *hitDamage __asm__("$7") = damage;
			vecStore(pos.v, origin);
			pos.v = vecAddZFree(origin, elevation);
			CollMobysSphere_Fix(&pos, radius, 0x1000, hitMoby, hitDamage);
		}
	} break;
	case HERO_STATE_SLOPESLIDE: {
		*(volatile float *)&h->turn.ideal = h->ground.angz;
		*(volatile float *)&h->thrust.ideal = NtscPalSpeedPerSecAdjuster * 5.5f * h->heroSpeedAdjuster;
		JumpTranslation(h, NtscPalAccelPerSecAdjuster * 25.f * h->heroSpeedAdjuster);
		gravityHero = h;
		gravityMotion = &h->move.behavior;
		register float rate __asm__("$f1") = 18.f;
		gravity = static_cast<volatile float &>(NtscPalAccelPerSecAdjuster) * rate;
		gravityScale = static_cast<volatile float &>(h->heroSpeedAdjuster);
		gravitySource = &h->move.actualFromBehaviorGrav;
		goto addStateGravity;
	} break;
	case HERO_STATE_FALL:
	case HERO_STATE_SWING_FALL: {
		if (h->state == HERO_STATE_SWING_FALL) {
			float target = h->ground.dist > 4.f ? 0.43633232f : 0.f;
			float accel = 0.02f;
			float damp = 0.3f;
			float scale = NtscPalSpeedPerSecAdjuster;
			float speed = 2.6179938f;
			vec4f rot;
			(vec4 &)rot = (vec4 &)h->rot;
			AccelDeltAng(rot.y, target, h->rotSpeed.y,
			             NtscPalAccelAdjuster * accel * h->heroSpeedAdjuster,
			             NtscPalAccelAdjuster * damp * h->heroSpeedAdjuster,
			             scale * speed * h->heroSpeedAdjuster, 0);
			register float adjust __asm__("$f13") = NtscPalAccelAdjuster;
			float secondScale = NtscPalSpeedPerSecAdjuster;
			damp = adjust * damp;
			float multiplier = h->heroSpeedAdjuster;
			adjust *= accel;
			AccelDeltAng(rot.x, 0.f, h->rotSpeed.x, adjust * multiplier,
			             damp * multiplier,
			             secondScale * speed * multiplier, 0);
			RotateAroundCG(h, h->rotSpeed.x, h->rotSpeed.y, 0.f);
			if (h->ground.dist > 1.f)
				h->subState = 1;
		}
		GetIdealThrustForWalk(h);
		if (!h->timers.noInput)
			JumpTurnTrans(h);
		SetBankTwistSway(h);
		float force = h->fall.gravity;
		fallMotion = &h->move.behavior;
		AddGravity(h, *fallMotion, *fallMotion, force);
		fallSpeed = RelativeZComponent(h, *fallMotion);
		maxFallSpeed = 50.f;
		fallScale = NtscPalSpeedPerSecAdjuster;
		goto limitFallSpeed;
	} break;
	case HERO_STATE_DEATH_FALL: {
		if (h->subState != 8) {
			h->gadgetsOff = 1;
			Delt(h->fall.xRotSpeed, h->fall.xRotSpeedIdeal,
			     NtscPalAccelPerSecAdjuster * 8.726646f * h->heroSpeedAdjuster);
			Delt(h->fall.yRotSpeed, h->fall.yRotSpeedIdeal,
			     NtscPalAccelPerSecAdjuster * 8.726646f * h->heroSpeedAdjuster);
			RotateAroundCG(h, h->fall.xRotSpeed, h->fall.yRotSpeed, 0.f);
			s128 sq = vecSum2(vecSquare(vecLoad(h->move.behavior.v)));
			qSqrt(sq);
			volatile vec4 work[2];
			work[0].v = sq;
			register s128 len __asm__("vf1") = qWaitRead();
			float damping = 0.9f;
			float length = vecLowFloat(vecToGpr(len));
			work[1].v = len;
			fallMotion = &h->move.behavior;
			s128 limited = VecLimitLen2(h->move.behavior.v, length * damping);
			float force = h->fall.gravity;
			h->move.behavior.v = limited;
			AddGravity(h, h->move.behavior, h->move.behavior, force);
			fallSpeed = RelativeZComponent(h, *fallMotion);
			maxFallSpeed = 50.f;
			fallScale = NtscPalSpeedPerSecAdjuster;
			goto limitFallSpeed;
		}
	} break;
	case HERO_STATE_GET_HIT:
	case HERO_STATE_ELECTRIC_GET_HIT: {
		register vec4 *input __asm__("$5") = &h->move.behavior;
		vec4 *motion = input;
		float vel = RelativeXYComponent(h, *input);
		float decay = NtscPalAccelPerSecAdjuster * 4.f * h->heroSpeedAdjuster;
		if (!h->ground.offGood && h->timers.state > 10)
			decay = NtscPalAccelPerSecAdjuster * 10.f * h->heroSpeedAdjuster;
		vel = (vel - decay) >? 0.f;
		if (h->hotspots.magnetic)
			EdgeStop(h, 3.7f, 0.f, 0.35f);
		ScaleRelativeXY(h, *motion, *motion, vel);
		AddGravity(h, *motion, *motion, 0.004f);
	} break;
	case HERO_STATE_GET_FLATTENED: {
		h->move.behavior.v = 0;
	} break;
	case HERO_STATE_WALK_TO_POS: {
		s128 pos = vecLoad(h->pos.v);
		correction = vecSub3(h->walkToPos.idealPos.v, pos);
		register s128 xy __asm__("$3") = vecToGpr(correction);
		register s128 y __asm__("$2");
		MMI_ASM("prot3w %0,%1" : "=r"(y) : "r"(xy));
		register float dy __asm__("$f13") = vecLowFloatOrdered(y);
		register float dx __asm__("$f12") = vecLowFloat(xy);
		h->turn.ideal = FastArcTan(dx, dy);
		register float dist __asm__("$f20");
		if (static_cast<volatile s32 &>(SphericalWorld)) {
			s128 square = vecSquare(correction);
			register s128 sq __asm__("vf1") = vecSum3(vecOne(), square);
			qSqrt(sq);
			vec4 work[2];
			work[0].v = sq;
			s128 len = qWaitRead();
			dist = vecLowFloatOrdered(vecToGpr(len));
			s128 &result = work[1].v;
			result = len;
		} else {
			s128 sq = vecSum2(vecSquare(correction));
			qSqrt(sq);
			volatile vec4 work[2];
			work[0].v = sq;
			register s128 len __asm__("vf1") = qWaitRead();
			work[1].v = len;
			dist = vecLowFloat(vecToGpr(len));
		}
		if (dist > 0.3f) {
			register float baseSpeed __asm__("$f0");
			register float speedScale __asm__("$f2");
			if (SphericalWorld) {
				register float modifier __asm__("$f3") = h->movementSpeedModifier;
				float *speed = PlayerWalkSpeedTable[0];
				float threshold = speed[3] * modifier;
				h->stickStrength = 1.f;
				h->turn.idealVec = *(vec4 *)&h->walkToPos.idealRot;
				h->thrust.ideal = dist;
				if (dist < threshold) {
					speedScale = static_cast<volatile float &>(NtscPalSpeedPerSecAdjuster);
					baseSpeed = static_cast<volatile float &>(speed[2]) * modifier;
				} else {
					speedScale = NtscPalSpeedPerSecAdjuster;
					baseSpeed = PlayerWalkSpeedTable[1][2] * modifier;
				}
			} else {
				register s128 xy __asm__("$4");
				VU0_OP("qmfc2.ni %0,%1" : "=r"(xy) : "j"(correction));
				h->stickStrength = 1.f;
				h->turn.ideal = FastArcTan(vecXFloat(xy), vecYFloat(xy));
				float modifier = h->movementSpeedModifier;
				float *speed = PlayerWalkSpeedTable[0];
				if (dist < speed[3] * modifier) {
					h->thrust.ideal = dist;
					baseSpeed = speed[2];
				} else {
					h->thrust.ideal = dist;
					baseSpeed = PlayerWalkSpeedTable[1][2];
				}
				baseSpeed *= modifier;
				speedScale = NtscPalSpeedPerSecAdjuster;
			}
			h->thrust.ideal = baseSpeed * speedScale * h->heroSpeedAdjuster;
		} else {
			if (SphericalWorld) {
				h->stickStrength = 1.f;
				h->turn.idealVec = *(vec4 *)&h->walkToPos.idealRot;
			} else {
				register float strength __asm__("$f1") = 1.f;
				h->turn.ideal = ((volatile vec4f *)&h->walkToPos.idealPos)->w;
				h->stickStrength = strength;
			}
			h->thrust.ideal = 0.f;
		}
		Turn(h, NtscPalAccelAdjuster * 0.03f * h->heroSpeedAdjuster, NtscPalAccelAdjuster * 0.3f * h->heroSpeedAdjuster,
		     NtscPalSpeedPerSecAdjuster * 7.8539815f * h->heroSpeedAdjuster, 0);
		SetBankTwistSway(h);
		ThrustModeAccel(h, NtscPalAccelPerSecAdjuster * 37.f * h->heroSpeedAdjuster,
		                NtscPalAccelPerSecAdjuster * 30.f * h->heroSpeedAdjuster);
		if (SphericalWorld)
			ThrustToMotion(h, h->turn.idealVec);
		else
			ThrustToMotion(h, 99999.f);
		KneeBumpMotion(h, 0);
		if (h->ground.offGood) {
			AddGravity(h, h->move.behavior, h->move.actual, NtscPalAccelPerSecAdjuster * 25.f * h->heroSpeedAdjuster);
			WallSloopMotion(h);
		} else
			AddGravity(h, h->move.behavior, h->move.behavior, NtscPalAccelPerSecAdjuster * 54.f * h->heroSpeedAdjuster);
		vec4 center = h->cg;
		s32 count = CollMobysSphere_Fix(&center, h->coll.radius + 0.2f, 0, h->pMoby, 0);
		if (count <= 0)
			break;
		MobyInstance **list = CollMobyList;
		register vec4 *zero __asm__("$18") = &ZeroVec;
		for (s32 remaining = count; remaining; --remaining, ++list) {
			MobyInstance *m = *list;
			if (m && m->oClass == 0xcb)
				CollDamageMobyDirect(m, h->pMoby, 0x800, 100.f, h->cg.v, zero->v);
		}
	} break;
	case HERO_STATE_SKID_TO_POS: {
		s128 pos = vecLoad(h->pos.v);
		s128 unit = vecOne();
		s128 goal = vecLoad(h->walkToPos.idealPos.v);
		s128 taper = vecLoad(h->move.taper.v);
		s128 delta = vecSub3(goal, pos);
		s128 product = vecMul4(delta, taper);
		float zeroSpeed = 0.f;
		register s128 dot __asm__("vf3") = vecSum3(unit, product);
		float projection = vecLowFloat(vecToGpr(dot));
		vec4 work[2];
		s128 &result = work[0].v;
		result = dot;
		if (projection < zeroSpeed)
			vecStoreZeroAsm(h->move.taper.v);
		vec4 *motion = &h->move.behavior;
		vecStoreZero(motion->v);
		float decel = 27.f;
		ApplyTaper(h, NtscPalAccelPerSecAdjuster * decel * h->heroSpeedAdjuster);
		KneeBumpMotion(h, 0);
		if (h->ground.offGood) {
			AddGravity(h, *motion, h->move.actual, NtscPalAccelPerSecAdjuster * 25.f * h->heroSpeedAdjuster);
			WallSloopMotion(h);
		} else {
			gravityHero = h;
			gravityMotion = &h->move.behavior;
			gravity = NtscPalAccelPerSecAdjuster;
			register float factor __asm__("$f1") = 54.f;
			gravity *= factor;
			gravityScale = h->heroSpeedAdjuster;
			gravitySource = motion;
			goto addStateGravity;
		}
	} break;
	case HERO_STATE_IDLE_TO_POS: {
		vecStoreZero(h->move.behavior.v);
		if (h->walkToPos.walkToTeleport) {
			if (h->walkToPos.teleportWaitTime > 0) {
				if (h->timers.state == 1)
					sound_MobyPlay(0, 0, h->pMoby, 0x10c3);
				if (g_gameType == 1)
					h->timers.invincibilityTimer = 2;
				Delt(h->mtxFxScale.x, 0.f, NtscPalSpeedPerSecAdjuster * 8.f * h->heroSpeedAdjuster);
				Delt(h->mtxFxScale.y, 0.f, NtscPalSpeedPerSecAdjuster * 8.f * h->heroSpeedAdjuster);
				Delt(h->mtxFxScale.z, 2.f, NtscPalSpeedPerSecAdjuster * 8.f * h->heroSpeedAdjuster);
				h->mtxFxActive = 1;
				--h->walkToPos.teleportWaitTime;
			}
			if (h->walkToPos.walkToTeleport && !h->walkToPos.teleportWaitTime) {
				MobyInstance *source = h->pMoby;
				register s32 bits __asm__("$3") = fastZero();
				const s32 clear = 0;
				__builtin_memcpy(&h->mtxFxScale.x, &clear, sizeof(clear));
				s128 unit = vecOne();
				__builtin_memcpy(&h->mtxFxScale.y, &clear, sizeof(clear));
				vec4 dest;
				s128 delta = vecLoad(h->walkToPos.idealPos.v);
				s128 origin = vecLoad(source->pos.v);
				delta = vecSub3Free(delta, origin);
				register s128 zero __asm__("vf1");
				VU0_OP("qmtc2.ni %1, %0" : "=j"(zero) : "r"(bits));
				register s32 magnitudeBits __asm__("$2");
				FLOAT_BITS_ORDERED(magnitudeBits, .3f);
				register s128 flat __asm__("vf4") = vecCopy(delta);
				s128 magnitude = vecFromBits(magnitudeBits);
				flat = vecSetZ(flat, zero);
				vecStore(dest.v, delta);
				register s128 direction __asm__("vf7") = vecCopy(flat);
				dest.v = flat;
				register s128 input __asm__("vf6");
				VU0_ASM("vmove.xyzw %0, %1" : "=j"(input) : "j"(direction));
				s128 square = vecSquareNew(input);
				register s128 sq __asm__("vf3") = vecSum3(unit, square);
				qRsqrt(magnitude, sq);
				s32 valid = vecBits(sq);
				vec4 work[2];
				s128 &result = work[0].v;
				result = sq;
				register s128 step __asm__("vf6") = valid ? qWaitScale3(direction) : vecZero3();
				MobyInstance *target = h->walkToPos.pTeleTarget;
				u64 liftBits = 0x3e4ccccd;
				s128 targetPos = target->pos.v;
				s128 startPos = dest.v;
				s128 offset = vecAdd3Free(startPos, targetPos);
				dest.v = offset;
				s128 lift = vecFromBitsFree(liftBits);
				dest.v = vecAddZFree(offset, lift);
				stride.v = step;
				if (CollMobysSphere_Fix(&dest, 0.5f, 1, target, 0)) {
					for (s32 i = 0; i < 8; i++) {
						dest.v = vecAdd3Free(dest.v, stride.v);
						if (!CollMobysSphere_Fix(&dest, 0.5f, 1, h->walkToPos.pTeleTarget, 0))
							break;
					}
				}
				h->walkToPos.walkToTeleport = 0;
				Warp(h, dest, h->walkToPos.pTeleTarget->rot, 0, 1, 1, false, true);
				sound_MobyPlay(1, 0, h->pMoby, 0x10c3);
				if (g_gameType == 1)
					h->timers.invincibilityTimer = 60;
			}
		}
	} break;
	case HERO_STATE_PULLSHOT_ATTACH:
	case HERO_STATE_PULLSHOT_PULL: {
		EdgeStop(h, 3.7f, 0.f, 0.35f);
		*(volatile float *)&h->thrust.ideal = 0.f;
		float rate = NtscPalAccelPerSecAdjuster * 17.7f * h->heroSpeedAdjuster;
		ThrustModeAccel(h, rate, rate);
		vec4 *motion = &h->move.behavior;
		vecStoreZero(motion->v);
		ApplyTaper(h, NtscPalAccelPerSecAdjuster * 17.7f * h->heroSpeedAdjuster);
		if (h->ground.offGood) {
			AddGravity(h, *motion, h->move.actualFromBehavior,
			           NtscPalAccelPerSecAdjuster * 22.f * h->heroSpeedAdjuster);
			WallSloopMotion(h);
		} else
			AddGravity(h, *motion, *motion, NtscPalAccelPerSecAdjuster * 54.f * h->heroSpeedAdjuster);
		MobyInstance *target = h->pullShot.pTarget;
		if (target) {
			h->turn.ideal = FastArcTan(vecXFloat(target->pos.v) - vecXFloat(pMoby->pos.v),
			                           vecYFloat(target->pos.v) - vecYFloat(pMoby->pos.v));
			register float gain __asm__("$f12") = .02f;
			Turn(h, NtscPalAccelAdjuster * gain * h->heroSpeedAdjuster,
			     NtscPalAccelAdjuster * .15f * h->heroSpeedAdjuster,
			     static_cast<volatile float &>(NtscPalSpeedPerSecAdjuster) * 6.2831855f * h->heroSpeedAdjuster, 0);
		}
	} break;
	case HERO_STATE_GRAPPLE_SHOOT: {
		EdgeStop(h, 3.7f, 0.f, 0.35f);
		static_cast<volatile float &>(h->thrust.ideal) = 0.f;
		float rate = NtscPalAccelPerSecAdjuster * 17.7f * h->heroSpeedAdjuster;
		ThrustModeAccel(h, rate, rate);
		vec4 *motion = &h->move.behavior;
		vecStoreZero(motion->v);
		ApplyTaper(h, NtscPalAccelPerSecAdjuster * 17.7f * h->heroSpeedAdjuster);
		if (h->ground.offGood) {
			AddGravity(h, *motion, h->move.actualFromBehavior,
			           NtscPalAccelPerSecAdjuster * 22.f * h->heroSpeedAdjuster);
			WallSloopMotion(h);
		} else
			AddGravity(h, *motion, *motion, NtscPalAccelPerSecAdjuster * 54.f * h->heroSpeedAdjuster);
		MobyInstance *target = h->grapple.pTarget;
		if (target) {
			h->turn.ideal = FastArcTan(vecXFloat(target->pos.v) - vecXFloat(pMoby->pos.v),
			                           vecYFloat(target->pos.v) - vecYFloat(pMoby->pos.v));
			register float gain __asm__("$f12") = .02f;
			Turn(h, NtscPalAccelAdjuster * gain * h->heroSpeedAdjuster,
			     NtscPalAccelAdjuster * .15f * h->heroSpeedAdjuster,
			     static_cast<volatile float &>(NtscPalSpeedPerSecAdjuster) * 6.2831855f * h->heroSpeedAdjuster, 0);
		}
	} break;
	case HERO_STATE_GRAPPLE_PULL: {
		register MobyInstance *targetMoby __asm__("$2") = h->grapple.pTarget;
		register s128 destValue __asm__("$2") = targetMoby->pos.v;
		vectorScratch.v = destValue;
		register s128 distanceUnit __asm__("vf2") = vecOneFree();
		register s128 dst __asm__("vf4");
		VU0_OP("qmtc2.ni %1, %0" : "=j"(dst) : "r"(vectorScratch.v));
		float pullSpeed;
		float stopped;
		union {
			vec4 work[2];
			volatile float trig[2];
		};
		{
			s128 distanceSq = vecSum3(distanceUnit, vecSquare(vecSub3(h->pos.v, dst)));
			qSqrt(distanceSq);
			static_cast<volatile s128 &>(work[0].v) = distanceSq;
			qWait();
			pullSpeed = h->grapple.speed;
			register s128 len __asm__("vf1") = qRead();
			stopped = 0.f;
			register s128 pullUnit __asm__("vf5") = vecOneFree();
			register float timeout __asm__("$f1") = 60.f;
			float distance = vecLowFloatOrdered(vecToGpr(len));
			grappleUnit = pullUnit;
			static_cast<volatile s128 &>(work[1].v) = len;
			h->grapple.timeToTarget = timeout;
			h->grapple.distToTarget = distance;
		}
		if (pullSpeed > stopped)
			h->grapple.timeToTarget = h->grapple.distToTarget / h->move.speed;
		if (!h->subState) {
			Delt(h->grapple.speed, NtscPalSpeedPerSecAdjuster * 27.f * h->heroSpeedAdjuster,
			     NtscPalAccelPerSecAdjuster * 80.f * h->heroSpeedAdjuster);
			float angle = FastArcTan(vecXFloat(h->grapple.pTarget->pos.v) - vecXFloat(pMoby->pos.v),
			                         vecYFloat(h->grapple.pTarget->pos.v) - vecYFloat(pMoby->pos.v));
			if (h->track.pMoby && FastDiffRots(h->rot.z, angle) > 1.5707964f)
				angle = FastAddRots(angle, 3.1415927f);
			h->turn.ideal = angle;
			register float gain __asm__("$f12") = 0.03f;
			Turn(h, NtscPalAccelAdjuster * gain * h->heroSpeedAdjuster,
			     NtscPalAccelAdjuster * 0.15f * h->heroSpeedAdjuster,
			     *(volatile float *)&NtscPalSpeedPerSecAdjuster * 7.330383f * h->heroSpeedAdjuster, 0);
		} else if (h->subState == 1)
			Delt(h->grapple.speed, stopped, NtscPalAccelPerSecAdjuster * 42.f * h->heroSpeedAdjuster);
		float t0, t1;
		if (SolveQuad(-(NtscPalAccelPerSecAdjuster * 42.f * h->heroSpeedAdjuster) * 0.5f, h->grapple.speed,
		              -(h->grapple.distToTarget - 1.9f), t0, t1) > 0 &&
		    t0 > 0.f) {
			h->grapple.timeToTarget = t0;
			h->subState = 1;
		}
		h->timers.noExternalRot = 3;
		if (h->grapple.timeToTarget < 20.f)
			h->grapple.straightenOut = 1;
		if (h->grapple.straightenOut)
			DeltAng(h->rot.y, 0.f, NtscPalSpeedPerSecAdjuster * 3.8397243f * h->heroSpeedAdjuster, 0);
		else {
			register s128 delta __asm__("vf1") = vecLoad(h->pos.v);
			register s128 destination __asm__("vf6") = vecLoad(vectorScratch.v);
			VU0_ASM("vsub.xyz %0,%0,%1" : "+j"(delta) : "j"(destination));
			s128 sq = vecSum2(vecSquare(delta));
			qSqrt(sq);
			work[0].v = sq;
			qWait();
			float destZ = ((vec4f *)&vectorScratch)->z;
			float heroZ = ((vec4f *)&h->pos)->z;
			register float rise __asm__("$f13") = destZ - heroZ;
			s128 len = qRead();
			float result = vecLowFloatOrdered(vecToGpr(len));
			s128 &length = work[1].v;
			length = len;
			float angle = FastArcTan(result, rise);
			float target = FastAddRots(-angle, 1.5707964f);
			DeltAng(h->rot.y, target, NtscPalSpeedPerSecAdjuster * 6.4577184f * h->heroSpeedAdjuster, 0);
		}
		float angle = FastAddRots(h->rot.z, -1.5707964f);
		s32 angleBits;
		FLOAT_BITS_ORDERED(angleBits, angle);
		register s32 pad1 __asm__("$4") = fastZeroOrdered();
		register s32 pad2 __asm__("$2") = fastZeroOrdered();
		register s128 zw __asm__("$3");
		MMI_ASM("pextlw %0,%1,%2" : "=r"(zw) : "r"(pad1), "r"(pad2));
		register s128 radians __asm__("vf15") = vecFromBits(angleBits);
		register float speed __asm__("$f1") = -0.57f;
		register s128 pair __asm__("$5");
		BEHAVIOR_SIN_COS(pair, radians);
		MobyInstance *target = h->grapple.pTarget;
		register float sine __asm__("$f2") = vecLowFloatOrdered(pair);
		s128 cosineBits = wordsYzx(pair);
		float sx = sine * speed;
		register float cosine __asm__("$f3") = vecLowFloatOrdered(cosineBits);
		float cy = cosine * speed;
		register s32 x __asm__("$7");
		trig[0] = sine;
		trig[1] = cosine;
		FLOAT_BITS_REG(x, sx);
		register s32 y __asm__("$8");
		FLOAT_BITS_REG(y, cy);
		register s128 xy __asm__("$2");
		MMI_ASM("pextlw %0, %1, %2" : "=r"(xy) : "r"(x), "r"(y));
		s128 blank = vecZero3Free();
		MMI_ASM("pcpyld %0, %0, %1" : "+r"(zw) : "r"(xy));
		register s128 position __asm__("vf1");
		VU0_ASM("lqc2 %0, %1" : "=j"(position) : "m"(h->pos.v));
		s128 offset = vecFromBitsFree(zw);
		float speedValue = h->grapple.speed;
		s128 displacement = vecCopyXyzFree(blank, offset);
		s128 goal = vecLoad(target->pos.v);
		s128 base = vecAdd3(displacement, position);
		register s128 pull __asm__("vf4") = vecSub3Free(goal, base);
		s32 speedBits;
		FLOAT_BITS_REG(speedBits, speedValue);
		register s128 unit __asm__("vf5") = grappleUnit;
		s128 input = vecCopy(pull);
		register s128 magnitude __asm__("vf2") = vecFromBitsFree(speedBits);
		register s128 square __asm__("vf1") = vecSquareNewFree(input);
		s128 sq = vecSum3Self(square, unit);
		qRsqrt(magnitude, sq);
		s32 valid = vecBits(sq);
		s128 &result = work[0].v;
		result = sq;
		register s128 scaled __asm__("vf3") = valid ? qWaitScale3(pull) : vecZero3();
		h->move.behavior.v = scaled;
		if (h->grapple.timeToTarget < 30.f) {
			register s32 gravityBits __asm__("$3");
			FLOAT_BITS_ORDERED(gravityBits, NtscPalAccelPerSecAdjuster * 29.f * h->heroSpeedAdjuster *
			                               (30.f - h->grapple.timeToTarget));
			h->move.behavior.v = vecSubZ(h->move.behavior.v, vecFromBitsV0Free(gravityBits));
		}
	} break;
	case HERO_STATE_GRAPPLE_PULL_VEHICLE: {
		Delt(h->grapple.cableLen, h->grapple.idealCableLen, NtscPalSpeedPerSecAdjuster * 10.f * h->heroSpeedAdjuster);
		register s128 actual __asm__("vf1") = vecLoad(h->move.actual.v);
		s128 drag = vecFromBits(0x3f666666); // 0.9f
		register float gravityRate __asm__("$f2") = 15.f;
		float speedScale = h->heroSpeedAdjuster;
		register s128 motion __asm__("vf2");
		VU0_ASM("vmove.xyzw %0, %1" : "=j"(motion) : "j"(actual));
		MobyInstance *vehicle = h->grapple.pTarget;
		motion = vecScale3(motion, drag);
		register s128 pos __asm__("vf1");
		VU0_OP("lqc2 %0, %1" : "=j"(pos) : "m"(h->pos.v));
		vecStore(h->move.behavior.v, motion);
		s128 one = vecOne();
		register s32 gravityBits __asm__("$4");
		FLOAT_BITS_ORDERED(gravityBits, NtscPalAccelPerSecAdjuster * gravityRate * speedScale);
		h->move.behavior.v = vecSubZ(motion, vecFromBitsV0Free(gravityBits));
		register s128 target __asm__("vf7") = vecLoad(vehicle->pos.v);
		s128 delta = vecSub3(pos, target);
		s128 deltaSq = vecSquare(delta);
		accSum2(deltaSq);
		s128 anchor = vecCopy(target);
		register s128 distanceSq __asm__("vf3") = accAddZ(one, deltaSq);
		qSqrt(distanceSq);
		vec4 work[2];
		work[0].v = distanceSq;
		qWait();
		s128 motionNow = vecLoadFree(h->move.behavior.v);
		register s128 distance __asm__("vf4") = qRead();
		s128 heroPos = vecLoad(h->pos.v);
		s128 unitCable = vecOne();
		float cableLength = h->grapple.cableLen;
		register s128 radial __asm__("vf6") =
		    vecSub3Free(vecAdd3Free(heroPos, motionNow), anchor);
		s32 lenBits;
		FLOAT_BITS_ORDERED(lenBits, cableLength);
		s128 square = vecSquare(radial);
		register s128 length __asm__("vf3") = vecFromBits(lenBits);
		accSum2(square);
		union {
			s32 bits;
			float value;
		} result;
		result.bits = vecBits(distance);
		register s128 sq __asm__("vf2") = accAddZ(unitCable, square);
		h->grapple.distToTarget = result.value;
		// Keep both operations on one line to avoid an extra assembler delay nop.
		register s128 direction __asm__("vf5") = radial; VU0_ASM("vrsqrt Q, %0x, %1x" : : "j"(length), "j"(sq));
		s32 valid = vecBits(sq);
		work[1].v = distance;
		s128 &magnitude = work[0].v;
		magnitude = sq;
		s128 cable = valid ? qWaitScale3(direction) : vecClear3Free(radial);
		h->move.behavior.v = vecSub3(vecAdd3(target, cable), h->pos.v);
	} break;
	case HERO_STATE_SWING: {
		DoBehavior_Swing(h);
	} break;
	case HERO_STATE_JUMP_ATTACK: {
		DoBehavior_JumpAttack(h);
	} break;
	case HERO_STATE_THROW_ATTACK:
	case HERO_STATE_THROW_SHURIKEN: {
		h->thrust.ideal = 0.f;
		if (h->anim.interping || h->anim.mayaFrm < PlayerAttackDefs[h->attack.id].etcTransFrm)
			h->gadgets[0].unEquipTimer = 2;
		s32 fromLook = 0;
		if ((h->previousState == HERO_STATE_LOOK && h->previousStateTimer > 20) || h->lookAndThrowWrench)
			fromLook = 1;
		if (!fromLook) {
			if (h->attack.rotSet || h->attack.pMoby) {
				float diff, angle;
				s32 turn = 0;
				if (h->gravityType) {
					diff = ZRotDiffSpherical(h, h->attack.idealVec, 0);
					angle = ZRotDiffSpherical(h, h->attack.idealVec, 1);
				} else {
					diff = FastSubRots(h->attack.rot, h->rot.z);
					angle = SubRots(h->attack.rot, h->rot.z, 1);
				}
				if (angle < 4.363323f)
					turn = 1;
				if (diff > 0.f)
					h->anim.speed = 1.f / (angle + 1.f);
				h->turn.ideal = h->attack.rot;
				h->turn.idealVec = h->attack.idealVec;
				if (turn)
					Turn(h, NtscPalAccelAdjuster * 0.057f * h->heroSpeedAdjuster,
					     NtscPalAccelAdjuster * 0.2f * h->heroSpeedAdjuster,
					     NtscPalSpeedPerSecAdjuster * 16.929693f * h->heroSpeedAdjuster, 1);
				else
					Turn(h, NtscPalAccelAdjuster * 0.057f * h->heroSpeedAdjuster,
					     NtscPalAccelAdjuster * 0.2f * h->heroSpeedAdjuster,
					     NtscPalSpeedPerSecAdjuster * 16.929693f * h->heroSpeedAdjuster, 0);
			} else {
				register s32 canAim __asm__("$3") = 1;
				if ((h->state == HERO_STATE_THROW_SHURIKEN && h->timers.state >= 12) ||
				    (!h->anim.interping && h->anim.mayaFrm > 6.f))
					canAim = 0;
				if (canAim && h->state == HERO_STATE_THROW_ATTACK)
					SetAttackRot(h, 14.f, 0.5235988f, 0.7853982f);
			}
		}
		if ((!h->anim.interping || h->lookAndThrowWrench) && h->pMoby->animSeqId == 45 &&
		    MayaFrameTrigger(h, h->lookAndThrowWrench ? 32.f : 33.f) && h->state == HERO_STATE_THROW_ATTACK)
			ThrowWrench(h);
		ThrustModeAccel(h, NtscPalAccelPerSecAdjuster * 37.f * h->heroSpeedAdjuster,
		                NtscPalAccelPerSecAdjuster * 28.f * h->heroSpeedAdjuster);
		ThrustToMotion(h, 99999.f);
		if (h->ground.offGood) {
			gravityHero = h;
			gravityMotion = &h->move.behavior;
			register float accel __asm__("$f12") = NtscPalAccelPerSecAdjuster;
			gravity = accel * 25.f;
			gravityScale = h->heroSpeedAdjuster;
			gravitySource = &gravityHero->move.actualFromBehaviorGrav;
			goto addStateGravity;
		}
		AddGravity(h, h->move.behavior, h->move.behavior, NtscPalAccelPerSecAdjuster * 54.f * h->heroSpeedAdjuster);
	} break;
	case HERO_STATE_LEDGE_GRAB:
	case HERO_STATE_LEDGE_IDLE: {
		s128 grabBits = h->ledge.idealGrabPos.v;
		register s128 wall __asm__("vf1") = vecLoad(h->ledge.idealWallPos.v);
		register s128 grab __asm__("vf2") = vecFromBits(grabBits);
		VU0_ASM("vsub.xyz %0, %0, %1" : "+j"(grab) : "j"(wall));
		s128 dir = vecToGpr(grab);
		h->turn.idealVec.v = dir;
		h->turn.ideal = FastArcTan(vecXFloat(dir), vecYFloat(dir));
		float turnAccel = static_cast<volatile float &>(NtscPalAccelAdjuster);
		Turn(h, turnAccel * 0.04f * h->heroSpeedAdjuster, turnAccel * 0.2f * h->heroSpeedAdjuster,
		     NtscPalSpeedPerSecAdjuster * 6.2831855f * h->heroSpeedAdjuster, 0);
		if (h->gravityType != 2)
			DeltAng(h->rot.y, 0.f, NtscPalSpeedPerSecAdjuster * 4.712389f * h->heroSpeedAdjuster, 0);
		s128 pos = vecLoad(h->pos.v);
		s128 delta = vecSub3(h->ledge.idealWallPos.v, pos);
		float limit = 4.f;
		h->move.behavior.v = delta;
		float scale = h->heroSpeedAdjuster;
		h->move.behavior.v = VecLimitLen3(vecToGpr(delta), NtscPalSpeedPerSecAdjuster * limit * scale);
		height = &h->ledge.camHeight;
		heightSpeed = 3.f;
		heightZ = ((vec4f *)&h->pos)->z;
		heightRate = NtscPalSpeedPerSecAdjuster;
		heightScale = h->heroSpeedAdjuster;
		goto trackHeight;
	} break;
	case HERO_STATE_LEDGE_TRAVERSE_LEFT:
	case HERO_STATE_LEDGE_TRAVERSE_RIGHT: {
		s128 grabPos = h->ledge.idealGrabPos.v;
		s128 wall = vecLoad(h->ledge.idealWallPos.v);
		register s128 grab __asm__("vf3") = vecFromBitsFree(grabPos);
		VU0_ASM("vsub.xyz %0, %0, %1" : "+j"(grab) : "j"(wall));
		s128 dir = vecToGpr(grab);
		h->turn.idealVec.v = dir;
		h->turn.ideal = FastArcTan(vecXFloat(dir), vecYFloat(dir));
		float accel = static_cast<volatile float &>(NtscPalAccelAdjuster);
		Turn(h, accel * 0.02f * h->heroSpeedAdjuster, accel * 0.2f * h->heroSpeedAdjuster,
		     NtscPalSpeedPerSecAdjuster * 4.712389f * h->heroSpeedAdjuster, 0);
		s32 left = HERO_STATE_LEDGE_TRAVERSE_LEFT;
		s128 wallPos = vecLoadFree(h->ledge.idealWallPos.v);
		s128 facing = vecSub3(vecLoad(h->ledge.idealGrabPos.v), wallPos);
		register s128 forward __asm__("vf3") = facing;
		vecStoreZero(h->move.behavior.v);
		s128 side = h->state == left
		    ? behaviorCross(forward, vecLoad(h->ground.gravity.v))
		    : behaviorCross(vecLoad(h->ground.gravity.v), facing);
		vec4 probe;
		register s128 square __asm__("vf1") = vecSquareNew(side);
		s32 magnitude;
		float distance = 0.2f;
		register s128 unit __asm__("vf2") = vecOne();
		FLOAT_BITS_REG(magnitude, distance);
		accSum2(square);
		register s128 factor __asm__("vf3") = vecFromBits(magnitude);
		register s128 sq __asm__("vf1") = accAddZSelf(square, unit);
		// Keep these operations together to preserve the single wait cycle before vrsqrt.
		ledgeUnit = unit; VU0_ASM("vrsqrt Q, %0x, %1x" : : "j"(factor), "j"(sq));
		s32 valid = vecBits(sq);
		s128 step = vecCopy(side);
		taperLengthSq.v = sq;
		if (valid) {
			qWait();
			step = qScale3(step);
		} else
			step = vecZero3();
		probe.v = vecAdd3Free(h->pos.v, step);
		HeroLedge next;
		if (UpdateLedge(h, h->pos, h->rot, 0) && UpdateLedge(h, probe, h->rot, &next)) {
			s128 pos = vecLoadFree(h->pos.v);
			s128 delta = vecSub3Free(next.idealWallPos.v, pos);
			float travel = ledgeTravel[(s32)h->anim.mayaFrm] * 1.5f;
			s128 direction;
			VU0_OP("vmove.xyzw %0, %1" : "=j"(direction) : "j"(delta));
			h->move.behavior.v = delta;
			s128 input;
			VU0_OP("vmove.xyzw %0, %1" : "=j"(input) : "j"(direction));
			s128 square = vecSquareNewFree(input);
			accSum2(square);
			s128 sq = accAddZSelf(square, ledgeUnit);
			s32 travelBits;
			FLOAT_BITS_ORDERED(travelBits, travel);
			s32 valid = vecBits(sq);
			register s128 magnitude __asm__("vf1") = vecFromBits(travelBits);
			behaviorStoreWork(sq);
			qRsqrt(magnitude, sq);
			register s128 scaled __asm__("vf3") = valid ? qWaitScale3(direction) : vecZero3();
			h->move.behavior.v = scaled;
		}
	} break;
	case HERO_STATE_JUMP_BOUNCE: {
		Delt(h->thrust.actual, 0.f, NtscPalAccelPerSecAdjuster * 24.f * h->heroSpeedAdjuster);
		if (SphericalWorld) {
			s128 direction = vecLoad(h->attack.bounceVec.v);
			s128 unit = vecOne();
			s32 thrustBits;
			FLOAT_BITS_ORDERED(thrustBits, h->thrust.actual);
			register s128 input __asm__("vf4");
			VU0_ASM("vmove.xyzw %0, %1" : "=j"(input) : "j"(direction));
			s128 magnitude = vecFromBits(thrustBits);
			s128 square = vecSquareNew(input);
			register s128 sq __asm__("vf1") = vecSum3(unit, square);
			qRsqrt(magnitude, sq);
			s32 valid = vecBits(sq);
			vec4 bounceLengthSq[1];
			s128 &value = bounceLengthSq[0].v;
			value = sq;
			register s128 motion __asm__("vf4") = valid ? qWaitScale3(direction) : vecZero3();
			h->move.behavior.v = motion;
			if (h->ground.dist > 0.f)
				AddGravity(h, h->move.behavior, h->move.actualFromBehaviorGrav,
				           NtscPalAccelPerSecAdjuster * 25.f * h->heroSpeedAdjuster);
			else
				ScaleRelativeZ(h, h->move.behavior, h->move.behavior, 0.f);
			h->turn.idealVec.v = vecScale3(vecLoadFree(h->attack.bounceVec.v), vecFromBitsFree(0xbf800000));
		} else {
			float angle = h->attack.bounceAng;
			register s32 w __asm__("$4") = fastZeroOrdered();
			register s32 pad __asm__("$2") = fastZeroOrdered();
			register s128 zw __asm__("$3");
			MMI_ASM("pextlw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(pad));
			register s32 angleBits __asm__("$4");
			FLOAT_BITS_ORDERED(angleBits, angle);
			register float thrust __asm__("$f1") = h->thrust.actual;
			s128 radians = vecFromBits(angleBits);
			register float distance __asm__("$f4") = h->ground.dist;
			register s128 pair __asm__("$4");
			register s128 arg __asm__("vf15") = radians;
			BEHAVIOR_SIN_COS(pair, arg);
			s128 current = vecLoad(h->move.behavior.v);
			register float sine __asm__("$f2") = vecLowFloatOrdered(pair);
			register float cosine __asm__("$f3") = vecYFloat(pair);
			volatile float trig[2];
			trig[0] = sine;
			trig[1] = cosine;
			register float x __asm__("$6") = sine * thrust;
			register float y __asm__("$7") = cosine * thrust;
			register s128 xy __asm__("$2");
			MMI_OP("pextlw %0,%1,%2" : "=r"(xy) : "r"(x), "r"(y));
			MMI_OP("pcpyld %0,%1,%2" : "=r"(zw) : "r"(zw), "r"(xy));
			s128 bounce = vecFromBitsFree(zw);
			register s128 motion __asm__("vf1") = current;
			VU0_OP("vmove.xy %0, %1" : "+j"(motion) : "j"(bounce));
			h->move.behavior.v = motion;
			if (distance > 0.f) {
				float previous = ((volatile vec4f *)&h->move.actualFromBehavior)->z;
				float rate = static_cast<volatile float &>(NtscPalAccelPerSecAdjuster);
				float vz = previous - rate * 25.f * h->heroSpeedAdjuster;
				register s32 vzBits __asm__("$3");
				FLOAT_BITS_ORDERED(vzBits, vz);
				motion = vecSetZ(motion, vecFromBitsV0Free(vzBits));
				h->move.behavior.v = motion;
			} else {
				register s128 flat __asm__("vf3") = vecFromBits(fastZeroOrdered());
				VU0_OP("vaddx.z %0, vf0, %1x" : "+j"(motion) : "j"(flat));
				h->move.behavior.v = motion;
			}
			h->turn.ideal = FastAddRots(h->attack.bounceAng, 3.1415927f);
		}
		Turn(h, NtscPalAccelAdjuster * .05f * h->heroSpeedAdjuster,
		     NtscPalAccelAdjuster * .2f * h->heroSpeedAdjuster,
		     static_cast<volatile float &>(NtscPalSpeedPerSecAdjuster) * 16.929693f * h->heroSpeedAdjuster, 0);
	} break;
	case HERO_STATE_SKYDIVE: {
		GetIdealThrustFromPad(h, NtscPalSpeedPerSecAdjuster * 8.f * h->heroSpeedAdjuster, 0);
		float ideal = h->turn.ideal;
		*(volatile float *)&h->turn.ideal = GameCamera[0].rot.z;
		Turn(h, NtscPalAccelAdjuster * 0.008f * h->heroSpeedAdjuster,
		     NtscPalAccelAdjuster * 0.3f * h->heroSpeedAdjuster,
		     NtscPalSpeedPerSecAdjuster * 4.363323f * h->heroSpeedAdjuster, 0);
		*(volatile float *)&h->turn.ideal = ideal;
		JumpTranslation(h, NtscPalAccelPerSecAdjuster * 15.f * h->heroSpeedAdjuster);
		float twist = (h->turn.diff * 0.7f <? 1.2f) >? - 1.2f;
		h->tweaker[3].gain = 0.008f;
		register float factor __asm__("$f8") = 0.52f;
		h->tweaker[0].target.x = (-twist * factor <? 0.28f) >? - 0.28f;
		h->tweaker[3].target.z = (twist * 1.2f <? 0.6f) >? - 0.6f;
		register float gain __asm__("$f8") = 0.017f;
		h->tweaker[0].gain = gain;
		h->tweaker[0].damp = 0.33f;
		h->tweaker[2].gain = h->tweaker[1].gain = 0.015f;
		h->tweaker[3].damp = h->tweaker[2].damp = h->tweaker[1].damp = 0.25f;
		h->tweaker[1].target.z = twist * 0.58f;
		h->tweaker[2].target.x = twist * -0.28f;
		h->tweaker[3].target.x = fastAbs(twist) * 0.16f;
		h->tweaker[0].target.y = FastAddRots(h->tweaker[0].target.y, -0.12217305f);
		if (h->stickStrength > 0.1f) {
			float angle = FastSubRots(h->turn.ideal, h->rot.z), strength = h->stickStrength * 0.61086524f;
			h->tweaker[0].target.x = -FastSin(angle) * strength;
			float y = FastAddRots(h->tweaker[0].target.y, FastCos(angle) * strength);
			h->tweaker[0].target.x = (h->tweaker[0].target.x <? 0.47123888f) >? - 0.47123888f;
			h->tweaker[0].target.y = (y <? 0.47123888f) >? - 0.47123888f;
		}
		fallMotion = &h->move.behavior;
		AddGravity(h, *fallMotion, *fallMotion, NtscPalAccelPerSecAdjuster * 70.f * h->heroSpeedAdjuster);
		fallSpeed = RelativeZComponent(h, h->move.behavior);
		maxFallSpeed = 11.f;
		fallScale = NtscPalSpeedPerSecAdjuster;
	}
limitFallSpeed: {
		register float speed __asm__("$f3") = h->heroSpeedAdjuster;
		float cap = -(fallScale * maxFallSpeed * speed);
		if (fallSpeed < cap)
			ScaleRelativeZ(h, *fallMotion, *fallMotion, cap);
	} break;
	case HERO_STATE_GLIDE: {
		MobyInstance *owner = h->pMoby;
		SoundData *sound = sound_GetChannelFromHandle(h->loopingSounds[3]);
		if (sound && owner == sound->pMoby && sound->status) {
			sound_Kill(h->loopingSounds[3]);
			h->loopingSounds[3] = -1;
		}
		MobyInstance *source = h->pMoby;
		PlayLoopSound(h, 4, source, 13);
		float speed = NtscPalSpeedPerSecAdjuster * 5.f * h->heroSpeedAdjuster;
		float rate = h->glideDescentRate ? h->glideDescentRate : 0.72f;
		float vz = RelativeZComponent(h, h->move.behavior);
		GetIdealThrustFromPad(h, speed, 0);
		Turn(h, NtscPalAccelAdjuster * 0.025f * h->heroSpeedAdjuster,
		     NtscPalAccelAdjuster * 0.3f * h->heroSpeedAdjuster,
		     NtscPalSpeedPerSecAdjuster * 12.566371f * h->heroSpeedAdjuster, 0);
		ThrustModeAccel(h, NtscPalAccelPerSecAdjuster * 15.f * h->heroSpeedAdjuster,
		                NtscPalAccelPerSecAdjuster * 7.f * h->heroSpeedAdjuster);
		ThrustToMotion(h, 99999.f);
		SetBankTwistSway(h);
		CancelGravity(h, h->move.behavior, h->move.behavior);
		AccelDelt(vz, -speed * rate, h->fall.glideTaperSpeed, NtscPalAccelAdjuster * 0.025f * h->heroSpeedAdjuster,
		          NtscPalAccelAdjuster * 0.3f * h->heroSpeedAdjuster,
		          NtscPalSpeedPerSecAdjuster * 17.f * h->heroSpeedAdjuster);
		AddGravity(h, h->move.behavior, h->move.behavior, -vz);
		float previous = h->jump.camHeight;
		register float current __asm__("$f12") = ((vec4f *)&h->pos)->z;
		s32 descending = 1;
		if (!(current < previous))
			descending = 0;
		if (!(u8)descending)
			break;
		height = &h->jump.camHeight;
		heightRate = NtscPalSpeedPerSecAdjuster;
		heightSpeed = 4.f;
		heightZ = current;
		heightScale = h->heroSpeedAdjuster;
	}
	trackHeight: {
		heightRate *= heightSpeed;
		Delt(*height, heightZ, heightRate * heightScale);
	} break;
	case HERO_STATE_QUICKSAND_SINK: {
		float adjust;
		vec4 *motion = &h->move.behavior;
		vecStoreZero(motion->v);
		float vz;
		float surface = h->ground.quicksandHeight;
		register float depth __asm__("$f2") = h->quicksand.timesFallen * 0.5f;
		register float z __asm__("$f0") = ((vec4f *)&h->pos)->z;
		if (surface - z > depth) {
			CancelGravity(h, *motion, *motion);
			AddGravity(h, *motion, *motion,
			           NtscPalSpeedPerSecAdjuster * 0.25f * h->heroSpeedAdjuster);
			vz = NtscPalSpeedPerSecAdjuster * 0.25f;
			adjust = h->heroSpeedAdjuster;
		} else {
			CancelGravity(h, *motion, *motion);
			AddGravity(h, *motion, *motion, NtscPalSpeedPerSecAdjuster * h->heroSpeedAdjuster);
			vz = NtscPalSpeedPerSecAdjuster;
			adjust = h->heroSpeedAdjuster;
		}
		sinkVector = vecLoad(h->move.behavior.v);
		register s32 speedBits __asm__("$3");
		FLOAT_BITS_ORDERED(speedBits, -(vz * adjust));
		sinkBits = speedBits;
	}
	setSinkSpeed: {
		h->move.behavior.v = vecSetZ(sinkVector, vecFromBits(sinkBits));
	} break;
	case HERO_STATE_DEATHSAND_SINK:
		sinkMotion = &h->move.behavior;
		goto deathSink;
	case HERO_STATE_LAVA_DEATH: {
		SpawnLavaDeathParts(h);
		sinkMotion = &h->move.behavior;
	deathSink:
		vecStoreZero(h->move.behavior.v);
		CancelGravity(h, *sinkMotion, *sinkMotion);
		gravityHero = h;
		gravityMotion = sinkMotion;
		gravitySource = gravityMotion;
		gravityScale = static_cast<volatile float &>(NtscPalSpeedPerSecAdjuster);
		gravity = static_cast<volatile float &>(h->heroSpeedAdjuster);
	addStateGravity:
		AddGravity(gravityHero, *gravityMotion, *gravitySource, gravityScale * gravity);
	} break;
	case HERO_STATE_VEHICLE: {
		if (IsOnHoverBike(h) && (h->anim.flags & 2))
			TransAnim(h, 36, 0, 10.f, 0);
	} break;
	case HERO_STATE_BOLT_CRANK: {
		if (h->pMoby->animSeqId == 27) {
			Turn(h, NtscPalAccelAdjuster * .137f * h->heroSpeedAdjuster,
			     NtscPalAccelAdjuster * .25f * h->heroSpeedAdjuster,
			     static_cast<volatile float &>(NtscPalSpeedPerSecAdjuster) * 12.217304f * h->heroSpeedAdjuster, 0);
		} else {
			Turn(h, NtscPalAccelAdjuster * h->heroSpeedAdjuster,
			     NtscPalAccelAdjuster * .1f * h->heroSpeedAdjuster,
			     static_cast<volatile float &>(NtscPalSpeedPerSecAdjuster) * 24.434608f * h->heroSpeedAdjuster, 0);
		}
	} break;
	case HERO_STATE_VENDOR_BOOTH:
	case HERO_STATE_NPC: {
		vecStoreZero(h->move.behavior.v);
	} break;
	}
	if (subState != h->subState)
		h->timers.subState = 0;
	if (seqState != pMoby->animSeqId)
		h->timers.animState = 0;
}

#undef BEHAVIOR_SIN_COS
