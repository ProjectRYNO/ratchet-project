// Level image 01, .text piece game/update/moby3303 at 0x003dfda0 (0x54c8 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. SHARED(name,
// shared_name) marks one that other level images have too: decompile it once, in
// code/game/levels/shared/. The build links the compiled function, or the split's
// assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

SAME_AS_BOOT(UpdateMoby_3303, UpdateMoby_3303);
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/update/moby3303", func_003E0AB0);
SAME_AS_BOOT(M3303_InitDust, M3303_InitDust);
SAME_AS_BOOT(M3303_DrawDust, M3303_DrawDust);
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/update/moby3303", M3303_EffectValidForHP__Fv);
SAME_AS_BOOT(M3303_AddSparkleEmitter, M3303_AddSparkleEmitter);
SAME_AS_BOOT(M3303_UpdateSparkleEmitters, M3303_UpdateSparkleEmitters);
SAME_AS_BOOT(M3303_AddSparkle, M3303_AddSparkle);
SAME_AS_BOOT(M3303_UpdateSparkles, M3303_UpdateSparkles);
SAME_AS_BOOT(M3303_DrawSparkles, M3303_DrawSparkles);
SAME_AS_BOOT(M3303_DrawFX, M3303_DrawFX);
SAME_AS_BOOT(M3303_AddMyBoltExp, M3303_AddMyBoltExp);
SAME_AS_BOOT(M3303_UpdateMyBoltExp, M3303_UpdateMyBoltExp);
SAME_AS_BOOT(M3303_DrawMyBoltExp, M3303_DrawMyBoltExp);
SAME_AS_BOOT(M3303_DrawBoltExp, M3303_DrawBoltExp);
SAME_AS_BOOT(M3303_CapBolt, M3303_CapBolt);
SAME_AS_BOOT(M3303_DrawBolt, M3303_DrawBolt);
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/update/moby3303", func_003E2578);
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/update/moby3303", func_003E25D8);
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/update/moby3303", func_003E28C8);
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/update/moby3303", func_003E2928);
SAME_AS_BOOT(UpdateMoby_3709__FP12MobyInstance, FUN_0042bd60);
