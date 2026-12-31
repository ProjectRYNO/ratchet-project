// Level image 08, .text piece game/guber/Master at 0x0061a608 (0x9c0 bytes).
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
SAME_AS_BOOT(func_0061A6B8, func_00438C80);
SAME_AS_BOOT(CreateMaster, CreateMaster);
SAME_AS_BOOT(DeleteMaster, DeleteMaster);
SHARED(func_0061A858, UpdateAll__6Master);
SAME_AS_BOOT(func_0061A8D8, InitForCheats);
INCLUDE_ASM("build/levels/08/asm/nonmatchings/game/guber/Master", func_0061A8E0);
INCLUDE_ASM("build/levels/08/asm/nonmatchings/game/guber/Master", func_0061A9F8);
INCLUDE_ASM("build/levels/08/asm/nonmatchings/game/guber/Master", func_0061AB10);
INCLUDE_ASM("build/levels/08/asm/nonmatchings/game/guber/Master", func_0061AC28);
INCLUDE_ASM("build/levels/08/asm/nonmatchings/game/guber/Master", func_0061AD40);
INCLUDE_ASM("build/levels/08/asm/nonmatchings/game/guber/Master", func_0061AE58);
SAME_AS_BOOT(func_0061AF70, InitForCheats);
SAME_AS_BOOT(func_0061AF78, InitForCheats);
SAME_AS_BOOT(func_0061AF80, InitForCheats);
SAME_AS_BOOT(func_0061AF88, InitForCheats);
SAME_AS_BOOT(func_0061AF90, InitForCheats);
SAME_AS_BOOT(func_0061AF98, InitForCheats);
SAME_AS_BOOT(func_0061AFA0, InitForCheats);
SAME_AS_BOOT(func_0061AFA8, InitForCheats);
SHARED(func_0061AFB0, func_005CFCE8);
