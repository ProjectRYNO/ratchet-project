// Level image 15, .text piece unknown/005a4630 at 0x005a4630 (0xb10 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. SHARED(name,
// shared_name) marks one that other level images have too: decompile it once, in
// code/game/levels/shared/. The build links the compiled function, or the split's
// assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

SHARED(func_005A4630, func_0053F130);
SHARED(func_005A4AB8, func_0053F5B8);
SHARED(func_005A4BC8, func_01_005D62B8);
INCLUDE_ASM("build/levels/15/asm/nonmatchings/unknown/005a4630", func_005A4BD8);
SHARED(func_005A4C80, func_01_005D62C8);
SHARED(func_005A4D68, func_01_005D63B0);
SHARED(func_005A4DB8, func_01_005D6400);
SHARED(func_005A5040, func_01_005D68D0);
SHARED(func_005A5050, func_01_005D68E0);
SHARED(func_005A50F8, func_0053F6F0);
