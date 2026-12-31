// Shared level code, .text piece game/update/moby9450.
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

INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/update/moby9450", func_01_0046AE78); // func_0046AE78.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/update/moby9450", func_01_0046AEB0); // func_0046AEB0.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/update/moby9450", func_01_0046AF50); // func_0046AF50.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/update/moby9450", func_01_0046AF90); // func_0046AF90.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/update/moby9450", UpdateMoby_9454__FP12MobyInstance);
