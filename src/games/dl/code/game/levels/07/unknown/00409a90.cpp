// Level image 07, .text piece unknown/00409a90 at 0x00409a90 (0x2848 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. SHARED(name,
// shared_name) marks one that other level images have too: decompile it once, in
// code/game/levels/shared/. The build links the compiled function, or the split's
// assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

SAME_AS_BOOT(func_00409A90, Spawn_Moby1007);
SHARED(UpdateMoby_1007__FP12MobyInstance, UpdateMoby_1007__FP12MobyInstance);
INCLUDE_ASM("build/levels/07/asm/nonmatchings/unknown/00409a90", func_00409E20);
SHARED(func_00409E40, func_003AC050);
SHARED(func_0040A728, func_003AC938);
SHARED(func_0040AA78, func_003ACC88);
SHARED(func_0040ACA0, func_003ACEB0);
SAME_AS_BOOT(UpdateMoby_3137__FP12MobyInstance, UpdateMoby_3137);
SAME_AS_BOOT(func_0040B1F0, M3137_SpawnDeathSmoke);
SAME_AS_BOOT(func_0040B7C8, M3137_SpawnDeathSoot);
SAME_AS_BOOT(func_0040BDD8, M3137_SpawnDeathAsh);
SAME_AS_BOOT(func_0040BFF0, M3137_SpawnDeathIce);
SAME_AS_BOOT(func_0040C200, M3137_DeltMobyRGBA);
SAME_AS_BOOT(func_0040C2D0, func_00438C80);
