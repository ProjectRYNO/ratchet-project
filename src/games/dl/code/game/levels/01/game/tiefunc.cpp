// Level image 01, .text piece game/tiefunc at 0x0062a778 (0x51a0 bytes).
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
SHARED(func_0062A8C0, func_00592BA8);
SHARED(func_0062A918, func_00592C00);
SHARED(func_0062A9B8, func_00592D28);
SHARED(func_0062AA28, func_00592D98);
SHARED(func_0062AAA0, func_00592E10);
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/tiefunc", func_0062B9F4);
SHARED(func_0062BA20, func_00593D90);
SHARED(func_0062C318, func_00594688);
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/tiefunc", func_0062CDA8);
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/tiefunc", func_0062CDD0);
SHARED(func_0062CDF8, func_00595168);
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/tiefunc", func_0062D834);
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/tiefunc", func_0062D85C);
SHARED(func_0062D888, func_00595BF8);
SHARED(func_0062DB48, func_00595EB8);
SHARED(func_0062E290, func_00596600);
SHARED(func_0062E2B8, func_00596628);
SHARED(func_0062E3D8, func_00596748);
SHARED(func_0062E410, func_00596780);
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/tiefunc", func_0062F680);
SHARED(func_0062F6A8, func_01_0062F6A8);
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/tiefunc", func_0062F7A0);
