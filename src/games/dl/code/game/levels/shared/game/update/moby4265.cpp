// Shared level code, .text piece game/update/moby4265.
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

INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby4265", M4265_GetTeam__FP4Hero);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby4265", SpawnMoby_4265__FP12MobyInstanceP4HeroG4vec4T2fb);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby4265", func_00402DC0);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby4265", func_00402E20);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby4265", func_00402FC8);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby4265", func_004032A0);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby4265", func_00403720);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby4265", func_00403968);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby4265", func_00403C08);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby4265", UpdateMoby_6244__FP12MobyInstance);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby4265", func_00405498);
INCLUDE_ASM("build/levels/08/asm/nonmatchings/game/update/moby4265", func_08_00433EA0); // func_00433EA0.s
INCLUDE_ASM("build/levels/08/asm/nonmatchings/game/update/moby4265", func_08_004344E8); // func_004344E8.s
