// Level image 07, .text piece game/guber/Master at 0x00602db8 (0x9c0 bytes).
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
SAME_AS_BOOT(func_00602E68, func_00438C80);
SAME_AS_BOOT(CreateMaster, CreateMaster);
SAME_AS_BOOT(DeleteMaster, DeleteMaster);
SHARED(func_00603008, UpdateAll__6Master);
SAME_AS_BOOT(func_00603088, InitForCheats);
INCLUDE_ASM("build/levels/07/asm/nonmatchings/game/guber/Master", func_00603090);
INCLUDE_ASM("build/levels/07/asm/nonmatchings/game/guber/Master", func_006031A8);
INCLUDE_ASM("build/levels/07/asm/nonmatchings/game/guber/Master", func_006032C0);
INCLUDE_ASM("build/levels/07/asm/nonmatchings/game/guber/Master", func_006033D8);
INCLUDE_ASM("build/levels/07/asm/nonmatchings/game/guber/Master", func_006034F0);
INCLUDE_ASM("build/levels/07/asm/nonmatchings/game/guber/Master", func_00603608);
SAME_AS_BOOT(func_00603720, InitForCheats);
SAME_AS_BOOT(func_00603728, InitForCheats);
SAME_AS_BOOT(func_00603730, InitForCheats);
SAME_AS_BOOT(func_00603738, InitForCheats);
SAME_AS_BOOT(func_00603740, InitForCheats);
SAME_AS_BOOT(func_00603748, InitForCheats);
SAME_AS_BOOT(func_00603750, InitForCheats);
SAME_AS_BOOT(func_00603758, InitForCheats);
SHARED(func_00603760, func_005CFCE8);
