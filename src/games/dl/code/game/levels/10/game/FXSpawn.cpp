// Level image 10, .text piece game/FXSpawn at 0x0050f5b8 (0x5808 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. SHARED(name,
// shared_name) marks one that other level images have too: decompile it once, in
// code/game/levels/shared/. The build links the compiled function, or the split's
// assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

SAME_AS_BOOT(Teleport_VehiclePlayer, Teleport_VehiclePlayer);
SHARED(func_0050F640, func_004CAA50);
SAME_AS_BOOT(func_0050F6B0, func_0044DE70);
SAME_AS_BOOT(Lightning_SimpleTwoPoint, Lightning_SimpleTwoPoint);
SAME_AS_BOOT(func_0050F780, func_0044E1C0);
SHARED(func_0050F790, func_004CAC28);
SAME_AS_BOOT(FXS_DrawFrozen, FXS_DrawFrozen);
SAME_AS_BOOT(ShadowVolume_Ice, ShadowVolume_Ice);
SAME_AS_BOOT(ShadowVolume_Electric, ShadowVolume_Electric);
SAME_AS_BOOT(ShadowVolume_Fire, ShadowVolume_Fire);
SHARED(func_00511048, func_004CC4E0);
SHARED(func_00511208, func_004CC6A0);
SHARED(func_005114E0, func_004CC978);
SHARED(func_005118B8, func_01_00552B30);
SAME_AS_BOOT(func_00511B20, CalcCycleFade);
SHARED(DrawShell__16FXUtilsInterfaceR4mtx415FX_TEXTURE_ENUMfii15FX_BlendModes_e, DrawShell__16FXUtilsInterfaceR4mtx415FX_TEXTURE_ENUMfii15FX_BlendModes_e);
SAME_AS_BOOT(func_00512088, DrawShellEdgeFaded);
SHARED(func_00512960, func_004CDB98);
SHARED(func_00513C00, func_004CEE38);
SHARED(func_00513EF8, func_004CF130);
SHARED(func_00514200, func_004CF438);
