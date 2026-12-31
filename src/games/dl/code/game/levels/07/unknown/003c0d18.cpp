// Level image 07, .text piece unknown/003c0d18 at 0x003c0d18 (0x47b8 bytes).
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
SHARED(func_003C0FC0, func_01_003C7C80);
SHARED(func_003C19A8, func_01_003C8668);
SHARED(func_003C2020, func_01_003C8CE0);
SHARED(func_003C2068, func_01_003C8D28);
SHARED(func_003C23C0, func_01_004AA608);
SHARED(func_003C2A18, func_05_003FEDC0);
INCLUDE_ASM("build/levels/07/asm/nonmatchings/unknown/003c0d18", func_003C2AE8);
SHARED(func_003C2B08, func_01_004AAD50);
SHARED(func_003C3030, func_01_004AB278);
SHARED(func_003C3118, func_01_00512E78);
SHARED(func_003C3488, func_01_005131E8);
SHARED(func_003C36D0, func_01_00513430);
SHARED(func_003C3A30, func_01_00513790);
SAME_AS_BOOT(func_003C4110, Spawn_Moby6736);
SHARED(UpdateMoby_6736__FP12MobyInstance, UpdateMoby_6736__FP12MobyInstance);
SHARED(func_003C4728, func_01_003C9080);
SHARED(func_003C47B0, func_01_003C9108);
SHARED(func_003C4FD8, func_01_003C9930);
SHARED(func_003C5110, func_01_003C9A68);
SHARED(func_003C52C0, func_01_003C9C18);
INCLUDE_ASM("build/levels/07/asm/nonmatchings/unknown/003c0d18", func_003C5350);
INCLUDE_ASM("build/levels/07/asm/nonmatchings/unknown/003c0d18", func_003C5380);
SAME_AS_BOOT(func_003C5390, InitForCheats);
SHARED(func_003C5398, func_01_003C9CF0);
SHARED(func_003C53C8, func_01_003C9D20);
SAME_AS_BOOT(func_003C53D8, GetCurrentFrameRate);
SHARED(func_003C53E0, func_003C3A48);
