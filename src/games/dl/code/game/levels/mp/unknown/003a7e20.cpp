// Level image mp, .text piece unknown/003a7e20 at 0x003a7e20 (0x578 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. The build links
// boot's compiled function, or the split's assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

INCLUDE_ASM("build/levels/mp/asm/nonmatchings/unknown/003a7e20", func_003A7E20);
SAME_AS_BOOT(func_003A7FF0, SpawnMoby_428);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/unknown/003a7e20", UpdateMoby_428__FP12MobyInstance);
