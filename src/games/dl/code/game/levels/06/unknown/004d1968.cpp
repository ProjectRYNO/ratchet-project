// Level image 06, .text piece unknown/004d1968 at 0x004d1968 (0x71d8 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. SHARED(name,
// shared_name) marks one that other level images have too: decompile it once, in
// code/game/levels/shared/. The build links the compiled function, or the split's
// assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

SHARED(func_004D1968, func_0049F9D8);
SHARED(func_004D19D0, func_0049FA40);
SAME_AS_BOOT(func_004D1A40, func_00459750);
SHARED(func_004D1A48, func_0049FAB8);
SHARED(func_004D1AC8, func_0049FB38);
SAME_AS_BOOT(func_004D1C80, Camera_DeactivateMobyDrivenCam);
SHARED(func_004D1FA0, func_004A0010);
SHARED(func_004D2258, InitCamera_5__FP9UpdateCam);
SHARED(func_004D2408, UpdateMobyDrivenCam__FP9UpdateCam);
SAME_AS_BOOT(func_004D2938, GetCurrentFrameRate);
SHARED(func_004D2940, UpdateCamera_5__FP9UpdateCam);
SAME_AS_BOOT(func_004D2A08, InitForCheats);
SHARED(InitCamera_7__FP9UpdateCam, InitCamera_7__FP9UpdateCam);
SHARED(func_004D2D20, func_004A0D90);
SHARED(func_004D3258, func_004A12C8);
INCLUDE_ASM("build/levels/06/asm/nonmatchings/unknown/004d1968", func_004D35E0);
SHARED(func_004D3610, func_004A1680);
SHARED(func_004D3658, func_004A16C8);
SHARED(func_004D36E0, func_004A1750);
SHARED(func_004D3738, func_004A17A8);
SAME_AS_BOOT(func_004D39A8, GetCurrentFrameRate);
SHARED(UpdateCamera_7__FP9UpdateCam, UpdateCamera_7__FP9UpdateCam);
SHARED(ExitCamera_7__FP9UpdateCam, ExitCamera_7__FP9UpdateCam);
SHARED(InitCamera_19__FP9UpdateCam, InitCamera_19__FP9UpdateCam);
SHARED(UpdateCamera_19__FP9UpdateCam, UpdateCamera_19__FP9UpdateCam);
SHARED(func_004D4C98, func_004A2D08);
SHARED(func_004D51A0, func_004A3210);
SHARED(func_004D51D0, func_004A3240);
SHARED(func_004D5208, func_004A3278);
SHARED(func_004D5380, func_004A33F0);
SHARED(func_004D53D8, func_004A3448);
SHARED(func_004D5458, func_004A34C8);
SHARED(func_004D54E0, func_004A3550);
SHARED(func_004D5578, func_01_00524548);
SHARED(func_004D5598, func_01_00524568);
SAME_AS_BOOT(func_004D55C0, func_00448F90);
SHARED(func_004D55C8, func_004A3600);
SHARED(ActivateCamera_19__FP9UpdateCamT0, ActivateCamera_19__FP9UpdateCamT0);
SAME_AS_BOOT(func_004D58C0, InitForCheats);
SAME_AS_BOOT(func_004D58C8, InitForCheats);
SHARED(func_004D58D0, func_01_005248A0);
SHARED(func_004D59F0, func_01_005249C0);
SHARED(func_004D5D48, func_01_00524D18);
SHARED(func_004D5E00, func_01_00524DD0);
SHARED(ActivateCamera_32__FP9UpdateCamT0, ActivateCamera_32__FP9UpdateCamT0);
SHARED(InitCamera_32__FP9UpdateCam, InitCamera_32__FP9UpdateCam);
SHARED(UpdateCamera_32__FP9UpdateCam, UpdateCamera_32__FP9UpdateCam);
SHARED(ExitCamera_32__FP9UpdateCam, ExitCamera_32__FP9UpdateCam);
SHARED(func_004D60A0, func_004A4D70);
SHARED(func_004D6268, func_004A4F38);
SAME_AS_BOOT(func_004D67E8, func_0044D930);
SHARED(sndvtbl_Update_2, sndvtbl_Update_2);
SHARED(func_004D6A40, func_004A5710);
SHARED(func_004D6C68, func_004A5938);
SHARED(func_004D6FD8, func_004A5CA8);
SHARED(func_004D70B8, func_004A5D88);
SHARED(func_004D71C0, func_004A5E90);
SHARED(func_004D7560, func_004A6230);
SHARED(func_004D7608, func_004A62D8);
SHARED(func_004D7AC0, func_004A6790);
SHARED(func_004D8320, func_004A6FF0);
SHARED(func_004D84D0, func_004A71A0);
SHARED(func_004D8B10, func_01_00583550);
