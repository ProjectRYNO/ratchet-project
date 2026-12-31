// Level image 02, .text piece game/update/moby9923 at 0x0042de58 (0xc7f0 bytes).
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
INCLUDE_ASM("build/levels/02/asm/nonmatchings/game/update/moby9923", func_0042DEB0);
SHARED(func_0042DF00, func_003F28B8);
SHARED(func_0042E840, func_003F31F8);
INCLUDE_ASM("build/levels/02/asm/nonmatchings/game/update/moby9923", func_0042EAE8);
SHARED(UpdateMoby_4236__FP12MobyInstance, UpdateMoby_4236__FP12MobyInstance);
SHARED(func_00430AB8, func_003F5470);
SHARED(func_004311C0, func_003F5B78);
SAME_AS_BOOT(func_00431438, _M9923_GetExhaustPos);
SHARED(func_00431490, func_003F5E48);
SHARED(func_00431540, func_003F5EF8);
SHARED(func_004315B0, func_003F5F68);
SHARED(func_004315C8, func_003F5F80);
SHARED(func_004317B8, func_003F6170);
SHARED(func_004317F0, func_003F61A8);
SHARED(func_00431838, func_003F61F0);
SHARED(func_004318E0, func_003F6298);
SHARED(func_004328C8, func_003F7280);
SHARED(func_00432BA0, func_003F7558);
SHARED(func_00432FB0, func_003F7968);
SHARED(func_00433080, func_003F7A38);
SHARED(func_00433940, func_003F82F8);
SAME_AS_BOOT(func_00433BC0, TransitionSpace_UpdateMobySpace);
SHARED(func_00433BF0, func_003F85A8);
SHARED(func_00433C78, func_003F8630);
SHARED(func_00434020, func_003F89D8);
SAME_AS_BOOT(func_00434508, mode_creditsInit);
SAME_AS_BOOT(func_00434528, M4246_UpdateShotTargeting);
SHARED(func_00434A38, func_003F93F0);
SHARED(func_00434B30, func_003F94E8);
SHARED(func_00434D48, func_003F9700);
SHARED(func_00434EA0, func_003F9858);
SHARED(func_00435140, func_003F9AF8);
SHARED(func_00435608, func_003F9FC0);
SHARED(func_004356D8, func_003FA090);
SHARED(func_00435E28, func_003FA7E0);
SHARED(func_00435E50, func_003FA808);
SHARED(func_00435E90, func_003FA848);
SHARED(func_00435F98, func_003FA950);
SHARED(func_00435FE8, func_003FA9A0);
INCLUDE_ASM("build/levels/02/asm/nonmatchings/game/update/moby9923", func_00436230);
SHARED(UpdateMoby_4246__FP12MobyInstance, UpdateMoby_4246__FP12MobyInstance);
INCLUDE_ASM("build/levels/02/asm/nonmatchings/game/update/moby9923", func_00436DF8);
SAME_AS_BOOT(func_00436E18, InitForCheats);
SAME_AS_BOOT(func_00436E20, InitForCheats);
SHARED(func_00436E28, func_003FB7E0);
SHARED(func_00437128, func_003FBAE0);
SHARED(func_00437158, func_003FBB10);
SHARED(func_00437230, func_003FBBE8);
SHARED(func_00437560, func_003FBF18);
SHARED(func_00437F50, func_003FC908);
SHARED(func_004383C0, func_003FCD78);
SHARED(func_00438518, func_003FCED0);
SAME_AS_BOOT(func_00438528, M4249_FX_InitStrand);
SHARED(func_004385B8, func_003FCF70);
SAME_AS_BOOT(func_00438608, func_00448F90);
SHARED(func_00438610, func_003FCFC8);
SHARED(func_00438A48, func_003FD400);
SHARED(func_00438E70, func_003FD828);
SHARED(func_00439050, func_003FDA08);
SAME_AS_BOOT(func_004392C8, TransitionSpace_UpdateMobySpace);
SHARED(func_004392F8, func_003FDCB0);
SHARED(func_00439550, func_003FDF08);
SHARED(func_00439570, func_003FDF28);
SHARED(func_00439918, func_003FE2D0);
SAME_AS_BOOT(func_0043A1A8, func_00459750);
SHARED(func_0043A1B0, func_003FEB68);
SHARED(func_0043A3F0, func_003FEDA8);
