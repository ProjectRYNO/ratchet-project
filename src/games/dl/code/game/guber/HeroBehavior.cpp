#include "common.h"
#include "game_section.h"
#include "game_vu0.h"
#include "../fastfunc.h"
#include "Hero.h"
MobyInstance *CreateMoby(s32, s32) __asm__("CreateMoby");
void PostUpdateMoby(MobyInstance *) __asm__("PostUpdateMoby");
s16 sound_MobyPlay(u32, u32, MobyInstance *) __asm__("sound_MobyPlay");
s128 VecLimitLen2(s128, float) __asm__("VecLimitLen2");
void SurfBob(Hero *) __asm__("SurfBob");
extern float NtscPalSpeedAdjuster;
void DoBehavior_IceCube(Hero *) __asm__("DoBehavior_IceCube");

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/HeroBehavior", DoBehavior);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/HeroBehavior", DoBehavior_NonMoving);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/HeroBehavior", DoBehavior_Walk);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/HeroBehavior", FUN_0052cba8);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/HeroBehavior", DoBehavior_Swing);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/HeroBehavior", DoBehavior_JumpAttack);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/HeroBehavior", DoBehavior_ComboAttack);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/HeroBehavior", DoBehavior_FlailAttack);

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
