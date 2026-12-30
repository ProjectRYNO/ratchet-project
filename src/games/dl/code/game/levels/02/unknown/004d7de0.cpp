// Level image 02, .text piece unknown/004d7de0 at 0x004d7de0 (0x71e0 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. SHARED(name,
// shared_name) marks one that other level images have too: decompile it once, in
// code/game/levels/shared/. The build links the compiled function, or the split's
// assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

SHARED(func_004D7DE0, func_0049F9D8);
SHARED(func_004D7E48, func_0049FA40);
SAME_AS_BOOT(func_004D7EB8, func_00459750);
SHARED(func_004D7EC0, func_0049FAB8);
SHARED(func_004D7F40, func_0049FB38);
SAME_AS_BOOT(func_004D80F8, Camera_DeactivateMobyDrivenCam);
SHARED(func_004D8418, func_004A0010);
SHARED(func_004D86D0, InitCamera_5__FP9UpdateCam);
SHARED(func_004D8880, UpdateMobyDrivenCam__FP9UpdateCam);
SAME_AS_BOOT(func_004D8DB0, GetCurrentFrameRate);
SHARED(func_004D8DB8, UpdateCamera_5__FP9UpdateCam);
SAME_AS_BOOT(func_004D8E80, InitForCheats);
SHARED(InitCamera_7__FP9UpdateCam, InitCamera_7__FP9UpdateCam);
SHARED(func_004D9198, func_004A0D90);
SHARED(func_004D96D0, func_004A12C8);
INCLUDE_ASM("build/levels/02/asm/nonmatchings/unknown/004d7de0", func_004D9A58);
SHARED(func_004D9A88, func_004A1680);
SHARED(func_004D9AD0, func_004A16C8);
SHARED(func_004D9B58, func_004A1750);
SHARED(func_004D9BB0, func_004A17A8);
SAME_AS_BOOT(func_004D9E20, GetCurrentFrameRate);
SHARED(UpdateCamera_7__FP9UpdateCam, UpdateCamera_7__FP9UpdateCam);
SHARED(ExitCamera_7__FP9UpdateCam, ExitCamera_7__FP9UpdateCam);
SHARED(InitCamera_19__FP9UpdateCam, InitCamera_19__FP9UpdateCam);
SHARED(UpdateCamera_19__FP9UpdateCam, UpdateCamera_19__FP9UpdateCam);
SHARED(func_004DB110, func_004A2D08);
SHARED(func_004DB618, func_004A3210);
SHARED(func_004DB648, func_004A3240);
SHARED(func_004DB680, func_004A3278);
SHARED(func_004DB7F8, func_004A33F0);
SHARED(func_004DB850, func_004A3448);
SHARED(func_004DB8D0, func_004A34C8);
SHARED(func_004DB958, func_004A3550);
SHARED(func_004DB9F0, func_01_00524548);
SHARED(func_004DBA10, func_01_00524568);
SAME_AS_BOOT(func_004DBA38, func_00448F90);
SHARED(func_004DBA40, func_004A3600);
SHARED(ActivateCamera_19__FP9UpdateCamT0, ActivateCamera_19__FP9UpdateCamT0);
SAME_AS_BOOT(func_004DBD38, InitForCheats);
SAME_AS_BOOT(func_004DBD40, InitForCheats);
SHARED(func_004DBD48, func_01_005248A0);
SHARED(func_004DBE68, func_01_005249C0);
SHARED(func_004DC1C0, func_01_00524D18);
SHARED(func_004DC278, func_01_00524DD0);
SHARED(ActivateCamera_32__FP9UpdateCamT0, ActivateCamera_32__FP9UpdateCamT0);
SHARED(InitCamera_32__FP9UpdateCam, InitCamera_32__FP9UpdateCam);
SHARED(UpdateCamera_32__FP9UpdateCam, UpdateCamera_32__FP9UpdateCam);
SHARED(ExitCamera_32__FP9UpdateCam, ExitCamera_32__FP9UpdateCam);
SHARED(func_004DC518, func_004A4D70);
SHARED(func_004DC6E0, func_004A4F38);
SAME_AS_BOOT(func_004DCC60, func_0044D930);
SHARED(sndvtbl_Update_2, sndvtbl_Update_2);
SHARED(func_004DCEB8, func_004A5710);
SHARED(func_004DD0E0, func_004A5938);
SHARED(func_004DD450, func_004A5CA8);
SHARED(func_004DD530, func_004A5D88);
SHARED(func_004DD638, func_004A5E90);
SHARED(func_004DD9D8, func_004A6230);
SHARED(func_004DDA80, func_004A62D8);
SHARED(func_004DDF38, func_004A6790);
SHARED(func_004DE798, func_004A6FF0);
SHARED(func_004DE948, func_004A71A0);
SHARED(func_004DEF88, func_02_004DEF88);
