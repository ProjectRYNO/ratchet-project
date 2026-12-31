// Shared level code, .text piece game/projectgui/hud/hudinfo.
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

INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/projectgui/hud/hudinfo", func_0054E668);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/projectgui/hud/hudinfo", HudInfo_PrintAmmoPickup__Fiiii);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/projectgui/hud/hudinfo", func_0054ED60);
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/projectgui/hud/hudinfo", func_01_005E5AD8); // func_005E5AD8.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/projectgui/hud/hudinfo", func_01_005E5BC0); // func_005E5BC0.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/projectgui/hud/hudinfo", func_01_005E6178); // func_005E6178.s
