// Level image 11, .text piece game/guber/Master at 0x00611fe8 (0x9c0 bytes).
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
SAME_AS_BOOT(func_00612098, func_00438C80);
SAME_AS_BOOT(CreateMaster, CreateMaster);
SAME_AS_BOOT(DeleteMaster, DeleteMaster);
SHARED(func_00612238, UpdateAll__6Master);
SAME_AS_BOOT(func_006122B8, InitForCheats);
INCLUDE_ASM("build/levels/11/asm/nonmatchings/game/guber/Master", func_006122C0);
INCLUDE_ASM("build/levels/11/asm/nonmatchings/game/guber/Master", func_006123D8);
INCLUDE_ASM("build/levels/11/asm/nonmatchings/game/guber/Master", func_006124F0);
INCLUDE_ASM("build/levels/11/asm/nonmatchings/game/guber/Master", func_00612608);
INCLUDE_ASM("build/levels/11/asm/nonmatchings/game/guber/Master", func_00612720);
INCLUDE_ASM("build/levels/11/asm/nonmatchings/game/guber/Master", func_00612838);
SAME_AS_BOOT(func_00612950, InitForCheats);
SAME_AS_BOOT(func_00612958, InitForCheats);
SAME_AS_BOOT(func_00612960, InitForCheats);
SAME_AS_BOOT(func_00612968, InitForCheats);
SAME_AS_BOOT(func_00612970, InitForCheats);
SAME_AS_BOOT(func_00612978, InitForCheats);
SAME_AS_BOOT(func_00612980, InitForCheats);
SAME_AS_BOOT(func_00612988, InitForCheats);
SHARED(func_00612990, func_005CFCE8);
