// Level image mp, .text piece game/projectgui/guiapi at 0x00540020 (0x5c8 bytes).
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
SAME_AS_BOOT(GUI_GetMode__Fi, mode_creditsInit);
SAME_AS_BOOT(GUI_NoInput, GUI_NoInput);
SAME_AS_BOOT(GUI_SetGadgetLock__Fib, mode_creditsInit);
SAME_AS_BOOT(GUI_GetGadgetLock, mode_creditsInit);
SAME_AS_BOOT(GUI_GetState, mode_creditsInit);
SAME_AS_BOOT(func_005400E0, mode_creditsInit);
SAME_AS_BOOT(func_00540100, func_00457680);
SAME_AS_BOOT(func_00540120, mode_creditsInit);
SAME_AS_BOOT(func_00540140, mode_creditsInit);
SAME_AS_BOOT(func_00540160, func_00448340);
SAME_AS_BOOT(GUI_PrintPrompt, GUI_PrintPrompt);
SAME_AS_BOOT(GUI_PrintPrompt___dupe2, GUI_PrintPrompt___dupe2);
SAME_AS_BOOT(func_005401C8, GUI_PrintTimer);
SAME_AS_BOOT(GUI_PrintTimer, GUI_PrintTimer);
SAME_AS_BOOT(func_00540208, func_00448340);
SAME_AS_BOOT(GUI_AddQuickselectGadget, mode_creditsInit);
SAME_AS_BOOT(func_00540238, mode_creditsInit);
SAME_AS_BOOT(func_00540258, mode_creditsInit);
SAME_AS_BOOT(func_00540278, mode_creditsInit);
SAME_AS_BOOT(func_00540298, func_00438C80);
SAME_AS_BOOT(func_005402A0, mode_creditsInit);
SAME_AS_BOOT(GUI_RadarSelect, mode_creditsInit);
SAME_AS_BOOT(func_005402E0, func_00438C80);
SAME_AS_BOOT(GUI_RadarSetSelectInstructions, mode_creditsInit);
SAME_AS_BOOT(GUI_RadarSetSelectPrompt, mode_creditsInit);
SAME_AS_BOOT(GUI_CancelRadarSelect, mode_creditsInit);
SAME_AS_BOOT(GUI_IsRadarSelectActive, mode_creditsInit);
SAME_AS_BOOT(GUI_IsRadarNodeSelected, mode_creditsInit);
SAME_AS_BOOT(GUI_SetHudPanelVisibility, mode_creditsInit);
SAME_AS_BOOT(func_005403A8, mode_creditsInit);
SAME_AS_BOOT(func_005403C8, func_00438C80);
SAME_AS_BOOT(GUI_UnequipGadget, mode_creditsInit);
SAME_AS_BOOT(func_005403F0, func_00457680);
SAME_AS_BOOT(GUI_UpdateAvailableGadgets, TransitionPost_ShuttleInterior);
SAME_AS_BOOT(GUI_SetBoltMultiplier, mode_creditsInit);
SAME_AS_BOOT(func_00540458, func_00457680);
SAME_AS_BOOT(GUI_PrintMPSpecialKill, mode_creditsInit);
SAME_AS_BOOT(func_00540498, func_00438C80);
SAME_AS_BOOT(GUI_AddMPTeam, mode_creditsInit);
SAME_AS_BOOT(func_005404C0, func_00438C80);
SAME_AS_BOOT(GUI_SetMPScoreMax, mode_creditsInit);
SAME_AS_BOOT(GUI_SetMPTeamScore__Fii, mode_creditsInit);
SAME_AS_BOOT(GUI_SetMPGameTimer__Fi, mode_creditsInit);
SAME_AS_BOOT(GUI_SetMPNodeCount, mode_creditsInit);
SAME_AS_BOOT(GUI_SetMPTeamNodes__Fii, mode_creditsInit);
SAME_AS_BOOT(GUI_SelectMPTeamUpgrade__Fiii, mode_creditsInit);
SAME_AS_BOOT(GUI_ActivateMPTeamUpgrade__Fii, mode_creditsInit);
SAME_AS_BOOT(GUI_CancelMPTeamUpgrade__Fi, mode_creditsInit);
SAME_AS_BOOT(GUI_SetMPTeamTimer__Fif, mode_creditsInit);
