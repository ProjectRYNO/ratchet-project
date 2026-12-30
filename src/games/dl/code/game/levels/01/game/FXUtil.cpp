// Level image 01, .text piece game/FXUtil at 0x005561e8 (0x61f0 bytes).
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
SHARED(func_00558718, func_004D2528);
SAME_AS_BOOT(CubicLineSet_SetStyle, CubicLineSet_SetStyle);
SAME_AS_BOOT(CubicLineSet_Update, CubicLineSet_Update);
SAME_AS_BOOT(func_005589E0, CubicLineSet_Draw);
SHARED(func_00558B10, func_004D2920);
SHARED(func_00558B80, func_004D2990);
SHARED(func_00558BC8, func_004D29D8);
SAME_AS_BOOT(CubicLineSet_InitAsLightning, CubicLineSet_InitAsLightning);
SHARED(func_00558E30, func_004D2C40);
SAME_AS_BOOT(func_00558E98, Contrail_Init);
SHARED(func_00558F50, func_004D2D60);
SHARED(func_005599A8, func_004D37B8);
SHARED(func_00559A58, func_004D3868);
SHARED(func_00559CD8, func_004D3AE8);
SHARED(func_00559D58, func_004D3B68);
SHARED(func_00559D98, func_004D3BA8);
SHARED(func_00559E08, func_004D3C18);
SHARED(func_0055A550, func_004D4360);
SHARED(func_0055A620, func_004D4430);
SAME_AS_BOOT(func_0055A670, IsDrawOK);
SHARED(func_0055A6E0, func_004D44F0);
SHARED(func_0055AAA8, func_004D48B8);
SHARED(func_0055AC08, func_004D4A18);
SHARED(func_0055AC18, func_004D4A28);
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/FXUtil", func_0055AC58);
SHARED(func_0055AC68, func_004D4A78);
SHARED(func_0055B010, func_004D4E20);
SHARED(func_0055B180, func_01_0055B180);
SHARED(func_0055B1B0, func_01_0055B1B0);
SHARED(func_0055B1C0, func_004D5370);
SHARED(func_0055B268, func_01_0055B268);
SHARED(func_0055B290, func_01_0055B290);
SHARED(func_0055B420, func_004D55E8);
SHARED(func_0055B8F8, func_004D5AC0);
SHARED(func_0055C108, func_01_0055C108);
