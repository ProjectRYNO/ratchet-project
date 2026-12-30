// Level image 04, .text piece unknown/00657fe8 at 0x00657fe8 (0x14e8 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. SHARED(name,
// shared_name) marks one that other level images have too: decompile it once, in
// code/game/levels/shared/. The build links the compiled function, or the split's
// assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

SAME_AS_BOOT(func_00657FE8, func_00515710);
SAME_AS_BOOT(func_00657FF0, InitForCheats);
SHARED(func_00657FF8, SendGetHitMessage__9LocalHeroR4vec4bScT2);
SHARED(func_006580B8, UpdateNetData__9LocalHero);
SHARED(func_00658150, UpdateHeroes__9LocalHero);
SHARED(func_006581C0, Create__9LocalHeroii);
SHARED(func_00658230, CreateCampaignHero__9LocalHeroi);
SHARED(func_00658568, CreateMultiHero__9LocalHeroi);
SAME_AS_BOOT(func_006591A0, InitForCheats);
SAME_AS_BOOT(func_006591A8, func_0044A408);
SHARED(func_006591B0, __4Hero);
SAME_AS_BOOT(func_00659440, IsTrackingRegisters);
INCLUDE_ASM("build/levels/04/asm/nonmatchings/unknown/00657fe8", func_00659448);
SHARED(func_00659450, Initialize__10GuberEvent);
