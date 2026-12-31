// Level image 15, .text piece game/projectgui/guiapi at 0x005a5a68 (0x598 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. SHARED(name,
// shared_name) marks one that other level images have too: decompile it once, in
// code/game/levels/shared/. The build links the compiled function, or the split's
// assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

SAME_AS_BOOT(GUI_NoInput, GUI_NoInput);
SAME_AS_BOOT(func_005A5A88, mode_creditsInit);
SAME_AS_BOOT(GUI_GetGadgetLock, mode_creditsInit);
SAME_AS_BOOT(GUI_GetState, mode_creditsInit);
SAME_AS_BOOT(GUI_GetPlayerScreenMode, mode_creditsInit);
SAME_AS_BOOT(func_005A5B08, func_00457680);
SHARED(func_005A5B28, func_01_005D73D0);
SAME_AS_BOOT(func_005A5B50, mode_creditsInit);
SAME_AS_BOOT(func_005A5B70, mode_creditsInit);
SAME_AS_BOOT(func_005A5B90, GUI_PrintPrompt);
SAME_AS_BOOT(func_005A5BB0, mode_creditsInit);
SAME_AS_BOOT(GUI_PrintPrompt, GUI_PrintPrompt);
SAME_AS_BOOT(GUI_PrintPrompt___dupe2, GUI_PrintPrompt___dupe2);
SAME_AS_BOOT(func_005A5C28, GUI_PrintTimer);
SAME_AS_BOOT(GUI_PrintTimer, GUI_PrintTimer);
SAME_AS_BOOT(func_005A5C68, func_00448340);
SAME_AS_BOOT(GUI_AddQuickselectGadget, mode_creditsInit);
SAME_AS_BOOT(func_005A5C98, mode_creditsInit);
SAME_AS_BOOT(func_005A5CB8, mode_creditsInit);
SAME_AS_BOOT(func_005A5CD8, mode_creditsInit);
SAME_AS_BOOT(func_005A5CF8, func_00438C80);
SAME_AS_BOOT(func_005A5D00, mode_creditsInit);
SAME_AS_BOOT(GUI_RadarSelect, mode_creditsInit);
SAME_AS_BOOT(func_005A5D40, func_00438C80);
SAME_AS_BOOT(GUI_RadarSetSelectInstructions, mode_creditsInit);
SAME_AS_BOOT(GUI_RadarSetSelectPrompt, mode_creditsInit);
SAME_AS_BOOT(GUI_CancelRadarSelect, mode_creditsInit);
SAME_AS_BOOT(GUI_IsRadarSelectActive, mode_creditsInit);
SAME_AS_BOOT(GUI_IsRadarNodeSelected, mode_creditsInit);
SAME_AS_BOOT(GUI_SetHudPanelVisibility, mode_creditsInit);
SAME_AS_BOOT(func_005A5E08, mode_creditsInit);
SAME_AS_BOOT(func_005A5E28, func_00438C80);
SAME_AS_BOOT(GUI_UnequipGadget, mode_creditsInit);
SAME_AS_BOOT(func_005A5E50, func_00457680);
SAME_AS_BOOT(GUI_UpdateAvailableGadgets, TransitionPost_ShuttleInterior);
SAME_AS_BOOT(GUI_SetBoltMultiplier, mode_creditsInit);
SAME_AS_BOOT(func_005A5EB8, func_00438C80);
SAME_AS_BOOT(func_005A5EC0, mode_creditsInit);
SAME_AS_BOOT(func_005A5EE0, mode_creditsInit);
SAME_AS_BOOT(func_005A5F00, func_00438C80);
SAME_AS_BOOT(GUI_PrintMPSpecialKill, mode_creditsInit);
SAME_AS_BOOT(func_005A5F28, func_00438C80);
SAME_AS_BOOT(GUI_AddMPTeam, mode_creditsInit);
SAME_AS_BOOT(func_005A5F50, func_00438C80);
SAME_AS_BOOT(GUI_SetMPScoreMax, mode_creditsInit);
SAME_AS_BOOT(func_005A5F78, mode_creditsInit);
SAME_AS_BOOT(func_005A5F98, mode_creditsInit);
SAME_AS_BOOT(GUI_SetMPNodeCount, mode_creditsInit);
SAME_AS_BOOT(func_005A5FD8, func_004576C0);
