// Level image 01, .text piece unknown/003de2e0 at 0x003de2e0 (0x1940 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. SHARED(name,
// shared_name) marks one that other level images have too: decompile it once, in
// code/game/levels/shared/. The build links the compiled function, or the split's
// assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

SAME_AS_BOOT(func_003DE2E0, Spawn_Moby1007);
SHARED(UpdateMoby_1007__FP12MobyInstance, UpdateMoby_1007__FP12MobyInstance);
SAME_AS_BOOT(UpdateMoby_3137__FP12MobyInstance, UpdateMoby_3137);
SAME_AS_BOOT(func_003DEB38, M3137_SpawnDeathSmoke);
SAME_AS_BOOT(func_003DF110, M3137_SpawnDeathSoot);
SAME_AS_BOOT(func_003DF720, M3137_SpawnDeathAsh);
SAME_AS_BOOT(func_003DF938, M3137_SpawnDeathIce);
SAME_AS_BOOT(func_003DFB48, M3137_DeltMobyRGBA);
SAME_AS_BOOT(func_003DFC18, func_00438C80);
