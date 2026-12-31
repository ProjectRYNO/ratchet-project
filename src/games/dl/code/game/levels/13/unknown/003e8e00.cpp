// Level image 13, .text piece unknown/003e8e00 at 0x003e8e00 (0x1940 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. SHARED(name,
// shared_name) marks one that other level images have too: decompile it once, in
// code/game/levels/shared/. The build links the compiled function, or the split's
// assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

SAME_AS_BOOT(func_003E8E00, Spawn_Moby1007);
SHARED(UpdateMoby_1007__FP12MobyInstance, UpdateMoby_1007__FP12MobyInstance);
SAME_AS_BOOT(UpdateMoby_3137__FP12MobyInstance, UpdateMoby_3137);
SAME_AS_BOOT(func_003E9658, M3137_SpawnDeathSmoke);
SAME_AS_BOOT(func_003E9C30, M3137_SpawnDeathSoot);
SAME_AS_BOOT(func_003EA240, M3137_SpawnDeathAsh);
SAME_AS_BOOT(func_003EA458, M3137_SpawnDeathIce);
SAME_AS_BOOT(func_003EA668, M3137_DeltMobyRGBA);
SAME_AS_BOOT(func_003EA738, func_00438C80);
