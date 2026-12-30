// Level image mp, .text piece game/FXUtil at 0x004cfff8 (0x62e0 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. The build links
// boot's compiled function, or the split's assembly. INCLUDE_ASM lines are this image's own.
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
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/FXUtil", FXU_CubicLineInterpSegment__FR4vec4N40f);
SAME_AS_BOOT(FXU_BuildCubicLineGeometry, FXU_BuildCubicLineGeometry);
SAME_AS_BOOT(CubicLine_Draw, CubicLine_Draw);
SAME_AS_BOOT(CubicLineSet_Init, CubicLineSet_Init);
SAME_AS_BOOT(CubicLineSet_SetEndPointPos, CubicLineSet_SetEndPointPos);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/FXUtil", func_004D2528);
SAME_AS_BOOT(CubicLineSet_SetStyle, CubicLineSet_SetStyle);
SAME_AS_BOOT(CubicLineSet_Update, CubicLineSet_Update);
SAME_AS_BOOT(func_004D27F0, CubicLineSet_Draw);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/FXUtil", func_004D2920);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/FXUtil", func_004D2990);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/FXUtil", func_004D29D8);
SAME_AS_BOOT(CubicLineSet_InitAsLightning, CubicLineSet_InitAsLightning);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/FXUtil", func_004D2C40);
SAME_AS_BOOT(func_004D2CA8, Contrail_Init);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/FXUtil", func_004D2D60);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/FXUtil", func_004D37B8);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/FXUtil", func_004D3868);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/FXUtil", func_004D3AE8);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/FXUtil", func_004D3B68);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/FXUtil", func_004D3BA8);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/FXUtil", func_004D3C18);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/FXUtil", func_004D4360);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/FXUtil", func_004D4430);
SAME_AS_BOOT(func_004D4480, IsDrawOK);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/FXUtil", func_004D44F0);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/FXUtil", func_004D48B8);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/FXUtil", func_004D4A18);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/FXUtil", func_004D4A28);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/FXUtil", func_004D4A68);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/FXUtil", func_004D4A78);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/FXUtil", func_004D4E20);
SAME_AS_BOOT(func_004D4F90, func_00465AA0);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/FXUtil", func_004D4FA0);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/FXUtil", func_004D5370);
SAME_AS_BOOT(func_004D5418, func_0044A408);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/FXUtil", func_004D5420);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/FXUtil", func_004D55D0);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/FXUtil", func_004D55E8);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/FXUtil", func_004D5AC0);
SAME_AS_BOOT(func_004D62D0, func_00527048);
