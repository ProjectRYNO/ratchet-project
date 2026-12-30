// Level image 07, .text piece game/update/moby8263 at 0x003dbab0 (0x7768 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. SHARED(name,
// shared_name) marks one that other level images have too: decompile it once, in
// code/game/levels/shared/. The build links the compiled function, or the split's
// assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

SAME_AS_BOOT(M8263_DrawGroundRing, M8263_DrawGroundRing);
SAME_AS_BOOT(M8263_SetupLightningRingVerts, M8263_SetupLightningRingVerts);
SAME_AS_BOOT(M8263_InitLightningRing, M8263_InitLightningRing);
SAME_AS_BOOT(M8263_UpdateLightningRing, M8263_UpdateLightningRing);
SAME_AS_BOOT(M8263_DrawLightningRing, M8263_DrawLightningRing);
SAME_AS_BOOT(M8263_DrawPinchDistortion, M8263_DrawPinchDistortion);
SAME_AS_BOOT(M8263_Stage1_A_RegFX, M8263_Stage1_A_RegFX);
SAME_AS_BOOT(M8263_Stage2_A_RegFX, mode_creditsInit);
INCLUDE_ASM("build/levels/07/asm/nonmatchings/game/update/moby8263", M8263_Stage2_A_FX__FP12MobyInstance);
SAME_AS_BOOT(M8263_Stage2_B_FX, M8263_Stage2_B_FX);
INCLUDE_ASM("build/levels/07/asm/nonmatchings/game/update/moby8263", func_003DC450);
INCLUDE_ASM("build/levels/07/asm/nonmatchings/game/update/moby8263", func_003DC5A8);
SAME_AS_BOOT(M8263_DrawParticles, M8263_DrawParticles);
SAME_AS_BOOT(M8263_DrawScreenFlash, M8263_DrawScreenFlash);
SAME_AS_BOOT(M8263_DrawShrinkingRings, M8263_DrawShrinkingRings);
INCLUDE_ASM("build/levels/07/asm/nonmatchings/game/update/moby8263", func_003DCFD8);
INCLUDE_ASM("build/levels/07/asm/nonmatchings/game/update/moby8263", func_003DCFF8);
INCLUDE_ASM("build/levels/07/asm/nonmatchings/game/update/moby8263", func_003DD158);
INCLUDE_ASM("build/levels/07/asm/nonmatchings/game/update/moby8263", func_003DD380);
INCLUDE_ASM("build/levels/07/asm/nonmatchings/game/update/moby8263", func_003DD580);
INCLUDE_ASM("build/levels/07/asm/nonmatchings/game/update/moby8263", func_003DD8C8);
INCLUDE_ASM("build/levels/07/asm/nonmatchings/game/update/moby8263", func_003DD8F0);
INCLUDE_ASM("build/levels/07/asm/nonmatchings/game/update/moby8263", func_003DD918);
INCLUDE_ASM("build/levels/07/asm/nonmatchings/game/update/moby8263", func_003DD940);
INCLUDE_ASM("build/levels/07/asm/nonmatchings/game/update/moby8263", func_003DDB28);
SAME_AS_BOOT(func_003DDBF0, GetLastFreezeDialogType);
SAME_AS_BOOT(func_003DDBF8, FontGetClampScale);
SAME_AS_BOOT(func_003DDC00, FontGetClampScale);
SAME_AS_BOOT(func_003DDC08, FontGetClampScale);
INCLUDE_ASM("build/levels/07/asm/nonmatchings/game/update/moby8263", func_003DDC10);
INCLUDE_ASM("build/levels/07/asm/nonmatchings/game/update/moby8263", func_003DDC38);
INCLUDE_ASM("build/levels/07/asm/nonmatchings/game/update/moby8263", func_003DDF68);
INCLUDE_ASM("build/levels/07/asm/nonmatchings/game/update/moby8263", func_003DE118);
INCLUDE_ASM("build/levels/07/asm/nonmatchings/game/update/moby8263", func_003DE8D0);
INCLUDE_ASM("build/levels/07/asm/nonmatchings/game/update/moby8263", func_003DE9B8);
INCLUDE_ASM("build/levels/07/asm/nonmatchings/game/update/moby8263", func_003DEA18);
INCLUDE_ASM("build/levels/07/asm/nonmatchings/game/update/moby8263", func_003DECD0);
INCLUDE_ASM("build/levels/07/asm/nonmatchings/game/update/moby8263", func_003DF190);
INCLUDE_ASM("build/levels/07/asm/nonmatchings/game/update/moby8263", func_003DF378);
INCLUDE_ASM("build/levels/07/asm/nonmatchings/game/update/moby8263", func_003DF4C8);
INCLUDE_ASM("build/levels/07/asm/nonmatchings/game/update/moby8263", func_003DF590);
SHARED(func_003DFE10, func_01_003CF4F0);
INCLUDE_ASM("build/levels/07/asm/nonmatchings/game/update/moby8263", func_003DFEA0);
INCLUDE_ASM("build/levels/07/asm/nonmatchings/game/update/moby8263", func_003DFEB0);
INCLUDE_ASM("build/levels/07/asm/nonmatchings/game/update/moby8263", func_003DFEC0);
INCLUDE_ASM("build/levels/07/asm/nonmatchings/game/update/moby8263", func_003DFF38);
INCLUDE_ASM("build/levels/07/asm/nonmatchings/game/update/moby8263", func_003E0B98);
INCLUDE_ASM("build/levels/07/asm/nonmatchings/game/update/moby8263", func_003E0EC0);
INCLUDE_ASM("build/levels/07/asm/nonmatchings/game/update/moby8263", func_003E0F78);
INCLUDE_ASM("build/levels/07/asm/nonmatchings/game/update/moby8263", func_003E1088);
INCLUDE_ASM("build/levels/07/asm/nonmatchings/game/update/moby8263", func_003E11D8);
INCLUDE_ASM("build/levels/07/asm/nonmatchings/game/update/moby8263", func_003E13A8);
INCLUDE_ASM("build/levels/07/asm/nonmatchings/game/update/moby8263", func_003E1480);
INCLUDE_ASM("build/levels/07/asm/nonmatchings/game/update/moby8263", func_003E1520);
INCLUDE_ASM("build/levels/07/asm/nonmatchings/game/update/moby8263", func_003E1618);
INCLUDE_ASM("build/levels/07/asm/nonmatchings/game/update/moby8263", func_003E1770);
INCLUDE_ASM("build/levels/07/asm/nonmatchings/game/update/moby8263", func_003E1920);
INCLUDE_ASM("build/levels/07/asm/nonmatchings/game/update/moby8263", func_003E1A58);
INCLUDE_ASM("build/levels/07/asm/nonmatchings/game/update/moby8263", func_003E1B00);
INCLUDE_ASM("build/levels/07/asm/nonmatchings/game/update/moby8263", func_003E1C90);
SAME_AS_BOOT(func_003E1FE8, GetEventQue);
INCLUDE_ASM("build/levels/07/asm/nonmatchings/game/update/moby8263", func_003E1FF8);
INCLUDE_ASM("build/levels/07/asm/nonmatchings/game/update/moby8263", func_003E2020);
SAME_AS_BOOT(func_003E2030, InitForCheats);
SAME_AS_BOOT(func_003E2038, mode_creditsInit);
SAME_AS_BOOT(func_003E2058, mode_creditsInit);
SHARED(func_003E2078, func_04_003ED580);
INCLUDE_ASM("build/levels/07/asm/nonmatchings/game/update/moby8263", func_003E20C8);
SAME_AS_BOOT(func_003E2248, GB_GetSingleHero);
INCLUDE_ASM("build/levels/07/asm/nonmatchings/game/update/moby8263", func_003E2258);
SAME_AS_BOOT(func_003E2690, func_00438C80);
SHARED(UpdateMoby_8299__FP12MobyInstance, UpdateMoby_8299__FP12MobyInstance);
SHARED(func_003E2A30, func_003BFCB8);
INCLUDE_ASM("build/levels/07/asm/nonmatchings/game/update/moby8263", func_003E2B68);
INCLUDE_ASM("build/levels/07/asm/nonmatchings/game/update/moby8263", func_003E2BC8);
SHARED(func_003E2C30, func_003BFDF8);
