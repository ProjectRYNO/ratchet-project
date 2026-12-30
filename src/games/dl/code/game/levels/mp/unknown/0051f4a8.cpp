// Level image mp, .text piece unknown/0051f4a8 at 0x0051f4a8 (0x2f8 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. The build links
// boot's compiled function, or the split's assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

INCLUDE_ASM("build/levels/mp/asm/nonmatchings/unknown/0051f4a8", func_0051F4A8);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/unknown/0051f4a8", func_0051F630);
SAME_AS_BOOT(func_0051F798, func_00438C80);
