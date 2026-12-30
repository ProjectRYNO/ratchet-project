// Level image 11, .text piece unknown/0065e7a8 at 0x0065e7a8 (0x120 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. SHARED(name,
// shared_name) marks one that other level images have too: decompile it once, in
// code/game/levels/shared/. The build links the compiled function, or the split's
// assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

SAME_AS_BOOT(func_0065E7A8, GetCurrentFrameRate);
SAME_AS_BOOT(func_0065E7B0, InitForCheats);
SAME_AS_BOOT(func_0065E7B8, InitForCheats);
SAME_AS_BOOT(func_0065E7C0, GetCurrentFrameRate);
SHARED(func_0065E7C8, SetupNetMoby__9GuberMobyP12MobyInstanceib);
SHARED(func_0065E820, CreateFromPlaced__9GuberMobyP12MobyInstanceib);
