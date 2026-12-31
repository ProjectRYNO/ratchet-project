// Level image 15, .text piece game/hud at 0x005402a8 (0x3280 bytes).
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
SAME_AS_BOOT(func_005404D8, func_0045E9C0);
SAME_AS_BOOT(Hud_SendResidentBank, Hud_SendResidentBank);
SAME_AS_BOOT(Hud_GetIconIndex, Hud_GetIconIndex);
SAME_AS_BOOT(GetIconFrame, GetIconFrame);
SAME_AS_BOOT(GetFrameTex, GetFrameTex);
SHARED(func_00540980, func_004E4FB0);
SAME_AS_BOOT(func_00540B68, func_0045EE68);
SAME_AS_BOOT(Hud_DrawRotatedSprite16, Hud_DrawRotatedSprite16);
SAME_AS_BOOT(func_00540EE8, func_0045F1E8);
SAME_AS_BOOT(Hud_sendTexture, Hud_sendTexture);
SHARED(func_00541070, func_01_00571B40);
SHARED(func_00541100, func_01_00571BD0);
SHARED(func_00541180, func_01_00571C50);
SHARED(func_00541210, func_01_00571CE0);
SHARED(func_00541480, func_01_00571F50);
SAME_AS_BOOT(func_00541548, func_00438C80);
SHARED(func_00541550, func_01_00572020);
SAME_AS_BOOT(func_005415E0, func_00448F90);
SHARED(func_005415E8, func_01_005720B8);
SHARED(func_005417F8, func_01_005722C8);
SHARED(func_00541860, func_01_00572330);
SHARED(func_00541918, func_01_005723E8);
SAME_AS_BOOT(func_00541958, func_00452A90);
SHARED(func_00541960, func_01_00572430);
SHARED(func_005419F8, func_01_005724C8);
SHARED(func_00541B00, func_01_005725D0);
SHARED(func_00541B80, func_01_00572650);
SHARED(func_00541DD8, func_01_005728A8);
SHARED(func_00541F98, func_01_00572A68);
SHARED(func_00542010, func_01_00572AE0);
SHARED(func_00542038, func_01_00572B08);
SHARED(func_00542060, func_01_00572B30);
SHARED(func_00542118, func_01_00572BE8);
SHARED(func_005423F8, func_01_00572EC8);
INCLUDE_ASM("build/levels/15/asm/nonmatchings/game/hud", func_00542A90);
SHARED(func_00542AD8, func_01_005735A8);
SHARED(func_00542BB8, func_01_00573688);
INCLUDE_ASM("build/levels/15/asm/nonmatchings/game/hud", func_00542CA8);
INCLUDE_ASM("build/levels/15/asm/nonmatchings/game/hud", func_00542CF0);
INCLUDE_ASM("build/levels/15/asm/nonmatchings/game/hud", func_00542D38);
INCLUDE_ASM("build/levels/15/asm/nonmatchings/game/hud", func_00542D80);
SHARED(func_00542DC8, func_01_00573898);
SHARED(func_00542E68, func_01_00573938);
SAME_AS_BOOT(func_00543088, func_00438C80);
SHARED(func_00543090, func_01_00573B60);
SHARED(func_005430B0, func_01_00573B80);
SHARED(func_005430F0, func_01_00573BC0);
SHARED(func_00543130, func_01_00573C00);
SHARED(func_00543188, func_01_00573C58);
SHARED(func_00543200, func_004E57B0);
SHARED(func_00543230, func_01_00573D00);
SHARED(func_005432D0, func_02_005264C8);
