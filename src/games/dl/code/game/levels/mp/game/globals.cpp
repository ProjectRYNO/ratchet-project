// Level image mp, .text piece game/globals at 0x004e2098 (0xdc0 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. The build links
// boot's compiled function, or the split's assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/globals", RebootToFrontEnd);
SAME_AS_BOOT(Construct, Construct);
SAME_AS_BOOT(DeQueueMovie, DeQueueMovie);
SAME_AS_BOOT(QueueMovie, QueueMovie);
SAME_AS_BOOT(Flush, mode_creditsInit);
SAME_AS_BOOT(TagMoviesAsPlayed, TagMoviesAsPlayed);
SAME_AS_BOOT(Abort___dupe2, Abort___dupe2);
SAME_AS_BOOT(PlayNextQueuedMovie, PlayNextQueuedMovie);
SAME_AS_BOOT(HandleSpecialSwitchLevelCases, InitForCheats);
SAME_AS_BOOT(SwitchToLevel, SwitchToLevel);
SAME_AS_BOOT(SwitchingLevels, SwitchingLevels);
SAME_AS_BOOT(func_004E24E0, func_0045CB30);
SAME_AS_BOOT(IsGameInChallengeMode, IsGameInChallengeMode);
SAME_AS_BOOT(GetGameCompleted, GetGameCompleted);
SAME_AS_BOOT(Global_ClearSaveErrorInSpaceTransition, Global_ClearSaveErrorInSpaceTransition);
SAME_AS_BOOT(func_004E2528, func_0045CB78);
SAME_AS_BOOT(InitializeLobbyControllerSettingsToDefaults, InitializeLobbyControllerSettingsToDefaults);
SAME_AS_BOOT(ControllerSettingsToLobbyStorage, ControllerSettingsToLobbyStorage);
SAME_AS_BOOT(GetCurrentThreadPriority, GetCurrentThreadPriority);
SAME_AS_BOOT(func_004E2868, func_0045CEB8);
SAME_AS_BOOT(GetMobySkinBase, GetMobySkinBase);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/globals", func_004E2938);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/globals", func_004E2B50);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/globals", func_004E2B60);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/globals", func_004E2C70);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/globals", func_004E2CA0);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/globals", func_004E2D00);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/globals", func_004E2D38);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/globals", func_004E2E18);
