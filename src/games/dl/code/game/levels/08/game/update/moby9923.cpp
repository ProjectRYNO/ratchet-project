// Level image 08, .text piece game/update/moby9923 at 0x00423890 (0xc7f0 bytes).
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
INCLUDE_ASM("build/levels/08/asm/nonmatchings/game/update/moby9923", func_004238E8);
SHARED(func_00423938, func_003F28B8);
SHARED(func_00424278, func_003F31F8);
INCLUDE_ASM("build/levels/08/asm/nonmatchings/game/update/moby9923", func_00424520);
SHARED(UpdateMoby_4236__FP12MobyInstance, UpdateMoby_4236__FP12MobyInstance);
SHARED(func_004264F0, func_003F5470);
SHARED(func_00426BF8, func_003F5B78);
SAME_AS_BOOT(func_00426E70, _M9923_GetExhaustPos);
SHARED(func_00426EC8, func_003F5E48);
SHARED(func_00426F78, func_003F5EF8);
SHARED(func_00426FE8, func_003F5F68);
SHARED(func_00427000, func_003F5F80);
SHARED(func_004271F0, func_003F6170);
SHARED(func_00427228, func_003F61A8);
SHARED(func_00427270, func_003F61F0);
SHARED(func_00427318, func_003F6298);
SHARED(func_00428300, func_003F7280);
SHARED(func_004285D8, func_003F7558);
SHARED(func_004289E8, func_003F7968);
SHARED(func_00428AB8, func_003F7A38);
SHARED(func_00429378, func_003F82F8);
SAME_AS_BOOT(func_004295F8, TransitionSpace_UpdateMobySpace);
SHARED(func_00429628, func_003F85A8);
SHARED(func_004296B0, func_003F8630);
SHARED(func_00429A58, func_003F89D8);
SAME_AS_BOOT(func_00429F40, mode_creditsInit);
SAME_AS_BOOT(func_00429F60, M4246_UpdateShotTargeting);
SHARED(func_0042A470, func_003F93F0);
SHARED(func_0042A568, func_003F94E8);
SHARED(func_0042A780, func_003F9700);
SHARED(func_0042A8D8, func_003F9858);
SHARED(func_0042AB78, func_003F9AF8);
SHARED(func_0042B040, func_003F9FC0);
SHARED(func_0042B110, func_003FA090);
SHARED(func_0042B860, func_003FA7E0);
SHARED(func_0042B888, func_003FA808);
SHARED(func_0042B8C8, func_003FA848);
SHARED(func_0042B9D0, func_003FA950);
SHARED(func_0042BA20, func_003FA9A0);
INCLUDE_ASM("build/levels/08/asm/nonmatchings/game/update/moby9923", func_0042BC68);
SHARED(UpdateMoby_4246__FP12MobyInstance, UpdateMoby_4246__FP12MobyInstance);
INCLUDE_ASM("build/levels/08/asm/nonmatchings/game/update/moby9923", func_0042C830);
SAME_AS_BOOT(func_0042C850, InitForCheats);
SAME_AS_BOOT(func_0042C858, InitForCheats);
SHARED(func_0042C860, func_003FB7E0);
SHARED(func_0042CB60, func_003FBAE0);
SHARED(func_0042CB90, func_003FBB10);
SHARED(func_0042CC68, func_003FBBE8);
SHARED(func_0042CF98, func_003FBF18);
SHARED(func_0042D988, func_003FC908);
SHARED(func_0042DDF8, func_003FCD78);
SHARED(func_0042DF50, func_003FCED0);
SAME_AS_BOOT(func_0042DF60, M4249_FX_InitStrand);
SHARED(func_0042DFF0, func_003FCF70);
SAME_AS_BOOT(func_0042E040, func_00448F90);
SHARED(func_0042E048, func_003FCFC8);
SHARED(func_0042E480, func_003FD400);
SHARED(func_0042E8A8, func_003FD828);
SHARED(func_0042EA88, func_003FDA08);
SAME_AS_BOOT(func_0042ED00, TransitionSpace_UpdateMobySpace);
SHARED(func_0042ED30, func_003FDCB0);
SHARED(func_0042EF88, func_003FDF08);
SHARED(func_0042EFA8, func_003FDF28);
SHARED(func_0042F350, func_003FE2D0);
SAME_AS_BOOT(func_0042FBE0, func_00459750);
SHARED(func_0042FBE8, func_003FEB68);
SHARED(func_0042FE28, func_003FEDA8);
