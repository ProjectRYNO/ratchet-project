// Level image 02, .text piece game/mobyproc at 0x0053fb68 (0x2a58 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. SHARED(name,
// shared_name) marks one that other level images have too: decompile it once, in
// code/game/levels/shared/. The build links the compiled function, or the split's
// assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

SAME_AS_BOOT(SetMobyLights, SetMobyLights);
SAME_AS_BOOT(SetMobyAmbientLights, SetMobyAmbientLights);
SAME_AS_BOOT(GetMobyAmbientLights, GetMobyAmbientLights);
SHARED(func_0053FBC8, func_004FDC90);
SAME_AS_BOOT(AllocMobyVar, AllocMobyVar);
SAME_AS_BOOT(FreeMobyVar, FreeMobyVar);
SHARED(func_0053FE80, func_004FDF48);
SHARED(func_005400E0, func_004FE1A8);
SAME_AS_BOOT(FreeMobyGridLists, FreeMobyGridLists);
SAME_AS_BOOT(AllocMobyGridLists, AllocMobyGridLists);
SAME_AS_BOOT(UpdateMobyGrids, UpdateMobyGrids);
SAME_AS_BOOT(PostUpdateMoby, PostUpdateMoby);
SAME_AS_BOOT(PostUpdateMobyBsphere, PostUpdateMobyBsphere);
SAME_AS_BOOT(BuildMobyTextureDma, BuildMobyTextureDma);
SAME_AS_BOOT(MobyAnimProc, MobyAnimProc);
SAME_AS_BOOT(MobyProc, MobyProc);
SAME_AS_BOOT(func_00542348, InitForCheats);
SAME_AS_BOOT(SetMobyLightCuboid, SetMobyLightCuboid);
SHARED(func_00542480, func_00500548);
SAME_AS_BOOT(func_00542590, MB_getReactVars);
