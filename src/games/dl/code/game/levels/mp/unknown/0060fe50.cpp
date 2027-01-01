// Level image mp, .text piece unknown/0060fe50 at 0x0060fe50 (0x14e8 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. SHARED(name,
// shared_name) marks one that other level images have too: decompile it once, in
// code/game/levels/shared/. The build links the compiled function, or the split's
// assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

struct FpsCamVars;

FpsCamVars *fpsCamVarsCtor(FpsCamVars *pThis) __asm__("__10FpsCamVars");

SAME_AS_BOOT(func_0060FE50, func_00515710);
SAME_AS_BOOT(func_0060FE58, InitForCheats);
SHARED(SendGetHitMessage__9LocalHeroR4vec4bScT2, SendGetHitMessage__9LocalHeroR4vec4bScT2);
SHARED(UpdateNetData__9LocalHero, UpdateNetData__9LocalHero);
SHARED(UpdateHeroes__9LocalHero, UpdateHeroes__9LocalHero);
SHARED(Create__9LocalHeroii, Create__9LocalHeroii);
SHARED(CreateCampaignHero__9LocalHeroi, CreateCampaignHero__9LocalHeroi);
SHARED(CreateMultiHero__9LocalHeroi, CreateMultiHero__9LocalHeroi);
SAME_AS_BOOT(CreateBotHero__9LocalHeroi, InitForCheats);
SAME_AS_BOOT(func_00611010, func_0044A408);
SHARED(__4Hero, __4Hero);
SHARED(getSlot__9LocalHero, getSlot__9LocalHero);
/* FpsCamVars::FpsCamVars(): the constructor has nothing to initialize. */
GAME_SECTION(__10FpsCamVars) FpsCamVars *fpsCamVarsCtor(FpsCamVars *pThis)
{
	return pThis;
}

SHARED(Initialize__10GuberEvent, Initialize__10GuberEvent);
