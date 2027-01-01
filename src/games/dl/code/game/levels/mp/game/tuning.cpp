// Level image mp, .text piece game/tuning at 0x005b6a70 (0xaa0 bytes).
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
SHARED(func_005B6BD8, func_005B6BD8);
SHARED(func_005B6C50, func_005B6C50);
SHARED(func_005B6D10, func_005B6D10);
SHARED(func_005B6D60, func_005B6D60);
SAME_AS_BOOT(func_005B6E48, func_00438C80);
SHARED(func_005B6E50, func_005B6E50);
SHARED(func_005B70F0, func_005B70F0);
JUNK_ASM(func_005B74F8,
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x20\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x90\n");
