// Level image 14, .text piece game/bmain at 0x004eb9c0 (0x5b38 bytes).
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
SHARED(func_004EB9C8, func_004A7808);
SHARED(SetLanguage, SetLanguage);
SHARED(func_004EBBA0, func_004A79E0);
SHARED(startLevel, startLevel);
SHARED(func_004ED140, func_004A8F80);
SHARED(func_004ED1D0, func_004A9010);
SHARED(func_004ED220, func_004A9060);
SHARED(func_004ED520, func_004A9360);
SHARED(func_004ED838, func_004A9678);
SHARED(func_004ED8B8, func_004A96F8);
SAME_AS_BOOT(func_004ED928, DisableFontColors);
SAME_AS_BOOT(func_004ED948, EnableFontColors);
SAME_AS_BOOT(func_004ED968, SetMediaMode);
SHARED(func_004ED988, func_004A97C8);
SHARED(func_004ED9A8, func_004A97E8);
SHARED(func_004EDA48, func_004A9888);
SHARED(func_004EDD68, func_004A9BA8);
SHARED(func_004EDDF8, func_004A9C38);
SHARED(func_004EE308, func_004AA148);
SHARED(InitForCheats, InitForCheats);
SAME_AS_BOOT(Boot_ResetTimeOutCounter, InitForCheats);
SAME_AS_BOOT(mode_creditsInit, mode_creditsInit);
SAME_AS_BOOT(mode_creditsUnInit, mode_creditsInit);
SAME_AS_BOOT(func_004EE4E8, mode_creditsInit);
SAME_AS_BOOT(func_004EE508, mode_creditsInit);
SHARED(func_004EE528, func_004AA368);
SHARED(func_004EE730, func_004AA570);
SHARED(func_004EEDF8, func_004AAC38);
SHARED(func_004EF398, func_01_0052B4D8);
SHARED(func_004EF418, func_004AB258);
SHARED(func_004EF458, func_004AB298);
SHARED(func_004EF878, func_004AB6B8);
SHARED(func_004EFAF0, func_004AB930);
SHARED(UpdateSceneMonitors, UpdateSceneMonitors_01);
SAME_AS_BOOT(func_004EFC18, InitForCheats);
SAME_AS_BOOT(func_004EFC20, InitForCheats);
SAME_AS_BOOT(mode_lobbyUnInit, InitForCheats);
SAME_AS_BOOT(mode_lobbyInit, InitForCheats);
SAME_AS_BOOT(func_004EFC38, InitForCheats);
SAME_AS_BOOT(func_004EFC40, func_00438C80);
SAME_AS_BOOT(func_004EFC48, InitForCheats);
SHARED(func_004EFC50, func_02_004E3248);
SAME_AS_BOOT(func_004EFC78, InitForCheats);
SHARED(Level_TransitionFX, Level_TransitionFX);
SHARED(func_004EFD68, func_004ABB68);
SHARED(LevelTScene_VoxShuttle_UpdateMonitors, LevelTScene_VoxShuttle_UpdateMonitors);
SHARED(LevelTScene_VoxShuttle_UpdateFX, LevelTScene_VoxShuttle_UpdateFX);
SHARED(func_004F1278, func_02_004E6370);
SAME_AS_BOOT(func_004F14E8, InitForCheats);
SAME_AS_BOOT(func_004F14F0, InitForCheats);
