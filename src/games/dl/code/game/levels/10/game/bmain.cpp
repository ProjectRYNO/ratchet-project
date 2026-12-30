// Level image 10, .text piece game/bmain at 0x004eca40 (0x5af0 bytes).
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
SHARED(func_004ECA48, func_004A7808);
SHARED(SetLanguage, SetLanguage);
SHARED(func_004ECC20, func_004A79E0);
SHARED(startLevel, startLevel);
SHARED(func_004EE1C0, func_004A8F80);
SHARED(func_004EE250, func_004A9010);
SHARED(func_004EE2A0, func_004A9060);
SHARED(func_004EE5A0, func_004A9360);
SHARED(func_004EE8B8, func_004A9678);
SHARED(func_004EE938, func_004A96F8);
SAME_AS_BOOT(func_004EE9A8, DisableFontColors);
SAME_AS_BOOT(func_004EE9C8, EnableFontColors);
SAME_AS_BOOT(func_004EE9E8, SetMediaMode);
SHARED(func_004EEA08, func_004A97C8);
SHARED(func_004EEA28, func_004A97E8);
SHARED(func_004EEAC8, func_004A9888);
SHARED(func_004EEDE8, func_004A9BA8);
SHARED(func_004EEE78, func_004A9C38);
SHARED(func_004EF388, func_004AA148);
SHARED(InitForCheats, InitForCheats);
SAME_AS_BOOT(Boot_ResetTimeOutCounter, InitForCheats);
SAME_AS_BOOT(mode_creditsInit, mode_creditsInit);
SAME_AS_BOOT(mode_creditsUnInit, mode_creditsInit);
SAME_AS_BOOT(func_004EF568, mode_creditsInit);
SAME_AS_BOOT(func_004EF588, mode_creditsInit);
SHARED(func_004EF5A8, func_004AA368);
SHARED(func_004EF7B0, func_004AA570);
SHARED(func_004EFE78, func_004AAC38);
SHARED(func_004F0418, func_01_0052B4D8);
SHARED(func_004F0498, func_004AB258);
SHARED(func_004F04D8, func_004AB298);
SHARED(func_004F08F8, func_004AB6B8);
SHARED(func_004F0B70, func_004AB930);
SHARED(UpdateSceneMonitors, UpdateSceneMonitors);
SAME_AS_BOOT(func_004F0C90, InitForCheats);
SAME_AS_BOOT(func_004F0C98, InitForCheats);
SAME_AS_BOOT(mode_lobbyUnInit, InitForCheats);
SAME_AS_BOOT(mode_lobbyInit, InitForCheats);
SAME_AS_BOOT(func_004F0CB0, InitForCheats);
SAME_AS_BOOT(func_004F0CB8, func_00438C80);
SHARED(Level_TransitionFX, Level_TransitionFX);
SHARED(func_004F0DA8, func_004ABB68);
SHARED(LevelTScene_VoxShuttle_UpdateMonitors, LevelTScene_VoxShuttle_UpdateMonitors);
SHARED(LevelTScene_VoxShuttle_UpdateFX, LevelTScene_VoxShuttle_UpdateFX);
SHARED(func_004F22B8, func_04_004E66F8);
SAME_AS_BOOT(func_004F2520, InitForCheats);
SAME_AS_BOOT(func_004F2528, InitForCheats);
