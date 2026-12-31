// Level image 08, .text piece game/hud at 0x005246f0 (0x3280 bytes).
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
SAME_AS_BOOT(func_00524920, func_0045E9C0);
SAME_AS_BOOT(Hud_SendResidentBank, Hud_SendResidentBank);
SAME_AS_BOOT(Hud_GetIconIndex, Hud_GetIconIndex);
SAME_AS_BOOT(GetIconFrame, GetIconFrame);
SAME_AS_BOOT(GetFrameTex, GetFrameTex);
SHARED(func_00524DC8, func_004E4FB0);
SAME_AS_BOOT(func_00524FB0, func_0045EE68);
SAME_AS_BOOT(Hud_DrawRotatedSprite16, Hud_DrawRotatedSprite16);
SAME_AS_BOOT(func_00525330, func_0045F1E8);
SAME_AS_BOOT(Hud_sendTexture, Hud_sendTexture);
SHARED(func_005254B8, func_01_00571B40);
SHARED(func_00525548, func_01_00571BD0);
SHARED(func_005255C8, func_01_00571C50);
SHARED(func_00525658, func_01_00571CE0);
SHARED(func_005258C8, func_01_00571F50);
SAME_AS_BOOT(func_00525990, func_00438C80);
SHARED(func_00525998, func_01_00572020);
SAME_AS_BOOT(func_00525A28, func_00448F90);
SHARED(func_00525A30, func_01_005720B8);
SHARED(func_00525C40, func_01_005722C8);
SHARED(func_00525CA8, func_01_00572330);
SHARED(func_00525D60, func_01_005723E8);
SAME_AS_BOOT(func_00525DA0, func_00452A90);
SHARED(func_00525DA8, func_01_00572430);
SHARED(func_00525E40, func_01_005724C8);
SHARED(func_00525F48, func_01_005725D0);
SHARED(func_00525FC8, func_01_00572650);
SHARED(func_00526220, func_01_005728A8);
SHARED(func_005263E0, func_01_00572A68);
SHARED(func_00526458, func_01_00572AE0);
SHARED(func_00526480, func_01_00572B08);
SHARED(func_005264A8, func_01_00572B30);
SHARED(func_00526560, func_01_00572BE8);
SHARED(func_00526840, func_01_00572EC8);
INCLUDE_ASM("build/levels/08/asm/nonmatchings/game/hud", func_00526ED8);
SHARED(func_00526F20, func_01_005735A8);
SHARED(func_00527000, func_01_00573688);
INCLUDE_ASM("build/levels/08/asm/nonmatchings/game/hud", func_005270F0);
INCLUDE_ASM("build/levels/08/asm/nonmatchings/game/hud", func_00527138);
INCLUDE_ASM("build/levels/08/asm/nonmatchings/game/hud", func_00527180);
INCLUDE_ASM("build/levels/08/asm/nonmatchings/game/hud", func_005271C8);
SHARED(func_00527210, func_01_00573898);
SHARED(func_005272B0, func_01_00573938);
SAME_AS_BOOT(func_005274D0, func_00438C80);
SHARED(func_005274D8, func_01_00573B60);
SHARED(func_005274F8, func_01_00573B80);
SHARED(func_00527538, func_01_00573BC0);
SHARED(func_00527578, func_01_00573C00);
SHARED(func_005275D0, func_01_00573C58);
SHARED(func_00527648, func_004E57B0);
SHARED(func_00527678, func_01_00573D00);
SHARED(func_00527718, func_02_005264C8);
