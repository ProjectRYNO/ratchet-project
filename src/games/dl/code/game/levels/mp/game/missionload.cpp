// Level image mp, .text piece game/missionload at 0x005bab80 (0x8f0 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. The build links
// boot's compiled function, or the split's assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

SAME_AS_BOOT(UpdateMissionLoad, UpdateMissionLoad);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/missionload", func_005BAE38);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/missionload", func_005BAE58);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/missionload", func_005BAEB0);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/missionload", func_005BAF80);
SAME_AS_BOOT(IsMissionLoading, GetGameCompleted);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/missionload", SwitchMissionContext__Fb);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/missionload", LoadMissionContext__Fb);
SAME_AS_BOOT(AbortMissionLoad, AbortMissionLoad);
SAME_AS_BOOT(EndLoadData_CB, EndLoadData_CB);
SAME_AS_BOOT(EndLoadSound_CB, EndLoadSound_CB);
