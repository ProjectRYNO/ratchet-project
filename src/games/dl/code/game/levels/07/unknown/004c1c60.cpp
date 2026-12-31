// Level image 07, .text piece unknown/004c1c60 at 0x004c1c60 (0x83a0 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. SHARED(name,
// shared_name) marks one that other level images have too: decompile it once, in
// code/game/levels/shared/. The build links the compiled function, or the split's
// assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

SHARED(func_004C1C60, func_0049F9D8);
SHARED(func_004C1CC8, func_0049FA40);
SAME_AS_BOOT(func_004C1D38, func_00459750);
SHARED(func_004C1D40, func_0049FAB8);
SHARED(func_004C1DC0, func_0049FB38);
SAME_AS_BOOT(func_004C1F78, Camera_DeactivateMobyDrivenCam);
SHARED(func_004C2298, func_004A0010);
SHARED(func_004C2550, InitCamera_5__FP9UpdateCam);
SHARED(func_004C2700, UpdateMobyDrivenCam__FP9UpdateCam);
SAME_AS_BOOT(func_004C2C30, GetCurrentFrameRate);
SHARED(func_004C2C38, UpdateCamera_5__FP9UpdateCam);
SAME_AS_BOOT(func_004C2D00, InitForCheats);
SHARED(InitCamera_7__FP9UpdateCam, InitCamera_7__FP9UpdateCam);
SHARED(func_004C3018, func_004A0D90);
SHARED(func_004C3550, func_004A12C8);
INCLUDE_ASM("build/levels/07/asm/nonmatchings/unknown/004c1c60", func_004C38D8);
SHARED(func_004C3908, func_004A1680);
SHARED(func_004C3950, func_004A16C8);
SHARED(func_004C39D8, func_004A1750);
SHARED(func_004C3A30, func_004A17A8);
SAME_AS_BOOT(func_004C3CA0, GetCurrentFrameRate);
SHARED(UpdateCamera_7__FP9UpdateCam, UpdateCamera_7__FP9UpdateCam);
SHARED(ExitCamera_7__FP9UpdateCam, ExitCamera_7__FP9UpdateCam);
SHARED(InitCamera_19__FP9UpdateCam, InitCamera_19__FP9UpdateCam);
SHARED(UpdateCamera_19__FP9UpdateCam, UpdateCamera_19__FP9UpdateCam);
SHARED(func_004C4F90, func_004A2D08);
SHARED(func_004C5498, func_004A3210);
SHARED(func_004C54C8, func_004A3240);
SHARED(func_004C5500, func_004A3278);
SHARED(func_004C5678, func_004A33F0);
SAME_AS_BOOT(func_004C56D0, func_00438C80);
SHARED(func_004C56D8, func_004A34C8);
SHARED(func_004C5760, func_004A3550);
SHARED(func_004C57F8, func_01_00524548);
SHARED(func_004C5818, func_01_00524568);
SAME_AS_BOOT(func_004C5840, func_00448F90);
SHARED(func_004C5848, func_004A3600);
SHARED(ActivateCamera_19__FP9UpdateCamT0, ActivateCamera_19__FP9UpdateCamT0);
SAME_AS_BOOT(func_004C5B40, InitForCheats);
SAME_AS_BOOT(func_004C5B48, InitForCheats);
SHARED(func_004C5B50, func_01_005248A0);
SHARED(func_004C5C70, func_01_005249C0);
SHARED(func_004C5FC8, func_01_00524D18);
SHARED(func_004C6080, func_01_00524DD0);
SHARED(func_004C6108, func_004A3B18);
SHARED(InitCamera_29__FP9UpdateCam, InitCamera_29__FP9UpdateCam);
INCLUDE_ASM("build/levels/07/asm/nonmatchings/unknown/004c1c60", func_004C65C0);
SHARED(func_004C65F0, func_004A4000);
SHARED(func_004C6D90, func_004A47A0);
SHARED(ActivateCamera_29__FP9UpdateCamT0, ActivateCamera_29__FP9UpdateCamT0);
SHARED(ExitCamera_29__FP9UpdateCam, ExitCamera_29__FP9UpdateCam);
SHARED(ActivateCamera_32__FP9UpdateCamT0, ActivateCamera_32__FP9UpdateCamT0);
SHARED(InitCamera_32__FP9UpdateCam, InitCamera_32__FP9UpdateCam);
SHARED(UpdateCamera_32__FP9UpdateCam, UpdateCamera_32__FP9UpdateCam);
SHARED(ExitCamera_32__FP9UpdateCam, ExitCamera_32__FP9UpdateCam);
SHARED(func_004C7578, func_004A4D70);
SHARED(func_004C7740, func_004A4F38);
SAME_AS_BOOT(func_004C7CC0, func_0044D930);
SHARED(sndvtbl_Update_2, sndvtbl_Update_2);
SHARED(func_004C7F18, func_004A5710);
SHARED(func_004C8140, func_004A5938);
SHARED(func_004C84B0, func_004A5CA8);
SHARED(func_004C8590, func_004A5D88);
SHARED(func_004C8698, func_004A5E90);
SHARED(func_004C8A38, func_004A6230);
SHARED(func_004C8AE0, func_004A62D8);
SHARED(func_004C8F98, func_004A6790);
SHARED(func_004C97F8, func_004A6FF0);
SHARED(func_004C99A8, func_004A71A0);
SHARED(func_004C9FE8, func_05_0055A528);
