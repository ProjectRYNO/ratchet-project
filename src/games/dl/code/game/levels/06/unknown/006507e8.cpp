// Level image 06, .text piece unknown/006507e8 at 0x006507e8 (0x14e8 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. SHARED(name,
// shared_name) marks one that other level images have too: decompile it once, in
// code/game/levels/shared/. The build links the compiled function, or the split's
// assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

SAME_AS_BOOT(func_006507E8, func_00515710);
SAME_AS_BOOT(func_006507F0, InitForCheats);
SHARED(func_006507F8, SendGetHitMessage__9LocalHeroR4vec4bScT2);
SHARED(func_006508B8, UpdateNetData__9LocalHero);
SHARED(func_00650950, UpdateHeroes__9LocalHero);
SHARED(func_006509C0, Create__9LocalHeroii);
SHARED(func_00650A30, CreateCampaignHero__9LocalHeroi);
SHARED(func_00650D68, CreateMultiHero__9LocalHeroi);
SAME_AS_BOOT(func_006519A0, InitForCheats);
SAME_AS_BOOT(func_006519A8, func_0044A408);
SHARED(func_006519B0, __4Hero);
SAME_AS_BOOT(func_00651C40, IsTrackingRegisters);
INCLUDE_ASM("build/levels/06/asm/nonmatchings/unknown/006507e8", func_00651C48);
SHARED(func_00651C50, Initialize__10GuberEvent);
