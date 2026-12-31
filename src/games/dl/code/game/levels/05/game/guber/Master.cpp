// Level image 05, .text piece game/guber/Master at 0x0063dd00 (0x9c0 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. SHARED(name,
// shared_name) marks one that other level images have too: decompile it once, in
// code/game/levels/shared/. The build links the compiled function, or the split's
// assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

SAME_AS_BOOT(GetMaster, GetMaster);
SAME_AS_BOOT(func_0063DDB0, func_00438C80);
SAME_AS_BOOT(CreateMaster, CreateMaster);
SAME_AS_BOOT(DeleteMaster, DeleteMaster);
SHARED(func_0063DF50, UpdateAll__6Master);
SAME_AS_BOOT(func_0063DFD0, InitForCheats);
INCLUDE_ASM("build/levels/05/asm/nonmatchings/game/guber/Master", func_0063DFD8);
INCLUDE_ASM("build/levels/05/asm/nonmatchings/game/guber/Master", func_0063E0F0);
INCLUDE_ASM("build/levels/05/asm/nonmatchings/game/guber/Master", func_0063E208);
INCLUDE_ASM("build/levels/05/asm/nonmatchings/game/guber/Master", func_0063E320);
INCLUDE_ASM("build/levels/05/asm/nonmatchings/game/guber/Master", func_0063E438);
INCLUDE_ASM("build/levels/05/asm/nonmatchings/game/guber/Master", func_0063E550);
SAME_AS_BOOT(func_0063E668, InitForCheats);
SAME_AS_BOOT(func_0063E670, InitForCheats);
SAME_AS_BOOT(func_0063E678, InitForCheats);
SAME_AS_BOOT(func_0063E680, InitForCheats);
SAME_AS_BOOT(func_0063E688, InitForCheats);
SAME_AS_BOOT(func_0063E690, InitForCheats);
SAME_AS_BOOT(func_0063E698, InitForCheats);
SAME_AS_BOOT(func_0063E6A0, InitForCheats);
SHARED(func_0063E6A8, func_005CFCE8);
