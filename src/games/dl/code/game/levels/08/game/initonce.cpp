// Level image 08, .text piece game/initonce at 0x00527da8 (0x580 bytes).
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
SAME_AS_BOOT(func_005280A0, func_00438C80);
SAME_AS_BOOT(InitNoNetHeap, InitNoNetHeap);
SAME_AS_BOOT(DeinitNoNetHeap, DeinitNoNetHeap);
SHARED(func_00528140, func_004E5FB0);
SHARED(func_005281D0, func_004E6040);
