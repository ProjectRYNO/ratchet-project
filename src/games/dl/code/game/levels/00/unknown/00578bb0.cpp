// Level image 00, .text piece unknown/00578bb0 at 0x00578bb0 (0x1f8 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. SHARED(name,
// shared_name) marks one that other level images have too: decompile it once, in
// code/game/levels/shared/. The build links the compiled function, or the split's
// assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

INCLUDE_ASM("build/levels/00/asm/nonmatchings/unknown/00578bb0", func_00578BB0);
SAME_AS_BOOT(func_00578D30, mpFlockRotateAngTowardAng);
SAME_AS_BOOT(func_00578DA0, func_0043D930);
