// Level image 00, .text piece text/2F0F80 at 0x004f3218 (0x75808 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. SHARED(name,
// shared_name) marks one that other level images have too: decompile it once, in
// code/game/levels/shared/. The build links the compiled function, or the split's
// assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

INCLUDE_ASM("build/levels/00/asm/nonmatchings/text/2F0F80", __sce_dnas2_symbol80008);
INCLUDE_ASM("build/levels/00/asm/nonmatchings/text/2F0F80", __sce_dnas2_symbol80009);
INCLUDE_ASM("build/levels/00/asm/nonmatchings/text/2F0F80", __sce_dnas2_symbol80002);
