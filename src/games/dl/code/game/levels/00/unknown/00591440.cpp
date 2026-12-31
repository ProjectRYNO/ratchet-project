// Level image 00, .text piece unknown/00591440 at 0x00591440 (0x2b90 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. SHARED(name,
// shared_name) marks one that other level images have too: decompile it once, in
// code/game/levels/shared/. The build links the compiled function, or the split's
// assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

SHARED(func_00591440, func_004A4D70);
SHARED(func_00591608, func_004A4F38);
SAME_AS_BOOT(func_00591B88, func_0044D930);
SHARED(sndvtbl_Update_2, sndvtbl_Update_2);
SHARED(func_00591DE0, func_004A5710);
SHARED(func_00592008, func_004A5938);
SHARED(func_00592378, func_004A5CA8);
SHARED(func_00592458, func_004A5D88);
SHARED(func_00592560, func_004A5E90);
SHARED(func_00592900, func_004A6230);
SHARED(func_005929A8, func_004A62D8);
SHARED(func_00592E60, func_004A6790);
SHARED(func_005936C0, func_004A6FF0);
SHARED(func_00593870, func_004A71A0);
INCLUDE_ASM("build/levels/00/asm/nonmatchings/unknown/00591440", func_00593EB0);
SHARED(func_00593EC8, func_004A7808);
