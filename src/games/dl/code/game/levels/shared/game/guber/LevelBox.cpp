// Shared level code, .text piece game/guber/LevelBox.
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

INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/guber/LevelBox", GetPostMissionSceneDef__8LevelBoxi);
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/guber/LevelBox", func_01_006C1130); // func_006C1130.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/guber/LevelBox", func_01_006C1158); // func_006C1158.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/guber/LevelBox", func_01_006C1180); // func_006C1180.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/guber/LevelBox", func_01_006C1388); // func_006C1388.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/guber/LevelBox", func_01_006C14F0); // func_006C14F0.s
