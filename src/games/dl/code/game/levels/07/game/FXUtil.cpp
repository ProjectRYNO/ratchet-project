// Level image 07, .text piece game/FXUtil at 0x004f2380 (0x61f0 bytes).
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
SHARED(func_004F48B0, func_004D2528);
SAME_AS_BOOT(CubicLineSet_SetStyle, CubicLineSet_SetStyle);
SAME_AS_BOOT(CubicLineSet_Update, CubicLineSet_Update);
SAME_AS_BOOT(CubicLineSet_Draw, CubicLineSet_Draw);
SHARED(func_004F4CA8, func_004D2920);
SHARED(func_004F4D18, func_004D2990);
SHARED(func_004F4D60, func_004D29D8);
SAME_AS_BOOT(CubicLineSet_InitAsLightning, CubicLineSet_InitAsLightning);
SHARED(func_004F4FC8, func_004D2C40);
SAME_AS_BOOT(func_004F5030, Contrail_Init);
SHARED(func_004F50E8, func_004D2D60);
SHARED(func_004F5B40, func_004D37B8);
SHARED(func_004F5BF0, func_004D3868);
SHARED(func_004F5E70, func_004D3AE8);
SHARED(func_004F5EF0, func_004D3B68);
SHARED(func_004F5F30, func_004D3BA8);
SHARED(func_004F5FA0, func_004D3C18);
SHARED(func_004F66E8, func_004D4360);
SHARED(func_004F67B8, func_004D4430);
SAME_AS_BOOT(IsDrawOK, IsDrawOK);
SHARED(func_004F6878, func_004D44F0);
SHARED(func_004F6C40, func_004D48B8);
SHARED(func_004F6DA0, func_004D4A18);
SHARED(func_004F6DB0, func_004D4A28);
INCLUDE_ASM("build/levels/07/asm/nonmatchings/game/FXUtil", func_004F6DF0);
SHARED(func_004F6E00, func_004D4A78);
SHARED(func_004F71A8, func_004D4E20);
SHARED(func_004F7318, func_01_0055B180);
SHARED(func_004F7348, func_01_0055B1B0);
SHARED(func_004F7358, func_004D5370);
SHARED(func_004F7400, func_01_0055B268);
SHARED(func_004F7428, func_01_0055B290);
SHARED(func_004F75B8, func_004D55E8);
SHARED(func_004F7A90, func_004D5AC0);
SHARED(func_004F82A0, func_01_0055C108);
