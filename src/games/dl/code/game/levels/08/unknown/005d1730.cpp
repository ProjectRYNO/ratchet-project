// Level image 08, .text piece unknown/005d1730 at 0x005d1730 (0x580 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. SHARED(name,
// shared_name) marks one that other level images have too: decompile it once, in
// code/game/levels/shared/. The build links the compiled function, or the split's
// assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

SHARED(func_005D1730, func_00587118);
SHARED(func_005D1770, func_00587158);
SHARED(func_005D1B98, func_00587580);
SHARED(func_005D1BD8, func_005875C0);
SAME_AS_BOOT(func_005D1C90, Credit_SequenceTrigger);
