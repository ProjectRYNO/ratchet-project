// Level image 04, .text piece unknown/005023b0 at 0x005023b0 (0x1b8 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. SHARED(name,
// shared_name) marks one that other level images have too: decompile it once, in
// code/game/levels/shared/. The build links the compiled function, or the split's
// assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

SAME_AS_BOOT(func_005023B0, FUN_0044cec8);
SAME_AS_BOOT(func_00502490, FUN_0044cfa8);
SHARED(func_005024D0, func_004C9470);
SHARED(func_00502500, func_004C94A0);
