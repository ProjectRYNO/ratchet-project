// Level image 05, .text piece unknown/004fca10 at 0x004fca10 (0x8330 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. SHARED(name,
// shared_name) marks one that other level images have too: decompile it once, in
// code/game/levels/shared/. The build links the compiled function, or the split's
// assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

SHARED(func_004FCA10, func_0049F9D8);
SHARED(func_004FCA78, func_0049FA40);
SAME_AS_BOOT(func_004FCAE8, func_00459750);
SHARED(func_004FCAF0, func_0049FAB8);
SHARED(func_004FCB70, func_0049FB38);
SAME_AS_BOOT(func_004FCD28, Camera_DeactivateMobyDrivenCam);
SHARED(func_004FD048, func_004A0010);
SHARED(func_004FD300, InitCamera_5__FP9UpdateCam);
SHARED(func_004FD4B0, UpdateMobyDrivenCam__FP9UpdateCam);
SAME_AS_BOOT(func_004FD9E0, GetCurrentFrameRate);
SHARED(func_004FD9E8, UpdateCamera_5__FP9UpdateCam);
SAME_AS_BOOT(func_004FDAB0, InitForCheats);
SHARED(InitCamera_7__FP9UpdateCam, InitCamera_7__FP9UpdateCam);
SHARED(func_004FDDC8, func_004A0D90);
SHARED(func_004FE300, func_004A12C8);
INCLUDE_ASM("build/levels/05/asm/nonmatchings/unknown/004fca10", func_004FE688);
SHARED(func_004FE6B8, func_004A1680);
SHARED(func_004FE700, func_004A16C8);
SHARED(func_004FE788, func_004A1750);
SHARED(func_004FE7E0, func_004A17A8);
SAME_AS_BOOT(func_004FEA50, GetCurrentFrameRate);
SHARED(UpdateCamera_7__FP9UpdateCam, UpdateCamera_7__FP9UpdateCam);
SHARED(ExitCamera_7__FP9UpdateCam, ExitCamera_7__FP9UpdateCam);
SHARED(InitCamera_19__FP9UpdateCam, InitCamera_19__FP9UpdateCam);
SHARED(UpdateCamera_19__FP9UpdateCam, UpdateCamera_19__FP9UpdateCam);
SHARED(func_004FFD40, func_004A2D08);
SHARED(func_00500248, func_004A3210);
SHARED(func_00500278, func_004A3240);
SHARED(func_005002B0, func_004A3278);
SAME_AS_BOOT(func_00500428, func_00438C80);
SHARED(func_00500430, func_004A34C8);
SHARED(func_005004B8, func_004A3550);
SHARED(func_00500550, func_01_00524548);
SHARED(func_00500570, func_01_00524568);
SAME_AS_BOOT(func_00500598, func_00448F90);
SHARED(func_005005A0, func_004A3600);
SHARED(ActivateCamera_19__FP9UpdateCamT0, ActivateCamera_19__FP9UpdateCamT0);
SAME_AS_BOOT(func_00500898, InitForCheats);
SAME_AS_BOOT(func_005008A0, InitForCheats);
SHARED(func_005008A8, func_01_005248A0);
SHARED(func_005009C8, func_01_005249C0);
SHARED(func_00500D20, func_01_00524D18);
SHARED(func_00500DD8, func_01_00524DD0);
SHARED(func_00500E60, func_004A3B18);
SHARED(InitCamera_29__FP9UpdateCam, InitCamera_29__FP9UpdateCam);
INCLUDE_ASM("build/levels/05/asm/nonmatchings/unknown/004fca10", func_00501318);
SHARED(func_00501348, func_004A4000);
SHARED(func_00501AE8, func_004A47A0);
SHARED(ActivateCamera_29__FP9UpdateCamT0, ActivateCamera_29__FP9UpdateCamT0);
SHARED(ExitCamera_29__FP9UpdateCam, ExitCamera_29__FP9UpdateCam);
SHARED(ActivateCamera_32__FP9UpdateCamT0, ActivateCamera_32__FP9UpdateCamT0);
SHARED(InitCamera_32__FP9UpdateCam, InitCamera_32__FP9UpdateCam);
SHARED(UpdateCamera_32__FP9UpdateCam, UpdateCamera_32__FP9UpdateCam);
SHARED(ExitCamera_32__FP9UpdateCam, ExitCamera_32__FP9UpdateCam);
SHARED(func_005022D0, func_004A4D70);
SHARED(func_00502498, func_004A4F38);
SAME_AS_BOOT(func_00502A18, func_0044D930);
SHARED(sndvtbl_Update_2, sndvtbl_Update_2);
SHARED(func_00502C70, func_004A5710);
SHARED(func_00502E98, func_004A5938);
SHARED(func_00503208, func_004A5CA8);
SHARED(func_005032E8, func_004A5D88);
SHARED(func_005033F0, func_004A5E90);
SHARED(func_00503790, func_004A6230);
SHARED(func_00503838, func_004A62D8);
SHARED(func_00503CF0, func_004A6790);
SHARED(func_00504550, func_004A6FF0);
SHARED(func_00504700, func_004A71A0);
