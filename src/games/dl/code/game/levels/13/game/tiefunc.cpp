// Level image 13, .text piece game/tiefunc at 0x005ee5d0 (0x51a0 bytes).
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
SHARED(func_005EE718, func_00592BA8);
SHARED(func_005EE770, func_00592C00);
SHARED(func_005EE810, func_00592D28);
SHARED(func_005EE880, func_00592D98);
SHARED(func_005EE8F8, func_00592E10);
INCLUDE_ASM("build/levels/13/asm/nonmatchings/game/tiefunc", func_005EF84C);
SHARED(func_005EF878, func_00593D90);
SHARED(func_005F0170, func_00594688);
INCLUDE_ASM("build/levels/13/asm/nonmatchings/game/tiefunc", func_005F0C00);
INCLUDE_ASM("build/levels/13/asm/nonmatchings/game/tiefunc", func_005F0C28);
SHARED(func_005F0C50, func_00595168);
INCLUDE_ASM("build/levels/13/asm/nonmatchings/game/tiefunc", func_005F168C);
INCLUDE_ASM("build/levels/13/asm/nonmatchings/game/tiefunc", func_005F16B4);
SHARED(func_005F16E0, func_00595BF8);
SHARED(func_005F19A0, func_00595EB8);
SHARED(func_005F20E8, func_00596600);
SHARED(func_005F2110, func_00596628);
SHARED(func_005F2230, func_00596748);
SHARED(func_005F2268, func_00596780);
INCLUDE_ASM("build/levels/13/asm/nonmatchings/game/tiefunc", func_005F34D8);
SHARED(func_005F3500, func_01_0062F6A8);
INCLUDE_ASM("build/levels/13/asm/nonmatchings/game/tiefunc", func_005F35F8);
