// Level image mp, .text piece game/pad at 0x005271e0 (0x1198 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. The build links
// boot's compiled function, or the split's assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

SAME_AS_BOOT(InitPadRing, InitPadRing);
SAME_AS_BOOT(func_00527200, func_0048F800);
SAME_AS_BOOT(Pad_NonLaggedBits, Pad_NonLaggedBits);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/pad", PadSetLagFrames__FP3PADi);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/pad", Pad_NonLaggedBitsOn__FP3PAD);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/pad", Pad_NonLaggedBitsOff__FP3PAD);
SAME_AS_BOOT(PadRingBitsOn, PadRingBitsOn);
SAME_AS_BOOT(func_005273C8, func_0048F908);
SAME_AS_BOOT(PadRingAng, PadRingAng);
SAME_AS_BOOT(ClearPadInput, ClearPadInput);
SAME_AS_BOOT(ProcessPadInput, ProcessPadInput);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/pad", func_00527D98);
SAME_AS_BOOT(UpdatePad, UpdatePad);
SAME_AS_BOOT(UpdatePad___dupe2, UpdatePad___dupe2);
SAME_AS_BOOT(Pad_MappedPad, Pad_MappedPad);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/pad", func_00528368);
