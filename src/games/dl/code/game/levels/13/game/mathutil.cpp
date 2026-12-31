// Level image 13, .text piece game/mathutil at 0x006167f8 (0x6b0 bytes).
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
INCLUDE_ASM("build/levels/13/asm/nonmatchings/game/mathutil", func_006168D8);
SHARED(func_006169C0, func_005BA698);
SAME_AS_BOOT(func_00616B90, func_0044A408);
SHARED(func_00616B98, func_005BA870);
SHARED(func_00616CB8, func_005BA990);
SHARED(func_00616D20, func_005BA9F8);
SHARED(func_00616D40, func_005BAA18);
SAME_AS_BOOT(WrapValue, WrapValue);
