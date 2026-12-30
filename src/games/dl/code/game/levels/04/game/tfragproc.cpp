// Level image 04, .text piece game/tfragproc at 0x005d8828 (0x1d28 bytes).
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
SHARED(func_005DA0A8, func_005925B8);
SAME_AS_BOOT(func_005DA230, TfragDetachPointLight);
SHARED(func_005DA338, func_00592848);
SHARED(func_005DA368, func_00592878);
SHARED(func_005DA428, func_00592938);
SHARED(func_005DA500, func_00592A10);
SAME_AS_BOOT(func_005DA548, func_0044D930);
