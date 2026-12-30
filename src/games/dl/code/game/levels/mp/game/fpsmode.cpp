// Level image mp, .text piece game/fpsmode at 0x004db408 (0x25c8 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. SHARED(name,
// shared_name) marks one that other level images have too: decompile it once, in
// code/game/levels/shared/. The build links the compiled function, or the split's
// assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

SAME_AS_BOOT(FPSCam_Init, FPSCam_Init);
SAME_AS_BOOT(FPSCam_Reset, FPSCam_Reset);
SHARED(FPSCam_EnterMatrixMode__FR10FpsCamVars, FPSCam_EnterMatrixMode__FR10FpsCamVars);
SHARED(FPSCam_ExitMatrixMode__FR10FpsCamVars, FPSCam_ExitMatrixMode__FR10FpsCamVars);
SHARED(FPSCam_GetCameraFov__FR10FpsCamVars, FPSCam_GetCameraFov__FR10FpsCamVars);
SHARED(HasPlayerLOS__FR10FpsCamVarsP12MobyInstance, HasPlayerLOS__FR10FpsCamVarsP12MobyInstance);
SHARED(FPSCam_Update__FR10FpsCamVarsP3PADR4vec4N22ifb, FPSCam_Update__FR10FpsCamVarsP3PADR4vec4N22ifb);
SHARED(FPSCam_IsTurningTowardsTarget__FR10FpsCamVarsf, FPSCam_IsTurningTowardsTarget__FR10FpsCamVarsf);
SAME_AS_BOOT(FPSCam_HandleExtension__FR10FpsCamVarsG4vec4T1, FPSCam_HandleExtension);
SHARED(FPS_IsValidTarget__FP10FpsCamVarsP12MobyInstance, FPS_IsValidTarget__FP10FpsCamVarsP12MobyInstance);
SHARED(FPSCam_FindTargets__FR10FpsCamVarsb, FPSCam_FindTargets__FR10FpsCamVarsb);
SHARED(FPSCam_SetDrivenCam__FR10FpsCamVarsi, FPSCam_SetDrivenCam__FR10FpsCamVarsi);
