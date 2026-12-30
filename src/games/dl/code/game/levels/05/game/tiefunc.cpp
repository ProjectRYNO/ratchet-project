// Level image 05, .text piece game/tiefunc at 0x00600cb0 (0x5228 bytes).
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
SHARED(func_00600DF8, func_00592BA8);
SHARED(func_00600E50, func_00592C00);
SHARED(func_00600EF0, func_00592CA0);
SHARED(func_00600F78, func_00592D28);
SHARED(func_00600FE8, func_00592D98);
SHARED(func_00601060, func_00592E10);
INCLUDE_ASM("build/levels/05/asm/nonmatchings/game/tiefunc", func_00601FB4);
SHARED(func_00601FE0, func_00593D90);
SHARED(func_006028D8, func_00594688);
INCLUDE_ASM("build/levels/05/asm/nonmatchings/game/tiefunc", func_00603368);
INCLUDE_ASM("build/levels/05/asm/nonmatchings/game/tiefunc", func_00603390);
SHARED(func_006033B8, func_00595168);
INCLUDE_ASM("build/levels/05/asm/nonmatchings/game/tiefunc", func_00603DF4);
INCLUDE_ASM("build/levels/05/asm/nonmatchings/game/tiefunc", func_00603E1C);
SHARED(func_00603E48, func_00595BF8);
SHARED(func_00604108, func_00595EB8);
SHARED(func_00604850, func_00596600);
SHARED(func_00604878, func_00596628);
SHARED(func_00604998, func_00596748);
SHARED(func_006049D0, func_00596780);
INCLUDE_ASM("build/levels/05/asm/nonmatchings/game/tiefunc", func_00605C40);
SHARED(func_00605C68, func_01_0062F6A8);
INCLUDE_ASM("build/levels/05/asm/nonmatchings/game/tiefunc", func_00605D60);
