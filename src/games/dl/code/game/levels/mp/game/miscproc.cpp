// Level image mp, .text piece game/miscproc at 0x004f4d40 (0xaf0 bytes).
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
SAME_AS_BOOT(func_004F4E5C, InitForCheats);
SAME_AS_BOOT(BuildGifTextureDma, BuildGifTextureDma);
SAME_AS_BOOT(FastDecompress, FastDecompress);
SAME_AS_BOOT(_fast_decomp_dma, _fast_decomp_dma);
SAME_AS_BOOT(_fast_decomp_sync, _fast_decomp_sync);
SAME_AS_BOOT(func_004F55C0, func_0046A0C0);
SAME_AS_BOOT(func_004F55F8, func_0046A0F8);
SAME_AS_BOOT(func_004F5610, func_0046A110);
SAME_AS_BOOT(func_004F5638, func_0046A138);
SAME_AS_BOOT(func_004F5668, func_0046A168);
SAME_AS_BOOT(func_004F5678, func_0046A178);
SAME_AS_BOOT(func_004F5688, func_0046A188);
SAME_AS_BOOT(func_004F5698, func_0046A198);
SAME_AS_BOOT(func_004F56C0, func_0046A1C0);
SAME_AS_BOOT(func_004F5700, func_0046A198);
SAME_AS_BOOT(func_004F5728, func_0046A228);
SAME_AS_BOOT(func_004F5748, func_0046A228);
SAME_AS_BOOT(func_004F5768, func_0046A268);
SHARED(func_004F5780, func_004F5780);
SHARED(func_004F57F8, func_004F57F8);
SHARED(func_004F5808, func_004F5808);
SAME_AS_BOOT(func_004F5828, func_00438C80);
