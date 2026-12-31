// Level image 15, .text piece unknown/0061f988 at 0x0061f988 (0x200 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. SHARED(name,
// shared_name) marks one that other level images have too: decompile it once, in
// code/game/levels/shared/. The build links the compiled function, or the split's
// assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

INCLUDE_ASM("build/levels/15/asm/nonmatchings/unknown/0061f988", func_0061F988);
INCLUDE_ASM("build/levels/15/asm/nonmatchings/unknown/0061f988", func_0061FA88);
