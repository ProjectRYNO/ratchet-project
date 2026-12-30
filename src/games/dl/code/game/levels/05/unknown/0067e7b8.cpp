// Level image 05, .text piece unknown/0067e7b8 at 0x0067e7b8 (0x14e8 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. SHARED(name,
// shared_name) marks one that other level images have too: decompile it once, in
// code/game/levels/shared/. The build links the compiled function, or the split's
// assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

SAME_AS_BOOT(func_0067E7B8, func_00515710);
SAME_AS_BOOT(func_0067E7C0, InitForCheats);
SHARED(func_0067E7C8, SendGetHitMessage__9LocalHeroR4vec4bScT2);
SHARED(func_0067E888, UpdateNetData__9LocalHero);
SHARED(func_0067E920, UpdateHeroes__9LocalHero);
SHARED(func_0067E990, Create__9LocalHeroii);
SHARED(func_0067EA00, CreateCampaignHero__9LocalHeroi);
SHARED(func_0067ED38, CreateMultiHero__9LocalHeroi);
SAME_AS_BOOT(func_0067F970, InitForCheats);
SAME_AS_BOOT(func_0067F978, func_0044A408);
SHARED(func_0067F980, __4Hero);
SAME_AS_BOOT(func_0067FC10, IsTrackingRegisters);
INCLUDE_ASM("build/levels/05/asm/nonmatchings/unknown/0067e7b8", func_0067FC18);
SHARED(func_0067FC20, Initialize__10GuberEvent);
