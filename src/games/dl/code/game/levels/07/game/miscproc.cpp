// Level image 07, .text piece game/miscproc at 0x0051f780 (0xbe0 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. SHARED(name,
// shared_name) marks one that other level images have too: decompile it once, in
// code/game/levels/shared/. The build links the compiled function, or the split's
// assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

SAME_AS_BOOT(DmaToSpr, DmaFromSpr);
SAME_AS_BOOT(DmaToSprSync, DmaToSprSync);
SAME_AS_BOOT(DmaFromSpr, DmaFromSpr);
SAME_AS_BOOT(DmaFromSprSync, DmaFromSprSync);
SAME_AS_BOOT(func_0051F89C, InitForCheats);
SAME_AS_BOOT(BuildGifTextureDma, BuildGifTextureDma);
SAME_AS_BOOT(FastDecompress, FastDecompress);
SAME_AS_BOOT(_fast_decomp_dma, _fast_decomp_dma);
SAME_AS_BOOT(_fast_decomp_sync, _fast_decomp_sync);
SAME_AS_BOOT(func_00520000, func_0046A0C0);
SAME_AS_BOOT(func_00520038, func_0046A0F8);
SAME_AS_BOOT(func_00520050, func_0046A110);
SAME_AS_BOOT(func_00520078, func_0046A138);
SAME_AS_BOOT(func_005200A8, func_0046A168);
SAME_AS_BOOT(func_005200B8, func_0046A178);
SAME_AS_BOOT(func_005200C8, func_0046A188);
SAME_AS_BOOT(func_005200D8, func_0046A198);
SAME_AS_BOOT(func_00520100, func_0046A1C0);
SAME_AS_BOOT(func_00520140, func_0046A198);
SAME_AS_BOOT(func_00520168, func_0046A228);
SAME_AS_BOOT(func_00520188, func_0046A248);
SAME_AS_BOOT(func_005201A8, func_0046A268);
SHARED(func_005201C0, func_004F5780);
INCLUDE_ASM("build/levels/07/asm/nonmatchings/game/miscproc", func_00520238);
SHARED(func_00520248, func_004F5808);
SHARED(func_00520268, func_01_00584068);
SAME_AS_BOOT(func_005202A0, func_00438C80);
SHARED(func_005202A8, func_01_005840A8);
SHARED(func_00520318, func_01_00584118);
