// Level image mp, .text piece unknown/0062ae38 at 0x0062ae38 (0x1c00 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. SHARED(name,
// shared_name) marks one that other level images have too: decompile it once, in
// code/game/levels/shared/. The build links the compiled function, or the split's
// assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

struct NetTypeConnectionInfo;
struct tDR_Vars;
struct vec4;

int DR_InitVars(tDR_Vars *drVars, vec4 *posInit, int timeInit);

SHARED(GB_KickCB__FP21NetTypeConnectionInfoiiPv, GB_KickCB__FP21NetTypeConnectionInfoiiPv);
SHARED(GB_GameStateMessageCallback__FP21NetTypeConnectionInfoiiPv, GB_GameStateMessageCallback__FP21NetTypeConnectionInfoiiPv);
SAME_AS_BOOT(GB_NetEventMessageCallback__FP21NetTypeConnectionInfoiiPv, mode_creditsInit);
GAME_SECTION(GB_DebugMessageCallback__FP21NetTypeConnectionInfoiiPv) int GB_DebugMessageCallback(NetTypeConnectionInfo *pConnInfo, int msgType, int length, void *pData)
{
	return 0x100;
}

SHARED(GB_SizeOnlyCB__H1i28_P21NetTypeConnectionInfoiiPv_i, GB_SizeOnlyCB__H1i28_P21NetTypeConnectionInfoiiPv_i);
SAME_AS_BOOT(GB_SizeOnlyCB__H1i24_P21NetTypeConnectionInfoiiPv_i, func_0050EA78);
SHARED(GB_SizeOnlyCB__H1i1256_P21NetTypeConnectionInfoiiPv_i, GB_SizeOnlyCB__H1i1256_P21NetTypeConnectionInfoiiPv_i);
SHARED(GB_SizeOnlyCB__H1i32_P21NetTypeConnectionInfoiiPv_i, GB_SizeOnlyCB__H1i32_P21NetTypeConnectionInfoiiPv_i);
SHARED(GB_SizeOnlyCB__H1i8_P21NetTypeConnectionInfoiiPv_i, GB_SizeOnlyCB__H1i8_P21NetTypeConnectionInfoiiPv_i);
SAME_AS_BOOT(GB_SizeOnlyCB__H1i40_P21NetTypeConnectionInfoiiPv_i, GetId___dupe3);
SHARED(GB_SizeOnlyCB__H1i16_P21NetTypeConnectionInfoiiPv_i, GB_SizeOnlyCB__H1i16_P21NetTypeConnectionInfoiiPv_i);
SAME_AS_BOOT(GB_SizeOnlyCB__H1i1_P21NetTypeConnectionInfoiiPv_i, GetId);
SAME_AS_BOOT(GB_SizeOnlyCB__H1i256_P21NetTypeConnectionInfoiiPv_i, CS_BallsType_Move);
/* The multiplayer image's copy is a stub: it only returns 0x100. */
GAME_SECTION(DR_InitVars__FP8tDR_VarsP4vec4i) int DR_InitVars(tDR_Vars *drVars, vec4 *posInit, int timeInit)
{
	return 0x100;
}

SAME_AS_BOOT(DR_StopPrediction__FP8tDR_Vars, DR_InitVars);
SHARED(func_0062B100, func_0062B100);
SHARED(DR_UpdateLocalProxy__FP8tDR_VarsP4vec4Pi, DR_UpdateLocalProxy__FP8tDR_VarsP4vec4Pi);
SAME_AS_BOOT(func_0062B970, func_00459750);
SHARED(DR_TrackRemotePos__FP8tDR_Vars, DR_TrackRemotePos__FP8tDR_Vars);
SHARED(DR_RecomputeLocalPath__FP8tDR_VarsR4vec4ib, DR_RecomputeLocalPath__FP8tDR_VarsR4vec4ib);
SHARED(DR_RecomputeRemotePath__FP8tDR_VarsR4vec4i, DR_RecomputeRemotePath__FP8tDR_VarsR4vec4i);
SHARED(DR_CalcAngleOfEmbrace__FR4vec4N20, DR_CalcAngleOfEmbrace__FR4vec4N20);
SHARED(DR_CalcEndVelocityAndAccel__FR4vec4N40RiN25, DR_CalcEndVelocityAndAccel__FR4vec4N40RiN25);
SHARED(DR_CalcConvergePosTimeSmooth__FR4vec4RiiT0G4vec4fT0ii, DR_CalcConvergePosTimeSmooth__FR4vec4RiiT0G4vec4fT0ii);
SHARED(DR_CalcConvergePosTimeLinear__FR4vec4RiiffT0T0T1T1, DR_CalcConvergePosTimeLinear__FR4vec4RiiffT0T0T1T1);
SHARED(DR_CalcConvergeVelocityAndAccelSmooth__FR4vec4N40RiN25, DR_CalcConvergeVelocityAndAccelSmooth__FR4vec4N40RiN25);
SHARED(DR_CalcConvergeVelocityLinear__FR4vec4N20RiT3, DR_CalcConvergeVelocityLinear__FR4vec4N20RiT3);
