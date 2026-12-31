// Level image 00, .text piece unknown/00588fc8 at 0x00588fc8 (0x7480 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. SHARED(name,
// shared_name) marks one that other level images have too: decompile it once, in
// code/game/levels/shared/. The build links the compiled function, or the split's
// assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

INCLUDE_ASM("build/levels/00/asm/nonmatchings/unknown/00588fc8", func_00588FC8);
SAME_AS_BOOT(func_00589038, func_004151E8);
SAME_AS_BOOT(func_00589040, Cam0_GetHeroPos);
SHARED(func_00589068, func_00497600);
SHARED(func_005891A8, func_00497740);
SAME_AS_BOOT(func_005891D0, GetHeroGroundPos);
SHARED(func_00589308, func_004978A0);
SAME_AS_BOOT(func_00589430, Cam_GetCurrHeroElv);
SHARED(func_005895A8, func_00497B40);
SAME_AS_BOOT(func_00589830, GetWorldHeightAtHeroGndOfs);
SHARED(func_005898E8, func_00497E80);
SAME_AS_BOOT(func_00589F28, HandleSpecialTargetUpVec);
SHARED(func_0058A5F0, func_00498B88);
SAME_AS_BOOT(func_0058A6C8, GetIdealPitchTarget);
SHARED(func_0058A778, func_00498D10);
SHARED(func_0058A8A0, func_00498E38);
SHARED(func_0058AEB0, func_00499448);
SHARED(func_0058B168, func_00499700);
SHARED(func_0058BC50, func_0049A1E8);
SHARED(func_0058BF58, func_0049A4F0);
SHARED(func_0058C058, InitCamera_0__FP9UpdateCam);
SHARED(func_0058C4D8, func_0049AA70);
SHARED(func_0058C740, func_0049ACD8);
SHARED(func_0058CAE0, func_0049B078);
SHARED(func_0058CAF0, func_0049B088);
SHARED(func_0058CBD0, func_0049B168);
SHARED(func_0058D028, func_0049B5C0);
SHARED(func_0058D090, func_0049B628);
SHARED(func_0058D560, func_0049BAF8);
SAME_AS_BOOT(func_0058DF98, func_0046D588);
SHARED(func_0058DFA0, func_0049C538);
SHARED(func_0058DFF8, func_0049C590);
SHARED(func_0058E040, func_0049C5D8);
SHARED(func_0058E0B0, func_0049C648);
SHARED(func_0058E0E8, func_0049C680);
INCLUDE_ASM("build/levels/00/asm/nonmatchings/unknown/00588fc8", func_0058E120);
INCLUDE_ASM("build/levels/00/asm/nonmatchings/unknown/00588fc8", func_0058E178);
SHARED(func_0058E1D8, func_0049C770);
SHARED(func_0058E210, func_0049C7A8);
SHARED(func_0058E250, func_0049C7E8);
SHARED(func_0058E288, func_0049C820);
SHARED(func_0058E2F8, func_0049C890);
SHARED(func_0058E350, func_0049C8E8);
SHARED(func_0058E5D0, func_0049CB68);
SHARED(func_0058E600, func_0049CB98);
SHARED(func_0058E660, func_0049CBF8);
SHARED(func_0058E6A8, func_0049CC40);
SHARED(func_0058E940, func_0049CED8);
SHARED(func_0058F020, func_0049D5B8);
SHARED(func_0058F188, func_0049D720);
SHARED(func_0058FA40, func_0049DFD8);
SHARED(func_0058FCA0, func_0049E238);
SHARED(func_0058FCE0, func_0049E278);
SHARED(func_005903A0, func_0049E938);
INCLUDE_ASM("build/levels/00/asm/nonmatchings/unknown/00588fc8", ActivateCamera_0__FP9UpdateCamT0);
