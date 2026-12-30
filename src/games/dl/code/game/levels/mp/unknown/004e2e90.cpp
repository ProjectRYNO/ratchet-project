// Level image mp, .text piece unknown/004e2e90 at 0x004e2e90 (0xf0 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. The build links
// boot's compiled function, or the split's assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

INCLUDE_ASM("build/levels/mp/asm/nonmatchings/unknown/004e2e90", func_004E2E90);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/unknown/004e2e90", func_004E2F48);
