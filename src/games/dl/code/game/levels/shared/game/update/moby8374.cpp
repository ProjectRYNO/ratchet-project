// Shared level code, .text piece game/update/moby8374.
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

INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby8374", func_004505D0);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby8374", func_004505D8);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby8374", func_00450878);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby8374", func_004508D0);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby8374", func_00450910);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby8374", func_00450948);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby8374", func_00450998);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby8374", func_00450A10);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby8374", func_00450A58);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby8374", func_00450B40);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby8374", func_00450C98);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby8374", UpdateMoby_8374__FP12MobyInstance);
