// Level image 05, .text piece unknown/003c25d8 at 0x003c25d8 (0x8d30 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. SHARED(name,
// shared_name) marks one that other level images have too: decompile it once, in
// code/game/levels/shared/. The build links the compiled function, or the split's
// assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

SHARED(UpdateMoby_639__FP12MobyInstance, UpdateMoby_639__FP12MobyInstance);
SHARED(func_003C3228, func_003BA618);
SHARED(func_003C3910, func_003BAD00);
SHARED(func_003C3BE0, func_003BAFD0);
SHARED(func_003C3E48, func_003A97E0);
SHARED(func_003C49C0, func_003AA358);
INCLUDE_ASM("build/levels/05/asm/nonmatchings/unknown/003c25d8", func_003C4F80);
SHARED(func_003C4F90, func_003AA928);
SHARED(func_003C5018, func_003AA9B0);
SHARED(func_003C50B8, func_003AAA50);
INCLUDE_ASM("build/levels/05/asm/nonmatchings/unknown/003c25d8", func_003C5328);
SHARED(func_003C5350, func_01_003D4270);
SHARED(func_003C54A0, func_003AAE38);
SHARED(func_003C54F8, func_003AAE90);
SHARED(func_003C5560, func_003AAEF8);
SHARED(func_003C55C0, func_003AAF58);
SHARED(func_003C5628, func_003AAFC0);
SHARED(func_003C5AD8, func_003AB470);
INCLUDE_ASM("build/levels/05/asm/nonmatchings/unknown/003c25d8", func_003C6308);
SHARED(func_003C6328, func_003AC050);
SHARED(func_003C6C10, func_003AC938);
SHARED(func_003C6F60, func_003ACC88);
SHARED(func_003C7188, func_003ACEB0);
SHARED(func_003C7210, func_00451818);
SHARED(func_003C72F0, func_004518F8);
SHARED(func_003C73A0, func_004519A8);
SHARED(func_003C7400, func_00451A08);
SHARED(func_003C76D8, func_00451CE0);
SHARED(func_003C7A38, func_00452040);
SHARED(func_003C7AF8, func_00452100);
SHARED(func_003C7BB8, func_004521C0);
SHARED(func_003C7C38, func_00452240);
SHARED(func_003C7EE0, func_004524E8);
SHARED(func_003C7F58, func_00452560);
SHARED(func_003C7FA8, func_004525B0);
SHARED(func_003C9090, func_01_003C7C80);
SHARED(func_003C9A78, func_01_003C8668);
SHARED(func_003CA0F0, func_01_003C8CE0);
SHARED(func_003CA138, func_01_003C8D28);
INCLUDE_ASM("build/levels/05/asm/nonmatchings/unknown/003c25d8", func_003CA490);
SHARED(func_003CA560, func_01_003C9080);
SHARED(func_003CA5E8, func_01_003C9108);
SHARED(func_003CAE10, func_01_003C9930);
SHARED(func_003CAF48, func_01_003C9A68);
SHARED(func_003CB0F8, func_01_003C9C18);
INCLUDE_ASM("build/levels/05/asm/nonmatchings/unknown/003c25d8", func_003CB188);
INCLUDE_ASM("build/levels/05/asm/nonmatchings/unknown/003c25d8", func_003CB1B8);
SAME_AS_BOOT(func_003CB1C8, InitForCheats);
SHARED(func_003CB1D0, func_01_003C9CF0);
SHARED(func_003CB200, func_01_003C9D20);
SAME_AS_BOOT(func_003CB210, GetCurrentFrameRate);
SHARED(func_003CB218, func_003C3A48);
