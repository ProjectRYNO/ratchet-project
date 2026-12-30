// Level image 10, .text piece game/guber/Master at 0x00624f40 (0x9c0 bytes).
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
SAME_AS_BOOT(func_00624FF0, func_00438C80);
SAME_AS_BOOT(CreateMaster, CreateMaster);
SAME_AS_BOOT(DeleteMaster, DeleteMaster);
SHARED(func_00625190, UpdateAll__6Master);
SAME_AS_BOOT(func_00625210, InitForCheats);
INCLUDE_ASM("build/levels/10/asm/nonmatchings/game/guber/Master", func_00625218);
INCLUDE_ASM("build/levels/10/asm/nonmatchings/game/guber/Master", func_00625330);
INCLUDE_ASM("build/levels/10/asm/nonmatchings/game/guber/Master", func_00625448);
INCLUDE_ASM("build/levels/10/asm/nonmatchings/game/guber/Master", func_00625560);
INCLUDE_ASM("build/levels/10/asm/nonmatchings/game/guber/Master", func_00625678);
INCLUDE_ASM("build/levels/10/asm/nonmatchings/game/guber/Master", func_00625790);
SAME_AS_BOOT(func_006258A8, InitForCheats);
SAME_AS_BOOT(func_006258B0, InitForCheats);
SAME_AS_BOOT(func_006258B8, InitForCheats);
SAME_AS_BOOT(func_006258C0, InitForCheats);
SAME_AS_BOOT(func_006258C8, InitForCheats);
SAME_AS_BOOT(func_006258D0, InitForCheats);
SAME_AS_BOOT(func_006258D8, InitForCheats);
SAME_AS_BOOT(func_006258E0, InitForCheats);
SHARED(func_006258E8, func_005CFCE8);
