// Level image 07, .text piece game/missionload at 0x005ee730 (0x9f8 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. SHARED(name,
// shared_name) marks one that other level images have too: decompile it once, in
// code/game/levels/shared/. The build links the compiled function, or the split's
// assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

SAME_AS_BOOT(UpdateMissionLoad, UpdateMissionLoad);
SHARED(func_005EE9E8, func_005BAE38);
SHARED(func_005EEA08, func_005BAE58);
SHARED(func_005EEA60, func_005BAEB0);
SHARED(func_005EEB30, func_01_00653428);
SAME_AS_BOOT(func_005EEBA0, GuiMain_GetMPLocalTeamCount);
SAME_AS_BOOT(func_005EEBB0, GuiMain_GetMPLocalTeamCount);
SAME_AS_BOOT(IsMissionLoading, GetGameCompleted);
SHARED(SwitchMissionContext__Fb, SwitchMissionContext__Fb);
SHARED(SwitchToMission__Fi, SwitchToMission__Fi);
SHARED(LoadMissionContext__Fb, LoadMissionContext__Fb);
SHARED(BeginMissionLoad__Fib, BeginMissionLoad__Fib);
SAME_AS_BOOT(AbortMissionLoad, AbortMissionLoad);
SAME_AS_BOOT(EndLoadData_CB, EndLoadData_CB);
SAME_AS_BOOT(EndLoadSound_CB, EndLoadSound_CB);
