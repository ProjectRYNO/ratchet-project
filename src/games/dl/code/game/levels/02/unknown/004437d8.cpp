// Level image 02, .text piece unknown/004437d8 at 0x004437d8 (0x2678 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. SHARED(name,
// shared_name) marks one that other level images have too: decompile it once, in
// code/game/levels/shared/. The build links the compiled function, or the split's
// assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

SHARED(func_004437D8, func_0040CFB8);
SHARED(func_00443890, func_0040D070);
INCLUDE_ASM("build/levels/02/asm/nonmatchings/unknown/004437d8", func_00443B00);
SHARED(func_00443B28, func_0040D308);
SHARED(func_00443C88, func_0040D468);
SHARED(func_00443CE8, func_0040D4C8);
SHARED(func_00443D30, func_0040D510);
SHARED(func_00444190, func_0040D970);
SHARED(func_00444240, func_0040DA20);
SAME_AS_BOOT(func_004442D0, InitForCheats);
SAME_AS_BOOT(func_004442D8, InitForCheats);
SHARED(func_004442E0, func_01_00426C08);
SAME_AS_BOOT(func_004443F0, InitForCheats);
SHARED(func_004443F8, func_00413738);
INCLUDE_ASM("build/levels/02/asm/nonmatchings/unknown/004437d8", func_00444418);
INCLUDE_ASM("build/levels/02/asm/nonmatchings/unknown/004437d8", func_00444440);
INCLUDE_ASM("build/levels/02/asm/nonmatchings/unknown/004437d8", func_00444468);
SHARED(func_00444490, func_01_00426DB0);
SHARED(func_004444D8, func_00413818);
SHARED(func_00444550, func_01_00426E70);
SHARED(func_00444578, func_004138B8);
SHARED(func_004446E8, func_00413A28);
SHARED(func_00444820, func_00413B60);
SHARED(func_004448E0, func_00413C20);
SHARED(func_00444C40, func_00413F80);
SHARED(func_00444E38, func_00414178);
SHARED(UpdateMoby_6908__FP12MobyInstance, UpdateMoby_6908__FP12MobyInstance);
SAME_AS_BOOT(func_00445320, M6908_SpawnMoby);
SHARED(func_00445400, func_00414740);
SHARED(func_004455D0, func_00414910);
SHARED(func_00445648, func_00414988);
SHARED(func_004458C8, func_00414C08);
SHARED(func_004459B8, func_00414CF8);
SAME_AS_BOOT(func_00445CD8, M6908_Icon_Update);
SHARED(func_00445DB8, func_004150F8);
