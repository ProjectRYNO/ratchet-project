// Level image 00, .text piece unknown/00570e88 at 0x00570e88 (0x3e78 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. SHARED(name,
// shared_name) marks one that other level images have too: decompile it once, in
// code/game/levels/shared/. The build links the compiled function, or the split's
// assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

SAME_AS_BOOT(func_00570E88, _167_DrawMesh);
SAME_AS_BOOT(func_00571848, _167_CreatePartFx);
SHARED(func_00571EC0, func_003A3038);
SAME_AS_BOOT(UpdateMoby_3303__FP12MobyInstance, UpdateMoby_3303);
SHARED(func_00573220, func_003B1010);
SAME_AS_BOOT(func_00573468, M3303_InitDust);
SAME_AS_BOOT(func_00573530, M3303_DrawDust);
SHARED(M3303_EffectValidForHP__Fv, M3303_EffectValidForHP__Fv);
SAME_AS_BOOT(func_00573708, M3303_AddSparkleEmitter);
SAME_AS_BOOT(func_00573870, M3303_UpdateSparkleEmitters);
SAME_AS_BOOT(func_00573AC0, M3303_AddSparkle);
SAME_AS_BOOT(func_00573BD8, M3303_UpdateSparkles);
SAME_AS_BOOT(func_00573D18, M3303_DrawSparkles);
SAME_AS_BOOT(func_00573E00, M3303_DrawFX);
SAME_AS_BOOT(func_00573F38, M3303_AddMyBoltExp);
SAME_AS_BOOT(func_005740A8, M3303_UpdateMyBoltExp);
SAME_AS_BOOT(func_005743A0, M3303_DrawMyBoltExp);
SAME_AS_BOOT(func_00574508, M3303_DrawBoltExp);
SAME_AS_BOOT(func_005746B8, M3303_CapBolt);
SAME_AS_BOOT(func_005746E0, M3303_DrawBolt);
INCLUDE_ASM("build/levels/00/asm/nonmatchings/unknown/00570e88", func_00574CE8);
