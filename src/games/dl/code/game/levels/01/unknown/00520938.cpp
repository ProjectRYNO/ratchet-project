// Level image 01, .text piece unknown/00520938 at 0x00520938 (0x71c8 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. SHARED(name,
// shared_name) marks one that other level images have too: decompile it once, in
// code/game/levels/shared/. The build links the compiled function, or the split's
// assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

SHARED(func_00520938, func_0049F9D8);
SHARED(func_005209A0, func_0049FA40);
SAME_AS_BOOT(func_00520A10, func_00459750);
SHARED(func_00520A18, func_0049FAB8);
SHARED(func_00520A98, func_0049FB38);
SAME_AS_BOOT(func_00520C50, Camera_DeactivateMobyDrivenCam);
SHARED(func_00520F70, func_004A0010);
SHARED(func_00521228, InitCamera_5__FP9UpdateCam);
SHARED(func_005213D8, UpdateMobyDrivenCam__FP9UpdateCam);
SAME_AS_BOOT(func_00521908, GetCurrentFrameRate);
SHARED(func_00521910, UpdateCamera_5__FP9UpdateCam);
SAME_AS_BOOT(func_005219D8, InitForCheats);
SHARED(InitCamera_7__FP9UpdateCam, InitCamera_7__FP9UpdateCam);
SHARED(func_00521CF0, func_004A0D90);
SHARED(func_00522228, func_004A12C8);
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/00520938", func_005225B0);
SHARED(func_005225E0, func_004A1680);
SHARED(func_00522628, func_004A16C8);
SHARED(func_005226B0, func_004A1750);
SHARED(func_00522708, func_004A17A8);
SAME_AS_BOOT(func_00522978, GetCurrentFrameRate);
SHARED(UpdateCamera_7__FP9UpdateCam, UpdateCamera_7__FP9UpdateCam);
SHARED(ExitCamera_7__FP9UpdateCam, ExitCamera_7__FP9UpdateCam);
SHARED(InitCamera_19__FP9UpdateCam, InitCamera_19__FP9UpdateCam);
SHARED(UpdateCamera_19__FP9UpdateCam, UpdateCamera_19__FP9UpdateCam);
SHARED(func_00523C68, func_004A2D08);
SHARED(func_00524170, func_004A3210);
SHARED(func_005241A0, func_004A3240);
SHARED(func_005241D8, func_004A3278);
SHARED(func_00524350, func_004A33F0);
SHARED(func_005243A8, func_004A3448);
SHARED(func_00524428, func_004A34C8);
SHARED(func_005244B0, func_004A3550);
SHARED(func_00524548, func_01_00524548);
SHARED(func_00524568, func_01_00524568);
SAME_AS_BOOT(func_00524590, func_00448F90);
SHARED(func_00524598, func_004A3600);
SHARED(ActivateCamera_19__FP9UpdateCamT0, ActivateCamera_19__FP9UpdateCamT0);
SAME_AS_BOOT(func_00524890, InitForCheats);
SAME_AS_BOOT(func_00524898, InitForCheats);
SHARED(func_005248A0, func_01_005248A0);
SHARED(func_005249C0, func_01_005249C0);
SHARED(func_00524D18, func_01_00524D18);
SHARED(func_00524DD0, func_01_00524DD0);
SHARED(ActivateCamera_32__FP9UpdateCamT0, ActivateCamera_32__FP9UpdateCamT0);
SHARED(InitCamera_32__FP9UpdateCam, InitCamera_32__FP9UpdateCam);
SHARED(UpdateCamera_32__FP9UpdateCam, UpdateCamera_32__FP9UpdateCam);
SHARED(ExitCamera_32__FP9UpdateCam, ExitCamera_32__FP9UpdateCam);
SHARED(func_00525070, func_004A4D70);
SHARED(func_00525238, func_004A4F38);
SAME_AS_BOOT(func_005257B8, func_0044D930);
SHARED(sndvtbl_Update_2, sndvtbl_Update_2);
SHARED(func_00525A10, func_004A5710);
SHARED(func_00525C38, func_004A5938);
SHARED(func_00525FA8, func_004A5CA8);
SHARED(func_00526088, func_004A5D88);
SHARED(func_00526190, func_004A5E90);
SHARED(func_00526530, func_004A6230);
SHARED(func_005265D8, func_004A62D8);
SHARED(func_00526A90, func_004A6790);
SHARED(func_005272F0, func_004A6FF0);
SHARED(func_005274A0, func_004A71A0);
SHARED(func_00527AE0, func_004A77E0);
