// Level image 15, .text piece unknown/004062e8 at 0x004062e8 (0x2848 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. SHARED(name,
// shared_name) marks one that other level images have too: decompile it once, in
// code/game/levels/shared/. The build links the compiled function, or the split's
// assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

SAME_AS_BOOT(func_004062E8, Spawn_Moby1007);
SHARED(UpdateMoby_1007__FP12MobyInstance, UpdateMoby_1007__FP12MobyInstance);
INCLUDE_ASM("build/levels/15/asm/nonmatchings/unknown/004062e8", func_00406678);
SHARED(func_00406698, func_003AC050);
SHARED(func_00406F80, func_003AC938);
SHARED(func_004072D0, func_003ACC88);
SHARED(func_004074F8, func_003ACEB0);
SAME_AS_BOOT(UpdateMoby_3137__FP12MobyInstance, UpdateMoby_3137);
SAME_AS_BOOT(func_00407A48, M3137_SpawnDeathSmoke);
SAME_AS_BOOT(func_00408020, M3137_SpawnDeathSoot);
SAME_AS_BOOT(func_00408630, M3137_SpawnDeathAsh);
SAME_AS_BOOT(func_00408848, M3137_SpawnDeathIce);
SAME_AS_BOOT(func_00408A58, M3137_DeltMobyRGBA);
SAME_AS_BOOT(func_00408B28, func_00438C80);
