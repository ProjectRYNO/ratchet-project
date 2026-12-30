// Level image mp, .text piece game/mathfunc at 0x005b94a8 (0x588 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. The build links
// boot's compiled function, or the split's assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

SAME_AS_BOOT(NormalizeColumns, NormalizeColumns);
SAME_AS_BOOT(SetFromMat3, SetFromMat3);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/mathfunc", func_005B9790);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/mathfunc", func_005B9828);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/mathfunc", func_005B9838);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/mathfunc", func_005B9890);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/mathfunc", func_005B98F0);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/mathfunc", func_005B9948);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/mathfunc", func_005B99A8);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/mathfunc", func_005B99E8);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/mathfunc", func_005B99F0);
