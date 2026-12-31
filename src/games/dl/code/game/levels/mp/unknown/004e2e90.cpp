// Level image mp, .text piece unknown/004e2e90 at 0x004e2e90 (0xf0 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. SHARED(name,
// shared_name) marks one that other level images have too: decompile it once, in
// code/game/levels/shared/. The build links the compiled function, or the split's
// assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

SHARED(func_004E2E90, func_004E2E90);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/unknown/004e2e90", func_004E2F48);
