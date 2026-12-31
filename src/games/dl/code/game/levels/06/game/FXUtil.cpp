// Level image 06, .text piece game/FXUtil at 0x00500ec0 (0x5f28 bytes).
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
SHARED(func_005033F0, func_004D2528);
SAME_AS_BOOT(CubicLineSet_SetStyle, CubicLineSet_SetStyle);
SAME_AS_BOOT(CubicLineSet_Update, CubicLineSet_Update);
SAME_AS_BOOT(func_005036B8, CubicLineSet_Draw);
SHARED(func_005037E8, func_004D2920);
SHARED(func_00503858, func_004D2990);
SHARED(func_005038A0, func_004D29D8);
SAME_AS_BOOT(CubicLineSet_InitAsLightning, CubicLineSet_InitAsLightning);
SHARED(func_00503B08, func_004D2C40);
SAME_AS_BOOT(func_00503B70, Contrail_Init);
SHARED(func_00503C28, func_004D2D60);
SHARED(func_00504680, func_004D37B8);
SHARED(func_00504730, func_004D3868);
SHARED(func_005049B0, func_004D3AE8);
SHARED(func_00504A30, func_004D3B68);
SHARED(func_00504A70, func_004D3BA8);
SHARED(func_00504AE0, func_004D3C18);
SHARED(func_00505228, func_004D4360);
SHARED(func_005052F8, func_004D4430);
SAME_AS_BOOT(IsDrawOK, IsDrawOK);
SHARED(func_005053B8, func_004D44F0);
SHARED(func_00505780, func_004D48B8);
SHARED(func_005058E0, func_004D4A18);
SHARED(func_005058F0, func_004D4A28);
INCLUDE_ASM("build/levels/06/asm/nonmatchings/game/FXUtil", func_00505930);
SHARED(func_00505940, func_004D4A78);
SHARED(func_00505CE8, func_004D4E20);
SHARED(func_00505E58, func_01_0055B180);
SHARED(func_00505E88, func_01_0055B1B0);
SHARED(func_00505E98, func_004D5370);
SHARED(func_00505F40, func_01_0055B268);
SHARED(func_00505F68, func_01_0055B290);
SHARED(func_005060F8, func_004D55E8);
SHARED(func_005065D0, func_004D5AC0);
SAME_AS_BOOT(func_00506DE0, func_00527048);
