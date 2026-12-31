// Level image 02, .text piece game/guber/Master at 0x006176a0 (0x9c0 bytes).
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
SAME_AS_BOOT(func_00617750, func_00438C80);
SAME_AS_BOOT(CreateMaster, CreateMaster);
SAME_AS_BOOT(DeleteMaster, DeleteMaster);
SHARED(func_006178F0, UpdateAll__6Master);
SAME_AS_BOOT(func_00617970, InitForCheats);
INCLUDE_ASM("build/levels/02/asm/nonmatchings/game/guber/Master", func_00617978);
INCLUDE_ASM("build/levels/02/asm/nonmatchings/game/guber/Master", func_00617A90);
INCLUDE_ASM("build/levels/02/asm/nonmatchings/game/guber/Master", func_00617BA8);
INCLUDE_ASM("build/levels/02/asm/nonmatchings/game/guber/Master", func_00617CC0);
INCLUDE_ASM("build/levels/02/asm/nonmatchings/game/guber/Master", func_00617DD8);
INCLUDE_ASM("build/levels/02/asm/nonmatchings/game/guber/Master", func_00617EF0);
SAME_AS_BOOT(func_00618008, InitForCheats);
SAME_AS_BOOT(func_00618010, InitForCheats);
SAME_AS_BOOT(func_00618018, InitForCheats);
SAME_AS_BOOT(func_00618020, InitForCheats);
SAME_AS_BOOT(func_00618028, InitForCheats);
SAME_AS_BOOT(func_00618030, InitForCheats);
SAME_AS_BOOT(func_00618038, InitForCheats);
SAME_AS_BOOT(func_00618040, InitForCheats);
SHARED(func_00618048, func_005CFCE8);
