// Level image mp, .text piece game/hud at 0x004e48d8 (0xf08 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. The build links
// boot's compiled function, or the split's assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

SAME_AS_BOOT(Hud_HeapAlloc, Hud_HeapAlloc);
SAME_AS_BOOT(Hud_HeapReset, Hud_HeapReset);
SAME_AS_BOOT(Hud_GsStashFreeRam, Hud_GsStashFreeRam);
SAME_AS_BOOT(LinkHudBank, LinkHudBank);
SAME_AS_BOOT(UnlinkHudBank__Fi, func_0045E9C0);
SAME_AS_BOOT(Hud_SendResidentBank, Hud_SendResidentBank);
SAME_AS_BOOT(Hud_GetIconIndex, Hud_GetIconIndex);
SAME_AS_BOOT(GetIconFrame, GetIconFrame);
SAME_AS_BOOT(GetFrameTex, GetFrameTex);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/hud", func_004E4FB0);
SAME_AS_BOOT(func_004E5198, func_0045EE68);
SAME_AS_BOOT(Hud_DrawRotatedSprite16, Hud_DrawRotatedSprite16);
SAME_AS_BOOT(func_004E5518, func_0045F1E8);
SAME_AS_BOOT(Hud_sendTexture, Hud_sendTexture);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/hud", func_004E56A0);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/hud", func_004E57B0);
