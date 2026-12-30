// Level image 08, .text piece game/tiefunc at 0x005dd710 (0x51a0 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. SHARED(name,
// shared_name) marks one that other level images have too: decompile it once, in
// code/game/levels/shared/. The build links the compiled function, or the split's
// assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

SAME_AS_BOOT(ResetTieLightingCache, ResetTieLightingCache);
SHARED(func_005DD858, func_00592BA8);
SHARED(func_005DD8B0, func_00592C00);
SHARED(func_005DD950, func_00592D28);
SHARED(func_005DD9C0, func_00592D98);
SHARED(func_005DDA38, func_00592E10);
INCLUDE_ASM("build/levels/08/asm/nonmatchings/game/tiefunc", func_005DE98C);
SHARED(func_005DE9B8, func_00593D90);
SHARED(func_005DF2B0, func_00594688);
INCLUDE_ASM("build/levels/08/asm/nonmatchings/game/tiefunc", func_005DFD40);
INCLUDE_ASM("build/levels/08/asm/nonmatchings/game/tiefunc", func_005DFD68);
SHARED(func_005DFD90, func_00595168);
INCLUDE_ASM("build/levels/08/asm/nonmatchings/game/tiefunc", func_005E07CC);
INCLUDE_ASM("build/levels/08/asm/nonmatchings/game/tiefunc", func_005E07F4);
SHARED(func_005E0820, func_00595BF8);
SHARED(func_005E0AE0, func_00595EB8);
SHARED(func_005E1228, func_00596600);
SHARED(func_005E1250, func_00596628);
SHARED(func_005E1370, func_00596748);
SHARED(func_005E13A8, func_00596780);
INCLUDE_ASM("build/levels/08/asm/nonmatchings/game/tiefunc", func_005E2618);
SHARED(func_005E2640, func_01_0062F6A8);
INCLUDE_ASM("build/levels/08/asm/nonmatchings/game/tiefunc", func_005E2738);
