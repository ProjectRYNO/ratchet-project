// Level image mp, .text piece game/lights at 0x004e6198 (0x768 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. SHARED(name,
// shared_name) marks one that other level images have too: decompile it once, in
// code/game/levels/shared/. The build links the compiled function, or the split's
// assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

void DetachPointLight(int index) __asm__("func_004E66D8");
void func_004E64D8(int index) __asm__("func_004E64D8");

SAME_AS_BOOT(CreatePointLight, CreatePointLight);
SAME_AS_BOOT(DeletePointLight, DeletePointLight);
SHARED(func_004E6310, func_004E6310);
SHARED(func_004E64D8, func_004E64D8);
GAME_SECTION(func_004E66A8) void lightDetachAndFree(int index)
{
	DetachPointLight(index);
	func_004E64D8(index);
}

SAME_AS_BOOT(func_004E66D8, DetachPointLight);
SHARED(func_004E6848, func_004E6848);
SHARED(func_004E68C8, func_004E68C8);
