// Level image 13, .text piece game/projectgui/guiapi at 0x0059b250 (0x5c0 bytes).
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
SAME_AS_BOOT(func_0059B270, mode_creditsInit);
SAME_AS_BOOT(GUI_NoInput, GUI_NoInput);
SAME_AS_BOOT(func_0059B2B0, mode_creditsInit);
SAME_AS_BOOT(GUI_GetGadgetLock, mode_creditsInit);
SAME_AS_BOOT(GUI_GetState, mode_creditsInit);
SAME_AS_BOOT(func_0059B310, mode_creditsInit);
SAME_AS_BOOT(func_0059B330, func_00457680);
SHARED(func_0059B350, func_01_005D73D0);
SAME_AS_BOOT(func_0059B378, mode_creditsInit);
SAME_AS_BOOT(func_0059B398, mode_creditsInit);
SAME_AS_BOOT(func_0059B3B8, GUI_PrintPrompt);
SAME_AS_BOOT(func_0059B3D8, mode_creditsInit);
SAME_AS_BOOT(GUI_PrintPrompt, GUI_PrintPrompt);
SAME_AS_BOOT(GUI_PrintPrompt___dupe2, GUI_PrintPrompt___dupe2);
SAME_AS_BOOT(func_0059B450, GUI_PrintTimer);
SAME_AS_BOOT(GUI_PrintTimer, GUI_PrintTimer);
SAME_AS_BOOT(func_0059B490, func_00438C80);
SHARED(GUI_PrintScoreFraction__FiPcii, GUI_PrintScoreFraction__FiPcii);
SAME_AS_BOOT(GUI_AddQuickselectGadget, mode_creditsInit);
SAME_AS_BOOT(func_0059B4D8, mode_creditsInit);
SAME_AS_BOOT(func_0059B4F8, mode_creditsInit);
SAME_AS_BOOT(func_0059B518, mode_creditsInit);
SAME_AS_BOOT(func_0059B538, func_00438C80);
SAME_AS_BOOT(func_0059B540, mode_creditsInit);
SAME_AS_BOOT(GUI_RadarSelect, mode_creditsInit);
SAME_AS_BOOT(func_0059B580, func_00438C80);
SAME_AS_BOOT(GUI_RadarSetSelectInstructions, mode_creditsInit);
SAME_AS_BOOT(GUI_RadarSetSelectPrompt, mode_creditsInit);
SAME_AS_BOOT(GUI_CancelRadarSelect, mode_creditsInit);
SAME_AS_BOOT(GUI_IsRadarSelectActive, mode_creditsInit);
SAME_AS_BOOT(GUI_IsRadarNodeSelected, mode_creditsInit);
SAME_AS_BOOT(GUI_SetHudPanelVisibility, mode_creditsInit);
SAME_AS_BOOT(func_0059B648, mode_creditsInit);
SAME_AS_BOOT(func_0059B668, func_00438C80);
SAME_AS_BOOT(GUI_SetMap, mode_creditsInit);
SAME_AS_BOOT(func_0059B690, func_00457680);
SAME_AS_BOOT(GUI_UpdateAvailableGadgets, TransitionPost_ShuttleInterior);
SAME_AS_BOOT(GUI_SetBoltMultiplier, mode_creditsInit);
SAME_AS_BOOT(func_0059B6F8, func_00457680);
SAME_AS_BOOT(GUI_PrintMPSpecialKill, mode_creditsInit);
SAME_AS_BOOT(func_0059B738, func_00438C80);
SAME_AS_BOOT(GUI_AddMPTeam, mode_creditsInit);
SAME_AS_BOOT(func_0059B760, func_00438C80);
SAME_AS_BOOT(GUI_SetMPScoreMax, mode_creditsInit);
SAME_AS_BOOT(func_0059B788, mode_creditsInit);
SAME_AS_BOOT(func_0059B7A8, mode_creditsInit);
SAME_AS_BOOT(GUI_SetMPNodeCount, mode_creditsInit);
SAME_AS_BOOT(func_0059B7E8, func_004576C0);
