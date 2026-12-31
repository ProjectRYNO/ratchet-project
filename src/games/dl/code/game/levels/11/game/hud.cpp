// Level image 11, .text piece game/hud at 0x0051c498 (0x3280 bytes).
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
SAME_AS_BOOT(func_0051C6C8, func_0045E9C0);
SAME_AS_BOOT(Hud_SendResidentBank, Hud_SendResidentBank);
SAME_AS_BOOT(Hud_GetIconIndex, Hud_GetIconIndex);
SAME_AS_BOOT(GetIconFrame, GetIconFrame);
SAME_AS_BOOT(GetFrameTex, GetFrameTex);
SHARED(func_0051CB70, func_004E4FB0);
SAME_AS_BOOT(func_0051CD58, func_0045EE68);
SAME_AS_BOOT(Hud_DrawRotatedSprite16, Hud_DrawRotatedSprite16);
SAME_AS_BOOT(func_0051D0D8, func_0045F1E8);
SAME_AS_BOOT(Hud_sendTexture, Hud_sendTexture);
SHARED(func_0051D260, func_01_00571B40);
SHARED(func_0051D2F0, func_01_00571BD0);
SHARED(func_0051D370, func_01_00571C50);
SHARED(func_0051D400, func_01_00571CE0);
SHARED(func_0051D670, func_01_00571F50);
SAME_AS_BOOT(func_0051D738, func_00438C80);
SHARED(func_0051D740, func_01_00572020);
SAME_AS_BOOT(func_0051D7D0, func_00448F90);
SHARED(func_0051D7D8, func_01_005720B8);
SHARED(func_0051D9E8, func_01_005722C8);
SHARED(func_0051DA50, func_01_00572330);
SHARED(func_0051DB08, func_01_005723E8);
SAME_AS_BOOT(func_0051DB48, func_00452A90);
SHARED(func_0051DB50, func_01_00572430);
SHARED(func_0051DBE8, func_01_005724C8);
SHARED(func_0051DCF0, func_01_005725D0);
SHARED(func_0051DD70, func_01_00572650);
SHARED(func_0051DFC8, func_01_005728A8);
SHARED(func_0051E188, func_01_00572A68);
SHARED(func_0051E200, func_01_00572AE0);
SHARED(func_0051E228, func_01_00572B08);
SHARED(func_0051E250, func_01_00572B30);
SHARED(func_0051E308, func_01_00572BE8);
SHARED(func_0051E5E8, func_01_00572EC8);
INCLUDE_ASM("build/levels/11/asm/nonmatchings/game/hud", func_0051EC80);
SHARED(func_0051ECC8, func_01_005735A8);
SHARED(func_0051EDA8, func_01_00573688);
INCLUDE_ASM("build/levels/11/asm/nonmatchings/game/hud", func_0051EE98);
INCLUDE_ASM("build/levels/11/asm/nonmatchings/game/hud", func_0051EEE0);
INCLUDE_ASM("build/levels/11/asm/nonmatchings/game/hud", func_0051EF28);
INCLUDE_ASM("build/levels/11/asm/nonmatchings/game/hud", func_0051EF70);
SHARED(func_0051EFB8, func_01_00573898);
SHARED(func_0051F058, func_01_00573938);
SAME_AS_BOOT(func_0051F278, func_00438C80);
SHARED(func_0051F280, func_01_00573B60);
SHARED(func_0051F2A0, func_01_00573B80);
SHARED(func_0051F2E0, func_01_00573BC0);
SHARED(func_0051F320, func_01_00573C00);
SHARED(func_0051F378, func_01_00573C58);
SHARED(func_0051F3F0, func_004E57B0);
SHARED(func_0051F420, func_01_00573D00);
SHARED(func_0051F4C0, func_02_005264C8);
