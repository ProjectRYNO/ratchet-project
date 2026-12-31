// Shared level code, .text piece game/update/moby3709_003d46a0.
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

INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby3709_003d46a0", func_003D69C8);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby3709_003d46a0", func_003DEF30);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby3709_003d46a0", func_003DF088);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby3709_003d46a0", func_003E0760);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby3709_003d46a0", func_003E0908);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby3709_003d46a0", func_003E1150);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby3709_003d46a0", func_003E1380);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby3709_003d46a0", func_003E3378);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby3709_003d46a0", func_003E3470);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby3709_003d46a0", func_003E3538);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby3709_003d46a0", func_003E3618);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby3709_003d46a0", func_003E40D0);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby3709_003d46a0", func_003E4438);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby3709_003d46a0", func_003E4C58);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby3709_003d46a0", func_003E50D0);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby3709_003d46a0", func_003E5810);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby3709_003d46a0", func_003E5DE8);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby3709_003d46a0", func_003E5DF8);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby3709_003d46a0", func_003E5FB8);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby3709_003d46a0", func_003E6040);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby3709_003d46a0", func_003E6458);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby3709_003d46a0", func_003E6538);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby3709_003d46a0", func_003E6E10);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby3709_003d46a0", func_003E7160);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby3709_003d46a0", func_003E7978);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby3709_003d46a0", func_003E8540);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby3709_003d46a0", func_003EA2F0);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby3709_003d46a0", func_003EA368);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby3709_003d46a0", func_003EB720);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby3709_003d46a0", func_003EBF40);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby3709_003d46a0", func_003EC3D8);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby3709_003d46a0", func_003ECA18);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby3709_003d46a0", func_003ECA88);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby3709_003d46a0", func_003ECC10);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby3709_003d46a0", func_003ECC18);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby3709_003d46a0", func_003ED308);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby3709_003d46a0", func_003ED458);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby3709_003d46a0", func_003ED5D0);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby3709_003d46a0", func_003ED6C8);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby3709_003d46a0", func_003ED778);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby3709_003d46a0", func_003ED960);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby3709_003d46a0", func_003EDDE8);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby3709_003d46a0", func_003EEA48);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby3709_003d46a0", func_003EEA78);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby3709_003d46a0", func_003EECE8);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby3709_003d46a0", func_003EED80);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby3709_003d46a0", func_003EEEC0);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby3709_003d46a0", func_003EEF48);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby3709_003d46a0", UpdateMoby_4231__FP12MobyInstance);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby3709_003d46a0", func_003EF770);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby3709_003d46a0", func_003EFD78);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby3709_003d46a0", func_003F09D8);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby3709_003d46a0", func_003F0F98);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby3709_003d46a0", func_003F17F8);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby3709_003d46a0", func_003F18B0);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby3709_003d46a0", func_003F19D0);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby3709_003d46a0", func_003F1B08);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby3709_003d46a0", func_003F1D70);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby3709_003d46a0", func_003F1DC0);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby3709_003d46a0", func_003F1EE0);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby3709_003d46a0", func_003F2308);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby3709_003d46a0", UpdateMoby_4234__FP12MobyInstance);
