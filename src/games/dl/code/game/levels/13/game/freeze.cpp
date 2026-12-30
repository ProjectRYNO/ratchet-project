// Level image 13, .text piece game/freeze at 0x0052a1e0 (0x2ef8 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. SHARED(name,
// shared_name) marks one that other level images have too: decompile it once, in
// code/game/levels/shared/. The build links the compiled function, or the split's
// assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

SAME_AS_BOOT(GetLastFreezeDialogType, GetLastFreezeDialogType);
SAME_AS_BOOT(UpdateProgressiveScan, UpdateProgressiveScan);
SHARED(func_0052A260, func_004DF1A8);
SAME_AS_BOOT(func_0052A270, GuiMain_GetMPLocalTeamCount);
SAME_AS_BOOT(mode_freezeUnInit, mode_freezeUnInit);
SAME_AS_BOOT(Freeze_SetFreezeOcclusion, Freeze_SetFreezeOcclusion);
SAME_AS_BOOT(mode_freezeInit, mode_freezeInit);
SAME_AS_BOOT(DrawDialogText, DrawDialogText);
SHARED(Freeze_DrawPostHud__Fv, Freeze_DrawPostHud__Fv);
SAME_AS_BOOT(UpdateModeFreeze, UpdateModeFreeze);
SAME_AS_BOOT(Freeze_SphereMap_OrientDown, Freeze_SphereMap_OrientDown);
SAME_AS_BOOT(Freeze_SphereMap_Spin, Freeze_SphereMap_Spin);
SAME_AS_BOOT(Freeze_SphereMap_Strafe, Freeze_SphereMap_Strafe);
SAME_AS_BOOT(func_0052CFE0, func_0045C578);
SAME_AS_BOOT(Freeze_ClearLastUserResponse, Freeze_ClearLastUserResponse);
SAME_AS_BOOT(func_0052CFF8, func_0045C590);
SAME_AS_BOOT(Freeze_DisplayMessage, Freeze_DisplayMessage);
SAME_AS_BOOT(Freeze_MessageCallback, mode_creditsInit);
SAME_AS_BOOT(Freeze_KillMessage, Freeze_KillMessage);
