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
char *D_220D40 GAME_GP_DATA = 0;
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

/* Not byte-exact yet: 132 instruction words differ from retail. */
GAME_SECTION(Transitions) void Transitions(Hero *hero)
{
	vec4 scratch[5];
	MobyInstance *pMoby = hero->pMoby;
	s32 stateType = hero->stateType;
	register s32 sub __asm__("$6") = static_cast<volatile __typeof__(hero->subState) &>(hero->subState);
	s32 subState = sub;
	register s32 seq __asm__("$7") = static_cast<volatile __typeof__(pMoby->animSeqId) &>(pMoby->animSeqId);
	s32 seqState = seq;

	if (HandleDamage(hero, 1))
		goto finish;
	HandleLockon(hero);
	if (hero->hitPoints <= 0.0f) {
		if (!hero->isLocal) {
			s64 connected = 0;
			if (hero && hero->state != HERO_STATE_DROPPED && hero->pNetPlayer) {
				register bool valid __asm__("$2") = hero->pNetPlayer->pNetPlayerData != 0;
				connected = valid;
			}
			if ((u8)connected && !(hero->pNetPlayer->pNetPlayerData->hitPoints <= 0.f))
				goto checkGadgets;
		}
		s32 state = hero->state;
		if ((u32)state < HERO_STATE_SKID || state == HERO_STATE_CHARGE || state == HERO_STATE_BOLT_CRANK ||
		    state == HERO_STATE_TARGETING || state == HERO_STATE_JUMP || state == HERO_STATE_FLIP_JUMP ||
		    state == HERO_STATE_WALL_JUMP || state == HERO_STATE_WATER_JUMP || state == HERO_STATE_LEDGE_GRAB ||
		    state == HERO_STATE_LEDGE_IDLE || state == HERO_STATE_COMBO_ATTACK || state == HERO_STATE_FLAIL_ATTACK ||
		    state == HERO_STATE_TAUNT_SQUAT || state == HERO_STATE_TAUNT_ASSPOINT ||
		    state == HERO_STATE_TAUNT_ASSRUB || state == HERO_STATE_SWING)
			goto enterDeath;
	}
	goto checkGadgets;
enterDeath:
	transitionState(hero, HERO_STATE_DEATH, 1, 0, 1);
	goto finish;
checkGadgets:
	if (GadgetTransitions(hero))
		goto finish;
	if (g_gameType != 1 && (SwimSurfTransition(hero) || UnderwaterTransitions(hero)))
		goto finish;
	if (((hero->pPad->bitsOn & Pad_MappedPad(16, 0)) ||
	     (hero->pPad->hudBitsOn & Pad_MappedPad(16, 0))) &&
	    hero->gadgets[0].unEquipStatus != 2 && !tri_mode[hero->mpIndex].mode && gameModeTimer >= 8) {
		s32 looking =
		    hero->state == HERO_STATE_LOOK || hero->state == HERO_STATE_TARGETING ||
		    hero->lookAndThrowWrench || hero->lookAndGetHit;
		if (!(u8)looking && hero->stateType != HERO_TYPE_DEATH && !hero->forceSwingSwitch &&
		    (!hero->gadgetsOff || hero->timers.allowQuickSelect) &&
		    (!hero->wrenchOnly || hero->timers.allowQuickSelect))
			hero->hudHealthTimer = 360;
	}
	{
		u64 belowDeathHeight = 0;
		if (vecZFloat(hero->pos.v) < HeroDeathHeight && hero->ground.dist > 2.0f && !hero->inBaseHack) {
			s32 state = hero->state;
			if (state != HERO_STATE_DEATH_FALL && state != HERO_STATE_WAIT_FOR_RESURRECT &&
			    state != HERO_STATE_ICEWATER_FREEZE && state != HERO_STATE_DEATHSAND_SINK) {
				register bool valid __asm__("$2") = state != HERO_STATE_VEHICLE;
				belowDeathHeight = valid;
			}
		}
		if (belowDeathHeight & 0xff) {
			if (Level % 20 == 5) {
				transitionState(hero, HERO_STATE_DEATHSAND_SINK, 1, 0, 1);
				goto finish;
			}
			transitionState(hero, HERO_STATE_DEATH_FALL, 1, 0, 1);
			goto finish;
		}
	}

	switch (hero->state) {
	case HERO_STATE_IDLE: {
		if (!hero->tauntOverrideTimer)
			LookmodeTransition(hero);
		hero->lockOn.strafingBack = 0;
		s32 allowSpecial = 1;
		if (hero->gadgets[3].state == 2) {
			MobyInstance *backpack = hero->gadgets[3].pMoby;
			if (backpack && (backpack->animFlags & 2) && backpack->animSeqId != 1)
				MB_transAnim(backpack, 1, 0.0f, 7);
			backpack = hero->gadgets[3].pMoby2;
			if (backpack && (backpack->animFlags & 2) && backpack->animSeqId != 1)
				MB_transAnim(backpack, 1, 0.0f, 7);
		}
		if (hero->gadgets[0].id == 5)
			allowSpecial = 0;
		if (pMoby->animSeqId == CoreIdle(hero, 0) && allowSpecial) {
			s32 idle;
			if (GetSpecialIdle(hero, idle)) {
				hero->timers.idle = 120;
				hero->specialIdleID = idle;
				HeroSpecialIdleDef *def = &hero->SpecialIdles[idle];
				def->repeatTimer = (s32)(def->minRepeatTime * 60.0f);
				TransAnim(hero, def->anim, 0, 12.0f, 0);
			}
		} else if (hero->anim.flags & 2) {
			bool cycling = hero->firing && hero->cycleFiring && hero->pMoby->animSeqId == hero->firingAnim;
			if (!cycling) {
				hero->firing = 0;
				if (hero->pMoby->animSeqId == hero->firingAnim) {
					if (hero->gadgets[0].id == 3) {
						TransAnim(hero, 62, 0, -2.0f, 0);
						MB_transAnim(hero->gadgets[0].pMoby, 4, 0.0f, -2);
					} else
						TransAnim(hero, CoreIdle(hero, 0), 0, -2.0f, 0);
				} else
					TransAnim(hero, CoreIdle(hero, 0), 0, -2.0f, 0);
			}
		}
		if (hero->timers.state > 10 && hero->gadgets[3].pMoby2 && hero->gadgets[3].pMoby2->animSeqId == 1 &&
		    FastDecTimer(hero->clankIdleTimer) && hero->tweaker[3].rot.z < 0.55850536f &&
		    hero->tweaker[3].rot.y < 0.34906584f && hero->gadgets[3].state == 2) {
			hero->clankIdleTimer = MB_randRangeInt(110, 270);
			PlayBackpackIdle(hero);
		}
		if (hero->firing && !hero->anim.interping && hero->cycleFiring && !hero->raisedGunArm) {
			s32 id = hero->gadgets[0].state == 2 ? hero->gadgets[0].id : -1;
			if (id != hero->firingGadget)
				EndFiringAnim(hero);
			else {
				s32 full = (s16)GadgetBox::GetGadgetDef(id, 0).fullFireAnim;
				if (hero->pMoby->animSeqId != full) {
					hero->firingAnim = full;
					TransAnim(hero, full, 0, -4.0f, 0);
				}
			}
		}
		GetIdealThrustFromPad(hero, 1.0f, 0);
		if (hero->hotspots.noStand && !hero->ground.offAny) {
			transitionState(hero, HERO_STATE_SLOPESLIDE, 1, 0, 1);
			goto finish;
		}
		if (hero->ground.offGood >= 5 && hero->ground.dist > 0.4f) {
			if (hero->previousState != HERO_STATE_GLIDE || hero->timers.state >= 15) {
				transitionState(hero, HERO_STATE_FALL, 1, 0, 1);
				goto finish;
			}
			break;
		}
		if (hero->timers.noInput)
			break;
		s32 mode = g_gameType;
		if (mode == 1) {
			u32 button = bootSettings.FirstPersonModeOn[hero->mpIndex] ? 1 : 4;
			if ((Pad_NonLaggedBits(hero->pPad) & button) && hero->state != HERO_STATE_LOOK &&
			    hero->state != HERO_STATE_TARGETING) {
				if (Pad_NonLaggedBits(hero->pPad) & 0x20) {
					prepareTransitionTaunt(hero, true);
					transitionState(hero, HERO_STATE_TAUNT_SQUAT, 1, 0, 1);
					goto finish;
				} else if (Pad_NonLaggedBits(hero->pPad) & 0x10) {
					prepareTransitionTaunt(hero, true);
					transitionState(hero, HERO_STATE_TAUNT_ASSPOINT, 1, 0, 1);
					goto finish;
				} else if (Pad_NonLaggedBits(hero->pPad) & 0x40) {
					prepareTransitionTaunt(hero, true);
					transitionState(hero, HERO_STATE_TAUNT_ASSRUB, 1, 0, 1);
					goto finish;
				}
			}
		}
		bool jumpAllowed = true;
		if ((hero->previousState == HERO_STATE_LOOK || hero->previousState == HERO_STATE_TARGETING) && hero->timers.state <= 4)
			jumpAllowed = false;
		if (jumpAllowed) {
			if (hero->ground.magnetic == 1)
				goto magneticJump;
			if (JumpOrSnapJumpCheck(hero, hero->timers.noJumpLookBack ? 1 : 7, 0))
				break;
		}
		if (hero->ground.magnetic == 1) {
		magneticJump:
			if (!SphericalCageMatch && PadRingBitsOn(Pad_MappedPad(0x40, hero->mpIndex), 7, 0, hero->pPad)) {
				transitionState(hero, HERO_STATE_MAGNE_JUMP, 1, 0, 1);
				goto finish;
			}
		}
		Pad_MappedPad(8, hero->mpIndex);
		if (hero->grind.valid) {
			transitionState(hero, HERO_STATE_GRIND, 1, 0, 1);
			goto finish;
		}
		bool walkOk;
		checkWalkCamera(hero, scratch, walkOk);
		s32 center = OutsideStrafeDirTolerance(hero, 0.17453292f);
		if (walkOk && (center || hero->stickStrength > 0.22f)) {
			playWalkFootsteps(hero);
			transitionState(hero, HERO_STATE_WALK, 1, 0, 1);
			goto finish;
		}
		break;
	}
	case HERO_STATE_TAUNT_SQUAT:
	case HERO_STATE_TAUNT_ASSPOINT:
	case HERO_STATE_TAUNT_ASSRUB: {
		if (hero->anim.flags & 2)
			transitionState(hero, HERO_STATE_IDLE, 1, 0, 1);
		if (hero->ground.offGood >= 5 && hero->ground.dist > 0.4f) {
			if (hero->previousState != HERO_STATE_GLIDE || hero->timers.state >= 15) {
				transitionState(hero, HERO_STATE_FALL, 1, 0, 1);
				goto finish;
			}
			break;
		}
		bool allowWalk;
		checkWalkCamera(hero, scratch, allowWalk);
		s32 center;
		center = OutsideStrafeDirTolerance(hero, 0.17453292f);
		if (allowWalk && (center || hero->stickStrength > 0.22f)) {
			playWalkFootsteps(hero);
			transitionState(hero, HERO_STATE_WALK, 1, 0, 1);
			goto finish;
		}
		{
			u32 button = 1;
			if (!bootSettings.FirstPersonModeOn[hero->mpIndex])
				button = 4;
			if ((Pad_NonLaggedBits(hero->pPad) & button) && hero->state != HERO_STATE_LOOK &&
			    hero->state != HERO_STATE_TARGETING) {
				if (Pad_NonLaggedBits(hero->pPad) & 0x20) {
					prepareTransitionTaunt(hero, false);
					transitionState(hero, HERO_STATE_TAUNT_SQUAT, 1, 0, 1);
					goto finish;
				} else if (Pad_NonLaggedBits(hero->pPad) & 0x10) {
					prepareTransitionTaunt(hero, false);
					transitionState(hero, HERO_STATE_TAUNT_ASSPOINT, 1, 0, 1);
					goto finish;
				} else if (Pad_NonLaggedBits(hero->pPad) & 0x40) {
					prepareTransitionTaunt(hero, false);
					transitionState(hero, HERO_STATE_TAUNT_ASSRUB, 1, 0, 1);
					goto finish;
				}
			}
			bool walkOk = true;
			if ((hero->previousState == HERO_STATE_LOOK || hero->previousState == HERO_STATE_TARGETING) &&
			    hero->timers.state < 24 && hero->ground.magnetic != 1) {
				GetIdealThrustFromPad(hero, 1.0f, 0);
				if (FastDiffRots(hero->turn.ideal, hero->camRot.z) > 1.2217305f) {
					s128 camera = hero->camPos.v;
					s128 position = hero->pos.v;
					s128 diff = vecSub3Free(position, camera);
					s128 squared = vecSquareSelfFree(diff);
					s128 sum = vecSum3Free(vecOneFree(), squared);
					qSqrt(sum);
					vecStore(scratch[0].v, sum);
					s128 result = qWaitRead();
					float threshold = 2.5f;
					float distance = vecLowFloat(vecToGprFree(result));
					scratch[1].v = result;
					if (distance < threshold)
						walkOk = false;
				}
			}
			s32 strafeCenter = OutsideStrafeDirTolerance(hero, 0.17453292f);
			if (!walkOk)
				break;
			if (!(strafeCenter || hero->stickStrength > 0.22f))
				break;
			s32 ground = hero->hotspots.groundType;
			PlayFootStep(hero, ground, 0, 0, 30);
			PlayFootStep(hero, ground, 1, 0, 30);
		}
		transitionState(hero, HERO_STATE_WALK, 1, 0, 1);
		goto finish;
	}
	case HERO_STATE_DEATH:
	case HERO_STATE_DROWN:
	case HERO_STATE_ELECTRIC_DEATH:
	case HERO_STATE_ELECTRIC_DEATH_UNDER:
	case HERO_STATE_DEATH_NO_FALL: {
		bool special = hero->state != HERO_STATE_DEATH && hero->state != HERO_STATE_DEATH_NO_FALL;
		if ((hero->anim.flags & 2) || hero->holdingDeathAnim) {
			s32 delay = 80;
			if (g_gameType == 1)
				delay = 1;
			if (hero->timers.holdDeathPose) {
				hero->anim.speed = 0.0f;
				hero->holdingDeathAnim = 1;
				FastDecTimer(hero->timers.holdDeathPose);
			} else if (hero->timers.state > delay)
				Death(hero, special);
			return;
		}
		if (FastDecTimer(hero->timers.endDeathEarly) == 2)
			Death(hero, special);
		break;
	}
	case HERO_STATE_WAIT_FOR_RESURRECT: {
		s32 localFlag = hero->isLocal;
		u64 localPlayer = localFlag;
		if (!localFlag) {
			if (hero->anim.flags & 2)
				hero->anim.speed = 0.0f;
			return;
		}
		s32 gameType = g_gameType;
		if (gameType == 1 &&
		    (g_GameControllerData.gameIsOver || hero->timers.resurrectWait < 0 ||
		     g_NW_GameOptions->gameFlags[36] < 0) && (u8)localPlayer) {
			if (GUI_IsRadarSelectActive(transitionSlot(hero)))
				GUI_CancelRadarSelect(transitionSlot(hero));
			return;
		}
		if (g_gameType || g_gameRules != 1) {
			if (hero->timers.resurrectWait) {
				if (g_gameType == 1 && hero->isLocal && hero->timers.resurrectWait % 60 == 0)
					GuiMain_PlaySound(28);
				FastDecTimer(hero->timers.resurrectWait);
				if (g_gameType == 1) {
					register Hero *actor __asm__("$4") = hero;
					if (!hero->isLocal)
						return;
					s32 slot = ((s32(**)(Hero *))hero->__vtable)[19](actor);
					static_cast<char *volatile &>(D_220D40) = D_003392F8;
					if (!hero->timers.resurrectWait)
						GuiMain_PlaySound(28);
					if (GUI_GetPlayerScreenMode(slot) == 3 || GUI_GetPlayerScreenMode(slot) == 4)
						D_220D40 = D_003392F8 + slot * 128;
					s32 frames = hero->timers.resurrectWait;
					s32 seconds = frames / 60;
					s32 hundredths = (s32)(frames / 60.f * 100.f) % 100;
					sprintf(D_220D40, D_220D48, msg_string(0x25fb), seconds, hundredths);
					s32 nodes = MB_NumValidRespawnNodes(slot);
					if (GUI_IsRadarSelectActive(slot) && nodes < 1)
						GUI_CancelRadarSelect(slot);
					if (GUI_IsRadarSelectActive(slot)) {
						GUI_RadarSetSelectPrompt(slot, D_220D40);
						GUI_RadarSetSelectInstructions(slot, nodes >= 2 ? msg_string(0x25fa) : D_220D58);
						if (nodes >= 2)
							Help_QueueMessageOnce(0x333d, 0x788, 2);
					} else {
						bool selecting = false;
						LocalHero *local = GB_GetLocalHeroFromSlot(slot);
						if (local->pRespawnDest && local->pRespawnDest->oClass == 0x2075) {
							typedef s32 (*teamFn_t)(MobyInstance *);
							teamFn_t *iface = (teamFn_t *)MobyGetInterface(0x2075, 0, 36);
							if (iface && *iface && local->mpTeam != (*iface)(local->pRespawnDest)) {
								local->pRespawnDest = 0;
								if (nodes > 0) {
									GUI_RadarSetSelectPrompt(slot, D_220D40);
									GUI_RadarSetSelectInstructions(slot, nodes >= 2 ? msg_string(0x25fa) : D_220D58);
									selecting = true;
									GUI_RadarSelect(slot, 16, MB_SelectRespawnNode, MB_ValidateRespawnNode, 3, 0);
								}
							}
						}
						if (!selecting)
							GUI_PrintPrompt(slot, D_220D40);
					}
					HudInfo_SetPromptLerp(slot, 2.0f);
				}
			} else if (g_gameType == 1) {
				register Hero *actor __asm__("$4") = hero;
				if (!hero->isLocal)
					return;
				s32 slot = ((s32(**)(Hero *))hero->__vtable)[19](actor);
				if (GUI_IsRadarSelectActive(slot) && MB_NumValidRespawnNodes(slot) < 1)
					GUI_CancelRadarSelect(slot);
				if (GUI_IsRadarSelectActive(slot))
					GUI_RadarSetSelectPrompt(slot, msg_string(0x12a5));
				else {
					LocalHero *local = GB_GetLocalHeroFromSlot(slot);
					if (local && !local->pRespawnDest)
						GUI_PrintPrompt(slot, msg_string(0x12a5));
				}
			}
			if (!hero->isLocal)
				return;
			s32 slot = transitionSlot(hero);
			bool ready = false;
			if (GUI_GetState(slot) != 2)
				ready = ((hero->pPad->bitsOn >> 6) & 1);
			if (g_gameType == 1) {
				LocalHero *local = GB_GetLocalHeroFromSlot(slot);
				if (local && local->pRespawnDest)
					ready = true;
			}
			if (hero->timers.resurrectWait || !ready)
				return;
			if (GUI_IsRadarSelectActive(slot)) {
				if (!GUI_IsRadarNodeSelected(slot))
					GUI_CancelRadarSelect(slot);
			} else {
				QueueRespawnHelpMess(hero);
				Resurrect(hero);
			}
			return;
		}
		if (hero->timers.resurrectWait) {
			FastDecTimer(hero->timers.resurrectWait);
			if (Level != 30 || mf_activeMissionIndex != 4)
				GUI_PrintTimer(hero->mpIndex, msg_string(0x25fb), hero->timers.resurrectWait);
			else {
				hero->timers.resurrectWait = 100;
				mf_missionStatus = 2;
			}
			register transitionGame_t *game __asm__("$22") = &TheGame;
			s32 waiting = HERO_STATE_WAIT_FOR_RESURRECT;
			s32 reset = 1;
			Hero **player = &g_Hero[1];
			register s32 remaining __asm__("$16") = 9;
			register Hero *other __asm__("$3") = g_Hero[0];
			do {
				if (other && other != hero && other->state == waiting) {
					mf_deathsInMission = static_cast<volatile s32 &>(mf_deathsInMission) + 1;
					FadeToBlack(16, 0);
					game->m_ResetWorld = reset;
					D_1711A8[0x11] = reset;
				}
				if (--remaining < 0)
					break;
				other = *player++;
			} while (1);
		} else {
			QueueRespawnHelpMess(hero);
			Resurrect(hero);
			hero->timers.postHitInvinc = 47;
		}
		return;
	}
	case HERO_STATE_IDLESURF: {
		if (!hero->timers.noWaterJump && PadRingBitsOn(Pad_MappedPad(64, hero->mpIndex), 8, 0, hero->pPad) &&
		    hero->timers.state > 10) {
			transitionState(hero, HERO_STATE_WATER_JUMP, 1, 0, 1);
			goto finish;
		}
		hero->wrenchOnly = 1;
		if (hero->inShallowWater && hero->waterDepth < 0.4f &&
		    ((s32(**)(Hero *, s32, s32, s32, s32))hero->__vtable)[15](hero, HERO_STATE_IDLE, 0, 0, 1))
			TransAnim(hero, CoreIdle(hero, 0), 0, 18.0f, 0);
		if (hero->stickStrength > 0.2f && hero->timers.state > 10) {
			transitionState(hero, HERO_STATE_SWIMSURF, 1, 0, 1);
			goto finish;
		}
		break;
	}
	case HERO_STATE_SWIMSURF: {
		if (!hero->timers.noWaterJump && PadRingBitsOn(Pad_MappedPad(64, hero->mpIndex), 8, 0, hero->pPad)) {
			transitionState(hero, HERO_STATE_WATER_JUMP, 1, 0, 1);
			goto finish;
		}
		if (hero->inShallowWater && hero->waterDepth < 0.7f) {
			transitionState(hero, HERO_STATE_WADE, 0, 0, 1);
			s32 anim = !((s32 *)hero->pMoby->pClass)[0x74 / 4] ? 6 : 11;
			TransAnim(hero, anim, 0, 17.0f, 0);
			s32 bits = fastZeroOrdered();
			register s128 behavior __asm__("vf1") = hero->move.behavior.v;
			s128 zero = vecFromBits(bits);
			hero->move.behavior.v = vecSetZFree(behavior, zero);
			hero->move.actual.v = vecSetZFree(hero->move.actual.v, zero);
		}
		if (hero->stickStrength < 0.1f && hero->thrust.actual == 0.0f && !hero->surf.minSwimTimer) {
			transitionState(hero, HERO_STATE_IDLESURF, 1, 0, 1);
			goto finish;
		}
		break;
	case HERO_STATE_GET_HIT_SURF:
		if (hero->timers.state > 50) {
			transitionState(hero, HERO_STATE_IDLESURF, 0, 0, 1);
			goto finish;
		}
		break;
	}
	case HERO_STATE_JUMP_ATTACK: {
		HeroAttackDef *def;
		s32 window;
		if (hero->state == HERO_STATE_JUMP_ATTACK) {
			float predicted =
			    PredictLand(hero, 60.0f, NtscPalAccelPerSecAdjuster * 130.0f * hero->heroSpeedAdjuster, -1.0f);
			s16 offGood = hero->ground.offGood;
			register s32 frames __asm__("$3") = (s32)predicted;
			s32 landFrame = 26;
			if (offGood && frames >= 16)
				hero->anim.speed = 0.01f;
			else if (hero->attack.descend == 0.0f)
				hero->anim.speed = 0.33f;
			else if (hero->attack.descend != 0.0f && hero->ground.offGood && frames &&
			         (float)landFrame - hero->anim.mayaFrm > 1.0f) {
				ScaleAnim(hero, (float)landFrame, (float)frames, 0.5f, -1.0f);
				if (hero->ground.dist < 0.7f)
					hero->anim.speed = hero->anim.speed >? 0.75f;
			} else if (!hero->ground.offGood && hero->anim.mayaFrm < (float)landFrame)
				hero->anim.speed = 2.f;
			else
				hero->anim.speed = 1.f;
		}
		def = &PlayerAttackDefs[hero->attack.id];
		window = ((s32)hero->anim.mayaFrm - def->inputFrm) * 2;
		if (hero->ground.onGood && hero->anim.mayaFrm > def->jumpTransFrm) {
			if (hero->anim.interping)
				break;
			if (PadRingBitsOn(Pad_MappedPad(64, hero->mpIndex), window, 0, hero->pPad))
				goto attackJump;
		}
		if (!hero->anim.interping && hero->anim.mayaFrm > def->etcTransFrm) {
			transitionState(hero, HERO_STATE_IDLE, 0, 0, 1);
			goto finish;
		}
		break;
	case HERO_STATE_FLAIL_ATTACK:
		if (hero->gadgets[0].id != 15) {
			transitionState(hero, HERO_STATE_IDLE, 1, 0, 1);
			goto finish;
		}
	}
	// Fall through to the combo input window.
	case HERO_STATE_COMBO_ATTACK:
	case HERO_STATE_THROW_ATTACK: {
		HeroAttackDef *def;
		s32 window;
		def = &PlayerAttackDefs[hero->attack.id];
		window = ((s32)hero->anim.mayaFrm - def->inputFrm) * 2;
		if (hero->state == HERO_STATE_THROW_ATTACK)
			window = 8;
		if (hero->ground.onGood && !hero->lookAndThrowWrench && hero->anim.mayaFrm > def->jumpTransFrm &&
		    !hero->anim.interping && (hero->state != HERO_STATE_THROW_ATTACK || hero->ground.magnetic != 1) &&
		    PadRingBitsOn(Pad_MappedPad(64, hero->mpIndex), window, 0, hero->pPad))
			goto attackJump;
		if (!hero->anim.interping && hero->anim.mayaFrm > 34.0f) {
			if (hero->lookAndThrowWrench) {
				transitionState(hero, HERO_STATE_LOOK, 1, 0, 1);
				goto finish;
			}
			if (hero->stickStrength > 0.9f) {
				transitionState(hero, HERO_STATE_WALK, 0, 0, 1);
				if (hero->state == HERO_STATE_WALK)
					TransAnim(hero, 6, PlayerWalkStartFrames[hero->subState], 13.0f, 0);
				break;
			}
		}
		if (!hero->anim.interping) {
			if (hero->anim.mayaFrm > def->etcTransFrm) {
				if (hero->stickStrength > 0.8f) {
					transitionState(hero, HERO_STATE_WALK, 1, 0, 1);
					goto finish;
				} else if (hero->anim.mayaFrm > def->etcTransFrm + 5 || (hero->anim.flags & 2)) {
					transitionState(hero, HERO_STATE_IDLE, 0, 0, 1);
				}
				break;
			}
		}
		if (hero->state == HERO_STATE_THROW_ATTACK) {
			if (hero->gadgets[0].id != 1) {
				transitionState(hero, HERO_STATE_IDLE, 1, 0, 1);
				goto finish;
			}
			if (!hero->gadgets[0].detached) {
				float frame = hero->anim.mayaFrm;
				if (frame < 59.0f && frame > 2.5f && hero->timers.state >= 10)
					SnapAnim(hero, 45, 8);
			}
		}
		break;
	}
	case HERO_STATE_THROW_SHURIKEN: {
		s32 interping = hero->anim.interping;
		if (hero->anim.mayaFrm > 37.0f && !interping &&
		    PadRingBitsOn(Pad_MappedPad(64, hero->mpIndex), 7, 0, hero->pPad))
			goto attackJump;
		if (!hero->anim.interping && hero->anim.mayaFrm > 37.0f) {
			transitionState(hero, HERO_STATE_IDLE, 0, 0, 1);
			TransAnim(hero, CoreIdle(hero, 0), 0, 15.0f, 0);
			break;
		}
		if (hero->state == HERO_STATE_THROW_ATTACK && hero->timers.state > 66 && hero->anim.mayaFrm < 80.0f)
			break;
	}
	// Fall through to animation completion.
	case HERO_STATE_JUMP_BOUNCE: {
		if (hero->anim.flags & 2)
			transitionState(hero, HERO_STATE_IDLE, 1, 0, 1);
		break;
	}
	case HERO_STATE_WALK:
	case HERO_STATE_ICE_WALK:
	case HERO_STATE_WADE: {
		s32 lookBack;
		if (g_gameType != 1)
			LookmodeTransition(hero);
		if (hero->walk.long_trans)
			hero->walk.long_trans = 0;
		if (hero->hotspots.noStand && !hero->ground.offAny) {
			transitionState(hero, HERO_STATE_SLOPESLIDE, 1, 0, 1);
			break;
		}
		if (hero->ground.offGood >= 7) {
			if (!(hero->previousType == HERO_TYPE_SURF && hero->inShallowWater) && hero->ground.dist > 1.35f &&
			    !CheckFloorOkAhead(hero)) {
				transitionState(hero, HERO_STATE_FALL, 1, 0, 1);
				break;
			}
		}
		lookBack = hero->timers.noJumpLookBack ? 1 : 9;
		if (PadRingBitsOn(Pad_MappedPad(0x40, hero->mpIndex), lookBack, 0, hero->pPad) &&
		    (hero->ground.offGood < 8 || hero->timers.stuck)) {
			GetIdealThrustFromPad(hero, 1.0f, 0);
			if (JumpOrSnapJumpCheck(hero, lookBack, 1))
				break;
			if (!(hero->stickStrength > 0.85f) ||
			    ((hero->lockOn.strafing || (hero->fps.active == 1 && PadRingBitsOn(0x28, 2, 0, hero->pPad) &&
			                                HandGadgetID(hero) != 1 && HandGadgetID(hero) != 15)) &&
			     hero->state != HERO_STATE_CHARGE_JUMP))
				goto ordinaryJump;
			transitionState(hero, HERO_STATE_RUN_JUMP, 1, 0, 1);
			break;
		}
		if (hero->ground.offGood)
			break;
		Pad_MappedPad(8, hero->mpIndex);
		if (hero->state == HERO_STATE_WALK) {
			if (hero->inShallowWater)
				transitionState(hero, HERO_STATE_WADE, 1, 0, 1);
		} else if (hero->state == HERO_STATE_WADE && !hero->inShallowWater)
			transitionState(hero, HERO_STATE_WALK, 1, 0, 1);
		if (hero->grind.valid) {
			transitionState(hero, HERO_STATE_GRIND, 1, 0, 1);
			break;
		}
		s32 strafeCenter = OutsideStrafeDirTolerance(hero, 0.034906585f);
		if (hero->state == HERO_STATE_WALK) {
			if ((hero->stickStrength < 0.17f || hero->timers.noInput) && !strafeCenter &&
			    (!hero->walk.idealAngSet || __builtin_fabsf(hero->turn.diff) < 0.017453292f)) {
				if (IdleCycleFiringTransition(hero))
					break;
				if (hero->firing && hero->gadgets[0].id != 2 && hero->gadgets[0].id != 13 && hero->gadgets[0].id != 11)
					UpdateWalkAnim(hero);
				else if (transitionState(hero, HERO_STATE_IDLE, 0, 0, 1)) {
					hero->move.taper.v = VecLimitLen3(hero->move.taper.v, 0.025000002f);
					hero->thrust.actual = hero->thrust.actual <? 0.025000002f;
					s32 idle = CoreIdle(hero, 0);
					float rate = hero->gadgets[0].id == 5 && hero->lockOn.strafingDir < 2 ? 16.0f : -1.0f;
					TransAnim(hero, idle, 0, rate, 0);
				}
			} else
				UpdateWalkAnim(hero);
		} else if (hero->state == HERO_STATE_WADE) {
			if (hero->pPad->handsOffStick) {
				s128 sum = vecSum2Free(vecSquareSelfFree(hero->move.behavior.v));
				qSqrt(sum);
				vecStore(scratch[0].v, sum);
				qWait();
				float adjust = NtscPalSpeedPerSecAdjuster;
				s128 length = qRead();
				float limit = 3.2f;
				float speed = vecLowFloatOrdered(vecToGprFree(length));
				register float scale __asm__("$f2") = hero->heroSpeedAdjuster;
				vecStore(scratch[1].v, length);
				s32 slow = speed < adjust * limit * scale;
				if ((u8)slow &&
				    transitionState(hero, HERO_STATE_IDLE, 0, 0, 1))
					TransAnim(hero, CoreIdle(hero, 0), 0, 17.0f, 0);
			}
			float speed = hero->move.speed * 35.0f;
			speed = speed >? 0.6f;
			hero->anim.speed = speed <? 1.05f;
		}
		if (!hero->ground.magnetic && hero->gadgets[1].id == 18 && hero->preemptedGadgets[1])
			hero->restoreGadgetFlags[1] = 1;
		break;
	}
	case HERO_STATE_CHARGE: {
		s32 stop;
		stop = 0;
		if (hero->ground.magnetic)
			stop = 1;
		if (hero->timers.state > 60)
			stop = 1;
		if (hero->firing)
			stop = 1;
		if (stop) {
			if (hero->preemptedGadgets[1])
				hero->restoreGadgetFlags[1] = 1;
			if (bootSettings.FirstPersonModeOn[hero->mpIndex] == 1) {
				s128 up = hero->mtx.m_v2.v;
				s128 unit = vecOne();
				s32 camBits = floatBits(hero->fps.camHeroOfs);
				register s128 input __asm__("vf4") = vecCopy(up);
				s128 scale = vecFromBits(camBits);
				register s128 squared __asm__("vf2");
				VU0_ASM("vmul.xyzw %0, %1, %1" : "=j"(squared) : "j"(input));
				s128 length = vecSum3Free(unit, squared);
				qRsqrt(scale, length);
				scratch[0].v = length;
				vec4 pos;
				register s128 bits __asm__("$2") = vecToGprFree(length);
				register s128 scaled __asm__("vf4");
				if ((s64)bits) {
					scaled = qWaitScale3(up);
					pos.v = scaled;
				} else {
					scaled = vecZero3();
					pos.v = scaled;
				}
				FpsCamVars *cam = &hero->fps.fVars;
				float pitch = 0.f;
				vec4 *point = &pos;
				pos.v = vecAdd3Free(scaled, vecLoad(hero->pos.v));
				FPSCam_Reset(*cam, *point, hero->rot.z, pitch);
			}
			PlaySound(hero, 9, 0);
			hero->timers.noInput = 30;
			transitionState(hero, HERO_STATE_SKID, 0, 0, 1);
			TransAnim(hero, 10, 4, 11.0f, 0);
		} else if (hero->charge.hitEdge) {
			transitionState(hero, HERO_STATE_IDLE, 0, 0, 1);
			TransAnim(hero, CoreIdle(hero, 0), 0, -2.0f, 0);
		} else if (hero->coll.contact) {
			s32 bounce = 0;
			register s128 actualSq __asm__("vf1") = vecSquareSelfFree(hero->move.actual.v);
			s128 unit = vecOneFree();
			accSum2(actualSq);
			s128 actualSum = accAddZAny(unit, actualSq);
			qSqrt(actualSum);
			vecStore(scratch[0].v, actualSum);
			qWait();
			s128 motion = hero->move.behavior.v;
			s128 behaviorSq = vecSquareSelfFree(motion);
			register s128 secondUnit __asm__("vf3") = vecOneFree();
			s128 actual = qRead();
			accSum2(behaviorSq);
			s128 speedBits = vecToGprFree(actual);
			float speed = vecLowFloat(speedBits);
			s128 behaviorSum = accAddZ(secondUnit, behaviorSq);
			// Keep both operations on one line. A debug label here adds a second nop before vsqrt.
			VU0_ASM("sqc2 %1, %0" : "=m"(scratch[1].v) : "j"(actual)); VU0_ASM("vsqrt Q, %0x" : : "j"(behaviorSum));
			vecStore(scratch[0].v, behaviorSum);
			s128 behavior = qWaitRead();
			float factor = 0.75f;
			float target = vecLowFloatOrdered(vecToGprFree(behavior));
			vecStore(scratch[1].v, behavior);
			scratch[2].v = vecOneFree();
			if (speed < target * factor || CheckWall(hero, 1.0f, 1.25f, 0))
				bounce = true;
			if (!(u8)bounce)
				break;
			if (bootSettings.FirstPersonModeOn[hero->mpIndex] == 1) {
				s128 up = vecLoad(hero->mtx.m_v2.v);
				register s128 unit __asm__("vf5") = scratch[2].v;
				s32 camBits = floatBits(hero->fps.camHeroOfs);
				register s128 input __asm__("vf3") = vecCopy(up);
				s128 scale = vecFromBits(camBits);
				s128 squared;
				VU0_ASM("vmul.xyzw %0, %1, %1" : "=j"(squared) : "j"(input));
				accSum2(squared);
				register s128 length __asm__("vf1") = squared;
				VU0_ASM("vmaddz.x %0, %1, %0z" : "+j"(length) : "j"(unit));
				qRsqrt(scale, length);
				scratch[0].v = length;
				vec4 pos;
				register s128 bits __asm__("$2") = vecToGprFree(length);
				register s128 scaled __asm__("vf3");
				if ((s64)bits) {
					scaled = qWaitScale3(up);
					pos.v = scaled;
				} else {
					scaled = vecZero3();
					pos.v = scaled;
				}
				FpsCamVars *cam = &hero->fps.fVars;
				float pitch = 0.f;
				vec4 *point = &pos;
				pos.v = vecAdd3Free(scaled, vecLoad(hero->pos.v));
				FPSCam_Reset(*cam, *point, hero->rot.z, pitch);
			}
			transitionState(hero, HERO_STATE_JUMP_BOUNCE, 1, 0, 1);
			goto finish;
		}
		break;
	case HERO_STATE_WALK_TO_POS:
		if (SphericalWorld) {
			float limit;
			float distance = walkTargetDistance(hero, true, scratch[0], scratch[1], 0.4f, limit);
			if (distance < limit) {
				if (hero->move.speed < NtscPalSpeedPerSecAdjuster * 2.7f * hero->heroSpeedAdjuster) {
					transitionState(hero, HERO_STATE_IDLE_TO_POS, 1, 0, 1);
					goto finish;
				}
				break;
			}
		} else {
			float limit;
			float distance = walkTargetDistance(hero, false, scratch[0], scratch[1], 0.3f, limit);
			if (distance < limit) {
				if (hero->move.speed < NtscPalSpeedPerSecAdjuster * 2.7f * hero->heroSpeedAdjuster &&
				    FastDiffRots(hero->rot.z, ((volatile vec4f *)&hero->walkToPos.idealPos)->w) < 0.034906585f) {
					transitionState(hero, HERO_STATE_IDLE_TO_POS, 1, 0, 1);
					goto finish;
				}
				break;
			}
		}
		UpdateWalkAnim(hero);
		break;
	case HERO_STATE_SKID_TO_POS:
		if (hero->anim.flags & 2) {
			transitionState(hero, HERO_STATE_WALK_TO_POS, 1, 0, 1);
			goto finish;
		}
		break;
	case HERO_STATE_IDLE_TO_POS:
		if (D_21DE3C) {
			transitionState(hero, HERO_STATE_IDLE, 1, 0, 1);
			goto finish;
		} else if (!hero->walkToPos.walkToTeleport) {
			if ((hero->anim.flags & 2) || hero->walkToPos.abortOnArrival)
				transitionState(hero, HERO_STATE_IDLE, 1, 0, 1);
			if (!hero->walkToPos.walkToTeleport) {
				float limit;
				float distance = walkTargetDistance(hero, false, scratch[0], scratch[1], 0.2f, limit);
				if (distance > limit)
					goto walkToPos;
			}
		}
		break;
	walkToPos:
		transitionState(hero, HERO_STATE_WALK_TO_POS, 1, 0, 1);
		goto finish;
	}
	case HERO_STATE_QUICKSAND_SINK: {
		s32 inputFrame;
		if (hero->quicksand.timesFallen < 3 && hero->timers.state > hero->quicksand.timesFallen * 7 + 10 &&
		    PadRingBitsOn(Pad_MappedPad(64, hero->mpIndex), 7, &inputFrame, hero->pPad))
			transitionState(hero, HERO_STATE_QUICKSAND_JUMP, 1, 0, 1);
		s32 sunk = ((volatile vec4f *)&hero->pos)->z < hero->ground.quicksandHeight - 1.2f || hero->timers.state > 170;
		if ((u8)sunk) {
			hero->hitPoints = 0.0f;
			if (static_cast<volatile s32 &>(g_gameType) == 1)
				PlaySound(hero, 62, 0);
			else
				PlaySound(hero, 43, 0);
			Death(hero, 0);
			return;
		}
		break;
	}
	case HERO_STATE_DEATHSAND_SINK: {
		s32 sunk = vecZFloat(hero->pos.v) < hero->ground.quicksandHeight - 1.2f || hero->timers.state > 150;
		if ((u8)sunk) {
			hero->hitPoints = 0.0f;
			Death(hero, 1);
			return;
		}
		break;
	}
	case HERO_STATE_LAVA_DEATH: {
		s32 sunk = vecZFloat(hero->pos.v) < hero->ground.quicksandHeight - 1.2f || hero->timers.state > 100;
		if ((u8)sunk) {
			hero->hitPoints = 0.0f;
			Death(hero, 1);
			return;
		}
		break;
	}
	case HERO_STATE_MAGIC_TELEPORT: {
		if (g_gameType)
			return;
		if (hero->timers.resurrectWait) {
			FastDecTimer(hero->timers.resurrectWait);
			return;
		}
		hero->invisible = 0;
		hero->rocketHitMe = -1;
		hero->pMoby->modeBits &= 0x7fff;
		hero->inBaseHack = 0;
		DeIceMe(hero);
		hero->pSheepMoby = 0;
		TargetVars *target = MB_getTargetVars(hero->pMoby);
		if (target)
			target->morphoraySpecial = 1;
		SpawnPointData *spawn = MF_GetBestSpawnPoint(hero);
		if (spawn)
			Warp(hero, spawn->pos, spawn->rot,
			     hero->timers.resurrectWait ? HERO_STATE_IDLE : HERO_STATE_TELEPORT_IN, 1, 1, true, true);
		else
			Warp(hero, hero->initialPos, hero->initialRot,
			     hero->timers.resurrectWait ? HERO_STATE_IDLE : HERO_STATE_TELEPORT_IN, 1, 1, true, true);
		if (!hero->timers.resurrectWait) {
			hero->timers.resurrectWait = 20;
			hero->invisible = 1;
		} else {
			hero->pMoby->alpha = 128;
			for (s32 i = 0; i < 6; ++i) {
				if (hero->gadgets[i].pMoby)
					hero->gadgets[i].pMoby->alpha = 128;
				if (hero->gadgets[i].pMoby2)
					hero->gadgets[i].pMoby2->alpha = 128;
			}
		}
		if (g_gameType != 1)
			PlaySound(hero, 42, 16);
		else
			PlaySound(hero, 59, 16);
		return;
	}
	case HERO_STATE_TELEPORT_IN:
		if (FastDecTimer(hero->timers.resurrectWait) || gameMode == 2) {
			transitionState(hero, HERO_STATE_IDLE, 1, 1, 1);
			hero->timers.postHitInvinc = 47;
		}
		break;
	case HERO_STATE_MAGNE_ATTACK:
		if (hero->anim.mayaFrm > PlayerAttackDefs[hero->attack.id].etcTransFrm) {
			transitionState(hero, HERO_STATE_IDLE, 1, 0, 1);
			goto finish;
		}
		break;
	case HERO_STATE_SKID:
		LookmodeTransition(hero);
		if (!hero->timers.noInput) {
			if (hero->pPad->bitsOn & Pad_MappedPad(64, hero->mpIndex))
				goto ordinaryJump;
			if (!hero->timers.noInput)
				Pad_MappedPad(8, hero->mpIndex);
		}
		if (hero->ground.offGood > 8 && hero->ground.dist > 0.3f) {
			transitionState(hero, HERO_STATE_FALL, 1, 0, 1);
			goto finish;
		} else if (hero->anim.flags & 2) {
			transitionState(hero, HERO_STATE_IDLE, 1, 0, 1);
			goto finish;
		} else if (hero->grind.valid)
			transitionState(hero, HERO_STATE_GRIND, 1, 0, 1);
		else if (hero->stickStrength > 0.2f && !hero->timers.noInput) {
			transitionState(hero, HERO_STATE_IDLE, 0, 0, 1);
			goto finish;
		}
		break;
	case HERO_STATE_CROUCH:
		if (!hero->timers.noInput && (hero->pPad->bits & Pad_MappedPad(4, hero->mpIndex)) &&
		    FastDecTimer(hero->lookModeTimeout) && hero->timers.state > 0 &&
		    (bootSettings.FirstPersonModeOn[hero->mpIndex] != 2 || hero->gadgets[0].id == 5) &&
		    hero->stateType != HERO_TYPE_DEATH && !((s32(**)(Hero *))hero->__vtable)[20](hero)) {
			transitionState(hero, HERO_STATE_LOOK, 0, 0, 1);
			break;
		}
		if (!(hero->pPad->bits & Pad_MappedPad(4, hero->mpIndex)) &&
		    bootSettings.FirstPersonModeOn[hero->mpIndex])
			hero->lookModeTimeout = 10;
		if (hero->hotspots.noStand && !hero->ground.offAny) {
			transitionState(hero, HERO_STATE_SLOPESLIDE, 1, 0, 1);
			goto finish;
		}
		if (CrouchJumpTransitions(hero))
			break;
		if (PadRingBitsOn(128, 15, 0, hero->pPad) && !hero->gadgets[0].detached && hero->gadgets[0].id == 1) {
			if (hero->flagMoby)
				DropFlag(hero, false);
			else
				transitionState(hero, HERO_STATE_THROW_ATTACK, 1, 0, 1);
		}
		if (hero->ground.offGood > 8 && (hero->previousState != HERO_STATE_GLIDE || hero->timers.state >= 15)) {
			transitionState(hero, HERO_STATE_FALL, 1, 0, 1);
			goto finish;
		}
		break;
	case HERO_STATE_PULLSHOT_ATTACH:
		if (hero->gadgets[0].id != 14) {
			transitionState(hero, HERO_STATE_IDLE, 1, 0, 1);
			goto finish;
		}
		if (hero->pullShot.connected) {
			if (hero->pullShot.pTarget)
				hero->pullShot.pTarget->triggers |= 4;
			transitionState(hero, HERO_STATE_PULLSHOT_PULL, 1, 0, 1);
		}
		break;
	case HERO_STATE_PULLSHOT_PULL:
		if (hero->timers.state >= 91)
			transitionState(hero, HERO_STATE_IDLE, 1, 0, 1);
		break;
	case HERO_STATE_GRAPPLE_SHOOT:
		if (MB_MayaFrameTrigger(hero->pMoby, 8.f)) {
			transitionState(hero, HERO_STATE_GRAPPLE_PULL, 1, 0, 1);
			goto finish;
		}
		break;
	case HERO_STATE_GRAPPLE_PULL: {
		ScaleAnim(hero, 10.f, hero->grapple.timeToTarget, 0.5f, -1.f);
		if (hero->grapple.timeToTarget < 22.f && hero->grapple.timeToTarget < 30.f)
			TransAnim(hero, 20, 0, 16.f, 0);
		bool release = hero->subState == 1 && hero->grapple.speed < 0.06666667f;
		if (!release)
			goto finish;
		hero->thrust.actual = hero->grapple.speed <? 0.116666675f;
		if (hero->ground.dist < 0.3f) {
			transitionState(hero, HERO_STATE_IDLE, 0, 0, 1);
			TransAnim(hero, CoreIdle(hero, 0), 0, 30.f, 0);
			goto finish;
		}
		if (hero->pMoby->animSeqId == 20) {
			transitionState(hero, HERO_STATE_FALL, 0, 0, 1);
		} else {
			transitionState(hero, HERO_STATE_FALL, 0, 0, 1);
			TransAnim(hero, 20, 0, 17.f, 0);
		}
		hero->desiredCam = 0;
		{
			float lateral = NtscPalAccelPerSecAdjuster * 42.f;
			float speed = hero->heroSpeedAdjuster;
			float gravity = 29.f;
			hero->fall.xyDecel = lateral * speed;
			hero->fall.gravity = static_cast<volatile float &>(NtscPalAccelPerSecAdjuster) * gravity * speed;
		}
		break;
	}
	case HERO_STATE_GRAPPLE_PULL_VEHICLE: {
		if (hero->pPad->bits & hero->gadgets[0].padButton)
			goto finish;
		hero->thrust.actual = hero->grapple.speed <? 0.116666675f;
		if (hero->ground.dist < 0.4f) {
			transitionState(hero, HERO_STATE_IDLE, 1, 0, 1);
		} else {
			transitionState(hero, HERO_STATE_FALL, 1, 0, 1);
			hero->desiredCam = 0;
		}
		break;
	}
	case HERO_STATE_SWING:
		if ((hero->pPad->bits & hero->gadgets[0].padButton) || hero->timers.state < 11)
			goto finish;
		transitionState(hero, HERO_STATE_SWING_FALL, 1, 0, 1);
		{
			float lateral = NtscPalAccelPerSecAdjuster * 7.f;
			float speed = hero->heroSpeedAdjuster;
			float gravity = 27.f;
			hero->fall.xyDecel = lateral * speed;
			hero->fall.gravity = static_cast<volatile float &>(NtscPalAccelPerSecAdjuster) * gravity * speed;
		}
		break;
	case HERO_STATE_GRIND:
	case HERO_STATE_GRIND_JUMP:
	case HERO_STATE_GRIND_SWITCH_JUMP:
	case HERO_STATE_GRIND_ATTACK:
	case HERO_STATE_GRIND_HIT:
	case HERO_STATE_GRIND_JUMP_TURN: {
		if (static_cast<volatile __typeof__(hero->state) &>(hero->state) == HERO_STATE_GRIND_HIT)
			hero->grind.damage = 0;
		s32 grindState = hero->state;
		if (grindState == HERO_STATE_GRIND_ATTACK) {
			static_cast<volatile __typeof__(hero->gadgets[0].unEquipTimer) &>(hero->gadgets[0].unEquipTimer) = 2;
			grindState = static_cast<volatile __typeof__(hero->state) &>(hero->state);
		}
		if (grindState != HERO_STATE_GRIND_HIT) {
			bool blocked = false;
			if (hero->coll.contact) {
				register float radius __asm__("$f12") = 0.5f;
				register float offset __asm__("$f3") = 0.02f;
				if (grindState == HERO_STATE_GRIND_JUMP || grindState == HERO_STATE_GRIND_SWITCH_JUMP)
					offset = 0.45f;
				s32 upperZero = fastZero();
				register s32 pad __asm__("$11") = 0;
				// Scratch holds the angles, sine/cosine pair and three rotation rows.
				vec4 &rotation = scratch[0];
				vec4f &trig = (vec4f &)scratch[1];
				rotation.v = 0;
				float slope = hero->grind.slope;
				s128 roll;
				register s32 rollBits __asm__("$3");
				float rollX = ((volatile vec4f &)rotation).x;
				FLOAT_BITS_REG(rollBits, rollX);
				register s128 rollArg __asm__("vf15") = vecFromBits(rollBits);
				register float height __asm__("$f0") = offset + radius;
				transitionSinCos(roll, rollArg);
				slope = -slope;
				float ang = hero->grind.ang;
				s128 cosine = wordsYzx(roll);
				register float sx __asm__("$f9") = vecLowFloatOrdered(roll);
				register float cx __asm__("$f8") = vecLowFloatOrdered(cosine);
				register s32 heightBits __asm__("$8");
				FLOAT_BITS_ORDERED(heightBits, height);
				trig.x = sx;
				register s128 hi __asm__("$3") = wordsMergeLowNew(upperZero, heightBits);
				((volatile vec4f &)scratch[1]).y = cx;
				s32 lowerZero = fastZeroOrdered();
				s32 quarter = 0x3e800000;
				register s128 lo __asm__("$2") = wordsMergeLowNew(lowerZero, quarter);
				((volatile vec4f &)scratch[0]).z = ang;
				register s128 bits __asm__("$10");
				MMI_ASM("pcpyld %0, %1, %2" : "=r"(bits) : "r"(hi), "r"(lo));
				((volatile vec4f &)scratch[0]).y = slope;
				vec4 probe;
				vec4 *testPoint = &probe;
				s128 localOffset = vecFromBitsFree(bits);
				s32 mask = 2;
				MobyInstance *ignore = 0;

				register s128 pitch __asm__("$3");
				register s32 pitchBits __asm__("$3");
				FLOAT_BITS_REG(pitchBits, ((volatile vec4f &)rotation).y);
				s128 position = vecLoad(hero->pos.v);
				rollArg = vecFromBitsFree(pitchBits);
				transitionSinCos(pitch, rollArg);
				s128 pitchCos = wordsYzx(pitch);
				register float sy __asm__("$f0") = vecLowFloatOrdered(pitch);
				register float cy __asm__("$f4") = vecLowFloat(pitchCos);
				register float sxsy __asm__("$f6") = sx * sy;
				register float cxsy __asm__("$f7") = cx * sy;
				trig.x = sy;
				((volatile vec4f &)scratch[1]).y = cy;
				register float yawAngle __asm__("$f1") = ((volatile vec4f &)rotation).z;
				register float z1 __asm__("$f2") = cy * sx;
				float z2 = cx * cy;
				sy = -sy;
				register s32 z0Bits __asm__("$12");
				FLOAT_BITS_REG(z0Bits, sy);
				register s128 yaw __asm__("$7");
				register s32 yawBits __asm__("$7");
				FLOAT_BITS_ORDERED(yawBits, yawAngle);
				rollArg = vecFromBitsFree(yawBits);
				s128 xHigh;
				MMI_ASM("pextlw %0, %1, %2" : "=&r"(xHigh) : "r"(pad), "r"(z0Bits));
				transitionSinCos(yaw, rollArg);
				register s32 z1BitsIn __asm__("$8");
				FLOAT_BITS_REG(z1BitsIn, z1);
				register float sz __asm__("$f5") = vecLowFloatOrdered(yaw);
				register float cz __asm__("$f0") = vecYFloat(yaw);
				register float pos1 __asm__("$f11") = sxsy * sz;
				register float sub1 __asm__("$f10") = cx * sz;
				((volatile vec4f &)scratch[1]).y = cz;
				float pos2 = cxsy * sz;
				s128 yHigh;
				MMI_ASM("pextlw %0, %1, %2" : "=&r"(yHigh) : "r"(pad), "r"(z1BitsIn));
				float neg = -cz;
				probe.v = localOffset;
				sxsy = cz * sxsy;
				trig.x = sz;
				cx = cx * cz;
				cxsy = cxsy * cz;
				cz = cy * cz;
				cy = cy * sz;
				register s32 z2BitsIn __asm__("$10");
				FLOAT_BITS_ORDERED(z2BitsIn, z2);
				s128 zHigh;
				MMI_ASM("pextlw %0, %1, %2" : "=&r"(zHigh) : "r"(pad), "r"(z2BitsIn));
				neg *= sx;
				sxsy -= sub1;
				cx += pos1;
				register s32 x0 __asm__("$12");
				FLOAT_BITS_REG(x0, cz);
				register s32 y0 __asm__("$11");
				FLOAT_BITS_REG(y0, cy);
				s128 xBits = wordsJoinLow(xHigh, wordsMergeLowNewFree(y0, x0));
				sx *= sz;
				register s128 x __asm__("vf1") = vecFromBits(xBits);
				cxsy += sx;
				accMulX(x, localOffset);
				neg += pos2;
				register s32 x1 __asm__("$12");
				FLOAT_BITS_REG(x1, sxsy);
				s32 y1;
				FLOAT_BITS_REG(y1, cx);
				s128 yBits = wordsJoinLowFree(yHigh, wordsMergeLowNewFree(y1, x1));
				register s128 y __asm__("vf5") = vecFromBits(yBits);
				static_cast<volatile s128 &>(scratch[2].v) = xBits;
				accMaddY(y, localOffset);
				static_cast<volatile s128 &>(scratch[3].v) = yBits;
				register s32 x2 __asm__("$12");
				FLOAT_BITS_REG(x2, cxsy);
				register s32 y2 __asm__("$3");
				FLOAT_BITS_REG(y2, neg);
				s128 zBits = wordsJoinLowFree(zHigh, wordsMergeLowNewFree(y2, x2));
				register s128 z __asm__("vf6") = vecFromBits(zBits);
				static_cast<volatile s128 &>(scratch[4].v) = zBits;
				accMaddZ(z, localOffset);
				register s128 rotated __asm__("vf1");
				VU0_ASM("vmaddw.xyzw %0, vf0, %1w" : "=j"(rotated) : "j"(localOffset));
				vecStore(probe.v, rotated);
				probe.v = vecAdd3(rotated, position);
				if (CollSphere_Fix(testPoint, radius, mask, ignore)) {
					if (CollOutput.pMoby && CollOutput.pMoby->oClass == 0x1212)
						CollOutput.pMoby->triggers |= 4;
					blocked = true;
				}
			}
			if (blocked || hero->grind.damage) {
				hero->grind.damage = 0;
				transitionState(hero, HERO_STATE_GRIND_HIT, 1, 0, 1);
				goto finish;
			}
		}

		if (hero->state == HERO_STATE_GRIND) {
			if (PadRingBitsOn(Pad_MappedPad(0x40, hero->mpIndex), 7, 0, hero->pPad)) {
				if (hero->grind.onRamp)
					hero->grind.rampJumpQueued = 1;
				else if (g_gameType != 1) {
					transitionState(hero, HERO_STATE_GRIND_JUMP, 1, 0, 1);
					goto finish;
				} else
					goto ordinaryJump;
				break;
			}
			if (hero->grind.EOPtime >= 6 || hero->grind.noGroundTime >= 6) {
				if (hero->ground.dist > 8.f)
					hero->timers.noInput = 70;
				s32 duration = 70;
				hero->timers.noLedge = duration;
				s32 fall = HERO_STATE_FALL;
				transitionState(hero, fall, 1, 0, 1);
				hero->timers.noLedge = duration;
				hero->timers.noGrind = 8;
				break;
			}
			FastDiffRots(hero->camera->rot.z, FastAddRots(hero->grind.ang, hero->grind.heroAngOfs));
			if (FastDiffRots(hero->camera->rot.z, FastAddRots(hero->grind.ang, hero->grind.heroAngOfs)) > 2.0943952f) {
				float delta = FastSubRots(hero->turn.ideal, FastAddRots(hero->rot.z, hero->tweaker[2].rot.z));
				hero->grind.turnDir = delta > 0.f ? -1 : 1;
				hero->grind.heroAngOfs = FastAddRots(hero->grind.heroAngOfs, 3.1415927f);
				transitionState(hero, HERO_STATE_GRIND_JUMP_TURN, 1, 0, 1);
				goto finish;
			}
			if (!hero->grind.EOPtime && !hero->grind.noGroundTime)
				PadRingBitsOn(0x80, 10, 0, hero->pPad);
			if (hero->grind.rampTrigger && hero->grind.rampJumpQueued) {
				transitionState(hero, HERO_STATE_GRIND_JUMP, 1, 0, 1);
				hero->grind.useRampJumpTarget = 1;
				float v =
				    MB_computeLobVelocity(hero->pos, hero->grind.rampTarget, hero->move.speed2D, -hero->jump.gravity, 0);
				vec4 base, velocity;
				register s32 zBits __asm__("$6");
				FLOAT_BITS_ORDERED(zBits, v);
				register s32 wBits __asm__("$5") = 0;
				register s128 upper __asm__("$2");
				MMI_ASM("pextlw %0, %1, %2" : "=r"(upper) : "r"(wBits), "r"(zBits));
				float gravity = hero->jump.gravity;
				register s32 yBits __asm__("$7") = fastZeroOrdered();
				register s32 xBits __asm__("$6") = fastZeroOrdered();
				register s128 lower __asm__("$5");
				MMI_ASM("pextlw %0, %1, %2" : "=r"(lower) : "r"(yBits), "r"(xBits));
				s128 origin;
				MMI_OP("por %0, $0, $0" : "=r"(origin));
				base.v = origin;
				velocity.v = wordsJoinLow(upper, lower);
				float height = MB_getJumpPeak(base, velocity, gravity, 0);
				hero->jump.minHeight = height;
				hero->jump.gravity = hero->grind.rampJumpGravity;
				hero->jump.ideal_height = height;
				hero->jump.maxHeight = height + 0.05f;
			}
			hero->grind.onRamp = 0;
			hero->grind.rampTrigger = 0;
			break;
		}
		if (hero->state == HERO_STATE_GRIND_ATTACK) {
			if (PadRingBitsOn(Pad_MappedPad(0x40, hero->mpIndex), 5, 0, hero->pPad) &&
			    hero->anim.mayaFrm >= PlayerAttackDefs[hero->attack.id].jumpTransFrm) {
				transitionState(hero, HERO_STATE_GRIND_JUMP, 1, 0, 1);
				goto finish;
			}
			if (!hero->grind.EOPtime && !hero->grind.noGroundTime)
				PadRingBitsOn(0x80, 10, 0, hero->pPad);
			if (hero->anim.mayaFrm > PlayerAttackDefs[hero->attack.id].etcTransFrm) {
				transitionState(hero, HERO_STATE_GRIND, 1, 0, 1);
				goto finish;
			}
			if (hero->grind.EOPtime >= 6 || hero->grind.noGroundTime >= 6) {
				transitionState(hero, HERO_STATE_FALL, 1, 0, 1);
				hero->timers.noGrind = 8;
				hero->timers.noLedge = 70;
			}
			break;
		}
		if (hero->state != HERO_STATE_GRIND_JUMP && hero->state != HERO_STATE_GRIND_SWITCH_JUMP &&
		    hero->state != HERO_STATE_GRIND_JUMP_TURN)
			goto grindHit;
		if ((hero->grind.EOPtime >= 6 || hero->grind.useRampJumpTarget) && hero->grind.valid) {
			float drop = ((volatile vec4f *)&hero->pos)->z - ((volatile vec4f *)&hero->grind.closestPoint)->z;
			register s32 dest __asm__("$5") = HERO_STATE_GRIND;
			if (drop < .35f) {
				register s32 init __asm__("$6") = 1;
				register s32 flag __asm__("$7") = 0;
				transitionState(hero, dest, init, flag, 1);
				goto finish;
			}
		}
		if (hero->grind.EOPtime >= 6) {
			transitionState(hero, HERO_STATE_FALL, 1, 0, 1);
			goto finish;
		}
		if (hero->state == HERO_STATE_GRIND_JUMP && hero->timers.state < 10 && !hero->jump.descend &&
		    hero->stickStrength > 0.5f && !hero->grind.switching) {
			GetIdealThrustFromPad(hero, 1.f, 0);
			if (FastDiffRots(FastDiffRots(hero->turn.ideal, hero->grind.ang), 1.5707964f) < 1.2217305f) {
				float angle = FastAddRots(hero->grind.ang, 1.5707964f);
				if (FastDiffRots(hero->turn.ideal, angle) > 1.5707964f)
					angle = FastAddRots(hero->grind.ang, -1.5707964f);
				s128 angleBits;
				FLOAT_BITS_REG(angleBits, angle);
				float maxDistance = 4.5f;
				for (float distance = 2.f; distance <= maxDistance;) {
					vec4 probe, closest;
					probe.v = vecLoadGprFree(hero->pos.v);
					s32 node = hero->grind.curNode, switchNode, wrap;
					float length = hero->grind.curSegLen, switchLength;
					Path *path;
					register float zeroSpeed __asm__("$f21") = 0.f;
					if (GetPathPoint(hero->grind.pPath, probe, node, length, hero->move.speed * zeroSpeed, hero->grind.wrap)) {
						register s32 scaleBits __asm__("$2") = 0x42400000;
						s128 velocity = vecLoadFree(hero->move.actual.v);
						register s128 scale __asm__("vf1");
						VU0_ASM("qmtc2.ni %1, %0" : "=j"(scale) : "r"(scaleBits));
						velocity = vecScale3(velocity, scale);
						probe.v = vecAdd3(vecLoad(hero->pos.v), velocity);
					}
					s128 pair;
					register s128 arg __asm__("vf15") = vecFromBitsFree(angleBits);
					register s128 pos __asm__("vf1") = vecLoad(probe.v);
					transitionSinCos(pair, arg);
					register Path *current __asm__("$11") = hero->grind.pPath;
					s128 yBits = wordsYzx(pair);
					float sine = vecLowFloatOrdered(pair);
					float cosine = vecLowFloatOrdered(yBits);
					float dx = sine * distance;
					register float dy __asm__("$f0") = cosine * distance;
					register s32 x __asm__("$6");
					register s32 y __asm__("$5");
					FLOAT_BITS_ORDERED(x, dx);
					((vec4f *)&scratch[0])->x = sine;
					FLOAT_BITS_ORDERED(y, dy);
					s128 offset = vecFromBitsFree(wordsClearHigh(wordsMergeLow(x, y)));
					((vec4f *)&scratch[0])->y = cosine;
					addTransitionOffset(pos, offset);
					probe.v = pos;
					if (!CheckGrindAtPos(hero, probe, path, closest, switchNode, switchLength, wrap, current, 0, 1)) {
						register float step __asm__("$f0") = 0.75f;
						distance += step;
						continue;
					}
					hero->grind.switchCurNode = hero->grind.curNode;
					hero->grind.pSwitchPath = hero->grind.pPath;
					hero->grind.switchCurSegLen = hero->grind.curSegLen;
					hero->grind.switchWrap = hero->grind.wrap;
					hero->grind.closestPointSwitch = hero->grind.closestPoint;
					hero->grind.pPath = path;
					hero->grind.wrap = wrap;
					NearestPointOnPath(path, hero->pos, hero->grind.closestPoint, hero->grind.curNode, hero->grind.curSegLen, 999.f, wrap,
					                   2.f, 0.f);
					hero->grind.switching = 1;
					hero->grind.switchTime = 0;
					transitionState(hero, HERO_STATE_GRIND_SWITCH_JUMP, 1, 0, 1);
					break;
				}
			}
		}
		if (hero->timers.state > hero->jump.pushOffTime && RelativeZComponent(hero, hero->move.behavior) < 0.001f)
			hero->jump.descend = 1;
		if (hero->timers.state >= hero->jump.pushOffTime + 1 &&
		    hero->timers.state < hero->jump.pushOffTime + 9 && !hero->jump.descend && !hero->anim.interping) {
			s32 frames;
			GetJumpPeak(hero, hero->pos, hero->move.behavior, hero->jump.gravity, &frames);
			ScaleAnim(hero, hero->jump.peakFrm, (float)frames, 0.5f, 0.25f);
			if (hero->grind.switching)
				hero->anim.speed = (hero->anim.speed <? 2.f) >? 0.5f;
		} else if (hero->jump.descend) {
			if (!hero->jump.land_timer) {
				hero->jump.framesToLand = 30;
				if (!hero->grind.EOPtime)
					hero->jump.framesToLand =
					    (s32)PredictLand(hero, 60.f, hero->jump.gravity, ((vec4f *)&hero->grind.closestPoint)->z);
				if (hero->jump.framesToLand)
					ScaleAnim(hero, hero->jump.landFrm, (float)hero->jump.framesToLand, 0.5f, 0.25f);
				if (hero->grind.switching)
					hero->anim.speed = (hero->anim.speed <? 2.f) >? 0.5f;
				if (!hero->grind.EOPtime && !hero->grind.noGroundTime && hero->ground.dist < 0.5f) {
					register s128 behavior __asm__("vf1") = vecLoad(hero->move.behavior.v);
					float posZ = ((vec4f *)&hero->pos)->z;
					float nextZ = posZ + vecLowFloatOrdered(wordsZFirst(vecToGpr(behavior)));
					float railZ = ((vec4f *)&hero->grind.closestPoint)->z;
					s32 landing = nextZ < railZ;
					if ((u8)landing) {
						float dz = railZ - posZ;
						register s32 dzBits __asm__("$3") = floatBits(dz);
						hero->anim.speed = 1.f;
						register s32 dzWord __asm__("$2") = dzBits;
						s128 delta;
						VU0_ASM("qmtc2.ni %1, %0" : "=j"(delta) : "r"(dzWord));
						register s32 timer __asm__("$3") = 1;
						VU0_ASM("vaddx.z %0, vf0, %1x" : "+j"(behavior) : "j"(delta));
						hero->jump.land_timer = timer;
						vecStore(hero->move.behavior.v, behavior);
					}
				}
				register Hero *actor __asm__("$4") = hero;
				if (((volatile vec4f *)&hero->pos)->z - ((volatile vec4f *)&hero->grind.closestPoint)->z < -2.5f) {
					typedef s32 (*stateFunc_t)(Hero *, s32, s32, s32, s32);
					stateFunc_t *states = (stateFunc_t *)static_cast<__typeof__(hero->__vtable) volatile &>(hero->__vtable);
					register s32 state __asm__("$5") = HERO_STATE_FALL;
					states[15](actor, state, 1, 0, 1);
					hero->timers.noGrind = 8;
					hero->timers.noInput = 70;
					hero->timers.noLedge = 70;
					break;
				}
			}
		}
		if (hero->zip.valid) {
			transitionState(hero, HERO_STATE_ZIP, 1, 0, 1);
			goto finish;
		} else if (hero->jump.land_timer) {
			hero->state = HERO_STATE_GRIND;
			hero->jump.land_timer = (s32)(hero->jump.land_timer + hero->heroSpeedAdjuster);
			TransAnim(hero, 107, 0, 10.f, 0);
		} else if (hero->grind.EOPtime && !hero->ground.offGood) {
			if (transitionState(hero, HERO_STATE_IDLE, 0, 0, 1))
				TransAnim(hero, 21, 4, 6.f, 0);
		}
		break;
	grindHit:
		if (hero->state != HERO_STATE_GRIND_HIT)
			break;
		register float zero __asm__("$f0") = 0.f;
		if (((vec4f *)&hero->move.behavior)->z > zero) {
			s32 frames;
			GetJumpPeak(hero, hero->pos, hero->move.behavior,
			            NtscPalAccelPerSecAdjuster * 23.f * hero->heroSpeedAdjuster, &frames);
			ScaleAnim(hero, 9.f, (float)frames, 0.5f, -1.f);
		}
		if (hero->grind.EOPtime && hero->ground.onGood) {
			if (transitionState(hero, HERO_STATE_IDLE, 0, 0, 1))
				TransAnim(hero, 21, 4, 6.f, 0);
		} else if (hero->anim.flags & 2) {
			transitionState(hero, HERO_STATE_GRIND, 1, 0, 1);
			goto finish;
		} else {
			s32 landed = 0;
			if (hero->timers.state > 10) {
				register float rest __asm__("$f0") = 0.f;
				if (((vec4f *)&hero->move.behavior)->z < rest &&
				    __builtin_fabsf(((vec4f *)&hero->pos)->z - ((vec4f *)&hero->grind.closestPoint)->z) < 0.3f)
					landed = 1;
			}
			if ((u8)landed) {
				transitionState(hero, HERO_STATE_GRIND, 1, 0, 1);
				goto finish;
			}
		}
		break;
	}
	case HERO_STATE_LEDGE_GRAB:
		if (hero->anim.mayaFrm > 12.f) {
			transitionState(hero, HERO_STATE_LEDGE_IDLE, 0, 0, 1);
			goto finish;
		}
		break;
	case HERO_STATE_LEDGE_IDLE:
		if ((hero->anim.flags & 2) && hero->pMoby->animSeqId == 70)
			TransAnim(hero, 71, 0, 5.f, 0);
		GetIdealThrustFromPad(hero, 1.f, 0);
		if (!UpdateLedge(hero, hero->pos, hero->rot, 0)) {
			transitionState(hero, HERO_STATE_FALL, 1, 0, 1);
			hero->timers.noLedge = 30;
			break;
		}
		if ((hero->stickStrength > 0.5f && PadRingBitsOn(Pad_MappedPad(0x40, hero->mpIndex), 9, 0, hero->pPad) &&
		     FastDiffRots(hero->turn.ideal, hero->rot.z) > 2.3561945f) ||
		    (hero->pPad->bitsOn & Pad_MappedPad(8, hero->mpIndex))) {
			transitionState(hero, HERO_STATE_FALL, 1, 0, 1);
			hero->hideWeapon = 1;
			hero->timers.noLedge = 10;
			break;
		}
		if (PadRingBitsOn(Pad_MappedPad(0x40, hero->mpIndex), 17, 0, hero->pPad)) {
			transitionState(hero, HERO_STATE_LEDGE_JUMP, 1, 0, 1);
			goto finish;
		} else if (hero->stickStrength > 0.5f &&
		           FastDiffRots(hero->turn.ideal, FastAddRots(hero->rot.z, 1.5707964f)) < 0.7853982f) {
			vec4 probe = hero->pos;
			vec4 *point = &probe;
			float angle = FastAddRots(hero->rot.z, 1.5707964f);
			if (probeLedge(hero, *point, angle)) {
				transitionState(hero, HERO_STATE_LEDGE_TRAVERSE_LEFT, 1, 0, 1);
				goto finish;
			}
		} else if (hero->stickStrength > 0.5f &&
		           FastDiffRots(hero->turn.ideal, FastAddRots(hero->rot.z, -1.5707964f)) < 0.7853982f) {
			vec4 probe;
			vec4 *point = &probe;
			*point = hero->pos;
			float angle = FastAddRots(hero->rot.z, -1.5707964f);
			if (probeLedge(hero, probe, angle)) {
				transitionState(hero, HERO_STATE_LEDGE_TRAVERSE_RIGHT, 1, 0, 1);
				goto finish;
			}
		}
		break;
	case HERO_STATE_LEDGE_TRAVERSE_LEFT:
	case HERO_STATE_LEDGE_TRAVERSE_RIGHT: {
		vec4 probe = hero->pos;
		vec4 *testPoint = &probe;
		float side = 1.5707964f;
		if (hero->state == HERO_STATE_LEDGE_TRAVERSE_RIGHT)
			side = -1.5707964f;
		float angle = FastAddRots(hero->rot.z, side);
		register s32 bits __asm__("$3");
		FLOAT_BITS_ORDERED(bits, angle);
		register float distance __asm__("$f1") = .3f;
		register s128 pos __asm__("vf1") = probe.v;
		register s128 pair __asm__("$3");
		register s128 arg __asm__("vf15") = vecFromBitsFree(bits);
		transitionSinCos(pair, arg);
		float strength = 1.f;
		register float sine __asm__("$f2") = vecLowFloatOrdered(pair);
		s128 cy = wordsYzx(pair);
		float sx = sine * distance;
		register float cosine __asm__("$f3") = vecLowFloatOrdered(cy);
		float sy = cosine * distance;
		vec4f &trig = *(vec4f *)&scratch[0];
		trig.x = sine;
		trig.y = cosine;
		register s32 x __asm__("$6");
		FLOAT_BITS_ORDERED(x, sx);
		register s32 y __asm__("$5");
		FLOAT_BITS_REG(y, sy);
		register s128 xy __asm__("$2");
		MMI_ASM("pextlw %0, %1, %2" : "=r"(xy) : "r"(x), "r"(y));
		s128 packed = wordsClearHigh(xy);
		register Hero *actor __asm__("$4") = hero;
		s128 offset = vecFromBits(packed);
		register s32 mode __asm__("$5") = 0;
		addTransitionOffsetOrdered(pos, offset);
		probe.v = pos;
		GetIdealThrustFromPad(actor, strength, mode);
		if ((hero->stickStrength < 0.5f ||
		     FastDiffRots(hero->turn.ideal, FastAddRots(hero->rot.z, side)) > 0.7853982f ||
		     !UpdateLedge(hero, *testPoint, hero->rot, 0)) &&
		    (hero->anim.flags & 2)) {
			transitionState(hero, HERO_STATE_LEDGE_IDLE, 1, 0, 1);
			goto finish;
		}
		if (hero->stickStrength > 0.5f && PadRingBitsOn(Pad_MappedPad(0x40, hero->mpIndex), 9, 0, hero->pPad) &&
		    FastDiffRots(hero->turn.ideal, hero->rot.z) > 2.3561945f) {
			transitionState(hero, HERO_STATE_FALL, 1, 0, 1);
			hero->hideWeapon = 1;
			hero->timers.noLedge = 40;
			break;
		}
		if (!PadRingBitsOn(Pad_MappedPad(0x40, hero->mpIndex), 9, 0, hero->pPad))
			goto finish;
		transitionState(hero, HERO_STATE_LEDGE_JUMP, 1, 0, 1);
		goto finish;
	}
	case HERO_STATE_SLOPESLIDE: {
		if (hero->isLocal && hero->timers.state >= 301) {
			DecHitPoints(hero, 50.f);
			transitionState(hero, HERO_STATE_DEATH_FALL, 0, 0, 0);
			Death(hero, true);
		}
		if (!hero->hotspots.noStand) {
			if (hero->ground.offGood) {
				transitionState(hero, HERO_STATE_FALL, 1, 0, 1);
				goto finish;
			}
			transitionState(hero, HERO_STATE_IDLE, 1, 0, 1);
			goto finish;
		}
		break;
	}
	case HERO_STATE_FALL:
	case HERO_STATE_SWING_FALL: {
		if (!hero->subState) {
			if (hero->timers.state >= 18 || hero->ground.dist > 1.75f) {
				TransAnim(hero, 20, 0, 16.f, 0);
				hero->subState = 1;
				if (hero->state == HERO_STATE_SWING_FALL)
					hero->desiredCam = 7;
				else
					hero->desiredCam = 0;
			}
		}
		if (!hero->ground.offGood) {
			float zero = 0.f;
			PlayJumpLandSound(hero);
			float health = hero->hitPoints;
			s128 limit = vecFromBits(0xbe19999a);
			s128 actual = hero->move.actual.v;
			register s128 behavior __asm__("vf1") = hero->move.behavior.v;
			actual = transitionMaxZ(actual, limit);
			behavior = transitionMaxZ(behavior, limit);
			hero->move.actual.v = actual;
			hero->move.behavior.v = behavior;
			if (health <= zero) {
				transitionState(hero, HERO_STATE_DEATH, 1, 0, 1);
				goto finish;
			}
			bool solid = !hero->ground.pMoby;
			s32 landed = 1;
			if (hero->timers.state >= 90) {
				if (transitionState(hero, HERO_STATE_IDLE, 0, 0, 1))
					TransAnim(hero, 21, 4, 6.f, 0);
				if (solid)
					hero->timers.noInput = 22;
				SetDust(hero, 10, 4, 0, 1, .022f, .004f);
			} else if (hero->subState == landed) {
				if (transitionState(hero, HERO_STATE_IDLE, 0, 0, 1))
					TransAnim(hero, 21, 9, -1.f, 0);
				ScaleRelativeZ(hero, hero->move.taper, hero->move.taper, 0.f);
				hero->move.taper.v = VecLimitLen3(hero->move.taper.v, .116666675f);
				hero->timers.noInput = 7;
				if (hero->previousState == HERO_STATE_SWING_FALL)
					hero->timers.noInput = 10;
				if (solid && hero->timers.state >= 51)
					hero->timers.noInput = 18;
				SetDust(hero, 10, 2, 0, 1, .019f, .002f);
			} else if (hero->stickStrength > .5f && !hero->timers.noInput) {
				transitionState(hero, HERO_STATE_WALK, 1, 0, 1);
				SetDust(hero, 7, 2, 0, 1, .016f, .002f);
			} else if (hero->move.speed2D > .050000004f) {
				if (transitionState(hero, HERO_STATE_SKID, 0, 0, 1)) {
					TransAnim(hero, 10, 0, 12.f, 0);
					hero->move.taper.v = VecLimitLen3(hero->move.taper.v, .12833333f);
				}
			} else {
				transitionState(hero, HERO_STATE_IDLE, 1, 0, 1);
				SetDust(hero, 5, 2, 0, 1, .016f, .002f);
			}
			goto finish;
		}
		if (hero->hitPoints <= 0.f)
			goto finish;
		if ((hero->pPad->bits & Pad_MappedPad(0x40, hero->mpIndex)) && !hero->noClank && !hero->timers.noInput &&
		    hero->ground.dist > .6f) {
			transitionState(hero, HERO_STATE_GLIDE, 1, 0, 1);
			goto finish;
		}
		if (hero->timers.stuck >= 21) {
			if (JumpOrSnapJumpCheck(hero, hero->timers.noJumpLookBack ? 1 : 6, 0))
				goto finish;
			if (hero->isLocal) {
				s128 zeroAxis = vecZero3();
				s128 zero;
				VU0_ASM("vsub.xyzw %0, vf0, vf0" : "=j"(zero));
				s128 one = vecOneFree();
				register s128 scaleBits __asm__("$18") = 0x3fb504f3;
				vec4 direction;
				vec4 *directionPtr = &direction;
				vec4 rotation;
				register vec4 *rotPtr __asm__("$22") = &rotation;
				vec4 axisVec;
				register vec4 *axisPtr __asm__("$17") = &axisVec;
				register vec4 *startPoint __asm__("$21") = &hero->cg;
				vec4 test;
				register vec4 *endPoint __asm__("$20") = &test;
				for (s32 i = 0; i < 10; ++i) {
					srand(((LocalHero *)hero)->curPadMsgSequenceNum);
					register float angle __asm__("$f1");
					if (i < 4) {
						register float quarter __asm__("$f0") = 1.5707964f;
						angle = (float)i * quarter;
					} else
						angle = MB_randRot();
					s128 axis = vecLoad(hero->mtx.m_v2.v);
					register s128 dir __asm__("vf5") = vecLoad(hero->mtx.m_v0.v);
					s128 squared = vecSquare(axis);
					accSum2(squared);
					vecStore(axisVec.v, axis);
					register s128 axisLen __asm__("vf2") = accAddZSelf(squared, one);
					register s128 length __asm__("$2") = vecToGpr(axisLen);
					scratch[0].v = axisLen;
					qInvSqrt(axisLen);
					if ((s64)length)
						axisPtr->v = (qWait(), qScale3(axisPtr->v));
					else {
						scratch[1].v = zeroAxis;
						axisVec.v = scratch[1].v;
					}
					float stride = .3f;
					register float half __asm__("$f0") = .5f;
					register s32 strideBits __asm__("$3");
					FLOAT_BITS_ORDERED(strideBits, stride);
					register s128 strideVec __asm__("vf4") = vecFromBits(strideBits);
					register s128 normalized __asm__("vf2") = vecLoad(axisVec.v);
					float halfAngle = angle * half;
					register s128 zeroW __asm__("vf6") = zero;
					register s32 angleBits __asm__("$2");
					FLOAT_BITS_ORDERED(angleBits, halfAngle);
					register s128 scale __asm__("vf3") = vecFromBits(scaleBits);
					register s128 arg __asm__("vf15") = vecFromBits(angleBits);
					s128 sc = vecSinCos(arg);
					s128 q = vecScale3(normalized, sc);
					VU0_ASM("vsuby.w %0, %1, %2y" : "+j"(q) : "j"(zeroW), "j"(sc));
					vecStore(rotPtr->v, q);
					directionPtr->v = transitionRotateDirection(vecLoad(rotation.v), dir, scale);
					s128 rotated = vecLoad(direction.v);
					register s128 dirUnit __asm__("vf3") = one;
					register s128 copy __asm__("vf5") = vecCopy(rotated);
					register s128 len __asm__("vf1");
					VU0_ASM("vmul.xyzw %0, %1, %1" : "=j"(len) : "j"(copy));
					accSum2(len);
					len = accAddZSelf(len, dirUnit);
					qRsqrt(strideVec, len);
					register s128 valid __asm__("$2") = vecToGpr(len);
					scratch[0].v = len;
					register s128 v __asm__("vf5");
					register s128 step __asm__("vf4");
					if ((s64)valid) {
						v = qWaitScale3(rotated);
						step = v;
					} else {
						v = vecZero3();
						step = v;
					}
					s128 reach = vecFromBitsFree(floatBits(.75f));
					direction.v = v;
					register s128 inputStep __asm__("vf3") = vecCopy(step);
					register s128 stepSq __asm__("vf1");
					VU0_ASM("vmul.xyzw %0, %1, %1" : "=j"(stepSq) : "j"(inputStep));
					register s128 reachUnit __asm__("vf5") = one;
					accSum2(stepSq);
					stepSq = accAddZSelf(stepSq, reachUnit);
					s128 stepLen = stepSq;
					qRsqrt(reach, stepLen);
					register s128 validStep __asm__("$2") = vecToGpr(stepLen);
					scratch[0].v = stepLen;
					register s128 probe __asm__("vf3") = (s64)validStep ? qWaitScale3(step) : vecZero3();
					test.v = probe;
					VU0_OP("vadd.xyz %0, %0, %1" : "+j"(probe) : "j"(hero->cg.v));
					test.v = probe;
					if (!CollLine_Fix(startPoint, endPoint, 2, 0, 0)) {
						s128 stepDir = vecLoadFree(direction.v);
						s128 minusOne = vecFromBitsFree(0xbf800000);
						s128 wind = vecScale3Free(stepDir, minusOne);
						register s32 windy __asm__("$3") = 1;
						hero->hadWind = windy;
						vecStore(hero->wind.vel.v, wind);
						direction.v = wind;
						break;
					}
				}
			}
		}
		if (hero->ledge.valid)
			transitionState(hero, HERO_STATE_LEDGE_GRAB, 1, 0, 1);
		else if (hero->grind.valid)
			transitionState(hero, HERO_STATE_GRIND, 1, 0, 1);
		break;
	}
	case HERO_STATE_DEATH_FALL:
	case HERO_STATE_ICEWATER_FREEZE:
		if (hero->timers.state >= 121) {
			hero->hitPoints = 0.f;
			Death(hero, true);
			return;
		}
		break;
	case HERO_STATE_SKYDIVE: {
		if (hero->ground.dist < 3.f) {
			transitionState(hero, HERO_STATE_GLIDE, 1, 0, 1);
			goto finish;
		}
		break;
	case HERO_STATE_GLIDE:
		if (hero->timers.state >= 31 && !hero->timers.forceGlide &&
		    !(hero->pPad->bits & Pad_MappedPad(0x40, hero->mpIndex)) &&
		    !(hero->pPad->hudBits & Pad_MappedPad(0x40, hero->mpIndex))) {
			transitionState(hero, HERO_STATE_FALL, 1, 0, 1);
			goto finish;
		}
		if (hero->ledge.valid) {
			transitionState(hero, HERO_STATE_LEDGE_GRAB, 1, 0, 1);
			goto finish;
		}
		if (hero->ground.offGood && !(hero->ground.dist < .4f))
			break;
		if (hero->timers.state < 10)
			hero->timers.noJumpLookBack = 12 - hero->timers.state;
		GetIdealThrustFromPad(hero, 1.f, 0);
		if (hero->previousState == HERO_STATE_CHARGE_JUMP && hero->timers.state < 4) {
			if (transitionState(hero, HERO_STATE_SKID, 0, 0, 1)) {
				TransAnim(hero, 9, 0, -1.f, 0);
				hero->timers.noInput = 34;
			}
			break;
		}
		if (hero->thrust.ideal > PlayerWalkSpeedTable[0][3] * hero->movementSpeedModifier &&
		    FastDiffRots(hero->turn.ideal, hero->rot.z) < 1.5707964f) {
			if (hero->hotspots.ice || hero->inShallowWater) {
				transitionState(hero, HERO_STATE_WALK, 1, 0, 1);
				break;
			}
			transitionState(hero, HERO_STATE_WALK, 0, 0, 1);
			if (hero->state == HERO_STATE_WALK) {
				hero->subState = 1;
				TransAnim(hero, 7, 2, 8.f, 0);
				hero->walk.long_trans = 1;
			}
			goto walkDust;
		} else if (hero->thrust.ideal > PlayerWalkSpeedTable[0][3] * hero->movementSpeedModifier) {
			if (hero->hotspots.ice || hero->inShallowWater) {
				transitionState(hero, HERO_STATE_WALK, 1, 0, 1);
				break;
			}
			transitionState(hero, HERO_STATE_WALK, 0, 0, 1);
			if (hero->state == HERO_STATE_WALK) {
				hero->subState = 1;
				TransAnim(hero, 7, D_220BC4, 12.f, 0);
			}
		walkDust:
			SetDust(hero, 5, 2, 1, 0, .016f, .002f);
			break;
		} else {
			register s32 idle __asm__("$5");
			s32 start;
			float rate;
			register Hero *target __asm__("$4");
			if (!hero->ground.offGood) {
				if (!transitionState(hero, HERO_STATE_IDLE, 0, 0, 1))
					break;
				s32 seq = CoreIdle(hero, 0);
				rate = -2.f;
				idle = seq;
				target = hero;
				start = 0;
			} else {
				if (!transitionState(hero, HERO_STATE_IDLE, 0, 0, 1))
					break;
				target = hero;
				idle = 14;
				start = 23;
				rate = 9.f;
			}
			TransAnim(target, idle, start, rate, 0);
			SetDust(hero, 5, 2, 0, 1, .016f, .002f);
			break;
		}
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
	case HERO_STATE_LAVA_JUMP:
	case HERO_STATE_QUICKSAND_JUMP:
	case HERO_STATE_MAGNE_JUMP:
	case HERO_STATE_MOON_JUMP: {
		if (hero->jump.flipJumpOk) {
			s32 window = GetSnapJumpSnapWindow(hero);
			if (window > 0 && (hero->timers.state < window || hero->jump.land_timer) && hero->ground.onGood &&
			    (hero->state != HERO_STATE_FLIP_JUMP ||
			     PadRingBitsOn(Pad_MappedPad(0x40, hero->mpIndex), 7, 0, hero->pPad))) {
				bool snap = true;
				if ((hero->state == HERO_STATE_LEDGE_JUMP || hero->jump.land_timer) &&
				    !PadRingBitsOn(Pad_MappedPad(0x40, hero->mpIndex), 7, 0, hero->pPad))
					snap = false;
				if (bootSettings.FirstPersonModeOn[hero->mpIndex] == 2 && hero->lockOn.strafingDir == 3)
					snap = false;
				if (hero->state == HERO_STATE_FLIP_JUMP && !hero->jump.land_timer)
					snap = false;
				if (snap && PadRingBitsOn(0x1f000, 5, 0, hero->pPad))
					Pad_MappedPad(8, hero->mpIndex);
			}
		}
		if (hero->state == HERO_STATE_LEDGE_JUMP && hero->timers.state >= 21 && hero->coll.distToWall > .7f) {
			hero->hideWeapon = 0;
			hero->gadgetsOff = 0;
		}
		if (hero->timers.state < 7)
			PadRingBitsOn(Pad_MappedPad(8, hero->mpIndex), 2, 0, hero->pPad);
		if (hero->grind.valid) {
			transitionState(hero, HERO_STATE_GRIND, 1, 0, 1);
			goto finish;
		}
		register u8 landTimer __asm__("$4") = hero->jump.land_timer;
		if (hero->timers.state > hero->jump.bailoutSafetyTime && !landTimer) {
			transitionState(hero, HERO_STATE_FALL, 1, 0, 1);
			goto finish;
		}
		register s32 landed __asm__("$2") = landTimer;
		float currentSpeed, targetSpeed;
		float threshold;
		float length;
		s32 bounce =
				!landed && (hero->state == HERO_STATE_LONG_JUMP || hero->state == HERO_STATE_CHARGE_JUMP) &&
				hero->coll.distToWall < .9f && hero->coll.contact &&
				(({
					s128 squared = vecSquareSelfFree(hero->move.behavior.v);
					s128 sum = vecSum3Free(vecOneFree(), squared);
					qSqrt(sum);
					vecStore(scratch[0].v, sum);
					s128 result = qWaitRead();
					threshold = .116666675f;
					length = vecLowFloat(vecToGpr(result));
					register s128 one __asm__("vf6");
					VU0_OP("vmaxw.xyzw %0, vf0, vf0w" : "=j"(one));
					scratch[1].v = result;
					scratch[2].v = one;
				}), length > threshold) &&
				(({
					s128 actual = vecSquareSelfFree(hero->move.actual.v);
					s128 sum = vecSum3SelfFree(actual, scratch[2].v);
					qSqrt(sum);
					vecStore(scratch[0].v, sum);
					qWait();
					s128 motion = vecLoad(hero->move.behavior.v);
					s128 unit = vecOne();
					s128 square = vecSquareSelf(motion);
					s128 speed = qRead();
					accSum2(square);
					currentSpeed = vecLowFloat(vecToGprFree(speed));
					register s128 total __asm__("vf3") = accAddZ(unit, square);
					// A debug label between these operations inserts an extra nop.
					VU0_ASM("sqc2 %1, %0" : "=m"(scratch[1].v) : "j"(speed)); VU0_ASM("vsqrt Q, %0x" : : "j"(total));
					vecStore(scratch[0].v, total);
					s128 target = qWaitRead();
					float factor = .5f;
					targetSpeed = vecLowFloat(vecToGprFree(target)) * factor;
					scratch[1].v = target;
				}), currentSpeed < targetSpeed) &&
				!hero->ledge.valid && hero->ground.dist < 2.f;
		if ((u8)bounce) {
			KillSoundByID(hero, 25);
			transitionState(hero, HERO_STATE_JUMP_BOUNCE, 1, 0, 1);
			goto finish;
		}
		bool earlyDouble = hero->state == HERO_STATE_DOUBLE_JUMP && hero->anim.mayaFrm < 30.f;
		if (hero->timers.state <= hero->jump.pushOffTime)
			break;
		if (hero->timers.state == hero->jump.pushOffTime + 1) {
			if (hero->jump.useNonParabAscent) {
				float frames = (float)(hero->jump.nonParab.startThrustTime - hero->timers.state);
				if (frames > 0.f)
					ScaleAnim(hero, hero->jump.nonParab.thrustStartFrm, frames, hero->jump.animMayaScale, -1.f);
			} else if (hero->state != HERO_STATE_DOUBLE_JUMP) {
				s32 frames;
				GetJumpPeak(hero, hero->pos, hero->move.behavior, hero->jump.gravity, &frames);
				ScaleAnim(hero, hero->jump.peakFrm, (float)frames, hero->jump.animMayaScale, -1.f);
				hero->anim.speed = hero->anim.speed <? 1.5f;
			}
			break;
		}
		if (hero->jump.useNonParabAscent && hero->timers.state >= hero->jump.nonParab.startThrustTime &&
		    hero->timers.state < hero->jump.nonParab.endThrustTime) {
			float frames = (float)(hero->jump.nonParab.timeToPeakFrm - hero->jump.nonParab.startThrustTime);
			if (frames > 0.f)
				ScaleAnim(hero, hero->jump.peakFrm, frames, hero->jump.animMayaScale, -1.f);
			break;
		}
		if (hero->ground.underWater == 1) {
			PlaySound(hero, 12, 0);
			SpawnWaterSplash(hero, 3, 24, 1);
		}
		if (hero->jump.land_timer)
			hero->jump.land_timer = (s32)((float)hero->jump.land_timer + hero->heroSpeedAdjuster);
		else if (!hero->ground.offGood && hero->jump.descend && !earlyDouble) {
			PlayJumpLandSound(hero);
			hero->jump.land_timer = 1;
			hero->wallJumpChainCnt = 0;
			if (hero->stickStrength < .2f)
				hero->thrust.actual = hero->thrust.actual <? .041666668f;
			SetDust(hero, 5, 2, 0, 1, .016f, .002f);
			s32 start = (s32)hero->jump.gameLandFrm + 2;
			if (hero->anim.mayaFrm < hero->jump.landFrm - 1.5f)
				TransAnim(hero, pMoby->animSeqId, start, 7.f, 0);
		}
		if (hero->jump.land_timer)
			hero->anim.speed = 1.f;
		else if (hero->jump.descend) {
			if (pMoby->animSeqT < hero->jump.gameLandFrm) {
				if (hero->state == HERO_STATE_DOUBLE_JUMP && hero->anim.mayaFrm < 37.f) {
					Delt(hero->anim.speed, 1.f, .15f);
				} else {
					hero->jump.framesToLand = (s32)PredictLand(hero, 60.f, hero->jump.gravity, -1.f);
					ScaleAnim(hero, hero->jump.landFrm, (float)hero->jump.framesToLand, hero->jump.animMayaScale, .2f);
				}
				if (!earlyDouble) {
					s32 start = (s32)hero->jump.gameLandFrm + 2;
					if (hero->anim.speed > 1.8f)
						TransAnim(hero, pMoby->animSeqId, start, (float)(hero->jump.framesToLand + 3), 0);
				}
				hero->anim.speed = (hero->anim.speed >? .2f) <? 2.7f;
			}
			if (hero->state == HERO_STATE_RUN_JUMP && hero->jump.landFrm - hero->anim.mayaFrm > 6.f &&
			    (pMoby->animSeqId == 12 ? true : pMoby->animSeqId == 13) &&
			    hero->thrust.ideal < D_3D3870[0] * .016666668f * .1f * hero->movementSpeedModifier &&
			    hero->move.speed2D < .041666668f) {
				float frames = 9.f / hero->anim.speed;
				TransAnim(hero, 14, ((s32)hero->anim.mayaFrm + 4) / 2, frames <? 10.f, 0);
				hero->state = HERO_STATE_JUMP;
			}
			if ((s32)hero->anim.mayaFrm == (s32)hero->jump.landFrm) {
				if (hero->ground.dist > 1.25f)
					transitionState(hero, HERO_STATE_FALL, 1, 0, 1);
				else {
					hero->pMoby->animSpeed = 0.f;
					hero->anim.speed = 0.f;
				}
			}
		}
		if (hero->jump.land_timer) {
			if (hero->state == HERO_STATE_LONG_JUMP) {
				if (transitionState(hero, HERO_STATE_SKID, 0, 0, 1)) {
					TransAnim(hero, 9, 0, -2.f, 0);
					s32 bits = 0x3f4ccccd;
					s128 taper = vecLoad(hero->move.taper.v);
					s128 scale = vecFromBits(bits);
					hero->move.taper.v = vecScale3(taper, scale);
				}
				break;
			}
			if (!hero->hotspots.noStand && !hero->timers.noInput &&
			    PadRingBitsOn(Pad_MappedPad(0x40, hero->mpIndex), 8, 0, hero->pPad) && hero->ground.offGood < 4) {
				if ((hero->lockOn.strafing || (hero->fps.active == 1 && PadRingBitsOn(0x28, 2, 0, hero->pPad) &&
				                               HandGadgetID(hero) != 1 && HandGadgetID(hero) != 15)) &&
				    hero->state != HERO_STATE_CHARGE_JUMP && hero->stickStrength > .9f) {
					if (GetSnapJumpDir(hero) != 2 &&
					    !(bootSettings.FirstPersonModeOn[hero->mpIndex] == 2 && hero->lockOn.strafingDir == 3)) {
						transitionState(hero, HERO_STATE_FLIP_JUMP, 1, 0, 1);
						goto finish;
					}
				}
				if (hero->thrust.ideal > PlayerWalkSpeedTable[0][3] * hero->movementSpeedModifier &&
				    FastDiffRots(hero->turn.ideal, hero->rot.z) < 1.0471976f &&
				    hero->move.speed2D > PlayerWalkSpeedTable[1][2] * hero->movementSpeedModifier * .016666668f * .85f) {
					transitionState(hero, HERO_STATE_RUN_JUMP, 1, 0, 1);
					goto finish;
				}
				goto ordinaryJump;
			}
		}
		if (hero->jump.land_timer >= 2 && hero->state != HERO_STATE_LONG_JUMP)
			JumpLandTransitions(hero);
		else if (hero->jump.descend && hero->timers.state >= hero->jump.minTimeToFall &&
		         hero->ground.dist > hero->jump.fallThresh)
			transitionState(hero, HERO_STATE_FALL, 1, 0, 1);
		s32 currentJump = hero->state;
		if (currentJump == HERO_STATE_CHARGE_JUMP && hero->timers.state >= 61 && hero->ground.dist > 1.5f) {
			transitionState(hero, HERO_STATE_FALL, 1, 0, 1);
			goto finish;
		}
		s32 landingState = hero->state;
		if ((landingState == HERO_STATE_LONG_JUMP || landingState == HERO_STATE_CHARGE_JUMP) &&
		    hero->timers.state >= 26 && hero->ground.stickLanding)
			hero->jump.minTimeToGlide = 20;
		s32 jumpState = hero->state;
		s32 glideTime = 20;
		if (jumpState == HERO_STATE_CHARGE_JUMP)
			glideTime = 8;
		if (jumpState == HERO_STATE_DOUBLE_JUMP && hero->ground.dist > 4.f) {
			if (!hero->jump.descend && hero->anim.speed < 1.3f)
				Delt(hero->anim.speed, 1.3f, .1f);
			glideTime = 17;
			hero->jump.minTimeToGlide = glideTime;
		}
		s32 lookBack = hero->timers.state - 4;
		if (lookBack < 2)
			lookBack = 2;
		if (lookBack > 30)
			lookBack = 30;
		if (!hero->jump.land_timer && !hero->jump.noGlide) {
			if (PadRingBitsOn(Pad_MappedPad(0x40, hero->mpIndex), lookBack, 0, hero->pPad) ||
			    hero->state == HERO_STATE_DOUBLE_JUMP || hero->state == HERO_STATE_HELI_JUMP ||
			    hero->state == HERO_STATE_ROCKET_JUMP) {
				if (hero->state != HERO_STATE_DOUBLE_JUMP) {
					s32 noStand = hero->hotspots.noStand;
					if (!(noStand && hero->ground.dist < .4f) &&
					    hero->jump.doubleJumpOk && hero->timers.state > 10 &&
					    (!hero->jump.descend || (hero->ground.dist > .7f &&
					                              fastAbs(RelativeZComponent(hero, hero->move.behavior)) < .09666667f))) {
						transitionState(hero, HERO_STATE_DOUBLE_JUMP, 1, 0, 1);
						goto checkJumpLedge;
					}
				}
				if (!hero->noClank && (hero->pPad->bits & Pad_MappedPad(0x40, hero->mpIndex)) &&
				         hero->timers.state > glideTime && hero->timers.state > hero->jump.minTimeToGlide) {
					float height = .6f;
					if (hero->state == HERO_STATE_RUN_JUMP || hero->state == HERO_STATE_JUMP)
						height = 1.f;
					if (hero->state == HERO_STATE_DOUBLE_JUMP)
						height = 1.5f;
					if (hero->ground.dist > height)
						transitionState(hero, HERO_STATE_GLIDE, 1, 0, 1);
				}
			}
		}
		checkJumpLedge:
		if (hero->ledge.valid && hero->state != HERO_STATE_FLIP_JUMP) {
			transitionState(hero, HERO_STATE_LEDGE_GRAB, 1, 0, 1);
			goto finish;
		}
		break;
	}
	case HERO_STATE_ELECTRIC_GET_HIT: {
		if (hero->timers.state > 40) {
			if (hero->hitPoints <= 0.f) {
				transitionState(hero, HERO_STATE_DEATH, 1, 0, 1);
				goto finish;
			}
			transitionState(hero, HERO_STATE_IDLE, 1, 0, 1);
			goto finish;
		}
		break;
	}
	case HERO_STATE_GET_HIT: {
		if (hero->anim.mayaFrm > 16.0f && hero->ground.offGood && hero->ground.dist > 1.0f) {
			if (hero->previousState == HERO_STATE_SKYDIVE) {
				if (hero->hitPoints <= 0.0f) {
					transitionState(hero, HERO_STATE_DEATH_FALL, 1, 0, 1);
				} else {
					transitionState(hero, HERO_STATE_SKYDIVE, 0, 0, 1);
					TransAnim(hero, 111, 0, 11.0f, 0);
				}
			} else {
				transitionState(hero, HERO_STATE_FALL, 1, 0, 1);
				goto finish;
			}
			break;
		}
		if (hero->timers.state < 28)
			break;
		if (hero->hitPoints <= 0.0f) {
			if (hero->hotspots.lava) {
				transitionState(hero, HERO_STATE_LAVA_DEATH, 1, 0, 1);
				goto finish;
			} else if (hero->previousState == HERO_STATE_SKYDIVE) {
				transitionState(hero, HERO_STATE_DEATH_FALL, 1, 0, 1);
				goto finish;
			} else {
				transitionState(hero, HERO_STATE_DEATH, 1, 0, 1);
				goto finish;
			}
		} else if (hero->lookAndGetHit) {
			transitionState(hero, HERO_STATE_TARGETING, 1, 0, 1);
			goto finish;
		} else if (hero->previousState == HERO_STATE_SKYDIVE)
			transitionState(hero, HERO_STATE_SKYDIVE, 1, 0, 1);
		else {
			ScaleMotion(hero, 0.2f);
			transitionState(hero, HERO_STATE_IDLE, 0, 0, 1);
			goto finish;
		}
		break;
	}
	case HERO_STATE_GET_FLATTENED:
		if (hero->anim.flags & 2)
			TransAnim(hero, 54, 0, 2.0f, 0);
		if (hero->timers.state > 60 || (!hero->isLocal && hero->timers.state > 40))
			Death(hero, false);
		break;
	case HERO_STATE_LOOK:
	case HERO_STATE_TARGETING: {
		if (hero->ground.offGood >= 5 && hero->ground.dist > 0.4f) {
			if (hero->previousState == HERO_STATE_GLIDE && hero->timers.state < 15)
				goto finish;
			transitionState(hero, HERO_STATE_FALL, 1, 0, 1);
			goto finish;
		}
		if (hero->lookAndThrowWrench) {
			if (hero->anim.mayaFrm > 34.0f || hero->gadgets[0].id != 1)
				hero->lookAndThrowWrench = 0;
			if (MayaFrameTrigger(hero, 32.0f))
				ThrowWrench(hero);
			break;
		}
		if (pMoby->animSeqId != CoreIdle(hero, 0) && (hero->anim.flags & 2)) {
			bool playingFiringAnim = hero->firing && hero->cycleFiring && hero->pMoby->animSeqId == hero->firingAnim;
			if (!playingFiringAnim) {
				hero->firing = 0;
				TransAnim(hero, CoreIdle(hero, 0), 0, -2.0f, 0);
			}
		}
		if (!hero->cycleFiring || hero->invisible) {
			if (!hero->lookAndCrouch)
				Pad_MappedPad(8, hero->mpIndex);
			if (!(hero->pPad->bits & Pad_MappedPad(8, hero->mpIndex)) && hero->pMoby->animSeqId != 0 &&
			    hero->pMoby->animSeqId != 6)
				hero->lookAndCrouch = 0;
		}
		if ((hero->pPad->bits & Pad_MappedPad(4, hero->mpIndex)) &&
		    (!hero->isLocal || !GUI_IsRadarSelectActive(((s32(**)(Hero *))hero->__vtable)[19](hero))))
			break;
		Pad_MappedPad(8, hero->mpIndex);
		if (bootSettings.FirstPersonModeOn[hero->mpIndex])
			hero->lookModeTimeout = 20;
		transitionState(hero, HERO_STATE_IDLE, 0, 0, 1);
		s32 idle = CoreIdle(hero, 1);
		if (hero->gadgets[0].id == 1 && hero->gadgets[0].detached)
			idle = 45;
		s32 rate = hero->pMoby->animSeqId == 45 ? 12 : 8;
		if (hero->pMoby->animSeqId != idle) {
			if (idle == 45) {
				transitionState(hero, HERO_STATE_THROW_ATTACK, 1, 0, 1);
				TransAnim(hero, 45, 1, rate, 0);
			} else
				TransAnim(hero, idle, 0, rate, 0);
		}
		ScreenColorEffect[0] = 0;
		break;
	}
	case HERO_STATE_WALLOPER_ATTACK: {
		if (hero->gadgets[0].pMoby && !hero->anim.interping && hero->anim.mayaFrm > 20.0f)
			transitionState(hero, HERO_STATE_IDLE, 0, 0, 1);
		break;
	}
	case HERO_STATE_GLOVE_ATTACK: {
		if (hero->anim.mayaFrm > 19.0f && PadRingBitsOn(Pad_MappedPad(0x40, hero->mpIndex), 11, 0, hero->pPad)) {
		attackJump:
			Pad_MappedPad(8, hero->mpIndex);
		ordinaryJump:
			transitionState(hero, HERO_STATE_JUMP, 1, 0, 1);
			break;
		}
		if (hero->anim.mayaFrm >= 21.0f)
			transitionState(hero, HERO_STATE_IDLE, 0, 0, 1);
		break;
	}

	default:
		break;
	}
finish:
	if (stateType != hero->stateType)
		KillLoopingSounds(hero);
	if (subState != hero->subState)
		hero->timers.subState = 0;
	if (seqState != pMoby->animSeqId)
		hero->timers.animState = 0;
}

#undef checkWalkCamera
#undef transitionLength
#undef probeLedge
#undef transitionSinCos
#undef addTransitionOffset
#undef addTransitionOffsetOrdered
#undef walkTargetDistance
