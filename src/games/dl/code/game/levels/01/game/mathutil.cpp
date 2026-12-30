// Level image 01, .text piece game/mathutil at 0x00652978 (0x6b0 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. SHARED(name,
// shared_name) marks one that other level images have too: decompile it once, in
// code/game/levels/shared/. The build links the compiled function, or the split's
// assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

SAME_AS_BOOT(GetVectorSphere, GetVectorSphere);
SAME_AS_BOOT(GetVectorCircle, GetVectorCircle);
SHARED(VecAngleBetweenVectors__13MathUtilitiesG4vec4T1b, VecAngleBetweenVectors__13MathUtilitiesG4vec4T1b);
SHARED(func_00652B40, func_005BA698);
SAME_AS_BOOT(func_00652D10, func_0044A408);
SHARED(func_00652D18, func_005BA870);
SHARED(func_00652E38, func_005BA990);
SHARED(func_00652EA0, func_005BA9F8);
SHARED(func_00652EC0, func_005BAA18);
SAME_AS_BOOT(WrapValue, WrapValue);
