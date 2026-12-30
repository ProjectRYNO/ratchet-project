// Level image 14, .text piece game/guber/Master at 0x00625200 (0x9c0 bytes).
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
SAME_AS_BOOT(func_006252B0, func_00438C80);
SAME_AS_BOOT(CreateMaster, CreateMaster);
SAME_AS_BOOT(DeleteMaster, DeleteMaster);
SHARED(func_00625450, UpdateAll__6Master);
SAME_AS_BOOT(func_006254D0, InitForCheats);
INCLUDE_ASM("build/levels/14/asm/nonmatchings/game/guber/Master", func_006254D8);
INCLUDE_ASM("build/levels/14/asm/nonmatchings/game/guber/Master", func_006255F0);
INCLUDE_ASM("build/levels/14/asm/nonmatchings/game/guber/Master", func_00625708);
INCLUDE_ASM("build/levels/14/asm/nonmatchings/game/guber/Master", func_00625820);
INCLUDE_ASM("build/levels/14/asm/nonmatchings/game/guber/Master", func_00625938);
INCLUDE_ASM("build/levels/14/asm/nonmatchings/game/guber/Master", func_00625A50);
SAME_AS_BOOT(func_00625B68, InitForCheats);
SAME_AS_BOOT(func_00625B70, InitForCheats);
SAME_AS_BOOT(func_00625B78, InitForCheats);
SAME_AS_BOOT(func_00625B80, InitForCheats);
SAME_AS_BOOT(func_00625B88, InitForCheats);
SAME_AS_BOOT(func_00625B90, InitForCheats);
SAME_AS_BOOT(func_00625B98, InitForCheats);
SAME_AS_BOOT(func_00625BA0, InitForCheats);
SHARED(func_00625BA8, func_005CFCE8);
