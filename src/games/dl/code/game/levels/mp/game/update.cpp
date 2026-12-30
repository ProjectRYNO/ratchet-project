// Level image mp, .text piece game/update at 0x00598c58 (0x12c0 bytes).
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
SAME_AS_BOOT(func_005996D0, func_00459750);
SHARED(func_005996D8, func_005996D8);
SHARED(func_005998C0, func_005998C0);
SHARED(func_00599EE8, func_00599EE8);
