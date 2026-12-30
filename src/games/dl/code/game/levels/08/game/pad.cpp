// Level image 08, .text piece game/pad at 0x005708d0 (0x1198 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. SHARED(name,
// shared_name) marks one that other level images have too: decompile it once, in
// code/game/levels/shared/. The build links the compiled function, or the split's
// assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

SAME_AS_BOOT(InitPadRing, InitPadRing);
SAME_AS_BOOT(func_005708F0, func_0048F800);
SAME_AS_BOOT(Pad_NonLaggedBits, Pad_NonLaggedBits);
SHARED(PadSetLagFrames__FP3PADi, PadSetLagFrames__FP3PADi);
SHARED(Pad_NonLaggedBitsOn__FP3PAD, Pad_NonLaggedBitsOn__FP3PAD);
SHARED(func_00570A20, func_00527330);
SAME_AS_BOOT(PadRingBitsOn, PadRingBitsOn);
SAME_AS_BOOT(func_00570AB8, func_0048F908);
SAME_AS_BOOT(PadRingAng, PadRingAng);
SAME_AS_BOOT(ClearPadInput, ClearPadInput);
SAME_AS_BOOT(ProcessPadInput, ProcessPadInput);
SHARED(func_00571488, func_00527D98);
SAME_AS_BOOT(UpdatePad, UpdatePad);
SAME_AS_BOOT(UpdatePad___dupe2, UpdatePad___dupe2);
SAME_AS_BOOT(Pad_MappedPad, Pad_MappedPad);
SHARED(func_00571A58, func_00528368);
