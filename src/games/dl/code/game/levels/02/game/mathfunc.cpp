// Level image 02, .text piece game/mathfunc at 0x00601a28 (0x588 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. SHARED(name,
// shared_name) marks one that other level images have too: decompile it once, in
// code/game/levels/shared/. The build links the compiled function, or the split's
// assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

SAME_AS_BOOT(NormalizeColumns, NormalizeColumns);
SAME_AS_BOOT(SetFromMat3, SetFromMat3);
SHARED(func_00601D10, func_005B9790);
SHARED(func_00601DA8, func_005B9828);
SHARED(func_00601DB8, func_005B9838);
SHARED(func_00601E10, func_005B9890);
SHARED(func_00601E70, func_005B98F0);
SHARED(func_00601EC8, func_005B9948);
SHARED(func_00601F28, func_005B99A8);
SHARED(func_00601F68, func_005B99E8);
SHARED(func_00601F70, func_005B99F0);
