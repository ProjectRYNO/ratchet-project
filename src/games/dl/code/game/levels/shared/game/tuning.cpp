// Shared level code, .text piece game/tuning.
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

INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/tuning", func_005B6BD8);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/tuning", func_005B6C50);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/tuning", func_005B6D10);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/tuning", func_005B6D60);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/tuning", func_005B6E50);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/tuning", func_005B70F0);
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/tuning", func_01_0064EF90); // func_0064EF90.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/tuning", func_01_0064F680); // func_0064F680.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/tuning", func_01_0064F6C8); // func_0064F6C8.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/tuning", func_01_0064F798); // func_0064F798.s
