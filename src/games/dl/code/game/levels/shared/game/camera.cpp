// Shared level code, .text piece game/camera.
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

INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/camera", func_004AED40);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/camera", RegisterCamPostUpdFunc__FiPv);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/camera", func_004AF228);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/camera", Camera_CollOff__Fi);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/camera", Camera_CollOn__Fi);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/camera", func_004B1DC0);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/camera", Camera_GetTypeIndex__Fi);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/camera", func_004B25E0);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/camera", func_004B2920);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/camera", func_004B29C0);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/camera", func_004B2AA0);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/camera", func_004B2C90);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/camera", func_004B2CA0);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/camera", func_004B2FC8);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/camera", func_004B36D0);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/camera", func_004B37C0);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/camera", func_004B39E0);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/camera", func_004B3B50);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/camera", Camera_IsInCutsceneAny__Fv);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/camera", Camera_IsInCutscene__Fi);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/camera", func_004B41B0);
INCLUDE_ASM("build/levels/00/asm/nonmatchings/game/camera", func_00_005A0308); // func_005A0308.s
