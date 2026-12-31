// Level image 15, .text piece game/update/moby9923 at 0x004324e0 (0xc7f0 bytes).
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
INCLUDE_ASM("build/levels/15/asm/nonmatchings/game/update/moby9923", func_00432538);
SHARED(func_00432588, func_003F28B8);
SHARED(func_00432EC8, func_003F31F8);
INCLUDE_ASM("build/levels/15/asm/nonmatchings/game/update/moby9923", func_00433170);
SHARED(UpdateMoby_4236__FP12MobyInstance, UpdateMoby_4236__FP12MobyInstance);
SHARED(func_00435140, func_003F5470);
SHARED(func_00435848, func_003F5B78);
SAME_AS_BOOT(func_00435AC0, _M9923_GetExhaustPos);
SHARED(func_00435B18, func_003F5E48);
SHARED(func_00435BC8, func_003F5EF8);
SHARED(func_00435C38, func_003F5F68);
SHARED(func_00435C50, func_003F5F80);
SHARED(func_00435E40, func_003F6170);
SHARED(func_00435E78, func_003F61A8);
SHARED(func_00435EC0, func_003F61F0);
SHARED(func_00435F68, func_003F6298);
SHARED(func_00436F50, func_003F7280);
SHARED(func_00437228, func_003F7558);
SHARED(func_00437638, func_003F7968);
SHARED(func_00437708, func_003F7A38);
SHARED(func_00437FC8, func_003F82F8);
SAME_AS_BOOT(func_00438248, TransitionSpace_UpdateMobySpace);
SHARED(func_00438278, func_003F85A8);
SHARED(func_00438300, func_003F8630);
SHARED(func_004386A8, func_003F89D8);
SAME_AS_BOOT(func_00438B90, mode_creditsInit);
SAME_AS_BOOT(func_00438BB0, M4246_UpdateShotTargeting);
SHARED(func_004390C0, func_003F93F0);
SHARED(func_004391B8, func_003F94E8);
SHARED(func_004393D0, func_003F9700);
SHARED(func_00439528, func_003F9858);
SHARED(func_004397C8, func_003F9AF8);
SHARED(func_00439C90, func_003F9FC0);
SHARED(func_00439D60, func_003FA090);
SHARED(func_0043A4B0, func_003FA7E0);
SHARED(func_0043A4D8, func_003FA808);
SHARED(func_0043A518, func_003FA848);
SHARED(func_0043A620, func_003FA950);
SHARED(func_0043A670, func_003FA9A0);
SHARED(func_0043A8B8, func_04_00438170);
SHARED(UpdateMoby_4246__FP12MobyInstance, UpdateMoby_4246__FP12MobyInstance);
INCLUDE_ASM("build/levels/15/asm/nonmatchings/game/update/moby9923", func_0043B480);
SAME_AS_BOOT(func_0043B4A0, InitForCheats);
SAME_AS_BOOT(func_0043B4A8, InitForCheats);
SHARED(func_0043B4B0, func_003FB7E0);
SHARED(func_0043B7B0, func_003FBAE0);
SHARED(func_0043B7E0, func_003FBB10);
SHARED(func_0043B8B8, func_003FBBE8);
SHARED(func_0043BBE8, func_003FBF18);
SHARED(func_0043C5D8, func_003FC908);
SHARED(func_0043CA48, func_003FCD78);
SHARED(func_0043CBA0, func_003FCED0);
SAME_AS_BOOT(func_0043CBB0, M4249_FX_InitStrand);
SHARED(func_0043CC40, func_003FCF70);
SAME_AS_BOOT(func_0043CC90, func_00448F90);
SHARED(func_0043CC98, func_003FCFC8);
SHARED(func_0043D0D0, func_003FD400);
SHARED(func_0043D4F8, func_003FD828);
SHARED(func_0043D6D8, func_003FDA08);
SAME_AS_BOOT(func_0043D950, TransitionSpace_UpdateMobySpace);
SHARED(func_0043D980, func_003FDCB0);
SHARED(func_0043DBD8, func_003FDF08);
SHARED(func_0043DBF8, func_003FDF28);
SHARED(func_0043DFA0, func_003FE2D0);
SAME_AS_BOOT(func_0043E830, func_00459750);
SHARED(func_0043E838, func_003FEB68);
SHARED(func_0043EA78, func_003FEDA8);
