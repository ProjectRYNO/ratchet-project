// Level image 01, .text piece unknown/003d2b98 at 0x003d2b98 (0x8390 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. SHARED(name,
// shared_name) marks one that other level images have too: decompile it once, in
// code/game/levels/shared/. The build links the compiled function, or the split's
// assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

SHARED(func_003D2B98, func_003A7E20);
SHARED(func_003D2D68, func_003A97E0);
SHARED(func_003D38E0, func_003AA358);
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/003d2b98", func_003D3EA0);
SHARED(func_003D3EB0, func_003AA928);
SHARED(func_003D3F38, func_003AA9B0);
SHARED(func_003D3FD8, func_003AAA50);
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/003d2b98", func_003D4248);
SHARED(func_003D4270, func_01_003D4270);
SHARED(func_003D43C0, func_003AAE38);
SHARED(func_003D4418, func_003AAE90);
SHARED(func_003D4480, func_003AAEF8);
SHARED(func_003D44E0, func_003AAF58);
SHARED(func_003D4548, func_003AAFC0);
SHARED(func_003D49F8, func_003AB470);
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/003d2b98", func_003D5228);
SHARED(func_003D5238, func_01_003D5238);
SHARED(func_003D52C0, func_01_003D52C0);
SHARED(func_003D64F0, func_01_003D64F0);
SHARED(func_003D67D8, func_01_003D67D8);
SHARED(func_003D6868, func_01_003D6868);
SHARED(func_003D6920, func_01_003D6920);
SHARED(func_003D6AB8, func_01_003D6AB8);
SHARED(func_003D6C58, func_01_003D6C58);
SHARED(func_003D6CE8, func_01_003D6CE8);
SHARED(func_003D6D20, func_01_003D6D20);
SHARED(func_003D6E20, func_01_003D6E20);
SHARED(func_003D6EA0, func_01_003D6EA0);
SHARED(func_003D7008, func_01_003D7008);
SHARED(func_003D7098, func_01_003D7098);
SHARED(func_003D7250, func_01_003D7250);
SHARED(func_003D73F0, func_01_003D73F0);
SHARED(func_003D7570, func_01_003D7570);
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/003d2b98", func_003D7848);
SHARED(func_003D7858, func_01_003D7858);
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/003d2b98", func_003D7880);
SAME_AS_BOOT(func_003D7890, InitForCheats);
SAME_AS_BOOT(func_003D7898, mode_creditsInit);
SAME_AS_BOOT(func_003D78B8, mode_creditsInit);
SHARED(func_003D78D8, func_01_003D78D8);
SHARED(func_003D7900, func_003AC050);
SHARED(func_003D81E8, func_003AC938);
SHARED(func_003D8538, func_003ACC88);
SHARED(func_003D8760, func_003ACEB0);
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/003d2b98", func_003D87E8);
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/003d2b98", func_003D8858);
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/003d2b98", func_003DA030);
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/003d2b98", func_003DA310);
SHARED(func_003DA480, func_003DEF30);
SHARED(func_003DA5D8, func_003DF088);
SAME_AS_BOOT(func_003DA980, Spawn_Moby122);
SHARED(UpdateMoby_122__FP12MobyInstance, UpdateMoby_122__FP12MobyInstance);
