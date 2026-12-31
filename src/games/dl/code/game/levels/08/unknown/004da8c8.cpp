// Level image 08, .text piece unknown/004da8c8 at 0x004da8c8 (0x71b8 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. SHARED(name,
// shared_name) marks one that other level images have too: decompile it once, in
// code/game/levels/shared/. The build links the compiled function, or the split's
// assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

SHARED(func_004DA8C8, func_0049F9D8);
SHARED(func_004DA930, func_0049FA40);
SAME_AS_BOOT(func_004DA9A0, func_00459750);
SHARED(func_004DA9A8, func_0049FAB8);
SHARED(func_004DAA28, func_0049FB38);
SAME_AS_BOOT(func_004DABE0, Camera_DeactivateMobyDrivenCam);
SHARED(func_004DAF00, func_004A0010);
SHARED(func_004DB1B8, InitCamera_5__FP9UpdateCam);
SHARED(func_004DB368, UpdateMobyDrivenCam__FP9UpdateCam);
SAME_AS_BOOT(func_004DB898, GetCurrentFrameRate);
SHARED(func_004DB8A0, UpdateCamera_5__FP9UpdateCam);
SAME_AS_BOOT(func_004DB968, InitForCheats);
SHARED(InitCamera_7__FP9UpdateCam, InitCamera_7__FP9UpdateCam);
SHARED(func_004DBC80, func_004A0D90);
SHARED(func_004DC1B8, func_004A12C8);
INCLUDE_ASM("build/levels/08/asm/nonmatchings/unknown/004da8c8", func_004DC540);
SHARED(func_004DC570, func_004A1680);
SHARED(func_004DC5B8, func_004A16C8);
SHARED(func_004DC640, func_004A1750);
SHARED(func_004DC698, func_004A17A8);
SAME_AS_BOOT(func_004DC908, GetCurrentFrameRate);
SHARED(UpdateCamera_7__FP9UpdateCam, UpdateCamera_7__FP9UpdateCam);
SHARED(ExitCamera_7__FP9UpdateCam, ExitCamera_7__FP9UpdateCam);
SHARED(InitCamera_19__FP9UpdateCam, InitCamera_19__FP9UpdateCam);
SHARED(UpdateCamera_19__FP9UpdateCam, UpdateCamera_19__FP9UpdateCam);
SHARED(func_004DDBF8, func_004A2D08);
SHARED(func_004DE100, func_004A3210);
SHARED(func_004DE130, func_004A3240);
SHARED(func_004DE168, func_004A3278);
SHARED(func_004DE2E0, func_004A33F0);
SHARED(func_004DE338, func_004A3448);
SHARED(func_004DE3B8, func_004A34C8);
SHARED(func_004DE440, func_004A3550);
SHARED(func_004DE4D8, func_01_00524548);
SHARED(func_004DE4F8, func_01_00524568);
SAME_AS_BOOT(func_004DE520, func_00448F90);
SHARED(func_004DE528, func_004A3600);
SHARED(ActivateCamera_19__FP9UpdateCamT0, ActivateCamera_19__FP9UpdateCamT0);
SAME_AS_BOOT(func_004DE820, InitForCheats);
SAME_AS_BOOT(func_004DE828, InitForCheats);
SHARED(func_004DE830, func_01_005248A0);
SHARED(func_004DE950, func_01_005249C0);
SHARED(func_004DECA8, func_01_00524D18);
SHARED(func_004DED60, func_01_00524DD0);
SHARED(ActivateCamera_32__FP9UpdateCamT0, ActivateCamera_32__FP9UpdateCamT0);
SHARED(InitCamera_32__FP9UpdateCam, InitCamera_32__FP9UpdateCam);
SHARED(UpdateCamera_32__FP9UpdateCam, UpdateCamera_32__FP9UpdateCam);
SHARED(ExitCamera_32__FP9UpdateCam, ExitCamera_32__FP9UpdateCam);
SHARED(func_004DF000, func_004A4D70);
SHARED(func_004DF1C8, func_004A4F38);
SAME_AS_BOOT(func_004DF748, func_0044D930);
SHARED(sndvtbl_Update_2, sndvtbl_Update_2);
SHARED(func_004DF9A0, func_004A5710);
SHARED(func_004DFBC8, func_004A5938);
SHARED(func_004DFF38, func_004A5CA8);
SHARED(func_004E0018, func_004A5D88);
SHARED(func_004E0120, func_004A5E90);
SHARED(func_004E04C0, func_004A6230);
SHARED(func_004E0568, func_004A62D8);
SHARED(func_004E0A20, func_004A6790);
SHARED(func_004E1280, func_004A6FF0);
SHARED(func_004E1430, func_004A71A0);
SHARED(func_004E1A70, func_04_00536030);
