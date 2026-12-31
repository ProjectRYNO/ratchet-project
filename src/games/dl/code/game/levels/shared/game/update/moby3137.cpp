// Shared level code, .text piece game/update/moby3137.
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

INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby3137", func_003B1010);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby3137", M3303_EffectValidForHP__Fv);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby3137", func_003B3178);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby3137", func_003B3780);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby3137", func_003B3930);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby3137", func_003B3AA8);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby3137", func_003B3C88);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby3137", func_003B3EF8);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby3137", func_003B44F8);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby3137", func_003B5A90);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby3137", func_003B5C30);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby3137", func_003B5C80);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby3137", func_003B5DE8);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby3137", func_003B60B0);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby3137", func_003B6158);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby3137", func_003B6370);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby3137", func_003B66A0);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby3137", func_003B6C28);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby3137", UpdateMoby_4244__FP12MobyInstance);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby3137", func_003B7C20);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby3137", func_003B7DE8);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby3137", func_003B8120);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby3137", func_003B8290);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby3137", func_003B8468);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby3137", func_003B8A80);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby3137", func_003B9288);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby3137", func_003BA308);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby3137", func_003BA3E8);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby3137", func_003BA618);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby3137", func_003BAD00);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby3137", func_003BAFD0);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby3137", UpdateMoby_6736__FP12MobyInstance);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby3137", func_003BF4B8);
