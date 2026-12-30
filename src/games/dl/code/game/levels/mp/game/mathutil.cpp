// Level image mp, .text piece game/mathutil at 0x005b9f28 (0xc58 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. The build links
// boot's compiled function, or the split's assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

SAME_AS_BOOT(VecSlerp, VecSlerp);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/mathutil", VecCylindricalSlerp__13MathUtilitiesG4vec4N21ffbT6);
SAME_AS_BOOT(VecComponetize__13MathUtilitiesR4vec4N31, func_00438C80);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/mathutil", VecAngleBetweenVectors__13MathUtilitiesG4vec4T1b);
SAME_AS_BOOT(GetVectorSphere, GetVectorSphere);
SAME_AS_BOOT(func_005BA558, GetVectorCircle);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/mathutil", func_005BA5B0);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/mathutil", func_005BA698);
SAME_AS_BOOT(func_005BA868, func_0044A408);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/mathutil", func_005BA870);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/mathutil", func_005BA990);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/mathutil", func_005BA9F8);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/mathutil", func_005BAA18);
SAME_AS_BOOT(WrapValue, WrapValue);
