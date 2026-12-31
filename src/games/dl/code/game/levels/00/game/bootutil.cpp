// Level image 00, .text piece game/bootutil at 0x005e6058 (0x5a0 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. SHARED(name,
// shared_name) marks one that other level images have too: decompile it once, in
// code/game/levels/shared/. The build links the compiled function, or the split's
// assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

SAME_AS_BOOT(MB_IsPntInCuboid, MB_IsPntInCuboid);
SAME_AS_BOOT(MB_rand, MB_rand);
SAME_AS_BOOT(MB_randRangeInt, MB_randRangeInt);
SAME_AS_BOOT(MB_randRange, MB_randRange);
SAME_AS_BOOT(MB_randRange2, MB_randRange2);
SAME_AS_BOOT(MB_randRot, MB_randRot);
SAME_AS_BOOT(MB_randVector, MB_randVector);
SAME_AS_BOOT(MB_randSphere, MB_randSphere);
INCLUDE_ASM("build/levels/00/asm/nonmatchings/game/bootutil", func_005E6358);
SAME_AS_BOOT(func_005E64A8, InitForCheats);
SHARED(func_005E64B0, func_00500A70);
SAME_AS_BOOT(MB_IsDead, MB_IsDead);
