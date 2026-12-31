// Level image 01, .text piece game/hud at 0x00570d78 (0x3280 bytes).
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
SAME_AS_BOOT(func_00570FA8, func_0045E9C0);
SAME_AS_BOOT(Hud_SendResidentBank, Hud_SendResidentBank);
SAME_AS_BOOT(Hud_GetIconIndex, Hud_GetIconIndex);
SAME_AS_BOOT(GetIconFrame, GetIconFrame);
SAME_AS_BOOT(GetFrameTex, GetFrameTex);
SHARED(func_00571450, func_004E4FB0);
SAME_AS_BOOT(func_00571638, func_0045EE68);
SAME_AS_BOOT(Hud_DrawRotatedSprite16, Hud_DrawRotatedSprite16);
SAME_AS_BOOT(func_005719B8, func_0045F1E8);
SAME_AS_BOOT(Hud_sendTexture, Hud_sendTexture);
SHARED(func_00571B40, func_01_00571B40);
SHARED(func_00571BD0, func_01_00571BD0);
SHARED(func_00571C50, func_01_00571C50);
SHARED(func_00571CE0, func_01_00571CE0);
SHARED(func_00571F50, func_01_00571F50);
SAME_AS_BOOT(func_00572018, func_00438C80);
SHARED(func_00572020, func_01_00572020);
SAME_AS_BOOT(func_005720B0, func_00448F90);
SHARED(func_005720B8, func_01_005720B8);
SHARED(func_005722C8, func_01_005722C8);
SHARED(func_00572330, func_01_00572330);
SHARED(func_005723E8, func_01_005723E8);
SAME_AS_BOOT(func_00572428, func_00452A90);
SHARED(func_00572430, func_01_00572430);
SHARED(func_005724C8, func_01_005724C8);
SHARED(func_005725D0, func_01_005725D0);
SHARED(func_00572650, func_01_00572650);
SHARED(func_005728A8, func_01_005728A8);
SHARED(func_00572A68, func_01_00572A68);
SHARED(func_00572AE0, func_01_00572AE0);
SHARED(func_00572B08, func_01_00572B08);
SHARED(func_00572B30, func_01_00572B30);
SHARED(func_00572BE8, func_01_00572BE8);
SHARED(func_00572EC8, func_01_00572EC8);
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/hud", func_00573560);
SHARED(func_005735A8, func_01_005735A8);
SHARED(func_00573688, func_01_00573688);
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/hud", func_00573778);
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/hud", func_005737C0);
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/hud", func_00573808);
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/hud", func_00573850);
SHARED(func_00573898, func_01_00573898);
SHARED(func_00573938, func_01_00573938);
SAME_AS_BOOT(func_00573B58, func_00438C80);
SHARED(func_00573B60, func_01_00573B60);
SHARED(func_00573B80, func_01_00573B80);
SHARED(func_00573BC0, func_01_00573BC0);
SHARED(func_00573C00, func_01_00573C00);
SHARED(func_00573C58, func_01_00573C58);
SHARED(func_00573CD0, func_004E57B0);
SHARED(func_00573D00, func_01_00573D00);
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/hud", func_00573DA0);
