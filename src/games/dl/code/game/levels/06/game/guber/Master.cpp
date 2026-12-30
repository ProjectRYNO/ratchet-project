// Level image 06, .text piece game/guber/Master at 0x0060fd30 (0x9c0 bytes).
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
SAME_AS_BOOT(func_0060FDE0, func_00438C80);
SAME_AS_BOOT(CreateMaster, CreateMaster);
SAME_AS_BOOT(DeleteMaster, DeleteMaster);
SHARED(func_0060FF80, UpdateAll__6Master);
SAME_AS_BOOT(func_00610000, InitForCheats);
INCLUDE_ASM("build/levels/06/asm/nonmatchings/game/guber/Master", func_00610008);
INCLUDE_ASM("build/levels/06/asm/nonmatchings/game/guber/Master", func_00610120);
INCLUDE_ASM("build/levels/06/asm/nonmatchings/game/guber/Master", func_00610238);
INCLUDE_ASM("build/levels/06/asm/nonmatchings/game/guber/Master", func_00610350);
INCLUDE_ASM("build/levels/06/asm/nonmatchings/game/guber/Master", func_00610468);
INCLUDE_ASM("build/levels/06/asm/nonmatchings/game/guber/Master", func_00610580);
SAME_AS_BOOT(func_00610698, InitForCheats);
SAME_AS_BOOT(func_006106A0, InitForCheats);
SAME_AS_BOOT(func_006106A8, InitForCheats);
SAME_AS_BOOT(func_006106B0, InitForCheats);
SAME_AS_BOOT(func_006106B8, InitForCheats);
SAME_AS_BOOT(func_006106C0, InitForCheats);
SAME_AS_BOOT(func_006106C8, InitForCheats);
SAME_AS_BOOT(func_006106D0, InitForCheats);
SHARED(func_006106D8, func_005CFCE8);
