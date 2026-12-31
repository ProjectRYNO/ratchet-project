// Level image 10, .text piece game/tuning at 0x0060c4c8 (0xb70 bytes).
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
SHARED(func_0060C630, func_005B6BD8);
SHARED(func_0060C6A8, func_005B6C50);
SHARED(func_0060C768, func_005B6D10);
SHARED(func_0060C7B8, func_005B6D60);
SAME_AS_BOOT(func_0060C8A0, func_00438C80);
SHARED(func_0060C8A8, func_005B6E50);
SHARED(func_0060CB48, func_005B70F0);
SAME_AS_BOOT(func_0060CF50, func_00438C80);
SHARED(func_0060CF58, func_01_0064F6C8);
SHARED(func_0060D028, func_01_0064F798);
