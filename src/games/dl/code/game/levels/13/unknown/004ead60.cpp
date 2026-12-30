// Level image 13, .text piece unknown/004ead60 at 0x004ead60 (0x8420 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. SHARED(name,
// shared_name) marks one that other level images have too: decompile it once, in
// code/game/levels/shared/. The build links the compiled function, or the split's
// assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

SHARED(func_004EAD60, func_0049F9D8);
SHARED(func_004EADC8, func_0049FA40);
SAME_AS_BOOT(func_004EAE38, func_00459750);
SHARED(func_004EAE40, func_0049FAB8);
SHARED(func_004EAEC0, func_0049FB38);
SAME_AS_BOOT(func_004EB078, Camera_DeactivateMobyDrivenCam);
SHARED(func_004EB398, func_004A0010);
SHARED(func_004EB650, InitCamera_5__FP9UpdateCam);
SHARED(func_004EB800, UpdateMobyDrivenCam__FP9UpdateCam);
SAME_AS_BOOT(func_004EBD30, GetCurrentFrameRate);
SHARED(func_004EBD38, UpdateCamera_5__FP9UpdateCam);
SAME_AS_BOOT(func_004EBE00, InitForCheats);
SHARED(InitCamera_7__FP9UpdateCam, InitCamera_7__FP9UpdateCam);
SHARED(func_004EC118, func_004A0D90);
SHARED(func_004EC650, func_004A12C8);
INCLUDE_ASM("build/levels/13/asm/nonmatchings/unknown/004ead60", func_004EC9D8);
SHARED(func_004ECA08, func_004A1680);
SHARED(func_004ECA50, func_004A16C8);
SHARED(func_004ECAD8, func_004A1750);
SHARED(func_004ECB30, func_004A17A8);
SAME_AS_BOOT(func_004ECDA0, GetCurrentFrameRate);
SHARED(UpdateCamera_7__FP9UpdateCam, UpdateCamera_7__FP9UpdateCam);
SHARED(ExitCamera_7__FP9UpdateCam, ExitCamera_7__FP9UpdateCam);
SHARED(InitCamera_19__FP9UpdateCam, InitCamera_19__FP9UpdateCam);
SHARED(UpdateCamera_19__FP9UpdateCam, UpdateCamera_19__FP9UpdateCam);
SHARED(func_004EE090, func_004A2D08);
SHARED(func_004EE598, func_004A3210);
SHARED(func_004EE5C8, func_004A3240);
SHARED(func_004EE600, func_004A3278);
SHARED(func_004EE778, func_004A33F0);
SHARED(func_004EE7D0, func_004A3448);
SHARED(func_004EE850, func_004A34C8);
SHARED(func_004EE8D8, func_004A3550);
SHARED(func_004EE970, func_01_00524548);
SHARED(func_004EE990, func_01_00524568);
SAME_AS_BOOT(func_004EE9B8, func_00448F90);
SHARED(func_004EE9C0, func_004A3600);
SHARED(ActivateCamera_19__FP9UpdateCamT0, ActivateCamera_19__FP9UpdateCamT0);
SAME_AS_BOOT(func_004EECB8, InitForCheats);
SAME_AS_BOOT(func_004EECC0, InitForCheats);
SHARED(func_004EECC8, func_01_005248A0);
SHARED(func_004EEDE8, func_01_005249C0);
SHARED(func_004EF140, func_01_00524D18);
SHARED(func_004EF1F8, func_01_00524DD0);
SHARED(func_004EF280, func_004A3B18);
SHARED(InitCamera_29__FP9UpdateCam, InitCamera_29__FP9UpdateCam);
INCLUDE_ASM("build/levels/13/asm/nonmatchings/unknown/004ead60", func_004EF738);
SHARED(func_004EF768, func_004A4000);
SHARED(func_004EFF08, func_004A47A0);
SHARED(ActivateCamera_29__FP9UpdateCamT0, ActivateCamera_29__FP9UpdateCamT0);
SHARED(ExitCamera_29__FP9UpdateCam, ExitCamera_29__FP9UpdateCam);
SHARED(ActivateCamera_32__FP9UpdateCamT0, ActivateCamera_32__FP9UpdateCamT0);
SHARED(InitCamera_32__FP9UpdateCam, InitCamera_32__FP9UpdateCam);
SHARED(UpdateCamera_32__FP9UpdateCam, UpdateCamera_32__FP9UpdateCam);
SHARED(ExitCamera_32__FP9UpdateCam, ExitCamera_32__FP9UpdateCam);
SHARED(func_004F06F0, func_004A4D70);
SHARED(func_004F08B8, func_004A4F38);
SAME_AS_BOOT(func_004F0E38, func_0044D930);
SHARED(sndvtbl_Update_2, sndvtbl_Update_2);
SHARED(func_004F1090, func_004A5710);
SHARED(func_004F12B8, func_004A5938);
SHARED(func_004F1628, func_004A5CA8);
SHARED(func_004F1708, func_004A5D88);
SHARED(func_004F1810, func_004A5E90);
SHARED(func_004F1BB0, func_004A6230);
SHARED(func_004F1C58, func_004A62D8);
SHARED(func_004F2110, func_004A6790);
SHARED(func_004F2970, func_004A6FF0);
SHARED(func_004F2B20, func_004A71A0);
SHARED(func_004F3160, func_004A77E0);
