// Level image 04, .text piece game/projectgui/guiapi at 0x00587910 (0x5c0 bytes).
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
SAME_AS_BOOT(func_00587930, mode_creditsInit);
SAME_AS_BOOT(GUI_NoInput, GUI_NoInput);
SAME_AS_BOOT(func_00587970, mode_creditsInit);
SAME_AS_BOOT(GUI_GetGadgetLock, mode_creditsInit);
SAME_AS_BOOT(GUI_GetState, mode_creditsInit);
SAME_AS_BOOT(func_005879D0, mode_creditsInit);
SAME_AS_BOOT(func_005879F0, func_00457680);
SHARED(func_00587A10, func_01_005D73D0);
SAME_AS_BOOT(func_00587A38, mode_creditsInit);
SAME_AS_BOOT(func_00587A58, mode_creditsInit);
SAME_AS_BOOT(func_00587A78, GUI_PrintPrompt);
SAME_AS_BOOT(func_00587A98, mode_creditsInit);
SAME_AS_BOOT(GUI_PrintPrompt, GUI_PrintPrompt);
SAME_AS_BOOT(GUI_PrintPrompt___dupe2, GUI_PrintPrompt___dupe2);
SAME_AS_BOOT(func_00587B10, GUI_PrintTimer);
SAME_AS_BOOT(GUI_PrintTimer, GUI_PrintTimer);
SAME_AS_BOOT(func_00587B50, func_00438C80);
SHARED(GUI_PrintScoreFraction__FiPcii, GUI_PrintScoreFraction__FiPcii);
SAME_AS_BOOT(GUI_AddQuickselectGadget, mode_creditsInit);
SAME_AS_BOOT(func_00587B98, mode_creditsInit);
SAME_AS_BOOT(func_00587BB8, mode_creditsInit);
SAME_AS_BOOT(func_00587BD8, mode_creditsInit);
SAME_AS_BOOT(func_00587BF8, func_00438C80);
SAME_AS_BOOT(func_00587C00, mode_creditsInit);
SAME_AS_BOOT(GUI_RadarSelect, mode_creditsInit);
SAME_AS_BOOT(func_00587C40, func_00438C80);
SAME_AS_BOOT(GUI_RadarSetSelectInstructions, mode_creditsInit);
SAME_AS_BOOT(GUI_RadarSetSelectPrompt, mode_creditsInit);
SAME_AS_BOOT(GUI_CancelRadarSelect, mode_creditsInit);
SAME_AS_BOOT(GUI_IsRadarSelectActive, mode_creditsInit);
SAME_AS_BOOT(GUI_IsRadarNodeSelected, mode_creditsInit);
SAME_AS_BOOT(GUI_SetHudPanelVisibility, mode_creditsInit);
SAME_AS_BOOT(func_00587D08, mode_creditsInit);
SAME_AS_BOOT(func_00587D28, func_00438C80);
SAME_AS_BOOT(GUI_SetMap, mode_creditsInit);
SAME_AS_BOOT(func_00587D50, func_00457680);
SAME_AS_BOOT(GUI_UpdateAvailableGadgets, TransitionPost_ShuttleInterior);
SAME_AS_BOOT(GUI_SetBoltMultiplier, mode_creditsInit);
SAME_AS_BOOT(func_00587DB8, func_00457680);
SAME_AS_BOOT(GUI_PrintMPSpecialKill, mode_creditsInit);
SAME_AS_BOOT(func_00587DF8, func_00438C80);
SAME_AS_BOOT(GUI_AddMPTeam, mode_creditsInit);
SAME_AS_BOOT(func_00587E20, func_00438C80);
SAME_AS_BOOT(GUI_SetMPScoreMax, mode_creditsInit);
SAME_AS_BOOT(func_00587E48, mode_creditsInit);
SAME_AS_BOOT(func_00587E68, mode_creditsInit);
SAME_AS_BOOT(GUI_SetMPNodeCount, mode_creditsInit);
SAME_AS_BOOT(func_00587EA8, func_004576C0);
