// Shared level code, .text piece game/hud.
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

INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/hud", func_004E4FB0);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/hud", func_004E56A0);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/hud", func_004E57B0);
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/hud", func_01_00571B40); // func_00571B40.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/hud", func_01_00571BD0); // func_00571BD0.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/hud", func_01_00571C50); // func_00571C50.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/hud", func_01_00571CE0); // func_00571CE0.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/hud", func_01_00571F50); // func_00571F50.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/hud", func_01_00572020); // func_00572020.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/hud", func_01_005720B8); // func_005720B8.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/hud", func_01_005722C8); // func_005722C8.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/hud", func_01_00572330); // func_00572330.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/hud", func_01_005723E8); // func_005723E8.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/hud", func_01_00572430); // func_00572430.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/hud", func_01_005724C8); // func_005724C8.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/hud", func_01_005725D0); // func_005725D0.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/hud", func_01_00572650); // func_00572650.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/hud", func_01_005728A8); // func_005728A8.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/hud", func_01_00572A68); // func_00572A68.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/hud", func_01_00572AE0); // func_00572AE0.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/hud", func_01_00572B08); // func_00572B08.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/hud", func_01_00572B30); // func_00572B30.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/hud", func_01_00572BE8); // func_00572BE8.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/hud", func_01_00572EC8); // func_00572EC8.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/hud", func_01_005735A8); // func_005735A8.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/hud", func_01_00573688); // func_00573688.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/hud", func_01_00573898); // func_00573898.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/hud", func_01_00573938); // func_00573938.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/hud", func_01_00573B60); // func_00573B60.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/hud", func_01_00573B80); // func_00573B80.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/hud", func_01_00573BC0); // func_00573BC0.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/hud", func_01_00573C00); // func_00573C00.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/hud", func_01_00573C58); // func_00573C58.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/hud", func_01_00573D00); // func_00573D00.s
INCLUDE_ASM("build/levels/02/asm/nonmatchings/game/hud", func_02_005264C8); // func_005264C8.s
