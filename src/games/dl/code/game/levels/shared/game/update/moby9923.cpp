// Shared level code, .text piece game/update/moby9923.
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

INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby9923", func_003F28B8);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby9923", func_003F31F8);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby9923", UpdateMoby_4236__FP12MobyInstance);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby9923", func_003F5470);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby9923", func_003F5B78);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby9923", func_003F5E48);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby9923", func_003F5EF8);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby9923", func_003F5F68);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby9923", func_003F5F80);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby9923", func_003F6170);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby9923", func_003F61A8);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby9923", func_003F61F0);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby9923", func_003F6298);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby9923", func_003F7280);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby9923", func_003F7558);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby9923", func_003F7968);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby9923", func_003F7A38);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby9923", func_003F82F8);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby9923", func_003F85A8);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby9923", func_003F8630);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby9923", func_003F89D8);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby9923", func_003F93F0);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby9923", func_003F94E8);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby9923", func_003F9700);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby9923", func_003F9858);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby9923", func_003F9AF8);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby9923", func_003F9FC0);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby9923", func_003FA090);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby9923", func_003FA7E0);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby9923", func_003FA808);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby9923", func_003FA848);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby9923", func_003FA950);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby9923", func_003FA9A0);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby9923", UpdateMoby_4246__FP12MobyInstance);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby9923", func_003FB7E0);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby9923", func_003FBAE0);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby9923", func_003FBB10);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby9923", func_003FBBE8);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby9923", func_003FBF18);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby9923", func_003FC908);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby9923", func_003FCD78);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby9923", func_003FCED0);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby9923", func_003FCF70);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby9923", func_003FCFC8);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby9923", func_003FD400);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby9923", func_003FD828);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby9923", func_003FDA08);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby9923", func_003FDCB0);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby9923", func_003FDF08);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby9923", func_003FDF28);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby9923", func_003FE2D0);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby9923", func_003FEB68);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby9923", func_003FEDA8);
INCLUDE_ASM("build/levels/04/asm/nonmatchings/game/update/moby9923", func_04_00438170); // func_00438170.s
INCLUDE_ASM("build/levels/10/asm/nonmatchings/game/update/moby9923", func_10_00423508); // func_00423508.s
