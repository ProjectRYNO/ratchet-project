// Level image 04, .text piece unknown/005660b8 at 0x005660b8 (0x2f8 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. SHARED(name,
// shared_name) marks one that other level images have too: decompile it once, in
// code/game/levels/shared/. The build links the compiled function, or the split's
// assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

SHARED(func_005660B8, func_0051F4A8);
SHARED(func_00566240, func_0051F630);
SAME_AS_BOOT(func_005663A8, func_00438C80);
