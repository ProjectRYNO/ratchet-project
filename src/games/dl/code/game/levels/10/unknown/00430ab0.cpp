// Level image 10, .text piece unknown/00430ab0 at 0x00430ab0 (0x40e8 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. SHARED(name,
// shared_name) marks one that other level images have too: decompile it once, in
// code/game/levels/shared/. The build links the compiled function, or the split's
// assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

SHARED(func_00430AB0, func_0040CFB8);
SHARED(func_00430B68, func_0040D070);
INCLUDE_ASM("build/levels/10/asm/nonmatchings/unknown/00430ab0", func_00430DD8);
SHARED(func_00430E00, func_0040D308);
SHARED(func_00430F60, func_0040D468);
SHARED(func_00430FC0, func_0040D4C8);
SHARED(func_00431008, func_0040D510);
SHARED(func_00431468, func_0040D970);
SHARED(func_00431518, func_0040DA20);
SAME_AS_BOOT(func_004315A8, InitForCheats);
SHARED(func_004315B0, func_01_004AB360);
SHARED(func_00431B30, func_01_004AB8E0);
SHARED(func_00431C68, func_01_004ABA18);
SAME_AS_BOOT(func_00431E68, InitForCheats);
SHARED(func_00431E70, func_01_00426C08);
SAME_AS_BOOT(func_00431F80, InitForCheats);
SHARED(func_00431F88, func_00413738);
INCLUDE_ASM("build/levels/10/asm/nonmatchings/unknown/00430ab0", func_00431FA8);
INCLUDE_ASM("build/levels/10/asm/nonmatchings/unknown/00430ab0", func_00431FD0);
INCLUDE_ASM("build/levels/10/asm/nonmatchings/unknown/00430ab0", func_00431FF8);
SHARED(func_00432020, func_01_00426DB0);
SHARED(func_00432068, func_00413818);
SHARED(func_004320E0, func_01_00426E70);
SHARED(func_00432108, func_004138B8);
SHARED(func_00432278, func_00413A28);
SHARED(func_004323B0, func_00413B60);
SHARED(func_00432470, func_00413C20);
SHARED(func_004327D0, func_00413F80);
SHARED(func_004329C8, func_00414178);
SHARED(UpdateMoby_6908__FP12MobyInstance, UpdateMoby_6908__FP12MobyInstance);
SAME_AS_BOOT(func_00432EB0, M6908_SpawnMoby);
SHARED(func_00432F90, func_00414740);
SHARED(func_00433160, func_00414910);
SHARED(func_004331D8, func_00414988);
SHARED(func_00433458, func_00414C08);
SHARED(func_00433548, func_00414CF8);
SAME_AS_BOOT(func_00433868, M6908_Icon_Update);
SHARED(func_00433948, func_004150F8);
SHARED(func_004339E0, func_003E0760);
SHARED(func_00433B88, func_003E0908);
SHARED(func_004343D0, func_003E1150);
SHARED(func_00434600, func_003E1380);
