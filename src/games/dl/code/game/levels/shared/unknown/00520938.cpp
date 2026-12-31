// Shared level code, .text piece unknown/00520938.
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

INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/00520938", func_01_00524548); // func_00524548.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/00520938", func_01_00524568); // func_00524568.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/00520938", func_01_005248A0); // func_005248A0.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/00520938", func_01_005249C0); // func_005249C0.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/00520938", func_01_00524D18); // func_00524D18.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/00520938", func_01_00524DD0); // func_00524DD0.s
