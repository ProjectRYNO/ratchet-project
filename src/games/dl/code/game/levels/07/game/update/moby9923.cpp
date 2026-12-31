// Level image 07, .text piece game/update/moby9923 at 0x004325c8 (0xc7f0 bytes).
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
INCLUDE_ASM("build/levels/07/asm/nonmatchings/game/update/moby9923", func_00432620);
SHARED(func_00432670, func_003F28B8);
SHARED(func_00432FB0, func_003F31F8);
INCLUDE_ASM("build/levels/07/asm/nonmatchings/game/update/moby9923", func_00433258);
SHARED(UpdateMoby_4236__FP12MobyInstance, UpdateMoby_4236__FP12MobyInstance);
SHARED(func_00435228, func_003F5470);
SHARED(func_00435930, func_003F5B78);
SAME_AS_BOOT(func_00435BA8, _M9923_GetExhaustPos);
SHARED(func_00435C00, func_003F5E48);
SHARED(func_00435CB0, func_003F5EF8);
SHARED(func_00435D20, func_003F5F68);
SHARED(func_00435D38, func_003F5F80);
SHARED(func_00435F28, func_003F6170);
SHARED(func_00435F60, func_003F61A8);
SHARED(func_00435FA8, func_003F61F0);
SHARED(func_00436050, func_003F6298);
SHARED(func_00437038, func_003F7280);
SHARED(func_00437310, func_003F7558);
SHARED(func_00437720, func_003F7968);
SHARED(func_004377F0, func_003F7A38);
SHARED(func_004380B0, func_003F82F8);
SAME_AS_BOOT(func_00438330, TransitionSpace_UpdateMobySpace);
SHARED(func_00438360, func_003F85A8);
SHARED(func_004383E8, func_003F8630);
SHARED(func_00438790, func_003F89D8);
SAME_AS_BOOT(func_00438C78, mode_creditsInit);
SAME_AS_BOOT(func_00438C98, M4246_UpdateShotTargeting);
SHARED(func_004391A8, func_003F93F0);
SHARED(func_004392A0, func_003F94E8);
SHARED(func_004394B8, func_003F9700);
SHARED(func_00439610, func_003F9858);
SHARED(func_004398B0, func_003F9AF8);
SHARED(func_00439D78, func_003F9FC0);
SHARED(func_00439E48, func_003FA090);
SHARED(func_0043A598, func_003FA7E0);
SHARED(func_0043A5C0, func_003FA808);
SHARED(func_0043A600, func_003FA848);
SHARED(func_0043A708, func_003FA950);
SHARED(func_0043A758, func_003FA9A0);
INCLUDE_ASM("build/levels/07/asm/nonmatchings/game/update/moby9923", func_0043A9A0);
SHARED(UpdateMoby_4246__FP12MobyInstance, UpdateMoby_4246__FP12MobyInstance);
INCLUDE_ASM("build/levels/07/asm/nonmatchings/game/update/moby9923", func_0043B568);
SAME_AS_BOOT(func_0043B588, InitForCheats);
SAME_AS_BOOT(func_0043B590, InitForCheats);
SHARED(func_0043B598, func_003FB7E0);
SHARED(func_0043B898, func_003FBAE0);
SHARED(func_0043B8C8, func_003FBB10);
SHARED(func_0043B9A0, func_003FBBE8);
SHARED(func_0043BCD0, func_003FBF18);
SHARED(func_0043C6C0, func_003FC908);
SHARED(func_0043CB30, func_003FCD78);
SHARED(func_0043CC88, func_003FCED0);
SAME_AS_BOOT(func_0043CC98, M4249_FX_InitStrand);
SHARED(func_0043CD28, func_003FCF70);
SAME_AS_BOOT(func_0043CD78, func_00448F90);
SHARED(func_0043CD80, func_003FCFC8);
SHARED(func_0043D1B8, func_003FD400);
SHARED(func_0043D5E0, func_003FD828);
SHARED(func_0043D7C0, func_003FDA08);
SAME_AS_BOOT(func_0043DA38, TransitionSpace_UpdateMobySpace);
SHARED(func_0043DA68, func_003FDCB0);
SHARED(func_0043DCC0, func_003FDF08);
SHARED(func_0043DCE0, func_003FDF28);
SHARED(func_0043E088, func_003FE2D0);
SAME_AS_BOOT(func_0043E918, func_00459750);
SHARED(func_0043E920, func_003FEB68);
SHARED(func_0043EB60, func_003FEDA8);
