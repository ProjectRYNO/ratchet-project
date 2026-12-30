// Level image 02, .text piece game/bmain at 0x004defc0 (0x7630 bytes).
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
SHARED(func_004DEFC8, func_004A7808);
SHARED(SetLanguage, SetLanguage);
SHARED(func_004DF1A0, func_004A79E0);
SHARED(startLevel, startLevel);
SHARED(func_004E0740, func_004A8F80);
SHARED(func_004E07D0, func_004A9010);
SHARED(func_004E0820, func_004A9060);
SHARED(func_004E0B20, func_004A9360);
SHARED(func_004E0E38, func_004A9678);
SHARED(func_004E0EB8, func_004A96F8);
SAME_AS_BOOT(func_004E0F28, DisableFontColors);
SAME_AS_BOOT(func_004E0F48, EnableFontColors);
SAME_AS_BOOT(func_004E0F68, SetMediaMode);
SHARED(func_004E0F88, func_004A97C8);
SHARED(func_004E0FA8, func_004A97E8);
SHARED(func_004E1048, func_004A9888);
SHARED(func_004E1368, func_004A9BA8);
SHARED(func_004E13F8, func_004A9C38);
SHARED(func_004E1908, func_004AA148);
SHARED(InitForCheats, InitForCheats);
SAME_AS_BOOT(Boot_ResetTimeOutCounter, InitForCheats);
SAME_AS_BOOT(mode_creditsInit, mode_creditsInit);
SAME_AS_BOOT(mode_creditsUnInit, mode_creditsInit);
SAME_AS_BOOT(func_004E1AE8, mode_creditsInit);
SAME_AS_BOOT(func_004E1B08, mode_creditsInit);
SHARED(func_004E1B28, func_004AA368);
SHARED(func_004E1D30, func_004AA570);
SHARED(func_004E23F8, func_004AAC38);
SHARED(func_004E2998, func_01_0052B4D8);
SHARED(func_004E2A18, func_004AB258);
SHARED(func_004E2A58, func_004AB298);
SHARED(func_004E2E78, func_004AB6B8);
SHARED(func_004E30F0, func_004AB930);
SHARED(UpdateSceneMonitors, UpdateSceneMonitors_01);
SAME_AS_BOOT(func_004E3218, InitForCheats);
SAME_AS_BOOT(func_004E3220, InitForCheats);
SAME_AS_BOOT(mode_lobbyUnInit, InitForCheats);
SAME_AS_BOOT(mode_lobbyInit, InitForCheats);
SAME_AS_BOOT(func_004E3238, InitForCheats);
SAME_AS_BOOT(func_004E3240, func_00438C80);
SHARED(func_004E3248, func_02_004E3248);
INCLUDE_ASM("build/levels/02/asm/nonmatchings/game/bmain", func_004E3270);
INCLUDE_ASM("build/levels/02/asm/nonmatchings/game/bmain", func_004E32B8);
INCLUDE_ASM("build/levels/02/asm/nonmatchings/game/bmain", func_004E3470);
INCLUDE_ASM("build/levels/02/asm/nonmatchings/game/bmain", func_004E37D0);
SHARED(func_004E3940, func_02_004E3940);
INCLUDE_ASM("build/levels/02/asm/nonmatchings/game/bmain", func_004E3CE8);
INCLUDE_ASM("build/levels/02/asm/nonmatchings/game/bmain", func_004E3D10);
INCLUDE_ASM("build/levels/02/asm/nonmatchings/game/bmain", func_004E3FB0);
SHARED(Level_TransitionFX, Level_TransitionFX);
SHARED(func_004E4E60, func_004ABB68);
SHARED(LevelTScene_VoxShuttle_UpdateMonitors, LevelTScene_VoxShuttle_UpdateMonitors);
SHARED(LevelTScene_VoxShuttle_UpdateFX, LevelTScene_VoxShuttle_UpdateFX);
SHARED(func_004E6370, func_02_004E6370);
SAME_AS_BOOT(func_004E65E0, InitForCheats);
SAME_AS_BOOT(func_004E65E8, InitForCheats);
