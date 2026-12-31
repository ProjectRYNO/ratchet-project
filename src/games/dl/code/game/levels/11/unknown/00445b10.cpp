// Level image 11, .text piece unknown/00445b10 at 0x00445b10 (0x2678 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. SHARED(name,
// shared_name) marks one that other level images have too: decompile it once, in
// code/game/levels/shared/. The build links the compiled function, or the split's
// assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

SHARED(func_00445B10, func_0040CFB8);
SHARED(func_00445BC8, func_0040D070);
INCLUDE_ASM("build/levels/11/asm/nonmatchings/unknown/00445b10", func_00445E38);
SHARED(func_00445E60, func_0040D308);
SHARED(func_00445FC0, func_0040D468);
SHARED(func_00446020, func_0040D4C8);
SHARED(func_00446068, func_0040D510);
SHARED(func_004464C8, func_0040D970);
SHARED(func_00446578, func_0040DA20);
SAME_AS_BOOT(func_00446608, InitForCheats);
SAME_AS_BOOT(func_00446610, InitForCheats);
SHARED(func_00446618, func_01_00426C08);
SAME_AS_BOOT(func_00446728, InitForCheats);
SHARED(func_00446730, func_00413738);
INCLUDE_ASM("build/levels/11/asm/nonmatchings/unknown/00445b10", func_00446750);
INCLUDE_ASM("build/levels/11/asm/nonmatchings/unknown/00445b10", func_00446778);
INCLUDE_ASM("build/levels/11/asm/nonmatchings/unknown/00445b10", func_004467A0);
SHARED(func_004467C8, func_01_00426DB0);
SHARED(func_00446810, func_00413818);
SHARED(func_00446888, func_01_00426E70);
SHARED(func_004468B0, func_004138B8);
SHARED(func_00446A20, func_00413A28);
SHARED(func_00446B58, func_00413B60);
SHARED(func_00446C18, func_00413C20);
SHARED(func_00446F78, func_00413F80);
SHARED(func_00447170, func_00414178);
SHARED(UpdateMoby_6908__FP12MobyInstance, UpdateMoby_6908__FP12MobyInstance);
SAME_AS_BOOT(func_00447658, M6908_SpawnMoby);
SHARED(func_00447738, func_00414740);
SHARED(func_00447908, func_00414910);
SHARED(func_00447980, func_00414988);
SHARED(func_00447C00, func_00414C08);
SHARED(func_00447CF0, func_00414CF8);
SAME_AS_BOOT(func_00448010, M6908_Icon_Update);
SHARED(func_004480F0, func_004150F8);
