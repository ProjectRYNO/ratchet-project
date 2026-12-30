// Level image mp, .text piece game/fastfunc at 0x004d6d88 (0xbd0 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. The build links
// boot's compiled function, or the split's assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

SAME_AS_BOOT(FastMulQuats, FastMulQuats);
SAME_AS_BOOT(FastDecTimer, FastDecTimer);
SAME_AS_BOOT(FastDecTimer___dupe2, FastDecTimer___dupe2);
SAME_AS_BOOT(FastDecTimer___dupe3, FastDecTimer___dupe3);
SAME_AS_BOOT(FastDecTimer___dupe4, FastDecTimer___dupe4);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/fastfunc", func_004D6E80);
SAME_AS_BOOT(FastDecTimer___dupe5, FastDecTimer___dupe5);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/fastfunc", func_004D6EF0);
SAME_AS_BOOT(FastSitAndSpin, FastSitAndSpin);
SAME_AS_BOOT(FastMemSet, FastMemSet);
SAME_AS_BOOT(FastMemZero16, FastMemZero16);
SAME_AS_BOOT(FastMemZero, FastMemZero);
SAME_AS_BOOT(FastMemCopy, FastMemCopy);
SAME_AS_BOOT(FastMemCopy16, FastMemCopy16);
SAME_AS_BOOT(FastMemCopyReverse16, FastMemCopyReverse16);
SAME_AS_BOOT(FastMemOr16, FastMemOr16);
SAME_AS_BOOT(FastFromSpr, FastFromSpr);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/fastfunc", func_004D71D0);
SAME_AS_BOOT(FastVectorFromPackedChars, FastVectorFromPackedChars);
SAME_AS_BOOT(FastVectorToPackedChars, FastVectorToPackedChars);
SAME_AS_BOOT(FastVectorFromSignedShorts, FastVectorFromSignedShorts);
SAME_AS_BOOT(FastCountChars, FastCountChars);
SAME_AS_BOOT(FastCos, FastCos);
SAME_AS_BOOT(FastSin, FastSin);
SAME_AS_BOOT(FastArcSin, FastArcSin);
SAME_AS_BOOT(FastArcTan, FastArcTan);
SAME_AS_BOOT(func_004D7480, func_00453B08);
SAME_AS_BOOT(FastAddRots, FastAddRots);
SAME_AS_BOOT(FastSubRots, FastSubRots);
SAME_AS_BOOT(FastWrapRot, FastWrapRot);
SAME_AS_BOOT(FastDiffRots, FastDiffRots);
SAME_AS_BOOT(FastMod, FastMod);
SAME_AS_BOOT(FastTweenColor, FastTweenColor);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/fastfunc", func_004D7628);
SAME_AS_BOOT(FastBsphereCheck, FastBsphereCheck);
SAME_AS_BOOT(FastBsphereCheck___dupe2, FastBsphereCheck___dupe2);
SAME_AS_BOOT(func_004D7858, func_00453EA8);
SAME_AS_BOOT(sound_GetChannelFromHandle, sound_GetChannelFromHandle);
SAME_AS_BOOT(FastPointInCuboid, FastPointInCuboid);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/fastfunc", func_004D7940);
