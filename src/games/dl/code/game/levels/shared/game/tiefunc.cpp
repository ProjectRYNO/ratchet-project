// Shared level code, .text piece game/tiefunc.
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

INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/tiefunc", func_00592BA8);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/tiefunc", func_00592C00);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/tiefunc", func_00592CA0);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/tiefunc", func_00592D28);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/tiefunc", func_00592D98);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/tiefunc", func_00592E10);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/tiefunc", func_00593D90);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/tiefunc", func_00594688);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/tiefunc", func_00595168);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/tiefunc", func_00595BF8);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/tiefunc", func_00595EB8);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/tiefunc", func_00596600);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/tiefunc", func_00596628);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/tiefunc", func_00596748);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/tiefunc", func_00596780);
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/tiefunc", func_01_0062F6A8); // func_0062F6A8.s
