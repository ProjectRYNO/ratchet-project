// Level image 08, .text piece game/tfragproc at 0x005db6a0 (0x2070 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. SHARED(name,
// shared_name) marks one that other level images have too: decompile it once, in
// code/game/levels/shared/. The build links the compiled function, or the split's
// assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

SAME_AS_BOOT(TfragProc, TfragProc);
SAME_AS_BOOT(ComputeTfragTextureUsage, ComputeTfragTextureUsage);
SAME_AS_BOOT(BuildTfragTextureDma, BuildTfragTextureDma);
SAME_AS_BOOT(LightTfrags, LightTfrags);
SHARED(func_005DCF20, func_005925B8);
SAME_AS_BOOT(func_005DD0A8, TfragDetachPointLight);
SHARED(func_005DD1B0, func_00592848);
SHARED(func_005DD1E0, func_00592878);
SHARED(func_005DD2A0, func_00592938);
SHARED(func_005DD378, func_00592A10);
SHARED(func_005DD3C0, func_01_0062A428);
