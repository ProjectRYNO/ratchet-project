// Level image mp, .text piece game/update/moby4249 at 0x003c6bb0 (0x8a60 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. The build links
// boot's compiled function, or the split's assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

SAME_AS_BOOT(mpFlockRotateAngTowardAng, mpFlockRotateAngTowardAng);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby4249", func_003C6C20);
SAME_AS_BOOT(M4249_IsMobyAnEnemy, M4249_IsMobyAnEnemy);
SAME_AS_BOOT(M4249_ImpactFX, M4249_ImpactFX);
SAME_AS_BOOT(M4249_IgnoreMoby, M4249_IgnoreMoby);
SAME_AS_BOOT(M4249_Death, M4249_Death);
SAME_AS_BOOT(M4249_Detonate__FP12MobyInstanceP4Heroc, FUN_00415f40);
SAME_AS_BOOT(M4249_SetStateDetonate, M4249_SetStateDetonate);
SAME_AS_BOOT(M4249_UpdateStickPos__FP12MobyInstance, func_00448F90);
SAME_AS_BOOT(M4249_FX_InitStrand, M4249_FX_InitStrand);
SAME_AS_BOOT(M4249_FX_UpdateTangent__FP23FXU_CubicLineEndPoint_tiG4vec4T2ff, func_0043D930);
SAME_AS_BOOT(M4249_FX_InitLightning, M4249_FX_InitLightning);
SAME_AS_BOOT(M4249_PostFX_Draw, M4249_PostFX_Draw);
SAME_AS_BOOT(func_003CA1B8, FUN_00417038);
SAME_AS_BOOT(func_003CD618, func_0043D930);
SAME_AS_BOOT(func_003CD620, FUN_0041a4a0);
SAME_AS_BOOT(Spawn_Moby4249_mine, Spawn_Moby4249_mine);
SAME_AS_BOOT(M4249_FindMineMoby__Fii, M4249_FindMineMoby);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby4249", M4249_MineShotMsg__FP20tNW_ShotSpawnMessage);
SAME_AS_BOOT(M4249_GetGround, M4249_GetGround);
SAME_AS_BOOT(M4249_AddRelativeZ, M4249_AddRelativeZ);
SAME_AS_BOOT(M4249_RelativeZ, M4249_RelativeZ);
SAME_AS_BOOT(M4249_KillRelativeZVel, M4249_KillRelativeZVel);
SAME_AS_BOOT(M4249_WaterExplode, M4249_WaterExplode);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby4249", func_003CE868);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby4249", UpdateMoby_4261__FP12MobyInstance);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby4249", func_003CF278);
