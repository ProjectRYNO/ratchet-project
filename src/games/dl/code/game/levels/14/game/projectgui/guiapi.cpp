// Level image 14, .text piece game/projectgui/guiapi at 0x00595338 (0x5c0 bytes).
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
SAME_AS_BOOT(func_00595358, mode_creditsInit);
SAME_AS_BOOT(GUI_NoInput, GUI_NoInput);
SAME_AS_BOOT(func_00595398, mode_creditsInit);
SAME_AS_BOOT(GUI_GetGadgetLock, mode_creditsInit);
SAME_AS_BOOT(GUI_GetState, mode_creditsInit);
SAME_AS_BOOT(func_005953F8, mode_creditsInit);
SAME_AS_BOOT(func_00595418, func_00457680);
SHARED(func_00595438, func_01_005D73D0);
SAME_AS_BOOT(func_00595460, mode_creditsInit);
SAME_AS_BOOT(func_00595480, mode_creditsInit);
SAME_AS_BOOT(func_005954A0, GUI_PrintPrompt);
SAME_AS_BOOT(func_005954C0, mode_creditsInit);
SAME_AS_BOOT(GUI_PrintPrompt, GUI_PrintPrompt);
SAME_AS_BOOT(GUI_PrintPrompt___dupe2, GUI_PrintPrompt___dupe2);
SAME_AS_BOOT(func_00595538, GUI_PrintTimer);
SAME_AS_BOOT(GUI_PrintTimer, GUI_PrintTimer);
SAME_AS_BOOT(func_00595578, func_00438C80);
SHARED(GUI_PrintScoreFraction__FiPcii, GUI_PrintScoreFraction__FiPcii);
SAME_AS_BOOT(GUI_AddQuickselectGadget, mode_creditsInit);
SAME_AS_BOOT(func_005955C0, mode_creditsInit);
SAME_AS_BOOT(func_005955E0, mode_creditsInit);
SAME_AS_BOOT(func_00595600, mode_creditsInit);
SAME_AS_BOOT(func_00595620, func_00438C80);
SAME_AS_BOOT(func_00595628, mode_creditsInit);
SAME_AS_BOOT(GUI_RadarSelect, mode_creditsInit);
SAME_AS_BOOT(func_00595668, func_00438C80);
SAME_AS_BOOT(GUI_RadarSetSelectInstructions, mode_creditsInit);
SAME_AS_BOOT(GUI_RadarSetSelectPrompt, mode_creditsInit);
SAME_AS_BOOT(GUI_CancelRadarSelect, mode_creditsInit);
SAME_AS_BOOT(GUI_IsRadarSelectActive, mode_creditsInit);
SAME_AS_BOOT(GUI_IsRadarNodeSelected, mode_creditsInit);
SAME_AS_BOOT(GUI_SetHudPanelVisibility, mode_creditsInit);
SAME_AS_BOOT(func_00595730, mode_creditsInit);
SAME_AS_BOOT(func_00595750, func_00438C80);
SAME_AS_BOOT(GUI_SetMap, mode_creditsInit);
SAME_AS_BOOT(func_00595778, func_00457680);
SAME_AS_BOOT(GUI_UpdateAvailableGadgets, TransitionPost_ShuttleInterior);
SAME_AS_BOOT(GUI_SetBoltMultiplier, mode_creditsInit);
SAME_AS_BOOT(func_005957E0, func_00457680);
SAME_AS_BOOT(GUI_PrintMPSpecialKill, mode_creditsInit);
SAME_AS_BOOT(func_00595820, func_00438C80);
SAME_AS_BOOT(GUI_AddMPTeam, mode_creditsInit);
SAME_AS_BOOT(func_00595848, func_00438C80);
SAME_AS_BOOT(GUI_SetMPScoreMax, mode_creditsInit);
SAME_AS_BOOT(func_00595870, mode_creditsInit);
SAME_AS_BOOT(func_00595890, mode_creditsInit);
SAME_AS_BOOT(GUI_SetMPNodeCount, mode_creditsInit);
SAME_AS_BOOT(func_005958D0, func_004576C0);
