// Level image 08, .text piece unknown/003c0c18 at 0x003c0c18 (0x58e0 bytes).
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
SHARED(func_003C0EC0, func_00451818);
SHARED(func_003C0FA0, func_004518F8);
SHARED(func_003C1050, func_004519A8);
SHARED(func_003C10B0, func_00451A08);
SHARED(func_003C1388, func_00451CE0);
SHARED(func_003C16E8, func_00452040);
SHARED(func_003C17A8, func_00452100);
SHARED(func_003C1868, func_004521C0);
SHARED(func_003C18E8, func_00452240);
SHARED(func_003C1B90, func_004524E8);
SHARED(func_003C1C08, func_00452560);
SHARED(func_003C1C58, func_004525B0);
SHARED(func_003C2D40, func_01_003C7C80);
SHARED(func_003C3728, func_01_003C8668);
SHARED(func_003C3DA0, func_01_003C8CE0);
SHARED(func_003C3DE8, func_01_003C8D28);
SHARED(func_003C4140, func_01_00512E78);
SHARED(func_003C44B0, func_01_005131E8);
SHARED(func_003C46F8, func_01_00513430);
SHARED(func_003C4A58, func_01_00513790);
SAME_AS_BOOT(func_003C5138, Spawn_Moby6736);
SHARED(UpdateMoby_6736__FP12MobyInstance, UpdateMoby_6736__FP12MobyInstance);
SHARED(func_003C5750, func_01_003C9080);
SHARED(func_003C57D8, func_01_003C9108);
SHARED(func_003C6000, func_01_003C9930);
SHARED(func_003C6138, func_01_003C9A68);
SHARED(func_003C62E8, func_01_003C9C18);
INCLUDE_ASM("build/levels/08/asm/nonmatchings/unknown/003c0c18", func_003C6378);
INCLUDE_ASM("build/levels/08/asm/nonmatchings/unknown/003c0c18", func_003C63A8);
SAME_AS_BOOT(func_003C63B8, InitForCheats);
SHARED(func_003C63C0, func_01_003C9CF0);
SHARED(func_003C63F0, func_01_003C9D20);
SAME_AS_BOOT(func_003C6400, GetCurrentFrameRate);
SHARED(func_003C6408, func_003C3A48);
