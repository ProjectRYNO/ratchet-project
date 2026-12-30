// Level image 10, .text piece unknown/00434e38 at 0x00434e38 (0x2eb0 bytes).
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
SHARED(func_00435B58, func_0041B270);
SAME_AS_BOOT(func_00435D28, M7326_Init);
SAME_AS_BOOT(func_00436170, M7326_SetColorsByType);
SAME_AS_BOOT(func_00436290, M7326_SpawnSmoke);
SAME_AS_BOOT(func_00436570, M7326_SmokeCluster);
SAME_AS_BOOT(func_00436748, M7326_CollisionRockEffect);
SAME_AS_BOOT(func_00436A40, M7326_ConcreteEffectByPos);
SAME_AS_BOOT(UpdateMoby_7326__FP12MobyInstance, UpdateMoby_7326);
INCLUDE_ASM("build/levels/10/asm/nonmatchings/unknown/00434e38", func_004370B8);
SHARED(func_004370D8, func_0041C7F0);
SAME_AS_BOOT(func_00437240, func_00459750);
SHARED(func_00437248, func_0041C960);
SHARED(func_00437360, func_0041CA78);
SHARED(func_00437420, func_0041CB38);
SHARED(func_004377D8, func_0041CEF0);
SAME_AS_BOOT(func_004379D8, M9532_DamageSphere);
SAME_AS_BOOT(func_00437AC0, M8076_Init);
SAME_AS_BOOT(func_00437CC8, mode_creditsInit);
