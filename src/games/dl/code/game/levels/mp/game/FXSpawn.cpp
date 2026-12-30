// Level image mp, .text piece game/FXSpawn at 0x004ca9c8 (0x5630 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. The build links
// boot's compiled function, or the split's assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

SAME_AS_BOOT(Teleport_VehiclePlayer, Teleport_VehiclePlayer);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/FXSpawn", func_004CAA50);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/FXSpawn", func_004CAAC0);
SAME_AS_BOOT(func_004CAB50, func_0043D930);
SAME_AS_BOOT(Lightning_SimpleTwoPoint, Lightning_SimpleTwoPoint);
SAME_AS_BOOT(func_004CAC18, func_0044E1C0);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/FXSpawn", func_004CAC28);
SAME_AS_BOOT(FXS_DrawFrozen, FXS_DrawFrozen);
SAME_AS_BOOT(ShadowVolume_Ice, ShadowVolume_Ice);
SAME_AS_BOOT(ShadowVolume_Electric, ShadowVolume_Electric);
SAME_AS_BOOT(ShadowVolume_Fire, ShadowVolume_Fire);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/FXSpawn", func_004CC4E0);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/FXSpawn", func_004CC6A0);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/FXSpawn", func_004CC978);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/FXSpawn", func_004CCD50);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/FXSpawn", DrawShell__16FXUtilsInterfaceR4mtx415FX_TEXTURE_ENUMfii15FX_BlendModes_e);
SAME_AS_BOOT(func_004CD2C0, DrawShellEdgeFaded);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/FXSpawn", func_004CDB98);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/FXSpawn", func_004CEE38);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/FXSpawn", func_004CF130);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/FXSpawn", func_004CF438);
