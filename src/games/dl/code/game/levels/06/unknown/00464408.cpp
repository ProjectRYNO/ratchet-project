// Level image 06, .text piece unknown/00464408 at 0x00464408 (0x2eb0 bytes).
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
SHARED(func_00465128, func_0041B270);
SAME_AS_BOOT(func_004652F8, M7326_Init);
SAME_AS_BOOT(func_00465740, M7326_SetColorsByType);
SAME_AS_BOOT(func_00465860, M7326_SpawnSmoke);
SAME_AS_BOOT(func_00465B40, M7326_SmokeCluster);
SAME_AS_BOOT(func_00465D18, M7326_CollisionRockEffect);
SAME_AS_BOOT(func_00466010, M7326_ConcreteEffectByPos);
SAME_AS_BOOT(UpdateMoby_7326__FP12MobyInstance, UpdateMoby_7326);
INCLUDE_ASM("build/levels/06/asm/nonmatchings/unknown/00464408", func_00466688);
SHARED(func_004666A8, func_0041C7F0);
SAME_AS_BOOT(func_00466810, func_00459750);
SHARED(func_00466818, func_0041C960);
SHARED(func_00466930, func_0041CA78);
SHARED(func_004669F0, func_0041CB38);
SHARED(func_00466DA8, func_0041CEF0);
SAME_AS_BOOT(func_00466FA8, M9532_DamageSphere);
SAME_AS_BOOT(func_00467090, M8076_Init);
SAME_AS_BOOT(func_00467298, mode_creditsInit);
