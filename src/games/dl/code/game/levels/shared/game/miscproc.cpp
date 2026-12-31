// Shared level code, .text piece game/miscproc.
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

INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/miscproc", func_004F5780);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/miscproc", func_004F57F8);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/miscproc", func_004F5808);
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/miscproc", func_01_00584068); // func_00584068.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/miscproc", func_01_005840A8); // func_005840A8.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/miscproc", func_01_00584118); // func_00584118.s
