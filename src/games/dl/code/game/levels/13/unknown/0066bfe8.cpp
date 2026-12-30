// Level image 13, .text piece unknown/0066bfe8 at 0x0066bfe8 (0x14e8 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. SHARED(name,
// shared_name) marks one that other level images have too: decompile it once, in
// code/game/levels/shared/. The build links the compiled function, or the split's
// assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

SAME_AS_BOOT(func_0066BFE8, func_00515710);
SAME_AS_BOOT(func_0066BFF0, InitForCheats);
SHARED(func_0066BFF8, SendGetHitMessage__9LocalHeroR4vec4bScT2);
SHARED(func_0066C0B8, UpdateNetData__9LocalHero);
SHARED(func_0066C150, UpdateHeroes__9LocalHero);
SHARED(func_0066C1C0, Create__9LocalHeroii);
SHARED(func_0066C230, CreateCampaignHero__9LocalHeroi);
SHARED(func_0066C568, CreateMultiHero__9LocalHeroi);
SAME_AS_BOOT(func_0066D1A0, InitForCheats);
SAME_AS_BOOT(func_0066D1A8, func_0044A408);
SHARED(func_0066D1B0, __4Hero);
SAME_AS_BOOT(func_0066D440, IsTrackingRegisters);
INCLUDE_ASM("build/levels/13/asm/nonmatchings/unknown/0066bfe8", func_0066D448);
SHARED(func_0066D450, Initialize__10GuberEvent);
