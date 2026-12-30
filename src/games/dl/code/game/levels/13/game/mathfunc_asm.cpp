// Level image 13, .text piece game/mathfunc_asm at 0x00615d58 (0xaa0 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. SHARED(name,
// shared_name) marks one that other level images have too: decompile it once, in
// code/game/levels/shared/. The build links the compiled function, or the split's
// assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

SAME_AS_BOOT(VecLimitLen2, VecLimitLen2);
SAME_AS_BOOT(VecLimitLen3, VecLimitLen3);
SAME_AS_BOOT(VecReflect3, VecReflect3);
SAME_AS_BOOT(SinCos, SinCos);
SAME_AS_BOOT(SetRotX, SetRotX);
SAME_AS_BOOT(SetRotX___dupe2, SetRotX___dupe2);
SHARED(func_00615F20, func_005B9BF8);
SAME_AS_BOOT(SetRotZ, SetRotX___dupe2);
SAME_AS_BOOT(QuatSlerp, QuatSlerp);
SAME_AS_BOOT(QuatLerp, QuatLerp);
SAME_AS_BOOT(FastPointInSphere, FastPointInSphere);
SAME_AS_BOOT(PreserveRegsOld, PreserveRegsOld);
SAME_AS_BOOT(RestoreRegsAsmOld, RestoreRegsAsmOld);
SAME_AS_BOOT(PreserveRegs, PreserveRegs);
SAME_AS_BOOT(RestoreRegs, RestoreRegs);
SAME_AS_BOOT(func_00616250, VecSlerp);
INCLUDE_ASM("build/levels/13/asm/nonmatchings/game/mathfunc_asm", VecCylindricalSlerp__13MathUtilitiesG4vec4N21ffbT6);
SAME_AS_BOOT(func_00616708, func_00438C80);
INCLUDE_ASM("build/levels/13/asm/nonmatchings/game/mathfunc_asm", func_00616710);
