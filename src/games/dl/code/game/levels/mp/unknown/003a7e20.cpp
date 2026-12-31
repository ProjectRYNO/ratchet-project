// Level image mp, .text piece unknown/003a7e20 at 0x003a7e20 (0x578 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. SHARED(name,
// shared_name) marks one that other level images have too: decompile it once, in
// code/game/levels/shared/. The build links the compiled function, or the split's
// assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

SHARED(func_003A7E20, func_003A7E20);
SAME_AS_BOOT(func_003A7FF0, SpawnMoby_428);
SHARED(UpdateMoby_428__FP12MobyInstance, UpdateMoby_428__FP12MobyInstance);
