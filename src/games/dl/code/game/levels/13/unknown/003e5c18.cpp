// Level image 13, .text piece unknown/003e5c18 at 0x003e5c18 (0x1268 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. SHARED(name,
// shared_name) marks one that other level images have too: decompile it once, in
// code/game/levels/shared/. The build links the compiled function, or the split's
// assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

SHARED(UpdateMoby_639__FP12MobyInstance, UpdateMoby_639__FP12MobyInstance);
SAME_AS_BOOT(func_003E6868, Spawn_Moby6736);
SHARED(UpdateMoby_6736__FP12MobyInstance, UpdateMoby_6736__FP12MobyInstance);
