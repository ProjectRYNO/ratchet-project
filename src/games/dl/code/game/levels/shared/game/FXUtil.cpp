// Shared level code, .text piece game/FXUtil.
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

INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/FXUtil", FXU_CubicLineInterpSegment__FR4vec4N40f);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/FXUtil", func_004D2528);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/FXUtil", func_004D2920);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/FXUtil", func_004D2990);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/FXUtil", func_004D29D8);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/FXUtil", func_004D2C40);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/FXUtil", func_004D2D60);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/FXUtil", func_004D37B8);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/FXUtil", func_004D3868);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/FXUtil", func_004D3AE8);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/FXUtil", func_004D3B68);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/FXUtil", func_004D3BA8);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/FXUtil", func_004D3C18);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/FXUtil", func_004D4360);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/FXUtil", func_004D4430);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/FXUtil", func_004D44F0);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/FXUtil", func_004D48B8);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/FXUtil", func_004D4A18);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/FXUtil", func_004D4A28);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/FXUtil", func_004D4A78);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/FXUtil", func_004D4E20);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/FXUtil", func_004D5370);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/FXUtil", func_004D55E8);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/FXUtil", func_004D5AC0);
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/FXUtil", func_01_0055B180); // func_0055B180.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/FXUtil", func_01_0055B1B0); // func_0055B1B0.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/FXUtil", func_01_0055B268); // func_0055B268.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/FXUtil", func_01_0055B290); // func_0055B290.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/FXUtil", func_01_0055C108); // func_0055C108.s
