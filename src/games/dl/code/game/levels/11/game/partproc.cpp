// Level image 11, .text piece game/partproc at 0x00569680 (0x1a48 bytes).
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
SHARED(func_0056969C, func_00528394);
SAME_AS_BOOT(DeletePart, DeletePart);
SHARED(func_005698E0, func_005285D8);
SHARED(func_005699D8, func_005286D0);
SAME_AS_BOOT(UpdateParts, UpdateParts);
SAME_AS_BOOT(PartProc, PartProc);
SAME_AS_BOOT(func_0056A698, _part_load_tex);
SHARED(func_0056A738, func_00529430);
SHARED(func_0056ADF0, func_00529AE8);
SHARED(func_0056B028, func_00529D20);
