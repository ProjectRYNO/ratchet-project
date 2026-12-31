// Shared level code, .text piece game/mathutil.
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

INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/mathutil", VecCylindricalSlerp__13MathUtilitiesG4vec4N21ffbT6);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/mathutil", func_005BA698);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/mathutil", func_005BA870);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/mathutil", func_005BA990);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/mathutil", func_005BA9F8);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/mathutil", func_005BAA18);
INCLUDE_ASM("build/levels/00/asm/nonmatchings/game/mathutil", VecAngleBetweenVectors__13MathUtilitiesG4vec4T1b);
