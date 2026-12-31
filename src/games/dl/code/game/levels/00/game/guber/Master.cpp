// Level image 00, .text piece game/guber/Master at 0x006aabf0 (0x9c0 bytes).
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
SAME_AS_BOOT(func_006AACA0, func_00438C80);
SAME_AS_BOOT(CreateMaster, CreateMaster);
SAME_AS_BOOT(DeleteMaster, DeleteMaster);
SHARED(func_006AAE40, UpdateAll__6Master);
SAME_AS_BOOT(func_006AAEC0, InitForCheats);
INCLUDE_ASM("build/levels/00/asm/nonmatchings/game/guber/Master", func_006AAEC8);
INCLUDE_ASM("build/levels/00/asm/nonmatchings/game/guber/Master", func_006AAFE0);
INCLUDE_ASM("build/levels/00/asm/nonmatchings/game/guber/Master", func_006AB0F8);
INCLUDE_ASM("build/levels/00/asm/nonmatchings/game/guber/Master", func_006AB210);
INCLUDE_ASM("build/levels/00/asm/nonmatchings/game/guber/Master", func_006AB328);
INCLUDE_ASM("build/levels/00/asm/nonmatchings/game/guber/Master", func_006AB440);
SAME_AS_BOOT(func_006AB558, InitForCheats);
SAME_AS_BOOT(func_006AB560, InitForCheats);
SAME_AS_BOOT(func_006AB568, InitForCheats);
SAME_AS_BOOT(func_006AB570, InitForCheats);
SAME_AS_BOOT(func_006AB578, InitForCheats);
SAME_AS_BOOT(func_006AB580, InitForCheats);
SAME_AS_BOOT(func_006AB588, InitForCheats);
SAME_AS_BOOT(func_006AB590, InitForCheats);
SHARED(func_006AB598, func_005CFCE8);
