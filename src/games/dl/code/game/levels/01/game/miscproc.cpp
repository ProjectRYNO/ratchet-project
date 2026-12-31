// Level image 01, .text piece game/miscproc at 0x00583580 (0xbe0 bytes).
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
SAME_AS_BOOT(func_0058369C, InitForCheats);
SAME_AS_BOOT(BuildGifTextureDma, BuildGifTextureDma);
SAME_AS_BOOT(FastDecompress, FastDecompress);
SAME_AS_BOOT(_fast_decomp_dma, _fast_decomp_dma);
SAME_AS_BOOT(_fast_decomp_sync, _fast_decomp_sync);
SAME_AS_BOOT(func_00583E00, func_0046A0C0);
SAME_AS_BOOT(func_00583E38, func_0046A0F8);
SAME_AS_BOOT(func_00583E50, func_0046A110);
SAME_AS_BOOT(func_00583E78, func_0046A138);
SAME_AS_BOOT(func_00583EA8, func_0046A168);
SAME_AS_BOOT(func_00583EB8, func_0046A178);
SAME_AS_BOOT(func_00583EC8, func_0046A188);
SAME_AS_BOOT(func_00583ED8, func_0046A198);
SAME_AS_BOOT(func_00583F00, func_0046A1C0);
SAME_AS_BOOT(func_00583F40, func_0046A198);
SAME_AS_BOOT(func_00583F68, func_0046A228);
SAME_AS_BOOT(func_00583F88, func_0046A248);
SAME_AS_BOOT(func_00583FA8, func_0046A268);
SHARED(func_00583FC0, func_004F5780);
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/miscproc", func_00584038);
SHARED(func_00584048, func_004F5808);
SHARED(func_00584068, func_01_00584068);
SAME_AS_BOOT(func_005840A0, func_00438C80);
SHARED(func_005840A8, func_01_005840A8);
SHARED(func_00584118, func_01_00584118);
