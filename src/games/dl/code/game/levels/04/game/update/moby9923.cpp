// Level image 04, .text piece game/update/moby9923 at 0x0042fd98 (0xc7f0 bytes).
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
INCLUDE_ASM("build/levels/04/asm/nonmatchings/game/update/moby9923", func_0042FDF0);
SHARED(func_0042FE40, func_003F28B8);
SHARED(func_00430780, func_003F31F8);
INCLUDE_ASM("build/levels/04/asm/nonmatchings/game/update/moby9923", func_00430A28);
SHARED(UpdateMoby_4236__FP12MobyInstance, UpdateMoby_4236__FP12MobyInstance);
SHARED(func_004329F8, func_003F5470);
SHARED(func_00433100, func_003F5B78);
SAME_AS_BOOT(func_00433378, _M9923_GetExhaustPos);
SHARED(func_004333D0, func_003F5E48);
SHARED(func_00433480, func_003F5EF8);
SHARED(func_004334F0, func_003F5F68);
SHARED(func_00433508, func_003F5F80);
SHARED(func_004336F8, func_003F6170);
SHARED(func_00433730, func_003F61A8);
SHARED(func_00433778, func_003F61F0);
SHARED(func_00433820, func_003F6298);
SHARED(func_00434808, func_003F7280);
SHARED(func_00434AE0, func_003F7558);
SHARED(func_00434EF0, func_003F7968);
SHARED(func_00434FC0, func_003F7A38);
SHARED(func_00435880, func_003F82F8);
SAME_AS_BOOT(func_00435B00, TransitionSpace_UpdateMobySpace);
SHARED(func_00435B30, func_003F85A8);
SHARED(func_00435BB8, func_003F8630);
SHARED(func_00435F60, func_003F89D8);
SAME_AS_BOOT(func_00436448, mode_creditsInit);
SAME_AS_BOOT(func_00436468, M4246_UpdateShotTargeting);
SHARED(func_00436978, func_003F93F0);
SHARED(func_00436A70, func_003F94E8);
SHARED(func_00436C88, func_003F9700);
SHARED(func_00436DE0, func_003F9858);
SHARED(func_00437080, func_003F9AF8);
SHARED(func_00437548, func_003F9FC0);
SHARED(func_00437618, func_003FA090);
SHARED(func_00437D68, func_003FA7E0);
SHARED(func_00437D90, func_003FA808);
SHARED(func_00437DD0, func_003FA848);
SHARED(func_00437ED8, func_003FA950);
SHARED(func_00437F28, func_003FA9A0);
SHARED(func_00438170, func_04_00438170);
SHARED(UpdateMoby_4246__FP12MobyInstance, UpdateMoby_4246__FP12MobyInstance);
INCLUDE_ASM("build/levels/04/asm/nonmatchings/game/update/moby9923", func_00438D38);
SAME_AS_BOOT(func_00438D58, InitForCheats);
SAME_AS_BOOT(func_00438D60, InitForCheats);
SHARED(func_00438D68, func_003FB7E0);
SHARED(func_00439068, func_003FBAE0);
SHARED(func_00439098, func_003FBB10);
SHARED(func_00439170, func_003FBBE8);
SHARED(func_004394A0, func_003FBF18);
SHARED(func_00439E90, func_003FC908);
SHARED(func_0043A300, func_003FCD78);
SHARED(func_0043A458, func_003FCED0);
SAME_AS_BOOT(func_0043A468, M4249_FX_InitStrand);
SHARED(func_0043A4F8, func_003FCF70);
SAME_AS_BOOT(func_0043A548, func_00448F90);
SHARED(func_0043A550, func_003FCFC8);
SHARED(func_0043A988, func_003FD400);
SHARED(func_0043ADB0, func_003FD828);
SHARED(func_0043AF90, func_003FDA08);
SAME_AS_BOOT(func_0043B208, TransitionSpace_UpdateMobySpace);
SHARED(func_0043B238, func_003FDCB0);
SHARED(func_0043B490, func_003FDF08);
SHARED(func_0043B4B0, func_003FDF28);
SHARED(func_0043B858, func_003FE2D0);
SAME_AS_BOOT(func_0043C0E8, func_00459750);
SHARED(func_0043C0F0, func_003FEB68);
SHARED(func_0043C330, func_003FEDA8);
