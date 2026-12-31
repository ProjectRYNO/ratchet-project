// Level image 05, .text piece game/bmain at 0x00504d40 (0x5b38 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. SHARED(name,
// shared_name) marks one that other level images have too: decompile it once, in
// code/game/levels/shared/. The build links the compiled function, or the split's
// assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

SAME_AS_BOOT(GetCurrentFrameRate, GetLastFreezeDialogType);
SHARED(func_00504D48, func_004A7808);
SHARED(SetLanguage, SetLanguage);
SHARED(func_00504F20, func_004A79E0);
SHARED(startLevel, startLevel);
SHARED(func_005064C0, func_004A8F80);
SHARED(func_00506550, func_004A9010);
SHARED(func_005065A0, func_004A9060);
SHARED(func_005068A0, func_004A9360);
SHARED(func_00506BB8, func_004A9678);
SHARED(func_00506C38, func_004A96F8);
SAME_AS_BOOT(func_00506CA8, DisableFontColors);
SAME_AS_BOOT(func_00506CC8, EnableFontColors);
SAME_AS_BOOT(func_00506CE8, SetMediaMode);
SHARED(func_00506D08, func_004A97C8);
SHARED(func_00506D28, func_004A97E8);
SHARED(func_00506DC8, func_004A9888);
SHARED(func_005070E8, func_004A9BA8);
SHARED(func_00507178, func_004A9C38);
SHARED(func_00507688, func_004AA148);
SHARED(InitForCheats, InitForCheats);
SAME_AS_BOOT(Boot_ResetTimeOutCounter, InitForCheats);
SAME_AS_BOOT(mode_creditsInit, mode_creditsInit);
SAME_AS_BOOT(mode_creditsUnInit, mode_creditsInit);
SAME_AS_BOOT(func_00507868, mode_creditsInit);
SAME_AS_BOOT(func_00507888, mode_creditsInit);
SHARED(func_005078A8, func_004AA368);
SHARED(func_00507AB0, func_004AA570);
SHARED(func_00508178, func_004AAC38);
SHARED(func_00508718, func_01_0052B4D8);
SHARED(func_00508798, func_004AB258);
SHARED(func_005087D8, func_004AB298);
SHARED(func_00508BF8, func_004AB6B8);
SHARED(func_00508E70, func_004AB930);
SHARED(UpdateSceneMonitors, UpdateSceneMonitors_01);
SAME_AS_BOOT(func_00508F98, InitForCheats);
SAME_AS_BOOT(func_00508FA0, InitForCheats);
SAME_AS_BOOT(mode_lobbyUnInit, InitForCheats);
SAME_AS_BOOT(mode_lobbyInit, InitForCheats);
SAME_AS_BOOT(func_00508FB8, InitForCheats);
SAME_AS_BOOT(func_00508FC0, func_00438C80);
SAME_AS_BOOT(func_00508FC8, InitForCheats);
SHARED(func_00508FD0, func_02_004E3248);
SAME_AS_BOOT(func_00508FF8, InitForCheats);
SHARED(Level_TransitionFX, Level_TransitionFX);
SHARED(func_005090E8, func_004ABB68);
SHARED(LevelTScene_VoxShuttle_UpdateMonitors, LevelTScene_VoxShuttle_UpdateMonitors);
SHARED(LevelTScene_VoxShuttle_UpdateFX, LevelTScene_VoxShuttle_UpdateFX);
INCLUDE_ASM("build/levels/05/asm/nonmatchings/game/bmain", func_0050A5F8);
SAME_AS_BOOT(func_0050A868, InitForCheats);
SAME_AS_BOOT(func_0050A870, InitForCheats);
