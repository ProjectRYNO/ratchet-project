// Level image mp, .text piece game/update/moby4265 at 0x003ff000 (0x6950 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. The build links
// boot's compiled function, or the split's assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

SAME_AS_BOOT(M4265_AddGadgetXP, M4265_AddGadgetXP);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby4265", M4265_GetTeam__FP4Hero);
SAME_AS_BOOT(M4265_GetHoloshieldDuration__Fi, FUN_004332b0);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby4265", SpawnMoby_4265__FP12MobyInstanceP4HeroG4vec4T2fb);
SAME_AS_BOOT(M4265_DoneGrowing, M4265_DoneGrowing);
SAME_AS_BOOT(M4265_GrowShield, M4265_GrowShield);
SAME_AS_BOOT(M4265_AdjustPosVsGround, M4265_AdjustPosVsGround);
SAME_AS_BOOT(M4265_AddScrollSpeed, M4265_AddScrollSpeed);
SAME_AS_BOOT(M4265_CreatePointLight, M4265_CreatePointLight);
SAME_AS_BOOT(M4265_BsphereCheck, M4265_BsphereCheck);
SAME_AS_BOOT(M4265_SpawnShotParts, M4265_SpawnShotParts);
SAME_AS_BOOT(M4265_ApplyImpact, M4265_ApplyImpact);
SAME_AS_BOOT(M4265_CheckCollisions__FP12MobyInstance, FUN_004339c0);
SAME_AS_BOOT(M4265_SpawnElecPart, M4265_SpawnElecPart);
SAME_AS_BOOT(UpdateMoby_4265__FP12MobyInstance, FUN_00433f30);
SAME_AS_BOOT(M4265_SetupStripColor, M4265_SetupStripColor);
SAME_AS_BOOT(M4265_SetupStripSTs, M4265_SetupStripSTs);
SAME_AS_BOOT(M4265_GetStripVerts, M4265_GetStripVerts);
SAME_AS_BOOT(M4265_SetupStripVerts, M4265_SetupStripVerts);
SAME_AS_BOOT(M4265_SetupQuadVerts, M4265_SetupQuadVerts);
SAME_AS_BOOT(M4265_PostFX_Layer01, M4265_PostFX_Layer01);
SAME_AS_BOOT(M4265_PostFX_HitLayer01, M4265_PostFX_HitLayer01);
SAME_AS_BOOT(M4265_DrawFlyingBall, M4265_DrawFlyingBall);
SAME_AS_BOOT(M4265_DrawParticleTrail, M4265_DrawParticleTrail);
SAME_AS_BOOT(M4265_AddHoloShield, M4265_AddHoloShield);
SAME_AS_BOOT(M4265_HoloShieldCacheFull, M4265_HoloShieldCacheFull);
SAME_AS_BOOT(M4265_RemoveHoloShield, M4265_RemoveHoloShield);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby4265", func_00402DC0);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby4265", func_00402E20);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby4265", func_00402FC8);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby4265", func_004032A0);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby4265", func_00403720);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby4265", func_00403968);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby4265", func_00403C08);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby4265", UpdateMoby_6244__FP12MobyInstance);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby4265", func_00405498);
SAME_AS_BOOT(func_00405748, M6244_UpdateShotTargeting);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby4265", func_00405920);
SAME_AS_BOOT(func_00405940, InitForCheats);
SAME_AS_BOOT(func_00405948, InitForCheats);
