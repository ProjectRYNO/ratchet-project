// Level image 05, .text piece game/update/moby9923 at 0x00412e18 (0xc7f0 bytes).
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
INCLUDE_ASM("build/levels/05/asm/nonmatchings/game/update/moby9923", func_00412E70);
SHARED(func_00412EC0, func_003F28B8);
SHARED(func_00413800, func_003F31F8);
INCLUDE_ASM("build/levels/05/asm/nonmatchings/game/update/moby9923", func_00413AA8);
SHARED(UpdateMoby_4236__FP12MobyInstance, UpdateMoby_4236__FP12MobyInstance);
SHARED(func_00415A78, func_003F5470);
SHARED(func_00416180, func_003F5B78);
SAME_AS_BOOT(func_004163F8, _M9923_GetExhaustPos);
SHARED(func_00416450, func_003F5E48);
SHARED(func_00416500, func_003F5EF8);
SHARED(func_00416570, func_003F5F68);
SHARED(func_00416588, func_003F5F80);
SHARED(func_00416778, func_003F6170);
SHARED(func_004167B0, func_003F61A8);
SHARED(func_004167F8, func_003F61F0);
SHARED(func_004168A0, func_003F6298);
SHARED(func_00417888, func_003F7280);
SHARED(func_00417B60, func_003F7558);
SHARED(func_00417F70, func_003F7968);
SHARED(func_00418040, func_003F7A38);
SHARED(func_00418900, func_003F82F8);
SAME_AS_BOOT(func_00418B80, TransitionSpace_UpdateMobySpace);
SHARED(func_00418BB0, func_003F85A8);
SHARED(func_00418C38, func_003F8630);
SHARED(func_00418FE0, func_003F89D8);
SAME_AS_BOOT(func_004194C8, mode_creditsInit);
SAME_AS_BOOT(func_004194E8, M4246_UpdateShotTargeting);
SHARED(func_004199F8, func_003F93F0);
SHARED(func_00419AF0, func_003F94E8);
SHARED(func_00419D08, func_003F9700);
SHARED(func_00419E60, func_003F9858);
SHARED(func_0041A100, func_003F9AF8);
SHARED(func_0041A5C8, func_003F9FC0);
SHARED(func_0041A698, func_003FA090);
SHARED(func_0041ADE8, func_003FA7E0);
SHARED(func_0041AE10, func_003FA808);
SHARED(func_0041AE50, func_003FA848);
SHARED(func_0041AF58, func_003FA950);
SHARED(func_0041AFA8, func_003FA9A0);
INCLUDE_ASM("build/levels/05/asm/nonmatchings/game/update/moby9923", func_0041B1F0);
SHARED(UpdateMoby_4246__FP12MobyInstance, UpdateMoby_4246__FP12MobyInstance);
INCLUDE_ASM("build/levels/05/asm/nonmatchings/game/update/moby9923", func_0041BDB8);
SAME_AS_BOOT(func_0041BDD8, InitForCheats);
SAME_AS_BOOT(func_0041BDE0, InitForCheats);
SHARED(func_0041BDE8, func_003FB7E0);
SHARED(func_0041C0E8, func_003FBAE0);
SHARED(func_0041C118, func_003FBB10);
SHARED(func_0041C1F0, func_003FBBE8);
SHARED(func_0041C520, func_003FBF18);
SHARED(func_0041CF10, func_003FC908);
SHARED(func_0041D380, func_003FCD78);
SHARED(func_0041D4D8, func_003FCED0);
SAME_AS_BOOT(func_0041D4E8, M4249_FX_InitStrand);
SHARED(func_0041D578, func_003FCF70);
SAME_AS_BOOT(func_0041D5C8, func_00448F90);
SHARED(func_0041D5D0, func_003FCFC8);
SHARED(func_0041DA08, func_003FD400);
SHARED(func_0041DE30, func_003FD828);
SHARED(func_0041E010, func_003FDA08);
SAME_AS_BOOT(func_0041E288, TransitionSpace_UpdateMobySpace);
SHARED(func_0041E2B8, func_003FDCB0);
SHARED(func_0041E510, func_003FDF08);
SHARED(func_0041E530, func_003FDF28);
SHARED(func_0041E8D8, func_003FE2D0);
SAME_AS_BOOT(func_0041F168, func_00459750);
SHARED(func_0041F170, func_003FEB68);
SHARED(func_0041F3B0, func_003FEDA8);
