// Level image 11, .text piece unknown/00448428 at 0x00448428 (0x2eb0 bytes).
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
SHARED(func_00449148, func_0041B270);
SAME_AS_BOOT(func_00449318, M7326_Init);
SAME_AS_BOOT(func_00449760, M7326_SetColorsByType);
SAME_AS_BOOT(func_00449880, M7326_SpawnSmoke);
SAME_AS_BOOT(func_00449B60, M7326_SmokeCluster);
SAME_AS_BOOT(func_00449D38, M7326_CollisionRockEffect);
SAME_AS_BOOT(func_0044A030, M7326_ConcreteEffectByPos);
SAME_AS_BOOT(UpdateMoby_7326__FP12MobyInstance, UpdateMoby_7326);
INCLUDE_ASM("build/levels/11/asm/nonmatchings/unknown/00448428", func_0044A6A8);
SHARED(func_0044A6C8, func_0041C7F0);
SAME_AS_BOOT(func_0044A830, func_00459750);
SHARED(func_0044A838, func_0041C960);
SHARED(func_0044A950, func_0041CA78);
SHARED(func_0044AA10, func_0041CB38);
SHARED(func_0044ADC8, func_0041CEF0);
SAME_AS_BOOT(func_0044AFC8, M9532_DamageSphere);
SAME_AS_BOOT(func_0044B0B0, M8076_Init);
SAME_AS_BOOT(func_0044B2B8, mode_creditsInit);
