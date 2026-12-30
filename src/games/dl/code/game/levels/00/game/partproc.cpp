// Level image 00, .text piece game/partproc at 0x00607800 (0x1a48 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. SHARED(name,
// shared_name) marks one that other level images have too: decompile it once, in
// code/game/levels/shared/. The build links the compiled function, or the split's
// assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

SAME_AS_BOOT(CreatePart, CreatePart);
SAME_AS_BOOT(DeletePart, DeletePart);
SHARED(func_00607A60, func_005285D8);
SHARED(func_00607B58, func_005286D0);
SAME_AS_BOOT(UpdateParts, UpdateParts);
SAME_AS_BOOT(PartProc, PartProc);
SAME_AS_BOOT(func_00608818, _part_load_tex);
SHARED(func_006088B8, func_00529430);
SHARED(func_00608F70, func_00529AE8);
SHARED(func_006091A8, func_00529D20);
