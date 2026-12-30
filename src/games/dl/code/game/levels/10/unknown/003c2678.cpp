// Level image 10, .text piece unknown/003c2678 at 0x003c2678 (0x7cb0 bytes).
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
SHARED(func_003C2920, func_003A97E0);
SHARED(func_003C3498, func_003AA358);
INCLUDE_ASM("build/levels/10/asm/nonmatchings/unknown/003c2678", func_003C3A58);
SHARED(func_003C3A68, func_003AA928);
SHARED(func_003C3AF0, func_003AA9B0);
SHARED(func_003C3B90, func_003AAA50);
INCLUDE_ASM("build/levels/10/asm/nonmatchings/unknown/003c2678", func_003C3E00);
SHARED(func_003C3E28, func_01_003D4270);
SHARED(func_003C3F78, func_003AAE38);
SHARED(func_003C3FD0, func_003AAE90);
SHARED(func_003C4038, func_003AAEF8);
SHARED(func_003C4098, func_003AAF58);
SHARED(func_003C4100, func_003AAFC0);
SHARED(func_003C45B0, func_003AB470);
INCLUDE_ASM("build/levels/10/asm/nonmatchings/unknown/003c2678", func_003C4DE0);
SHARED(func_003C4E00, func_003AC050);
SHARED(func_003C56E8, func_003AC938);
SHARED(func_003C5A38, func_003ACC88);
SHARED(func_003C5C60, func_003ACEB0);
SHARED(func_003C5CE8, func_00451818);
SHARED(func_003C5DC8, func_004518F8);
SHARED(func_003C5E78, func_004519A8);
SHARED(func_003C5ED8, func_00451A08);
SHARED(func_003C61B0, func_00451CE0);
SHARED(func_003C6510, func_00452040);
SHARED(func_003C65D0, func_00452100);
SHARED(func_003C6690, func_004521C0);
SHARED(func_003C6710, func_00452240);
SHARED(func_003C69B8, func_004524E8);
SHARED(func_003C6A30, func_00452560);
SHARED(func_003C6A80, func_004525B0);
SHARED(func_003C7B68, func_01_003C7C80);
SHARED(func_003C8550, func_01_003C8668);
SHARED(func_003C8BC8, func_01_003C8CE0);
SHARED(func_003C8C10, func_01_003C8D28);
SAME_AS_BOOT(func_003C8F68, Spawn_Moby6736);
SHARED(UpdateMoby_6736__FP12MobyInstance, UpdateMoby_6736__FP12MobyInstance);
SHARED(func_003C9580, func_01_003C9080);
SHARED(func_003C9608, func_01_003C9108);
SHARED(func_003C9E30, func_01_003C9930);
SHARED(func_003C9F68, func_01_003C9A68);
SHARED(func_003CA118, func_01_003C9C18);
INCLUDE_ASM("build/levels/10/asm/nonmatchings/unknown/003c2678", func_003CA1A8);
INCLUDE_ASM("build/levels/10/asm/nonmatchings/unknown/003c2678", func_003CA1D8);
SAME_AS_BOOT(func_003CA1E8, InitForCheats);
SHARED(func_003CA1F0, func_01_003C9CF0);
SHARED(func_003CA220, func_01_003C9D20);
SAME_AS_BOOT(func_003CA230, GetCurrentFrameRate);
SHARED(func_003CA238, func_003C3A48);
