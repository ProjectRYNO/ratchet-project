// Level image 00, .text piece game/FXUtil at 0x005b75e0 (0x4d68 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. SHARED(name,
// shared_name) marks one that other level images have too: decompile it once, in
// code/game/levels/shared/. The build links the compiled function, or the split's
// assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

SAME_AS_BOOT(CalcCycleFade, CalcCycleFade);
INCLUDE_ASM("build/levels/00/asm/nonmatchings/game/FXUtil", DrawShell__16FXUtilsInterfaceR4mtx415FX_TEXTURE_ENUMfii15FX_BlendModes_e);
SAME_AS_BOOT(DrawShellEdgeFaded, DrawShellEdgeFaded);
INCLUDE_ASM("build/levels/00/asm/nonmatchings/game/FXUtil", func_005B8420);
SAME_AS_BOOT(func_005B96C0, func_00450210);
SAME_AS_BOOT(DrawAlphaMaskPoly, DrawAlphaMaskPoly);
SAME_AS_BOOT(DrawPinchDistort, DrawPinchDistort);
SAME_AS_BOOT(FXU_SetupRingStripVerts, FXU_SetupRingStripVerts);
SAME_AS_BOOT(DrawLayeredRing, DrawLayeredRing);
SAME_AS_BOOT(AttachPointToJoint, AttachPointToJoint);
SAME_AS_BOOT(CubicLine_Init, CubicLine_Init);
SAME_AS_BOOT(CubicLine_Update, CubicLine_Update);
SAME_AS_BOOT(func_005BA9E0, func_00451530);
SAME_AS_BOOT(FXU_BuildCubicLineGeometry, FXU_BuildCubicLineGeometry);
SAME_AS_BOOT(CubicLine_Draw, CubicLine_Draw);
SAME_AS_BOOT(CubicLineSet_Init, CubicLineSet_Init);
SAME_AS_BOOT(CubicLineSet_SetEndPointPos, CubicLineSet_SetEndPointPos);
SAME_AS_BOOT(CubicLineSet_SetStyle, CubicLineSet_SetStyle);
SAME_AS_BOOT(CubicLineSet_Update, CubicLineSet_Update);
SAME_AS_BOOT(CubicLineSet_Draw, CubicLineSet_Draw);
SAME_AS_BOOT(func_005BBF40, func_00452A90);
SAME_AS_BOOT(CubicLineSet_InitAsLightning, CubicLineSet_InitAsLightning);
SAME_AS_BOOT(Contrail_Init, Contrail_Init);
SAME_AS_BOOT(func_005BC220, func_00452D70);
SAME_AS_BOOT(IsDrawOK, IsDrawOK);
INCLUDE_ASM("build/levels/00/asm/nonmatchings/game/FXUtil", func_005BC2B8);
