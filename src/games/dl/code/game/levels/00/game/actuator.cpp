// Level image 00, .text piece game/actuator at 0x00599928 (0x8a8 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. SHARED(name,
// shared_name) marks one that other level images have too: decompile it once, in
// code/game/levels/shared/. The build links the compiled function, or the split's
// assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

SAME_AS_BOOT(actuator_dbgplaywave, actuator_dbgplaywave);
SAME_AS_BOOT(actuator_dbgstopwave, actuator_dbgstopwave);
SAME_AS_BOOT(func_005999C8, func_00438D30);
SHARED(actuator_Init__Fv, actuator_Init__Fv);
SAME_AS_BOOT(actuator_SetWave, actuator_SetWave);
SAME_AS_BOOT(actuator_killWave, actuator_killWave);
SAME_AS_BOOT(func_00599CA8, actuator_CalcPower);
SHARED(func_0059A0B0, func_004ADA50);
SAME_AS_BOOT(func_0059A1C0, func_004393C0);
