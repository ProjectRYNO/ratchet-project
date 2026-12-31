// Shared level code, .text piece game/bmain.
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

INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/bmain", func_004A7808);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/bmain", SetLanguage);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/bmain", func_004A79E0);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/bmain", startLevel);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/bmain", func_004A8F80);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/bmain", func_004A9010);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/bmain", func_004A9060);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/bmain", func_004A9360);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/bmain", func_004A9678);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/bmain", func_004A96F8);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/bmain", func_004A97C8);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/bmain", func_004A97E8);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/bmain", func_004A9888);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/bmain", func_004A9BA8);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/bmain", func_004A9C38);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/bmain", func_004AA148);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/bmain", InitForCheats);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/bmain", func_004AA368);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/bmain", func_004AA570);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/bmain", func_004AAC38);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/bmain", func_004AB1D8);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/bmain", func_004AB258);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/bmain", func_004AB298);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/bmain", func_004AB6B8);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/bmain", func_004AB930);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/bmain", UpdateSceneMonitors);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/bmain", Level_TransitionFX);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/bmain", func_004ABB68);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/bmain", LevelTScene_VoxShuttle_UpdateMonitors);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/bmain", LevelTScene_VoxShuttle_UpdateFX);
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/bmain", func_01_0052B4D8); // func_0052B4D8.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/bmain", UpdateSceneMonitors_01); // UpdateSceneMonitors.s
INCLUDE_ASM("build/levels/02/asm/nonmatchings/game/bmain", func_02_004E3248); // func_004E3248.s
INCLUDE_ASM("build/levels/02/asm/nonmatchings/game/bmain", func_02_004E37D0); // func_004E37D0.s
INCLUDE_ASM("build/levels/02/asm/nonmatchings/game/bmain", func_02_004E3940); // func_004E3940.s
INCLUDE_ASM("build/levels/02/asm/nonmatchings/game/bmain", func_02_004E6370); // func_004E6370.s
INCLUDE_ASM("build/levels/04/asm/nonmatchings/game/bmain", func_04_004E66F8); // func_004E66F8.s
