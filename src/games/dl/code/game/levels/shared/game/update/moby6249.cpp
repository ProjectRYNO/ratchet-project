// Shared level code, .text piece game/update/moby6249.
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

INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby6249", UpdateMoby_6249__FP12MobyInstance);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby6249", func_00406080);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby6249", func_004065B8);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby6249", func_004066B0);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby6249", func_00406800);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby6249", func_00407B58);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby6249", func_00407E20);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby6249", func_00407E70);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby6249", func_00408218);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby6249", func_004089B8);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby6249", func_00409460);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby6249", func_00409B58);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby6249", func_00409DE0);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby6249", func_0040A0C0);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby6249", UpdateMoby_6295__FP12MobyInstance);
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/update/moby6249", func_01_00423CB0); // func_00423CB0.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/update/moby6249", func_01_00423DE8); // func_00423DE8.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/update/moby6249", func_01_004241D8); // func_004241D8.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/update/moby6249", func_01_00424458); // func_00424458.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/update/moby6249", func_01_00424660); // func_00424660.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/update/moby6249", func_01_004248A8); // func_004248A8.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/update/moby6249", func_01_00424BE8); // func_00424BE8.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/update/moby6249", UpdateMoby_6298__FP12MobyInstance);
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/update/moby6249", func_01_00425988); // func_00425988.s
