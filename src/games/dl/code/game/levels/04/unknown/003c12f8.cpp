// Level image 04, .text piece unknown/003c12f8 at 0x003c12f8 (0x82c0 bytes).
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
SHARED(func_003C15A0, func_003A97E0);
SHARED(func_003C2118, func_003AA358);
INCLUDE_ASM("build/levels/04/asm/nonmatchings/unknown/003c12f8", func_003C26D8);
SHARED(func_003C26E8, func_003AA928);
SHARED(func_003C2770, func_003AA9B0);
SHARED(func_003C2810, func_003AAA50);
INCLUDE_ASM("build/levels/04/asm/nonmatchings/unknown/003c12f8", func_003C2A80);
SHARED(func_003C2AA8, func_01_003D4270);
SHARED(func_003C2BF8, func_003AAE38);
SHARED(func_003C2C50, func_003AAE90);
SHARED(func_003C2CB8, func_003AAEF8);
SHARED(func_003C2D18, func_003AAF58);
SHARED(func_003C2D80, func_003AAFC0);
SHARED(func_003C3230, func_003AB470);
INCLUDE_ASM("build/levels/04/asm/nonmatchings/unknown/003c12f8", func_003C3A60);
SHARED(func_003C3A80, func_003AC050);
SHARED(func_003C4368, func_003AC938);
SHARED(func_003C46B8, func_003ACC88);
SHARED(func_003C48E0, func_003ACEB0);
SHARED(func_003C4968, func_00451818);
SHARED(func_003C4A48, func_004518F8);
SHARED(func_003C4AF8, func_004519A8);
SHARED(func_003C4B58, func_00451A08);
SHARED(func_003C4E30, func_00451CE0);
SHARED(func_003C5190, func_00452040);
SHARED(func_003C5250, func_00452100);
SHARED(func_003C5310, func_004521C0);
SHARED(func_003C5390, func_00452240);
SHARED(func_003C5638, func_004524E8);
SHARED(func_003C56B0, func_00452560);
SHARED(func_003C5700, func_004525B0);
SHARED(func_003C67E8, func_01_003C8668);
SHARED(func_003C6E60, func_01_003C8CE0);
SHARED(func_003C6EA8, func_01_003C8D28);
SHARED(func_003C7200, func_01_00512E78);
SHARED(func_003C7570, func_01_005131E8);
SHARED(func_003C77B8, func_01_00513430);
SHARED(func_003C7B18, func_01_00513790);
SAME_AS_BOOT(func_003C81F8, Spawn_Moby6736);
SHARED(UpdateMoby_6736__FP12MobyInstance, UpdateMoby_6736__FP12MobyInstance);
SHARED(func_003C8810, func_01_003C9080);
SHARED(func_003C8898, func_01_003C9108);
SHARED(func_003C90C0, func_01_003C9930);
SHARED(func_003C91F8, func_01_003C9A68);
SHARED(func_003C93A8, func_01_003C9C18);
INCLUDE_ASM("build/levels/04/asm/nonmatchings/unknown/003c12f8", func_003C9438);
INCLUDE_ASM("build/levels/04/asm/nonmatchings/unknown/003c12f8", func_003C9468);
SAME_AS_BOOT(func_003C9478, InitForCheats);
SHARED(func_003C9480, func_01_003C9CF0);
SHARED(func_003C94B0, func_01_003C9D20);
SAME_AS_BOOT(func_003C94C0, GetCurrentFrameRate);
SHARED(func_003C94C8, func_003C3A48);
