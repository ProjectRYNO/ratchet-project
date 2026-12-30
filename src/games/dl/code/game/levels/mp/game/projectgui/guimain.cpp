// Level image mp, .text piece game/projectgui/guimain at 0x005405e8 (0x2290 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. SHARED(name,
// shared_name) marks one that other level images have too: decompile it once, in
// code/game/levels/shared/. The build links the compiled function, or the split's
// assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

SAME_AS_BOOT(GetGuiMainState, GetBootMainState);
SAME_AS_BOOT(Update___dupe55, Update___dupe55);
SAME_AS_BOOT(GuiMain_Startup, GuiMain_Startup);
SAME_AS_BOOT(GuiMain_TransTo, GuiMain_TransTo);
SAME_AS_BOOT(func_005409C0, func_00497420);
SAME_AS_BOOT(GuiMain_NoInput, GuiMain_NoInput);
SAME_AS_BOOT(GuiMain_TakesInput, GuiMain_TakesInput);
SAME_AS_BOOT(GuiMain_CursorPrev, GuiMain_CursorPrev);
SAME_AS_BOOT(GuiMain_CursorNext, GuiMain_CursorNext);
SAME_AS_BOOT(GuiMain_ChangeSelection, GuiMain_ChangeSelection);
SAME_AS_BOOT(GuiMain_UpdateInOut, GuiMain_UpdateInOut);
SAME_AS_BOOT(GuiMain_GetScreenMode, GuiMain_GetScreenMode);
SAME_AS_BOOT(GuiMain_GetBaseFrame, GuiMain_GetBaseFrame);
SHARED(GuiMain_GetModeBits__Fi, GuiMain_GetModeBits__Fi);
SAME_AS_BOOT(GuiMain_GetCanvasOffsets, GuiMain_GetCanvasOffsets);
SAME_AS_BOOT(GuiMain_GetSlotWeapon, GB_GetHeroFromPlayerIndex);
SAME_AS_BOOT(func_00540EA0, func_00510DD8);
SAME_AS_BOOT(GuiMain_SetModeBits, GuiMain_SetModeBits);
SAME_AS_BOOT(GuiMain_ClearModeBits, GuiMain_ClearModeBits);
SAME_AS_BOOT(GuiMain_SetNextState, GuiMain_SetNextState);
SAME_AS_BOOT(GuiMain_GetState, GuiMain_GetState);
SHARED(GuiMain_GetNextState__Fi, GuiMain_GetNextState__Fi);
SAME_AS_BOOT(GuiMain_PlaySound, GuiMain_PlaySound);
SAME_AS_BOOT(GuiMain_PrintCommaNumber, GuiMain_PrintCommaNumber);
SAME_AS_BOOT(GuiMain_FillTarget, GuiMain_FillTarget);
SAME_AS_BOOT(GuiMain_StopCurrentState, GuiMain_StopCurrentState);
SAME_AS_BOOT(GuiMain_StartCurrentState, GuiMain_StartCurrentState);
SAME_AS_BOOT(GuiMain_StartNextState, GuiMain_StartNextState);
SAME_AS_BOOT(GuiMain_GoToState, GuiMain_GoToState);
SAME_AS_BOOT(GuiMain_PushState, GuiMain_PushState);
SAME_AS_BOOT(GuiMain_PopState, GuiMain_PopState);
SAME_AS_BOOT(GuiMain_SetGadgetLock, GuiMain_SetGadgetLock);
SAME_AS_BOOT(GuiMain_GetGadgetLock, GuiMain_GetGadgetLock);
SAME_AS_BOOT(GuiMain_GetCurrentGadget, GuiMain_GetCurrentGadget);
SAME_AS_BOOT(func_00541730, func_00438C80);
SAME_AS_BOOT(GuiMain_IsGadgetAvailable__Fii, FUN_00498158);
SAME_AS_BOOT(GuiMain_EquipGadget, GuiMain_EquipGadget);
SAME_AS_BOOT(GuiMain_GetGadgetVersionName, GuiMain_GetGadgetVersionName);
SAME_AS_BOOT(GuiMain_GetPlayerCommand__Fii, FUN_00498368);
SAME_AS_BOOT(GuiMain_GetLastCommandIssuer__Fv, GetLastFreezeDialogType);
SAME_AS_BOOT(GuiMain_GetMenuCommand, GuiMain_GetMenuCommand);
SAME_AS_BOOT(GuiMain_GetCommand, GuiMain_GetCommand);
SAME_AS_BOOT(GuiMain_TestCommand, GuiMain_TestCommand);
SAME_AS_BOOT(GuiMain_GetPulseLerp, GuiMain_GetPulseLerp);
SAME_AS_BOOT(GuiMain_UpdatePulse, GuiMain_UpdatePulse);
SAME_AS_BOOT(GuiMain_GetLightVariant, GuiMain_GetLightVariant);
SAME_AS_BOOT(GuiMain_GetDarkVariant, GuiMain_GetDarkVariant);
SAME_AS_BOOT(GuiMain_GetVividVariant, GuiMain_GetVividVariant);
SAME_AS_BOOT(GuiMain_InitTeamColors, GuiMain_InitTeamColors);
SAME_AS_BOOT(GuiMain_GetTeamColor, GuiMain_GetTeamColor);
SAME_AS_BOOT(GuiMain_GetPlayerHudTeam, GuiMain_GetPlayerHudTeam);
SAME_AS_BOOT(GuiMain_GetPlayerColor, GuiMain_GetPlayerColor);
SAME_AS_BOOT(GuiMain_GetOmegaColor, GuiMain_GetOmegaColor);
SAME_AS_BOOT(GuiMain_GetGadgetColor, GuiMain_GetGadgetColor);
SAME_AS_BOOT(func_00542198, func_00438C80);
SAME_AS_BOOT(GuiMain_GetBadgeColor, GuiMain_GetBadgeColor);
SAME_AS_BOOT(GuiMain_GetArmorColor, GuiMain_GetArmorColor);
SAME_AS_BOOT(GuiMain_SetupReward, GuiMain_SetupReward);
SAME_AS_BOOT(GuiMain_SetMainMenuSoundFlag, func_004A1E60);
SAME_AS_BOOT(GuiMain_ClearMainMenuSoundFlag, Global_ClearSaveErrorInSpaceTransition);
SAME_AS_BOOT(GuiMain_CheckMainMenuSoundFlag, FontGetClampScale);
SAME_AS_BOOT(GuiMain_InitMPData, GuiMain_InitMPData);
SAME_AS_BOOT(GuiMain_GetMPTeamCount, GuiMain_GetMPLocalTeamCount);
SAME_AS_BOOT(GuiMain_GetMPLocalTeamCount, GuiMain_GetMPLocalTeamCount);
SAME_AS_BOOT(GuiMain_IsMPDirty, GuiMain_IsMPDirty);
SAME_AS_BOOT(GuiMain_GetMPSortedTeam, GuiMain_GetMPSortedTeam);
SAME_AS_BOOT(GuiMain_GetMPTime, GuiMain_GetMPLocalTeamCount);
SAME_AS_BOOT(GuiMain_GetMPMaxScore, GuiMain_GetMPLocalTeamCount);
SAME_AS_BOOT(GuiMain_AddMPTeam, GuiMain_AddMPTeam);
SAME_AS_BOOT(GuiMain_SetMPScoreMax, GuiMain_SetMPGameTimer);
SAME_AS_BOOT(GuiMain_SetMPTeamScore, GuiMain_SetMPTeamScore);
SAME_AS_BOOT(GuiMain_SetMPGameTimer, GuiMain_SetMPGameTimer);
