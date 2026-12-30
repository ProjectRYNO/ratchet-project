// Level image 10, .text piece game/projectgui/guiapi at 0x00594d08 (0x5c0 bytes).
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
SAME_AS_BOOT(func_00594D28, mode_creditsInit);
SAME_AS_BOOT(GUI_NoInput, GUI_NoInput);
SAME_AS_BOOT(func_00594D68, mode_creditsInit);
SAME_AS_BOOT(GUI_GetGadgetLock, mode_creditsInit);
SAME_AS_BOOT(GUI_GetState, mode_creditsInit);
SAME_AS_BOOT(func_00594DC8, mode_creditsInit);
SAME_AS_BOOT(func_00594DE8, func_00457680);
SHARED(func_00594E08, func_01_005D73D0);
SAME_AS_BOOT(func_00594E30, mode_creditsInit);
SAME_AS_BOOT(func_00594E50, mode_creditsInit);
SAME_AS_BOOT(func_00594E70, GUI_PrintPrompt);
SAME_AS_BOOT(func_00594E90, mode_creditsInit);
SAME_AS_BOOT(GUI_PrintPrompt, GUI_PrintPrompt);
SAME_AS_BOOT(GUI_PrintPrompt___dupe2, GUI_PrintPrompt___dupe2);
SAME_AS_BOOT(func_00594F08, GUI_PrintTimer);
SAME_AS_BOOT(GUI_PrintTimer, GUI_PrintTimer);
SAME_AS_BOOT(func_00594F48, func_00438C80);
SHARED(GUI_PrintScoreFraction__FiPcii, GUI_PrintScoreFraction__FiPcii);
SAME_AS_BOOT(GUI_AddQuickselectGadget, mode_creditsInit);
SAME_AS_BOOT(func_00594F90, mode_creditsInit);
SAME_AS_BOOT(func_00594FB0, mode_creditsInit);
SAME_AS_BOOT(func_00594FD0, mode_creditsInit);
SAME_AS_BOOT(func_00594FF0, func_00438C80);
SAME_AS_BOOT(func_00594FF8, mode_creditsInit);
SAME_AS_BOOT(GUI_RadarSelect, mode_creditsInit);
SAME_AS_BOOT(func_00595038, func_00438C80);
SAME_AS_BOOT(GUI_RadarSetSelectInstructions, mode_creditsInit);
SAME_AS_BOOT(GUI_RadarSetSelectPrompt, mode_creditsInit);
SAME_AS_BOOT(GUI_CancelRadarSelect, mode_creditsInit);
SAME_AS_BOOT(GUI_IsRadarSelectActive, mode_creditsInit);
SAME_AS_BOOT(GUI_IsRadarNodeSelected, mode_creditsInit);
SAME_AS_BOOT(GUI_SetHudPanelVisibility, mode_creditsInit);
SAME_AS_BOOT(func_00595100, mode_creditsInit);
SAME_AS_BOOT(func_00595120, func_00438C80);
SAME_AS_BOOT(GUI_SetMap, mode_creditsInit);
SAME_AS_BOOT(func_00595148, func_00457680);
SAME_AS_BOOT(GUI_UpdateAvailableGadgets, TransitionPost_ShuttleInterior);
SAME_AS_BOOT(GUI_SetBoltMultiplier, mode_creditsInit);
SAME_AS_BOOT(func_005951B0, func_00457680);
SAME_AS_BOOT(GUI_PrintMPSpecialKill, mode_creditsInit);
SAME_AS_BOOT(func_005951F0, func_00438C80);
SAME_AS_BOOT(GUI_AddMPTeam, mode_creditsInit);
SAME_AS_BOOT(func_00595218, func_00438C80);
SAME_AS_BOOT(GUI_SetMPScoreMax, mode_creditsInit);
SAME_AS_BOOT(func_00595240, mode_creditsInit);
SAME_AS_BOOT(func_00595260, mode_creditsInit);
SAME_AS_BOOT(GUI_SetMPNodeCount, mode_creditsInit);
SAME_AS_BOOT(func_005952A0, func_004576C0);
