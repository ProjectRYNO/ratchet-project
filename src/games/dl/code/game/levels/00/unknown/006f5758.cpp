// Level image 00, .text piece unknown/006f5758 at 0x006f5758 (0x38 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. SHARED(name,
// shared_name) marks one that other level images have too: decompile it once, in
// code/game/levels/shared/. The build links the compiled function, or the split's
// assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

SAME_AS_BOOT(func_006F5758, GetCurrentFrameRate);
SAME_AS_BOOT(func_006F5760, InitForCheats);
SAME_AS_BOOT(func_006F5768, InitForCheats);
SAME_AS_BOOT(func_006F5770, GetCurrentFrameRate);
INCLUDE_ASM("build/levels/00/asm/nonmatchings/unknown/006f5758", func_006F5778);
