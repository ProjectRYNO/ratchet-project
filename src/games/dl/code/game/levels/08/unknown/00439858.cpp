// Level image 08, .text piece unknown/00439858 at 0x00439858 (0x4610 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. SHARED(name,
// shared_name) marks one that other level images have too: decompile it once, in
// code/game/levels/shared/. The build links the compiled function, or the split's
// assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

SHARED(func_00439858, func_0040CFB8);
SHARED(func_00439910, func_0040D070);
INCLUDE_ASM("build/levels/08/asm/nonmatchings/unknown/00439858", func_00439B80);
SHARED(func_00439BA8, func_0040D308);
SHARED(func_00439D08, func_0040D468);
SHARED(func_00439D68, func_0040D4C8);
SHARED(func_00439DB0, func_0040D510);
SHARED(func_0043A210, func_0040D970);
SHARED(func_0043A2C0, func_0040DA20);
SAME_AS_BOOT(func_0043A350, InitForCheats);
SHARED(func_0043A358, func_0045C4C8);
SHARED(func_0043A438, func_0045C5A8);
SHARED(func_0043A688, func_02_003D6AC8);
SHARED(func_0043A818, func_0045C988);
SHARED(func_0043AAF0, func_0045CC60);
SHARED(func_0043B408, func_0045D578);
SHARED(func_0043B428, func_01_00482F80);
INCLUDE_ASM("build/levels/08/asm/nonmatchings/unknown/00439858", func_0043BA00);
SHARED(func_0043BA20, func_01_00483578);
SHARED(func_0043BF38, func_01_00483A90);
SAME_AS_BOOT(func_0043C020, InitForCheats);
SAME_AS_BOOT(func_0043C028, InitForCheats);
SHARED(func_0043C030, func_01_00426C08);
SAME_AS_BOOT(func_0043C140, InitForCheats);
INCLUDE_ASM("build/levels/08/asm/nonmatchings/unknown/00439858", func_0043C148);
INCLUDE_ASM("build/levels/08/asm/nonmatchings/unknown/00439858", func_0043C168);
INCLUDE_ASM("build/levels/08/asm/nonmatchings/unknown/00439858", func_0043C190);
INCLUDE_ASM("build/levels/08/asm/nonmatchings/unknown/00439858", func_0043C1B8);
SHARED(func_0043C1E0, func_01_00426DB0);
SHARED(func_0043C228, func_00413818);
SHARED(func_0043C2A0, func_01_00426E70);
SHARED(func_0043C2C8, func_004138B8);
SHARED(func_0043C438, func_00413A28);
SHARED(func_0043C570, func_00413B60);
SHARED(func_0043C630, func_00413C20);
SHARED(func_0043C990, func_00413F80);
SHARED(func_0043CB88, func_00414178);
SHARED(UpdateMoby_6908__FP12MobyInstance, UpdateMoby_6908__FP12MobyInstance);
SAME_AS_BOOT(func_0043D070, M6908_SpawnMoby);
SHARED(func_0043D150, func_00414740);
SHARED(func_0043D320, func_00414910);
SHARED(func_0043D398, func_00414988);
SHARED(func_0043D618, func_00414C08);
SHARED(func_0043D708, func_00414CF8);
SAME_AS_BOOT(func_0043DA28, M6908_Icon_Update);
SHARED(func_0043DB08, func_004150F8);
SHARED(func_0043DBA0, func_00417078);
SAME_AS_BOOT(func_0043DE60, func_00438C80);
