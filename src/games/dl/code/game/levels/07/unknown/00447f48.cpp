// Level image 07, .text piece unknown/00447f48 at 0x00447f48 (0x2938 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. SHARED(name,
// shared_name) marks one that other level images have too: decompile it once, in
// code/game/levels/shared/. The build links the compiled function, or the split's
// assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

SHARED(func_00447F48, func_0040CFB8);
SHARED(func_00448000, func_0040D070);
INCLUDE_ASM("build/levels/07/asm/nonmatchings/unknown/00447f48", func_00448270);
SHARED(func_00448298, func_0040D308);
SHARED(func_004483F8, func_0040D468);
SHARED(func_00448458, func_0040D4C8);
SHARED(func_004484A0, func_0040D510);
SHARED(func_00448900, func_0040D970);
SHARED(func_004489B0, func_0040DA20);
SAME_AS_BOOT(func_00448A40, InitForCheats);
SAME_AS_BOOT(func_00448A48, InitForCheats);
SHARED(func_00448A50, func_01_00426C08);
SHARED(func_00448B60, func_00413738);
INCLUDE_ASM("build/levels/07/asm/nonmatchings/unknown/00447f48", func_00448B80);
INCLUDE_ASM("build/levels/07/asm/nonmatchings/unknown/00447f48", func_00448BA8);
INCLUDE_ASM("build/levels/07/asm/nonmatchings/unknown/00447f48", func_00448BD0);
SHARED(func_00448BF8, func_01_00426DB0);
SHARED(func_00448C40, func_00413818);
SHARED(func_00448CB8, func_01_00426E70);
SHARED(func_00448CE0, func_004138B8);
SHARED(func_00448E50, func_00413A28);
SHARED(func_00448F88, func_00413B60);
SHARED(func_00449048, func_00413C20);
SHARED(func_004493A8, func_00413F80);
SHARED(func_004495A0, func_00414178);
SHARED(UpdateMoby_6908__FP12MobyInstance, UpdateMoby_6908__FP12MobyInstance);
SAME_AS_BOOT(func_00449A88, M6908_SpawnMoby);
SHARED(func_00449B68, func_00414740);
SHARED(func_00449D38, func_00414910);
SHARED(func_00449DB0, func_00414988);
SHARED(func_0044A030, func_00414C08);
SHARED(func_0044A120, func_00414CF8);
SAME_AS_BOOT(func_0044A440, M6908_Icon_Update);
SHARED(func_0044A520, func_004150F8);
SHARED(func_0044A5B8, func_00417078);
SAME_AS_BOOT(func_0044A878, func_00438C80);
