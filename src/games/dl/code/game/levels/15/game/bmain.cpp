// Level image 15, .text piece game/bmain at 0x004fbec0 (0x7690 bytes).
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
SHARED(func_004FBEC8, func_004A7808);
SHARED(SetLanguage, SetLanguage);
SHARED(func_004FC0A0, func_004A79E0);
SHARED(startLevel, startLevel);
SHARED(func_004FD640, func_004A8F80);
SHARED(func_004FD6D0, func_004A9010);
SHARED(func_004FD720, func_004A9060);
SHARED(func_004FDA20, func_004A9360);
SHARED(func_004FDD38, func_004A9678);
SHARED(func_004FDDB8, func_004A96F8);
SAME_AS_BOOT(func_004FDE28, DisableFontColors);
SAME_AS_BOOT(func_004FDE48, EnableFontColors);
SAME_AS_BOOT(func_004FDE68, SetMediaMode);
SHARED(func_004FDE88, func_004A97C8);
SHARED(func_004FDEA8, func_004A97E8);
SHARED(func_004FDF48, func_004A9888);
SHARED(func_004FE268, func_004A9BA8);
SHARED(func_004FE2F8, func_004A9C38);
SHARED(func_004FE808, func_004AA148);
SHARED(InitForCheats, InitForCheats);
SAME_AS_BOOT(func_004FE9A0, InitForCheats);
SAME_AS_BOOT(mode_creditsInit, mode_creditsInit);
SAME_AS_BOOT(mode_creditsUnInit, mode_creditsInit);
SAME_AS_BOOT(func_004FE9E8, mode_creditsInit);
SAME_AS_BOOT(func_004FEA08, mode_creditsInit);
SHARED(func_004FEA28, func_004AA368);
SHARED(func_004FEC30, func_004AA570);
SHARED(func_004FF2F8, func_004AAC38);
SHARED(func_004FF898, func_004AB1D8);
SAME_AS_BOOT(Boot_ResetTimeOutCounter, Boot_ResetTimeOutCounter);
SHARED(func_004FF918, func_004AB258);
SHARED(func_004FF958, func_004AB298);
SHARED(func_004FFD78, func_004AB6B8);
SHARED(func_004FFFF0, func_004AB930);
SHARED(UpdateSceneMonitors, UpdateSceneMonitors_01);
SAME_AS_BOOT(func_00500118, InitForCheats);
SAME_AS_BOOT(func_00500120, InitForCheats);
SAME_AS_BOOT(mode_lobbyUnInit, InitForCheats);
SAME_AS_BOOT(mode_lobbyInit, InitForCheats);
SAME_AS_BOOT(func_00500138, InitForCheats);
INCLUDE_ASM("build/levels/15/asm/nonmatchings/game/bmain", func_00500140);
INCLUDE_ASM("build/levels/15/asm/nonmatchings/game/bmain", func_00500430);
INCLUDE_ASM("build/levels/15/asm/nonmatchings/game/bmain", func_00500480);
INCLUDE_ASM("build/levels/15/asm/nonmatchings/game/bmain", func_005004C8);
INCLUDE_ASM("build/levels/15/asm/nonmatchings/game/bmain", func_005004E0);
INCLUDE_ASM("build/levels/15/asm/nonmatchings/game/bmain", func_005004F8);
INCLUDE_ASM("build/levels/15/asm/nonmatchings/game/bmain", func_00500770);
INCLUDE_ASM("build/levels/15/asm/nonmatchings/game/bmain", func_00500F28);
SHARED(func_00501098, func_02_004E3940);
INCLUDE_ASM("build/levels/15/asm/nonmatchings/game/bmain", func_00501440);
INCLUDE_ASM("build/levels/15/asm/nonmatchings/game/bmain", func_00501770);
INCLUDE_ASM("build/levels/15/asm/nonmatchings/game/bmain", func_00501AF8);
SHARED(Level_TransitionFX, Level_TransitionFX);
SHARED(func_00501E20, func_004ABB68);
SHARED(LevelTScene_VoxShuttle_UpdateMonitors, LevelTScene_VoxShuttle_UpdateMonitors);
SHARED(LevelTScene_VoxShuttle_UpdateFX, LevelTScene_VoxShuttle_UpdateFX);
INCLUDE_ASM("build/levels/15/asm/nonmatchings/game/bmain", func_00503330);
SAME_AS_BOOT(func_00503540, InitForCheats);
SAME_AS_BOOT(func_00503548, InitForCheats);
