// Level image mp, .text piece game/tuning at 0x005b6a70 (0xaa0 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. The build links
// boot's compiled function, or the split's assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

SAME_AS_BOOT(TN_CalculateAmmoFromEnemies, TN_CalculateAmmoFromEnemies);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/tuning", func_005B6BD8);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/tuning", func_005B6C50);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/tuning", func_005B6D10);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/tuning", func_005B6D60);
SAME_AS_BOOT(func_005B6E48, func_00438C80);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/tuning", func_005B6E50);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/tuning", func_005B70F0);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/tuning", func_005B74F8);
