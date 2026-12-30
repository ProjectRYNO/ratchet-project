// Level image 15, .text piece game/update/moby8244 at 0x003db6d8 (0x2438 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. SHARED(name,
// shared_name) marks one that other level images have too: decompile it once, in
// code/game/levels/shared/. The build links the compiled function, or the split's
// assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

INCLUDE_ASM("build/levels/15/asm/nonmatchings/game/update/moby8244", Sticky_FX);
INCLUDE_ASM("build/levels/15/asm/nonmatchings/game/update/moby8244", func_003DB780);
INCLUDE_ASM("build/levels/15/asm/nonmatchings/game/update/moby8244", func_003DBA08);
SHARED(func_003DBC38, func_10_003E0C90);
INCLUDE_ASM("build/levels/15/asm/nonmatchings/game/update/moby8244", func_003DBCA8);
INCLUDE_ASM("build/levels/15/asm/nonmatchings/game/update/moby8244", func_003DBD58);
INCLUDE_ASM("build/levels/15/asm/nonmatchings/game/update/moby8244", func_003DBE30);
INCLUDE_ASM("build/levels/15/asm/nonmatchings/game/update/moby8244", func_003DC778);
SAME_AS_BOOT(func_003DCFB0, InitForCheats);
SAME_AS_BOOT(func_003DCFB8, GetEventQue);
SHARED(func_003DCFC8, func_10_003E2020);
INCLUDE_ASM("build/levels/15/asm/nonmatchings/game/update/moby8244", func_003DCFF0);
SAME_AS_BOOT(func_003DD000, InitForCheats);
SHARED(func_003DD008, func_10_003E2060);
SAME_AS_BOOT(Stuck_FX, mode_creditsInit);
INCLUDE_ASM("build/levels/15/asm/nonmatchings/game/update/moby8244", func_003DD068);
INCLUDE_ASM("build/levels/15/asm/nonmatchings/game/update/moby8244", func_003DD078);
INCLUDE_ASM("build/levels/15/asm/nonmatchings/game/update/moby8244", func_003DD0A8);
INCLUDE_ASM("build/levels/15/asm/nonmatchings/game/update/moby8244", func_003DD0D8);
INCLUDE_ASM("build/levels/15/asm/nonmatchings/game/update/moby8244", func_003DD148);
INCLUDE_ASM("build/levels/15/asm/nonmatchings/game/update/moby8244", func_003DD1B8);
INCLUDE_ASM("build/levels/15/asm/nonmatchings/game/update/moby8244", func_003DD3C8);
INCLUDE_ASM("build/levels/15/asm/nonmatchings/game/update/moby8244", func_003DD588);
INCLUDE_ASM("build/levels/15/asm/nonmatchings/game/update/moby8244", func_003DD650);
INCLUDE_ASM("build/levels/15/asm/nonmatchings/game/update/moby8244", func_003DD7C0);
INCLUDE_ASM("build/levels/15/asm/nonmatchings/game/update/moby8244", func_003DD8E0);
INCLUDE_ASM("build/levels/15/asm/nonmatchings/game/update/moby8244", func_003DD930);
INCLUDE_ASM("build/levels/15/asm/nonmatchings/game/update/moby8244", func_003DD950);
