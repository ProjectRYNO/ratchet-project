// Level image 01, .text piece game/projectgui/hud/hudammo at 0x005e7ce8 (0x3570 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. SHARED(name,
// shared_name) marks one that other level images have too: decompile it once, in
// code/game/levels/shared/. The build links the compiled function, or the split's
// assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

SAME_AS_BOOT(GetHudAmmoState, GetMenuState);
SAME_AS_BOOT(HudAmmo_Init, HudAmmo_Init);
SAME_AS_BOOT(HudAmmo_Show, GuiHud_Start);
SAME_AS_BOOT(HudAmmo_Hide, HudAmmo_Hide);
SAME_AS_BOOT(Init___dupe6, Init___dupe6);
SAME_AS_BOOT(Deinit4, Deinit4);
SAME_AS_BOOT(func_005E80E0, FUN_004a6ad8);
SAME_AS_BOOT(func_005E8F60, FUN_004a7958);
SAME_AS_BOOT(HudAmmo_UpdateInUse, HudAmmo_UpdateInUse);
SAME_AS_BOOT(HudAmmo_CanUseQuickselect, HudAmmo_CanUseQuickselect);
SAME_AS_BOOT(HudAmmo_WantsToUseQuickselect, HudAmmo_WantsToUseQuickselect);
SAME_AS_BOOT(HudAmmo_IsQuickSelectInUse, HudAmmo_IsQuickSelectInUse);
SAME_AS_BOOT(HudAmmo_IsQuickSelectOpen, HudAmmo_IsQuickSelectOpen);
SAME_AS_BOOT(HudAmmo_ClearGadgets, HudAmmo_ClearGadgets);
SAME_AS_BOOT(func_005E92B8, func_0044D930);
SAME_AS_BOOT(HudAmmo_AddGadget, HudAmmo_AddGadget);
SAME_AS_BOOT(HudAmmo_SwapMainGadget, CS_BallsType_Move);
SAME_AS_BOOT(HudAmmo_UnequipGadget, HudAmmo_UnequipGadget);
SAME_AS_BOOT(HudAmmo_GetMainGadget, ConvertToLevelIndex);
SAME_AS_BOOT(HudAmmo_SetMainGadget__Fii, FUN_004a7dd0);
SAME_AS_BOOT(HudAmmo_PleaseDeprecateMe, HudAmmo_PleaseDeprecateMe);
SAME_AS_BOOT(HudAmmo_RotateGadgets, HudAmmo_RotateGadgets);
SAME_AS_BOOT(HudAmmo_RotateGadgets___dupe2, HudAmmo_RotateGadgets___dupe2);
SAME_AS_BOOT(func_005E9880, func_00438C80);
SAME_AS_BOOT(HudAmmo_UpdatePulse, HudAmmo_UpdatePulse);
SAME_AS_BOOT(HudAmmo_UpdateOpen, HudAmmo_UpdateOpen);
SAME_AS_BOOT(HudAmmo_GetQSAngle, HudAmmo_GetQSAngle);
SAME_AS_BOOT(HudAmmo_GetAngleSegment, HudAmmo_GetAngleSegment);
SAME_AS_BOOT(HudAmmo_GetAngleSlot, HudAmmo_GetAngleSlot);
SAME_AS_BOOT(HudAmmo_GetQSCurrentSlot, HudAmmo_GetQSCurrentSlot);
SAME_AS_BOOT(HudAmmo_GetQSCurrentGadget, HudAmmo_GetQSCurrentGadget);
SAME_AS_BOOT(HudAmmo_SetAmmoMaxString, HudAmmo_SetAmmoMaxString);
SAME_AS_BOOT(HudAmmo_SetAmmoString, HudAmmo_SetAmmoString);
SAME_AS_BOOT(HudAmmo_GetGadgetColor__Fi, FUN_004a89e8);
SAME_AS_BOOT(HudAmmo_SetIcon, HudAmmo_SetIcon);
SAME_AS_BOOT(func_005EA1D0, func_0044A408);
SAME_AS_BOOT(HudAmmo_GetSwitchSize, HudAmmo_GetSwitchSize);
SAME_AS_BOOT(HudAmmo_GetSwitchSize___dupe2, HudAmmo_GetSwitchSize___dupe2);
SAME_AS_BOOT(HudAmmo_GetMainSlot, HudAmmo_GetMainSlot);
SAME_AS_BOOT(HudAmmo_UpdateInfo, HudAmmo_UpdateInfo);
SAME_AS_BOOT(HudAmmo_UpdateInfoFade, HudAmmo_UpdateInfoFade);
SAME_AS_BOOT(HudAmmo_UpdateAmmo, HudAmmo_UpdateAmmo);
SAME_AS_BOOT(HudAmmo_UpdateXP, HudAmmo_UpdateXP);
SAME_AS_BOOT(HudAmmo_UpdateAvailableGadgets, HudAmmo_UpdateAvailableGadgets);
SAME_AS_BOOT(HudAmmo_UpdateQSIcons, HudAmmo_UpdateQSIcons);
SAME_AS_BOOT(HudAmmo_UpdateSWIcons, HudAmmo_UpdateSWIcons);
SAME_AS_BOOT(HudAmmo_UpdateGadgetLock, HudAmmo_UpdateGadgetLock);
SAME_AS_BOOT(HudAmmo_UpdateSWVisibility, HudAmmo_UpdateSWVisibility);
SAME_AS_BOOT(HudAmmo_UpdateQSCursor, HudAmmo_UpdateQSCursor);
SAME_AS_BOOT(HudAmmo_UpdateQSAnim, HudAmmo_UpdateQSAnim);
SAME_AS_BOOT(HudAmmo_CreateWidgets, HudAmmo_CreateWidgets);
SAME_AS_BOOT(HudAmmo_ClearWidgets, HudAmmo_ClearWidgets);
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/projectgui/hud/hudammo", func_005EB228);
SAME_AS_BOOT(func_005EB250, func_004AE038);
