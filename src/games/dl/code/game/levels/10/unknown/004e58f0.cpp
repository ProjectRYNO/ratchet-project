// Level image 10, .text piece unknown/004e58f0 at 0x004e58f0 (0x7150 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. SHARED(name,
// shared_name) marks one that other level images have too: decompile it once, in
// code/game/levels/shared/. The build links the compiled function, or the split's
// assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

SHARED(func_004E58F0, func_0049F9D8);
SHARED(func_004E5958, func_0049FA40);
SAME_AS_BOOT(func_004E59C8, func_00459750);
SHARED(func_004E59D0, func_0049FAB8);
SHARED(func_004E5A50, func_0049FB38);
SAME_AS_BOOT(func_004E5C08, Camera_DeactivateMobyDrivenCam);
SHARED(func_004E5F28, func_004A0010);
SHARED(func_004E61E0, InitCamera_5__FP9UpdateCam);
SHARED(func_004E6390, UpdateMobyDrivenCam__FP9UpdateCam);
SAME_AS_BOOT(func_004E68C0, GetCurrentFrameRate);
SHARED(func_004E68C8, UpdateCamera_5__FP9UpdateCam);
SAME_AS_BOOT(func_004E6990, InitForCheats);
SHARED(InitCamera_7__FP9UpdateCam, InitCamera_7__FP9UpdateCam);
SHARED(func_004E6CA8, func_004A0D90);
SHARED(func_004E71E0, func_004A12C8);
INCLUDE_ASM("build/levels/10/asm/nonmatchings/unknown/004e58f0", func_004E7568);
SHARED(func_004E7598, func_004A1680);
SHARED(func_004E75E0, func_004A16C8);
SHARED(func_004E7668, func_004A1750);
SHARED(func_004E76C0, func_004A17A8);
SAME_AS_BOOT(func_004E7930, GetCurrentFrameRate);
SHARED(UpdateCamera_7__FP9UpdateCam, UpdateCamera_7__FP9UpdateCam);
SHARED(ExitCamera_7__FP9UpdateCam, ExitCamera_7__FP9UpdateCam);
SHARED(InitCamera_19__FP9UpdateCam, InitCamera_19__FP9UpdateCam);
SHARED(UpdateCamera_19__FP9UpdateCam, UpdateCamera_19__FP9UpdateCam);
SHARED(func_004E8C20, func_004A2D08);
SHARED(func_004E9128, func_004A3210);
SHARED(func_004E9158, func_004A3240);
SHARED(func_004E9190, func_004A3278);
SHARED(func_004E9308, func_004A33F0);
SAME_AS_BOOT(func_004E9360, func_00438C80);
SHARED(func_004E9368, func_004A34C8);
SHARED(func_004E93F0, func_004A3550);
SHARED(func_004E9488, func_01_00524548);
SHARED(func_004E94A8, func_01_00524568);
SAME_AS_BOOT(func_004E94D0, func_00448F90);
SHARED(func_004E94D8, func_004A3600);
SHARED(ActivateCamera_19__FP9UpdateCamT0, ActivateCamera_19__FP9UpdateCamT0);
SAME_AS_BOOT(func_004E97D0, InitForCheats);
SAME_AS_BOOT(func_004E97D8, InitForCheats);
SHARED(func_004E97E0, func_01_005248A0);
SHARED(func_004E9900, func_01_005249C0);
SHARED(func_004E9C58, func_01_00524D18);
SHARED(func_004E9D10, func_01_00524DD0);
SHARED(ActivateCamera_32__FP9UpdateCamT0, ActivateCamera_32__FP9UpdateCamT0);
SHARED(InitCamera_32__FP9UpdateCam, InitCamera_32__FP9UpdateCam);
SHARED(UpdateCamera_32__FP9UpdateCam, UpdateCamera_32__FP9UpdateCam);
SHARED(ExitCamera_32__FP9UpdateCam, ExitCamera_32__FP9UpdateCam);
SHARED(func_004E9FB0, func_004A4D70);
SHARED(func_004EA178, func_004A4F38);
SAME_AS_BOOT(func_004EA6F8, func_0044D930);
SHARED(sndvtbl_Update_2, sndvtbl_Update_2);
SHARED(func_004EA950, func_004A5710);
SHARED(func_004EAB78, func_004A5938);
SHARED(func_004EAEE8, func_004A5CA8);
SHARED(func_004EAFC8, func_004A5D88);
SHARED(func_004EB0D0, func_004A5E90);
SHARED(func_004EB470, func_004A6230);
SHARED(func_004EB518, func_004A62D8);
SHARED(func_004EB9D0, func_004A6790);
SHARED(func_004EC230, func_004A6FF0);
SHARED(func_004EC3E0, func_004A71A0);
SHARED(func_004ECA20, func_004A77E0);
