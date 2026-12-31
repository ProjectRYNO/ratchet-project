// Level image 15, .text piece game/tiefunc at 0x005f8988 (0x51a0 bytes).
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
SHARED(func_005F8AD0, func_00592BA8);
SHARED(func_005F8B28, func_00592C00);
SHARED(func_005F8BC8, func_00592D28);
SHARED(func_005F8C38, func_00592D98);
SHARED(func_005F8CB0, func_00592E10);
INCLUDE_ASM("build/levels/15/asm/nonmatchings/game/tiefunc", func_005F9C04);
SHARED(func_005F9C30, func_00593D90);
SHARED(func_005FA528, func_00594688);
INCLUDE_ASM("build/levels/15/asm/nonmatchings/game/tiefunc", func_005FAFB8);
INCLUDE_ASM("build/levels/15/asm/nonmatchings/game/tiefunc", func_005FAFE0);
SHARED(func_005FB008, func_00595168);
INCLUDE_ASM("build/levels/15/asm/nonmatchings/game/tiefunc", func_005FBA44);
INCLUDE_ASM("build/levels/15/asm/nonmatchings/game/tiefunc", func_005FBA6C);
SHARED(func_005FBA98, func_00595BF8);
SHARED(func_005FBD58, func_00595EB8);
SHARED(func_005FC4A0, func_00596600);
SHARED(func_005FC4C8, func_00596628);
SHARED(func_005FC5E8, func_00596748);
SHARED(func_005FC620, func_00596780);
INCLUDE_ASM("build/levels/15/asm/nonmatchings/game/tiefunc", func_005FD890);
SHARED(func_005FD8B8, func_01_0062F6A8);
INCLUDE_ASM("build/levels/15/asm/nonmatchings/game/tiefunc", func_005FD9B0);
