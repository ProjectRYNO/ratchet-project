#include "common.h"
#include "game_section.h"
#include "game_vu0.h"
#include "../fastfunc.h"
#include "Hero.h"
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
		register u8 looking __asm__("$4") = 0;
		if (hero->state == HERO_STATE_LOOK || hero->state == HERO_STATE_TARGETING || hero->lookAndThrowWrench || hero->lookAndGetHit)
			looking = 1;
		register s64 result __asm__("$2") = (u8)looking;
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

#undef WALK_STRAFING

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/HeroBehavior", FUN_0052cba8);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/HeroBehavior", DoBehavior_Swing);

void DoBehavior_JumpAttack(Hero *) __asm__("DoBehavior_JumpAttack");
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
float RelativeXYComponent(Hero *, vec4 &) __asm__("RelativeXYComponent");
float RelativeZComponent(Hero *, vec4 &) __asm__("RelativeZComponent");
void ScaleRelativeXY(Hero *, vec4 &, vec4 &, float) __asm__("ScaleRelativeXY");
void ScaleRelativeZ(Hero *, vec4 &, vec4 &, float) __asm__("ScaleRelativeZ");
float GetGadgetDamage(GadgetBox *, s32, s32, s32) __asm__("GetGadgetDamage");
void SetCollDamIn(collDamIn_t &, MobyInstance *, s32, float, vec4) __asm__("SetCollDamIn");
s32 CollMobysSphere_Fix(vec4 *, float, s32, MobyInstance *, collDamIn_t *) __asm__("CollMobysSphere_Fix");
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
	register s32 hazard __asm__("$16") = 0;
	if (hero->hotspots.lava || hero->hotspots.quicksand || hero->hotspots.deathsand || hero->ground.dist > 4.0f)
		hazard = 1;

	if (hero->attack.pMoby) {
		register Hero *hp __asm__("$4") = hero;
		register s128 target __asm__("vf1") = hero->attack.pMoby->pos.v;
		register s128 pos __asm__("vf2");
		VU0_ASM("lqc2 %0,%1" : "=j"(pos) : "m"(hero->pos.v));
		register vec4 *tp __asm__("$5") = &scratch.vecToTarget;
		VU0_ASM("vsub.xyz %0,%0,%1" : "+j"(target) : "j"(pos));
		scratch.vecToTarget.v = target;
		float dist = RelativeXYComponent(hp, *tp);
		if ((dist > 2.0f && dist < 5.0f) || hazard)
			hero->thrust.ideal = NtscPalSpeedPerSecAdjuster * 4.5f * hero->heroSpeedAdjuster;
		float acc = NtscPalAccelPerSecAdjuster * 25.0f * hero->heroSpeedAdjuster;
		ThrustModeAccel(hero, acc, acc);
		register s128 input __asm__("vf5") = hero->mtx.m_v0.v;
		register s128 vec __asm__("vf4");
		register s128 sum __asm__("vf1");
		register s128 factor __asm__("vf3");
		VU0_OP("vmaxw.xyzw %0,vf0,vf0w" : "=j"(sum));
		register float force __asm__("$f0") = hero->thrust.actual;
		register s32 bits __asm__("$2");
		FLOAT_BITS_ORDERED(bits, force);
		VU0_OP("vmove.xyzw %0,%1" : "=j"(vec) : "j"(input));
		VU0_ASM("qmtc2.ni %1,%0" : "=j"(factor) : "r"(bits));
		register s128 prod __asm__("vf2");
		VU0_OP("vmul.xyzw %0,%1,%1" : "=j"(prod) : "j"(vec));
		VU0_ASM("vadday.x ACC,%0,%0y" : : "j"(prod));
		VU0_ASM("vmaddz.x %0,%0,%1z" : "+j"(sum) : "j"(prod));
		VU0_ASM("vrsqrt Q,%1x,%0x" : : "j"(sum), "j"(factor));
		s64 ok;
		VU0_ASM("qmfc2.ni %0,%1" : "=r"(ok) : "j"(sum));
		scratch.work[0].v = sum;
		if (ok) {
			VU0_ASM("vwaitq\n\tvmove.xyzw %0,%1\n\tvmulq.xyz %0,%0,Q" : "=j"(vec) : "j"(input));
		} else {
			VU0_ASM("vsub.xyz %0,vf0,vf0" : "=j"(vec));
		}

		register float zero __asm__("$f12") = 0.0f;
		VU0_OP("sqc2 %1,%0" : "=m"(scratch.temp.v) : "j"(vec));
		register Hero *me __asm__("$4") = hero;

		ScaleRelativeXY(me, hero->move.behavior, hero->move.behavior, zero);
		register s128 curr __asm__("vf1") = hero->move.behavior.v;
		vec = scratch.temp.v;
		VU0_OP("vadd.xyz %0,%0,%1" : "+j"(curr) : "j"(vec));
		hero->move.behavior.v = curr;
	} else {
		if (hazard && hero->timers.state < 70)
			hero->thrust.ideal = NtscPalSpeedPerSecAdjuster * 4.5f * hero->heroSpeedAdjuster;
		register float acc __asm__("$f12") = NtscPalAccelPerSecAdjuster;
		register Hero *owner __asm__("$4") = hero;
		float mult = 15.0f;

		register float speed __asm__("$f1") = hero->heroSpeedAdjuster;
		acc = acc * mult;

		acc = acc * speed;
		ThrustModeAccel(owner, acc, acc);
		register float scale __asm__("$f12") = hero->thrust.actual;
		owner = hero;

		ScaleRelativeXY(owner, hero->move.behavior, hero->move.behavior, scale);
	}
	if (hero->attack.rotSet || hero->attack.pMoby) {
		register float rot __asm__("$f0") = hero->attack.rot;
		register Hero *me __asm__("$4") = hero;
		register s128 ideal __asm__("$2") = hero->attack.idealVec.v;
		s32 turnDir = 0;
		hero->turn.ideal = rot;
		hero->turn.idealVec.v = ideal;
		register float gain __asm__("$f12") = 0.05f;
		register float damp __asm__("$f13") = *(volatile float *)&NtscPalAccelAdjuster;
		register float frac __asm__("$f2") = 0.2f;
		register float limit __asm__("$f14") = NtscPalSpeedPerSecAdjuster;
		gain = damp * gain;
		register float maximum __asm__("$f1") = 16.929693f;
		damp = damp * frac;
		register float speed __asm__("$f0") = hero->heroSpeedAdjuster;
		limit = limit * maximum;
		Turn(me, gain * speed, damp * speed, limit * speed, turnDir);
	} else if (hero->anim.mayaFrm < 25.0f) {
		SetAttackRot(hero, 8.0f, 1.04719758f, 1.04719758f);
	}
	register float adjust __asm__("$f0") = NtscPalSpeedPerSecAdjuster;
	register float initial __asm__("$f2") = 7.7f;
	register float dist __asm__("$f4") = hero->ground.dist;
	register float threshold __asm__("$f3") = 2.25f;
	adjust = adjust * initial;
	register float speed __asm__("$f1") = hero->heroSpeedAdjuster;
	register float initVel __asm__("$f20") = adjust * speed;
	register float speed2 __asm__("$f13") = speed;
	if (dist > threshold)
		initVel *= 0.5f;
	else if (dist > 1.8f)
		initVel *= 0.7f;
	register float acc __asm__("$f0") = NtscPalAccelPerSecAdjuster;
	register float initAcc __asm__("$f21") = acc * 150.0f * speed2;
	if (!hero->anim.interping && hero->anim.mayaFrm > 23.5f) {
		register s128 zeroBits __asm__("$0");
		register float zero __asm__("$f0");
		VEC_LOW_ORDERED(zero, zeroBits);
		register s32 falling __asm__("$2") = 0;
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
			register vec4 *pt __asm__("$19") = (vec4 *)({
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
			register s128 input __asm__("vf5") = hero->mtx.m_v0.v;
			register s128 vec __asm__("vf4");
			register s128 sum __asm__("vf1");
			register s128 factor __asm__("vf3");
			VU0_OP("vmaxw.xyzw %0,vf0,vf0w" : "=j"(sum));
			register float force __asm__("$f0") = 2.0f;
			register s32 bits __asm__("$2");
			FLOAT_BITS_ORDERED(bits, force);
			VU0_OP("vmove.xyzw %0,%1" : "=j"(vec) : "j"(input));
			VU0_ASM("qmtc2.ni %1,%0" : "=j"(factor) : "r"(bits));
			register s128 prod __asm__("vf2");
			VU0_OP("vmul.xyzw %0,%1,%1" : "=j"(prod) : "j"(vec));
			VU0_ASM("vadday.x ACC,%0,%0y" : : "j"(prod));
			VU0_ASM("vmaddz.x %0,%0,%1z" : "+j"(sum) : "j"(prod));
			VU0_ASM("vrsqrt Q,%1x,%0x" : : "j"(sum), "j"(factor));
			s64 ok;
			VU0_ASM("qmfc2.ni %0,%1" : "=r"(ok) : "j"(sum));
			scratch.work[0].v = sum;
			if (ok) {
				VU0_ASM("vwaitq\n\tvmove.xyzw %0,%1\n\tvmulq.xyz %0,%0,Q" : "=j"(vec) : "j"(input));
			} else {
				VU0_ASM("vsub.xyz %0,vf0,vf0" : "=j"(vec));
			}
			scratch.temp.v = vec;
			register collDamIn_t *hit __asm__("$16") = &scratch.dam;
			float damage = GetGadgetDamage(hero->pGadgetBox, 1, 1, (s32)hero->damageMultipler);
			vec = scratch.temp.v;
			register s128 raw __asm__("$7") = vec;
			vec4 arg;
			arg.v = raw;
			SetCollDamIn(*hit, hero->pMoby, 0x800, damage, arg);
			register s32 bitsW __asm__("$3") = 0x45afdf66;
			register float rawW __asm__("$3") = ({
				union {
					s32 x;
					float f;
				} u;
				u.x = bitsW;
				u.f;
			});
			register u64 upper __asm__("$2") = (u64)({
												   union {
													   s32 x;
													   float f;
												   } u;
												   u.f = rawW;
												   u.x;
											   })
											   << 32;
			register s128 m __asm__("vf1");
			VU0_ASM("lqc2 %0,%1" : "=j"(m) : "m"(scratch.dam.momentum.v));
			register MobyInstance *target __asm__("$6") = hero->pMoby;
			register s128 packet __asm__("$2");
			MMI_OP("pcpyld %0,%1,$0" : "=r"(packet) : "r"(upper));
			s128 w;
			w = packet;
			register s32 strength __asm__("$8") = 1;
			VU0_OP("vmove.w %0,%1" : "+j"(m) : "j"(w));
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
				   register s32 time __asm__("$2") = 14;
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
		VU0_ASM("vsub.xyz %0, %0, %1" : "+j"(v) : "j"(pos));
		VU0_ASM("vmul.xyzw %0, %0, %0" : "+j"(v));
		VU0_ASM("vaddy.x %0, %0, %0y" : "+j"(v));
		VU0_ASM("vsqrt Q, %0x" : : "j"(v));
		work[0] = v;
		VU0_ASM("vwaitq\n\tvaddq.x %0, vf0, Q" : "=j"(v));
		register s32 spherical __asm__("$2") = SphericalWorld;
		register s128 bits __asm__("$3");
		VU0_ASM("qmfc2.ni %0, %1" : "=r"(bits) : "j"(v));
		float dist = vecLowFloatOrdered(bits);
		work[1] = v;
		if (spherical) {
			MobyInstance *m = hero->attack.pMoby;
			VU0_ASM("vmaxw.xyzw %0, vf0, vf0w" : "=j"(pos));
			register s128 self __asm__("vf3") = hero->pos.v;
			VU0_ASM("lqc2 %0, %1" : "=j"(v) : "m"(m->pos.v));
			VU0_ASM("vsub.xyz %0, %0, %1" : "+j"(v) : "j"(self));
			VU0_ASM("vmul.xyzw %0, %0, %0" : "+j"(v));
			VU0_ASM("vadday.x ACC, %0, %0y" : : "j"(v));
			VU0_ASM("vmaddz.x %0, %0, %1z" : "+j"(pos) : "j"(v));
			VU0_ASM("vsqrt Q, %0x" : : "j"(pos));
			work[0] = pos;
			VU0_ASM("vwaitq\n\tvaddq.x %0, vf0, Q" : "=j"(v));
			work[1] = v;
			register s128 bits2 __asm__("$2");
			VU0_ASM("qmfc2.ni %0, %1" : "=r"(bits2) : "j"(v));
			dist = vecLowFloatOrdered(bits2);
		}
		dist = (dist - 0.5f) >? 0.0f;
		register float nominal __asm__("$f1"), thresh __asm__("$f3"), maxFactor __asm__("$f4");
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
		register float threshold __asm__("$f0") = thresh + 3.0f;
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
		register float delta __asm__("$f2");
		if (hero->gravityType)
			delta = ZRotDiffSpherical(hero, hero->attack.idealVec, 0);
		else delta = FastSubRots(hero->attack.rot, hero->rot.z);
		float abs = fastAbs(delta);
		if (def->stage == 1 && delta > 0.0f)
			hero->anim.speed = 1.0f / (abs + 1.0f);
		register float rot __asm__("$f0") = hero->attack.rot;
		register Hero *me __asm__("$4") = hero;
		register s128 ideal __asm__("$2") = hero->attack.idealVec.v;
		s32 turnDir = 0;
		hero->turn.ideal = rot;
		hero->turn.idealVec.v = ideal;
		register float gain __asm__("$f12") = 0.05f;
		register float damp __asm__("$f13") = *(volatile float*)&NtscPalAccelAdjuster;
		register float frac __asm__("$f2") = 0.2f;
		register float limit __asm__("$f14") = NtscPalSpeedPerSecAdjuster;
		gain = damp * gain;
		register float maximum __asm__("$f1") = 16.929693f;
		damp = damp * frac;
		register float speed __asm__("$f0") = hero->heroSpeedAdjuster;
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
extern s32 g_gameType;
s32 NumModActive(GadgetBox *, s32, s32) __asm__("NumModActive");
GAME_SECTION(DoBehavior_FlailAttack) void DoBehavior_FlailAttack(Hero *hero)
{
	s128 work[2];
	HeroAttackDef *def = &PlayerAttackDefs[hero->attack.id];
	hero->thrust.ideal = 0.0f;
	if (hero->attack.pMoby && hero->timers.state < 4) {
		register s128 v __asm__("vf1") = hero->attack.pMoby->pos.v;
		register s128 pos __asm__("vf2") = hero->pos.v;
		VU0_ASM("vsub.xyz %0, %0, %1" : "+j"(v) : "j"(pos));
		VU0_ASM("vmul.xyzw %0, %0, %0" : "+j"(v));
		VU0_ASM("vaddy.x %0, %0, %0y" : "+j"(v));
		VU0_ASM("vsqrt Q, %0x" : : "j"(v));
		work[0] = v;
		VU0_ASM("vwaitq\n\tvaddq.x %0, vf0, Q" : "=j"(v));
		register s32 spherical __asm__("$2") = SphericalWorld;
		register s128 bits __asm__("$3");
		VU0_ASM("qmfc2.ni %0, %1" : "=r"(bits) : "j"(v));
		float dist = vecLowFloatOrdered(bits);
		work[1] = v;
		if (spherical) {
			MobyInstance *m = hero->attack.pMoby;
			VU0_ASM("vmaxw.xyzw %0, vf0, vf0w" : "=j"(pos));
			register s128 self __asm__("vf3") = hero->pos.v;
			VU0_ASM("lqc2 %0, %1" : "=j"(v) : "m"(m->pos.v));
			VU0_ASM("vsub.xyz %0, %0, %1" : "+j"(v) : "j"(self));
			VU0_ASM("vmul.xyzw %0, %0, %0" : "+j"(v));
			VU0_ASM("vadday.x ACC, %0, %0y" : : "j"(v));
			VU0_ASM("vmaddz.x %0, %0, %1z" : "+j"(pos) : "j"(v));
			VU0_ASM("vsqrt Q, %0x" : : "j"(pos));
			work[0] = pos;
			VU0_ASM("vwaitq\n\tvaddq.x %0, vf0, Q" : "=j"(v));
			work[1] = v;
			register s128 bits2 __asm__("$2");
			VU0_ASM("qmfc2.ni %0, %1" : "=r"(bits2) : "j"(v));
			dist = vecLowFloatOrdered(bits2);
		}
		dist = (dist - 0.5f) >? 0.0f;
		register float nominal __asm__("$f1"), thresh __asm__("$f3"), maxFactor __asm__("$f4");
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
		register float threshold __asm__("$f0") = thresh + 4.5f;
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
		register float factor __asm__("$f0") = iNumFlailSpeedMods;
		register float scale __asm__("$f1") = 0.05f;
		register float one __asm__("$f2") = 1.0f;
		factor = factor * scale;
		factor = factor + one;
		targetSpeed = targetSpeed * factor;
	}
	Delt(hero->anim.speed, targetSpeed, 0.25f);
	if (hero->attack.rotSet || hero->attack.pMoby) {
		register float delta __asm__("$f2");
		if (hero->gravityType)
			delta = ZRotDiffSpherical(hero, hero->attack.idealVec, 0);
		else delta = FastSubRots(hero->attack.rot, hero->rot.z);
		float abs = fastAbs(delta);
		if (def->stage == 1 && delta > 0.0f)
			hero->anim.speed = 1.0f / (abs + 1.0f);
		register float rot __asm__("$f0") = hero->attack.rot;
		register Hero *me __asm__("$4") = hero;
		register s128 ideal __asm__("$2") = hero->attack.idealVec.v;
		s32 turnDir = 0;
		hero->turn.ideal = rot;
		hero->turn.idealVec.v = ideal;
		register float gain __asm__("$f12") = 0.05f;
		register float damp __asm__("$f13") = *(volatile float*)&NtscPalAccelAdjuster;
		register float frac __asm__("$f2") = 0.2f;
		register float limit __asm__("$f14") = NtscPalSpeedPerSecAdjuster;
		gain = damp * gain;
		register float maximum __asm__("$f1") = 16.929693f;
		damp = damp * frac;
		register float speed __asm__("$f0") = hero->heroSpeedAdjuster;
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
	register s128 v __asm__("vf1") = hero->move.behavior.v;
	register s128 tmp __asm__("vf2");
	VU0_OP("qmtc2.ni %1, %0" : "=j"(tmp) : "r"(fastZero()));
	VU0_OP("vaddx.z %0, vf0, %1x" : "+j"(v) : "j"(tmp));
	VU0_ASM("vmul.xyzw %0, %1, %1" : "=j"(tmp) : "j"(v));
	hero->move.behavior.v = v;
	VU0_ASM("vaddy.x %0, %0, %0y\n\tnop\n\tnop\n\tvsqrt Q, %0x" : "+j"(tmp));
	volatile vec4 square; vec4f length;
	square.v = tmp;
	VU0_ASM("vwaitq\n\tvaddq.x %0, vf0, Q" : "=j"(v));
	float damp = 0.92f;
	float len;
	VU0_ASM("qmfc2.ni %0, %1" : "=r"(len) : "j"(v));
	((vec4 *)&length)->v = v;
	s128 behavior = hero->move.behavior.v;
	hero->move.behavior.v = VecLimitLen2(behavior, len * damp);
	SurfBob(hero);
}

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/HeroBehavior", DoBehavior_Swim);
