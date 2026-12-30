// Level image 02, .text piece unknown/003c2078 at 0x003c2078 (0x82c0 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. SHARED(name,
// shared_name) marks one that other level images have too: decompile it once, in
// code/game/levels/shared/. The build links the compiled function, or the split's
// assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

SHARED(UpdateMoby_775__FP12MobyInstance, UpdateMoby_775__FP12MobyInstance);
SHARED(func_003C2320, func_003A97E0);
SHARED(func_003C2E98, func_003AA358);
INCLUDE_ASM("build/levels/02/asm/nonmatchings/unknown/003c2078", func_003C3458);
SHARED(func_003C3468, func_003AA928);
SHARED(func_003C34F0, func_003AA9B0);
SHARED(func_003C3590, func_003AAA50);
INCLUDE_ASM("build/levels/02/asm/nonmatchings/unknown/003c2078", func_003C3800);
SHARED(func_003C3828, func_01_003D4270);
SHARED(func_003C3978, func_003AAE38);
SHARED(func_003C39D0, func_003AAE90);
SHARED(func_003C3A38, func_003AAEF8);
SHARED(func_003C3A98, func_003AAF58);
SHARED(func_003C3B00, func_003AAFC0);
SHARED(func_003C3FB0, func_003AB470);
INCLUDE_ASM("build/levels/02/asm/nonmatchings/unknown/003c2078", func_003C47E0);
SHARED(func_003C4800, func_003AC050);
SHARED(func_003C50E8, func_003AC938);
SHARED(func_003C5438, func_003ACC88);
SHARED(func_003C5660, func_003ACEB0);
SHARED(func_003C56E8, func_00451818);
SHARED(func_003C57C8, func_004518F8);
SHARED(func_003C5878, func_004519A8);
SHARED(func_003C58D8, func_00451A08);
SHARED(func_003C5BB0, func_00451CE0);
SHARED(func_003C5F10, func_00452040);
SHARED(func_003C5FD0, func_00452100);
SHARED(func_003C6090, func_004521C0);
SHARED(func_003C6110, func_00452240);
SHARED(func_003C63B8, func_004524E8);
SHARED(func_003C6430, func_00452560);
SHARED(func_003C6480, func_004525B0);
SHARED(func_003C7568, func_01_003C8668);
SHARED(func_003C7BE0, func_01_003C8CE0);
SHARED(func_003C7C28, func_01_003C8D28);
SHARED(func_003C7F80, func_01_00512E78);
SHARED(func_003C82F0, func_01_005131E8);
SHARED(func_003C8538, func_01_00513430);
SHARED(func_003C8898, func_01_00513790);
SAME_AS_BOOT(func_003C8F78, Spawn_Moby6736);
SHARED(UpdateMoby_6736__FP12MobyInstance, UpdateMoby_6736__FP12MobyInstance);
SHARED(func_003C9590, func_01_003C9080);
SHARED(func_003C9618, func_01_003C9108);
SHARED(func_003C9E40, func_01_003C9930);
SHARED(func_003C9F78, func_01_003C9A68);
SHARED(func_003CA128, func_01_003C9C18);
INCLUDE_ASM("build/levels/02/asm/nonmatchings/unknown/003c2078", func_003CA1B8);
INCLUDE_ASM("build/levels/02/asm/nonmatchings/unknown/003c2078", func_003CA1E8);
SAME_AS_BOOT(func_003CA1F8, InitForCheats);
SHARED(func_003CA200, func_01_003C9CF0);
INCLUDE_ASM("build/levels/02/asm/nonmatchings/unknown/003c2078", func_003CA230);
SAME_AS_BOOT(func_003CA240, GetCurrentFrameRate);
SHARED(func_003CA248, func_003C3A48);
