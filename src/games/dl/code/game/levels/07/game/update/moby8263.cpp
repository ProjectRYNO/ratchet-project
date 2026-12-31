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
SHARED(M8263_SetupLightningRingVerts, M8263_SetupLightningRingVerts);
SHARED(M8263_InitLightningRing, M8263_InitLightningRing);
SHARED(M8263_UpdateLightningRing, M8263_UpdateLightningRing);
SHARED(M8263_DrawLightningRing, M8263_DrawLightningRing);
SAME_AS_BOOT(M8263_DrawPinchDistortion, M8263_DrawPinchDistortion);
SHARED(M8263_Stage1_A_RegFX, M8263_Stage1_A_RegFX);
SAME_AS_BOOT(M8263_Stage2_A_RegFX, mode_creditsInit);
SHARED(M8263_Stage2_A_FX__FP12MobyInstance, M8263_Stage2_A_FX__FP12MobyInstance_02);
SAME_AS_BOOT(M8263_Stage2_B_FX, M8263_Stage2_B_FX);
SHARED(func_003DC450, func_02_003DE4F0);
SHARED(func_003DC5A8, func_02_003DE648);
SAME_AS_BOOT(M8263_DrawParticles, M8263_DrawParticles);
SAME_AS_BOOT(M8263_DrawScreenFlash, M8263_DrawScreenFlash);
SHARED(M8263_DrawShrinkingRings, M8263_DrawShrinkingRings);
SHARED(func_003DCFD8, func_02_003DF078);
SHARED(func_003DCFF8, func_02_003DF098);
SHARED(func_003DD158, func_02_003DF1F8);
SHARED(func_003DD380, func_02_003DF420);
SHARED(func_003DD580, func_02_003DF620);
SHARED(func_003DD8C8, func_02_003DF968);
SHARED(func_003DD8F0, func_02_003DF990);
SHARED(func_003DD918, func_02_003DF9B8);
SHARED(func_003DD940, func_02_003DF9E0);
SHARED(func_003DDB28, func_02_003DFBC8);
SAME_AS_BOOT(func_003DDBF0, GetLastFreezeDialogType);
SAME_AS_BOOT(func_003DDBF8, FontGetClampScale);
SAME_AS_BOOT(func_003DDC00, FontGetClampScale);
SAME_AS_BOOT(func_003DDC08, FontGetClampScale);
SHARED(func_003DDC10, func_02_003DFCB0);
SHARED(func_003DDC38, func_02_003DFCD8);
SHARED(func_003DDF68, func_02_003E0008);
SHARED(func_003DE118, func_02_003E01B8);
SHARED(func_003DE8D0, func_02_003E0970);
SHARED(func_003DE9B8, func_02_003E0A58);
SHARED(func_003DEA18, func_02_003E0AB8);
SHARED(func_003DECD0, func_02_003E0D70);
SHARED(func_003DF190, func_02_003E1230);
SHARED(func_003DF378, func_02_003E1418);
SHARED(func_003DF4C8, func_02_003E1568);
SHARED(func_003DF590, func_02_003E1630);
SHARED(func_003DFE10, func_01_003CF4F0);
INCLUDE_ASM("build/levels/07/asm/nonmatchings/game/update/moby8263", func_003DFEA0);
INCLUDE_ASM("build/levels/07/asm/nonmatchings/game/update/moby8263", func_003DFEB0);
INCLUDE_ASM("build/levels/07/asm/nonmatchings/game/update/moby8263", func_003DFEC0);
SHARED(func_003DFF38, func_04_003EB440);
SHARED(func_003E0B98, func_04_003EC0A0);
SHARED(func_003E0EC0, func_07_003E0EC0);
SHARED(func_003E0F78, func_04_003EC480);
SHARED(func_003E1088, func_04_003EC590);
SHARED(func_003E11D8, func_04_003EC6E0);
SHARED(func_003E13A8, func_04_003EC8B0);
SHARED(func_003E1480, func_07_003E1480);
SHARED(func_003E1520, func_07_003E1520);
SHARED(func_003E1618, func_04_003ECB20);
SHARED(func_003E1770, func_04_003ECC78);
SHARED(func_003E1920, func_04_003ECE28);
SHARED(func_003E1A58, func_07_003E1A58);
SHARED(func_003E1B00, func_07_003E1B00);
SHARED(func_003E1C90, func_04_003ED198);
INCLUDE_ASM("build/levels/07/asm/nonmatchings/game/update/moby8263", func_003E1FE8);
SHARED(func_003E1FF8, func_07_003E1FF8);
INCLUDE_ASM("build/levels/07/asm/nonmatchings/game/update/moby8263", func_003E2020);
SAME_AS_BOOT(func_003E2030, InitForCheats);
SAME_AS_BOOT(func_003E2038, mode_creditsInit);
SAME_AS_BOOT(func_003E2058, mode_creditsInit);
SHARED(func_003E2078, func_04_003ED580);
SHARED(func_003E20C8, func_04_003ED5D0);
SAME_AS_BOOT(func_003E2248, GB_GetSingleHero);
SHARED(func_003E2258, func_04_003ED760);
SAME_AS_BOOT(func_003E2690, func_00438C80);
SHARED(UpdateMoby_8299__FP12MobyInstance, UpdateMoby_8299__FP12MobyInstance);
SHARED(func_003E2A30, func_003BFCB8);
INCLUDE_ASM("build/levels/07/asm/nonmatchings/game/update/moby8263", func_003E2B68);
INCLUDE_ASM("build/levels/07/asm/nonmatchings/game/update/moby8263", func_003E2BC8);
SHARED(func_003E2C30, func_003BFDF8);
