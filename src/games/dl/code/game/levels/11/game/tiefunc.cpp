// Level image 11, .text piece game/tiefunc at 0x005d50a8 (0x5228 bytes).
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
SHARED(func_005D51F0, func_00592BA8);
SHARED(func_005D5248, func_00592C00);
SHARED(func_005D52E8, func_00592CA0);
SHARED(func_005D5370, func_00592D28);
SHARED(func_005D53E0, func_00592D98);
SHARED(func_005D5458, func_00592E10);
INCLUDE_ASM("build/levels/11/asm/nonmatchings/game/tiefunc", func_005D63AC);
SHARED(func_005D63D8, func_00593D90);
SHARED(func_005D6CD0, func_00594688);
INCLUDE_ASM("build/levels/11/asm/nonmatchings/game/tiefunc", func_005D7760);
INCLUDE_ASM("build/levels/11/asm/nonmatchings/game/tiefunc", func_005D7788);
SHARED(func_005D77B0, func_00595168);
INCLUDE_ASM("build/levels/11/asm/nonmatchings/game/tiefunc", func_005D81EC);
INCLUDE_ASM("build/levels/11/asm/nonmatchings/game/tiefunc", func_005D8214);
SHARED(func_005D8240, func_00595BF8);
SHARED(func_005D8500, func_00595EB8);
SHARED(func_005D8C48, func_00596600);
SHARED(func_005D8C70, func_00596628);
SHARED(func_005D8D90, func_00596748);
SHARED(func_005D8DC8, func_00596780);
INCLUDE_ASM("build/levels/11/asm/nonmatchings/game/tiefunc", func_005DA038);
SHARED(func_005DA060, func_01_0062F6A8);
INCLUDE_ASM("build/levels/11/asm/nonmatchings/game/tiefunc", func_005DA158);
