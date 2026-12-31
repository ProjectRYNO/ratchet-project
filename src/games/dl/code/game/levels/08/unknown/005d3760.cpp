// Level image 08, .text piece unknown/005d3760 at 0x005d3760 (0x25c0 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. SHARED(name,
// shared_name) marks one that other level images have too: decompile it once, in
// code/game/levels/shared/. The build links the compiled function, or the split's
// assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

SHARED(func_005D3760, func_00589148);
SHARED(func_005D3868, func_00589250);
SHARED(func_005D3970, func_00589358);
SHARED(func_005D39F8, func_005893E0);
SHARED(func_005D3A48, func_00589430);
SHARED(func_005D5340, func_0058AD28);
SHARED(func_005D55F8, func_0058AFE0);
INCLUDE_ASM("build/levels/08/asm/nonmatchings/unknown/005d3760", func_005D5BA8);
