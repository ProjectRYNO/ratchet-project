// Shared level code, .text piece unknown/0043f018.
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

INCLUDE_ASM("build/levels/mp/asm/nonmatchings/unknown/0043f018", func_0043F018);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/unknown/0043f018", func_0043F1D0);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/unknown/0043f018", func_0043F380);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/unknown/0043f018", func_0043F620);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/unknown/0043f018", func_0043F748);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/unknown/0043f018", func_0043F8D8);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/unknown/0043f018", func_0043F9A8);
