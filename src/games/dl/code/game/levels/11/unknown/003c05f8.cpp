// Level image 11, .text piece unknown/003c05f8 at 0x003c05f8 (0x7d60 bytes).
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
SHARED(func_003C08A0, func_003A97E0);
SHARED(func_003C1418, func_003AA358);
INCLUDE_ASM("build/levels/11/asm/nonmatchings/unknown/003c05f8", func_003C19D8);
SHARED(func_003C19E8, func_003AA928);
SHARED(func_003C1A70, func_003AA9B0);
SHARED(func_003C1B10, func_003AAA50);
INCLUDE_ASM("build/levels/11/asm/nonmatchings/unknown/003c05f8", func_003C1D80);
SHARED(func_003C1DA8, func_01_003D4270);
SHARED(func_003C1EF8, func_003AAE38);
SHARED(func_003C1F50, func_003AAE90);
SHARED(func_003C1FB8, func_003AAEF8);
SHARED(func_003C2018, func_003AAF58);
SHARED(func_003C2080, func_003AAFC0);
SHARED(func_003C2530, func_003AB470);
INCLUDE_ASM("build/levels/11/asm/nonmatchings/unknown/003c05f8", func_003C2D60);
SHARED(func_003C2D80, func_003AC050);
SHARED(func_003C3668, func_003AC938);
SHARED(func_003C39B8, func_003ACC88);
SHARED(func_003C3BE0, func_003ACEB0);
SHARED(func_003C3C68, func_01_003C7C80);
SHARED(func_003C4650, func_01_003C8668);
SHARED(func_003C4CC8, func_01_003C8CE0);
SHARED(func_003C4D10, func_01_003C8D28);
SHARED(func_003C5068, func_11_003C5068);
SHARED(func_003C5248, func_01_004AA608);
SHARED(func_003C58A0, func_05_003FEDC0);
INCLUDE_ASM("build/levels/11/asm/nonmatchings/unknown/003c05f8", func_003C5970);
SHARED(func_003C5990, func_01_004AAD50);
SHARED(func_003C5EB8, func_01_004AB278);
SHARED(func_003C5FA0, func_01_00512E78);
SHARED(func_003C6310, func_01_005131E8);
SHARED(func_003C6558, func_01_00513430);
SHARED(func_003C68B8, func_01_00513790);
SAME_AS_BOOT(func_003C6F98, Spawn_Moby6736);
SHARED(UpdateMoby_6736__FP12MobyInstance, UpdateMoby_6736__FP12MobyInstance);
SHARED(func_003C75B0, func_01_003C9080);
SHARED(func_003C7638, func_01_003C9108);
SHARED(func_003C7E60, func_01_003C9930);
SHARED(func_003C7F98, func_01_003C9A68);
SHARED(func_003C8148, func_01_003C9C18);
INCLUDE_ASM("build/levels/11/asm/nonmatchings/unknown/003c05f8", func_003C81D8);
INCLUDE_ASM("build/levels/11/asm/nonmatchings/unknown/003c05f8", func_003C8208);
SAME_AS_BOOT(func_003C8218, InitForCheats);
SHARED(func_003C8220, func_01_003C9CF0);
SHARED(func_003C8250, func_01_003C9D20);
SAME_AS_BOOT(func_003C8260, GetCurrentFrameRate);
SHARED(func_003C8268, func_003C3A48);
