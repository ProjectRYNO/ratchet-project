// Level image 14, .text piece game/update at 0x005ee5b0 (0x1308 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. SHARED(name,
// shared_name) marks one that other level images have too: decompile it once, in
// code/game/levels/shared/. The build links the compiled function, or the split's
// assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

SAME_AS_BOOT(HideMobysForScene, HideMobysForScene);
SAME_AS_BOOT(mode_sceneInit, mode_sceneInit);
SAME_AS_BOOT(mode_sceneUnInit, mode_sceneUnInit);
SAME_AS_BOOT(func_005EF028, func_00459750);
SHARED(func_005EF030, func_005996D8);
SHARED(func_005EF218, func_005998C0);
SHARED(func_005EF840, func_01_00631C70);
SHARED(func_005EF888, func_00599EE8);
