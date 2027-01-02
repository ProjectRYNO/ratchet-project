#include "common.h"
#include "game_section.h"
#include "Hero.h"
#include "HeroInitBodyState.h"
#include "HeroMath.h"
#include "game_vu0.h"
#include "../mathfunc_inline.h"
#include "../globals.h"
#include "../fastfunc.h"

#include "RemoteHero.h"
#include "../gameglobals.h"

s32 FastDecTimer(s32 &) __asm__("FastDecTimer");
u32 Pad_MappedPad(s32, s32) __asm__("Pad_MappedPad");
void LookmodeTransition(Hero *) __asm__("LookmodeTransition");
extern s32 g_gameType;
bool GadgetHasAmmo(GadgetBox *, s32) __asm__("GadgetHasAmmo");
u32 Pad_NonLaggedBits(PAD *) __asm__("Pad_NonLaggedBits");
s16 sound_MobyPlay(u32, u32, MobyInstance *) __asm__("sound_MobyPlay");
s16 sound_MobyPlay(u32, u32, MobyInstance *, s32) __asm__("sound_MobyPlay___dupe2");
void TryFlailAttack(Hero *) __asm__("TryFlailAttack");


GAME_SECTION(LookmodeTransition) void LookmodeTransition(Hero *hero)
{
	if (!hero->timers.noInput &&
		(hero->pPad->bits & Pad_MappedPad(4, hero->mpIndex)) &&
		FastDecTimer(hero->lookModeTimeout) &&
		hero->timers.state > 0 &&
		(bootSettings.FirstPersonModeOn[hero->mpIndex] != 2 || hero->gadgets[0].id == 5) &&
		hero->stateType != 0x14 &&
		!((bool (*)(Hero *))((void **)hero->__vtable)[20])(hero)) {
		((void (*)(Hero *, s32, s32, s32, s32))((void **)hero->__vtable)[15])(hero, 1, 1, 0, 1);
		return;
	}
	if (!(hero->pPad->bits & Pad_MappedPad(4, hero->mpIndex)) &&
		bootSettings.FirstPersonModeOn[hero->mpIndex]) {
		if (g_gameType == 1) hero->lookModeTimeout = 5;
		else hero->lookModeTimeout = 10;
	}
}



// InitBodyState occupies vtable offset 0x3c; retail passes Hero and four state arguments.
GAME_SECTION(TryFlailAttack) void TryFlailAttack(Hero *hero)
{
	if (GadgetHasAmmo(hero->pGadgetBox, hero->gadgets[0].id))
		((void (*)(Hero *, s32, s32, s32, s32))((void **)hero->__vtable)[15])(hero, 0x91, 1, 0, 1);
	else if (!hero->alreadyPlayedNoAmmoClick && (Pad_NonLaggedBits(hero->pPad) & hero->gadgets[0].padButton)) {
		if (g_gameType == 1) sound_MobyPlay(0x39, 0, hero->pMoby, 0x251c);
		else sound_MobyPlay(0x28, 0, hero->pMoby);
		hero->alreadyPlayedNoAmmoClick = 1;
	}
}

struct GadgetEvent;
extern HeroAttackDef PlayerAttackDefs[11];
s32 PadRingBitsOn(s32, s32, s32 *, PAD *) __asm__("PadRingBitsOn");
s32 MobyIsWrench(Hero *, MobyInstance *) __asm__("MobyIsWrench");
void DropFlag(Hero *, bool) __asm__("DropFlag");
void TransAnim(Hero *, s32, s32, float, s32) __asm__("TransAnim");
s32 CollLine_Fix(vec4 *, vec4 *, s32, MobyInstance *, s32) __asm__("CollLine_Fix");
s32 CoreIdle(Hero *, s32) __asm__("CoreIdle");
s32 PeekGadgetEvent(Hero *, u8, bool, GadgetEvent *) __asm__("PeekGadgetEvent");
void PlayFiringAnim(Hero *, s32) __asm__("PlayFiringAnim");
u64 HasGadget(GadgetBox *, s32) __asm__("HasGadget");
s32 FastDecTimer(s16 &) __asm__("FastDecTimer___dupe2");
s32 GadgetTransitions(Hero *) __asm__("GadgetTransitions");

static inline void enterState(Hero *hero, s32 state)
{
	((void (*)(Hero *, s32, s32, s32, s32))((void **)hero->__vtable)[15])(hero, state, 1, 0, 1);
}

static inline s32 looking(Hero *hero)
{
	return hero->state == 1 || hero->state == 29 || hero->lookAndThrowWrench || hero->lookAndGetHit;
}

static inline s32 hitFrames(s32 f)
{
	return (1 >? f) <? 15;
}

#define JUMP_ALLOWED(st)                                                                                       \
	(st == 7 || st == 9 || st == 15 || st == 10 || st == 13 || st == 8 || st == 6 ||                           \
	 (st == 14 && hero->anim.mayaFrm > 16.f) ||                                                                \
	 ((st == 11 && hero->jump.snapJumpDir != -1 && hero->anim.mayaFrm > 18.f) ||                               \
	  (st == 11 && hero->jump.snapJumpDir == -1 && hero->anim.mayaFrm > 20.f)) ||                              \
	 st == 44 || st == 17)

GAME_SECTION(GadgetTransitions) s32 GadgetTransitions(Hero *hero)
{
	if (hero->gadgetsOff && (hero->gadgets[0].id != 1 || hero->ground.magnetic != 1)) return 0;
	if (!hero->gadgets[0].pMoby) return 0;
	if (hero->gadgets[0].detached || hero->gadgets[0].state != 2) return 0;
	s32 gadgetId = hero->gadgets[0].id;
	s32 bits = hero->gadgets[0].padButton;
	GameSettings *settings = &bootSettings;
	u8 *modes = settings->FirstPersonModeOn;
	if (modes[hero->mpIndex]) {
		s32 use = bits & 0x20;
		if (use) bits |= 8;
	}
	s32 oldStateTimer = ((volatile Hero *)hero)->timers.state;
	register u32 timerReg __asm__("$5") = oldStateTimer;
	s32 timer = timerReg;
	switch (gadgetId) {
	case 1: {
		if (hero->hotspots.noStand || hero->timers.noInput) break;
		register s32 tmp __asm__("$2") = hero->stateType;
		register s32 type __asm__("$3") = tmp;
		if (({
			    register s32 check __asm__("$2") = (u32)tmp < 2;
			    check;
		    }) ||
		    (type == 4 && hero->jump.land_timer)) {
			s32 hitFrame;
			if (PadRingBitsOn(bits, 10, &hitFrame, hero->pPad) && !hero->timers.noInput &&
			    !(hero->pPad->bits & Pad_MappedPad(16, 0))) {
				MobyInstance *wrench = hero->gadgets[0].pMoby;
				if (wrench && MobyIsWrench(hero, wrench) && !wrench->state && !hero->lookAndThrowWrench) {
					Pad_MappedPad(8, hero->mpIndex);
					if ((modes[hero->mpIndex] == 1 && (hero->pPad->bits & 1)) ||
					    (!modes[hero->mpIndex] && (*(u64 *)&hero->pPad->bits & 12)) ||
					    (modes[hero->mpIndex] == 2 && (hero->pPad->bits & 1))) {
						bool look = false;
						if ((u8)looking(hero) && (hero->timers.state > 20 || hero->fps.active == 1))
							look = true;
						if (!look) {
							if (hero->flagMoby)
								DropFlag(hero, false);
							else if (bootSettings.FirstPersonModeOn[hero->mpIndex] != 2 ||
							         (hero->pPad->bits & 1))
								enterState(hero, 21);
						} else
							TransAnim(hero, 45, 0, 3.f, 0);
						hero->lookAndThrowWrench = look;
					} else if (!hero->grind.valid)
						enterState(hero, 19);
				}
			}
		} else if (JUMP_ALLOWED(hero->state) && timer > 10) {
			s32 frames = 14;
			if (hero->state == 11 || hero->state == 14) frames = 18;
			if (PadRingBitsOn(bits, frames, 0, hero->pPad) && !(hero->pPad->bits & 2)) {
				float dist;
				float jumpDist;
				float limit;
				if (!hero->jump.descend) {
					dist = hero->ground.dist;
					limit = .1f;
				} else {
					dist = hero->ground.dist;
					limit = .57f;
				}
				jumpDist = hero->ground.dist;
				if (dist > limit || (hero->state == 8 && jumpDist > ({
					                                         float f = .57f;
					                                         f;
				                                         })))
					enterState(hero, 20);
				else if (!hero->grind.valid)
					enterState(hero, 19);
			}
		} else if (type == 6) {
			HeroAttackDef *def = &PlayerAttackDefs[hero->attack.id];
			if (hero->state == 21 && hero->timers.state > 30 && !hero->gadgets[0].detached &&
			    !hero->anim.interping && hero->anim.mayaFrm >= def->transFrm)
				Pad_MappedPad(8, hero->mpIndex);
			if (!hero->anim.interping && !hero->gadgets[0].detached && hero->anim.mayaFrm >= def->transFrm) {
				s32 frames = hitFrames(((s32)hero->anim.mayaFrm - def->inputFrm) * 2);
				if (PadRingBitsOn(bits, frames, 0, hero->pPad) && !(hero->pPad->bits & 2)) {
					Pad_MappedPad(8, hero->mpIndex);
					if (!hero->grind.valid) enterState(hero, 19);
				}
			}
		}
		break;
	}
	case 15: {
		if (hero->hotspots.noStand || hero->timers.noInput) break;
		if (!(Pad_NonLaggedBits(hero->pPad) & hero->gadgets[0].padButton)) hero->alreadyPlayedNoAmmoClick = 0;
		s32 type = hero->stateType;
		if (type == 0 || type == 28 || type == 1 || (type == 4 && hero->jump.land_timer)) {
			s32 hitFrame;
			s32 frames = hero->gadgets[0].id != 15 ? 1 : 10;
			if (hero->gadgets[0].equippedTime > 16 && PadRingBitsOn(bits, frames, &hitFrame, hero->pPad) &&
			    !hero->timers.noInput)
				TryFlailAttack(hero);
		} else if (JUMP_ALLOWED(hero->state) && hero->timers.state > 10) {
			s32 frames = 14;
			if (hero->state == 11 || hero->state == 14) frames = 18;
			if (PadRingBitsOn(bits, hero->gadgets[0].id == 15 ? frames : 1, 0, hero->pPad)) {
				if (GadgetHasAmmo(hero->pGadgetBox, hero->gadgets[0].id)) {
					float dist;
					float jumpDist;
					register float limit __asm__("$f1");
					if (!hero->jump.descend) {
						dist = hero->ground.dist;
						limit = .1f;
					} else {
						dist = hero->ground.dist;
						limit = .57f;
					}
					jumpDist = hero->ground.dist;
					if (dist > limit || (hero->state == 8 && jumpDist > ({
						                                         float f = .57f;
						                                         f;
					                                         }))) {
						enterState(hero, 20);
						break;
					}
				}
				TryFlailAttack(hero);
			}
		} else if (type == 6) {
			HeroAttackDef *def = &PlayerAttackDefs[hero->attack.id];
			if (hero->pMoby->animSeqId == 50) {
				if (!hero->gadgets[0].detached && !(hero->pPad->bits & bits)) TryFlailAttack(hero);
			} else if (def->stage == 1 && !hero->anim.interping && !hero->gadgets[0].detached &&
			           hero->anim.mayaFrm >= def->inputFrm) {
				s32 frames = hitFrames(((s32)hero->anim.mayaFrm - def->inputFrm) * 2);
				if (PadRingBitsOn(bits, hero->gadgets[0].id == 15 ? frames : 1, 0, hero->pPad) ||
				    (hero->pPad->bits & bits))
					TryFlailAttack(hero);
			}
		}
		break;
	}
	case 14: {
		s32 frames = hero->ground.offGood ? 8 : 5;
		s32 t = hero->stateType;
		if ((t == 0 || t == 1 || t == 12 || t == 4 || t == 2 || t == 30 || t == 5 || hero->state == 29 ||
		     hero->state == 125 || hero->lookAndThrowWrench) &&
		    (PadRingBitsOn(bits, frames, 0, hero->pPad) ||
		     ((hero->pPad->bits & bits) && hero->gadgets[0].equippedTime > 15))) {
			if (hero->swing.valid) {
				if (hero->grapple.valid) {
					if (hero->swing.targetScore < hero->grapple.targetScore)
						hero->grapple.valid = 0;
					else
						hero->swing.valid = 0;
				}
				if (hero->swing.valid && !hero->timers.noSwing && hero->state != 43) {
					enterState(hero, 43);
					break;
				}
			}
			if (hero->grapple.valid && !hero->timers.noSwing)
				enterState(hero, 35);
			else if (hero->pullShot.valid)
				enterState(hero, 140);
		}
		break;
	}
	case 8: {
		vec4 *hand;
		if ((hero->state == 34 || hero->firing) && !hero->earlyThrowAbort &&
		    ((vec4f *)&hero->prevHandPos)->x != ({
			    float zero = 0.f;
			    zero;
		    })) {
			if (CollLine_Fix(&hero->prevHandPos, hand = &hero->joints.gadgetMtxs[3].m_v3, 34, 0, 0) &&
			    CollLine_Fix(&hero->cg, hand, 2, 0, 0)) {
				if (hero->state == 34)
					enterState(hero, 0);
				else {
					if (!hero->state && hero->pMoby->animSeqId == hero->firingAnim)
						TransAnim(hero, CoreIdle(hero, 0), 0, -2.f, 0);
					hero->firing = 0;
					hero->cycleFiring = 0;
				}
				hero->gadgetNotReady = 0;
				hero->earlyThrowAbort = 1;
			}
		} else
			hero->earlyThrowAbort = 0;
		if (hero->state != 29 && !hero->lookAndThrowWrench && !hero->firing && hero->state != 34) {
			s32 event = PeekGadgetEvent(hero, 0, true, 0);
			if (event == 8)
				PlayFiringAnim(hero, -1);
			else if (event == 4)
				sound_MobyPlay(1, 0, hero->gadgets[0].pMoby);
		}
		break;
	}
	}
	if (hero->timers.state == oldStateTimer && HasGadget(hero->pGadgetBox, 17) && !(u8)looking(hero) &&
	    !(*(u64 *)&hero->timers.edgeStop & 0xffff0000ffffLL) && hero->chargeDoubleTapTimer &&
	    !hero->timers.noInput && !hero->chargeDelayTimer && !hero->hotspots.noStand &&
	    (!HasGadget(hero->pGadgetBox, 18) || !hero->ground.magnetic)) {
		s32 t = hero->stateType;
		if ((t == 0 || t == 1 || t == 12 || ((t == 2 || t == 4) && hero->ground.onGood)) &&
		    (hero->pPad->bitsOn & Pad_MappedPad(8, hero->mpIndex)))
			enterState(hero, 125);
	}
	s32 boost = g_gameType == 1 ? 5 : 0;
	FastDecTimer(hero->chargeDoubleTapTimer);
	if (hero->pPad->bitsOn & Pad_MappedPad(8, hero->mpIndex)) {
		u32 down = *(u16 *)&hero->chargeDownTimer;
		hero->chargeDoubleTapTimer = (s16)boost - (s16)(down - 15);
		hero->chargeDownTimer = (s16)((s16)down + hero->heroSpeedAdjuster);
	} else
		hero->chargeDownTimer = 0;
	return hero->timers.state < oldStateTimer;
}

#undef JUMP_ALLOWED

s32 worldUpdateTime GAME_GP_DATA = 0;
extern COLLOUTPUT CollOutput;
void GetGroundCollTestVecs(Hero *, vec4 &, vec4 &, float, float, s32) __asm__("GetGroundCollTestVecs");
s32 CollHotspot() __asm__("CollHotspot");
s32 PlaySound(Hero *, s32, s32) __asm__("PlaySound");
s32 SwimSurfTransition(Hero *) __asm__("SwimSurfTransition");
static inline float zOf(vec4 &v) { return ((vec4f *)&v)->z; }

GAME_SECTION(SwimSurfTransition) s32 SwimSurfTransition(Hero *hero)
{
	vec4 top, bot;
	if (hero->state == HERO_STATE_DEATH_FALL || hero->state == HERO_STATE_DROWN)
		return 0;
	s32 transition = 0;
	s32 type = hero->stateType;
	if (hero->hotspots.water) {
		if (type == HERO_TYPE_SWIM) {
			s32 surf = 0;
			if (({
					s32 sub = hero->subState;
					sub;
				}) != 1 &&
				({
					register s128 bits0 __asm__("$0");
					register float zero __asm__("$f0");
					zero = vecLowFloatOrdered(bits0);
					zero;
				}) < zOf(hero->move.actual)) {
				float wh = hero->ground.waterHeight;
				float pz;
				HERO_LOAD_FLOAT(pz, ((vec4f *)&hero->pos)->z);
				float margin = 0.4f;
				if (wh - margin < pz)
					surf = 1;
			}
			transition = surf;
		} else if (type != HERO_TYPE_SURF && type != HERO_TYPE_LEDGE) {
			s128 pos = ((volatile Hero *)hero)->pos.v;

			float speed = ((volatile vec4f *)&hero->move.behavior)->z;
			float offset = 0.45f;
			s128 z;
			float height;
			MMI_OP("pextuw %0,$0,%2\n\tmtc1 %0,%1" : "=r"(z), "=f"(height) : "r"(pos) : "memory");
			register float add __asm__("$f1") = 0.07f;
			speed = __builtin_fabsf(speed);
			height += offset;
			s128 copy;
			MMI_ASM("por %0,$0,%1" : "=r"(copy) : "r"(pos));
			float w = hero->ground.waterHeight;
			speed += add;
			add = 0.2f;
			register s32 surf __asm__("$5") = 0;
			register float water __asm__("$f4") = w;
			w -= height;
			add = add >? speed;
			if (({
					w = fastAbs(w);
					w;
				}) < add &&
				(type != HERO_TYPE_JUMP || hero->jump.descend) && 0.8f < hero->waterDepth) {
				register s128 bits0 __asm__("$0");
				float zero;
				zero = vecLowFloatOrdered(bits0);
				register float actual __asm__("$f1") = zOf(hero->move.actual);
				if (actual < zero)
					surf = 1;
			}
			float depth = 0.8f;
			s128 z2;
			z2 = wordsZFirstFree(copy);
			float pz = vecLowFloat(z2);
			transition = surf;
			s32 below = 0;
			if (pz < ({register float limit __asm__("$f0")=water-depth;limit;}) && depth < hero->waterDepth && (type != HERO_TYPE_JUMP || hero->jump.descend))
				below = 1;
			if (below)
				transition = 1;
		}
	}
	s32 state = hero->state;
	if (state == HERO_STATE_WATER_JUMP && hero->jump.descend) {
		float wh = hero->ground.waterHeight;
		float pz;
		HERO_LOAD_FLOAT(pz, ((vec4f *)&hero->pos)->z);
		float k = 0.7f;
		s32 check;
		if (pz < wh - k)
			check = 1;
		else
			check = ({
				union {
					s32 i;
					float f;
				} u;
				u.i = 0;
				register float bit __asm__("$3") = u.f;
				u.f = bit;
				u.i;
			});
		if (check)
			transition = 1;
	}
	if ((u32)(type - HERO_TYPE_SWIM) > 1 && type != HERO_TYPE_GET_HIT && state != HERO_STATE_WATER_JUMP &&
		!(worldUpdateTime & 15)) {
		float height = 4.0f;
		if (worldUpdateTime % 63 == 0)
			height = 16.0f;
		GetGroundCollTestVecs(hero, top, bot, height, 1.3f, 0);
		if (CollLine_Fix(&top, &bot, 2, hero->pMoby, 0) && !CollHotspot()) {
			float amount = 0.01f;
			vec4 *ip = &CollOutput.ip;
			s128 start;
			float h;
			MobyInstance *moby;
			start = top.v;
			h = ((volatile vec4f *)ip)->z;
			HERO_LOAD_SURFACE_MOBY(moby, hero->pMoby);
			float height = h - amount;
			register vec4 *dst __asm__("$5") = &bot;
			register vec4 *src __asm__("$4") = &top;
			register s32 mask __asm__("$6") = 2;
			register s32 flags __asm__("$8") = 0;
			register s32 raw __asm__("$3");
			FLOAT_BITS_ORDERED(raw, height);
			register long bits __asm__("$2") = raw;
			register s128 value __asm__("vf2");
			VU0_OP("qmtc2.ni %1, %0" : "=j"(value) : "r"(bits));
			start = vecSetZ(start, value);
			top.v = start;
			if (!CollLine_Fix(src, dst, mask, moby, flags)) {
				if (hero->stateType == HERO_TYPE_DEATH || hero->hitPoints == 0.0f)
					enterState(hero, HERO_STATE_DROWN);
				else
					enterState(hero, HERO_STATE_IDLEUNDER);
				return 1;
			}
		}
	}
	if (transition) {
		s32 current = hero->stateType;
		if (current == HERO_TYPE_DEATH || hero->hitPoints == 0.0f) {
			void **vt = (void **)hero->__vtable;
			Hero *actor = hero;
			s32 state = HERO_STATE_DROWN;
			s32 first = 1;
			((s32 (*)(Hero *, s32, s32, bool, bool))vt[15])(actor, state, first, 0, 1);
			s32 timeout = 70;
			hero->timers.endDeathEarly = timeout;
		} else {
			void **vt = (void **)hero->__vtable;
			Hero *actor = hero;
			s32 state = HERO_STATE_IDLESURF;
			s32 first = 1;
			((s32 (*)(Hero *, s32, s32, bool, bool))vt[15])(actor, state, first, 0, 1);
		}
		PlaySound(hero, 3, 0);
	}
	return transition;
}

extern GAMECAMERA GameCamera[];
s32 UnderwaterTransitions(Hero *) __asm__("UnderwaterTransitions");

static inline s32 aboveWaterSurface(Hero *hero)
{
	float height = hero->ground.waterHeight;
	float z;
	HERO_LOAD_FLOAT(z, ((vec4f *)&hero->pos)->z);
	return height + 0.4f < z;
}

static inline s32 checkSwimExit(Hero *hero)
{
	if (!(u8)aboveWaterSurface(hero))
		goto submerged;
	if (hero->isLocal) {
		s32 slot = ((s32 (*)(Hero *))((void **)hero->__vtable)[19])(hero);
		GameCamera[slot].CamUnderWater = 0;
	}
	((s32 (*)(Hero *, s32, s32, bool, bool))((void **)hero->__vtable)[15])(hero, HERO_STATE_FALL, 1, false, true);
	return 1;
submerged:
	return 0;
}

GAME_SECTION(UnderwaterTransitions) s32 UnderwaterTransitions(Hero *hero)
{
	if (hero->stateType != HERO_TYPE_SWIM)
		return 0;
	return checkSwimExit(hero);
}

JUNK_ASM(func_0053C8C0, "\taddiu $29, $29, 0x10\n\tnop\n\taddiu $29, $29, 0x130\n\tnop\n\taddiu $29, $29, 0xf0\n\tnop\n\tlw $2, 0x2b0($2)\n\tnop\n\taddiu $29, $29, 0x20\n\tnop\n\taddiu $29, $29, 0x20\n\tnop\n\taddiu $29, $29, 0x10\n\tnop\n");

#include "LocalHero.h"
#include "GadgetBox.h"
#include "GameController.h"
#include "Vehicle.h"
#include "../mathutil.h"
#include "../mobyutil.h"
#include "../move.h"
#include "../path.h"
#include "../network/nw.h"
#include "../network/nwObjects.h"

struct GadgetEvent;
extern HeroAttackDef PlayerAttackDefs[11];

void Transitions(Hero *) __asm__("Transitions");

static inline s128 transitionMaxZ(s128 v, s128 other)
{
	VU0_OP("vmaxx.z %0, %0, %1x" : "+j"(v) : "j"(other));
	return v;
}

static inline s32 transitionState(Hero *hero, s32 state, s32 init, s32 arg, s32 update)
{
	return ((s32(**)(Hero *, s32, s32, s32, s32))hero->__vtable)[15](hero, state, init, arg, update);
}

float FastAddRots(float, float) __asm__("FastAddRots");
extern s32 Level, SphericalCageMatch, gameModeTimer;
extern float HeroDeathHeight, NtscPalSpeedPerSecAdjuster, NtscPalAccelPerSecAdjuster;
extern tTriMode tri_mode[];
s32 HandleDamage(Hero *, s32) __asm__("FUN_005185d0");
void HandleLockon(Hero *) __asm__("HandleLockon");
void KillLoopingSounds(Hero *) __asm__("KillLoopingSounds");
void MB_transAnim(MobyInstance *, s32, float, s32) __asm__("MB_transAnim");
s32 GetSpecialIdle(Hero *, s32 &) __asm__("GetSpecialIdle");
s32 MB_randRangeInt(s32, s32) __asm__("MB_randRangeInt");
void PlayBackpackIdle(Hero *) __asm__("PlayBackpackIdle");
void EndFiringAnim(Hero *) __asm__("EndFiringAnim");
void GetIdealThrustFromPad(Hero *, float, s32) __asm__("GetIdealThrustFromPad");
void CheckForSquattingYourAss(Hero *) __asm__("CheckForSquattingYourAss");
void GUI_NoInput(s32, s32) __asm__("GUI_NoInput");
s32 JumpOrSnapJumpCheck(Hero *, s32, s32) __asm__("JumpOrSnapJumpCheck");
float FastDiffRots(float, float) __asm__("FastDiffRots");
s32 OutsideStrafeDirTolerance(Hero *, float) __asm__("OutsideStrafeDirTolerance");
void PlayFootStep(Hero *, s32, s32, s32, s32) __asm__("PlayFootStep");
void Death(Hero *, bool) __asm__("Death");
float PredictLand(Hero *, float, float, float) __asm__("PredictLand");
void ScaleAnim(Hero *, float, float, float, float) __asm__("ScaleAnim");
void SnapAnim(Hero *, s32, s32) __asm__("SnapAnim");
s32 CheckFloorOkAhead(Hero *) __asm__("CheckFloorOkAhead");
s32 HandGadgetID(Hero *) __asm__("HandGadgetID");
s32 IdleCycleFiringTransition(Hero *) __asm__("IdleCycleFiringTransition");
void UpdateWalkAnim(Hero *) __asm__("UpdateWalkAnim");
void FPSCam_Reset(FpsCamVars &, vec4 &, float, float) __asm__("FPSCam_Reset");
void ScaleMotion(Hero *, float) __asm__("ScaleMotion");
s32 MayaFrameTrigger(Hero *, float) __asm__("MayaFrameTrigger");
void ThrowWrench(Hero *) __asm__("ThrowWrench");

static inline void prepareTransitionTaunt(Hero *hero, bool checkSquat)
{
	if (checkSquat && !hero->tauntOverrideTimer)
		CheckForSquattingYourAss(hero);
	hero->tauntOverrideTimer = 5;
	if (hero->isLocal)
		GUI_NoInput(((s32(**)(Hero *))hero->__vtable)[19](hero), 2);
}

#define checkWalkCamera(hero, scratch, flag) ({ \
	(flag) = true; \
	if (((hero)->previousState == HERO_STATE_LOOK || (hero)->previousState == HERO_STATE_TARGETING) && \
	    (hero)->timers.state < 24 && (hero)->ground.magnetic != 1) { \
		GetIdealThrustFromPad((hero), 1.0f, 0); \
		if (FastDiffRots((hero)->turn.ideal, (hero)->camRot.z) > 1.2217305f) { \
			s128 camera = (hero)->camPos.v; \
			s128 unit = vecOneFree(); \
			s128 position = (hero)->pos.v; \
			s128 diff = vecSub3Free(position, camera); \
			s128 len = vecSum3Free(unit, vecSquareSelfFree(diff)); \
			qSqrt(len); \
			vecStore((scratch)[0].v, len); \
			s128 magnitude = qWaitRead(); \
			float threshold = 2.5f; \
			float distance = vecLowFloat(vecToGprFree(magnitude)); \
			(scratch)[1].v = magnitude; \
			if (distance < threshold) \
				(flag) = false; \
		} \
	} \
})

static inline void playWalkFootsteps(Hero *hero)
{
	s32 groundType = hero->hotspots.groundType;
	PlayFootStep(hero, groundType, 0, 0, 30);
	PlayFootStep(hero, groundType, 1, 0, 30);
}

s128 VecLimitLen3(s128, float) __asm__("VecLimitLen3");
s32 CheckWall(Hero *, float, float, float *) __asm__("CheckWall");
bool GUI_IsRadarSelectActive(s32) __asm__("GUI_IsRadarSelectActive");
extern u8 ScreenColorEffect[];


extern GameData g_GameControllerData;
extern nwGameOptions_t *g_NW_GameOptions;
extern s32 g_gameRules, Level, mf_activeMissionIndex, mf_missionStatus, mf_deathsInMission;
extern Hero *g_Hero[];
extern char D_003392F8[], D_220D48[], D_220D58[];
extern u8 D_1711A8[];
typedef struct transitionGame {
	/* 0x00 */ Guber base;
	/* 0x18 */ s32 m_ResetWorld;
} transitionGame_t;
extern transitionGame_t TheGame;
void QueueRespawnHelpMess(Hero *) __asm__("QueueRespawnHelpMess");
void Resurrect(Hero *) __asm__("Resurrect");
void GUI_CancelRadarSelect(s32) __asm__("GUI_CancelRadarSelect");
s32 GUI_GetPlayerScreenMode(s32) __asm__("GUI_GetPlayerScreenMode");
s32 GUI_GetState(s32) __asm__("GUI_GetState");
bool GUI_IsRadarNodeSelected(s32) __asm__("GUI_IsRadarNodeSelected");
void GUI_PrintTimer(s32, char *, s32) __asm__("GUI_PrintTimer");
void FadeToBlack(s32, s32) __asm__("FadeToBlack");
void GuiMain_PlaySound(s32) __asm__("GuiMain_PlaySound");
s32 MB_NumValidRespawnNodes(s32) __asm__("MB_NumValidRespawnNodes");
void GUI_RadarSetSelectPrompt(s32, char *) __asm__("GUI_RadarSetSelectPrompt");
void GUI_PrintPrompt(s32, char *) __asm__("GUI_PrintPrompt");
void GUI_RadarSetSelectInstructions(s32, char *) __asm__("GUI_RadarSetSelectInstructions");
void Help_QueueMessageOnce(s16, s16, s32) __asm__("Help_QueueMessageOnce");
void MB_SelectRespawnNode() __asm__("MB_SelectRespawnNode");
void MB_ValidateRespawnNode() __asm__("MB_ValidateRespawnNode");
void GUI_RadarSelect(s32, s32, void (*)(), void (*)(), s32, void *) __asm__("GUI_RadarSelect");
void HudInfo_SetPromptLerp(s32, float) __asm__("HudInfo_SetPromptLerp");
char *msg_string(s32) __asm__("msg_string");
LocalHero *GB_GetLocalHeroFromSlot(s32) __asm__("GB_GetLocalHeroFromSlot");
void *MobyGetInterface(s32, s32, s32) __asm__("MobyGetInterface___dupe2");
int sprintf(char *, const char *, ...) __asm__("sprintf");

static inline s32 transitionSlot(Hero *hero)
{
	return ((s32(**)(Hero *))hero->__vtable)[19](hero);
}
extern s32 PlayerWalkStartFrames[2] __asm__("D_220BC0");

#include "../missionfunc.h"
extern s32 SphericalWorld, gameMode;
extern u8 D_21DE3C;
void DeIceMe(Hero *) __asm__("DeIceMe");
TargetVars *MB_getTargetVars(MobyInstance *) __asm__("MB_getTargetVars");
SpawnPointData *MF_GetBestSpawnPoint(Hero *) __asm__("MF_GetBestSpawnPoint");
void Warp(Hero *, vec4 &, vec4f &, s32, s32, s32, bool, bool) __asm__("Warp");
s32 CrouchJumpTransitions(Hero *) __asm__("CrouchJumpTransitions");


extern COLLOUTPUT CollOutput;
float FastSubRots(float, float) __asm__("FastSubRots");
s32 MB_MayaFrameTrigger(MobyInstance *, float) __asm__("MB_MayaFrameTrigger");
s32 UpdateLedge(Hero *, vec4 &, vec4f &, HeroLedge *) __asm__("UpdateLedge");
void DecHitPoints(Hero *, float) __asm__("DecHitPoints");
s32 CollSphere_Fix(vec4 *, float, s32, MobyInstance *) __asm__("CollSphere_Fix");
float MB_computeLobVelocity(vec4, vec4, float, float, s32 *) __asm__("MB_computeLobVelocity");
float MB_getJumpPeak(vec4, vec4, float, s32 *) __asm__("MB_getJumpPeak");
float GetJumpPeak(Hero *, vec4 &, vec4 &, float, s32 *) __asm__("GetJumpPeak");
float RelativeZComponent(Hero *, vec4 &) __asm__("RelativeZComponent");
s32 GetPathPoint(Path *, vec4 &, s32 &, float &, float, s32) __asm__("GetPathPoint");
s32 NearestPointOnPath(Path *, vec4 &, vec4 &, s32 &, float &, float, s32, float, float) __asm__("NearestPointOnPath");
s32 CheckGrindAtPos(Hero *, vec4, Path *&, vec4 &, s32 &, float &, s32 &, Path *, Path *,
                    s32) __asm__("CheckGrindAtPos");

// vecSinCos loses the result register used by grind and ledge checks.
#define transitionSinCos(pair, arg) \
	VU0_ASM("vcallms %2\n\tqmfc2.i %0, %1" : "=r"(pair), "+j"(arg) : "i"(VU0_SIN_COS))
#define addTransitionOffset(pos, offset) \
	VU0_OP("vadd.xy %0,%0,%1" : "+j"(pos) : "j"(offset))

// Ledge probes need the ordered add to keep the packed offset ahead of the call arguments.
#define addTransitionOffsetOrdered(pos, offset) \
	VU0_ASM("vadd.xy %0,%0,%1" : "+j"(pos) : "j"(offset))

// Keep the probe in the caller so its address is formed after the VU call.
#define probeLedge(hero, probe, angle) ({ \
	register s32 bits __asm__("$3"); \
	FLOAT_BITS_ORDERED(bits, (angle)); \
	register float distance __asm__("$f1") = .3f; \
	register s128 pair __asm__("$3"); \
	register s128 arg __asm__("vf15") = vecFromBits(bits); \
	register s128 pos __asm__("vf1") = (probe).v; \
	transitionSinCos(pair, arg); \
	register vec4 *testPoint __asm__("$5") = &(probe); \
	register float sine __asm__("$f2") = vecLowFloatOrdered(pair); \
	float cosine = vecYFloat(pair); \
	vec4f &trig = *(vec4f *)&scratch[0]; \
	float sy = cosine * distance; \
	float sx = sine * distance; \
	register vec4f *rotation __asm__("$6") = &(hero)->rot; \
	trig.x = sine; \
	register s32 x __asm__("$8"); \
	FLOAT_BITS_ORDERED(x, sx); \
	register s32 y __asm__("$7"); \
	FLOAT_BITS_REG(y, sy); \
	register s128 xy __asm__("$2"); \
	MMI_ASM("pextlw %0, %1, %2" : "=r"(xy) : "r"(x), "r"(y)); \
	((vec4f &)scratch[0]).y = cosine; \
	s128 packed = wordsClearHigh(xy); \
	register Hero *actor __asm__("$4") = (hero); \
	s128 offset = vecFromBits(packed); \
	register HeroLedge *result __asm__("$7") = 0; \
	addTransitionOffsetOrdered(pos, offset); \
	(probe).v = pos; \
	UpdateLedge(actor, *testPoint, *rotation, result); \
})

void SetDust(Hero *, s16, u8, u8, u8, float, float) __asm__("SetDust");
void PlayJumpLandSound(Hero *) __asm__("PlayJumpLandSound");
void ScaleRelativeZ(Hero *, vec4 &, vec4 &, float) __asm__("ScaleRelativeZ");
extern float PlayerWalkSpeedTable[2][4];
extern s32 D_220BC4;
extern float D_3D3870[];
float MB_randRot() __asm__("MB_randRot");
void srand(u32) __asm__("srand");
void SpawnWaterSplash(Hero *, s32, s32, s32) __asm__("SpawnWaterSplash");
s32 GetSnapJumpDir(Hero *) __asm__("GetSnapJumpDir");
float Delt(float &, float, float) __asm__("Delt");
s32 GetSnapJumpSnapWindow(Hero *) __asm__("GetSnapJumpSnapWindow");
void KillSoundByID(Hero *, s32) __asm__("KillSoundByID");
void JumpLandTransitions(Hero *) __asm__("JumpLandTransitions");

static inline s128 transitionRotateDirection(s128 q, s128 dir, s128 scale)
{
	s128 temp;
	VU0_ASM("vmulx.xyzw %0, %0, %1x" : "+j"(q) : "j"(scale));
	VU0_ASM("vopmula.xyz ACC, %2, %0\n\tvmsubaw.xyz ACC, %0, %2w\n\tvopmsub.xyz %1, %0, %2\n\tvopmula.xyz ACC, "
	        "%2, %1\n\tvmaddaw.xyz ACC, %0, vf0w\n\tvopmsub.xyz %0, %1, %2" : "+j"(dir),
	        "=&j"(temp) : "j"(q));
	return dir;
}

// Share the two VU spill slots across mutually exclusive state checks.
#define transitionLength(vec, sumScratch, magnitude) ({ \
	s128 squared = vecSquareSelfFree((vec)); \
	s128 sum = vecSum3Free(vecOneFree(), squared); \
	qSqrt(sum); \
	vecStore((sumScratch).v, sum); \
	s128 result = qWaitRead(); \
	(magnitude).v = result; \
	result; \
})

#define walkTargetDistance(hero, spherical, sumScratch, magnitude, threshold, limit) ({ \
	s128 destination = (hero)->walkToPos.idealPos.v; \
	s128 diff = vecSub3Free((hero)->pos.v, destination); \
	s128 square = vecSquareFree(diff); \
	s128 sum = (spherical) ? vecSum3Free(vecOneFree(), square) : vecSum2Free(square); \
	qSqrt(sum); \
	vecStore((sumScratch).v, sum); \
	qWait(); \
	s128 value = qRead(); \
	(limit) = (threshold); \
	s128 bits = vecToGprFree(value); \
	(magnitude).v = value; \
	vecLowFloat(bits); \
})

/* Transitions is compiled from heroStateTransitions.c. */

#undef checkWalkCamera
#undef transitionLength
#undef probeLedge
#undef transitionSinCos
#undef addTransitionOffset
#undef addTransitionOffsetOrdered
#undef walkTargetDistance
