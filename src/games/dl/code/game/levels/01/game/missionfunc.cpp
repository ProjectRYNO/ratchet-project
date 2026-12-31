// Level image 01, .text piece game/missionfunc at 0x00584160 (0x2880 bytes).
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
SHARED(MF_HandlePreBufferMission__Fv, MF_HandlePreBufferMission__Fv);
SHARED(MF_PreBufferMission__Fi, MF_PreBufferMission__Fi);
SHARED(MF_MissionInit__Fv, MF_MissionInit__Fv);
SAME_AS_BOOT(func_00584560, func_00438C80);
SHARED(MF_CompleteMission__Fv, MF_CompleteMission__Fv);
SAME_AS_BOOT(MF_ExitPostMissionScreen, MF_ExitPostMissionScreen);
SAME_AS_BOOT(MF_GetNewLevelMask, GetLastFreezeDialogType);
SAME_AS_BOOT(MF_GetNewTournamentMask, GetLastFreezeDialogType);
SAME_AS_BOOT(MF_UpdateProgress, MF_UpdateProgress);
SAME_AS_BOOT(MF_UpdateLevelProgress, MF_UpdateLevelProgress);
SAME_AS_BOOT(MF_UpdateMissionProgress, MF_UpdateMissionProgress);
SAME_AS_BOOT(MF_IsMissionIndexVisibleToMenu, MF_IsMissionIndexVisibleToMenu);
SAME_AS_BOOT(MF_GetNextMissionIndex, MF_GetNextMissionIndex);
SHARED(MF_RegisterCallBack__FPPFP12MobyInstance_bPP12MobyInstanceiPFP12MobyInstance_bP12MobyInstance, MF_RegisterCallBack__FPPFP12MobyInstance_bPP12MobyInstanceiPFP12MobyInstance_bP12MobyInstance);
SHARED(MF_ExecuteCallBack__FPPFP12MobyInstance_bPP12MobyInstancei, MF_ExecuteCallBack__FPPFP12MobyInstance_bPP12MobyInstancei);
SHARED(MF_ClearAllCallBacks__Fv, MF_ClearAllCallBacks__Fv);
SAME_AS_BOOT(MF_AllocateXPReward, MF_AllocateXPReward);
SAME_AS_BOOT(MF_AllocateBoltReward, MF_AllocateBoltReward);
SAME_AS_BOOT(MF_GetDepreciatedValue, MF_GetDepreciatedValue);
SHARED(MF_GivePreMissionRewards__Fv, MF_GivePreMissionRewards__Fv);
SHARED(MF_GivePostMissionRewards__Fv, MF_GivePostMissionRewards__Fv);
SAME_AS_BOOT(MF_AllocatePointReward, MF_AllocatePointReward);
SAME_AS_BOOT(MF_AllocateMissionBoltReward, MF_AllocateMissionBoltReward);
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/missionfunc", MF_GetObjectiveVars__FP12MobyInstance);
SHARED(MF_CheckObjective__FP12MobyInstance, MF_CheckObjective__FP12MobyInstance);
SHARED(MF_CheckObjectiveSuccess__FP12MobyInstance, MF_CheckObjectiveSuccess__FP12MobyInstance);
SHARED(MF_CheckObjectiveFailure__FP12MobyInstance, MF_CheckObjectiveFailure__FP12MobyInstance);
SHARED(MF_HandleSlaveObjective__FP12MobyInstance, MF_HandleSlaveObjective__FP12MobyInstance);
SAME_AS_BOOT(MF_ObjectiveInit__FP12MobyInstance, InitForCheats);
SAME_AS_BOOT(MF_ClearMissionSpecificData, MF_ClearMissionSpecificData);
SHARED(MF_ResetSpawnPoints__Fv, MF_ResetSpawnPoints__Fv);
SHARED(MF_AddSpawnPoint__FP4Hero, MF_AddSpawnPoint__FP4Hero);
SAME_AS_BOOT(MF_GetBestSpawnPoint, MF_GetBestSpawnPoint);
SAME_AS_BOOT(MF_GetBestSpawnPointByOther, MF_GetBestSpawnPointByOther);
SHARED(func_00586068, func_004F6D70);
SHARED(func_00586138, func_01_00586138);
SHARED(func_00586160, func_01_00586160);
SAME_AS_BOOT(MF_CheckSpawnPoint, MF_CheckSpawnPoint);
SAME_AS_BOOT(MF_ClearMidMissionData, MF_ClearMidMissionData);
SAME_AS_BOOT(func_00586400, GB_GetVehicleFromUID);
SHARED(func_00586440, func_004F70A0);
SHARED(func_005864A0, func_004F7100);
SHARED(func_005864C8, func_01_005864C8);
SHARED(func_00586540, func_01_00586540);
SHARED(func_00586750, func_01_00586750);
SHARED(func_00586830, func_01_00586830);
SHARED(func_005868E0, func_01_005868E0);
SHARED(func_00586920, func_01_00586920);
SAME_AS_BOOT(func_00586938, GetCurrentFrameRate);
SAME_AS_BOOT(func_00586940, GetCurrentFrameRate);
SAME_AS_BOOT(func_00586948, GetCurrentFrameRate);
SHARED(func_00586950, func_004F7170);
