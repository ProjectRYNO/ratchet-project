// Level image 15, .text piece unknown/00447e60 at 0x00447e60 (0x2940 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. SHARED(name,
// shared_name) marks one that other level images have too: decompile it once, in
// code/game/levels/shared/. The build links the compiled function, or the split's
// assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

SHARED(func_00447E60, func_0040CFB8);
SHARED(func_00447F18, func_0040D070);
INCLUDE_ASM("build/levels/15/asm/nonmatchings/unknown/00447e60", func_00448188);
SHARED(func_004481B0, func_0040D308);
SHARED(func_00448310, func_0040D468);
SHARED(func_00448370, func_0040D4C8);
SHARED(func_004483B8, func_0040D510);
SHARED(func_00448818, func_0040D970);
SHARED(func_004488C8, func_0040DA20);
SAME_AS_BOOT(func_00448958, InitForCheats);
SAME_AS_BOOT(func_00448960, InitForCheats);
SHARED(func_00448968, func_01_00426C08);
SAME_AS_BOOT(func_00448A78, InitForCheats);
SHARED(func_00448A80, func_00413738);
INCLUDE_ASM("build/levels/15/asm/nonmatchings/unknown/00447e60", func_00448AA0);
INCLUDE_ASM("build/levels/15/asm/nonmatchings/unknown/00447e60", func_00448AC8);
INCLUDE_ASM("build/levels/15/asm/nonmatchings/unknown/00447e60", func_00448AF0);
SHARED(func_00448B18, func_01_00426DB0);
SHARED(func_00448B60, func_00413818);
SHARED(func_00448BD8, func_01_00426E70);
SHARED(func_00448C00, func_004138B8);
SHARED(func_00448D70, func_00413A28);
SHARED(func_00448EA8, func_00413B60);
SHARED(func_00448F68, func_00413C20);
SHARED(func_004492C8, func_00413F80);
SHARED(func_004494C0, func_00414178);
SHARED(UpdateMoby_6908__FP12MobyInstance, UpdateMoby_6908__FP12MobyInstance);
SAME_AS_BOOT(func_004499A8, M6908_SpawnMoby);
SHARED(func_00449A88, func_00414740);
SHARED(func_00449C58, func_00414910);
SHARED(func_00449CD0, func_00414988);
SHARED(func_00449F50, func_00414C08);
SHARED(func_0044A040, func_00414CF8);
SAME_AS_BOOT(func_0044A360, M6908_Icon_Update);
SHARED(func_0044A440, func_004150F8);
SHARED(func_0044A4D8, func_00417078);
SAME_AS_BOOT(func_0044A798, func_00438C80);
