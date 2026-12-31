// Level image 02, .text piece game/tiefunc at 0x005da828 (0x51a0 bytes).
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
SHARED(func_005DA970, func_00592BA8);
SHARED(func_005DA9C8, func_00592C00);
SHARED(func_005DAA68, func_00592D28);
SHARED(func_005DAAD8, func_00592D98);
SHARED(func_005DAB50, func_00592E10);
INCLUDE_ASM("build/levels/02/asm/nonmatchings/game/tiefunc", func_005DBAA4);
SHARED(func_005DBAD0, func_00593D90);
SHARED(func_005DC3C8, func_00594688);
INCLUDE_ASM("build/levels/02/asm/nonmatchings/game/tiefunc", func_005DCE58);
INCLUDE_ASM("build/levels/02/asm/nonmatchings/game/tiefunc", func_005DCE80);
SHARED(func_005DCEA8, func_00595168);
INCLUDE_ASM("build/levels/02/asm/nonmatchings/game/tiefunc", func_005DD8E4);
INCLUDE_ASM("build/levels/02/asm/nonmatchings/game/tiefunc", func_005DD90C);
SHARED(func_005DD938, func_00595BF8);
SHARED(func_005DDBF8, func_00595EB8);
SHARED(func_005DE340, func_00596600);
SHARED(func_005DE368, func_00596628);
SHARED(func_005DE488, func_00596748);
SHARED(func_005DE4C0, func_00596780);
INCLUDE_ASM("build/levels/02/asm/nonmatchings/game/tiefunc", func_005DF730);
SHARED(func_005DF758, func_01_0062F6A8);
INCLUDE_ASM("build/levels/02/asm/nonmatchings/game/tiefunc", func_005DF850);
