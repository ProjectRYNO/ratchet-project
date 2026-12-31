// Shared level code, .text piece unknown/005d5d20.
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

INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/005d5d20", func_01_005D62B8); // func_005D62B8.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/005d5d20", func_01_005D62C8); // func_005D62C8.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/005d5d20", func_01_005D63B0); // func_005D63B0.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/005d5d20", func_01_005D6400); // func_005D6400.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/005d5d20", func_01_005D6688); // func_005D6688.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/005d5d20", func_01_005D68D0); // func_005D68D0.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/005d5d20", func_01_005D68E0); // func_005D68E0.s
