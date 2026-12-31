// Shared level code, .text piece unknown/0062ae38.
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Shared level code". Each function here is in two or more level images (and not in
// boot); their level sources list it as SHARED(name, shared_name). Decompile it here,
// once: every image links the compiled function. INCLUDE_ASM points at the split of the
// first image that has it (mp, then 00, 01, ...); a trailing comment names the .s file
// when the shared name was qualified. Write C with GAME_SECTION and the shared name, exact
// to the letter, and check it with that image's level-check, then every image that lists it.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

INCLUDE_ASM("build/levels/mp/asm/nonmatchings/unknown/0062ae38", GB_KickCB__FP21NetTypeConnectionInfoiiPv);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/unknown/0062ae38", GB_GameStateMessageCallback__FP21NetTypeConnectionInfoiiPv);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/unknown/0062ae38", GB_SizeOnlyCB__H1i28_P21NetTypeConnectionInfoiiPv_i);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/unknown/0062ae38", GB_SizeOnlyCB__H1i1256_P21NetTypeConnectionInfoiiPv_i);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/unknown/0062ae38", GB_SizeOnlyCB__H1i32_P21NetTypeConnectionInfoiiPv_i);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/unknown/0062ae38", GB_SizeOnlyCB__H1i8_P21NetTypeConnectionInfoiiPv_i);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/unknown/0062ae38", GB_SizeOnlyCB__H1i16_P21NetTypeConnectionInfoiiPv_i);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/unknown/0062ae38", func_0062B100);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/unknown/0062ae38", DR_UpdateLocalProxy__FP8tDR_VarsP4vec4Pi);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/unknown/0062ae38", DR_TrackRemotePos__FP8tDR_Vars);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/unknown/0062ae38", DR_RecomputeLocalPath__FP8tDR_VarsR4vec4ib);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/unknown/0062ae38", DR_RecomputeRemotePath__FP8tDR_VarsR4vec4i);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/unknown/0062ae38", DR_CalcAngleOfEmbrace__FR4vec4N20);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/unknown/0062ae38", DR_CalcEndVelocityAndAccel__FR4vec4N40RiN25);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/unknown/0062ae38", DR_CalcConvergePosTimeSmooth__FR4vec4RiiT0G4vec4fT0ii);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/unknown/0062ae38", DR_CalcConvergePosTimeLinear__FR4vec4RiiffT0T0T1T1);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/unknown/0062ae38", DR_CalcConvergeVelocityAndAccelSmooth__FR4vec4N40RiN25);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/unknown/0062ae38", DR_CalcConvergeVelocityLinear__FR4vec4N20RiT3);
