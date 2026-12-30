// Level image 14, .text piece unknown/00665cb8 at 0x00665cb8 (0x14e8 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. SHARED(name,
// shared_name) marks one that other level images have too: decompile it once, in
// code/game/levels/shared/. The build links the compiled function, or the split's
// assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

SAME_AS_BOOT(func_00665CB8, func_00515710);
SAME_AS_BOOT(func_00665CC0, InitForCheats);
SHARED(func_00665CC8, SendGetHitMessage__9LocalHeroR4vec4bScT2);
SHARED(func_00665D88, UpdateNetData__9LocalHero);
SHARED(func_00665E20, UpdateHeroes__9LocalHero);
SHARED(func_00665E90, Create__9LocalHeroii);
SHARED(func_00665F00, CreateCampaignHero__9LocalHeroi);
SHARED(func_00666238, CreateMultiHero__9LocalHeroi);
SAME_AS_BOOT(func_00666E70, InitForCheats);
SAME_AS_BOOT(func_00666E78, func_0044A408);
SHARED(func_00666E80, __4Hero);
SAME_AS_BOOT(func_00667110, IsTrackingRegisters);
INCLUDE_ASM("build/levels/14/asm/nonmatchings/unknown/00665cb8", func_00667118);
SHARED(func_00667120, Initialize__10GuberEvent);
