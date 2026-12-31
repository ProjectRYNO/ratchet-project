// Level image mp, .text piece game/update/moby6295 at 0x0040a8c0 (0x2538 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. SHARED(name,
// shared_name) marks one that other level images have too: decompile it once, in
// code/game/levels/shared/. The build links the compiled function, or the split's
// assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

SAME_AS_BOOT(SpawnMoby_6295s, SpawnMoby_6295s);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby6295", func_0040AB68);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby6295", func_0040ACA0);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby6295", func_0040B090);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby6295", func_0040B310);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby6295", func_0040B518);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby6295", func_0040B760);
SAME_AS_BOOT(func_0040BA78, M3303_CapBolt);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby6295", func_0040BAA0);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby6295", UpdateMoby_6298__FP12MobyInstance);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby6295", func_0040C840);
SAME_AS_BOOT(func_0040CDF0, func_0044D930);
