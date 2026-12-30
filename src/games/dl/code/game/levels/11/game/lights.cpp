// Level image 11, .text piece game/lights at 0x005200d0 (0x768 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. SHARED(name,
// shared_name) marks one that other level images have too: decompile it once, in
// code/game/levels/shared/. The build links the compiled function, or the split's
// assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

SAME_AS_BOOT(CreatePointLight, CreatePointLight);
SAME_AS_BOOT(DeletePointLight, DeletePointLight);
SHARED(func_00520248, func_004E6310);
SHARED(func_00520410, func_004E64D8);
INCLUDE_ASM("build/levels/11/asm/nonmatchings/game/lights", func_005205E0);
SAME_AS_BOOT(func_00520610, DetachPointLight);
SHARED(func_00520780, func_004E6848);
SHARED(func_00520800, func_004E68C8);
