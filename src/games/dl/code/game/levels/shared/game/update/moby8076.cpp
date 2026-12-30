// Shared level code, .text piece game/update/moby8076.
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Shared level code". Each function here is in two or more level images (and not in
// boot); their level sources list it as SHARED(name, shared_name). Decompile it here,
// once: every image links the compiled function. INCLUDE_ASM points at the split of the
// first image that has it (mp, then 00, 01, ...); a trailing comment names the .s file
// when the shared name was qualified. Write C with GAME_SECTION(shared_name), that exact
// name, and check it with that image's level-check, then every image that lists it.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby8076", func_0041D8D8);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby8076", UpdateMoby_8076__FP12MobyInstance);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby8076", func_0041DE38);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby8076", func_0041DFC8);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby8076", func_0041E1F0);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby8076", func_0041E2D0);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby8076", func_0041E3A8);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby8076", func_0041E7A0);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby8076", func_0041ECD0);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby8076", func_0041ED28);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby8076", func_0041EF40);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby8076", func_0041F058);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby8076", func_0041F268);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby8076", func_0041F298);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby8076", func_0041F2C8);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby8076", func_0041F338);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby8076", func_0041F3A8);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby8076", func_0041F5B8);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby8076", func_0041F778);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby8076", func_0041F840);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby8076", func_0041F9B0);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby8076", func_0041FAD0);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby8076", func_0041FB20);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby8076", func_0041FB40);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby8076", func_0041FC90);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby8076", func_0041FCC8);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby8076", func_004202F0);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby8076", func_00420AC0);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby8076", M8263_Stage2_A_FX__FP12MobyInstance);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby8076", func_00421620);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby8076", func_00421778);
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/update/moby8076", func_01_00439458); // func_00439458.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/update/moby8076", func_01_0043A0B8); // func_0043A0B8.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/update/moby8076", func_01_0043A498); // func_0043A498.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/update/moby8076", func_01_0043A5A8); // func_0043A5A8.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/update/moby8076", func_01_0043A6F8); // func_0043A6F8.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/update/moby8076", func_01_0043A8C8); // func_0043A8C8.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/update/moby8076", func_01_0043AB38); // func_0043AB38.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/update/moby8076", func_01_0043AC90); // func_0043AC90.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/update/moby8076", func_01_0043AE40); // func_0043AE40.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/update/moby8076", func_01_0043B1B0); // func_0043B1B0.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/update/moby8076", func_01_0043BA70); // func_0043BA70.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/update/moby8076", func_01_0043BAD0); // func_0043BAD0.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/update/moby8076", func_01_0043C160); // func_0043C160.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/update/moby8076", func_01_0043C180); // func_0043C180.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/update/moby8076", func_01_0043C1A0); // func_0043C1A0.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/update/moby8076", func_01_0043C558); // func_0043C558.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/update/moby8076", func_01_0043C628); // func_0043C628.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/update/moby8076", func_01_0043C8C8); // func_0043C8C8.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/update/moby8076", func_01_0043C928); // func_0043C928.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/update/moby8076", func_01_00443D30); // func_00443D30.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/update/moby8076", func_01_00443F58); // func_00443F58.s
INCLUDE_ASM("build/levels/05/asm/nonmatchings/game/update/moby8076", func_05_00462A58); // func_00462A58.s
INCLUDE_ASM("build/levels/08/asm/nonmatchings/game/update/moby8076", func_08_004474A8); // func_004474A8.s
INCLUDE_ASM("build/levels/10/asm/nonmatchings/game/update/moby8076", func_10_0044D460); // func_0044D460.s
