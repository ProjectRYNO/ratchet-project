// Level image 01, .text piece unknown/0042c730 at 0x0042c730 (0x49d0 bytes).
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
SHARED(func_0042D450, func_0041B270);
SAME_AS_BOOT(func_0042D620, M7326_Init);
SAME_AS_BOOT(func_0042DA68, M7326_SetColorsByType);
SAME_AS_BOOT(func_0042DB88, M7326_SpawnSmoke);
SAME_AS_BOOT(func_0042DE68, M7326_SmokeCluster);
SAME_AS_BOOT(func_0042E040, M7326_CollisionRockEffect);
SAME_AS_BOOT(func_0042E338, M7326_ConcreteEffectByPos);
SAME_AS_BOOT(UpdateMoby_7326__FP12MobyInstance, UpdateMoby_7326);
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/0042c730", func_0042E9B0);
SHARED(func_0042E9D0, func_0041C7F0);
SAME_AS_BOOT(func_0042EB38, func_00459750);
SHARED(func_0042EB40, func_0041C960);
SHARED(func_0042EC58, func_0041CA78);
SHARED(func_0042ED18, func_0041CB38);
SHARED(func_0042F0D0, func_0041CEF0);
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/0042c730", func_0042F2D0);
SHARED(func_0042F2F0, func_0048E758);
SHARED(func_0042F678, func_0048EAE0);
SHARED(func_00430050, func_0048F4B8);
SHARED(func_004302D0, func_0048F738);
SHARED(func_00430348, func_0048F7B0);
SHARED(func_00430548, func_0048F9B0);
SHARED(func_00430D08, func_00490170);
SAME_AS_BOOT(func_00430DF0, M9532_DamageSphere);
SAME_AS_BOOT(func_00430ED8, M8076_Init);
SAME_AS_BOOT(func_004310E0, mode_creditsInit);
