// Level image mp, .text piece game/mobyutil at 0x00501030 (0x139f8 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. SHARED(name,
// shared_name) marks one that other level images have too: decompile it once, in
// code/game/levels/shared/. The build links the compiled function, or the split's
// assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

#include "mobyutil.h"

s128 MB_FindGravity(vec4 referencePos, int up) __asm__("MB_FindGravity");
s128 MB_AddGravity(vec4 referencePos, vec4 input, float magnitude) __asm__("func_0050D750");

/* Two five-entry tables cleared together with their counts. */
extern int D_245A80[5] __asm__("D_245A80");
extern int D_245A98[5] __asm__("D_245A98");
extern int D_0021E720 __asm__("D_0021E720");
extern int D_0021E724 __asm__("D_0021E724");

SAME_AS_BOOT(MB_QueueUpgradeScene, MB_QueueUpgradeScene);
SAME_AS_BOOT(MB_CheckQueuedUpgradeScene, MB_CheckQueuedUpgradeScene);
SAME_AS_BOOT(MB_AddHoloshieldGadgetXP, MB_AddHoloshieldGadgetXP);
SAME_AS_BOOT(MB_standardDeath, MB_standardDeath);
SAME_AS_BOOT(MB_BundleDamage, MB_BundleDamage);
SAME_AS_BOOT(MB_AllocateXPBundle, MB_AllocateXPBundle);
SAME_AS_BOOT(MB_SpawnBolts, MB_SpawnBolts);
SAME_AS_BOOT(MB_HandleBoltMultiplier, MB_HandleBoltMultiplier);
SHARED(MB_MobyIsBarnyardAnimal__FP12MobyInstance, MB_MobyIsBarnyardAnimal__FP12MobyInstance);
SAME_AS_BOOT(MB_snapAnim, MB_snapAnim);
SAME_AS_BOOT(MB_transAnim, MB_transAnim);
SAME_AS_BOOT(MB_transAnim___dupe2, MB_transAnim___dupe2);
SAME_AS_BOOT(func_00502248, func_0043D930);
SAME_AS_BOOT(MB_setState, MB_setState);
JUNK_ASM(func_00502298,
	"\tsb $2, 0xbe($4)\n");
SHARED(MB_setSubState__FP12MobyInstancei, MB_setSubState__FP12MobyInstancei);
SAME_AS_BOOT(Bias0, Bias0);
SAME_AS_BOOT(Bias1, Bias1);
SAME_AS_BOOT(func_005022E0, func_00473B08);
SAME_AS_BOOT(MB_CubicInterpolate, MB_CubicInterpolate);
SAME_AS_BOOT(MB_CubicInterpVec, MB_CubicInterpVec);
SAME_AS_BOOT(MB_CosineInterpolate, MB_CosineInterpolate);
SAME_AS_BOOT(MB_CosineInterpolateUnit, MB_CosineInterpolateUnit);
SHARED(func_00502490, func_00502490);
SHARED(func_00502510, func_00502510);
SHARED(func_005025B8, func_005025B8);
SHARED(func_00502678, func_00502678);
SHARED(func_00502718, func_00502718);
SHARED(func_00502790, func_00502790);
SAME_AS_BOOT(func_005028A8, func_0044A408);
SHARED(func_005028B8, func_005028B8);
SHARED(func_005029A0, func_005029A0);
SHARED(func_00502B08, func_00502B08);
SAME_AS_BOOT(MB_getJumpPeak, MB_getJumpPeak);
SAME_AS_BOOT(MB_SetOClass, MB_SetOClass);
SAME_AS_BOOT(func_00502CF8, func_00451530);
SAME_AS_BOOT(SolveQuad, SolveQuad);
SAME_AS_BOOT(GetGroundZ, GetGroundZ);
SAME_AS_BOOT(func_00502E60, func_0043D930);
SAME_AS_BOOT(GetGroundZNoWater, GetGroundZNoWater);
SAME_AS_BOOT(func_00502E98, func_0044A408);
SAME_AS_BOOT(PointInsideComplexPoly, PointInsideComplexPoly);
SAME_AS_BOOT(SegmentIntersect2D, SegmentIntersect2D);
SHARED(func_00503068, func_00503068);
SAME_AS_BOOT(func_00503178, func_00516AA8);
SHARED(func_00503188, func_00503188);
SHARED(func_005031B0, func_005031B0);
SAME_AS_BOOT(SetCollDamIn, SetCollDamIn);
SAME_AS_BOOT(func_005031F0, func_0043D930);
SAME_AS_BOOT(DamageSphereAtPos, DamageSphereAtPos);
SAME_AS_BOOT(func_00503398, func_0043D930);
SHARED(func_005033A0, func_005033A0);
SAME_AS_BOOT(CollDamageMobyDirect, CollDamageMobyDirect);
SAME_AS_BOOT(CollDamageMobyDirect___dupe2, CollDamageMobyDirect___dupe2);
SHARED(func_00503640, func_00503640);
SHARED(func_00503668, func_00503668);
SAME_AS_BOOT(CollWaterHeight, CollWaterHeight);
SAME_AS_BOOT(CollMovingSphere, CollMovingSphere);
SAME_AS_BOOT(MB_RegisterLameShadow, MB_RegisterLameShadow);
SHARED(func_00503E58, func_00503E58);
SHARED(func_00504058, func_00504058);
SAME_AS_BOOT(func_00504220, func_00438C80);
SAME_AS_BOOT(TweenColor, mode_creditsInit);
SAME_AS_BOOT(_MB_damage, _MB_damage);
SAME_AS_BOOT(func_00504290, func_00513568);
SHARED(func_00504298, func_00504298);
SAME_AS_BOOT(MB_computeLobVelocity, MB_computeLobVelocity);
SAME_AS_BOOT(MB_randPrimPoints, MB_randPrimPoints);
SAME_AS_BOOT(func_00504C90, func_00475680);
SAME_AS_BOOT(Lerp, Lerp);
SAME_AS_BOOT(Lerp___dupe2, Lerp___dupe2);
SAME_AS_BOOT(Lerp___dupe3, Lerp___dupe3);
SAME_AS_BOOT(func_00504D18, func_0044D930);
SAME_AS_BOOT(SubLerp, SubLerp);
SAME_AS_BOOT(GainDampLimit, GainDampLimit);
SAME_AS_BOOT(func_00504DA8, func_0044D930);
SAME_AS_BOOT(Delt, Delt);
SHARED(func_00504DE0, func_00504DE0);
SHARED(func_00504E28, func_00504E28);
SAME_AS_BOOT(SlideDelt, SlideDelt);
SAME_AS_BOOT(SlideDelt___dupe2, SlideDelt___dupe2);
SAME_AS_BOOT(AccelDelt, AccelDelt);
SAME_AS_BOOT(AccelDelt___dupe2, AccelDelt___dupe2);
SHARED(func_005051D8, func_005051D8);
SAME_AS_BOOT(OrganicDelt, OrganicDelt);
SAME_AS_BOOT(SubRots, SubRots);
SAME_AS_BOOT(DeltAng, DeltAng);
SAME_AS_BOOT(AccelDeltAng, AccelDeltAng);
SAME_AS_BOOT(func_005056E0, func_00448F90);
SAME_AS_BOOT(OrganicDeltAng, OrganicDeltAng);
SAME_AS_BOOT(OrganicDeltSpeed, OrganicDeltSpeed);
SHARED(MB_LimitSpeed__FfRff, MB_LimitSpeed__FfRff);
SAME_AS_BOOT(MatAdjoint, MatAdjoint);
SAME_AS_BOOT(Float_To_RGBA, Float_To_RGBA);
SAME_AS_BOOT(ReorderRGB, ReorderRGB);
SAME_AS_BOOT(func_00505D88, ReorderRGB___dupe2);
SHARED(func_00505E10, func_00505E10);
SHARED(func_00505EB0, func_00505EB0);
SAME_AS_BOOT(func_00505F58, MB_GetSuckVars);
GAME_SECTION(func_00505F90) int mbGetVarsWord18(MobyInstance *pMoby)
{
	if (pMoby == 0 || pMoby->pVar == 0 || (pMoby->modeBits & 0x20) == 0) {
		return 0;
	}
	return ((int *)pMoby->pVar)[6];
}

SAME_AS_BOOT(MB_GetMoveVars_2, MB_GetMoveVars_2);
SAME_AS_BOOT(MB_GetNavigationVars, MB_GetNavigationVars);
SAME_AS_BOOT(MB_getReactVars, MB_getReactVars);
SAME_AS_BOOT(MB_getTargetVars, MB_getTargetVars);
SAME_AS_BOOT(func_005060D8, func_00476700);
SAME_AS_BOOT(MB_MistDeathEffect, MB_MistDeathEffect);
SAME_AS_BOOT(MB_SetDefaultLights, MB_SetDefaultLights);
SAME_AS_BOOT(CollLineValidate, CollLineValidate);
SAME_AS_BOOT(DecomposeMtx4ToAng, DecomposeMtx4ToAng);
SAME_AS_BOOT(MB_GetFlashVars, MB_GetFlashVars);
SAME_AS_BOOT(MB_StartColorFlash, MB_StartColorFlash);
SAME_AS_BOOT(MB_EndColorFlash, MB_EndColorFlash);
SAME_AS_BOOT(MB_UpdateColorFlash, MB_UpdateColorFlash);
SAME_AS_BOOT(MB_handleMobyColorFlash__FP12MobyInstanceR9FlashVars, mode_creditsInit);
SAME_AS_BOOT(MB_initMobyColorFlash, MB_initMobyColorFlash);
SAME_AS_BOOT(func_00507068, func_0043D930);
SAME_AS_BOOT(MB_WrapRot, MB_WrapRot);
SHARED(MB_DyTriBounceOff__FP12MobyInstance, MB_DyTriBounceOff__FP12MobyInstance);
SAME_AS_BOOT(MB_isCrateOClass, MB_isCrateOClass);
SAME_AS_BOOT(MB_isCrate, MB_isCrate);
SAME_AS_BOOT(MB_isMorph, MB_isMorph);
SHARED(func_005071F0, func_005071F0);
SHARED(func_00507240, func_00507240);
SAME_AS_BOOT(MB_genericExplosion, MB_genericExplosion);
SAME_AS_BOOT(func_00508240, func_00549030);
SAME_AS_BOOT(MB_AddMobyToDynamicGroup, MB_AddMobyToDynamicGroup);
SAME_AS_BOOT(MB_DeleteMobyFromDynamicGroup, MB_DeleteMobyFromDynamicGroup);
SAME_AS_BOOT(func_00508338, func_0044D930);
SAME_AS_BOOT(MB_RandomizeVector, MB_RandomizeVector);
SAME_AS_BOOT(func_005083C8, MB_RandomizeVectorRange);
SAME_AS_BOOT(MB_RandomizeVectorRange, MB_RandomizeVectorRange);
SAME_AS_BOOT(MB_IsPntInCylinder, MB_IsPntInCylinder);
SAME_AS_BOOT(MB_IsPntInSphere, MB_IsPntInSphere);
SAME_AS_BOOT(func_00508680, MB_IsPntInPath);
SHARED(func_005086E0, func_005086E0);
SHARED(func_00508768, func_00508768);
// pOut = the inverse of the 3x3 matrix in pIn (rows 0x10 apart): the cofactors divided by the determinant.
// Retail's row 0 column 1 cofactor reads m[0][1] twice (a01 * a21 - a01 * a22); kept as is.
GAME_SECTION(func_005087B0) void mtx3Invert(float (*pOut)[4], float (*pIn)[4])
{
	float c00, c10, c20, inv;
	float *pRow;
	int i;

	c00 = pIn[1][1] * pIn[2][2] - pIn[1][2] * pIn[2][1];
	pOut[0][0] = c00;
	pOut[0][1] = pIn[0][1] * pIn[2][1] - pIn[0][1] * pIn[2][2];
	pOut[0][2] = pIn[0][1] * pIn[1][2] - pIn[0][2] * pIn[1][1];
	c10 = pIn[1][2] * pIn[2][0] - pIn[1][0] * pIn[2][2];
	pOut[1][0] = c10;
	pOut[1][1] = pIn[0][0] * pIn[2][2] - pIn[0][2] * pIn[2][0];
	pOut[1][2] = pIn[0][2] * pIn[1][0] - pIn[0][0] * pIn[1][2];
	c20 = pIn[1][0] * pIn[2][1] - pIn[1][1] * pIn[2][0];
	pOut[2][0] = c20;
	pOut[2][1] = pIn[0][1] * pIn[2][0] - pIn[0][0] * pIn[2][1];
	pOut[2][2] = pIn[0][0] * pIn[1][1] - pIn[0][1] * pIn[1][0];
	inv = 1.0f / (pIn[0][0] * c00 + pIn[0][1] * c10 + pIn[0][2] * c20);
	pRow = pOut[0];
	for (i = 2; i >= 0; i--) {
		pRow[0] *= inv;
		pRow[1] *= inv;
		pRow[2] *= inv;
		pRow += 4;
	}
}

SAME_AS_BOOT(MB_SlerpVectors, MB_SlerpVectors);
SAME_AS_BOOT(func_00508970, func_00477FB8);
SAME_AS_BOOT(MB_getTrackVars, MB_getTrackVars);
SAME_AS_BOOT(MB_TrackMoby_OneFrame, MB_TrackMoby_OneFrame);
SHARED(func_00508F20, func_00508F20);
SAME_AS_BOOT(func_00509290, MB_TrackMoby_OneFrame_Vel);
SHARED(func_00509610, func_00509610);
SHARED(func_005099A0, func_005099A0);
SHARED(func_00509D90, func_00509D90);
SHARED(func_0050A0F8, func_0050A0F8);
SAME_AS_BOOT(MB_GadgetDamageIndex, MB_GadgetDamageIndex);
SAME_AS_BOOT(MB_MP_GadgetDamageIndex, MB_MP_GadgetDamageIndex);
SAME_AS_BOOT(SetNtscPalTiming, SetNtscPalTiming);
SAME_AS_BOOT(func_0050A628, func_00478E20);
SAME_AS_BOOT(MB_compressVector, MB_compressVector);
SAME_AS_BOOT(MB_decompressVector, MB_decompressVector);
SHARED(func_0050A7E0, func_0050A7E0);
SHARED(func_0050A858, func_0050A858);
SHARED(func_0050A8D8, func_0050A8D8);
SHARED(func_0050A930, func_0050A930);
SAME_AS_BOOT(MB_MayaFrameTrigger, MB_MayaFrameTrigger);
SAME_AS_BOOT(func_0050A9F8, func_00549030);
SHARED(func_0050AA00, func_0050AA00);
SAME_AS_BOOT(CreateMotionBlur, CreateMotionBlur);
SAME_AS_BOOT(AddMotionBlurElem, AddMotionBlurElem);
SAME_AS_BOOT(UpdateMotionBlur, UpdateMotionBlur);
SAME_AS_BOOT(DeleteMotionBlur, DeleteMotionBlur);
SAME_AS_BOOT(func_0050B1A0, func_00479570);
SHARED(func_0050B1B0, func_0050B1B0);
SAME_AS_BOOT(func_0050B1F8, MB_SetAmbientLights);
SHARED(func_0050B228, func_0050B228);
SAME_AS_BOOT(func_0050B548, func_00438C80);
SAME_AS_BOOT(MB_BobMotion, MB_BobMotion);
SAME_AS_BOOT(MB_BobMotion___dupe2, MB_BobMotion___dupe2);
SAME_AS_BOOT(func_0050B650, func_00448F90);
SAME_AS_BOOT(MB_SwingMotion, MB_SwingMotion);
SAME_AS_BOOT(func_0050B720, func_00479790);
SAME_AS_BOOT(MB_AddVectorSphere, MB_AddVectorSphere);
SAME_AS_BOOT(func_0050B7A8, func_00452A90);
SAME_AS_BOOT(MB_AttachMobyToJoint, MB_AttachMobyToJoint);
SAME_AS_BOOT(MB_ComputeTargetScore, MB_ComputeTargetScore);
SAME_AS_BOOT(MB_getTarget, MB_getTarget);
SAME_AS_BOOT(func_0050BCB8, MB_autoTarget3D);
SHARED(func_0050C9B8, func_0050C9B8);
SHARED(func_0050D2C0, func_0050D2C0);
SHARED(func_0050D2D0, func_0050D2D0);
SAME_AS_BOOT(MB_GetLocalSpaceVector, MB_GetLocalSpaceVector);
SAME_AS_BOOT(MB_GetWorldSpaceVector, MB_GetWorldSpaceVector);
SAME_AS_BOOT(func_0050D400, func_0047AB20);
SAME_AS_BOOT(MB_scaleRelativeXY, MB_scaleRelativeXY);
SHARED(MB_scaleRelativeZ__FP12MobyInstanceG4vec4fP4mtx4, MB_scaleRelativeZ__FP12MobyInstanceG4vec4fP4mtx4);
SAME_AS_BOOT(MB_relativeXYComponent, MB_relativeXYComponent);
SAME_AS_BOOT(func_0050D568, func_00438C80);
SAME_AS_BOOT(MB_FindGravity_CageMatch, MB_FindGravity_CageMatch);
SAME_AS_BOOT(MB_FindGravity, MB_FindGravity);
GAME_SECTION(func_0050D728) s128 mbFindGravityAt(MobyInstance *pMoby, int up)
{
	return MB_FindGravity(pMoby->pos, up);
}

SAME_AS_BOOT(func_0050D748, func_00438C80);
SAME_AS_BOOT(func_0050D750, MB_AddGravity);
GAME_SECTION(func_0050D808) s128 mbAddGravityAt(MobyInstance *pMoby, vec4 input, float magnitude)
{
	return MB_AddGravity(pMoby->pos, input, magnitude);
}

SHARED(func_0050D828, func_0050D828);
SAME_AS_BOOT(MB_SphericalHeight, MB_SphericalHeight);
SAME_AS_BOOT(MB_AlignWithGravity, MB_AlignWithGravity);
SAME_AS_BOOT(MB_AlignWithNormal, MB_AlignWithNormal);
JUNK_ASM(func_0050DCC8,
	"\taddiu $29, $29, 0x40\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x70\n");
SHARED(func_0050DCD8, func_0050DCD8);
SAME_AS_BOOT(func_0050DE18, func_0043D930);
SAME_AS_BOOT(MB_DrawGlowFX, MB_DrawGlowFX);
SHARED(func_0050DFE0, func_0050DFE0);
SAME_AS_BOOT(func_0050E220, func_004E2278);
SHARED(func_0050E230, func_0050E230);
SHARED(func_0050E2B0, func_0050E2B0);
JUNK_ASM(func_0050E2E8,
	"\taddiu $29, $29, 0x20\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x20\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x70\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x1c0\n");
SAME_AS_BOOT(MB_BlowCorn, MB_BlowCorn);
SAME_AS_BOOT(MB_BlowFlamingCorn, MB_BlowFlamingCorn);
SHARED(func_0050E7E0, func_0050E7E0);
SAME_AS_BOOT(func_0050E858, MB_SetTmode);
JUNK_ASM(func_0050E9D8,
	"\tsw $0, 0x8($4)\n");
SHARED(func_0050E9E0, func_0050E9E0);
SHARED(func_0050EAA8, func_0050EAA8);
SHARED(func_0050EB28, func_0050EB28);
SHARED(func_0050EF68, func_0050EF68);
SAME_AS_BOOT(MB_SpawnInit, MB_SpawnInit);
SAME_AS_BOOT(func_0050F000, func_0044A408);
SHARED(func_0050F008, func_0050F008);
SHARED(func_0050F058, func_0050F058);
SHARED(func_0050F190, func_0050F190);
SAME_AS_BOOT(MB_IsPntInArea, MB_IsPntInArea);
SAME_AS_BOOT(MB_GetBogeyVars, MB_GetBogeyVars);
SAME_AS_BOOT(MB_GetBogeyType, MB_GetBogeyType);
SAME_AS_BOOT(MB_SetBogeyType__FP12MobyInstancei, MB_SetBogeyType);
SHARED(MB_ValidateBogey__FP12MobyInstanceP9BogeyVarsT0b, MB_ValidateBogey__FP12MobyInstanceP9BogeyVarsT0b);
SHARED(MB_UpdateAccum__FP9BogeyVarsP12MobyInstanceiG4vec4i, MB_UpdateAccum__FP9BogeyVarsP12MobyInstanceiG4vec4i);
SHARED(MB_UpdateBogey__FP12MobyInstance, MB_UpdateBogey__FP12MobyInstance);
SHARED(MB_GetBogeyLOSAccum__FP12MobyInstanceT0, MB_GetBogeyLOSAccum__FP12MobyInstanceT0);
SHARED(MB_SetBogeyTarget__FP12MobyInstanceP9BogeyVarsi, MB_SetBogeyTarget__FP12MobyInstanceP9BogeyVarsi);
SHARED(MB_ClearBogeyTarget__FP12MobyInstance, MB_ClearBogeyTarget__FP12MobyInstance);
SHARED(MB_ForceAllAware__FP12MobyInstancei, MB_ForceAllAware__FP12MobyInstancei);
SHARED(MB_ClearBogeySystem__FP12MobyInstance, MB_ClearBogeySystem__FP12MobyInstance);
SHARED(MB_GetFirstTarget__FP12MobyInstance, MB_GetFirstTarget__FP12MobyInstance);
SHARED(MB_CheckShotClear__FP12MobyInstanceG4vec4ff, MB_CheckShotClear__FP12MobyInstanceG4vec4ff);
SHARED(MB_LockBogey__FP12MobyInstance, MB_LockBogey__FP12MobyInstance);
SAME_AS_BOOT(MB_UnlockBogey, MB_UnlockBogey);
SHARED(func_00510A00, func_00510A00);
SHARED(func_00510A68, func_00510A68);
SHARED(func_00510AE0, func_00510AE0);
SHARED(func_00510C78, func_00510C78);
SHARED(func_00510E38, func_00510E38);
SHARED(func_00510E48, func_00510E48);
GAME_SECTION(func_00510E88) void mbClearTableA(void)
{
	int i;

	for (i = 4; i >= 0; i--) {
		D_245A80[i] = 0;
	}
	D_0021E720 = 0;
}

GAME_SECTION(func_00510EB8) void mbClearTableB(void)
{
	int i;

	for (i = 4; i >= 0; i--) {
		D_245A98[i] = 0;
	}
	D_0021E724 = 0;
}

SHARED(func_00510EE8, func_00510EE8);
SHARED(func_00510F80, func_00510F80);
SHARED(func_00510FB0, func_00510FB0);
SHARED(func_00511068, func_00511068);
SAME_AS_BOOT(MB_FastBsphereCheck, MB_FastBsphereCheck);
SAME_AS_BOOT(MB_PlaySoundsInSeq, MB_PlaySoundsInSeq);
SAME_AS_BOOT(MB_GetCommandVars, MB_GetCommandVars);
SHARED(MB_InitCommandVars__FP12MobyInstance12CommandTypesbT2Pv, MB_InitCommandVars__FP12MobyInstance12CommandTypesbT2Pv);
SAME_AS_BOOT(MB_ReinitializeCommandCache__Fv, Global_ClearSaveErrorInSpaceTransition);
SAME_AS_BOOT(MB_InitializeCommandCache, MB_InitializeCommandCache);
SAME_AS_BOOT(MB_DrawDestroyIcon, MB_DrawDestroyIcon);
SAME_AS_BOOT(MB_FindVisibleContextCommand, MB_FindVisibleContextCommand);
SAME_AS_BOOT(MB_GetCommandName, MB_GetCommandName);
SHARED(func_005121E8, func_005121E8);
SHARED(func_00512220, func_00512220);
SAME_AS_BOOT(func_00512308, func_00438C80);
SAME_AS_BOOT(MB_IssueCommand, MB_IssueCommand);
SAME_AS_BOOT(MB_IssueCommand___dupe2, MB_IssueCommand___dupe2);
SAME_AS_BOOT(func_005126D8, func_0047D240);
SAME_AS_BOOT(Bot_GetAbilityDef, Bot_GetAbilityDef);
SAME_AS_BOOT(Bot_HasAbility, Bot_HasAbility);
SAME_AS_BOOT(Bot_HasCommandAbility, Bot_HasCommandAbility);
SAME_AS_BOOT(Bot_GrantAbility, Bot_GrantAbility);
SAME_AS_BOOT(Bot_GrantPaintjob, Bot_GrantPaintjob);
SAME_AS_BOOT(Bot_HasPaintjob, Bot_HasPaintjob);
SAME_AS_BOOT(Bot_GetCurrentPaintjob, Bot_GetCurrentPaintjob);
SAME_AS_BOOT(Bot_GrantHead, Bot_GrantHead);
SAME_AS_BOOT(Bot_HasHead, Bot_HasHead);
SAME_AS_BOOT(Bot_GetCurrentHead, Bot_GetCurrentHead);
SAME_AS_BOOT(Bot_GetGlobalComm, Bot_GetGlobalComm);
SAME_AS_BOOT(Bot_ResetGlobalComm, Bot_ResetGlobalComm);
SAME_AS_BOOT(func_00512B40, func_0047D6A8);
SAME_AS_BOOT(MB_GetShadowSurface, MB_GetShadowSurface);
SHARED(MB_GetRandomShadowPoint__FP12MobyInstancei, MB_GetRandomShadowPoint__FP12MobyInstancei);
SAME_AS_BOOT(MB_GetRandomShadowPoints, MB_GetRandomShadowPoints);
SAME_AS_BOOT(MB_GetRandomShadowSurfacePoint, MB_GetRandomShadowSurfacePoint);
SAME_AS_BOOT(MB_GetRandomShadowSurfacePoints, MB_GetRandomShadowSurfacePoints);
SAME_AS_BOOT(func_005145D8, mode_creditsInit);
SAME_AS_BOOT(func_005145F8, func_00438C80);
SAME_AS_BOOT(MB_HeroOnlyCollOff, InitForCheats);
SAME_AS_BOOT(MB_HeroOnlyCollOn, InitForCheats);
SAME_AS_BOOT(MB_SetMobyTeamTex, MB_SetMobyTeamTex);
SHARED(MB_CopyMobyTeamTex__FP12MobyInstanceT0, MB_CopyMobyTeamTex__FP12MobyInstanceT0);
SAME_AS_BOOT(func_005146A0, func_0047EBB0);
SAME_AS_BOOT(MB_SelectRespawnNode, MB_SelectRespawnNode);
SAME_AS_BOOT(MB_ValidateRespawnNode, MB_ValidateRespawnNode);
SAME_AS_BOOT(MB_NumValidRespawnNodes, MB_NumValidRespawnNodes);
SAME_AS_BOOT(MB_GhostMe, MB_GhostMe);
SAME_AS_BOOT(MB_Level99ColorTimeBased, MB_Level99ColorTimeBased);
SAME_AS_BOOT(MB_GetXPBundle, MB_GetXPBundle);
SAME_AS_BOOT(func_00514998, func_0047EEA8);
