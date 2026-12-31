// Level image 08, .text piece unknown/0043e108 at 0x0043e108 (0x2eb0 bytes).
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
SHARED(func_0043EE28, func_0041B270);
SAME_AS_BOOT(func_0043EFF8, M7326_Init);
SAME_AS_BOOT(func_0043F440, M7326_SetColorsByType);
SAME_AS_BOOT(func_0043F560, M7326_SpawnSmoke);
SAME_AS_BOOT(func_0043F840, M7326_SmokeCluster);
SAME_AS_BOOT(func_0043FA18, M7326_CollisionRockEffect);
SAME_AS_BOOT(func_0043FD10, M7326_ConcreteEffectByPos);
SAME_AS_BOOT(UpdateMoby_7326__FP12MobyInstance, UpdateMoby_7326);
INCLUDE_ASM("build/levels/08/asm/nonmatchings/unknown/0043e108", func_00440388);
SHARED(func_004403A8, func_0041C7F0);
SAME_AS_BOOT(func_00440510, func_00459750);
SHARED(func_00440518, func_0041C960);
SHARED(func_00440630, func_0041CA78);
SHARED(func_004406F0, func_0041CB38);
SHARED(func_00440AA8, func_0041CEF0);
SAME_AS_BOOT(func_00440CA8, M9532_DamageSphere);
SAME_AS_BOOT(func_00440D90, M8076_Init);
SAME_AS_BOOT(func_00440F98, mode_creditsInit);
