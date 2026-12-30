// Level image 02, .text piece unknown/00663ca8 at 0x00663ca8 (0x120 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. SHARED(name,
// shared_name) marks one that other level images have too: decompile it once, in
// code/game/levels/shared/. The build links the compiled function, or the split's
// assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

SAME_AS_BOOT(func_00663CA8, GetCurrentFrameRate);
SAME_AS_BOOT(func_00663CB0, InitForCheats);
SAME_AS_BOOT(func_00663CB8, InitForCheats);
SAME_AS_BOOT(func_00663CC0, GetCurrentFrameRate);
SHARED(func_00663CC8, SetupNetMoby__9GuberMobyP12MobyInstanceib);
SHARED(func_00663D20, CreateFromPlaced__9GuberMobyP12MobyInstanceib);
