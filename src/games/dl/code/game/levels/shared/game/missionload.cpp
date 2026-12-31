// Shared level code, .text piece game/missionload.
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

INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/missionload", func_005BAE38);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/missionload", func_005BAE58);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/missionload", func_005BAEB0);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/missionload", func_005BAF80);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/missionload", SwitchMissionContext__Fb);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/missionload", LoadMissionContext__Fb);
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/missionload", func_01_00653428); // func_00653428.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/missionload", SwitchToMission__Fi);
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/missionload", BeginMissionLoad__Fib);
