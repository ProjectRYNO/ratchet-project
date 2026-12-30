// Level image 00, .text piece game/update/moby4249 at 0x00578da8 (0x5ee0 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. SHARED(name,
// shared_name) marks one that other level images have too: decompile it once, in
// code/game/levels/shared/. The build links the compiled function, or the split's
// assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

SAME_AS_BOOT(M4249_IsMobyAnEnemy, M4249_IsMobyAnEnemy);
SAME_AS_BOOT(func_00579128, M4249_ImpactFX);
SAME_AS_BOOT(func_00579428, M4249_IgnoreMoby);
SAME_AS_BOOT(func_00579468, M4249_Death);
SAME_AS_BOOT(M4249_Detonate__FP12MobyInstanceP4Heroc, FUN_00415f40);
SAME_AS_BOOT(func_0057A320, M4249_SetStateDetonate);
SAME_AS_BOOT(func_0057A460, func_00448F90);
SAME_AS_BOOT(func_0057A468, M4249_FX_InitStrand);
SAME_AS_BOOT(func_0057A4F8, func_0043D930);
SAME_AS_BOOT(func_0057A500, M4249_FX_InitLightning);
SAME_AS_BOOT(func_0057A528, M4249_PostFX_Draw);
SAME_AS_BOOT(func_0057A5D8, FUN_00417038);
SAME_AS_BOOT(func_0057DA38, func_0043D930);
SAME_AS_BOOT(func_0057DA40, FUN_0041a4a0);
SAME_AS_BOOT(Spawn_Moby4249_mine, Spawn_Moby4249_mine);
SAME_AS_BOOT(M4249_FindMineMoby, M4249_FindMineMoby);
SHARED(M4249_MineShotMsg__FP20tNW_ShotSpawnMessage, M4249_MineShotMsg__FP20tNW_ShotSpawnMessage);
SAME_AS_BOOT(func_0057E480, M4249_GetGround);
SAME_AS_BOOT(func_0057E580, M4249_AddRelativeZ);
SAME_AS_BOOT(func_0057E618, M4249_RelativeZ);
SAME_AS_BOOT(func_0057E6B0, M4249_KillRelativeZVel);
SAME_AS_BOOT(func_0057E750, M4249_WaterExplode);
