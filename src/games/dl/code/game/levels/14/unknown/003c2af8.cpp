// Level image 14, .text piece unknown/003c2af8 at 0x003c2af8 (0x7d60 bytes).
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
SHARED(func_003C2DA0, func_003A97E0);
SHARED(func_003C3918, func_003AA358);
INCLUDE_ASM("build/levels/14/asm/nonmatchings/unknown/003c2af8", func_003C3ED8);
SHARED(func_003C3EE8, func_003AA928);
SHARED(func_003C3F70, func_003AA9B0);
SHARED(func_003C4010, func_003AAA50);
INCLUDE_ASM("build/levels/14/asm/nonmatchings/unknown/003c2af8", func_003C4280);
SHARED(func_003C42A8, func_01_003D4270);
SHARED(func_003C43F8, func_003AAE38);
SHARED(func_003C4450, func_003AAE90);
SHARED(func_003C44B8, func_003AAEF8);
SHARED(func_003C4518, func_003AAF58);
SHARED(func_003C4580, func_003AAFC0);
SHARED(func_003C4A30, func_003AB470);
INCLUDE_ASM("build/levels/14/asm/nonmatchings/unknown/003c2af8", func_003C5260);
SHARED(func_003C5280, func_003AC050);
SHARED(func_003C5B68, func_003AC938);
SHARED(func_003C5EB8, func_003ACC88);
SHARED(func_003C60E0, func_003ACEB0);
SHARED(func_003C6168, func_01_003C7C80);
SHARED(func_003C6B50, func_01_003C8668);
SHARED(func_003C71C8, func_01_003C8CE0);
SHARED(func_003C7210, func_01_003C8D28);
SHARED(func_003C7568, func_11_003C5068);
SHARED(func_003C7748, func_01_004AA608);
SHARED(func_003C7DA0, func_05_003FEDC0);
INCLUDE_ASM("build/levels/14/asm/nonmatchings/unknown/003c2af8", func_003C7E70);
SHARED(func_003C7E90, func_01_004AAD50);
SHARED(func_003C83B8, func_01_004AB278);
SHARED(func_003C84A0, func_01_00512E78);
SHARED(func_003C8810, func_01_005131E8);
SHARED(func_003C8A58, func_01_00513430);
SHARED(func_003C8DB8, func_01_00513790);
SAME_AS_BOOT(func_003C9498, Spawn_Moby6736);
SHARED(UpdateMoby_6736__FP12MobyInstance, UpdateMoby_6736__FP12MobyInstance);
SHARED(func_003C9AB0, func_01_003C9080);
SHARED(func_003C9B38, func_01_003C9108);
SHARED(func_003CA360, func_01_003C9930);
SHARED(func_003CA498, func_01_003C9A68);
SHARED(func_003CA648, func_01_003C9C18);
INCLUDE_ASM("build/levels/14/asm/nonmatchings/unknown/003c2af8", func_003CA6D8);
INCLUDE_ASM("build/levels/14/asm/nonmatchings/unknown/003c2af8", func_003CA708);
SAME_AS_BOOT(func_003CA718, InitForCheats);
SHARED(func_003CA720, func_01_003C9CF0);
SHARED(func_003CA750, func_01_003C9D20);
SAME_AS_BOOT(func_003CA760, GetCurrentFrameRate);
SHARED(func_003CA768, func_003C3A48);
