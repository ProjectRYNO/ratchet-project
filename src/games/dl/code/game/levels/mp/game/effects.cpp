// Level image mp, .text piece game/effects at 0x004d62d8 (0xab0 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. The build links
// boot's compiled function, or the split's assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

SAME_AS_BOOT(FX_DrawCamFacingPoly, FX_DrawCamFacingPoly);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/effects", func_004D6850);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/effects", func_004D6880);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/effects", func_004D6CA8);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/effects", func_004D6CC0);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/effects", func_004D6D10);
