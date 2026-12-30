// Level image 01, .text piece unknown/006207c8 at 0x006207c8 (0x25c0 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. SHARED(name,
// shared_name) marks one that other level images have too: decompile it once, in
// code/game/levels/shared/. The build links the compiled function, or the split's
// assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

SHARED(func_006207C8, func_00589148);
SHARED(func_006208D0, func_00589250);
SHARED(func_006209D8, func_00589358);
SHARED(func_00620A60, func_005893E0);
SHARED(func_00620AB0, func_00589430);
SHARED(func_006223A8, func_0058AD28);
SHARED(func_00622660, func_0058AFE0);
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/006207c8", func_00622C10);
