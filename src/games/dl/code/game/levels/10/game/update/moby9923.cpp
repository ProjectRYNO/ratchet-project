// Level image 10, .text piece game/update/moby9923 at 0x0041b130 (0xc7f0 bytes).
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
INCLUDE_ASM("build/levels/10/asm/nonmatchings/game/update/moby9923", func_0041B188);
SHARED(func_0041B1D8, func_003F28B8);
SHARED(func_0041BB18, func_003F31F8);
INCLUDE_ASM("build/levels/10/asm/nonmatchings/game/update/moby9923", func_0041BDC0);
SHARED(UpdateMoby_4236__FP12MobyInstance, UpdateMoby_4236__FP12MobyInstance);
SHARED(func_0041DD90, func_003F5470);
SHARED(func_0041E498, func_003F5B78);
SAME_AS_BOOT(func_0041E710, _M9923_GetExhaustPos);
SHARED(func_0041E768, func_003F5E48);
SHARED(func_0041E818, func_003F5EF8);
SHARED(func_0041E888, func_003F5F68);
SHARED(func_0041E8A0, func_003F5F80);
SHARED(func_0041EA90, func_003F6170);
SHARED(func_0041EAC8, func_003F61A8);
SHARED(func_0041EB10, func_003F61F0);
SHARED(func_0041EBB8, func_003F6298);
SHARED(func_0041FBA0, func_003F7280);
SHARED(func_0041FE78, func_003F7558);
SHARED(func_00420288, func_003F7968);
SHARED(func_00420358, func_003F7A38);
SHARED(func_00420C18, func_003F82F8);
SAME_AS_BOOT(func_00420E98, TransitionSpace_UpdateMobySpace);
SHARED(func_00420EC8, func_003F85A8);
SHARED(func_00420F50, func_003F8630);
SHARED(func_004212F8, func_003F89D8);
SAME_AS_BOOT(func_004217E0, mode_creditsInit);
SAME_AS_BOOT(func_00421800, M4246_UpdateShotTargeting);
SHARED(func_00421D10, func_003F93F0);
SHARED(func_00421E08, func_003F94E8);
SHARED(func_00422020, func_003F9700);
SHARED(func_00422178, func_003F9858);
SHARED(func_00422418, func_003F9AF8);
SHARED(func_004228E0, func_003F9FC0);
SHARED(func_004229B0, func_003FA090);
SHARED(func_00423100, func_003FA7E0);
SHARED(func_00423128, func_003FA808);
SHARED(func_00423168, func_003FA848);
SHARED(func_00423270, func_003FA950);
SHARED(func_004232C0, func_003FA9A0);
SHARED(func_00423508, func_10_00423508);
SHARED(UpdateMoby_4246__FP12MobyInstance, UpdateMoby_4246__FP12MobyInstance);
INCLUDE_ASM("build/levels/10/asm/nonmatchings/game/update/moby9923", func_004240D0);
SAME_AS_BOOT(func_004240F0, InitForCheats);
SAME_AS_BOOT(func_004240F8, InitForCheats);
SHARED(func_00424100, func_003FB7E0);
SHARED(func_00424400, func_003FBAE0);
SHARED(func_00424430, func_003FBB10);
SHARED(func_00424508, func_003FBBE8);
SHARED(func_00424838, func_003FBF18);
SHARED(func_00425228, func_003FC908);
SHARED(func_00425698, func_003FCD78);
SHARED(func_004257F0, func_003FCED0);
SAME_AS_BOOT(func_00425800, M4249_FX_InitStrand);
SHARED(func_00425890, func_003FCF70);
SAME_AS_BOOT(func_004258E0, func_00448F90);
SHARED(func_004258E8, func_003FCFC8);
SHARED(func_00425D20, func_003FD400);
SHARED(func_00426148, func_003FD828);
SHARED(func_00426328, func_003FDA08);
SAME_AS_BOOT(func_004265A0, TransitionSpace_UpdateMobySpace);
SHARED(func_004265D0, func_003FDCB0);
SHARED(func_00426828, func_003FDF08);
SHARED(func_00426848, func_003FDF28);
SHARED(func_00426BF0, func_003FE2D0);
SAME_AS_BOOT(func_00427480, func_00459750);
SHARED(func_00427488, func_003FEB68);
SHARED(func_004276C8, func_003FEDA8);
