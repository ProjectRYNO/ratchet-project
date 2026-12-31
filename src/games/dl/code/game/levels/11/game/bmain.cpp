// Level image 11, .text piece game/bmain at 0x004d9640 (0x5af0 bytes).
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
SHARED(func_004D9648, func_004A7808);
SHARED(SetLanguage, SetLanguage);
SHARED(func_004D9820, func_004A79E0);
SHARED(startLevel, startLevel);
SHARED(func_004DADC0, func_004A8F80);
SHARED(func_004DAE50, func_004A9010);
SHARED(func_004DAEA0, func_004A9060);
SHARED(func_004DB1A0, func_004A9360);
SHARED(func_004DB4B8, func_004A9678);
SHARED(func_004DB538, func_004A96F8);
SAME_AS_BOOT(func_004DB5A8, DisableFontColors);
SAME_AS_BOOT(func_004DB5C8, EnableFontColors);
SAME_AS_BOOT(func_004DB5E8, SetMediaMode);
SHARED(func_004DB608, func_004A97C8);
SHARED(func_004DB628, func_004A97E8);
SHARED(func_004DB6C8, func_004A9888);
SHARED(func_004DB9E8, func_004A9BA8);
SHARED(func_004DBA78, func_004A9C38);
SHARED(func_004DBF88, func_004AA148);
SHARED(InitForCheats, InitForCheats);
SAME_AS_BOOT(Boot_ResetTimeOutCounter, InitForCheats);
SAME_AS_BOOT(mode_creditsInit, mode_creditsInit);
SAME_AS_BOOT(mode_creditsUnInit, mode_creditsInit);
SAME_AS_BOOT(func_004DC168, mode_creditsInit);
SAME_AS_BOOT(func_004DC188, mode_creditsInit);
SHARED(func_004DC1A8, func_004AA368);
SHARED(func_004DC3B0, func_004AA570);
SHARED(func_004DCA78, func_004AAC38);
SHARED(func_004DD018, func_01_0052B4D8);
SHARED(func_004DD098, func_004AB258);
SHARED(func_004DD0D8, func_004AB298);
SHARED(func_004DD4F8, func_004AB6B8);
SHARED(func_004DD770, func_004AB930);
SHARED(UpdateSceneMonitors, UpdateSceneMonitors);
SAME_AS_BOOT(func_004DD890, InitForCheats);
SAME_AS_BOOT(func_004DD898, InitForCheats);
SAME_AS_BOOT(mode_lobbyUnInit, InitForCheats);
SAME_AS_BOOT(mode_lobbyInit, InitForCheats);
SAME_AS_BOOT(func_004DD8B0, InitForCheats);
SAME_AS_BOOT(func_004DD8B8, func_00438C80);
SHARED(Level_TransitionFX, Level_TransitionFX);
SHARED(func_004DD9A8, func_004ABB68);
SHARED(LevelTScene_VoxShuttle_UpdateMonitors, LevelTScene_VoxShuttle_UpdateMonitors);
SHARED(LevelTScene_VoxShuttle_UpdateFX, LevelTScene_VoxShuttle_UpdateFX);
SHARED(func_004DEEB8, func_04_004E66F8);
SAME_AS_BOOT(func_004DF120, InitForCheats);
SAME_AS_BOOT(func_004DF128, InitForCheats);
