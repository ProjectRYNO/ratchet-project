// Level image 07, .text piece game/bmain at 0x004ca000 (0x5af0 bytes).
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
SHARED(func_004CA008, func_004A7808);
SHARED(SetLanguage, SetLanguage);
SHARED(func_004CA1E0, func_004A79E0);
SHARED(startLevel, startLevel);
SHARED(func_004CB780, func_004A8F80);
SHARED(func_004CB810, func_004A9010);
SHARED(func_004CB860, func_004A9060);
SHARED(func_004CBB60, func_004A9360);
SHARED(func_004CBE78, func_004A9678);
SHARED(func_004CBEF8, func_004A96F8);
SAME_AS_BOOT(func_004CBF68, DisableFontColors);
SAME_AS_BOOT(func_004CBF88, EnableFontColors);
SAME_AS_BOOT(func_004CBFA8, SetMediaMode);
SHARED(func_004CBFC8, func_004A97C8);
SHARED(func_004CBFE8, func_004A97E8);
SHARED(func_004CC088, func_004A9888);
SHARED(func_004CC3A8, func_004A9BA8);
SHARED(func_004CC438, func_004A9C38);
SHARED(func_004CC948, func_004AA148);
SHARED(InitForCheats, InitForCheats);
SAME_AS_BOOT(Boot_ResetTimeOutCounter, InitForCheats);
SAME_AS_BOOT(mode_creditsInit, mode_creditsInit);
SAME_AS_BOOT(mode_creditsUnInit, mode_creditsInit);
SAME_AS_BOOT(func_004CCB28, mode_creditsInit);
SAME_AS_BOOT(func_004CCB48, mode_creditsInit);
SHARED(func_004CCB68, func_004AA368);
SHARED(func_004CCD70, func_004AA570);
SHARED(func_004CD438, func_004AAC38);
SHARED(func_004CD9D8, func_01_0052B4D8);
SHARED(func_004CDA58, func_004AB258);
SHARED(func_004CDA98, func_004AB298);
SHARED(func_004CDEB8, func_004AB6B8);
SHARED(func_004CE130, func_004AB930);
SHARED(UpdateSceneMonitors, UpdateSceneMonitors);
SAME_AS_BOOT(func_004CE250, InitForCheats);
SAME_AS_BOOT(func_004CE258, InitForCheats);
SAME_AS_BOOT(mode_lobbyUnInit, InitForCheats);
SAME_AS_BOOT(mode_lobbyInit, InitForCheats);
SAME_AS_BOOT(func_004CE270, InitForCheats);
SAME_AS_BOOT(func_004CE278, func_00438C80);
SHARED(Level_TransitionFX, Level_TransitionFX);
SHARED(func_004CE368, func_004ABB68);
SHARED(LevelTScene_VoxShuttle_UpdateMonitors, LevelTScene_VoxShuttle_UpdateMonitors);
SHARED(LevelTScene_VoxShuttle_UpdateFX, LevelTScene_VoxShuttle_UpdateFX);
SHARED(func_004CF878, func_04_004E66F8);
SAME_AS_BOOT(func_004CFAE0, InitForCheats);
SAME_AS_BOOT(func_004CFAE8, InitForCheats);
