// Level image 00, .text piece game/bmain at 0x00590448 (0xfe0 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. SHARED(name,
// shared_name) marks one that other level images have too: decompile it once, in
// code/game/levels/shared/. The build links the compiled function, or the split's
// assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

SAME_AS_BOOT(GetCurrentFrameRate, GetCurrentFrameRate);
INCLUDE_ASM("build/levels/00/asm/nonmatchings/game/bmain", func_00590450);
SAME_AS_BOOT(func_00590788, InitForCheats);
INCLUDE_ASM("build/levels/00/asm/nonmatchings/game/bmain", func_00590790);
INCLUDE_ASM("build/levels/00/asm/nonmatchings/game/bmain", func_005908F0);
INCLUDE_ASM("build/levels/00/asm/nonmatchings/game/bmain", func_005909B8);
INCLUDE_ASM("build/levels/00/asm/nonmatchings/game/bmain", func_00590B18);
INCLUDE_ASM("build/levels/00/asm/nonmatchings/game/bmain", func_005910B8);
INCLUDE_ASM("build/levels/00/asm/nonmatchings/game/bmain", func_00591160);
INCLUDE_ASM("build/levels/00/asm/nonmatchings/game/bmain", func_00591410);
