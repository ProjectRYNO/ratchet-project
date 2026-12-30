// Level image mp, .text piece game/update/moby5025 at 0x003c3b38 (0x3078 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. The build links
// boot's compiled function, or the split's assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

SAME_AS_BOOT(SpawnMoby_5025, SpawnMoby_5025);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby5025", UpdateMoby_5025__FP12MobyInstance);
SAME_AS_BOOT(func_003C4648, M5025_Explode);
SAME_AS_BOOT(func_003C5228, M5025_DamageSphere);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby5025", func_003C5318);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby5025", func_003C5F70);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby5025", func_003C6610);
