// Level image 10, .text piece game/tiefunc at 0x005e8088 (0x51a0 bytes).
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
SHARED(func_005E81D0, func_00592BA8);
SHARED(func_005E8228, func_00592C00);
SHARED(func_005E82C8, func_00592D28);
SHARED(func_005E8338, func_00592D98);
SHARED(func_005E83B0, func_00592E10);
INCLUDE_ASM("build/levels/10/asm/nonmatchings/game/tiefunc", func_005E9304);
SHARED(func_005E9330, func_00593D90);
SHARED(func_005E9C28, func_00594688);
INCLUDE_ASM("build/levels/10/asm/nonmatchings/game/tiefunc", func_005EA6B8);
INCLUDE_ASM("build/levels/10/asm/nonmatchings/game/tiefunc", func_005EA6E0);
SHARED(func_005EA708, func_00595168);
INCLUDE_ASM("build/levels/10/asm/nonmatchings/game/tiefunc", func_005EB144);
INCLUDE_ASM("build/levels/10/asm/nonmatchings/game/tiefunc", func_005EB16C);
SHARED(func_005EB198, func_00595BF8);
SHARED(func_005EB458, func_00595EB8);
SHARED(func_005EBBA0, func_00596600);
SHARED(func_005EBBC8, func_00596628);
SHARED(func_005EBCE8, func_00596748);
SHARED(func_005EBD20, func_00596780);
INCLUDE_ASM("build/levels/10/asm/nonmatchings/game/tiefunc", func_005ECF90);
SHARED(func_005ECFB8, func_01_0062F6A8);
INCLUDE_ASM("build/levels/10/asm/nonmatchings/game/tiefunc", func_005ED0B0);
