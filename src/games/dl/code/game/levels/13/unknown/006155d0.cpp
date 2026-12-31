// Level image 13, .text piece unknown/006155d0 at 0x006155d0 (0x200 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. SHARED(name,
// shared_name) marks one that other level images have too: decompile it once, in
// code/game/levels/shared/. The build links the compiled function, or the split's
// assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

INCLUDE_ASM("build/levels/13/asm/nonmatchings/unknown/006155d0", func_006155D0);
INCLUDE_ASM("build/levels/13/asm/nonmatchings/unknown/006155d0", func_006156D0);
