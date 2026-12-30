// Level image mp, .text piece game/update/moby8374 at 0x00450380 (0xcf8 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. The build links
// boot's compiled function, or the split's assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

SAME_AS_BOOT(SpawnMoby_8374, SpawnMoby_8374);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby8374", func_004505D0);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby8374", func_004505D8);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby8374", func_00450878);
SAME_AS_BOOT(func_004508C8, FontGetClampScale);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby8374", func_004508D0);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby8374", func_00450910);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby8374", func_00450948);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby8374", func_00450998);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby8374", func_00450A10);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby8374", func_00450A58);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby8374", func_00450B40);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby8374", func_00450C98);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby8374", UpdateMoby_8374__FP12MobyInstance);
