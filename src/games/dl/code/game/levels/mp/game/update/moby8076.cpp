// Level image mp, .text piece game/update/moby8076 at 0x0041d400 (0x5990 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. The build links
// boot's compiled function, or the split's assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

SAME_AS_BOOT(SpawnMoby_8076, SpawnMoby_8076);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby8076", func_0041D8D8);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby8076", UpdateMoby_8076__FP12MobyInstance);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby8076", func_0041DE18);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby8076", func_0041DE38);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby8076", func_0041DFC8);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby8076", func_0041E1F0);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby8076", func_0041E2D0);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby8076", func_0041E3A8);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby8076", func_0041E7A0);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby8076", func_0041ECD0);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby8076", func_0041ED28);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby8076", func_0041EF40);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby8076", func_0041F058);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby8076", func_0041F268);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby8076", func_0041F298);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby8076", func_0041F2C8);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby8076", func_0041F338);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby8076", func_0041F3A8);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby8076", func_0041F5B8);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby8076", func_0041F778);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby8076", func_0041F840);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby8076", func_0041F9B0);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby8076", func_0041FAD0);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby8076", func_0041FB20);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby8076", func_0041FB40);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby8076", func_0041FC90);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby8076", func_0041FCC8);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby8076", func_004202F0);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby8076", func_00420AC0);
SAME_AS_BOOT(func_00420C80, M8263_DrawGroundRing);
SAME_AS_BOOT(func_00420D20, M8263_SetupLightningRingVerts);
SAME_AS_BOOT(func_00420E38, M8263_InitLightningRing);
SAME_AS_BOOT(func_00420F20, M8263_UpdateLightningRing);
SAME_AS_BOOT(func_00420F78, M8263_DrawLightningRing);
SAME_AS_BOOT(func_00420FA8, M8263_DrawPinchDistortion);
SAME_AS_BOOT(func_004210B0, M8263_Stage1_A_RegFX);
SAME_AS_BOOT(func_00421118, mode_creditsInit);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby8076", M8263_Stage2_A_FX__FP12MobyInstance);
SAME_AS_BOOT(func_00421370, M8263_Stage2_B_FX);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby8076", func_00421620);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby8076", func_00421778);
SAME_AS_BOOT(func_00421AC0, M8263_DrawParticles);
SAME_AS_BOOT(func_00421D70, M8263_DrawScreenFlash);
SAME_AS_BOOT(func_00421DC0, M8263_DrawShrinkingRings);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby8076", func_004221A8);
SAME_AS_BOOT(func_00422398, Sticky_PointRelativeToShadowVolumeJoint);
SAME_AS_BOOT(func_00422928, Sticky_GetStickPoint);
SAME_AS_BOOT(func_00422948, M8244_AttachPointToJoint);
SAME_AS_BOOT(func_00422AB8, Sticky_FX);
SAME_AS_BOOT(func_00422D70, mode_creditsInit);
