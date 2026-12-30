// Level image 05, .text piece game/update/moby9450 at 0x00497f98 (0x8f0 bytes).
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
SHARED(func_004982D8, func_01_0046AE78);
SHARED(func_00498310, func_01_0046AEB0);
SHARED(func_004983B0, func_01_0046AF50);
SHARED(func_004983F0, func_01_0046AF90);
INCLUDE_ASM("build/levels/05/asm/nonmatchings/game/update/moby9450", UpdateMoby_9454__FP12MobyInstance);
