// Shared level code, .text piece game/credits.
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

INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/credits", getSumUpToN__FPii);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/credits", _credits_draw__Fv);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/credits", func_004BEA80);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/credits", func_004BEF70);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/credits", func_004BEFB8);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/credits", func_004BF328);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/credits", func_004BF5C0);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/credits", func_004BF7A0);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/credits", func_004BFAA8);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/credits", func_004BFAD0);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/credits", func_004BFCA8);
INCLUDE_ASM("build/levels/04/asm/nonmatchings/game/credits", func_04_004F8040); // func_004F8040.s
INCLUDE_ASM("build/levels/10/asm/nonmatchings/game/credits", func_10_00503C00); // func_00503C00.s
