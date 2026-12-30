// Level image 15, .text piece game/FXUtil at 0x00525e60 (0x5d98 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. SHARED(name,
// shared_name) marks one that other level images have too: decompile it once, in
// code/game/levels/shared/. The build links the compiled function, or the split's
// assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

SAME_AS_BOOT(DrawAlphaMaskPoly, DrawAlphaMaskPoly);
SAME_AS_BOOT(DrawPinchDistort, DrawPinchDistort);
SAME_AS_BOOT(FXU_SetupRingStripVerts, FXU_SetupRingStripVerts);
SAME_AS_BOOT(DrawLayeredRing, DrawLayeredRing);
SAME_AS_BOOT(AttachPointToJoint, AttachPointToJoint);
SAME_AS_BOOT(CubicLine_Init, CubicLine_Init);
SAME_AS_BOOT(CubicLine_Update, CubicLine_Update);
SHARED(FXU_CubicLineInterpSegment__FR4vec4N40f, FXU_CubicLineInterpSegment__FR4vec4N40f);
SAME_AS_BOOT(FXU_BuildCubicLineGeometry, FXU_BuildCubicLineGeometry);
SAME_AS_BOOT(CubicLine_Draw, CubicLine_Draw);
SAME_AS_BOOT(CubicLineSet_Init, CubicLineSet_Init);
SAME_AS_BOOT(CubicLineSet_SetEndPointPos, CubicLineSet_SetEndPointPos);
SHARED(func_00528390, func_004D2528);
SAME_AS_BOOT(CubicLineSet_SetStyle, CubicLineSet_SetStyle);
SAME_AS_BOOT(CubicLineSet_Update, CubicLineSet_Update);
SAME_AS_BOOT(CubicLineSet_Draw, CubicLineSet_Draw);
SHARED(func_00528788, func_004D2920);
SHARED(func_005287F8, func_004D2990);
SHARED(func_00528840, func_004D29D8);
SAME_AS_BOOT(CubicLineSet_InitAsLightning, CubicLineSet_InitAsLightning);
SHARED(func_00528AA8, func_004D2C40);
SAME_AS_BOOT(func_00528B10, Contrail_Init);
SHARED(func_00528BC8, func_004D2D60);
SHARED(func_00529620, func_004D37B8);
SHARED(func_005296D0, func_004D3868);
SHARED(func_00529950, func_004D3AE8);
SHARED(func_005299D0, func_004D3B68);
SHARED(func_00529A10, func_004D3BA8);
SHARED(func_00529A80, func_004D3C18);
SHARED(func_0052A1C8, func_004D4360);
SHARED(func_0052A298, func_004D4430);
SAME_AS_BOOT(IsDrawOK, IsDrawOK);
SHARED(func_0052A358, func_004D44F0);
SHARED(func_0052A720, func_004D48B8);
SHARED(func_0052A880, func_004D4A18);
SHARED(func_0052A890, func_004D4A28);
INCLUDE_ASM("build/levels/15/asm/nonmatchings/game/FXUtil", func_0052A8D0);
SHARED(func_0052A8E0, func_004D4A78);
SHARED(func_0052AC88, func_004D4E20);
SHARED(func_0052ADF8, func_01_0055B180);
SHARED(func_0052AE28, func_01_0055B1B0);
SHARED(func_0052AE38, func_004D5370);
SHARED(func_0052AEE0, func_01_0055B268);
SHARED(func_0052AF08, func_004D55E8);
SHARED(func_0052B3E0, func_004D5AC0);
SAME_AS_BOOT(func_0052BBF0, func_00527048);
