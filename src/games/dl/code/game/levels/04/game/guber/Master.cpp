// Level image 04, .text piece game/guber/Master at 0x00617530 (0x9c0 bytes).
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
SAME_AS_BOOT(func_006175E0, func_00438C80);
SAME_AS_BOOT(CreateMaster, CreateMaster);
SAME_AS_BOOT(DeleteMaster, DeleteMaster);
SHARED(func_00617780, UpdateAll__6Master);
SAME_AS_BOOT(func_00617800, InitForCheats);
INCLUDE_ASM("build/levels/04/asm/nonmatchings/game/guber/Master", func_00617808);
INCLUDE_ASM("build/levels/04/asm/nonmatchings/game/guber/Master", func_00617920);
INCLUDE_ASM("build/levels/04/asm/nonmatchings/game/guber/Master", func_00617A38);
INCLUDE_ASM("build/levels/04/asm/nonmatchings/game/guber/Master", func_00617B50);
INCLUDE_ASM("build/levels/04/asm/nonmatchings/game/guber/Master", func_00617C68);
INCLUDE_ASM("build/levels/04/asm/nonmatchings/game/guber/Master", func_00617D80);
SAME_AS_BOOT(func_00617E98, InitForCheats);
SAME_AS_BOOT(func_00617EA0, InitForCheats);
SAME_AS_BOOT(func_00617EA8, InitForCheats);
SAME_AS_BOOT(func_00617EB0, InitForCheats);
SAME_AS_BOOT(func_00617EB8, InitForCheats);
SAME_AS_BOOT(func_00617EC0, InitForCheats);
SAME_AS_BOOT(func_00617EC8, InitForCheats);
SAME_AS_BOOT(func_00617ED0, InitForCheats);
SHARED(func_00617ED8, func_005CFCE8);
