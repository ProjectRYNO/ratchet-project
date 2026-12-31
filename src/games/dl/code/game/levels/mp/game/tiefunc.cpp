// Level image mp, .text piece game/tiefunc at 0x00592a60 (0x5130 bytes).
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
SHARED(func_00592BA8, func_00592BA8);
SHARED(func_00592C00, func_00592C00);
SHARED(func_00592CA0, func_00592CA0);
SHARED(func_00592D28, func_00592D28);
SHARED(func_00592D98, func_00592D98);
SHARED(func_00592E10, func_00592E10);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/tiefunc", func_00593D64);
SHARED(func_00593D90, func_00593D90);
SHARED(func_00594688, func_00594688);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/tiefunc", func_00595118);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/tiefunc", func_00595140);
SHARED(func_00595168, func_00595168);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/tiefunc", func_00595BA4);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/tiefunc", func_00595BCC);
SHARED(func_00595BF8, func_00595BF8);
SHARED(func_00595EB8, func_00595EB8);
SHARED(func_00596600, func_00596600);
SHARED(func_00596628, func_00596628);
SHARED(func_00596748, func_00596748);
SHARED(func_00596780, func_00596780);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/tiefunc", func_005979F0);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/tiefunc", func_00597A18);
