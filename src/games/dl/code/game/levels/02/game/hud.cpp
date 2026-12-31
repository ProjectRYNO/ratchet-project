// Level image 02, .text piece game/hud at 0x005234a0 (0x3280 bytes).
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
SAME_AS_BOOT(func_005236D0, func_0045E9C0);
SAME_AS_BOOT(Hud_SendResidentBank, Hud_SendResidentBank);
SAME_AS_BOOT(Hud_GetIconIndex, Hud_GetIconIndex);
SAME_AS_BOOT(GetIconFrame, GetIconFrame);
SAME_AS_BOOT(GetFrameTex, GetFrameTex);
SHARED(func_00523B78, func_004E4FB0);
SAME_AS_BOOT(func_00523D60, func_0045EE68);
SAME_AS_BOOT(Hud_DrawRotatedSprite16, Hud_DrawRotatedSprite16);
SAME_AS_BOOT(func_005240E0, func_0045F1E8);
SAME_AS_BOOT(Hud_sendTexture, Hud_sendTexture);
SHARED(func_00524268, func_01_00571B40);
SHARED(func_005242F8, func_01_00571BD0);
SHARED(func_00524378, func_01_00571C50);
SHARED(func_00524408, func_01_00571CE0);
SHARED(func_00524678, func_01_00571F50);
SAME_AS_BOOT(func_00524740, func_00438C80);
SHARED(func_00524748, func_01_00572020);
SAME_AS_BOOT(func_005247D8, func_00448F90);
SHARED(func_005247E0, func_01_005720B8);
SHARED(func_005249F0, func_01_005722C8);
SHARED(func_00524A58, func_01_00572330);
SHARED(func_00524B10, func_01_005723E8);
SAME_AS_BOOT(func_00524B50, func_00452A90);
SHARED(func_00524B58, func_01_00572430);
SHARED(func_00524BF0, func_01_005724C8);
SHARED(func_00524CF8, func_01_005725D0);
SHARED(func_00524D78, func_01_00572650);
SHARED(func_00524FD0, func_01_005728A8);
SHARED(func_00525190, func_01_00572A68);
SHARED(func_00525208, func_01_00572AE0);
SHARED(func_00525230, func_01_00572B08);
SHARED(func_00525258, func_01_00572B30);
SHARED(func_00525310, func_01_00572BE8);
SHARED(func_005255F0, func_01_00572EC8);
INCLUDE_ASM("build/levels/02/asm/nonmatchings/game/hud", func_00525C88);
SHARED(func_00525CD0, func_01_005735A8);
SHARED(func_00525DB0, func_01_00573688);
INCLUDE_ASM("build/levels/02/asm/nonmatchings/game/hud", func_00525EA0);
INCLUDE_ASM("build/levels/02/asm/nonmatchings/game/hud", func_00525EE8);
INCLUDE_ASM("build/levels/02/asm/nonmatchings/game/hud", func_00525F30);
INCLUDE_ASM("build/levels/02/asm/nonmatchings/game/hud", func_00525F78);
SHARED(func_00525FC0, func_01_00573898);
SHARED(func_00526060, func_01_00573938);
SAME_AS_BOOT(func_00526280, func_00438C80);
SHARED(func_00526288, func_01_00573B60);
SHARED(func_005262A8, func_01_00573B80);
SHARED(func_005262E8, func_01_00573BC0);
SHARED(func_00526328, func_01_00573C00);
SHARED(func_00526380, func_01_00573C58);
SHARED(func_005263F8, func_004E57B0);
SHARED(func_00526428, func_01_00573D00);
SHARED(func_005264C8, func_02_005264C8);
