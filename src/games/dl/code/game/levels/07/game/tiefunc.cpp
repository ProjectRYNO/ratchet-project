// Level image 07, .text piece game/tiefunc at 0x005c6010 (0x5228 bytes).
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
SHARED(func_005C6158, func_00592BA8);
SHARED(func_005C61B0, func_00592C00);
SHARED(func_005C6250, func_00592CA0);
SHARED(func_005C62D8, func_00592D28);
SHARED(func_005C6348, func_00592D98);
SHARED(func_005C63C0, func_00592E10);
INCLUDE_ASM("build/levels/07/asm/nonmatchings/game/tiefunc", func_005C7314);
SHARED(func_005C7340, func_00593D90);
SHARED(func_005C7C38, func_00594688);
INCLUDE_ASM("build/levels/07/asm/nonmatchings/game/tiefunc", func_005C86C8);
INCLUDE_ASM("build/levels/07/asm/nonmatchings/game/tiefunc", func_005C86F0);
SHARED(func_005C8718, func_00595168);
INCLUDE_ASM("build/levels/07/asm/nonmatchings/game/tiefunc", func_005C9154);
INCLUDE_ASM("build/levels/07/asm/nonmatchings/game/tiefunc", func_005C917C);
SHARED(func_005C91A8, func_00595BF8);
SHARED(func_005C9468, func_00595EB8);
SHARED(func_005C9BB0, func_00596600);
SHARED(func_005C9BD8, func_00596628);
SHARED(func_005C9CF8, func_00596748);
SHARED(func_005C9D30, func_00596780);
INCLUDE_ASM("build/levels/07/asm/nonmatchings/game/tiefunc", func_005CAFA0);
SHARED(func_005CAFC8, func_01_0062F6A8);
INCLUDE_ASM("build/levels/07/asm/nonmatchings/game/tiefunc", func_005CB0C0);
