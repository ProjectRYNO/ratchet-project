// Level image mp, .text piece game/astrm/ee/src/gadgetcache at 0x004add60 (0xc80 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. SHARED(name,
// shared_name) marks one that other level images have too: decompile it once, in
// code/game/levels/shared/. The build links the compiled function, or the split's
// assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

SAME_AS_BOOT(gadgetCacheUpdateSlot, gadgetCacheUpdateSlot);
SAME_AS_BOOT(gadgetCacheCallback_Load, gadgetCacheCallback_Load);
SAME_AS_BOOT(gadgetCacheCallback_Unload, gadgetCacheCallback_Unload);
SHARED(func_004ADFB0, func_004ADFB0);
SAME_AS_BOOT(Reset___dupe2, Reset___dupe2);
SAME_AS_BOOT(Load___dupe2, Load___dupe2);
SAME_AS_BOOT(Process___dupe2, Process___dupe2);
SAME_AS_BOOT(IsLoaded, IsLoaded);
SHARED(func_004AE400, func_004AE400);
SHARED(func_004AE468, func_004AE468);
SHARED(func_004AE470, func_004AE470);
SHARED(func_004AE4D0, func_004AE4D0);
