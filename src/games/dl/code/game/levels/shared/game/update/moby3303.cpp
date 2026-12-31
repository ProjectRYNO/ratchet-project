// Shared level code, .text piece game/update/moby3303.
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

INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/update/moby3303", func_01_003E0AB0); // func_003E0AB0.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/update/moby3303", M3303_EffectValidForHP__Fv_01); // M3303_EffectValidForHP__Fv.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/update/moby3303", func_01_003E2578); // func_003E2578.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/update/moby3303", func_01_003E28C8); // func_003E28C8.s
