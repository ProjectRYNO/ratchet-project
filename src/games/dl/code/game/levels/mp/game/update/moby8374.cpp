// Level image mp, .text piece game/update/moby8374 at 0x00450380 (0xcf8 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. SHARED(name,
// shared_name) marks one that other level images have too: decompile it once, in
// code/game/levels/shared/. The build links the compiled function, or the split's
// assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

SAME_AS_BOOT(SpawnMoby_8374, SpawnMoby_8374);
SHARED(func_004505D0, func_004505D0);
SHARED(func_004505D8, func_004505D8);
SHARED(func_00450878, func_00450878);
SAME_AS_BOOT(func_004508C8, FontGetClampScale);
SHARED(func_004508D0, func_004508D0);
SHARED(func_00450910, func_00450910);
SHARED(func_00450948, func_00450948);
SHARED(func_00450998, func_00450998);
SHARED(func_00450A10, func_00450A10);
SHARED(func_00450A58, func_00450A58);
SHARED(func_00450B40, func_00450B40);
SHARED(func_00450C98, func_00450C98);
SHARED(UpdateMoby_8374__FP12MobyInstance, UpdateMoby_8374__FP12MobyInstance);
