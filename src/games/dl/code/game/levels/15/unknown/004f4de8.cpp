// Level image 15, .text piece unknown/004f4de8 at 0x004f4de8 (0x70d8 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. SHARED(name,
// shared_name) marks one that other level images have too: decompile it once, in
// code/game/levels/shared/. The build links the compiled function, or the split's
// assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

SHARED(func_004F4DE8, func_0049F9D8);
SHARED(func_004F4E50, func_0049FA40);
SAME_AS_BOOT(func_004F4EC0, func_00459750);
SHARED(func_004F4EC8, func_0049FAB8);
SHARED(func_004F4F48, func_0049FB38);
SAME_AS_BOOT(func_004F5100, Camera_DeactivateMobyDrivenCam);
SHARED(func_004F5420, func_004A0010);
SHARED(func_004F56D8, InitCamera_5__FP9UpdateCam);
SHARED(func_004F5888, UpdateMobyDrivenCam__FP9UpdateCam);
SAME_AS_BOOT(func_004F5DB8, GetCurrentFrameRate);
SHARED(func_004F5DC0, UpdateCamera_5__FP9UpdateCam);
SAME_AS_BOOT(func_004F5E88, InitForCheats);
SHARED(InitCamera_7__FP9UpdateCam, InitCamera_7__FP9UpdateCam);
SHARED(func_004F61A0, func_004A0D90);
SHARED(func_004F66D8, func_004A12C8);
INCLUDE_ASM("build/levels/15/asm/nonmatchings/unknown/004f4de8", func_004F6A60);
SHARED(func_004F6A90, func_004A1680);
SHARED(func_004F6AD8, func_004A16C8);
SHARED(func_004F6B60, func_004A1750);
SHARED(func_004F6BB8, func_004A17A8);
SAME_AS_BOOT(func_004F6E28, GetCurrentFrameRate);
SHARED(UpdateCamera_7__FP9UpdateCam, UpdateCamera_7__FP9UpdateCam);
SHARED(ExitCamera_7__FP9UpdateCam, ExitCamera_7__FP9UpdateCam);
SHARED(InitCamera_19__FP9UpdateCam, InitCamera_19__FP9UpdateCam);
SHARED(UpdateCamera_19__FP9UpdateCam, UpdateCamera_19__FP9UpdateCam);
SHARED(func_004F8118, func_004A2D08);
SHARED(func_004F8620, func_004A3210);
SHARED(func_004F8650, func_004A3240);
SHARED(func_004F8688, func_004A3278);
SAME_AS_BOOT(func_004F8800, func_00438C80);
SHARED(func_004F8808, func_004A34C8);
SHARED(func_004F8890, func_004A3550);
SHARED(func_004F8928, func_01_00524548);
SHARED(func_004F8948, func_01_00524568);
SAME_AS_BOOT(func_004F8970, func_00448F90);
SHARED(func_004F8978, func_004A3600);
SHARED(ActivateCamera_19__FP9UpdateCamT0, ActivateCamera_19__FP9UpdateCamT0);
SAME_AS_BOOT(func_004F8C70, InitForCheats);
SAME_AS_BOOT(func_004F8C78, InitForCheats);
SHARED(func_004F8C80, func_01_005248A0);
SHARED(func_004F8DA0, func_01_005249C0);
SHARED(func_004F90F8, func_01_00524D18);
SHARED(func_004F91B0, func_01_00524DD0);
SHARED(ActivateCamera_32__FP9UpdateCamT0, ActivateCamera_32__FP9UpdateCamT0);
SHARED(InitCamera_32__FP9UpdateCam, InitCamera_32__FP9UpdateCam);
SHARED(UpdateCamera_32__FP9UpdateCam, UpdateCamera_32__FP9UpdateCam);
SHARED(ExitCamera_32__FP9UpdateCam, ExitCamera_32__FP9UpdateCam);
SHARED(func_004F9450, func_004A4D70);
SHARED(func_004F9618, func_004A4F38);
SAME_AS_BOOT(func_004F9B98, func_0044D930);
SHARED(sndvtbl_Update_2, sndvtbl_Update_2);
SHARED(func_004F9DF0, func_004A5710);
SHARED(func_004FA018, func_004A5938);
SHARED(func_004FA388, func_004A5CA8);
SHARED(func_004FA468, func_004A5D88);
SHARED(func_004FA570, func_004A5E90);
SHARED(func_004FA910, func_004A6230);
SHARED(func_004FA9B8, func_004A62D8);
SHARED(func_004FAE70, func_004A6790);
SHARED(func_004FB6D0, func_004A6FF0);
SHARED(func_004FB880, func_004A71A0);
