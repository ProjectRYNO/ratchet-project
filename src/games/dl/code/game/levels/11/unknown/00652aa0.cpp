// Level image 11, .text piece unknown/00652aa0 at 0x00652aa0 (0x14e8 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. SHARED(name,
// shared_name) marks one that other level images have too: decompile it once, in
// code/game/levels/shared/. The build links the compiled function, or the split's
// assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

SAME_AS_BOOT(func_00652AA0, func_00515710);
SAME_AS_BOOT(func_00652AA8, InitForCheats);
SHARED(func_00652AB0, SendGetHitMessage__9LocalHeroR4vec4bScT2);
SHARED(func_00652B70, UpdateNetData__9LocalHero);
SHARED(func_00652C08, UpdateHeroes__9LocalHero);
SHARED(func_00652C78, Create__9LocalHeroii);
SHARED(func_00652CE8, CreateCampaignHero__9LocalHeroi);
SHARED(func_00653020, CreateMultiHero__9LocalHeroi);
SAME_AS_BOOT(func_00653C58, InitForCheats);
SAME_AS_BOOT(func_00653C60, func_0044A408);
SHARED(func_00653C68, __4Hero);
SAME_AS_BOOT(func_00653EF8, IsTrackingRegisters);
INCLUDE_ASM("build/levels/11/asm/nonmatchings/unknown/00652aa0", func_00653F00);
SHARED(func_00653F08, Initialize__10GuberEvent);
