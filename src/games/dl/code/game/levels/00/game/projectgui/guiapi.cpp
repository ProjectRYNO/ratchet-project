// Level image 00, .text piece game/projectgui/guiapi at 0x0061e400 (0x510 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. SHARED(name,
// shared_name) marks one that other level images have too: decompile it once, in
// code/game/levels/shared/. The build links the compiled function, or the split's
// assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

SAME_AS_BOOT(GUI_Startup, mode_creditsInit);
SAME_AS_BOOT(GUI_GetPlayerScreenMode, mode_creditsInit);
SAME_AS_BOOT(func_0061E440, func_00438C80);
SAME_AS_BOOT(GUI_NoInput, GUI_NoInput);
SAME_AS_BOOT(func_0061E468, mode_creditsInit);
SAME_AS_BOOT(GUI_GetGadgetLock, mode_creditsInit);
SAME_AS_BOOT(GUI_GetState, mode_creditsInit);
SAME_AS_BOOT(func_0061E4C8, mode_creditsInit);
SAME_AS_BOOT(func_0061E4E8, func_00457680);
SAME_AS_BOOT(func_0061E508, mode_creditsInit);
SAME_AS_BOOT(func_0061E528, func_004393F8);
SAME_AS_BOOT(GUI_PrintPrompt, GUI_PrintPrompt);
SAME_AS_BOOT(GUI_PrintPrompt___dupe2, GUI_PrintPrompt___dupe2);
SAME_AS_BOOT(func_0061E598, func_00438C80);
SAME_AS_BOOT(GUI_PrintTimer, GUI_PrintTimer);
SAME_AS_BOOT(func_0061E5C0, func_00448340);
SAME_AS_BOOT(GUI_AddQuickselectGadget, mode_creditsInit);
SAME_AS_BOOT(func_0061E5F0, mode_creditsInit);
SAME_AS_BOOT(func_0061E610, mode_creditsInit);
SAME_AS_BOOT(func_0061E630, mode_creditsInit);
SAME_AS_BOOT(func_0061E650, func_00438C80);
SAME_AS_BOOT(func_0061E658, mode_creditsInit);
SAME_AS_BOOT(GUI_RadarSelect, mode_creditsInit);
SAME_AS_BOOT(func_0061E698, func_00438C80);
SAME_AS_BOOT(GUI_RadarSetSelectInstructions, mode_creditsInit);
SAME_AS_BOOT(GUI_RadarSetSelectPrompt, mode_creditsInit);
SAME_AS_BOOT(GUI_CancelRadarSelect, mode_creditsInit);
SAME_AS_BOOT(GUI_IsRadarSelectActive, mode_creditsInit);
SAME_AS_BOOT(GUI_IsRadarNodeSelected, mode_creditsInit);
SAME_AS_BOOT(GUI_UnequipGadget, mode_creditsInit);
SAME_AS_BOOT(func_0061E760, func_00448340);
SAME_AS_BOOT(GUI_SetMap, mode_creditsInit);
SAME_AS_BOOT(func_0061E790, func_00457680);
SAME_AS_BOOT(GUI_UpdateAvailableGadgets, TransitionPost_ShuttleInterior);
SAME_AS_BOOT(GUI_SetBoltMultiplier, mode_creditsInit);
SAME_AS_BOOT(func_0061E7F8, func_00457680);
SAME_AS_BOOT(GUI_PrintMPSpecialKill, mode_creditsInit);
SAME_AS_BOOT(func_0061E838, func_00438C80);
SAME_AS_BOOT(GUI_AddMPTeam, mode_creditsInit);
SAME_AS_BOOT(func_0061E860, func_00438C80);
SAME_AS_BOOT(GUI_SetMPScoreMax, mode_creditsInit);
SAME_AS_BOOT(func_0061E888, mode_creditsInit);
SAME_AS_BOOT(func_0061E8A8, mode_creditsInit);
SAME_AS_BOOT(GUI_SetMPNodeCount, mode_creditsInit);
SAME_AS_BOOT(func_0061E8E8, func_004576C0);
