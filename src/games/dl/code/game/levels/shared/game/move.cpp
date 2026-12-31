// Shared level code, .text piece game/move.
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

INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/move", MB_Reaction_2__FP12MobyInstancei);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/move", func_005184F8);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/move", func_00519740);
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/move", func_01_005AB0C0); // func_005AB0C0.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/move", func_01_005AB318); // func_005AB318.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/move", func_01_005AB390); // func_005AB390.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/move", func_01_005AB480); // func_005AB480.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/move", func_01_005AB4A0); // func_005AB4A0.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/move", func_01_005AB518); // func_005AB518.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/move", func_01_005AB590); // func_005AB590.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/move", func_01_005AB5E0); // func_005AB5E0.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/move", func_01_005AB608); // func_005AB608.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/move", func_01_005AB670); // func_005AB670.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/move", func_01_005AB720); // func_005AB720.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/move", func_01_005ABAF8); // func_005ABAF8.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/move", func_01_005ABD28); // func_005ABD28.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/move", func_01_005ABDE8); // func_005ABDE8.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/move", func_01_005AC168); // func_005AC168.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/move", func_01_005AC260); // func_005AC260.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/move", func_01_005AC6C8); // func_005AC6C8.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/move", MB_MoveSystemReset__FP12MobyInstance);
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/move", MB_GetMoveAnimAction__FP12MobyInstance);
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/move", MB_SetDeathHandler__FP12MobyInstanceiiiiiiii);
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/move", func_01_005B4CC8); // func_005B4CC8.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/move", func_01_005B4EB0); // func_005B4EB0.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/move", func_01_005B4F70); // func_005B4F70.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/move", func_01_005B4FC0); // func_005B4FC0.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/move", func_01_005B4FE8); // func_005B4FE8.s
