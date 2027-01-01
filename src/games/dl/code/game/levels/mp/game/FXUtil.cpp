// Level image mp, .text piece game/FXUtil at 0x004cfff8 (0x62e0 bytes).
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
SHARED(func_004D2528, func_004D2528);
SAME_AS_BOOT(CubicLineSet_SetStyle, CubicLineSet_SetStyle);
SAME_AS_BOOT(CubicLineSet_Update, CubicLineSet_Update);
SAME_AS_BOOT(func_004D27F0, CubicLineSet_Draw);
SHARED(func_004D2920, func_004D2920);
SHARED(func_004D2990, func_004D2990);
SHARED(func_004D29D8, func_004D29D8);
SAME_AS_BOOT(CubicLineSet_InitAsLightning, CubicLineSet_InitAsLightning);
SHARED(func_004D2C40, func_004D2C40);
SAME_AS_BOOT(func_004D2CA8, Contrail_Init);
SHARED(func_004D2D60, func_004D2D60);
SHARED(func_004D37B8, func_004D37B8);
SHARED(func_004D3868, func_004D3868);
SHARED(func_004D3AE8, func_004D3AE8);
SHARED(func_004D3B68, func_004D3B68);
SHARED(func_004D3BA8, func_004D3BA8);
SHARED(func_004D3C18, func_004D3C18);
SHARED(func_004D4360, func_004D4360);
SHARED(func_004D4430, func_004D4430);
SAME_AS_BOOT(func_004D4480, IsDrawOK);
SHARED(func_004D44F0, func_004D44F0);
SHARED(func_004D48B8, func_004D48B8);
SHARED(func_004D4A18, func_004D4A18);
SHARED(func_004D4A28, func_004D4A28);
JUNK_ASM(func_004D4A68,
	"\taddiu $29, $29, 0x40\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x70\n");
SHARED(func_004D4A78, func_004D4A78);
SHARED(func_004D4E20, func_004D4E20);
SAME_AS_BOOT(func_004D4F90, func_00465AA0);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/FXUtil", func_004D4FA0);
SHARED(func_004D5370, func_004D5370);
SAME_AS_BOOT(func_004D5418, func_0044A408);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/FXUtil", func_004D5420);
JUNK_ASM(func_004D55D0,
	"\taddiu $29, $29, 0xe0\n"
	"\tnop\n"
	"\taddiu $29, $29, 0xd0\n"
	"\tnop\n"
	"\taddiu $29, $29, 0xe0\n");
SHARED(func_004D55E8, func_004D55E8);
SHARED(func_004D5AC0, func_004D5AC0);
SAME_AS_BOOT(func_004D62D0, func_00527048);
