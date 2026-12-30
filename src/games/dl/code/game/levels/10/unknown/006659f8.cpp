// Level image 10, .text piece unknown/006659f8 at 0x006659f8 (0x14e8 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. SHARED(name,
// shared_name) marks one that other level images have too: decompile it once, in
// code/game/levels/shared/. The build links the compiled function, or the split's
// assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

SAME_AS_BOOT(func_006659F8, func_00515710);
SAME_AS_BOOT(func_00665A00, InitForCheats);
SHARED(func_00665A08, SendGetHitMessage__9LocalHeroR4vec4bScT2);
SHARED(func_00665AC8, UpdateNetData__9LocalHero);
SHARED(func_00665B60, UpdateHeroes__9LocalHero);
SHARED(func_00665BD0, Create__9LocalHeroii);
SHARED(func_00665C40, CreateCampaignHero__9LocalHeroi);
SHARED(func_00665F78, CreateMultiHero__9LocalHeroi);
SAME_AS_BOOT(func_00666BB0, InitForCheats);
SAME_AS_BOOT(func_00666BB8, func_0044A408);
SHARED(func_00666BC0, __4Hero);
SAME_AS_BOOT(func_00666E50, IsTrackingRegisters);
INCLUDE_ASM("build/levels/10/asm/nonmatchings/unknown/006659f8", func_00666E58);
SHARED(func_00666E60, Initialize__10GuberEvent);
