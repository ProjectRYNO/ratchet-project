// Level image 11, .text piece game/FXSpawn at 0x004fc1e8 (0x5808 bytes).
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
SHARED(func_004FC270, func_004CAA50);
SAME_AS_BOOT(func_004FC2E0, func_0044DE70);
SAME_AS_BOOT(Lightning_SimpleTwoPoint, Lightning_SimpleTwoPoint);
SAME_AS_BOOT(func_004FC3B0, func_0044E1C0);
SHARED(func_004FC3C0, func_004CAC28);
SAME_AS_BOOT(FXS_DrawFrozen, FXS_DrawFrozen);
SAME_AS_BOOT(ShadowVolume_Ice, ShadowVolume_Ice);
SAME_AS_BOOT(ShadowVolume_Electric, ShadowVolume_Electric);
SAME_AS_BOOT(ShadowVolume_Fire, ShadowVolume_Fire);
SHARED(func_004FDC78, func_004CC4E0);
SHARED(func_004FDE38, func_004CC6A0);
SHARED(func_004FE110, func_004CC978);
SHARED(func_004FE4E8, func_01_00552B30);
SAME_AS_BOOT(func_004FE750, CalcCycleFade);
SHARED(DrawShell__16FXUtilsInterfaceR4mtx415FX_TEXTURE_ENUMfii15FX_BlendModes_e, DrawShell__16FXUtilsInterfaceR4mtx415FX_TEXTURE_ENUMfii15FX_BlendModes_e);
SAME_AS_BOOT(func_004FECB8, DrawShellEdgeFaded);
SHARED(func_004FF590, func_004CDB98);
SHARED(func_00500830, func_004CEE38);
SHARED(func_00500B28, func_004CF130);
SHARED(func_00500E30, func_004CF438);
