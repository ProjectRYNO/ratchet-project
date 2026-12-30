// Level image 00, .text piece game/tiefunc at 0x006704c8 (0x50a8 bytes).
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
SHARED(func_00670610, func_00592BA8);
SHARED(func_00670668, func_00592C00);
SHARED(func_00670708, func_00592D28);
SHARED(func_00670778, func_00592D98);
SHARED(func_006707F0, func_00592E10);
INCLUDE_ASM("build/levels/00/asm/nonmatchings/game/tiefunc", func_00671744);
SHARED(func_00671770, func_00593D90);
SHARED(func_00672068, func_00594688);
INCLUDE_ASM("build/levels/00/asm/nonmatchings/game/tiefunc", func_00672AF8);
INCLUDE_ASM("build/levels/00/asm/nonmatchings/game/tiefunc", func_00672B20);
SHARED(func_00672B48, func_00595168);
INCLUDE_ASM("build/levels/00/asm/nonmatchings/game/tiefunc", func_00673584);
INCLUDE_ASM("build/levels/00/asm/nonmatchings/game/tiefunc", func_006735AC);
SHARED(func_006735D8, func_00595BF8);
SHARED(func_00673898, func_00595EB8);
SHARED(func_00673FE0, func_00596600);
SHARED(func_00674008, func_00596628);
SHARED(func_00674128, func_00596748);
SHARED(func_00674160, func_00596780);
INCLUDE_ASM("build/levels/00/asm/nonmatchings/game/tiefunc", func_006753D0);
INCLUDE_ASM("build/levels/00/asm/nonmatchings/game/tiefunc", func_006753F8);
