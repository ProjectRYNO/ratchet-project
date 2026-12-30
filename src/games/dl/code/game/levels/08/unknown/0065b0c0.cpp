// Level image 08, .text piece unknown/0065b0c0 at 0x0065b0c0 (0x14e8 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. SHARED(name,
// shared_name) marks one that other level images have too: decompile it once, in
// code/game/levels/shared/. The build links the compiled function, or the split's
// assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

SAME_AS_BOOT(func_0065B0C0, func_00515710);
SAME_AS_BOOT(func_0065B0C8, InitForCheats);
SHARED(func_0065B0D0, SendGetHitMessage__9LocalHeroR4vec4bScT2);
SHARED(func_0065B190, UpdateNetData__9LocalHero);
SHARED(func_0065B228, UpdateHeroes__9LocalHero);
SHARED(func_0065B298, Create__9LocalHeroii);
SHARED(func_0065B308, CreateCampaignHero__9LocalHeroi);
SHARED(func_0065B640, CreateMultiHero__9LocalHeroi);
SAME_AS_BOOT(func_0065C278, InitForCheats);
SAME_AS_BOOT(func_0065C280, func_0044A408);
SHARED(func_0065C288, __4Hero);
SAME_AS_BOOT(func_0065C518, IsTrackingRegisters);
INCLUDE_ASM("build/levels/08/asm/nonmatchings/unknown/0065b0c0", func_0065C520);
SHARED(func_0065C528, Initialize__10GuberEvent);
