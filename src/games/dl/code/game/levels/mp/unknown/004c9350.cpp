// Level image mp, .text piece unknown/004c9350 at 0x004c9350 (0x1b8 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. The build links
// boot's compiled function, or the split's assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

SAME_AS_BOOT(func_004C9350, FUN_0044cec8);
SAME_AS_BOOT(func_004C9430, FUN_0044cfa8);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/unknown/004c9350", func_004C9470);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/unknown/004c9350", func_004C94A0);
