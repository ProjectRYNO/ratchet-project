// Level image mp, .text piece unknown/005985d8 at 0x005985d8 (0x680 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. The build links
// boot's compiled function, or the split's assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

SAME_AS_BOOT(ResetGameCounters__Fv, ResetGameCounters);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/unknown/005985d8", UpdateGameCounters__Fv);
SAME_AS_BOOT(ProcessDebugMode__Fv, GetCurrentFrameRate);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/unknown/005985d8", UpdateModeNormal__Fv);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/unknown/005985d8", UpdateModeGadgetPuzzle__Fv);
