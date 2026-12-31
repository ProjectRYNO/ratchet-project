// Level image 13, .text piece game/tuning at 0x00612a10 (0xb70 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. SHARED(name,
// shared_name) marks one that other level images have too: decompile it once, in
// code/game/levels/shared/. The build links the compiled function, or the split's
// assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

SAME_AS_BOOT(TN_CalculateAmmoFromEnemies, TN_CalculateAmmoFromEnemies);
SHARED(func_00612B78, func_005B6BD8);
SHARED(func_00612BF0, func_005B6C50);
SHARED(func_00612CB0, func_005B6D10);
SHARED(func_00612D00, func_005B6D60);
SAME_AS_BOOT(func_00612DE8, func_00438C80);
SHARED(func_00612DF0, func_005B6E50);
SHARED(func_00613090, func_005B70F0);
SAME_AS_BOOT(func_00613498, func_00438C80);
SHARED(func_006134A0, func_01_0064F6C8);
SHARED(func_00613570, func_01_0064F798);
