// Level image mp, .text piece game/mobyproc at 0x004fdc30 (0x2a58 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. The build links
// boot's compiled function, or the split's assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

SAME_AS_BOOT(SetMobyLights, SetMobyLights);
SAME_AS_BOOT(SetMobyAmbientLights, SetMobyAmbientLights);
SAME_AS_BOOT(GetMobyAmbientLights, GetMobyAmbientLights);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/mobyproc", func_004FDC90);
SAME_AS_BOOT(AllocMobyVar, AllocMobyVar);
SAME_AS_BOOT(FreeMobyVar, FreeMobyVar);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/mobyproc", func_004FDF48);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/mobyproc", func_004FE1A8);
SAME_AS_BOOT(FreeMobyGridLists, FreeMobyGridLists);
SAME_AS_BOOT(AllocMobyGridLists, AllocMobyGridLists);
SAME_AS_BOOT(UpdateMobyGrids, UpdateMobyGrids);
SAME_AS_BOOT(PostUpdateMoby, PostUpdateMoby);
SAME_AS_BOOT(PostUpdateMobyBsphere, PostUpdateMobyBsphere);
SAME_AS_BOOT(BuildMobyTextureDma, BuildMobyTextureDma);
SAME_AS_BOOT(MobyAnimProc, MobyAnimProc);
SAME_AS_BOOT(MobyProc, MobyProc);
SAME_AS_BOOT(func_00500410, InitForCheats);
SAME_AS_BOOT(SetMobyLightCuboid, SetMobyLightCuboid);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/mobyproc", func_00500548);
SAME_AS_BOOT(func_00500658, MB_getReactVars);
