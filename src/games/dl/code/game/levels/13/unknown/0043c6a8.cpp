// Level image 13, .text piece unknown/0043c6a8 at 0x0043c6a8 (0x3c18 bytes).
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
SHARED(func_0043D3C8, func_0041B270);
SAME_AS_BOOT(func_0043D598, M7326_Init);
SAME_AS_BOOT(func_0043D9E0, M7326_SetColorsByType);
SAME_AS_BOOT(func_0043DB00, M7326_SpawnSmoke);
SAME_AS_BOOT(func_0043DDE0, M7326_SmokeCluster);
SAME_AS_BOOT(func_0043DFB8, M7326_CollisionRockEffect);
SAME_AS_BOOT(func_0043E2B0, M7326_ConcreteEffectByPos);
SAME_AS_BOOT(UpdateMoby_7326__FP12MobyInstance, UpdateMoby_7326);
INCLUDE_ASM("build/levels/13/asm/nonmatchings/unknown/0043c6a8", func_0043E928);
SHARED(func_0043E948, func_0041C7F0);
SAME_AS_BOOT(func_0043EAB0, func_00459750);
SHARED(func_0043EAB8, func_0041C960);
SHARED(func_0043EBD0, func_0041CA78);
SHARED(func_0043EC90, func_0041CB38);
SHARED(func_0043F048, func_0041CEF0);
SHARED(func_0043F248, func_01_00484D38);
SHARED(func_0043F650, func_01_00485140);
INCLUDE_ASM("build/levels/13/asm/nonmatchings/unknown/0043c6a8", func_0043FFA8);
SAME_AS_BOOT(func_00440098, M8076_Init);
SAME_AS_BOOT(func_004402A0, mode_creditsInit);
