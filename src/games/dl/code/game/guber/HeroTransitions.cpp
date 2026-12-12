#include "common.h"
#include "game_section.h"
#include "Hero.h"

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

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/HeroTransitions", Transitions);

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

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/HeroTransitions", GadgetTransitions);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/HeroTransitions", SwimSurfTransition);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/HeroTransitions", UnderwaterTransitions);

JUNK_ASM(func_0053C8C0, "\taddiu $29, $29, 0x10\n\tnop\n\taddiu $29, $29, 0x130\n\tnop\n\taddiu $29, $29, 0xf0\n\tnop\n\tlw $2, 0x2b0($2)\n\tnop\n\taddiu $29, $29, 0x20\n\tnop\n\taddiu $29, $29, 0x20\n\tnop\n\taddiu $29, $29, 0x10\n\tnop\n");
