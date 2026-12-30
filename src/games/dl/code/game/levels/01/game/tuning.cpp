// Level image 01, .text piece game/tuning at 0x0064ebb8 (0xbf0 bytes).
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
SHARED(func_0064ED20, func_005B6BD8);
SHARED(func_0064ED98, func_005B6C50);
SHARED(func_0064EE58, func_005B6D10);
SHARED(func_0064EEA8, func_005B6D60);
SHARED(func_0064EF90, func_01_0064EF90);
SHARED(func_0064EFD8, func_005B6E50);
SHARED(func_0064F278, func_005B70F0);
SHARED(func_0064F680, func_01_0064F680);
SHARED(func_0064F6C8, func_01_0064F6C8);
SHARED(func_0064F798, func_01_0064F798);
