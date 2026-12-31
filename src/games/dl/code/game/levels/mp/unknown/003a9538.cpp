// Level image mp, .text piece unknown/003a9538 at 0x003a9538 (0x6c48 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. SHARED(name,
// shared_name) marks one that other level images have too: decompile it once, in
// code/game/levels/shared/. The build links the compiled function, or the split's
// assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

SHARED(UpdateMoby_775__FP12MobyInstance, UpdateMoby_775__FP12MobyInstance);
SHARED(func_003A97E0, func_003A97E0);
SHARED(func_003AA358, func_003AA358);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/unknown/003a9538", func_003AA918);
SHARED(func_003AA928, func_003AA928);
SHARED(func_003AA9B0, func_003AA9B0);
SHARED(func_003AAA50, func_003AAA50);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/unknown/003a9538", func_003AACC0);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/unknown/003a9538", func_003AACE8);
SHARED(func_003AAE38, func_003AAE38);
SHARED(func_003AAE90, func_003AAE90);
SHARED(func_003AAEF8, func_003AAEF8);
SHARED(func_003AAF58, func_003AAF58);
SHARED(func_003AAFC0, func_003AAFC0);
SHARED(func_003AB470, func_003AB470);
SAME_AS_BOOT(func_003ABCA0, Spawn_Moby1007);
SHARED(UpdateMoby_1007__FP12MobyInstance, UpdateMoby_1007__FP12MobyInstance);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/unknown/003a9538", func_003AC030);
SHARED(func_003AC050, func_003AC050);
SHARED(func_003AC938, func_003AC938);
SHARED(func_003ACC88, func_003ACC88);
SHARED(func_003ACEB0, func_003ACEB0);
SHARED(func_003ACF38, func_003ACF38);
SHARED(func_003ACF58, func_003ACF58);
SHARED(func_003ACF88, func_003ACF88);
SHARED(func_003AE818, func_003AE818);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/unknown/003a9538", func_003AEAE8);
SHARED(func_003AEAF8, func_003AEAF8);
SHARED(func_003AEB88, func_003AEB88);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/unknown/003a9538", func_003AEBC0);
SAME_AS_BOOT(UpdateMoby_3137__FP12MobyInstance, UpdateMoby_3137);
SAME_AS_BOOT(func_003AF098, M3137_SpawnDeathSmoke);
SAME_AS_BOOT(func_003AF670, M3137_SpawnDeathSoot);
SAME_AS_BOOT(func_003AFC80, M3137_SpawnDeathAsh);
SAME_AS_BOOT(func_003AFE98, M3137_SpawnDeathIce);
SAME_AS_BOOT(func_003B00A8, M3137_DeltMobyRGBA);
SAME_AS_BOOT(func_003B0178, func_00438C80);
