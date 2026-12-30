// Level image 02, .text piece unknown/00658158 at 0x00658158 (0x14e8 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. SHARED(name,
// shared_name) marks one that other level images have too: decompile it once, in
// code/game/levels/shared/. The build links the compiled function, or the split's
// assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

SAME_AS_BOOT(func_00658158, func_00515710);
SAME_AS_BOOT(func_00658160, InitForCheats);
SHARED(func_00658168, SendGetHitMessage__9LocalHeroR4vec4bScT2);
SHARED(func_00658228, UpdateNetData__9LocalHero);
SHARED(func_006582C0, UpdateHeroes__9LocalHero);
SHARED(func_00658330, Create__9LocalHeroii);
SHARED(func_006583A0, CreateCampaignHero__9LocalHeroi);
SHARED(func_006586D8, CreateMultiHero__9LocalHeroi);
SAME_AS_BOOT(func_00659310, InitForCheats);
SAME_AS_BOOT(func_00659318, func_0044A408);
SHARED(func_00659320, __4Hero);
SAME_AS_BOOT(func_006595B0, IsTrackingRegisters);
INCLUDE_ASM("build/levels/02/asm/nonmatchings/unknown/00658158", func_006595B8);
SHARED(func_006595C0, Initialize__10GuberEvent);
