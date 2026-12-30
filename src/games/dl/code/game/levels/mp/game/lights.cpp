// Level image mp, .text piece game/lights at 0x004e6198 (0x768 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. The build links
// boot's compiled function, or the split's assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

SAME_AS_BOOT(CreatePointLight, CreatePointLight);
SAME_AS_BOOT(DeletePointLight, DeletePointLight);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/lights", func_004E6310);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/lights", func_004E64D8);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/lights", func_004E66A8);
SAME_AS_BOOT(func_004E66D8, DetachPointLight);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/lights", func_004E6848);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/lights", func_004E68C8);
