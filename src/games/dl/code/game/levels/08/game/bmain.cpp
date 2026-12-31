// Level image 08, .text piece game/bmain at 0x004e1a80 (0x5af0 bytes).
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
SHARED(func_004E1A88, func_004A7808);
SHARED(SetLanguage, SetLanguage);
SHARED(func_004E1C60, func_004A79E0);
SHARED(startLevel, startLevel);
SHARED(func_004E3200, func_004A8F80);
SHARED(func_004E3290, func_004A9010);
SHARED(func_004E32E0, func_004A9060);
SHARED(func_004E35E0, func_004A9360);
SHARED(func_004E38F8, func_004A9678);
SHARED(func_004E3978, func_004A96F8);
SAME_AS_BOOT(func_004E39E8, DisableFontColors);
SAME_AS_BOOT(func_004E3A08, EnableFontColors);
SAME_AS_BOOT(func_004E3A28, SetMediaMode);
SHARED(func_004E3A48, func_004A97C8);
SHARED(func_004E3A68, func_004A97E8);
SHARED(func_004E3B08, func_004A9888);
SHARED(func_004E3E28, func_004A9BA8);
SHARED(func_004E3EB8, func_004A9C38);
SHARED(func_004E43C8, func_004AA148);
SHARED(InitForCheats, InitForCheats);
SAME_AS_BOOT(Boot_ResetTimeOutCounter, InitForCheats);
SAME_AS_BOOT(mode_creditsInit, mode_creditsInit);
SAME_AS_BOOT(mode_creditsUnInit, mode_creditsInit);
SAME_AS_BOOT(func_004E45A8, mode_creditsInit);
SAME_AS_BOOT(func_004E45C8, mode_creditsInit);
SHARED(func_004E45E8, func_004AA368);
SHARED(func_004E47F0, func_004AA570);
SHARED(func_004E4EB8, func_004AAC38);
SHARED(func_004E5458, func_01_0052B4D8);
SHARED(func_004E54D8, func_004AB258);
SHARED(func_004E5518, func_004AB298);
SHARED(func_004E5938, func_004AB6B8);
SHARED(func_004E5BB0, func_004AB930);
SHARED(UpdateSceneMonitors, UpdateSceneMonitors);
SAME_AS_BOOT(func_004E5CD0, InitForCheats);
SAME_AS_BOOT(func_004E5CD8, InitForCheats);
SAME_AS_BOOT(mode_lobbyUnInit, InitForCheats);
SAME_AS_BOOT(mode_lobbyInit, InitForCheats);
SAME_AS_BOOT(func_004E5CF0, InitForCheats);
SAME_AS_BOOT(func_004E5CF8, func_00438C80);
SHARED(Level_TransitionFX, Level_TransitionFX);
SHARED(func_004E5DE8, func_004ABB68);
SHARED(LevelTScene_VoxShuttle_UpdateMonitors, LevelTScene_VoxShuttle_UpdateMonitors);
SHARED(LevelTScene_VoxShuttle_UpdateFX, LevelTScene_VoxShuttle_UpdateFX);
SHARED(func_004E72F8, func_04_004E66F8);
SAME_AS_BOOT(func_004E7560, InitForCheats);
SAME_AS_BOOT(func_004E7568, InitForCheats);
