// Level image 01, .text piece unknown/006a81d8 at 0x006a81d8 (0x14e8 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. SHARED(name,
// shared_name) marks one that other level images have too: decompile it once, in
// code/game/levels/shared/. The build links the compiled function, or the split's
// assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

SAME_AS_BOOT(func_006A81D8, func_00515710);
SAME_AS_BOOT(func_006A81E0, InitForCheats);
SHARED(func_006A81E8, SendGetHitMessage__9LocalHeroR4vec4bScT2);
SHARED(func_006A82A8, UpdateNetData__9LocalHero);
SHARED(func_006A8340, UpdateHeroes__9LocalHero);
SHARED(func_006A83B0, Create__9LocalHeroii);
SHARED(func_006A8420, CreateCampaignHero__9LocalHeroi);
SHARED(func_006A8758, CreateMultiHero__9LocalHeroi);
SAME_AS_BOOT(func_006A9390, InitForCheats);
SAME_AS_BOOT(func_006A9398, func_0044A408);
SHARED(func_006A93A0, __4Hero);
SAME_AS_BOOT(func_006A9630, IsTrackingRegisters);
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/006a81d8", func_006A9638);
SHARED(func_006A9640, Initialize__10GuberEvent);
