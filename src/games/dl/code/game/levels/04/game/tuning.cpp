// Level image 04, .text piece game/tuning at 0x005fe990 (0xbf0 bytes).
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
SHARED(func_005FEAF8, func_005B6BD8);
SHARED(func_005FEB70, func_005B6C50);
SHARED(func_005FEC30, func_005B6D10);
SHARED(func_005FEC80, func_005B6D60);
SHARED(func_005FED68, func_01_0064EF90);
SHARED(func_005FEDB0, func_005B6E50);
SHARED(func_005FF050, func_005B70F0);
SHARED(func_005FF458, func_01_0064F680);
SHARED(func_005FF4A0, func_01_0064F6C8);
SHARED(func_005FF570, func_01_0064F798);
