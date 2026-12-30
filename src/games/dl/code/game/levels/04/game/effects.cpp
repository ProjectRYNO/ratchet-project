// Level image 04, .text piece game/effects at 0x0050f178 (0xab0 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. SHARED(name,
// shared_name) marks one that other level images have too: decompile it once, in
// code/game/levels/shared/. The build links the compiled function, or the split's
// assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

SAME_AS_BOOT(FX_DrawCamFacingPoly, FX_DrawCamFacingPoly);
SHARED(func_0050F6F0, func_004D6850);
SHARED(func_0050F720, func_004D6880);
SHARED(func_0050FB48, func_004D6CA8);
SHARED(func_0050FB60, func_004D6CC0);
SHARED(func_0050FBB0, func_004D6D10);
