// Level image 11, .text piece game/FXUtil at 0x005019f0 (0x61f0 bytes).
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
SHARED(func_00503F20, func_004D2528);
SAME_AS_BOOT(CubicLineSet_SetStyle, CubicLineSet_SetStyle);
SAME_AS_BOOT(CubicLineSet_Update, CubicLineSet_Update);
SAME_AS_BOOT(CubicLineSet_Draw, CubicLineSet_Draw);
SHARED(func_00504318, func_004D2920);
SHARED(func_00504388, func_004D2990);
SHARED(func_005043D0, func_004D29D8);
SAME_AS_BOOT(CubicLineSet_InitAsLightning, CubicLineSet_InitAsLightning);
SHARED(func_00504638, func_004D2C40);
SAME_AS_BOOT(func_005046A0, Contrail_Init);
SHARED(func_00504758, func_004D2D60);
SHARED(func_005051B0, func_004D37B8);
SHARED(func_00505260, func_004D3868);
SHARED(func_005054E0, func_004D3AE8);
SHARED(func_00505560, func_004D3B68);
SHARED(func_005055A0, func_004D3BA8);
SHARED(func_00505610, func_004D3C18);
SHARED(func_00505D58, func_004D4360);
SHARED(func_00505E28, func_004D4430);
SAME_AS_BOOT(IsDrawOK, IsDrawOK);
SHARED(func_00505EE8, func_004D44F0);
SHARED(func_005062B0, func_004D48B8);
SHARED(func_00506410, func_004D4A18);
SHARED(func_00506420, func_004D4A28);
INCLUDE_ASM("build/levels/11/asm/nonmatchings/game/FXUtil", func_00506460);
SHARED(func_00506470, func_004D4A78);
SHARED(func_00506818, func_004D4E20);
SHARED(func_00506988, func_01_0055B180);
SHARED(func_005069B8, func_01_0055B1B0);
SHARED(func_005069C8, func_004D5370);
SHARED(func_00506A70, func_01_0055B268);
SHARED(func_00506A98, func_01_0055B290);
SHARED(func_00506C28, func_004D55E8);
SHARED(func_00507100, func_004D5AC0);
SHARED(func_00507910, func_01_0055C108);
