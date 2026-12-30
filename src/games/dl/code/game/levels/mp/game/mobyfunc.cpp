// Level image mp, .text piece game/mobyfunc at 0x004f7200 (0x2930 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. The build links
// boot's compiled function, or the split's assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

SAME_AS_BOOT(CreateMoby, CreateMoby);
SAME_AS_BOOT(InitMobyInstance, InitMobyInstance);
SAME_AS_BOOT(DeleteMoby, DeleteMoby);
SAME_AS_BOOT(SetupMobyVars, SetupMobyVars);
SAME_AS_BOOT(MobyPlayDesiredSound, MobyPlayDesiredSound);
SAME_AS_BOOT(MobyMayaFrame, MobyMayaFrame);
SAME_AS_BOOT(SetMobyCollPill, SetMobyCollPill);
SAME_AS_BOOT(GetMobyBangleStats, GetMobyBangleStats);
SAME_AS_BOOT(GetMobyBangleVolume, GetMobyBangleVolume);
SAME_AS_BOOT(MobyCornExists, MobyCornExists);
SAME_AS_BOOT(GetMobyCornVerts, GetMobyCornVerts);
SAME_AS_BOOT(GetMobyShadowVolumes, GetMobyShadowVolumes);
SAME_AS_BOOT(GetMobyShadowVolumesAndJoints, GetMobyShadowVolumesAndJoints);
SAME_AS_BOOT(AttachManipulator, AttachManipulator);
SAME_AS_BOOT(DetachManipulator, DetachManipulator);
SAME_AS_BOOT(GetMobyJointMatrix, GetMobyJointMatrix);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/mobyfunc", GetMobyJointMatrixMoby__FP12MobyInstanceiR4mtx4);
SAME_AS_BOOT(GetMobyJointWorld, GetMobyJointWorld);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/mobyfunc", GetMobyJointMoby__FP12MobyInstanceiR4vec4);
SAME_AS_BOOT(GetMobyJointLocs, GetMobyJointLocs);
SAME_AS_BOOT(GetMobyJointMats__FP12MobyInstanceiPiP4mtx4, func_0044DD98);
SAME_AS_BOOT(DmaMobyTextures, DmaMobyTextures);
SAME_AS_BOOT(PatchMobyGifs, PatchMobyGifs);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/mobyfunc", UpdateMobyShadowVecs__Fv);
SAME_AS_BOOT(ProcessMobyShadows, ProcessMobyShadows);
SAME_AS_BOOT(ProcessMobyTeamTexs, ProcessMobyTeamTexs);
SAME_AS_BOOT(ProcessMobyAnimData, ProcessMobyAnimData);
SAME_AS_BOOT(InitMobyClassDists, InitMobyClassDists);
SAME_AS_BOOT(StashMobyClassDists, StashMobyClassDists);
SAME_AS_BOOT(RestoreMobyClassDists, RestoreMobyClassDists);
SAME_AS_BOOT(DrawMobysSetup, DrawMobysSetup);
SAME_AS_BOOT(DrawMobyList, DrawMobyList);
SAME_AS_BOOT(DrawMobysCleanup, DrawMobysCleanup);
SAME_AS_BOOT(DrawMobys, DrawMobys);
SAME_AS_BOOT(MobyGetInterface, MobyGetInterface);
SAME_AS_BOOT(MobyGetInterface___dupe2, MobyGetInterface___dupe2);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/mobyfunc", func_004F8EF0);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/mobyfunc", func_004F8F40);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/mobyfunc", func_004F9070);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/mobyfunc", func_004F9078);
SAME_AS_BOOT(MobyDynamicGroup_RemoveMoby, MobyDynamicGroup_RemoveMoby);
SAME_AS_BOOT(func_004F9258, func_0046D588);
SAME_AS_BOOT(MobyDynamicGroup_IsDynamicGroup, MobyDynamicGroup_IsDynamicGroup);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/mobyfunc", MobySpawnPool_Init__Fv);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/mobyfunc", MobySpawnPool_Add__FP12MobyInstance);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/mobyfunc", MobySpawnPool_Grab__Fi);
SAME_AS_BOOT(CollSphereFail, InitForCheats);
SAME_AS_BOOT(CountMobyGridUsage, CountMobyGridUsage);
SAME_AS_BOOT(ValidateMobyGrids, ValidateMobyGrids);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/mobyfunc", setVisibility_Default__FP12MobyInstancei);
SAME_AS_BOOT(Moby2dReset, Moby2dReset);
SAME_AS_BOOT(Moby2dSetWindow, Moby2dSetWindow);
SAME_AS_BOOT(Moby2dCreate, Moby2dCreate);
SAME_AS_BOOT(Moby2dDelete, Moby2dDelete);
SAME_AS_BOOT(Moby2dGetPtr, Moby2dGetPtr);
SAME_AS_BOOT(Moby2dDraw, Moby2dDraw);
SAME_AS_BOOT(SetMobyLightDefault, SetMobyLightDefault);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/mobyfunc", func_004F9A30);
