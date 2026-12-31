// Shared level code, .text piece game/navsysglobal.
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

INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/navsysglobal", func_00521A00);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/navsysglobal", navg_RestartPathCreation__Fv);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/navsysglobal", navg_ClearPaths__Fv);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/navsysglobal", navg_ReCreatePaths__Fv);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/navsysglobal", NAVG_InitNavSys__Fv);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/navsysglobal", NAVG_UpdateNavSys__Fv);
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/navsysglobal", func_01_005BAE58); // func_005BAE58.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/navsysglobal", func_01_005BAEC0); // func_005BAEC0.s
