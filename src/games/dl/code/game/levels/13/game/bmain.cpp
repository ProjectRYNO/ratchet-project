// Level image 13, .text piece game/bmain at 0x004f3180 (0x5af0 bytes).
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
SHARED(func_004F3188, func_004A7808);
SHARED(SetLanguage, SetLanguage);
SHARED(func_004F3360, func_004A79E0);
SHARED(startLevel, startLevel);
SHARED(func_004F4900, func_004A8F80);
SHARED(func_004F4990, func_004A9010);
SHARED(func_004F49E0, func_004A9060);
SHARED(func_004F4CE0, func_004A9360);
SHARED(func_004F4FF8, func_004A9678);
SHARED(func_004F5078, func_004A96F8);
SAME_AS_BOOT(func_004F50E8, DisableFontColors);
SAME_AS_BOOT(func_004F5108, EnableFontColors);
SAME_AS_BOOT(func_004F5128, SetMediaMode);
SHARED(func_004F5148, func_004A97C8);
SHARED(func_004F5168, func_004A97E8);
SHARED(func_004F5208, func_004A9888);
SHARED(func_004F5528, func_004A9BA8);
SHARED(func_004F55B8, func_004A9C38);
SHARED(func_004F5AC8, func_004AA148);
SHARED(InitForCheats, InitForCheats);
SAME_AS_BOOT(Boot_ResetTimeOutCounter, InitForCheats);
SAME_AS_BOOT(mode_creditsInit, mode_creditsInit);
SAME_AS_BOOT(mode_creditsUnInit, mode_creditsInit);
SAME_AS_BOOT(func_004F5CA8, mode_creditsInit);
SAME_AS_BOOT(func_004F5CC8, mode_creditsInit);
SHARED(func_004F5CE8, func_004AA368);
SHARED(func_004F5EF0, func_004AA570);
SHARED(func_004F65B8, func_004AAC38);
SHARED(func_004F6B58, func_01_0052B4D8);
SHARED(func_004F6BD8, func_004AB258);
SHARED(func_004F6C18, func_004AB298);
SHARED(func_004F7038, func_004AB6B8);
SHARED(func_004F72B0, func_004AB930);
SHARED(UpdateSceneMonitors, UpdateSceneMonitors);
SAME_AS_BOOT(func_004F73D0, InitForCheats);
SAME_AS_BOOT(func_004F73D8, InitForCheats);
SAME_AS_BOOT(mode_lobbyUnInit, InitForCheats);
SAME_AS_BOOT(mode_lobbyInit, InitForCheats);
SAME_AS_BOOT(func_004F73F0, InitForCheats);
SAME_AS_BOOT(func_004F73F8, func_00438C80);
SHARED(Level_TransitionFX, Level_TransitionFX);
SHARED(func_004F74E8, func_004ABB68);
SHARED(LevelTScene_VoxShuttle_UpdateMonitors, LevelTScene_VoxShuttle_UpdateMonitors);
SHARED(LevelTScene_VoxShuttle_UpdateFX, LevelTScene_VoxShuttle_UpdateFX);
SHARED(func_004F89F8, func_04_004E66F8);
SAME_AS_BOOT(func_004F8C60, InitForCheats);
SAME_AS_BOOT(func_004F8C68, InitForCheats);
