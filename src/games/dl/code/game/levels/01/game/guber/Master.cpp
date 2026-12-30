// Level image 01, .text piece game/guber/Master at 0x006676b0 (0x9c0 bytes).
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
SAME_AS_BOOT(func_00667760, func_00438C80);
SAME_AS_BOOT(CreateMaster, CreateMaster);
SAME_AS_BOOT(DeleteMaster, DeleteMaster);
SHARED(func_00667900, UpdateAll__6Master);
SAME_AS_BOOT(func_00667980, InitForCheats);
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/guber/Master", func_00667988);
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/guber/Master", func_00667AA0);
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/guber/Master", func_00667BB8);
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/guber/Master", func_00667CD0);
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/guber/Master", func_00667DE8);
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/guber/Master", func_00667F00);
SAME_AS_BOOT(func_00668018, InitForCheats);
SAME_AS_BOOT(func_00668020, InitForCheats);
SAME_AS_BOOT(func_00668028, InitForCheats);
SAME_AS_BOOT(func_00668030, InitForCheats);
SAME_AS_BOOT(func_00668038, InitForCheats);
SAME_AS_BOOT(func_00668040, InitForCheats);
SAME_AS_BOOT(func_00668048, InitForCheats);
SAME_AS_BOOT(func_00668050, InitForCheats);
SHARED(func_00668058, func_005CFCE8);
