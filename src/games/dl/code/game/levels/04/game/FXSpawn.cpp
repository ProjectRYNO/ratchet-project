// Level image 04, .text piece game/FXSpawn at 0x005039f8 (0x5590 bytes).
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
SHARED(func_00503A80, func_004CAA50);
SHARED(func_00503AF0, func_004CAAC0);
SAME_AS_BOOT(func_00503B80, func_0043D930);
SAME_AS_BOOT(Lightning_SimpleTwoPoint, Lightning_SimpleTwoPoint);
SAME_AS_BOOT(func_00503C48, func_0044E1C0);
SHARED(func_00503C58, func_004CAC28);
SAME_AS_BOOT(FXS_DrawFrozen, FXS_DrawFrozen);
SAME_AS_BOOT(ShadowVolume_Ice, ShadowVolume_Ice);
SAME_AS_BOOT(ShadowVolume_Electric, ShadowVolume_Electric);
SAME_AS_BOOT(ShadowVolume_Fire, ShadowVolume_Fire);
SHARED(func_00505510, func_004CC4E0);
SHARED(func_005056D0, func_004CC6A0);
SHARED(func_005059A8, func_004CC978);
SHARED(func_00505D80, func_01_00552B30);
SAME_AS_BOOT(func_00505FE8, CalcCycleFade);
SHARED(DrawShell__16FXUtilsInterfaceR4mtx415FX_TEXTURE_ENUMfii15FX_BlendModes_e, DrawShell__16FXUtilsInterfaceR4mtx415FX_TEXTURE_ENUMfii15FX_BlendModes_e);
SAME_AS_BOOT(func_00506550, DrawShellEdgeFaded);
SHARED(func_00506E28, func_004CDB98);
SHARED(func_005080C8, func_004CEE38);
SAME_AS_BOOT(func_005083C0, func_00549030);
SHARED(func_005083C8, func_004CF438);
