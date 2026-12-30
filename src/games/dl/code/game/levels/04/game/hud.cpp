// Level image 04, .text piece game/hud at 0x00523858 (0x3280 bytes).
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
SAME_AS_BOOT(func_00523A88, func_0045E9C0);
SAME_AS_BOOT(Hud_SendResidentBank, Hud_SendResidentBank);
SAME_AS_BOOT(Hud_GetIconIndex, Hud_GetIconIndex);
SAME_AS_BOOT(GetIconFrame, GetIconFrame);
SAME_AS_BOOT(GetFrameTex, GetFrameTex);
SHARED(func_00523F30, func_004E4FB0);
SAME_AS_BOOT(func_00524118, func_0045EE68);
SAME_AS_BOOT(Hud_DrawRotatedSprite16, Hud_DrawRotatedSprite16);
SAME_AS_BOOT(func_00524498, func_0045F1E8);
SAME_AS_BOOT(Hud_sendTexture, Hud_sendTexture);
SHARED(func_00524620, func_01_00571B40);
SHARED(func_005246B0, func_01_00571BD0);
SHARED(func_00524730, func_01_00571C50);
SHARED(func_005247C0, func_01_00571CE0);
SHARED(func_00524A30, func_01_00571F50);
SAME_AS_BOOT(func_00524AF8, func_00438C80);
SHARED(func_00524B00, func_01_00572020);
SAME_AS_BOOT(func_00524B90, func_00448F90);
SHARED(func_00524B98, func_01_005720B8);
SHARED(func_00524DA8, func_01_005722C8);
SHARED(func_00524E10, func_01_00572330);
SHARED(func_00524EC8, func_01_005723E8);
SAME_AS_BOOT(func_00524F08, func_00452A90);
SHARED(func_00524F10, func_01_00572430);
SHARED(func_00524FA8, func_01_005724C8);
SHARED(func_005250B0, func_01_005725D0);
SHARED(func_00525130, func_01_00572650);
SHARED(func_00525388, func_01_005728A8);
SHARED(func_00525548, func_01_00572A68);
SHARED(func_005255C0, func_01_00572AE0);
SHARED(func_005255E8, func_01_00572B08);
SHARED(func_00525610, func_01_00572B30);
SHARED(func_005256C8, func_01_00572BE8);
SHARED(func_005259A8, func_01_00572EC8);
INCLUDE_ASM("build/levels/04/asm/nonmatchings/game/hud", func_00526040);
SHARED(func_00526088, func_01_005735A8);
SHARED(func_00526168, func_01_00573688);
INCLUDE_ASM("build/levels/04/asm/nonmatchings/game/hud", func_00526258);
INCLUDE_ASM("build/levels/04/asm/nonmatchings/game/hud", func_005262A0);
INCLUDE_ASM("build/levels/04/asm/nonmatchings/game/hud", func_005262E8);
INCLUDE_ASM("build/levels/04/asm/nonmatchings/game/hud", func_00526330);
SHARED(func_00526378, func_01_00573898);
SHARED(func_00526418, func_01_00573938);
SAME_AS_BOOT(func_00526638, func_00438C80);
SHARED(func_00526640, func_01_00573B60);
SHARED(func_00526660, func_01_00573B80);
SHARED(func_005266A0, func_01_00573BC0);
SHARED(func_005266E0, func_01_00573C00);
SHARED(func_00526738, func_01_00573C58);
SHARED(func_005267B0, func_004E57B0);
SHARED(func_005267E0, func_01_00573D00);
SHARED(func_00526880, func_01_00573DA0);
