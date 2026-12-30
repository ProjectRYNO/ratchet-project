// Level image mp, .text piece game/move at 0x005153d0 (0x9d88 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. The build links
// boot's compiled function, or the split's assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

SAME_AS_BOOT(MB_Move_2, MB_Move_2);
SAME_AS_BOOT(func_005169E8, func_00480EB8);
SAME_AS_BOOT(MB_Move_2___dupe2, MB_Move_2___dupe2);
SAME_AS_BOOT(MB_Stand_2, MB_Stand_2);
SAME_AS_BOOT(func_00516AC0, func_00480F90);
SAME_AS_BOOT(MB_Action_2, MB_Action_2);
SAME_AS_BOOT(MB_StopAction_2, MB_StopAction_2);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/move", MB_Reaction_2__FP12MobyInstancei);
SAME_AS_BOOT(MB_StopReaction_2, MB_StopReaction_2);
SAME_AS_BOOT(MB_ProcessDamage_2___dupe2, MB_ProcessDamage_2___dupe2);
SAME_AS_BOOT(MB_ProcessDamage_2, MB_ProcessDamage_2);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/move", func_005184F8);
SAME_AS_BOOT(MB_UpdateReaction_2, MB_UpdateReaction_2);
SAME_AS_BOOT(func_005196E0, func_00448340);
SAME_AS_BOOT(func_005196F0, MB_GetMoveAction);
SAME_AS_BOOT(MB_GetMoveReaction, MB_GetMoveAction);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/move", func_00519740);
SAME_AS_BOOT(MVE_GetBoundArea, MVE_GetBoundArea);
SAME_AS_BOOT(MVE_DrawImpactEffect, MVE_DrawImpactEffect);
SAME_AS_BOOT(MVE_DrawDebug__FP12MobyInstance, func_00483648);
SAME_AS_BOOT(MVE_GetGroundInfo2, MVE_GetGroundInfo2);
SAME_AS_BOOT(MVE_Collision2, MVE_Collision2);
SAME_AS_BOOT(MB_MoveSystemInit, MB_MoveSystemInit);
SAME_AS_BOOT(MB_InitCache, MB_InitCache);
SAME_AS_BOOT(MB_SetAnimCache, MB_SetAnimCache);
SAME_AS_BOOT(MB_IncomingAnimationMayaFrame, mode_creditsInit);
SAME_AS_BOOT(MB_IncomingMayaFrameTrigger, MB_MayaFrameTrigger);
SAME_AS_BOOT(MB_SwitchToDeathState, MB_SwitchToDeathState);
SAME_AS_BOOT(MB_HandleDeath, MB_HandleDeath);
SAME_AS_BOOT(MB_MoveSystemUpdateAction, MB_MoveSystemUpdateAction);
SAME_AS_BOOT(REACT_DrawInfection__FP12MobyInstance, func_00485198);
SAME_AS_BOOT(MB_UpdateReactionEffects, MB_UpdateReactionEffects);
SAME_AS_BOOT(MB_MoveSystemUpdateReaction, MB_MoveSystemUpdateReaction);
SAME_AS_BOOT(MB_MoveSystemUpdateAttach, MB_MoveSystemUpdateAttach);
SAME_AS_BOOT(MVE_SpawnWaterSplash, MVE_SpawnWaterSplash);
SAME_AS_BOOT(MVE_SpawnLavaSplash, InitForCheats);
SAME_AS_BOOT(MVE_SpawnHitGroundDust, MVE_SpawnHitGroundDust);
SAME_AS_BOOT(MB_UpdateMoveEffects, MB_UpdateMoveEffects);
SAME_AS_BOOT(MB_MoveSystemUpdate, MB_MoveSystemUpdate);
SAME_AS_BOOT(MB_SetMoveAnim, MB_SetMoveAnim);
SAME_AS_BOOT(MB_GetBestAnimSlow, MB_GetBestAnimSlow);
SAME_AS_BOOT(MB_UseLinearAnim, MB_UseLinearAnim);
SAME_AS_BOOT(MB_GetBestAnimFast, MB_GetBestAnimFast);
SAME_AS_BOOT(func_0051EE70, func_004887B0);
SAME_AS_BOOT(MB_SetMoveElevation, MB_SetMoveElevation);
SAME_AS_BOOT(MB_GetMoveElevation, MB_GetMoveElevation);
SAME_AS_BOOT(func_0051EF10, func_00488850);
SAME_AS_BOOT(MB_SetMoveDistanceThresholds, MB_SetMoveDistanceThresholds);
SAME_AS_BOOT(MB_SetMoveSpeedLimits, MB_SetMoveSpeedLimits);
SAME_AS_BOOT(MB_SetMoveAngularSpeeds, MB_SetMoveAngularSpeeds);
SAME_AS_BOOT(MB_SetMoveDamper, MB_SetMoveDamper);
SAME_AS_BOOT(MB_GetMoveDamper, MB_GetMoveDamper);
