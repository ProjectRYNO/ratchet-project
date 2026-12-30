// Level image 15, .text piece game/guber/Master at 0x00635890 (0x9c0 bytes).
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
SAME_AS_BOOT(func_00635940, func_00438C80);
SAME_AS_BOOT(CreateMaster, CreateMaster);
SAME_AS_BOOT(DeleteMaster, DeleteMaster);
SHARED(func_00635AE0, UpdateAll__6Master);
SAME_AS_BOOT(func_00635B60, InitForCheats);
INCLUDE_ASM("build/levels/15/asm/nonmatchings/game/guber/Master", func_00635B68);
INCLUDE_ASM("build/levels/15/asm/nonmatchings/game/guber/Master", func_00635C80);
INCLUDE_ASM("build/levels/15/asm/nonmatchings/game/guber/Master", func_00635D98);
INCLUDE_ASM("build/levels/15/asm/nonmatchings/game/guber/Master", func_00635EB0);
INCLUDE_ASM("build/levels/15/asm/nonmatchings/game/guber/Master", func_00635FC8);
INCLUDE_ASM("build/levels/15/asm/nonmatchings/game/guber/Master", func_006360E0);
SAME_AS_BOOT(func_006361F8, InitForCheats);
SAME_AS_BOOT(func_00636200, InitForCheats);
SAME_AS_BOOT(func_00636208, InitForCheats);
SAME_AS_BOOT(func_00636210, InitForCheats);
SAME_AS_BOOT(func_00636218, InitForCheats);
SAME_AS_BOOT(func_00636220, InitForCheats);
SAME_AS_BOOT(func_00636228, InitForCheats);
SAME_AS_BOOT(func_00636230, InitForCheats);
SHARED(func_00636238, func_005CFCE8);
