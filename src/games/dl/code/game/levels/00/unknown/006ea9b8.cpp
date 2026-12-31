// Level image 00, .text piece unknown/006ea9b8 at 0x006ea9b8 (0x14e8 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. SHARED(name,
// shared_name) marks one that other level images have too: decompile it once, in
// code/game/levels/shared/. The build links the compiled function, or the split's
// assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

SAME_AS_BOOT(func_006EA9B8, func_00515710);
SAME_AS_BOOT(func_006EA9C0, InitForCheats);
SHARED(func_006EA9C8, SendGetHitMessage__9LocalHeroR4vec4bScT2);
SHARED(func_006EAA88, UpdateNetData__9LocalHero);
SHARED(func_006EAB20, UpdateHeroes__9LocalHero);
SHARED(func_006EAB90, Create__9LocalHeroii);
SHARED(func_006EAC00, CreateCampaignHero__9LocalHeroi);
SHARED(func_006EAF38, CreateMultiHero__9LocalHeroi);
SAME_AS_BOOT(func_006EBB70, InitForCheats);
SAME_AS_BOOT(func_006EBB78, func_0044A408);
SHARED(func_006EBB80, __4Hero);
INCLUDE_ASM("build/levels/00/asm/nonmatchings/unknown/006ea9b8", func_006EBE10);
INCLUDE_ASM("build/levels/00/asm/nonmatchings/unknown/006ea9b8", func_006EBE18);
SHARED(func_006EBE20, Initialize__10GuberEvent);
