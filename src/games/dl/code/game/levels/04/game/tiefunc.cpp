// Level image 04, .text piece game/tiefunc at 0x005da550 (0x51a0 bytes).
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
SHARED(func_005DA698, func_00592BA8);
SHARED(func_005DA6F0, func_00592C00);
SHARED(func_005DA790, func_00592D28);
SHARED(func_005DA800, func_00592D98);
SHARED(func_005DA878, func_00592E10);
INCLUDE_ASM("build/levels/04/asm/nonmatchings/game/tiefunc", func_005DB7CC);
SHARED(func_005DB7F8, func_00593D90);
SHARED(func_005DC0F0, func_00594688);
INCLUDE_ASM("build/levels/04/asm/nonmatchings/game/tiefunc", func_005DCB80);
INCLUDE_ASM("build/levels/04/asm/nonmatchings/game/tiefunc", func_005DCBA8);
SHARED(func_005DCBD0, func_00595168);
INCLUDE_ASM("build/levels/04/asm/nonmatchings/game/tiefunc", func_005DD60C);
INCLUDE_ASM("build/levels/04/asm/nonmatchings/game/tiefunc", func_005DD634);
SHARED(func_005DD660, func_00595BF8);
SHARED(func_005DD920, func_00595EB8);
SHARED(func_005DE068, func_00596600);
SHARED(func_005DE090, func_00596628);
SHARED(func_005DE1B0, func_00596748);
SHARED(func_005DE1E8, func_00596780);
INCLUDE_ASM("build/levels/04/asm/nonmatchings/game/tiefunc", func_005DF458);
SHARED(func_005DF480, func_01_0062F6A8);
INCLUDE_ASM("build/levels/04/asm/nonmatchings/game/tiefunc", func_005DF578);
