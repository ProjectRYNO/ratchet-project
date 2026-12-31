// Level image 01, .text piece unknown/00426100 at 0x00426100 (0x6390 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. SHARED(name,
// shared_name) marks one that other level images have too: decompile it once, in
// code/game/levels/shared/. The build links the compiled function, or the split's
// assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

SHARED(func_00426100, func_0040CFB8);
SHARED(func_004261B8, func_0040D070);
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/00426100", func_00426428);
SHARED(func_00426450, func_0040D308);
SHARED(func_004265B0, func_0040D468);
SHARED(func_00426610, func_0040D4C8);
SHARED(func_00426658, func_0040D510);
SHARED(func_00426AB8, func_0040D970);
SHARED(func_00426B68, func_0040DA20);
SAME_AS_BOOT(func_00426BF8, InitForCheats);
SAME_AS_BOOT(func_00426C00, InitForCheats);
SHARED(func_00426C08, func_01_00426C08);
SHARED(func_00426D18, func_00413738);
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/00426100", func_00426D38);
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/00426100", func_00426D60);
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/00426100", func_00426D88);
SHARED(func_00426DB0, func_01_00426DB0);
SHARED(func_00426DF8, func_00413818);
SHARED(func_00426E70, func_01_00426E70);
SHARED(func_00426E98, func_004138B8);
SHARED(func_00427008, func_00413A28);
SHARED(func_00427140, func_00413B60);
SHARED(func_00427200, func_00413C20);
SHARED(func_00427560, func_00413F80);
SHARED(func_00427758, func_00414178);
SHARED(UpdateMoby_6908__FP12MobyInstance, UpdateMoby_6908__FP12MobyInstance);
SAME_AS_BOOT(func_00427C40, M6908_SpawnMoby);
SHARED(func_00427D20, func_00414740);
SHARED(func_00427EF0, func_00414910);
SHARED(func_00427F68, func_00414988);
SHARED(func_004281E8, func_00414C08);
SHARED(func_004282D8, func_00414CF8);
SAME_AS_BOOT(func_004285F8, M6908_Icon_Update);
SHARED(func_004286D8, func_004150F8);
SHARED(func_00428770, func_00415190);
SHARED(func_00428860, func_01_00428860);
SHARED(func_004289F0, func_0045D598);
SHARED(func_00428BB0, func_0045D758);
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/00426100", func_00428BE0);
SHARED(func_00428BF0, func_01_00428BF0);
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/00426100", func_00428C00);
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/00426100", func_00428C10);
SHARED(func_00428C20, func_01_00428C20);
SHARED(func_004292E8, func_0045DE88);
SHARED(func_00429930, func_0045E4D0);
SHARED(func_00429CB8, func_0045E858);
SHARED(func_00429F58, func_0045EAF8);
SHARED(func_0042A198, func_0045ED38);
SHARED(func_0042A388, func_0045EF28);
SHARED(func_0042A578, func_0045F118);
SHARED(func_0042A860, func_0045F400);
SHARED(func_0042A9D0, func_0045F570);
SHARED(func_0042AD00, func_0045F8A0);
SHARED(func_0042B328, func_01_0042B328);
SHARED(func_0042B4E0, func_01_0042B4E0);
SHARED(func_0042B5A8, func_01_0042B5A8);
SHARED(func_0042B720, func_01_0042B720);
SHARED(func_0042B7E0, func_01_0042B7E0);
SHARED(func_0042B930, func_01_0042B930);
SHARED(func_0042C1C8, func_00417078);
SAME_AS_BOOT(func_0042C488, func_00438C80);
