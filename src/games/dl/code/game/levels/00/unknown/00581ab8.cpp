// Level image 00, .text piece unknown/00581ab8 at 0x00581ab8 (0x118 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. SHARED(name,
// shared_name) marks one that other level images have too: decompile it once, in
// code/game/levels/shared/. The build links the compiled function, or the split's
// assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

SAME_AS_BOOT(func_00581AB8, M8454_UpdateShotTargeting);
INCLUDE_ASM("build/levels/00/asm/nonmatchings/unknown/00581ab8", func_00581B68);
