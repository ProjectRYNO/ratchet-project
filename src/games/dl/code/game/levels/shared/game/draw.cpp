// Shared level code, .text piece game/draw.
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

INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/draw", func_004C1B48);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/draw", func_004C1C00);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/draw", func_004C1D40);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/draw", func_004C1F10);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/draw", func_004C23A8);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/draw", func_004C2998);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/draw", func_004C29B0);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/draw", func_004C29F0);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/draw", func_004C2F98);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/draw", func_004C3240);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/draw", func_004C3A80);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/draw", func_004C3AA8);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/draw", func_004C3AD0);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/draw", func_004C3B60);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/draw", func_004C3B88);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/draw", func_004C3C50);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/draw", func_004C3C90);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/draw", func_004C4048);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/draw", func_004C4750);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/draw", DrawLetterBox__Fv);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/draw", DrawScreenEffect__Fv);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/draw", DrawScreenInsertEffect__FP18ScreenInsertEffect);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/draw", func_004C6348);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/draw", func_004C6748);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/draw", func_004C6B30);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/draw", func_004C6B40);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/draw", func_004C70F8);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/draw", func_004C7138);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/draw", func_004C7148);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/draw", func_004C71E8);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/draw", func_004C7430);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/draw", func_004C7488);
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/draw", func_01_005487C0); // func_005487C0.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/draw", func_01_005487E0); // func_005487E0.s
