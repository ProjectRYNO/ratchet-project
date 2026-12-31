// Level image 00, .text piece game/freeze at 0x005c54d0 (0x2f10 bytes).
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
INCLUDE_ASM("build/levels/00/asm/nonmatchings/game/freeze", Freeze_SetDialogConfirmMsg__FPcN20b);
SAME_AS_BOOT(func_005C5568, func_0045C590);
SAME_AS_BOOT(GetCurrentFreezeDrawMode__Fv, GuiMain_GetMPLocalTeamCount);
SAME_AS_BOOT(mode_freezeUnInit, mode_freezeUnInit);
SAME_AS_BOOT(Freeze_SetFreezeOcclusion, Freeze_SetFreezeOcclusion);
SAME_AS_BOOT(mode_freezeInit, mode_freezeInit);
SAME_AS_BOOT(DrawDialogText, DrawDialogText);
SHARED(Freeze_DrawPostHud__Fv, Freeze_DrawPostHud__Fv);
SAME_AS_BOOT(UpdateModeFreeze, UpdateModeFreeze);
SAME_AS_BOOT(Freeze_SphereMap_OrientDown, Freeze_SphereMap_OrientDown);
SAME_AS_BOOT(Freeze_SphereMap_Spin, Freeze_SphereMap_Spin);
SAME_AS_BOOT(Freeze_SphereMap_Strafe, Freeze_SphereMap_Strafe);
INCLUDE_ASM("build/levels/00/asm/nonmatchings/game/freeze", func_005C82E0);
SAME_AS_BOOT(Freeze_ClearLastUserResponse, Freeze_ClearLastUserResponse);
SAME_AS_BOOT(func_005C8300, func_0045C590);
SAME_AS_BOOT(Freeze_DisplayMessage, Freeze_DisplayMessage);
SAME_AS_BOOT(Freeze_MessageCallback, mode_creditsInit);
SAME_AS_BOOT(Freeze_KillMessage, Freeze_KillMessage);
