// Level image 06, .text piece unknown/003c0ff8 at 0x003c0ff8 (0x8020 bytes).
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
SHARED(func_003C12A0, func_003A97E0);
SHARED(func_003C1E18, func_003AA358);
INCLUDE_ASM("build/levels/06/asm/nonmatchings/unknown/003c0ff8", func_003C23D8);
SHARED(func_003C23E8, func_003AA928);
SHARED(func_003C2470, func_003AA9B0);
SHARED(func_003C2510, func_003AAA50);
INCLUDE_ASM("build/levels/06/asm/nonmatchings/unknown/003c0ff8", func_003C2780);
SHARED(func_003C27A8, func_01_003D4270);
SHARED(func_003C28F8, func_003AAE38);
SHARED(func_003C2950, func_003AAE90);
SHARED(func_003C29B8, func_003AAEF8);
SHARED(func_003C2A18, func_003AAF58);
SHARED(func_003C2A80, func_003AAFC0);
SHARED(func_003C2F30, func_003AB470);
INCLUDE_ASM("build/levels/06/asm/nonmatchings/unknown/003c0ff8", func_003C3760);
SHARED(func_003C3780, func_003AC050);
SHARED(func_003C4068, func_003AC938);
SHARED(func_003C43B8, func_003ACC88);
SHARED(func_003C45E0, func_003ACEB0);
SHARED(func_003C4668, func_00451818);
SHARED(func_003C4748, func_004518F8);
SHARED(func_003C47F8, func_004519A8);
SHARED(func_003C4858, func_00451A08);
SHARED(func_003C4B30, func_00451CE0);
SHARED(func_003C4E90, func_00452040);
SHARED(func_003C4F50, func_00452100);
SHARED(func_003C5010, func_004521C0);
SHARED(func_003C5090, func_00452240);
SHARED(func_003C5338, func_004524E8);
SHARED(func_003C53B0, func_00452560);
SHARED(func_003C5400, func_004525B0);
SHARED(func_003C64E8, func_01_003C8668);
SHARED(func_003C6B60, func_01_003C8CE0);
SHARED(func_003C6BA8, func_01_003C8D28);
SHARED(func_003C6F00, func_01_004AA608);
SHARED(func_003C7558, func_05_003FEDC0);
INCLUDE_ASM("build/levels/06/asm/nonmatchings/unknown/003c0ff8", func_003C7628);
SHARED(func_003C7648, func_01_004AAD50);
SHARED(func_003C7B70, func_01_004AB278);
SAME_AS_BOOT(func_003C7C58, Spawn_Moby6736);
SHARED(UpdateMoby_6736__FP12MobyInstance, UpdateMoby_6736__FP12MobyInstance);
SHARED(func_003C8270, func_01_003C9080);
SHARED(func_003C82F8, func_01_003C9108);
SHARED(func_003C8B20, func_01_003C9930);
SHARED(func_003C8C58, func_01_003C9A68);
SHARED(func_003C8E08, func_01_003C9C18);
INCLUDE_ASM("build/levels/06/asm/nonmatchings/unknown/003c0ff8", func_003C8E98);
INCLUDE_ASM("build/levels/06/asm/nonmatchings/unknown/003c0ff8", func_003C8EC8);
SAME_AS_BOOT(func_003C8ED8, InitForCheats);
SHARED(func_003C8EE0, func_01_003C9CF0);
SHARED(func_003C8F10, func_01_003C9D20);
SAME_AS_BOOT(func_003C8F20, GetCurrentFrameRate);
SHARED(func_003C8F28, func_003C3A48);
