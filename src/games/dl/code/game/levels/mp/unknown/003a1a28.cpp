// Level image mp, .text piece unknown/003a1a28 at 0x003a1a28 (0x42b0 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. SHARED(name,
// shared_name) marks one that other level images have too: decompile it once, in
// code/game/levels/shared/. The build links the compiled function, or the split's
// assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

SHARED(UpdateMoby_122__FP12MobyInstance, UpdateMoby_122__FP12MobyInstance);
SHARED(func_003A1DF8, func_003A1DF8);
SAME_AS_BOOT(func_003A2000, _167_DrawMesh);
SAME_AS_BOOT(func_003A29C0, _167_CreatePartFx);
SHARED(func_003A3038, func_003A3038);
SAME_AS_BOOT(UpdateMoby_3709__FP12MobyInstance, FUN_0042bd60);
