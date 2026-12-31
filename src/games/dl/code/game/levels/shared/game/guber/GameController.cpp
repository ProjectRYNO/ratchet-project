// Shared level code, .text piece game/guber/GameController.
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

INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/GameController", GB_ReceiveGameStateCallback__FP20tNW_GameStateMessage);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/GameController", GB_RegisterDroppedPlayerMsg__FPc);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/GameController", Gadget_GetConstantsChecksum__Fv);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/GameController", Gadget_UnFudge__FiRss);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/GameController", Gadget_UnFudge__FiRff);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/GameController", Gadget_ApplyConstantsToDefs__Fv);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/GameController", func_00626A88);
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/guber/GameController", func_01_006BDB98); // func_006BDB98.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/guber/GameController", func_01_006BDD48); // func_006BDD48.s
INCLUDE_ASM("build/levels/08/asm/nonmatchings/game/guber/GameController", func_08_00670C30); // func_00670C30.s
