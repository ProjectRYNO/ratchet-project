// Level image mp, .text piece game/partproc at 0x00528378 (0x1a48 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. The build links
// boot's compiled function, or the split's assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/partproc", CreatePart);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/partproc", func_00528394);
SAME_AS_BOOT(DeletePart, DeletePart);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/partproc", func_005285D8);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/partproc", func_005286D0);
SAME_AS_BOOT(UpdateParts, UpdateParts);
SAME_AS_BOOT(PartProc, PartProc);
SAME_AS_BOOT(func_00529390, _part_load_tex);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/partproc", func_00529430);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/partproc", func_00529AE8);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/partproc", func_00529D20);
