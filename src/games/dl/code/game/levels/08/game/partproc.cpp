// Level image 08, .text piece game/partproc at 0x00571a68 (0x1a48 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. SHARED(name,
// shared_name) marks one that other level images have too: decompile it once, in
// code/game/levels/shared/. The build links the compiled function, or the split's
// assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

SHARED(CreatePart, CreatePart);
SHARED(func_00571A84, func_00528394);
SAME_AS_BOOT(DeletePart, DeletePart);
SHARED(func_00571CC8, func_005285D8);
SHARED(func_00571DC0, func_005286D0);
SAME_AS_BOOT(UpdateParts, UpdateParts);
SAME_AS_BOOT(PartProc, PartProc);
SAME_AS_BOOT(func_00572A80, _part_load_tex);
SHARED(func_00572B20, func_00529430);
SHARED(func_005731D8, func_00529AE8);
SHARED(func_00573410, func_00529D20);
