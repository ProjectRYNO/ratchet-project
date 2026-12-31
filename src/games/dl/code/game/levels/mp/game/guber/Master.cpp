// Level image mp, .text piece game/guber/Master at 0x005cf340 (0x9c0 bytes).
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
SAME_AS_BOOT(func_005CF3F0, func_00438C80);
SAME_AS_BOOT(CreateMaster, CreateMaster);
SAME_AS_BOOT(DeleteMaster, DeleteMaster);
SHARED(UpdateAll__6Master, UpdateAll__6Master);
SAME_AS_BOOT(SendCreateEvent__6Master, InitForCheats);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/Master", INIT_MPMASTER_MEMORY__H1Z10ShotMaster_i_v);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/Master", INIT_MPMASTER_MEMORY__H1Z13VehicleMaster_i_v);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/Master", INIT_MPMASTER_MEMORY__H1Z10BaseMaster_i_v);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/Master", INIT_MPMASTER_MEMORY__H1Z10TeamMaster_i_v);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/Master", INIT_MPMASTER_MEMORY__H1Z13PowerupMaster_i_v);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/Master", INIT_MPMASTER_MEMORY__H1Z15GuberMobyMaster_i_v);
SAME_AS_BOOT(InitInstance__13VehicleMaster, InitForCheats);
SAME_AS_BOOT(Update__13VehicleMaster, InitForCheats);
SAME_AS_BOOT(InitInstance__10ShotMaster, InitForCheats);
SAME_AS_BOOT(Update__10ShotMaster, InitForCheats);
SAME_AS_BOOT(InitInstance__10BaseMaster, InitForCheats);
SAME_AS_BOOT(Update__10BaseMaster, InitForCheats);
SAME_AS_BOOT(InitInstance__13PowerupMaster, InitForCheats);
SAME_AS_BOOT(Update__13PowerupMaster, InitForCheats);
SHARED(func_005CFCE8, func_005CFCE8);
