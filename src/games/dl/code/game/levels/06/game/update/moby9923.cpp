// Level image 06, .text piece game/update/moby9923 at 0x0044c170 (0xc7f0 bytes).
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
INCLUDE_ASM("build/levels/06/asm/nonmatchings/game/update/moby9923", func_0044C1C8);
SHARED(func_0044C218, func_003F28B8);
SHARED(func_0044CB58, func_003F31F8);
INCLUDE_ASM("build/levels/06/asm/nonmatchings/game/update/moby9923", func_0044CE00);
SHARED(UpdateMoby_4236__FP12MobyInstance, UpdateMoby_4236__FP12MobyInstance);
SHARED(func_0044EDD0, func_003F5470);
SHARED(func_0044F4D8, func_003F5B78);
SAME_AS_BOOT(func_0044F750, _M9923_GetExhaustPos);
SHARED(func_0044F7A8, func_003F5E48);
SHARED(func_0044F858, func_003F5EF8);
SHARED(func_0044F8C8, func_003F5F68);
SHARED(func_0044F8E0, func_003F5F80);
SHARED(func_0044FAD0, func_003F6170);
SHARED(func_0044FB08, func_003F61A8);
SHARED(func_0044FB50, func_003F61F0);
SHARED(func_0044FBF8, func_003F6298);
SHARED(func_00450BE0, func_003F7280);
SHARED(func_00450EB8, func_003F7558);
SHARED(func_004512C8, func_003F7968);
SHARED(func_00451398, func_003F7A38);
SHARED(func_00451C58, func_003F82F8);
SAME_AS_BOOT(func_00451ED8, TransitionSpace_UpdateMobySpace);
SHARED(func_00451F08, func_003F85A8);
SHARED(func_00451F90, func_003F8630);
SHARED(func_00452338, func_003F89D8);
SAME_AS_BOOT(func_00452820, mode_creditsInit);
SAME_AS_BOOT(func_00452840, M4246_UpdateShotTargeting);
SHARED(func_00452D50, func_003F93F0);
SHARED(func_00452E48, func_003F94E8);
SHARED(func_00453060, func_003F9700);
SHARED(func_004531B8, func_003F9858);
SHARED(func_00453458, func_003F9AF8);
SHARED(func_00453920, func_003F9FC0);
SHARED(func_004539F0, func_003FA090);
SHARED(func_00454140, func_003FA7E0);
SHARED(func_00454168, func_003FA808);
SHARED(func_004541A8, func_003FA848);
SHARED(func_004542B0, func_003FA950);
SHARED(func_00454300, func_003FA9A0);
INCLUDE_ASM("build/levels/06/asm/nonmatchings/game/update/moby9923", func_00454548);
SHARED(UpdateMoby_4246__FP12MobyInstance, UpdateMoby_4246__FP12MobyInstance);
INCLUDE_ASM("build/levels/06/asm/nonmatchings/game/update/moby9923", func_00455110);
SAME_AS_BOOT(func_00455130, InitForCheats);
SAME_AS_BOOT(func_00455138, InitForCheats);
SHARED(func_00455140, func_003FB7E0);
SHARED(func_00455440, func_003FBAE0);
SHARED(func_00455470, func_003FBB10);
SHARED(func_00455548, func_003FBBE8);
SHARED(func_00455878, func_003FBF18);
SHARED(func_00456268, func_003FC908);
SHARED(func_004566D8, func_003FCD78);
SHARED(func_00456830, func_003FCED0);
SAME_AS_BOOT(func_00456840, M4249_FX_InitStrand);
SHARED(func_004568D0, func_003FCF70);
SAME_AS_BOOT(func_00456920, func_00448F90);
SHARED(func_00456928, func_003FCFC8);
SHARED(func_00456D60, func_003FD400);
SHARED(func_00457188, func_003FD828);
SHARED(func_00457368, func_003FDA08);
SAME_AS_BOOT(func_004575E0, TransitionSpace_UpdateMobySpace);
SHARED(func_00457610, func_003FDCB0);
SHARED(func_00457868, func_003FDF08);
SHARED(func_00457888, func_003FDF28);
SHARED(func_00457C30, func_003FE2D0);
SAME_AS_BOOT(func_004584C0, func_00459750);
SHARED(func_004584C8, func_003FEB68);
SHARED(func_00458708, func_003FEDA8);
