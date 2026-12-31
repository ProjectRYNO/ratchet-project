// Level image 05, .text piece game/hud at 0x00547d50 (0x3280 bytes).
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
SAME_AS_BOOT(func_00547F80, func_0045E9C0);
SAME_AS_BOOT(Hud_SendResidentBank, Hud_SendResidentBank);
SAME_AS_BOOT(Hud_GetIconIndex, Hud_GetIconIndex);
SAME_AS_BOOT(GetIconFrame, GetIconFrame);
SAME_AS_BOOT(GetFrameTex, GetFrameTex);
SHARED(func_00548428, func_004E4FB0);
SAME_AS_BOOT(func_00548610, func_0045EE68);
SAME_AS_BOOT(Hud_DrawRotatedSprite16, Hud_DrawRotatedSprite16);
SAME_AS_BOOT(func_00548990, func_0045F1E8);
SAME_AS_BOOT(Hud_sendTexture, Hud_sendTexture);
SHARED(func_00548B18, func_01_00571B40);
SHARED(func_00548BA8, func_01_00571BD0);
SHARED(func_00548C28, func_01_00571C50);
SHARED(func_00548CB8, func_01_00571CE0);
SHARED(func_00548F28, func_01_00571F50);
SAME_AS_BOOT(func_00548FF0, func_00438C80);
SHARED(func_00548FF8, func_01_00572020);
SAME_AS_BOOT(func_00549088, func_00448F90);
SHARED(func_00549090, func_01_005720B8);
SHARED(func_005492A0, func_01_005722C8);
SHARED(func_00549308, func_01_00572330);
SHARED(func_005493C0, func_01_005723E8);
SAME_AS_BOOT(func_00549400, func_00452A90);
SHARED(func_00549408, func_01_00572430);
SHARED(func_005494A0, func_01_005724C8);
SHARED(func_005495A8, func_01_005725D0);
SHARED(func_00549628, func_01_00572650);
SHARED(func_00549880, func_01_005728A8);
SHARED(func_00549A40, func_01_00572A68);
SHARED(func_00549AB8, func_01_00572AE0);
SHARED(func_00549AE0, func_01_00572B08);
SHARED(func_00549B08, func_01_00572B30);
SHARED(func_00549BC0, func_01_00572BE8);
SHARED(func_00549EA0, func_01_00572EC8);
INCLUDE_ASM("build/levels/05/asm/nonmatchings/game/hud", func_0054A538);
SHARED(func_0054A580, func_01_005735A8);
SHARED(func_0054A660, func_01_00573688);
INCLUDE_ASM("build/levels/05/asm/nonmatchings/game/hud", func_0054A750);
INCLUDE_ASM("build/levels/05/asm/nonmatchings/game/hud", func_0054A798);
INCLUDE_ASM("build/levels/05/asm/nonmatchings/game/hud", func_0054A7E0);
INCLUDE_ASM("build/levels/05/asm/nonmatchings/game/hud", func_0054A828);
SHARED(func_0054A870, func_01_00573898);
SHARED(func_0054A910, func_01_00573938);
SAME_AS_BOOT(func_0054AB30, func_00438C80);
SHARED(func_0054AB38, func_01_00573B60);
SHARED(func_0054AB58, func_01_00573B80);
SHARED(func_0054AB98, func_01_00573BC0);
SHARED(func_0054ABD8, func_01_00573C00);
SHARED(func_0054AC30, func_01_00573C58);
SHARED(func_0054ACA8, func_004E57B0);
SHARED(func_0054ACD8, func_01_00573D00);
SHARED(func_0054AD78, func_02_005264C8);
