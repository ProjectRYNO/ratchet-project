// Shared level code, .text piece game/mobyfunc.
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

INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/mobyfunc", GetMobyJointMatrixMoby__FP12MobyInstanceiR4mtx4);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/mobyfunc", GetMobyJointMoby__FP12MobyInstanceiR4vec4);
INCLUDE_ASM("build/levels/02/asm/nonmatchings/game/mobyfunc", UpdateMobyShadowVecs__Fv);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/mobyfunc", func_004F8EF0);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/mobyfunc", func_004F8F40);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/mobyfunc", func_004F9070);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/mobyfunc", func_004F9078);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/mobyfunc", MobySpawnPool_Init__Fv);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/mobyfunc", MobySpawnPool_Add__FP12MobyInstance);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/mobyfunc", MobySpawnPool_Grab__Fi);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/mobyfunc", func_004F9A30);
INCLUDE_ASM("build/levels/00/asm/nonmatchings/game/mobyfunc", setVisibility_Default__FP12MobyInstancei);
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/mobyfunc", MobySpawnPool_Count__Fi);
