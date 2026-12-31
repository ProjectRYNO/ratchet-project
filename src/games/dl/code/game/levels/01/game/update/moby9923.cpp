// Level image 01, .text piece game/update/moby9923 at 0x0040b958 (0xc7f0 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. SHARED(name,
// shared_name) marks one that other level images have too: decompile it once, in
// code/game/levels/shared/. The build links the compiled function, or the split's
// assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

SAME_AS_BOOT(M9923_ClearPendingRocket, M9923_ClearPendingRocket);
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/update/moby9923", func_0040B9B0);
SHARED(func_0040BA00, func_003F28B8);
SHARED(func_0040C340, func_003F31F8);
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/update/moby9923", func_0040C5E8);
SHARED(UpdateMoby_4236__FP12MobyInstance, UpdateMoby_4236__FP12MobyInstance);
SHARED(func_0040E5B8, func_003F5470);
SHARED(func_0040ECC0, func_003F5B78);
SAME_AS_BOOT(func_0040EF38, _M9923_GetExhaustPos);
SHARED(func_0040EF90, func_003F5E48);
SHARED(func_0040F040, func_003F5EF8);
SHARED(func_0040F0B0, func_003F5F68);
SHARED(func_0040F0C8, func_003F5F80);
SHARED(func_0040F2B8, func_003F6170);
SHARED(func_0040F2F0, func_003F61A8);
SHARED(func_0040F338, func_003F61F0);
SHARED(func_0040F3E0, func_003F6298);
SHARED(func_004103C8, func_003F7280);
SHARED(func_004106A0, func_003F7558);
SHARED(func_00410AB0, func_003F7968);
SHARED(func_00410B80, func_003F7A38);
SHARED(func_00411440, func_003F82F8);
SAME_AS_BOOT(func_004116C0, TransitionSpace_UpdateMobySpace);
SHARED(func_004116F0, func_003F85A8);
SHARED(func_00411778, func_003F8630);
SHARED(func_00411B20, func_003F89D8);
SAME_AS_BOOT(func_00412008, mode_creditsInit);
SAME_AS_BOOT(func_00412028, M4246_UpdateShotTargeting);
SHARED(func_00412538, func_003F93F0);
SHARED(func_00412630, func_003F94E8);
SHARED(func_00412848, func_003F9700);
SHARED(func_004129A0, func_003F9858);
SHARED(func_00412C40, func_003F9AF8);
SHARED(func_00413108, func_003F9FC0);
SHARED(func_004131D8, func_003FA090);
SHARED(func_00413928, func_003FA7E0);
SHARED(func_00413950, func_003FA808);
SHARED(func_00413990, func_003FA848);
SHARED(func_00413A98, func_003FA950);
SHARED(func_00413AE8, func_003FA9A0);
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/update/moby9923", func_00413D30);
SHARED(UpdateMoby_4246__FP12MobyInstance, UpdateMoby_4246__FP12MobyInstance);
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/update/moby9923", func_004148F8);
SAME_AS_BOOT(func_00414918, InitForCheats);
SAME_AS_BOOT(func_00414920, InitForCheats);
SHARED(func_00414928, func_003FB7E0);
SHARED(func_00414C28, func_003FBAE0);
SHARED(func_00414C58, func_003FBB10);
SHARED(func_00414D30, func_003FBBE8);
SHARED(func_00415060, func_003FBF18);
SHARED(func_00415A50, func_003FC908);
SHARED(func_00415EC0, func_003FCD78);
SHARED(func_00416018, func_003FCED0);
SAME_AS_BOOT(func_00416028, M4249_FX_InitStrand);
SHARED(func_004160B8, func_003FCF70);
SAME_AS_BOOT(func_00416108, func_00448F90);
SHARED(func_00416110, func_003FCFC8);
SHARED(func_00416548, func_003FD400);
SHARED(func_00416970, func_003FD828);
SHARED(func_00416B50, func_003FDA08);
SAME_AS_BOOT(func_00416DC8, TransitionSpace_UpdateMobySpace);
SHARED(func_00416DF8, func_003FDCB0);
SHARED(func_00417050, func_003FDF08);
SHARED(func_00417070, func_003FDF28);
SHARED(func_00417418, func_003FE2D0);
SAME_AS_BOOT(func_00417CA8, func_00459750);
SHARED(func_00417CB0, func_003FEB68);
SHARED(func_00417EF0, func_003FEDA8);
