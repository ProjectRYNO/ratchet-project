// Shared level code, .text piece game/mathfunc.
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

INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/mathfunc", func_005B9790);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/mathfunc", func_005B9828);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/mathfunc", func_005B9838);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/mathfunc", func_005B9890);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/mathfunc", func_005B98F0);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/mathfunc", func_005B9948);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/mathfunc", func_005B99A8);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/mathfunc", func_005B99E8);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/mathfunc", func_005B99F0);
