// Level image 11, .text piece game/update/moby9923 at 0x00430190 (0xc7f0 bytes).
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
INCLUDE_ASM("build/levels/11/asm/nonmatchings/game/update/moby9923", func_004301E8);
SHARED(func_00430238, func_003F28B8);
SHARED(func_00430B78, func_003F31F8);
INCLUDE_ASM("build/levels/11/asm/nonmatchings/game/update/moby9923", func_00430E20);
SHARED(UpdateMoby_4236__FP12MobyInstance, UpdateMoby_4236__FP12MobyInstance);
SHARED(func_00432DF0, func_003F5470);
SHARED(func_004334F8, func_003F5B78);
SAME_AS_BOOT(func_00433770, _M9923_GetExhaustPos);
SHARED(func_004337C8, func_003F5E48);
SHARED(func_00433878, func_003F5EF8);
SHARED(func_004338E8, func_003F5F68);
SHARED(func_00433900, func_003F5F80);
SHARED(func_00433AF0, func_003F6170);
SHARED(func_00433B28, func_003F61A8);
SHARED(func_00433B70, func_003F61F0);
SHARED(func_00433C18, func_003F6298);
SHARED(func_00434C00, func_003F7280);
SHARED(func_00434ED8, func_003F7558);
SHARED(func_004352E8, func_003F7968);
SHARED(func_004353B8, func_003F7A38);
SHARED(func_00435C78, func_003F82F8);
SAME_AS_BOOT(func_00435EF8, TransitionSpace_UpdateMobySpace);
SHARED(func_00435F28, func_003F85A8);
SHARED(func_00435FB0, func_003F8630);
SHARED(func_00436358, func_003F89D8);
SAME_AS_BOOT(func_00436840, mode_creditsInit);
SAME_AS_BOOT(func_00436860, M4246_UpdateShotTargeting);
SHARED(func_00436D70, func_003F93F0);
SHARED(func_00436E68, func_003F94E8);
SHARED(func_00437080, func_003F9700);
SHARED(func_004371D8, func_003F9858);
SHARED(func_00437478, func_003F9AF8);
SHARED(func_00437940, func_003F9FC0);
SHARED(func_00437A10, func_003FA090);
SHARED(func_00438160, func_003FA7E0);
SHARED(func_00438188, func_003FA808);
SHARED(func_004381C8, func_003FA848);
SHARED(func_004382D0, func_003FA950);
SHARED(func_00438320, func_003FA9A0);
INCLUDE_ASM("build/levels/11/asm/nonmatchings/game/update/moby9923", func_00438568);
SHARED(UpdateMoby_4246__FP12MobyInstance, UpdateMoby_4246__FP12MobyInstance);
INCLUDE_ASM("build/levels/11/asm/nonmatchings/game/update/moby9923", func_00439130);
SAME_AS_BOOT(func_00439150, InitForCheats);
SAME_AS_BOOT(func_00439158, InitForCheats);
SHARED(func_00439160, func_003FB7E0);
SHARED(func_00439460, func_003FBAE0);
SHARED(func_00439490, func_003FBB10);
SHARED(func_00439568, func_003FBBE8);
SHARED(func_00439898, func_003FBF18);
SHARED(func_0043A288, func_003FC908);
SHARED(func_0043A6F8, func_003FCD78);
SHARED(func_0043A850, func_003FCED0);
SAME_AS_BOOT(func_0043A860, M4249_FX_InitStrand);
SHARED(func_0043A8F0, func_003FCF70);
SAME_AS_BOOT(func_0043A940, func_00448F90);
SHARED(func_0043A948, func_003FCFC8);
SHARED(func_0043AD80, func_003FD400);
SHARED(func_0043B1A8, func_003FD828);
SHARED(func_0043B388, func_003FDA08);
SAME_AS_BOOT(func_0043B600, TransitionSpace_UpdateMobySpace);
SHARED(func_0043B630, func_003FDCB0);
SHARED(func_0043B888, func_003FDF08);
SHARED(func_0043B8A8, func_003FDF28);
SHARED(func_0043BC50, func_003FE2D0);
SAME_AS_BOOT(func_0043C4E0, func_00459750);
SHARED(func_0043C4E8, func_003FEB68);
SHARED(func_0043C728, func_003FEDA8);
