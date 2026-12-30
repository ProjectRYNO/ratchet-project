// Level image 15, .text piece game/mode at 0x00578108 (0x3a8 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. SHARED(name,
// shared_name) marks one that other level images have too: decompile it once, in
// code/game/levels/shared/. The build links the compiled function, or the split's
// assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

SAME_AS_BOOT(RefreshPauseModeCoolDown, SetPmMemory);
SHARED(UpdatePauseModeCoolDownTimer__Fv, UpdatePauseModeCoolDownTimer__Fv);
SAME_AS_BOOT(SetModeChangeRequestDelay, SetPmMemory);
SAME_AS_BOOT(IsThisGameModePending, IsThisGameModePending);
SAME_AS_BOOT(mode_requestChange, mode_requestChange);
SAME_AS_BOOT(mode_pop, mode_pop);
SAME_AS_BOOT(mode_peek, mode_peek);
SHARED(func_00578488, func_005153A8);
