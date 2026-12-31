// Level image 13, .text piece unknown/005f41b8 at 0x005f41b8 (0x680 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. SHARED(name,
// shared_name) marks one that other level images have too: decompile it once, in
// code/game/levels/shared/. The build links the compiled function, or the split's
// assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

SAME_AS_BOOT(ResetGameCounters__Fv, ResetGameCounters);
SHARED(UpdateGameCounters__Fv, UpdateGameCounters__Fv);
SAME_AS_BOOT(func_005F4288, GetCurrentFrameRate);
SHARED(UpdateModeNormal__Fv, UpdateModeNormal__Fv);
SHARED(UpdateModeGadgetPuzzle__Fv, UpdateModeGadgetPuzzle__Fv);
