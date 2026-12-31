// Level image 14, .text piece game/update/moby9923 at 0x00417ef0 (0xc7f0 bytes).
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
INCLUDE_ASM("build/levels/14/asm/nonmatchings/game/update/moby9923", func_00417F48);
SHARED(func_00417F98, func_003F28B8);
SHARED(func_004188D8, func_003F31F8);
INCLUDE_ASM("build/levels/14/asm/nonmatchings/game/update/moby9923", func_00418B80);
SHARED(UpdateMoby_4236__FP12MobyInstance, UpdateMoby_4236__FP12MobyInstance);
SHARED(func_0041AB50, func_003F5470);
SHARED(func_0041B258, func_003F5B78);
SAME_AS_BOOT(func_0041B4D0, _M9923_GetExhaustPos);
SHARED(func_0041B528, func_003F5E48);
SHARED(func_0041B5D8, func_003F5EF8);
SHARED(func_0041B648, func_003F5F68);
SHARED(func_0041B660, func_003F5F80);
SHARED(func_0041B850, func_003F6170);
SHARED(func_0041B888, func_003F61A8);
SHARED(func_0041B8D0, func_003F61F0);
SHARED(func_0041B978, func_003F6298);
SHARED(func_0041C960, func_003F7280);
SHARED(func_0041CC38, func_003F7558);
SHARED(func_0041D048, func_003F7968);
SHARED(func_0041D118, func_003F7A38);
SHARED(func_0041D9D8, func_003F82F8);
SAME_AS_BOOT(func_0041DC58, TransitionSpace_UpdateMobySpace);
SHARED(func_0041DC88, func_003F85A8);
SHARED(func_0041DD10, func_003F8630);
SHARED(func_0041E0B8, func_003F89D8);
SAME_AS_BOOT(func_0041E5A0, mode_creditsInit);
SAME_AS_BOOT(func_0041E5C0, M4246_UpdateShotTargeting);
SHARED(func_0041EAD0, func_003F93F0);
SHARED(func_0041EBC8, func_003F94E8);
SHARED(func_0041EDE0, func_003F9700);
SHARED(func_0041EF38, func_003F9858);
SHARED(func_0041F1D8, func_003F9AF8);
SHARED(func_0041F6A0, func_003F9FC0);
SHARED(func_0041F770, func_003FA090);
SHARED(func_0041FEC0, func_003FA7E0);
SHARED(func_0041FEE8, func_003FA808);
SHARED(func_0041FF28, func_003FA848);
SHARED(func_00420030, func_003FA950);
SHARED(func_00420080, func_003FA9A0);
INCLUDE_ASM("build/levels/14/asm/nonmatchings/game/update/moby9923", func_004202C8);
SHARED(UpdateMoby_4246__FP12MobyInstance, UpdateMoby_4246__FP12MobyInstance);
INCLUDE_ASM("build/levels/14/asm/nonmatchings/game/update/moby9923", func_00420E90);
SAME_AS_BOOT(func_00420EB0, InitForCheats);
SAME_AS_BOOT(func_00420EB8, InitForCheats);
SHARED(func_00420EC0, func_003FB7E0);
SHARED(func_004211C0, func_003FBAE0);
SHARED(func_004211F0, func_003FBB10);
SHARED(func_004212C8, func_003FBBE8);
SHARED(func_004215F8, func_003FBF18);
SHARED(func_00421FE8, func_003FC908);
SHARED(func_00422458, func_003FCD78);
SHARED(func_004225B0, func_003FCED0);
SAME_AS_BOOT(func_004225C0, M4249_FX_InitStrand);
SHARED(func_00422650, func_003FCF70);
SAME_AS_BOOT(func_004226A0, func_00448F90);
SHARED(func_004226A8, func_003FCFC8);
SHARED(func_00422AE0, func_003FD400);
SHARED(func_00422F08, func_003FD828);
SHARED(func_004230E8, func_003FDA08);
SAME_AS_BOOT(func_00423360, TransitionSpace_UpdateMobySpace);
SHARED(func_00423390, func_003FDCB0);
SHARED(func_004235E8, func_003FDF08);
SHARED(func_00423608, func_003FDF28);
SHARED(func_004239B0, func_003FE2D0);
SAME_AS_BOOT(func_00424240, func_00459750);
SHARED(func_00424248, func_003FEB68);
SHARED(func_00424488, func_003FEDA8);
