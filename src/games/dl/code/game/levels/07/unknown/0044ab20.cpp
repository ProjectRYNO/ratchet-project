// Level image 07, .text piece unknown/0044ab20 at 0x0044ab20 (0x2eb0 bytes).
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
SHARED(func_0044B840, func_0041B270);
SAME_AS_BOOT(func_0044BA10, M7326_Init);
SAME_AS_BOOT(func_0044BE58, M7326_SetColorsByType);
SAME_AS_BOOT(func_0044BF78, M7326_SpawnSmoke);
SAME_AS_BOOT(func_0044C258, M7326_SmokeCluster);
SAME_AS_BOOT(func_0044C430, M7326_CollisionRockEffect);
SAME_AS_BOOT(func_0044C728, M7326_ConcreteEffectByPos);
SAME_AS_BOOT(UpdateMoby_7326__FP12MobyInstance, UpdateMoby_7326);
INCLUDE_ASM("build/levels/07/asm/nonmatchings/unknown/0044ab20", func_0044CDA0);
SHARED(func_0044CDC0, func_0041C7F0);
SAME_AS_BOOT(func_0044CF28, func_00459750);
SHARED(func_0044CF30, func_0041C960);
SHARED(func_0044D048, func_0041CA78);
SHARED(func_0044D108, func_0041CB38);
SHARED(func_0044D4C0, func_0041CEF0);
SAME_AS_BOOT(func_0044D6C0, M9532_DamageSphere);
SAME_AS_BOOT(func_0044D7A8, M8076_Init);
SAME_AS_BOOT(func_0044D9B0, mode_creditsInit);
