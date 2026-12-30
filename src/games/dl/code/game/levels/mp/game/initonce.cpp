// Level image mp, .text piece game/initonce at 0x004e5c18 (0x580 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. The build links
// boot's compiled function, or the split's assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

SAME_AS_BOOT(InitMemSlots, InitMemSlots);
SAME_AS_BOOT(func_004E5F10, func_00438C80);
SAME_AS_BOOT(InitNoNetHeap, InitNoNetHeap);
SAME_AS_BOOT(DeinitNoNetHeap, DeinitNoNetHeap);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/initonce", func_004E5FB0);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/initonce", func_004E6040);
