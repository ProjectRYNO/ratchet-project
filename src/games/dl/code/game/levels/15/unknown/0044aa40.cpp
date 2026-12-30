// Level image 15, .text piece unknown/0044aa40 at 0x0044aa40 (0x2eb0 bytes).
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
SHARED(func_0044B760, func_0041B270);
SAME_AS_BOOT(func_0044B930, M7326_Init);
SAME_AS_BOOT(func_0044BD78, M7326_SetColorsByType);
SAME_AS_BOOT(func_0044BE98, M7326_SpawnSmoke);
SAME_AS_BOOT(func_0044C178, M7326_SmokeCluster);
SAME_AS_BOOT(func_0044C350, M7326_CollisionRockEffect);
SAME_AS_BOOT(func_0044C648, M7326_ConcreteEffectByPos);
SAME_AS_BOOT(UpdateMoby_7326__FP12MobyInstance, UpdateMoby_7326);
INCLUDE_ASM("build/levels/15/asm/nonmatchings/unknown/0044aa40", func_0044CCC0);
SHARED(func_0044CCE0, func_0041C7F0);
SAME_AS_BOOT(func_0044CE48, func_00459750);
SHARED(func_0044CE50, func_0041C960);
SHARED(func_0044CF68, func_0041CA78);
SHARED(func_0044D028, func_0041CB38);
SHARED(func_0044D3E0, func_0041CEF0);
SAME_AS_BOOT(func_0044D5E0, M9532_DamageSphere);
SAME_AS_BOOT(func_0044D6C8, M8076_Init);
SAME_AS_BOOT(func_0044D8D0, mode_creditsInit);
