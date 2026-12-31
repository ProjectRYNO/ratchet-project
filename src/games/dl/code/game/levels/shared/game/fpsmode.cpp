// Shared level code, .text piece game/fpsmode.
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

INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/fpsmode", FPSCam_EnterMatrixMode__FR10FpsCamVars);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/fpsmode", FPSCam_ExitMatrixMode__FR10FpsCamVars);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/fpsmode", FPSCam_GetCameraFov__FR10FpsCamVars);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/fpsmode", HasPlayerLOS__FR10FpsCamVarsP12MobyInstance);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/fpsmode", FPSCam_Update__FR10FpsCamVarsP3PADR4vec4N22ifb);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/fpsmode", FPSCam_IsTurningTowardsTarget__FR10FpsCamVarsf);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/fpsmode", FPS_IsValidTarget__FP10FpsCamVarsP12MobyInstance);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/fpsmode", FPSCam_FindTargets__FR10FpsCamVarsb);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/fpsmode", FPSCam_SetDrivenCam__FR10FpsCamVarsi);
