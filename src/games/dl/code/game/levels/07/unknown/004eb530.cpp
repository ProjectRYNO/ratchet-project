// Level image 07, .text piece unknown/004eb530 at 0x004eb530 (0x1b8 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. SHARED(name,
// shared_name) marks one that other level images have too: decompile it once, in
// code/game/levels/shared/. The build links the compiled function, or the split's
// assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

SAME_AS_BOOT(func_004EB530, FUN_0044cec8);
SAME_AS_BOOT(func_004EB610, FUN_0044cfa8);
SHARED(func_004EB650, func_004C9470);
SHARED(func_004EB680, func_004C94A0);
