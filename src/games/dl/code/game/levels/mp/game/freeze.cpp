// Level image mp, .text piece game/freeze at 0x004df128 (0x2ef8 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. The build links
// boot's compiled function, or the split's assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

SAME_AS_BOOT(GetLastFreezeDialogType, GetLastFreezeDialogType);
SAME_AS_BOOT(UpdateProgressiveScan, UpdateProgressiveScan);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/freeze", func_004DF1A8);
SAME_AS_BOOT(func_004DF1B8, GuiMain_GetMPLocalTeamCount);
SAME_AS_BOOT(mode_freezeUnInit, mode_freezeUnInit);
SAME_AS_BOOT(Freeze_SetFreezeOcclusion, Freeze_SetFreezeOcclusion);
SAME_AS_BOOT(mode_freezeInit, mode_freezeInit);
SAME_AS_BOOT(DrawDialogText, DrawDialogText);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/freeze", Freeze_DrawPostHud__Fv);
SAME_AS_BOOT(UpdateModeFreeze, UpdateModeFreeze);
SAME_AS_BOOT(Freeze_SphereMap_OrientDown, Freeze_SphereMap_OrientDown);
SAME_AS_BOOT(Freeze_SphereMap_Spin, Freeze_SphereMap_Spin);
SAME_AS_BOOT(Freeze_SphereMap_Strafe, Freeze_SphereMap_Strafe);
SAME_AS_BOOT(Freeze_GetLastUserResponse__Fv, func_0045C578);
SAME_AS_BOOT(Freeze_ClearLastUserResponse, Freeze_ClearLastUserResponse);
SAME_AS_BOOT(Freeze_GetMode__Fv, func_0045C590);
SAME_AS_BOOT(Freeze_DisplayMessage, Freeze_DisplayMessage);
SAME_AS_BOOT(Freeze_MessageCallback, mode_creditsInit);
SAME_AS_BOOT(Freeze_KillMessage, Freeze_KillMessage);
