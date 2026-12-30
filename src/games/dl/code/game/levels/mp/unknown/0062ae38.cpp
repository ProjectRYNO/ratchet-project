// Level image mp, .text piece unknown/0062ae38 at 0x0062ae38 (0x1c00 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. The build links
// boot's compiled function, or the split's assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

INCLUDE_ASM("build/levels/mp/asm/nonmatchings/unknown/0062ae38", GB_KickCB__FP21NetTypeConnectionInfoiiPv);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/unknown/0062ae38", GB_GameStateMessageCallback__FP21NetTypeConnectionInfoiiPv);
SAME_AS_BOOT(GB_NetEventMessageCallback__FP21NetTypeConnectionInfoiiPv, mode_creditsInit);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/unknown/0062ae38", GB_DebugMessageCallback__FP21NetTypeConnectionInfoiiPv);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/unknown/0062ae38", GB_SizeOnlyCB__H1i28_P21NetTypeConnectionInfoiiPv_i);
SAME_AS_BOOT(GB_SizeOnlyCB__H1i24_P21NetTypeConnectionInfoiiPv_i, func_0050EA78);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/unknown/0062ae38", GB_SizeOnlyCB__H1i1256_P21NetTypeConnectionInfoiiPv_i);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/unknown/0062ae38", GB_SizeOnlyCB__H1i32_P21NetTypeConnectionInfoiiPv_i);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/unknown/0062ae38", GB_SizeOnlyCB__H1i8_P21NetTypeConnectionInfoiiPv_i);
SAME_AS_BOOT(GB_SizeOnlyCB__H1i40_P21NetTypeConnectionInfoiiPv_i, GetId___dupe3);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/unknown/0062ae38", GB_SizeOnlyCB__H1i16_P21NetTypeConnectionInfoiiPv_i);
SAME_AS_BOOT(GB_SizeOnlyCB__H1i1_P21NetTypeConnectionInfoiiPv_i, GetId);
SAME_AS_BOOT(GB_SizeOnlyCB__H1i256_P21NetTypeConnectionInfoiiPv_i, CS_BallsType_Move);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/unknown/0062ae38", DR_InitVars__FP8tDR_VarsP4vec4i);
SAME_AS_BOOT(DR_StopPrediction__FP8tDR_Vars, DR_InitVars);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/unknown/0062ae38", DR_ForceCurrentPos__FP8tDR_VarsP4vec4);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/unknown/0062ae38", DR_UpdateLocalProxy__FP8tDR_VarsP4vec4Pi);
SAME_AS_BOOT(DR_AdjustToPredictedMotionChange__FP8tDR_VarsR4vec4i, func_00459750);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/unknown/0062ae38", DR_TrackRemotePos__FP8tDR_Vars);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/unknown/0062ae38", DR_RecomputeLocalPath__FP8tDR_VarsR4vec4ib);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/unknown/0062ae38", DR_RecomputeRemotePath__FP8tDR_VarsR4vec4i);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/unknown/0062ae38", DR_CalcAngleOfEmbrace__FR4vec4N20);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/unknown/0062ae38", DR_CalcEndVelocityAndAccel__FR4vec4N40RiN25);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/unknown/0062ae38", DR_CalcConvergePosTimeSmooth__FR4vec4RiiT0G4vec4fT0ii);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/unknown/0062ae38", DR_CalcConvergePosTimeLinear__FR4vec4RiiffT0T0T1T1);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/unknown/0062ae38", DR_CalcConvergeVelocityAndAccelSmooth__FR4vec4N40RiN25);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/unknown/0062ae38", DR_CalcConvergeVelocityLinear__FR4vec4N20RiT3);
