// Level image 14, .text piece game/hud at 0x0052e830 (0x3280 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. SHARED(name,
// shared_name) marks one that other level images have too: decompile it once, in
// code/game/levels/shared/. The build links the compiled function, or the split's
// assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

SAME_AS_BOOT(Hud_HeapAlloc, Hud_HeapAlloc);
SAME_AS_BOOT(Hud_HeapReset, Hud_HeapReset);
SAME_AS_BOOT(Hud_GsStashFreeRam, Hud_GsStashFreeRam);
SAME_AS_BOOT(LinkHudBank, LinkHudBank);
SAME_AS_BOOT(func_0052EA60, func_0045E9C0);
SAME_AS_BOOT(Hud_SendResidentBank, Hud_SendResidentBank);
SAME_AS_BOOT(Hud_GetIconIndex, Hud_GetIconIndex);
SAME_AS_BOOT(GetIconFrame, GetIconFrame);
SAME_AS_BOOT(GetFrameTex, GetFrameTex);
SHARED(func_0052EF08, func_004E4FB0);
SAME_AS_BOOT(func_0052F0F0, func_0045EE68);
SAME_AS_BOOT(Hud_DrawRotatedSprite16, Hud_DrawRotatedSprite16);
SAME_AS_BOOT(func_0052F470, func_0045F1E8);
SAME_AS_BOOT(Hud_sendTexture, Hud_sendTexture);
SHARED(func_0052F5F8, func_01_00571B40);
SHARED(func_0052F688, func_01_00571BD0);
SHARED(func_0052F708, func_01_00571C50);
SHARED(func_0052F798, func_01_00571CE0);
SHARED(func_0052FA08, func_01_00571F50);
SAME_AS_BOOT(func_0052FAD0, func_00438C80);
SHARED(func_0052FAD8, func_01_00572020);
SAME_AS_BOOT(func_0052FB68, func_00448F90);
SHARED(func_0052FB70, func_01_005720B8);
SHARED(func_0052FD80, func_01_005722C8);
SHARED(func_0052FDE8, func_01_00572330);
SHARED(func_0052FEA0, func_01_005723E8);
SAME_AS_BOOT(func_0052FEE0, func_00452A90);
SHARED(func_0052FEE8, func_01_00572430);
SHARED(func_0052FF80, func_01_005724C8);
SHARED(func_00530088, func_01_005725D0);
SHARED(func_00530108, func_01_00572650);
SHARED(func_00530360, func_01_005728A8);
SHARED(func_00530520, func_01_00572A68);
SHARED(func_00530598, func_01_00572AE0);
SHARED(func_005305C0, func_01_00572B08);
SHARED(func_005305E8, func_01_00572B30);
SHARED(func_005306A0, func_01_00572BE8);
SHARED(func_00530980, func_01_00572EC8);
INCLUDE_ASM("build/levels/14/asm/nonmatchings/game/hud", func_00531018);
SHARED(func_00531060, func_01_005735A8);
SHARED(func_00531140, func_01_00573688);
INCLUDE_ASM("build/levels/14/asm/nonmatchings/game/hud", func_00531230);
INCLUDE_ASM("build/levels/14/asm/nonmatchings/game/hud", func_00531278);
INCLUDE_ASM("build/levels/14/asm/nonmatchings/game/hud", func_005312C0);
INCLUDE_ASM("build/levels/14/asm/nonmatchings/game/hud", func_00531308);
SHARED(func_00531350, func_01_00573898);
SHARED(func_005313F0, func_01_00573938);
SAME_AS_BOOT(func_00531610, func_00438C80);
SHARED(func_00531618, func_01_00573B60);
SHARED(func_00531638, func_01_00573B80);
SHARED(func_00531678, func_01_00573BC0);
SHARED(func_005316B8, func_01_00573C00);
SHARED(func_00531710, func_01_00573C58);
SHARED(func_00531788, func_004E57B0);
SHARED(func_005317B8, func_01_00573D00);
SHARED(func_00531858, func_01_00573DA0);
