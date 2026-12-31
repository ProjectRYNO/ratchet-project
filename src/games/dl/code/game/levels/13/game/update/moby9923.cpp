// Level image 13, .text piece game/update/moby9923 at 0x00419790 (0xc7f0 bytes).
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
INCLUDE_ASM("build/levels/13/asm/nonmatchings/game/update/moby9923", func_004197E8);
SHARED(func_00419838, func_003F28B8);
SHARED(func_0041A178, func_003F31F8);
INCLUDE_ASM("build/levels/13/asm/nonmatchings/game/update/moby9923", func_0041A420);
SHARED(UpdateMoby_4236__FP12MobyInstance, UpdateMoby_4236__FP12MobyInstance);
SHARED(func_0041C3F0, func_003F5470);
SHARED(func_0041CAF8, func_003F5B78);
SAME_AS_BOOT(func_0041CD70, _M9923_GetExhaustPos);
SHARED(func_0041CDC8, func_003F5E48);
SHARED(func_0041CE78, func_003F5EF8);
SHARED(func_0041CEE8, func_003F5F68);
SHARED(func_0041CF00, func_003F5F80);
SHARED(func_0041D0F0, func_003F6170);
SHARED(func_0041D128, func_003F61A8);
SHARED(func_0041D170, func_003F61F0);
SHARED(func_0041D218, func_003F6298);
SHARED(func_0041E200, func_003F7280);
SHARED(func_0041E4D8, func_003F7558);
SHARED(func_0041E8E8, func_003F7968);
SHARED(func_0041E9B8, func_003F7A38);
SHARED(func_0041F278, func_003F82F8);
SAME_AS_BOOT(func_0041F4F8, TransitionSpace_UpdateMobySpace);
SHARED(func_0041F528, func_003F85A8);
SHARED(func_0041F5B0, func_003F8630);
SHARED(func_0041F958, func_003F89D8);
SAME_AS_BOOT(func_0041FE40, mode_creditsInit);
SAME_AS_BOOT(func_0041FE60, M4246_UpdateShotTargeting);
SHARED(func_00420370, func_003F93F0);
SHARED(func_00420468, func_003F94E8);
SHARED(func_00420680, func_003F9700);
SHARED(func_004207D8, func_003F9858);
SHARED(func_00420A78, func_003F9AF8);
SHARED(func_00420F40, func_003F9FC0);
SHARED(func_00421010, func_003FA090);
SHARED(func_00421760, func_003FA7E0);
SHARED(func_00421788, func_003FA808);
SHARED(func_004217C8, func_003FA848);
SHARED(func_004218D0, func_003FA950);
SHARED(func_00421920, func_003FA9A0);
SHARED(func_00421B68, func_10_00423508);
SHARED(UpdateMoby_4246__FP12MobyInstance, UpdateMoby_4246__FP12MobyInstance);
INCLUDE_ASM("build/levels/13/asm/nonmatchings/game/update/moby9923", func_00422730);
SAME_AS_BOOT(func_00422750, InitForCheats);
SAME_AS_BOOT(func_00422758, InitForCheats);
SHARED(func_00422760, func_003FB7E0);
SHARED(func_00422A60, func_003FBAE0);
SHARED(func_00422A90, func_003FBB10);
SHARED(func_00422B68, func_003FBBE8);
SHARED(func_00422E98, func_003FBF18);
SHARED(func_00423888, func_003FC908);
SHARED(func_00423CF8, func_003FCD78);
SHARED(func_00423E50, func_003FCED0);
SAME_AS_BOOT(func_00423E60, M4249_FX_InitStrand);
SHARED(func_00423EF0, func_003FCF70);
SAME_AS_BOOT(func_00423F40, func_00448F90);
SHARED(func_00423F48, func_003FCFC8);
SHARED(func_00424380, func_003FD400);
SHARED(func_004247A8, func_003FD828);
SHARED(func_00424988, func_003FDA08);
SAME_AS_BOOT(func_00424C00, TransitionSpace_UpdateMobySpace);
SHARED(func_00424C30, func_003FDCB0);
SHARED(func_00424E88, func_003FDF08);
SHARED(func_00424EA8, func_003FDF28);
SHARED(func_00425250, func_003FE2D0);
SAME_AS_BOOT(func_00425AE0, func_00459750);
SHARED(func_00425AE8, func_003FEB68);
SHARED(func_00425D28, func_003FEDA8);
