// Level image mp, .text piece game/missionfunc at 0x004f5830 (0x19d0 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. SHARED(name,
// shared_name) marks one that other level images have too: decompile it once, in
// code/game/levels/shared/. The build links the compiled function, or the split's
// assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

SAME_AS_BOOT(MF_SetupSwitchMissionIndex, MF_SetupSwitchMissionIndex);
SAME_AS_BOOT(func_004F58A0, func_0046A300);
SAME_AS_BOOT(MF_ExitPostMissionScreen, MF_ExitPostMissionScreen);
SAME_AS_BOOT(MF_GetNewLevelMask, GetLastFreezeDialogType);
SAME_AS_BOOT(MF_GetNewTournamentMask, GetLastFreezeDialogType);
SAME_AS_BOOT(MF_UpdateProgress, MF_UpdateProgress);
SAME_AS_BOOT(MF_UpdateLevelProgress, MF_UpdateLevelProgress);
SAME_AS_BOOT(MF_UpdateMissionProgress, MF_UpdateMissionProgress);
SAME_AS_BOOT(MF_IsMissionIndexVisibleToMenu, MF_IsMissionIndexVisibleToMenu);
SAME_AS_BOOT(MF_GetNextMissionIndex, MF_GetNextMissionIndex);
SAME_AS_BOOT(func_004F65E8, func_0046B048);
SHARED(MF_ClearAllCallBacks__Fv, MF_ClearAllCallBacks__Fv);
SAME_AS_BOOT(MF_AllocateXPReward, MF_AllocateXPReward);
SAME_AS_BOOT(MF_AllocateBoltReward, MF_AllocateBoltReward);
SAME_AS_BOOT(MF_GetDepreciatedValue, MF_GetDepreciatedValue);
SAME_AS_BOOT(func_004F6930, func_00438C80);
SAME_AS_BOOT(MF_AllocatePointReward, MF_AllocatePointReward);
SAME_AS_BOOT(MF_AllocateMissionBoltReward, MF_AllocateMissionBoltReward);
SAME_AS_BOOT(func_004F6AB0, func_0046B4A8);
SAME_AS_BOOT(MF_ClearMissionSpecificData, MF_ClearMissionSpecificData);
SHARED(MF_AddSpawnPoint__FP4Hero, MF_AddSpawnPoint__FP4Hero);
SAME_AS_BOOT(MF_GetBestSpawnPoint, MF_GetBestSpawnPoint);
SAME_AS_BOOT(MF_GetBestSpawnPointByOther, MF_GetBestSpawnPointByOther);
SHARED(func_004F6D70, func_004F6D70);
SAME_AS_BOOT(MF_CheckSpawnPoint, MF_CheckSpawnPoint);
SAME_AS_BOOT(MF_ClearMidMissionData, MF_ClearMidMissionData);
SAME_AS_BOOT(func_004F7060, GB_GetVehicleFromUID);
SHARED(func_004F70A0, func_004F70A0);
SHARED(func_004F7100, func_004F7100);
// D22 hand-written assembly: a return-0 stub that pops 0x50 bytes of stack it never pushed. Nothing
// references it; it stays a function because it ends in a return (D21).
GAME_SECTION(func_004F7130) int missionPopFrameStub(void)
{
	__asm__ volatile(
		".set noreorder\n.set noat\n"
		"\taddiu $29, $29, 0x20\n"
		"\tnop\n"
		"\taddiu $29, $29, 0x20\n"
		"\tnop\n"
		"\taddiu $29, $29, 0x10\n"
		"\tnop\n"
		"\tnop\n"
		"\tnop\n"
		"\tjr $31\n"
		"\tdaddu $2, $0, $0\n"
		".set at\n.set reorder\n" GAME_ASM_TAIL(func_004F7130) : : : "memory");
	return 0;
}

SAME_AS_BOOT(func_004F7158, GetCurrentFrameRate);
SAME_AS_BOOT(func_004F7160, GetCurrentFrameRate);
SAME_AS_BOOT(func_004F7168, GetCurrentFrameRate);
SHARED(func_004F7170, func_004F7170);
