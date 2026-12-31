// Level image 04, .text piece unknown/00445718 at 0x00445718 (0x2678 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. SHARED(name,
// shared_name) marks one that other level images have too: decompile it once, in
// code/game/levels/shared/. The build links the compiled function, or the split's
// assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

SHARED(func_00445718, func_0040CFB8);
SHARED(func_004457D0, func_0040D070);
INCLUDE_ASM("build/levels/04/asm/nonmatchings/unknown/00445718", func_00445A40);
SHARED(func_00445A68, func_0040D308);
SHARED(func_00445BC8, func_0040D468);
SHARED(func_00445C28, func_0040D4C8);
SHARED(func_00445C70, func_0040D510);
SHARED(func_004460D0, func_0040D970);
SHARED(func_00446180, func_0040DA20);
SAME_AS_BOOT(func_00446210, InitForCheats);
SAME_AS_BOOT(func_00446218, InitForCheats);
SHARED(func_00446220, func_01_00426C08);
SAME_AS_BOOT(func_00446330, InitForCheats);
SHARED(func_00446338, func_00413738);
INCLUDE_ASM("build/levels/04/asm/nonmatchings/unknown/00445718", func_00446358);
INCLUDE_ASM("build/levels/04/asm/nonmatchings/unknown/00445718", func_00446380);
INCLUDE_ASM("build/levels/04/asm/nonmatchings/unknown/00445718", func_004463A8);
SHARED(func_004463D0, func_01_00426DB0);
SHARED(func_00446418, func_00413818);
SHARED(func_00446490, func_01_00426E70);
SHARED(func_004464B8, func_004138B8);
SHARED(func_00446628, func_00413A28);
SHARED(func_00446760, func_00413B60);
SHARED(func_00446820, func_00413C20);
SHARED(func_00446B80, func_00413F80);
SHARED(func_00446D78, func_00414178);
SHARED(UpdateMoby_6908__FP12MobyInstance, UpdateMoby_6908__FP12MobyInstance);
SAME_AS_BOOT(func_00447260, M6908_SpawnMoby);
SHARED(func_00447340, func_00414740);
SHARED(func_00447510, func_00414910);
SHARED(func_00447588, func_00414988);
SHARED(func_00447808, func_00414C08);
SHARED(func_004478F8, func_00414CF8);
SAME_AS_BOOT(func_00447C18, M6908_Icon_Update);
SHARED(func_00447CF8, func_004150F8);
