// Level image 02, .text piece unknown/004460f0 at 0x004460f0 (0x2eb0 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. SHARED(name,
// shared_name) marks one that other level images have too: decompile it once, in
// code/game/levels/shared/. The build links the compiled function, or the split's
// assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

SHARED(UpdateMoby_7257__FP12MobyInstance, UpdateMoby_7257__FP12MobyInstance);
SHARED(func_00446E10, func_0041B270);
SAME_AS_BOOT(func_00446FE0, M7326_Init);
SAME_AS_BOOT(func_00447428, M7326_SetColorsByType);
SAME_AS_BOOT(func_00447548, M7326_SpawnSmoke);
SAME_AS_BOOT(func_00447828, M7326_SmokeCluster);
SAME_AS_BOOT(func_00447A00, M7326_CollisionRockEffect);
SAME_AS_BOOT(func_00447CF8, M7326_ConcreteEffectByPos);
SAME_AS_BOOT(UpdateMoby_7326__FP12MobyInstance, UpdateMoby_7326);
INCLUDE_ASM("build/levels/02/asm/nonmatchings/unknown/004460f0", func_00448370);
SHARED(func_00448390, func_0041C7F0);
SAME_AS_BOOT(func_004484F8, func_00459750);
SHARED(func_00448500, func_0041C960);
SHARED(func_00448618, func_0041CA78);
SHARED(func_004486D8, func_0041CB38);
SHARED(func_00448A90, func_0041CEF0);
SAME_AS_BOOT(func_00448C90, M9532_DamageSphere);
SAME_AS_BOOT(func_00448D78, M8076_Init);
SAME_AS_BOOT(func_00448F80, mode_creditsInit);
