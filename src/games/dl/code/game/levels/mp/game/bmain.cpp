// Level image mp, .text piece game/bmain at 0x004a7800 (0x5a90 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. The build links
// boot's compiled function, or the split's assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

SAME_AS_BOOT(GetCurrentFrameRate, GetLastFreezeDialogType);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/bmain", func_004A7808);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/bmain", SetLanguage);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/bmain", func_004A79E0);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/bmain", startLevel);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/bmain", func_004A8F80);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/bmain", func_004A9010);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/bmain", func_004A9060);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/bmain", func_004A9360);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/bmain", func_004A9678);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/bmain", func_004A96F8);
SAME_AS_BOOT(func_004A9768, DisableFontColors);
SAME_AS_BOOT(func_004A9788, EnableFontColors);
SAME_AS_BOOT(func_004A97A8, SetMediaMode);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/bmain", func_004A97C8);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/bmain", func_004A97E8);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/bmain", func_004A9888);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/bmain", func_004A9BA8);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/bmain", func_004A9C38);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/bmain", func_004AA148);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/bmain", InitForCheats);
SAME_AS_BOOT(func_004AA2E0, InitForCheats);
SAME_AS_BOOT(mode_creditsInit, mode_creditsInit);
SAME_AS_BOOT(mode_creditsUnInit, mode_creditsInit);
SAME_AS_BOOT(func_004AA328, mode_creditsInit);
SAME_AS_BOOT(func_004AA348, mode_creditsInit);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/bmain", func_004AA368);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/bmain", func_004AA570);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/bmain", func_004AAC38);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/bmain", func_004AB1D8);
SAME_AS_BOOT(Boot_ResetTimeOutCounter, Boot_ResetTimeOutCounter);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/bmain", func_004AB258);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/bmain", func_004AB298);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/bmain", func_004AB6B8);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/bmain", func_004AB930);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/bmain", UpdateSceneMonitors);
SAME_AS_BOOT(func_004ABA50, InitForCheats);
SAME_AS_BOOT(func_004ABA58, InitForCheats);
SAME_AS_BOOT(mode_lobbyUnInit, InitForCheats);
SAME_AS_BOOT(mode_lobbyInit, InitForCheats);
SAME_AS_BOOT(func_004ABA70, InitForCheats);
SAME_AS_BOOT(func_004ABA78, func_00438C80);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/bmain", Level_TransitionFX);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/bmain", func_004ABB68);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/bmain", LevelTScene_VoxShuttle_UpdateMonitors);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/bmain", LevelTScene_VoxShuttle_UpdateFX);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/bmain", func_004AD078);
SAME_AS_BOOT(func_004AD280, InitForCheats);
SAME_AS_BOOT(func_004AD288, InitForCheats);
