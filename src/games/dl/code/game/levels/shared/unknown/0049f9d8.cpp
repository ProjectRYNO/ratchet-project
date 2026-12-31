// Shared level code, .text piece unknown/0049f9d8.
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

INCLUDE_ASM("build/levels/mp/asm/nonmatchings/unknown/0049f9d8", func_0049F9D8);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/unknown/0049f9d8", func_0049FA40);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/unknown/0049f9d8", func_0049FAB8);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/unknown/0049f9d8", func_0049FB38);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/unknown/0049f9d8", func_004A0010);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/unknown/0049f9d8", InitCamera_5__FP9UpdateCam);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/unknown/0049f9d8", UpdateMobyDrivenCam__FP9UpdateCam);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/unknown/0049f9d8", UpdateCamera_5__FP9UpdateCam);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/unknown/0049f9d8", InitCamera_7__FP9UpdateCam);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/unknown/0049f9d8", func_004A0D90);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/unknown/0049f9d8", func_004A12C8);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/unknown/0049f9d8", func_004A1680);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/unknown/0049f9d8", func_004A16C8);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/unknown/0049f9d8", func_004A1750);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/unknown/0049f9d8", func_004A17A8);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/unknown/0049f9d8", UpdateCamera_7__FP9UpdateCam);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/unknown/0049f9d8", ExitCamera_7__FP9UpdateCam);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/unknown/0049f9d8", InitCamera_19__FP9UpdateCam);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/unknown/0049f9d8", UpdateCamera_19__FP9UpdateCam);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/unknown/0049f9d8", func_004A2D08);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/unknown/0049f9d8", func_004A3210);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/unknown/0049f9d8", func_004A3240);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/unknown/0049f9d8", func_004A3278);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/unknown/0049f9d8", func_004A33F0);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/unknown/0049f9d8", func_004A3448);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/unknown/0049f9d8", func_004A34C8);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/unknown/0049f9d8", func_004A3550);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/unknown/0049f9d8", func_004A3600);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/unknown/0049f9d8", ActivateCamera_19__FP9UpdateCamT0);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/unknown/0049f9d8", ActivateCamera_32__FP9UpdateCamT0);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/unknown/0049f9d8", InitCamera_32__FP9UpdateCam);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/unknown/0049f9d8", UpdateCamera_32__FP9UpdateCam);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/unknown/0049f9d8", ExitCamera_32__FP9UpdateCam);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/unknown/0049f9d8", func_004A3B18);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/unknown/0049f9d8", InitCamera_29__FP9UpdateCam);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/unknown/0049f9d8", func_004A4000);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/unknown/0049f9d8", func_004A47A0);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/unknown/0049f9d8", ActivateCamera_29__FP9UpdateCamT0);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/unknown/0049f9d8", ExitCamera_29__FP9UpdateCam);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/unknown/0049f9d8", func_004A4D70);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/unknown/0049f9d8", func_004A4F38);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/unknown/0049f9d8", sndvtbl_Update_2);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/unknown/0049f9d8", func_004A5710);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/unknown/0049f9d8", func_004A5938);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/unknown/0049f9d8", func_004A5CA8);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/unknown/0049f9d8", func_004A5D88);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/unknown/0049f9d8", func_004A5E90);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/unknown/0049f9d8", func_004A6230);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/unknown/0049f9d8", func_004A62D8);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/unknown/0049f9d8", func_004A6790);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/unknown/0049f9d8", func_004A6FF0);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/unknown/0049f9d8", func_004A71A0);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/unknown/0049f9d8", func_004A77E0);
