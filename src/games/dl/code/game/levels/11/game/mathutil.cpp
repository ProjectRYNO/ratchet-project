// Level image 11, .text piece game/mathutil at 0x005fcdf0 (0xb70 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. SHARED(name,
// shared_name) marks one that other level images have too: decompile it once, in
// code/game/levels/shared/. The build links the compiled function, or the split's
// assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

SAME_AS_BOOT(VecSlerp, VecSlerp);
SHARED(VecCylindricalSlerp__13MathUtilitiesG4vec4N21ffbT6, VecCylindricalSlerp__13MathUtilitiesG4vec4N21ffbT6);
SAME_AS_BOOT(func_005FD2A8, func_00438C80);
SAME_AS_BOOT(GetVectorSphere, GetVectorSphere);
SAME_AS_BOOT(GetVectorCircle, GetVectorCircle);
SHARED(VecAngleBetweenVectors__13MathUtilitiesG4vec4T1b, VecAngleBetweenVectors__13MathUtilitiesG4vec4T1b);
SHARED(func_005FD478, func_005BA698);
SAME_AS_BOOT(func_005FD648, func_0044A408);
SHARED(func_005FD650, func_005BA870);
SHARED(func_005FD770, func_005BA990);
SHARED(func_005FD7D8, func_005BA9F8);
SHARED(func_005FD7F8, func_005BAA18);
SAME_AS_BOOT(WrapValue, WrapValue);
