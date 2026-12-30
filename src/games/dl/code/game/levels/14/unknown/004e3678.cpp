// Level image 14, .text piece unknown/004e3678 at 0x004e3678 (0x8348 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. SHARED(name,
// shared_name) marks one that other level images have too: decompile it once, in
// code/game/levels/shared/. The build links the compiled function, or the split's
// assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

SHARED(func_004E3678, func_0049F9D8);
SHARED(func_004E36E0, func_0049FA40);
SAME_AS_BOOT(func_004E3750, func_00459750);
SHARED(func_004E3758, func_0049FAB8);
SHARED(func_004E37D8, func_0049FB38);
SAME_AS_BOOT(func_004E3990, Camera_DeactivateMobyDrivenCam);
SHARED(func_004E3CB0, func_004A0010);
SHARED(func_004E3F68, InitCamera_5__FP9UpdateCam);
SHARED(func_004E4118, UpdateMobyDrivenCam__FP9UpdateCam);
SAME_AS_BOOT(func_004E4648, GetCurrentFrameRate);
SHARED(func_004E4650, UpdateCamera_5__FP9UpdateCam);
SAME_AS_BOOT(func_004E4718, InitForCheats);
SHARED(InitCamera_7__FP9UpdateCam, InitCamera_7__FP9UpdateCam);
SHARED(func_004E4A30, func_004A0D90);
SHARED(func_004E4F68, func_004A12C8);
INCLUDE_ASM("build/levels/14/asm/nonmatchings/unknown/004e3678", func_004E52F0);
SHARED(func_004E5320, func_004A1680);
SHARED(func_004E5368, func_004A16C8);
SHARED(func_004E53F0, func_004A1750);
SHARED(func_004E5448, func_004A17A8);
SAME_AS_BOOT(func_004E56B8, GetCurrentFrameRate);
SHARED(UpdateCamera_7__FP9UpdateCam, UpdateCamera_7__FP9UpdateCam);
SHARED(ExitCamera_7__FP9UpdateCam, ExitCamera_7__FP9UpdateCam);
SHARED(InitCamera_19__FP9UpdateCam, InitCamera_19__FP9UpdateCam);
SHARED(UpdateCamera_19__FP9UpdateCam, UpdateCamera_19__FP9UpdateCam);
SHARED(func_004E69A8, func_004A2D08);
SHARED(func_004E6EB0, func_004A3210);
SHARED(func_004E6EE0, func_004A3240);
SHARED(func_004E6F18, func_004A3278);
SAME_AS_BOOT(func_004E7090, func_00438C80);
SHARED(func_004E7098, func_004A34C8);
SHARED(func_004E7120, func_004A3550);
SHARED(func_004E71B8, func_01_00524548);
SHARED(func_004E71D8, func_01_00524568);
SAME_AS_BOOT(func_004E7200, func_00448F90);
SHARED(func_004E7208, func_004A3600);
SHARED(ActivateCamera_19__FP9UpdateCamT0, ActivateCamera_19__FP9UpdateCamT0);
SAME_AS_BOOT(func_004E7500, InitForCheats);
SAME_AS_BOOT(func_004E7508, InitForCheats);
SHARED(func_004E7510, func_01_005248A0);
SHARED(func_004E7630, func_01_005249C0);
SHARED(func_004E7988, func_01_00524D18);
SHARED(func_004E7A40, func_01_00524DD0);
SHARED(func_004E7AC8, func_004A3B18);
SHARED(InitCamera_29__FP9UpdateCam, InitCamera_29__FP9UpdateCam);
INCLUDE_ASM("build/levels/14/asm/nonmatchings/unknown/004e3678", func_004E7F80);
SHARED(func_004E7FB0, func_004A4000);
SHARED(func_004E8750, func_004A47A0);
SHARED(ActivateCamera_29__FP9UpdateCamT0, ActivateCamera_29__FP9UpdateCamT0);
SHARED(ExitCamera_29__FP9UpdateCam, ExitCamera_29__FP9UpdateCam);
SHARED(ActivateCamera_32__FP9UpdateCamT0, ActivateCamera_32__FP9UpdateCamT0);
SHARED(InitCamera_32__FP9UpdateCam, InitCamera_32__FP9UpdateCam);
SHARED(UpdateCamera_32__FP9UpdateCam, UpdateCamera_32__FP9UpdateCam);
SHARED(ExitCamera_32__FP9UpdateCam, ExitCamera_32__FP9UpdateCam);
SHARED(func_004E8F38, func_004A4D70);
SHARED(func_004E9100, func_004A4F38);
SAME_AS_BOOT(func_004E9680, func_0044D930);
SHARED(sndvtbl_Update_2, sndvtbl_Update_2);
SHARED(func_004E98D8, func_004A5710);
SHARED(func_004E9B00, func_004A5938);
SHARED(func_004E9E70, func_004A5CA8);
SHARED(func_004E9F50, func_004A5D88);
SHARED(func_004EA058, func_004A5E90);
SHARED(func_004EA3F8, func_004A6230);
SHARED(func_004EA4A0, func_004A62D8);
SHARED(func_004EA958, func_004A6790);
SHARED(func_004EB1B8, func_004A6FF0);
SHARED(func_004EB368, func_004A71A0);
SHARED(func_004EB9A8, func_05_0055A528);
