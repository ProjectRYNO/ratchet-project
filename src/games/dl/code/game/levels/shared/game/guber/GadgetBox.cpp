// Shared level code, .text piece game/guber/GadgetBox.
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Shared level code". Each function here is in two or more level images (and not in
// boot); their level sources list it as SHARED(name, shared_name). Decompile it here,
// once: every image links the compiled function. INCLUDE_ASM points at the split of the
// first image that has it (mp, then 00, 01, ...); check C with that image's level-check.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/GadgetBox", func_00626C00);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/GadgetBox", func_00626C80);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/GadgetBox", func_00626CB8);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/GadgetBox", func_00626CE0);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/GadgetBox", func_00626D10);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/GadgetBox", DeQueueGadgetEvent__9GadgetBox);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/GadgetBox", func_00629BA0);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/GadgetBox", func_00629C80);
