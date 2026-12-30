// Shared level code, .text piece game/update/moby9532.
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

INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby9532", func_00442350);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby9532", func_004424D0);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby9532", func_00442730);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby9532", func_00442CC0);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby9532", func_00442D28);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby9532", func_00442F60);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby9532", func_00443118);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby9532", UpdateMoby_9532__FP12MobyInstance);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby9532", func_00448B00);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby9532", func_00449AB8);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby9532", func_00449E18);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby9532", func_0044A3D8);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby9532", func_0044AC38);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby9532", func_0044B1A0);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby9532", func_0044B448);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby9532", func_0044B7C8);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby9532", func_0044BBF8);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby9532", func_0044BCB0);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby9532", func_0044C490);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby9532", func_0044C980);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby9532", func_0044CE90);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby9532", func_0044E820);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby9532", func_0044E898);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby9532", func_0044F2F0);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby9532", func_0044F888);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby9532", func_0044F900);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby9532", func_0044FA00);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby9532", func_0044FC08);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby9532", func_00450080);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby9532", func_00450098);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby9532", func_00450210);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby9532", func_00450228);
