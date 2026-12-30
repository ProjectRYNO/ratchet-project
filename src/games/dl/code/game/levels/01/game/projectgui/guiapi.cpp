// Level image 01, .text piece game/projectgui/guiapi at 0x005d72b8 (0x638 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. SHARED(name,
// shared_name) marks one that other level images have too: decompile it once, in
// code/game/levels/shared/. The build links the compiled function, or the split's
// assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

SAME_AS_BOOT(GUI_GetPlayerScreenMode, mode_creditsInit);
SAME_AS_BOOT(func_005D72D8, mode_creditsInit);
SAME_AS_BOOT(GUI_NoInput, GUI_NoInput);
SAME_AS_BOOT(func_005D7318, mode_creditsInit);
SAME_AS_BOOT(GUI_GetGadgetLock, mode_creditsInit);
SAME_AS_BOOT(GUI_GetState, mode_creditsInit);
SAME_AS_BOOT(func_005D7378, mode_creditsInit);
SAME_AS_BOOT(func_005D7398, func_00438C80);
SAME_AS_BOOT(func_005D73A0, mode_creditsInit);
SAME_AS_BOOT(func_005D73C0, func_00448340);
SHARED(func_005D73D0, func_01_005D73D0);
SAME_AS_BOOT(func_005D73F8, mode_creditsInit);
SAME_AS_BOOT(func_005D7418, mode_creditsInit);
SAME_AS_BOOT(func_005D7438, GUI_PrintPrompt);
SAME_AS_BOOT(func_005D7458, mode_creditsInit);
SAME_AS_BOOT(GUI_PrintPrompt, GUI_PrintPrompt);
SAME_AS_BOOT(GUI_PrintPrompt___dupe2, GUI_PrintPrompt___dupe2);
SAME_AS_BOOT(func_005D74D0, GUI_PrintTimer);
SAME_AS_BOOT(GUI_PrintTimer, GUI_PrintTimer);
SAME_AS_BOOT(func_005D7510, func_00438C80);
SHARED(GUI_PrintScoreFraction__FiPcii, GUI_PrintScoreFraction__FiPcii);
SAME_AS_BOOT(GUI_AddQuickselectGadget, mode_creditsInit);
SAME_AS_BOOT(GUI_SetMainGadget__Fii, mode_creditsInit);
SAME_AS_BOOT(GUI_SwapMainGadget__Fii, mode_creditsInit);
SAME_AS_BOOT(GUI_UnequipGadget__Fi, mode_creditsInit);
SAME_AS_BOOT(func_005D75B8, func_00438C80);
SAME_AS_BOOT(GUI_RegisterRadarBlip__FP12MobyInstanceii, mode_creditsInit);
SAME_AS_BOOT(GUI_RadarSelect, mode_creditsInit);
SAME_AS_BOOT(func_005D7600, func_00438C80);
SAME_AS_BOOT(GUI_RadarSetSelectInstructions, mode_creditsInit);
SAME_AS_BOOT(GUI_RadarSetSelectPrompt, mode_creditsInit);
SAME_AS_BOOT(GUI_CancelRadarSelect, mode_creditsInit);
SAME_AS_BOOT(GUI_IsRadarSelectActive, mode_creditsInit);
SAME_AS_BOOT(GUI_IsRadarNodeSelected, mode_creditsInit);
SAME_AS_BOOT(GUI_SetHudPanelVisibility, mode_creditsInit);
SAME_AS_BOOT(GUI_GetHudPanelVisibility__Fi, mode_creditsInit);
SAME_AS_BOOT(func_005D76E8, func_00438C80);
SAME_AS_BOOT(GUI_SetMap, mode_creditsInit);
SAME_AS_BOOT(func_005D7710, func_00448340);
SAME_AS_BOOT(func_005D7720, mode_creditsInit);
SAME_AS_BOOT(func_005D7740, mode_creditsInit);
SAME_AS_BOOT(GUI_UpdateAvailableGadgets, TransitionPost_ShuttleInterior);
SAME_AS_BOOT(GUI_SetBoltMultiplier, mode_creditsInit);
SAME_AS_BOOT(func_005D77A8, func_00438C80);
SAME_AS_BOOT(GUI_SetBossHealth__Ff, mode_creditsInit);
SAME_AS_BOOT(GUI_SetBossHealthBarImage__Fi, mode_creditsInit);
SAME_AS_BOOT(func_005D77F0, func_00438C80);
SAME_AS_BOOT(GUI_PrintMPSpecialKill, mode_creditsInit);
SAME_AS_BOOT(func_005D7818, func_00438C80);
SAME_AS_BOOT(GUI_AddMPTeam, mode_creditsInit);
SAME_AS_BOOT(func_005D7840, func_00438C80);
SAME_AS_BOOT(GUI_SetMPScoreMax, mode_creditsInit);
SAME_AS_BOOT(func_005D7868, mode_creditsInit);
SAME_AS_BOOT(func_005D7888, mode_creditsInit);
SAME_AS_BOOT(GUI_SetMPNodeCount, mode_creditsInit);
SAME_AS_BOOT(func_005D78C8, func_004576C0);
