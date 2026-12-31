// Level image 15, .text piece unknown/00681e98 at 0x00681e98 (0x120 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. SHARED(name,
// shared_name) marks one that other level images have too: decompile it once, in
// code/game/levels/shared/. The build links the compiled function, or the split's
// assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

SAME_AS_BOOT(func_00681E98, GetCurrentFrameRate);
SAME_AS_BOOT(func_00681EA0, InitForCheats);
SAME_AS_BOOT(func_00681EA8, InitForCheats);
SAME_AS_BOOT(func_00681EB0, GetCurrentFrameRate);
SHARED(func_00681EB8, SetupNetMoby__9GuberMobyP12MobyInstanceib);
SHARED(func_00681F10, CreateFromPlaced__9GuberMobyP12MobyInstanceib);
