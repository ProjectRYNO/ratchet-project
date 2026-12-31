// Shared level code, .text piece game/posteffects.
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

INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/posteffects", func_005AC200);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/posteffects", func_005AC6E0);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/posteffects", func_005ADE00);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/posteffects", func_005AE0B0);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/posteffects", func_005AE350);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/posteffects", func_005AE600);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/posteffects", func_005AED20);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/posteffects", func_005AF0A8);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/posteffects", func_005AF418);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/posteffects", func_005AF5D8);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/posteffects", func_005AFF38);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/posteffects", PostEffects_SandStorm_UpdateCameraMoveNRot__FG4vec4R4mtx3);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/posteffects", PostEffects_SandStorm_UpdateWind__Fv);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/posteffects", PostEffects_SandStorm_UpdateTextureScroll__Fv);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/posteffects", PostEffects_SandStorm_Init_Apply2__Fv);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/posteffects", PostEffects_SandStorm_CalcViewFrustumPlanes__Fv);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/posteffects", PostEffects_SandStorm_PunchOutZForDoorways__Fv);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/posteffects", PostEffects_SandStorm_Create__Fv);
