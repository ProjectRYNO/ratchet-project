// Level image 04, .text piece game/bmain at 0x004e0e80 (0x5af0 bytes).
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
SHARED(func_004E0E88, func_004A7808);
SHARED(SetLanguage, SetLanguage);
SHARED(func_004E1060, func_004A79E0);
SHARED(startLevel, startLevel);
SHARED(func_004E2600, func_004A8F80);
SHARED(func_004E2690, func_004A9010);
SHARED(func_004E26E0, func_004A9060);
SHARED(func_004E29E0, func_004A9360);
SHARED(func_004E2CF8, func_004A9678);
SHARED(func_004E2D78, func_004A96F8);
SAME_AS_BOOT(func_004E2DE8, DisableFontColors);
SAME_AS_BOOT(func_004E2E08, EnableFontColors);
SAME_AS_BOOT(func_004E2E28, SetMediaMode);
SHARED(func_004E2E48, func_004A97C8);
SHARED(func_004E2E68, func_004A97E8);
SHARED(func_004E2F08, func_004A9888);
SHARED(func_004E3228, func_004A9BA8);
SHARED(func_004E32B8, func_004A9C38);
SHARED(func_004E37C8, func_004AA148);
SHARED(InitForCheats, InitForCheats);
SAME_AS_BOOT(Boot_ResetTimeOutCounter, InitForCheats);
SAME_AS_BOOT(mode_creditsInit, mode_creditsInit);
SAME_AS_BOOT(mode_creditsUnInit, mode_creditsInit);
SAME_AS_BOOT(func_004E39A8, mode_creditsInit);
SAME_AS_BOOT(func_004E39C8, mode_creditsInit);
SHARED(func_004E39E8, func_004AA368);
SHARED(func_004E3BF0, func_004AA570);
SHARED(func_004E42B8, func_004AAC38);
SHARED(func_004E4858, func_01_0052B4D8);
SHARED(func_004E48D8, func_004AB258);
SHARED(func_004E4918, func_004AB298);
SHARED(func_004E4D38, func_004AB6B8);
SHARED(func_004E4FB0, func_004AB930);
SHARED(UpdateSceneMonitors, UpdateSceneMonitors);
SAME_AS_BOOT(func_004E50D0, InitForCheats);
SAME_AS_BOOT(func_004E50D8, InitForCheats);
SAME_AS_BOOT(mode_lobbyUnInit, InitForCheats);
SAME_AS_BOOT(mode_lobbyInit, InitForCheats);
SAME_AS_BOOT(func_004E50F0, InitForCheats);
SAME_AS_BOOT(func_004E50F8, func_00438C80);
SHARED(Level_TransitionFX, Level_TransitionFX);
SHARED(func_004E51E8, func_004ABB68);
SHARED(LevelTScene_VoxShuttle_UpdateMonitors, LevelTScene_VoxShuttle_UpdateMonitors);
SHARED(LevelTScene_VoxShuttle_UpdateFX, LevelTScene_VoxShuttle_UpdateFX);
SHARED(func_004E66F8, func_04_004E66F8);
SAME_AS_BOOT(func_004E6960, InitForCheats);
SAME_AS_BOOT(func_004E6968, InitForCheats);
