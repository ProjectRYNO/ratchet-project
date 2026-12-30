// Level image 06, .text piece unknown/00461af0 at 0x00461af0 (0x2678 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. SHARED(name,
// shared_name) marks one that other level images have too: decompile it once, in
// code/game/levels/shared/. The build links the compiled function, or the split's
// assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

SHARED(func_00461AF0, func_0040CFB8);
SHARED(func_00461BA8, func_0040D070);
INCLUDE_ASM("build/levels/06/asm/nonmatchings/unknown/00461af0", func_00461E18);
SHARED(func_00461E40, func_0040D308);
SHARED(func_00461FA0, func_0040D468);
SHARED(func_00462000, func_0040D4C8);
SHARED(func_00462048, func_0040D510);
SHARED(func_004624A8, func_0040D970);
SHARED(func_00462558, func_0040DA20);
SAME_AS_BOOT(func_004625E8, InitForCheats);
SAME_AS_BOOT(func_004625F0, InitForCheats);
SHARED(func_004625F8, func_01_00426C08);
SAME_AS_BOOT(func_00462708, InitForCheats);
INCLUDE_ASM("build/levels/06/asm/nonmatchings/unknown/00461af0", func_00462710);
INCLUDE_ASM("build/levels/06/asm/nonmatchings/unknown/00461af0", func_00462730);
INCLUDE_ASM("build/levels/06/asm/nonmatchings/unknown/00461af0", func_00462758);
INCLUDE_ASM("build/levels/06/asm/nonmatchings/unknown/00461af0", func_00462780);
SHARED(func_004627A8, func_01_00426DB0);
SHARED(func_004627F0, func_00413818);
SHARED(func_00462868, func_01_00426E70);
SHARED(func_00462890, func_004138B8);
SHARED(func_00462A00, func_00413A28);
SHARED(func_00462B38, func_00413B60);
SHARED(func_00462BF8, func_00413C20);
SHARED(func_00462F58, func_00413F80);
SHARED(func_00463150, func_00414178);
SHARED(UpdateMoby_6908__FP12MobyInstance, UpdateMoby_6908__FP12MobyInstance);
SAME_AS_BOOT(func_00463638, M6908_SpawnMoby);
SHARED(func_00463718, func_00414740);
SHARED(func_004638E8, func_00414910);
SHARED(func_00463960, func_00414988);
SHARED(func_00463BE0, func_00414C08);
SHARED(func_00463CD0, func_00414CF8);
SAME_AS_BOOT(func_00463FF0, M6908_Icon_Update);
SHARED(func_004640D0, func_004150F8);
