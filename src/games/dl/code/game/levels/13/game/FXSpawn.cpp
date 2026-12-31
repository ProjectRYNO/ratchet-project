// Level image 13, .text piece game/FXSpawn at 0x00515d48 (0x5890 bytes).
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
SHARED(func_00515DD0, func_004CAA50);
SHARED(func_00515E40, func_004CAAC0);
SAME_AS_BOOT(func_00515ED0, func_0043D930);
SAME_AS_BOOT(Lightning_SimpleTwoPoint, Lightning_SimpleTwoPoint);
SAME_AS_BOOT(func_00515F98, func_0044E1C0);
SHARED(func_00515FA8, func_004CAC28);
SAME_AS_BOOT(FXS_DrawFrozen, FXS_DrawFrozen);
SAME_AS_BOOT(ShadowVolume_Ice, ShadowVolume_Ice);
SAME_AS_BOOT(ShadowVolume_Electric, ShadowVolume_Electric);
SAME_AS_BOOT(ShadowVolume_Fire, ShadowVolume_Fire);
SHARED(func_00517860, func_004CC4E0);
SHARED(func_00517A20, func_004CC6A0);
SHARED(func_00517CF8, func_004CC978);
SHARED(func_005180D0, func_01_00552B30);
SAME_AS_BOOT(func_00518338, CalcCycleFade);
SHARED(DrawShell__16FXUtilsInterfaceR4mtx415FX_TEXTURE_ENUMfii15FX_BlendModes_e, DrawShell__16FXUtilsInterfaceR4mtx415FX_TEXTURE_ENUMfii15FX_BlendModes_e);
SAME_AS_BOOT(func_005188A0, DrawShellEdgeFaded);
SHARED(func_00519178, func_004CDB98);
SHARED(func_0051A418, func_004CEE38);
SHARED(func_0051A710, func_004CF130);
SHARED(func_0051AA18, func_004CF438);
