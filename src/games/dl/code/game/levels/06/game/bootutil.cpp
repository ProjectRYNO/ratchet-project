// Level image 06, .text piece game/bootutil at 0x0053a600 (0x9a8 bytes).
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
SHARED(func_0053A7C0, func_00500848);
SHARED(func_0053A818, func_005008A0);
SAME_AS_BOOT(MB_randVector, MB_randVector);
SAME_AS_BOOT(MB_randSphere, MB_randSphere);
SHARED(func_0053A9E8, func_00500A70);
SHARED(func_0053AA98, func_00500B20);
SAME_AS_BOOT(MB_IsDead, MB_IsDead);
