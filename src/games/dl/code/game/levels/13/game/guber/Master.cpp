// Level image 13, .text piece game/guber/Master at 0x0062b530 (0x9c0 bytes).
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
SAME_AS_BOOT(func_0062B5E0, func_00438C80);
SAME_AS_BOOT(CreateMaster, CreateMaster);
SAME_AS_BOOT(DeleteMaster, DeleteMaster);
SHARED(func_0062B780, UpdateAll__6Master);
SAME_AS_BOOT(func_0062B800, InitForCheats);
INCLUDE_ASM("build/levels/13/asm/nonmatchings/game/guber/Master", func_0062B808);
INCLUDE_ASM("build/levels/13/asm/nonmatchings/game/guber/Master", func_0062B920);
INCLUDE_ASM("build/levels/13/asm/nonmatchings/game/guber/Master", func_0062BA38);
INCLUDE_ASM("build/levels/13/asm/nonmatchings/game/guber/Master", func_0062BB50);
INCLUDE_ASM("build/levels/13/asm/nonmatchings/game/guber/Master", func_0062BC68);
INCLUDE_ASM("build/levels/13/asm/nonmatchings/game/guber/Master", func_0062BD80);
SAME_AS_BOOT(func_0062BE98, InitForCheats);
SAME_AS_BOOT(func_0062BEA0, InitForCheats);
SAME_AS_BOOT(func_0062BEA8, InitForCheats);
SAME_AS_BOOT(func_0062BEB0, InitForCheats);
SAME_AS_BOOT(func_0062BEB8, InitForCheats);
SAME_AS_BOOT(func_0062BEC0, InitForCheats);
SAME_AS_BOOT(func_0062BEC8, InitForCheats);
SAME_AS_BOOT(func_0062BED0, InitForCheats);
SHARED(func_0062BED8, func_005CFCE8);
