// Level image 00, .text piece game/update/moby9479 at 0x005699f0 (0x1848 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. SHARED(name,
// shared_name) marks one that other level images have too: decompile it once, in
// code/game/levels/shared/. The build links the compiled function, or the split's
// assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

SAME_AS_BOOT(SpawnMoby_9479s, SpawnMoby_9479s);
SAME_AS_BOOT(func_00569C80, func_00459750);
SAME_AS_BOOT(UpdateMoby_3137__FP12MobyInstance, UpdateMoby_3137);
SAME_AS_BOOT(func_0056A150, M3137_SpawnDeathSmoke);
SAME_AS_BOOT(func_0056A728, M3137_SpawnDeathSoot);
SAME_AS_BOOT(func_0056AD38, M3137_SpawnDeathAsh);
SAME_AS_BOOT(func_0056AF50, M3137_SpawnDeathIce);
SAME_AS_BOOT(func_0056B160, M3137_DeltMobyRGBA);
SAME_AS_BOOT(func_0056B230, func_00438C80);
