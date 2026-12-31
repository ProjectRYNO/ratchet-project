// Shared level code, .text piece unknown/00426100.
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

INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/00426100", func_01_00426C08); // func_00426C08.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/00426100", func_01_00426DB0); // func_00426DB0.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/00426100", func_01_00426E70); // func_00426E70.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/00426100", func_01_00428860); // func_00428860.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/00426100", func_01_00428BF0); // func_00428BF0.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/00426100", func_01_00428C20); // func_00428C20.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/00426100", func_01_0042B328); // func_0042B328.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/00426100", func_01_0042B4E0); // func_0042B4E0.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/00426100", func_01_0042B5A8); // func_0042B5A8.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/00426100", func_01_0042B720); // func_0042B720.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/00426100", func_01_0042B7E0); // func_0042B7E0.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/00426100", func_01_0042B930); // func_0042B930.s
