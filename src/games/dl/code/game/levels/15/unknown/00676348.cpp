// Level image 15, .text piece unknown/00676348 at 0x00676348 (0x14e8 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. SHARED(name,
// shared_name) marks one that other level images have too: decompile it once, in
// code/game/levels/shared/. The build links the compiled function, or the split's
// assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

SAME_AS_BOOT(func_00676348, func_00515710);
SAME_AS_BOOT(func_00676350, InitForCheats);
SHARED(func_00676358, SendGetHitMessage__9LocalHeroR4vec4bScT2);
SHARED(func_00676418, UpdateNetData__9LocalHero);
SHARED(func_006764B0, UpdateHeroes__9LocalHero);
SHARED(func_00676520, Create__9LocalHeroii);
SHARED(func_00676590, CreateCampaignHero__9LocalHeroi);
SHARED(func_006768C8, CreateMultiHero__9LocalHeroi);
SAME_AS_BOOT(func_00677500, InitForCheats);
SAME_AS_BOOT(func_00677508, func_0044A408);
SHARED(func_00677510, __4Hero);
SAME_AS_BOOT(func_006777A0, IsTrackingRegisters);
INCLUDE_ASM("build/levels/15/asm/nonmatchings/unknown/00676348", func_006777A8);
SHARED(func_006777B0, Initialize__10GuberEvent);
