// Level image mp, .text piece game/actuator at 0x004ad290 (0x8e0 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. The build links
// boot's compiled function, or the split's assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

SAME_AS_BOOT(actuator_dbgplaywave, actuator_dbgplaywave);
SAME_AS_BOOT(actuator_dbgstopwave, actuator_dbgstopwave);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/actuator", actuator_isActuatorValid__FiP3PAD);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/actuator", actuator_Init__Fv);
SAME_AS_BOOT(actuator_SetWave, actuator_SetWave);
SAME_AS_BOOT(actuator_killWave, actuator_killWave);
SAME_AS_BOOT(func_004AD648, actuator_CalcPower);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/actuator", func_004ADA50);
SAME_AS_BOOT(func_004ADB60, func_004393C0);
