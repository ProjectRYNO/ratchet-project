// Level image 06, .text piece game/hud at 0x0051b4e8 (0x3280 bytes).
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
SAME_AS_BOOT(func_0051B718, func_0045E9C0);
SAME_AS_BOOT(Hud_SendResidentBank, Hud_SendResidentBank);
SAME_AS_BOOT(Hud_GetIconIndex, Hud_GetIconIndex);
SAME_AS_BOOT(GetIconFrame, GetIconFrame);
SAME_AS_BOOT(GetFrameTex, GetFrameTex);
SHARED(func_0051BBC0, func_004E4FB0);
SAME_AS_BOOT(func_0051BDA8, func_0045EE68);
SAME_AS_BOOT(Hud_DrawRotatedSprite16, Hud_DrawRotatedSprite16);
SAME_AS_BOOT(func_0051C128, func_0045F1E8);
SAME_AS_BOOT(Hud_sendTexture, Hud_sendTexture);
SHARED(func_0051C2B0, func_01_00571B40);
SHARED(func_0051C340, func_01_00571BD0);
SHARED(func_0051C3C0, func_01_00571C50);
SHARED(func_0051C450, func_01_00571CE0);
SHARED(func_0051C6C0, func_01_00571F50);
SAME_AS_BOOT(func_0051C788, func_00438C80);
SHARED(func_0051C790, func_01_00572020);
SAME_AS_BOOT(func_0051C820, func_00448F90);
SHARED(func_0051C828, func_01_005720B8);
SHARED(func_0051CA38, func_01_005722C8);
SHARED(func_0051CAA0, func_01_00572330);
SHARED(func_0051CB58, func_01_005723E8);
SAME_AS_BOOT(func_0051CB98, func_00452A90);
SHARED(func_0051CBA0, func_01_00572430);
SHARED(func_0051CC38, func_01_005724C8);
SHARED(func_0051CD40, func_01_005725D0);
SHARED(func_0051CDC0, func_01_00572650);
SHARED(func_0051D018, func_01_005728A8);
SHARED(func_0051D1D8, func_01_00572A68);
SHARED(func_0051D250, func_01_00572AE0);
SHARED(func_0051D278, func_01_00572B08);
SHARED(func_0051D2A0, func_01_00572B30);
SHARED(func_0051D358, func_01_00572BE8);
SHARED(func_0051D638, func_01_00572EC8);
INCLUDE_ASM("build/levels/06/asm/nonmatchings/game/hud", func_0051DCD0);
SHARED(func_0051DD18, func_01_005735A8);
SHARED(func_0051DDF8, func_01_00573688);
INCLUDE_ASM("build/levels/06/asm/nonmatchings/game/hud", func_0051DEE8);
INCLUDE_ASM("build/levels/06/asm/nonmatchings/game/hud", func_0051DF30);
INCLUDE_ASM("build/levels/06/asm/nonmatchings/game/hud", func_0051DF78);
INCLUDE_ASM("build/levels/06/asm/nonmatchings/game/hud", func_0051DFC0);
SHARED(func_0051E008, func_01_00573898);
SHARED(func_0051E0A8, func_01_00573938);
SAME_AS_BOOT(func_0051E2C8, func_00438C80);
SHARED(func_0051E2D0, func_01_00573B60);
SHARED(func_0051E2F0, func_01_00573B80);
SHARED(func_0051E330, func_01_00573BC0);
SHARED(func_0051E370, func_01_00573C00);
SHARED(func_0051E3C8, func_01_00573C58);
SHARED(func_0051E440, func_004E57B0);
SHARED(func_0051E470, func_01_00573D00);
SHARED(func_0051E510, func_01_00573DA0);
