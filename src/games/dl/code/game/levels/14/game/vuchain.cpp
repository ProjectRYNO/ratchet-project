// Level image 14, .text piece game/vuchain at 0x005f0d48 (0x10a8 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. SHARED(name,
// shared_name) marks one that other level images have too: decompile it once, in
// code/game/levels/shared/. The build links the compiled function, or the split's
// assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

SAME_AS_BOOT(VU0_loadMicroProgram, VU0_loadMicroProgram);
SAME_AS_BOOT(VU1_setBufSizeByLevel, VU1_setBufSizeByLevel);
SAME_AS_BOOT(VU1_resetScratch, VU1_resetScratch);
SAME_AS_BOOT(VU1_initChain, VU1_initChain);
SAME_AS_BOOT(VU1_swapChain, VU1_swapChain);
SAME_AS_BOOT(VU1_sendChain, VU1_sendChain);
SAME_AS_BOOT(VU1_syncChain, VU1_syncChain);
SAME_AS_BOOT(VU1_addDataRef, VU1_addDataRef);
SAME_AS_BOOT(func_005F11C0, func_0047F540);
SAME_AS_BOOT(VU1_addDataDirect, VU1_addDataDirect);
SAME_AS_BOOT(func_005F1270, func_004E7978);
SAME_AS_BOOT(VU1_addGSregister, VU1_addGSregister);
SAME_AS_BOOT(func_005F1360, func_0047F540);
SAME_AS_BOOT(VU1_setScissor, VU1_setScissor);
SAME_AS_BOOT(VU1_texFlush, AA_BlurPass);
SAME_AS_BOOT(VU1_gsRegsNormal, AA_BlurPass);
SAME_AS_BOOT(VU1_gsRegsEffects, AA_BlurPass);
SAME_AS_BOOT(func_005F15A0, func_0047F540);
SAME_AS_BOOT(VU1_resetDrawContexts, VU1_resetDrawContexts);
SAME_AS_BOOT(StashGSMem, StashGSMem);
SHARED(RestoreGSMem__FPvii, RestoreGSMem__FPvii);
SAME_AS_BOOT(UploadGSMemLinear, UploadGSMemLinear);
SAME_AS_BOOT(DMAC_VIF1_Enable, DMAC_VIF1_Enable);
SAME_AS_BOOT(DMAC_VIF1_Disable, DMAC_VIF1_Disable);
SAME_AS_BOOT(DMAC_VIF1_Handler, DMAC_VIF1_Handler);
SAME_AS_BOOT(DMAC_BEIS_Handler, DMAC_BEIS_Handler);
SAME_AS_BOOT(Vif1ChainCmd, Vif1ChainCmd);
SHARED(func_005F1D30, func_0059C308);
