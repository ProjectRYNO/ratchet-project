// Level image mp, .text piece game/bmain at 0x004a7800 (0x5a90 bytes).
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
SHARED(func_004A7808, func_004A7808);
SHARED(SetLanguage, SetLanguage);
SHARED(func_004A79E0, func_004A79E0);
SHARED(startLevel, startLevel);
SHARED(func_004A8F80, func_004A8F80);
SHARED(func_004A9010, func_004A9010);
SHARED(func_004A9060, func_004A9060);
SHARED(func_004A9360, func_004A9360);
SHARED(func_004A9678, func_004A9678);
SHARED(func_004A96F8, func_004A96F8);
SAME_AS_BOOT(func_004A9768, DisableFontColors);
SAME_AS_BOOT(func_004A9788, EnableFontColors);
SAME_AS_BOOT(func_004A97A8, SetMediaMode);
SHARED(func_004A97C8, func_004A97C8);
SHARED(func_004A97E8, func_004A97E8);
SHARED(func_004A9888, func_004A9888);
SHARED(func_004A9BA8, func_004A9BA8);
SHARED(func_004A9C38, func_004A9C38);
SHARED(func_004AA148, func_004AA148);
SHARED(InitForCheats, InitForCheats);
SAME_AS_BOOT(func_004AA2E0, InitForCheats);
SAME_AS_BOOT(mode_creditsInit, mode_creditsInit);
SAME_AS_BOOT(mode_creditsUnInit, mode_creditsInit);
SAME_AS_BOOT(func_004AA328, mode_creditsInit);
SAME_AS_BOOT(func_004AA348, mode_creditsInit);
SHARED(func_004AA368, func_004AA368);
SHARED(func_004AA570, func_004AA570);
SHARED(func_004AAC38, func_004AAC38);
SHARED(func_004AB1D8, func_004AB1D8);
SAME_AS_BOOT(Boot_ResetTimeOutCounter, Boot_ResetTimeOutCounter);
SHARED(func_004AB258, func_004AB258);
SHARED(func_004AB298, func_004AB298);
SHARED(func_004AB6B8, func_004AB6B8);
SHARED(func_004AB930, func_004AB930);
SHARED(UpdateSceneMonitors, UpdateSceneMonitors);
SAME_AS_BOOT(func_004ABA50, InitForCheats);
SAME_AS_BOOT(func_004ABA58, InitForCheats);
SAME_AS_BOOT(mode_lobbyUnInit, InitForCheats);
SAME_AS_BOOT(mode_lobbyInit, InitForCheats);
SAME_AS_BOOT(func_004ABA70, InitForCheats);
SAME_AS_BOOT(func_004ABA78, func_00438C80);
SHARED(Level_TransitionFX, Level_TransitionFX);
SHARED(func_004ABB68, func_004ABB68);
SHARED(LevelTScene_VoxShuttle_UpdateMonitors, LevelTScene_VoxShuttle_UpdateMonitors);
SHARED(LevelTScene_VoxShuttle_UpdateFX, LevelTScene_VoxShuttle_UpdateFX);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/bmain", func_004AD078);
SAME_AS_BOOT(func_004AD280, InitForCheats);
SAME_AS_BOOT(func_004AD288, InitForCheats);
