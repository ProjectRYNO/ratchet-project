// Level image 01, .text piece game/update/moby9450 at 0x0046ab38 (0x1978 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. SHARED(name,
// shared_name) marks one that other level images have too: decompile it once, in
// code/game/levels/shared/. The build links the compiled function, or the split's
// assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

SAME_AS_BOOT(M9450_SpawnMoby, M9450_SpawnMoby);
SHARED(func_0046AE78, func_01_0046AE78);
SHARED(func_0046AEB0, func_01_0046AEB0);
SHARED(func_0046AF50, func_01_0046AF50);
SHARED(func_0046AF90, func_01_0046AF90);
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/update/moby9450", func_0046B140);
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/update/moby9450", func_0046B1F0);
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/update/moby9450", func_0046B538);
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/update/moby9450", func_0046B6C8);
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/update/moby9450", func_0046B7D8);
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/update/moby9450", func_0046C198);
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/update/moby9450", UpdateMoby_9454__FP12MobyInstance);
