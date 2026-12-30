// Level image mp, .text piece game/fpsmode at 0x004db408 (0x25c8 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. The build links
// boot's compiled function, or the split's assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

SAME_AS_BOOT(FPSCam_Init, FPSCam_Init);
SAME_AS_BOOT(FPSCam_Reset, FPSCam_Reset);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/fpsmode", FPSCam_EnterMatrixMode__FR10FpsCamVars);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/fpsmode", FPSCam_ExitMatrixMode__FR10FpsCamVars);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/fpsmode", FPSCam_GetCameraFov__FR10FpsCamVars);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/fpsmode", HasPlayerLOS__FR10FpsCamVarsP12MobyInstance);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/fpsmode", FPSCam_Update__FR10FpsCamVarsP3PADR4vec4N22ifb);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/fpsmode", FPSCam_IsTurningTowardsTarget__FR10FpsCamVarsf);
SAME_AS_BOOT(FPSCam_HandleExtension__FR10FpsCamVarsG4vec4T1, FPSCam_HandleExtension);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/fpsmode", FPS_IsValidTarget__FP10FpsCamVarsP12MobyInstance);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/fpsmode", FPSCam_FindTargets__FR10FpsCamVarsb);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/fpsmode", FPSCam_SetDrivenCam__FR10FpsCamVarsi);
