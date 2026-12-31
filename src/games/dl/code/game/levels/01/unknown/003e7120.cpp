// Level image 01, .text piece unknown/003e7120 at 0x003e7120 (0x79f0 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. SHARED(name,
// shared_name) marks one that other level images have too: decompile it once, in
// code/game/levels/shared/. The build links the compiled function, or the split's
// assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

SHARED(UpdateMoby_428__FP12MobyInstance, UpdateMoby_428__FP12MobyInstance);
SHARED(func_003E7248, func_003B3178);
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/003e7120", func_003E7610);
SHARED(func_003E7850, func_003B3780);
SHARED(func_003E7A00, func_003B3930);
SHARED(func_003E7B78, func_003B3AA8);
SHARED(func_003E7D58, func_003B3C88);
SHARED(func_003E7FC8, func_003B3EF8);
SHARED(func_003E85C8, func_003B44F8);
SHARED(func_003E9B60, func_003B5A90);
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/003e7120", func_003E9CA0);
SHARED(func_003E9D00, func_003B5C30);
SHARED(func_003E9D50, func_003B5C80);
SAME_AS_BOOT(func_003E9EB0, InitForCheats);
SHARED(func_003E9EB8, func_003B5DE8);
SHARED(func_003EA180, func_003B60B0);
SHARED(func_003EA228, func_003B6158);
SHARED(func_003EA440, func_003B6370);
SAME_AS_BOOT(func_003EA618, M4244_UpdateShotTargeting);
SHARED(func_003EA770, func_003B66A0);
SHARED(func_003EACF8, func_003B6C28);
SHARED(UpdateMoby_4244__FP12MobyInstance, UpdateMoby_4244__FP12MobyInstance);
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/003e7120", func_003EBCC0);
SAME_AS_BOOT(func_003EBCE0, InitForCheats);
SAME_AS_BOOT(func_003EBCE8, InitForCheats);
SHARED(func_003EBCF0, func_003B7C20);
SHARED(func_003EBEB8, func_003B7DE8);
SHARED(func_003EC1F0, func_003B8120);
SHARED(func_003EC360, func_003B8290);
SAME_AS_BOOT(func_003EC510, M3303_CapBolt);
SHARED(func_003EC538, func_003B8468);
SHARED(func_003ECB50, func_003B8A80);
SHARED(func_003ED358, func_003B9288);
SHARED(func_003EE3D8, func_003BA308);
SHARED(func_003EE4B8, func_003BA3E8);
SHARED(func_003EE6E8, func_003A1DF8);
SHARED(func_003EE8F0, func_01_003EE8F0);
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/003e7120", func_003EE930);
SHARED(func_003EE950, func_01_003EE950);
SHARED(func_003EEA00, func_01_003EEA00);
SHARED(func_003EEA20, func_003C3A48);
