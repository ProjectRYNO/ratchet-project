// Level image mp, .text piece unknown/004e5aa8 at 0x004e5aa8 (0x170 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. The build links
// boot's compiled function, or the split's assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

SAME_AS_BOOT(func_004E5AA8, func_00485198);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/unknown/004e5aa8", func_004E5AB0);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/unknown/004e5aa8", func_004E5C00);
