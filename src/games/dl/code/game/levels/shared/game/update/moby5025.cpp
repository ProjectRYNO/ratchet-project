// Shared level code, .text piece game/update/moby5025.
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Shared level code". Each function here is in two or more level images (and not in
// boot); their level sources list it as SHARED(name, shared_name). Decompile it here,
// once: every image links the compiled function. INCLUDE_ASM points at the split of the
// first image that has it (mp, then 00, 01, ...); a trailing comment names the .s file
// when the shared name was qualified. Write C with GAME_SECTION(shared_name), that exact
// name, and check it with that image's level-check, then every image that lists it.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby5025", UpdateMoby_5025__FP12MobyInstance);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby5025", func_003C5318);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby5025", func_003C5F70);
INCLUDE_ASM("build/levels/02/asm/nonmatchings/game/update/moby5025", func_02_003D6AC8); // func_003D6AC8.s
INCLUDE_ASM("build/levels/05/asm/nonmatchings/game/update/moby5025", func_05_003D7A88); // func_003D7A88.s
INCLUDE_ASM("build/levels/06/asm/nonmatchings/game/update/moby5025", func_06_003DBBC8); // func_003DBBC8.s
INCLUDE_ASM("build/levels/06/asm/nonmatchings/game/update/moby5025", func_06_004041B0); // func_004041B0.s
INCLUDE_ASM("build/levels/06/asm/nonmatchings/game/update/moby5025", func_06_004042D0); // func_004042D0.s
INCLUDE_ASM("build/levels/06/asm/nonmatchings/game/update/moby5025", func_06_00411640); // func_00411640.s
INCLUDE_ASM("build/levels/06/asm/nonmatchings/game/update/moby5025", func_06_00416D20); // func_00416D20.s
