// Level image 08, .text piece unknown/003f5250 at 0x003f5250 (0x5c50 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. SHARED(name,
// shared_name) marks one that other level images have too: decompile it once, in
// code/game/levels/shared/. The build links the compiled function, or the split's
// assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

SHARED(func_003F5250, func_003A7E20);
SHARED(func_003F5420, func_003A97E0);
SHARED(func_003F5F98, func_003AA358);
INCLUDE_ASM("build/levels/08/asm/nonmatchings/unknown/003f5250", func_003F6558);
SHARED(func_003F6568, func_003AA928);
SHARED(func_003F65F0, func_003AA9B0);
SHARED(func_003F6690, func_003AAA50);
INCLUDE_ASM("build/levels/08/asm/nonmatchings/unknown/003f5250", func_003F6900);
SHARED(func_003F6928, func_01_003D4270);
SHARED(func_003F6A78, func_003AAE38);
SHARED(func_003F6AD0, func_003AAE90);
SHARED(func_003F6B38, func_003AAEF8);
SHARED(func_003F6B98, func_003AAF58);
SHARED(func_003F6C00, func_003AAFC0);
SHARED(func_003F70B0, func_003AB470);
INCLUDE_ASM("build/levels/08/asm/nonmatchings/unknown/003f5250", func_003F78E0);
SHARED(func_003F78F0, func_01_003D5238);
SHARED(func_003F7978, func_01_003D52C0);
SHARED(func_003F8BA8, func_01_003D64F0);
SHARED(func_003F8E90, func_01_003D67D8);
SHARED(func_003F8F20, func_01_003D6868);
SHARED(func_003F8FD8, func_01_003D6920);
SHARED(func_003F9170, func_01_003D6AB8);
SHARED(func_003F9310, func_01_003D6C58);
SHARED(func_003F93A0, func_01_003D6CE8);
SHARED(func_003F93D8, func_01_003D6D20);
SHARED(func_003F94D8, func_01_003D6E20);
SHARED(func_003F9558, func_01_003D6EA0);
SHARED(func_003F96C0, func_01_003D7008);
SHARED(func_003F9750, func_01_003D7098);
SHARED(func_003F9908, func_01_003D7250);
SHARED(func_003F9AA8, func_01_003D73F0);
SHARED(func_003F9C28, func_01_003D7570);
INCLUDE_ASM("build/levels/08/asm/nonmatchings/unknown/003f5250", func_003F9F00);
SHARED(func_003F9F10, func_01_003D7858);
INCLUDE_ASM("build/levels/08/asm/nonmatchings/unknown/003f5250", func_003F9F38);
SAME_AS_BOOT(func_003F9F48, InitForCheats);
SAME_AS_BOOT(func_003F9F50, mode_creditsInit);
SAME_AS_BOOT(func_003F9F70, mode_creditsInit);
SHARED(func_003F9F90, func_01_003D78D8);
SHARED(func_003F9FB8, func_003AC050);
SHARED(func_003FA8A0, func_003AC938);
SHARED(func_003FABF0, func_003ACC88);
SHARED(func_003FAE18, func_003ACEB0);
