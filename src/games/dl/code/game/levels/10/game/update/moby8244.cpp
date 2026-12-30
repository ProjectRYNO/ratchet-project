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

INCLUDE_ASM("build/levels/10/asm/nonmatchings/game/update/moby8244", Sticky_FX);
INCLUDE_ASM("build/levels/10/asm/nonmatchings/game/update/moby8244", func_003E07D8);
INCLUDE_ASM("build/levels/10/asm/nonmatchings/game/update/moby8244", func_003E0A60);
SHARED(func_003E0C90, func_10_003E0C90);
INCLUDE_ASM("build/levels/10/asm/nonmatchings/game/update/moby8244", func_003E0D00);
INCLUDE_ASM("build/levels/10/asm/nonmatchings/game/update/moby8244", func_003E0DB0);
INCLUDE_ASM("build/levels/10/asm/nonmatchings/game/update/moby8244", func_003E0E88);
INCLUDE_ASM("build/levels/10/asm/nonmatchings/game/update/moby8244", func_003E17D0);
SAME_AS_BOOT(func_003E2008, InitForCheats);
SAME_AS_BOOT(func_003E2010, GetEventQue);
SHARED(func_003E2020, func_10_003E2020);
INCLUDE_ASM("build/levels/10/asm/nonmatchings/game/update/moby8244", func_003E2048);
SAME_AS_BOOT(func_003E2058, InitForCheats);
SHARED(func_003E2060, func_10_003E2060);
SAME_AS_BOOT(Stuck_FX, mode_creditsInit);
INCLUDE_ASM("build/levels/10/asm/nonmatchings/game/update/moby8244", func_003E20C0);
INCLUDE_ASM("build/levels/10/asm/nonmatchings/game/update/moby8244", func_003E20D0);
INCLUDE_ASM("build/levels/10/asm/nonmatchings/game/update/moby8244", func_003E2100);
INCLUDE_ASM("build/levels/10/asm/nonmatchings/game/update/moby8244", func_003E2130);
INCLUDE_ASM("build/levels/10/asm/nonmatchings/game/update/moby8244", func_003E21A0);
INCLUDE_ASM("build/levels/10/asm/nonmatchings/game/update/moby8244", func_003E2210);
INCLUDE_ASM("build/levels/10/asm/nonmatchings/game/update/moby8244", func_003E2420);
INCLUDE_ASM("build/levels/10/asm/nonmatchings/game/update/moby8244", func_003E25E0);
INCLUDE_ASM("build/levels/10/asm/nonmatchings/game/update/moby8244", func_003E26A8);
INCLUDE_ASM("build/levels/10/asm/nonmatchings/game/update/moby8244", func_003E2818);
INCLUDE_ASM("build/levels/10/asm/nonmatchings/game/update/moby8244", func_003E2938);
INCLUDE_ASM("build/levels/10/asm/nonmatchings/game/update/moby8244", func_003E2988);
INCLUDE_ASM("build/levels/10/asm/nonmatchings/game/update/moby8244", func_003E29A8);
