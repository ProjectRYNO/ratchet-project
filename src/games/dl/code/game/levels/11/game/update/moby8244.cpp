// Level image 11, .text piece game/update/moby8244 at 0x003dcce8 (0x2438 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. SHARED(name,
// shared_name) marks one that other level images have too: decompile it once, in
// code/game/levels/shared/. The build links the compiled function, or the split's
// assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

SHARED(Sticky_FX, Sticky_FX);
SHARED(func_003DCD90, func_10_003E07D8);
SHARED(func_003DD018, func_10_003E0A60);
INCLUDE_ASM("build/levels/11/asm/nonmatchings/game/update/moby8244", func_003DD248);
SHARED(func_003DD2B8, func_10_003E0D00);
SHARED(func_003DD368, func_10_003E0DB0);
SHARED(func_003DD440, func_10_003E0E88);
SHARED(func_003DDD88, func_10_003E17D0);
SAME_AS_BOOT(func_003DE5C0, InitForCheats);
INCLUDE_ASM("build/levels/11/asm/nonmatchings/game/update/moby8244", func_003DE5C8);
INCLUDE_ASM("build/levels/11/asm/nonmatchings/game/update/moby8244", func_003DE5D8);
INCLUDE_ASM("build/levels/11/asm/nonmatchings/game/update/moby8244", func_003DE600);
SAME_AS_BOOT(func_003DE610, InitForCheats);
INCLUDE_ASM("build/levels/11/asm/nonmatchings/game/update/moby8244", func_003DE618);
SAME_AS_BOOT(Stuck_FX, mode_creditsInit);
INCLUDE_ASM("build/levels/11/asm/nonmatchings/game/update/moby8244", func_003DE678);
SHARED(func_003DE688, func_10_003E20D0);
SHARED(func_003DE6B8, func_10_003E2100);
SHARED(func_003DE6E8, func_10_003E2130);
SHARED(func_003DE758, func_10_003E21A0);
SHARED(func_003DE7C8, func_10_003E2210);
SHARED(func_003DE9D8, func_10_003E2420);
SHARED(func_003DEB98, func_10_003E25E0);
SHARED(func_003DEC60, func_10_003E26A8);
SHARED(func_003DEDD0, func_10_003E2818);
SHARED(func_003DEEF0, func_10_003E2938);
SHARED(func_003DEF40, func_10_003E2988);
SHARED(func_003DEF60, func_10_003E29A8);
