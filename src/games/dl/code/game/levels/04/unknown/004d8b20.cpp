// Level image 04, .text piece unknown/004d8b20 at 0x004d8b20 (0x8360 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. SHARED(name,
// shared_name) marks one that other level images have too: decompile it once, in
// code/game/levels/shared/. The build links the compiled function, or the split's
// assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

SHARED(func_004D8B20, func_0049F9D8);
SHARED(func_004D8B88, func_0049FA40);
SAME_AS_BOOT(func_004D8BF8, func_00459750);
SHARED(func_004D8C00, func_0049FAB8);
SHARED(func_004D8C80, func_0049FB38);
SAME_AS_BOOT(func_004D8E38, Camera_DeactivateMobyDrivenCam);
SHARED(func_004D9158, func_004A0010);
SHARED(func_004D9410, InitCamera_5__FP9UpdateCam);
SHARED(func_004D95C0, UpdateMobyDrivenCam__FP9UpdateCam);
SAME_AS_BOOT(func_004D9AF0, GetCurrentFrameRate);
SHARED(func_004D9AF8, UpdateCamera_5__FP9UpdateCam);
SAME_AS_BOOT(func_004D9BC0, InitForCheats);
SHARED(InitCamera_7__FP9UpdateCam, InitCamera_7__FP9UpdateCam);
SHARED(func_004D9ED8, func_004A0D90);
SHARED(func_004DA410, func_004A12C8);
INCLUDE_ASM("build/levels/04/asm/nonmatchings/unknown/004d8b20", func_004DA798);
SHARED(func_004DA7C8, func_004A1680);
SHARED(func_004DA810, func_004A16C8);
SHARED(func_004DA898, func_004A1750);
SHARED(func_004DA8F0, func_004A17A8);
SAME_AS_BOOT(func_004DAB60, GetCurrentFrameRate);
SHARED(UpdateCamera_7__FP9UpdateCam, UpdateCamera_7__FP9UpdateCam);
SHARED(ExitCamera_7__FP9UpdateCam, ExitCamera_7__FP9UpdateCam);
SHARED(InitCamera_19__FP9UpdateCam, InitCamera_19__FP9UpdateCam);
SHARED(UpdateCamera_19__FP9UpdateCam, UpdateCamera_19__FP9UpdateCam);
SHARED(func_004DBE50, func_004A2D08);
SHARED(func_004DC358, func_004A3210);
SHARED(func_004DC388, func_004A3240);
SHARED(func_004DC3C0, func_004A3278);
SAME_AS_BOOT(func_004DC538, func_00438C80);
SHARED(func_004DC540, func_004A34C8);
SHARED(func_004DC5C8, func_004A3550);
SHARED(func_004DC660, func_01_00524548);
SHARED(func_004DC680, func_01_00524568);
SAME_AS_BOOT(func_004DC6A8, func_00448F90);
SHARED(func_004DC6B0, func_004A3600);
SHARED(ActivateCamera_19__FP9UpdateCamT0, ActivateCamera_19__FP9UpdateCamT0);
SAME_AS_BOOT(func_004DC9A8, InitForCheats);
SAME_AS_BOOT(func_004DC9B0, InitForCheats);
SHARED(func_004DC9B8, func_01_005248A0);
SHARED(func_004DCAD8, func_01_005249C0);
SHARED(func_004DCE30, func_01_00524D18);
SHARED(func_004DCEE8, func_01_00524DD0);
SHARED(func_004DCF70, func_004A3B18);
SHARED(InitCamera_29__FP9UpdateCam, InitCamera_29__FP9UpdateCam);
INCLUDE_ASM("build/levels/04/asm/nonmatchings/unknown/004d8b20", func_004DD428);
SHARED(func_004DD458, func_004A4000);
SHARED(func_004DDBF8, func_004A47A0);
SHARED(ActivateCamera_29__FP9UpdateCamT0, ActivateCamera_29__FP9UpdateCamT0);
SHARED(ExitCamera_29__FP9UpdateCam, ExitCamera_29__FP9UpdateCam);
SHARED(ActivateCamera_32__FP9UpdateCamT0, ActivateCamera_32__FP9UpdateCamT0);
SHARED(InitCamera_32__FP9UpdateCam, InitCamera_32__FP9UpdateCam);
SHARED(UpdateCamera_32__FP9UpdateCam, UpdateCamera_32__FP9UpdateCam);
SHARED(ExitCamera_32__FP9UpdateCam, ExitCamera_32__FP9UpdateCam);
SHARED(func_004DE3E0, func_004A4D70);
SHARED(func_004DE5A8, func_004A4F38);
SAME_AS_BOOT(func_004DEB28, func_0044D930);
SHARED(sndvtbl_Update_2, sndvtbl_Update_2);
SHARED(func_004DED80, func_004A5710);
SHARED(func_004DEFA8, func_004A5938);
SHARED(func_004DF318, func_004A5CA8);
SHARED(func_004DF3F8, func_004A5D88);
SHARED(func_004DF500, func_004A5E90);
SHARED(func_004DF8A0, func_004A6230);
SHARED(func_004DF948, func_004A62D8);
SHARED(func_004DFE00, func_004A6790);
SHARED(func_004E0660, func_004A6FF0);
SHARED(func_004E0810, func_004A71A0);
SHARED(func_004E0E50, func_01_00583550);
