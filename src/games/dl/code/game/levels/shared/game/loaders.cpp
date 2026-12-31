// Shared level code, .text piece game/loaders.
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

INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/loaders", ParseHeightmap__FPi);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/loaders", ParseTie__FPcPsT0i);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/loaders", ParseShrub__FPcPsT0T1i);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/loaders", ParseColl__FPc);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/loaders", PrintMobyMemory__FPiiT0);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/loaders", SetChunkTfragOcclusion__Fv);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/loaders", ChunkSideOfPlane__FR4vec4);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/loaders", ActivateChunkObjects__Fi);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/loaders", LoadLevelChunk__Fii);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/loaders", func_004EA110);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/loaders", func_004EBD98);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/loaders", func_004EC820);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/loaders", func_004ECBB0);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/loaders", func_004ECC80);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/loaders", func_004ECD98);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/loaders", func_004ECE98);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/loaders", func_004ECEA0);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/loaders", func_004ECF70);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/loaders", func_004ED2A8);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/loaders", func_004ED3F0);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/loaders", func_004ED4C8);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/loaders", func_004ED5B0);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/loaders", func_004ED6A0);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/loaders", func_004ED708);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/loaders", func_004ED760);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/loaders", func_004ED8C8);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/loaders", func_004ED9A0);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/loaders", func_004EDA68);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/loaders", func_004EDBB8);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/loaders", func_004EDEF8);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/loaders", func_004EDF60);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/loaders", func_004EDFC8);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/loaders", func_004EE210);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/loaders", func_004EE238);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/loaders", func_004EE560);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/loaders", func_004EE8F8);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/loaders", func_004EFED8);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/loaders", func_004F0068);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/loaders", func_004F01F8);
INCLUDE_ASM("build/levels/06/asm/nonmatchings/game/loaders", func_06_005230B0); // func_005230B0.s
INCLUDE_ASM("build/levels/10/asm/nonmatchings/game/loaders", func_10_005370B0); // func_005370B0.s
