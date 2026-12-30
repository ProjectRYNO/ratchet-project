// Level image mp, .text piece game/mobyanim_c at 0x004faa20 (0x16b8 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. The build links
// boot's compiled function, or the split's assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

SAME_AS_BOOT(AnimEvaluate_LowLevel, AnimEvaluate_LowLevel);
SAME_AS_BOOT(AnimEvaluateBlend_LowLevel, AnimEvaluateBlend_LowLevel);
SAME_AS_BOOT(AnimEvaluate, AnimEvaluate);
SAME_AS_BOOT(AnimEvaluateResolve, AnimEvaluateResolve);
SAME_AS_BOOT(ProcessManipulators, ProcessManipulators);
SAME_AS_BOOT(MobyAllocAnimLayer, MobyAllocAnimLayer);
SAME_AS_BOOT(MobyFreeAnimLayer, MobyFreeAnimLayer);
SAME_AS_BOOT(MobyResetAnimLayerCache, MobyResetAnimLayerCache);
SAME_AS_BOOT(MobyAttachAnimLayer, MobyAttachAnimLayer);
SAME_AS_BOOT(MobyDetachAnimLayer, MobyDetachAnimLayer);
SAME_AS_BOOT(MobyTransitionAnimLayer__FP12MobyInstanceP13MobyAnimLayerP7MobySeqifi, func_00448F90);
SAME_AS_BOOT(MobyTransitionSequence, MobyTransitionSequence);
SAME_AS_BOOT(CleanupAnimLayers, CleanupAnimLayers);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/mobyanim_c", AnimLayerCacheCleanup__Fv);
SAME_AS_BOOT(GetMobyAnimJointOffset, GetMobyAnimJointOffset);
SAME_AS_BOOT(GetMobyAnimJointMat, GetMobyAnimJointMat);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/mobyanim_c", GetWorldSpaceJointMat__FP12MobyInstancei);
SAME_AS_BOOT(NewPostUpdateMobyBsphere, NewPostUpdateMobyBsphere);
SAME_AS_BOOT(ResetMobyJointCache, ResetMobyJointCache);
SAME_AS_BOOT(InitMobyJointCache, InitMobyJointCache);
SAME_AS_BOOT(RebuildMobyJointCache, RebuildMobyJointCache);
SAME_AS_BOOT(AllocJointCache, AllocJointCache);
SAME_AS_BOOT(JointCacheMarkDeleted, JointCacheMarkDeleted);
SAME_AS_BOOT(JointCacheCleanup, JointCacheCleanup);
SAME_AS_BOOT(ResetPoseCache, ResetPoseCache);
SAME_AS_BOOT(AllocPoseCacheEntry, AllocPoseCacheEntry);
SAME_AS_BOOT(FreePoseCacheEntry, FreePoseCacheEntry);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/mobyanim_c", PoseCacheCleanup__Fv);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/mobyanim_c", SetSnowTextureContext__Fv);
