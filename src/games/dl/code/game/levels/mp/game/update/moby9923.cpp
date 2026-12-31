// Level image mp, .text piece game/update/moby9923 at 0x003f2810 (0xc7f0 bytes).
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
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby9923", func_003F2868);
SHARED(func_003F28B8, func_003F28B8);
SHARED(func_003F31F8, func_003F31F8);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby9923", func_003F34A0);
SHARED(UpdateMoby_4236__FP12MobyInstance, UpdateMoby_4236__FP12MobyInstance);
SHARED(func_003F5470, func_003F5470);
SHARED(func_003F5B78, func_003F5B78);
SAME_AS_BOOT(func_003F5DF0, _M9923_GetExhaustPos);
SHARED(func_003F5E48, func_003F5E48);
SHARED(func_003F5EF8, func_003F5EF8);
SHARED(func_003F5F68, func_003F5F68);
SHARED(func_003F5F80, func_003F5F80);
SHARED(func_003F6170, func_003F6170);
SHARED(func_003F61A8, func_003F61A8);
SHARED(func_003F61F0, func_003F61F0);
SHARED(func_003F6298, func_003F6298);
SHARED(func_003F7280, func_003F7280);
SHARED(func_003F7558, func_003F7558);
SHARED(func_003F7968, func_003F7968);
SHARED(func_003F7A38, func_003F7A38);
SHARED(func_003F82F8, func_003F82F8);
SAME_AS_BOOT(func_003F8578, TransitionSpace_UpdateMobySpace);
SHARED(func_003F85A8, func_003F85A8);
SHARED(func_003F8630, func_003F8630);
SHARED(func_003F89D8, func_003F89D8);
SAME_AS_BOOT(func_003F8EC0, mode_creditsInit);
SAME_AS_BOOT(func_003F8EE0, M4246_UpdateShotTargeting);
SHARED(func_003F93F0, func_003F93F0);
SHARED(func_003F94E8, func_003F94E8);
SHARED(func_003F9700, func_003F9700);
SHARED(func_003F9858, func_003F9858);
SHARED(func_003F9AF8, func_003F9AF8);
SHARED(func_003F9FC0, func_003F9FC0);
SHARED(func_003FA090, func_003FA090);
SHARED(func_003FA7E0, func_003FA7E0);
SHARED(func_003FA808, func_003FA808);
SHARED(func_003FA848, func_003FA848);
SHARED(func_003FA950, func_003FA950);
SHARED(func_003FA9A0, func_003FA9A0);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby9923", func_003FABE8);
SHARED(UpdateMoby_4246__FP12MobyInstance, UpdateMoby_4246__FP12MobyInstance);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby9923", func_003FB7B0);
SAME_AS_BOOT(func_003FB7D0, InitForCheats);
SAME_AS_BOOT(func_003FB7D8, InitForCheats);
SHARED(func_003FB7E0, func_003FB7E0);
SHARED(func_003FBAE0, func_003FBAE0);
SHARED(func_003FBB10, func_003FBB10);
SHARED(func_003FBBE8, func_003FBBE8);
SHARED(func_003FBF18, func_003FBF18);
SHARED(func_003FC908, func_003FC908);
SHARED(func_003FCD78, func_003FCD78);
SHARED(func_003FCED0, func_003FCED0);
SAME_AS_BOOT(func_003FCEE0, M4249_FX_InitStrand);
SHARED(func_003FCF70, func_003FCF70);
SAME_AS_BOOT(func_003FCFC0, func_00448F90);
SHARED(func_003FCFC8, func_003FCFC8);
SHARED(func_003FD400, func_003FD400);
SHARED(func_003FD828, func_003FD828);
SHARED(func_003FDA08, func_003FDA08);
SAME_AS_BOOT(func_003FDC80, TransitionSpace_UpdateMobySpace);
SHARED(func_003FDCB0, func_003FDCB0);
SHARED(func_003FDF08, func_003FDF08);
SHARED(func_003FDF28, func_003FDF28);
SHARED(func_003FE2D0, func_003FE2D0);
SAME_AS_BOOT(func_003FEB60, func_00459750);
SHARED(func_003FEB68, func_003FEB68);
SHARED(func_003FEDA8, func_003FEDA8);
