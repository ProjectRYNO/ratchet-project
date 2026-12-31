// Level image 10, .text piece game/update/moby8244 at 0x003e0730 (0x2438 bytes).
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
SHARED(func_003E07D8, func_10_003E07D8);
SHARED(func_003E0A60, func_10_003E0A60);
SHARED(func_003E0C90, func_10_003E0C90);
SHARED(func_003E0D00, func_10_003E0D00);
SHARED(func_003E0DB0, func_10_003E0DB0);
SHARED(func_003E0E88, func_10_003E0E88);
SHARED(func_003E17D0, func_10_003E17D0);
SAME_AS_BOOT(func_003E2008, InitForCheats);
INCLUDE_ASM("build/levels/10/asm/nonmatchings/game/update/moby8244", func_003E2010);
SHARED(func_003E2020, func_10_003E2020);
INCLUDE_ASM("build/levels/10/asm/nonmatchings/game/update/moby8244", func_003E2048);
SAME_AS_BOOT(func_003E2058, InitForCheats);
SHARED(func_003E2060, func_10_003E2060);
SAME_AS_BOOT(Stuck_FX, mode_creditsInit);
INCLUDE_ASM("build/levels/10/asm/nonmatchings/game/update/moby8244", func_003E20C0);
SHARED(func_003E20D0, func_10_003E20D0);
SHARED(func_003E2100, func_10_003E2100);
SHARED(func_003E2130, func_10_003E2130);
SHARED(func_003E21A0, func_10_003E21A0);
SHARED(func_003E2210, func_10_003E2210);
SHARED(func_003E2420, func_10_003E2420);
SHARED(func_003E25E0, func_10_003E25E0);
SHARED(func_003E26A8, func_10_003E26A8);
SHARED(func_003E2818, func_10_003E2818);
SHARED(func_003E2938, func_10_003E2938);
SHARED(func_003E2988, func_10_003E2988);
SHARED(func_003E29A8, func_10_003E29A8);
