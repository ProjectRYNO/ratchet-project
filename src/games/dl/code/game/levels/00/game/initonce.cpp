// Level image 00, .text piece game/initonce at 0x005cb9e8 (0x428 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. SHARED(name,
// shared_name) marks one that other level images have too: decompile it once, in
// code/game/levels/shared/. The build links the compiled function, or the split's
// assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

SAME_AS_BOOT(InitMemSlots, InitMemSlots);
SAME_AS_BOOT(func_005CBCE0, func_00438C80);
SAME_AS_BOOT(InitNoNetHeap, InitNoNetHeap);
SAME_AS_BOOT(DeinitNoNetHeap, DeinitNoNetHeap);
SHARED(func_005CBD80, func_004E5FB0);
