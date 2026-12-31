// Level image 11, .text piece unknown/005c90c8 at 0x005c90c8 (0x580 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. SHARED(name,
// shared_name) marks one that other level images have too: decompile it once, in
// code/game/levels/shared/. The build links the compiled function, or the split's
// assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

SHARED(func_005C90C8, func_00587118);
SHARED(func_005C9108, func_00587158);
SHARED(func_005C9530, func_00587580);
SHARED(func_005C9570, func_005875C0);
SAME_AS_BOOT(func_005C9628, Credit_SequenceTrigger);
