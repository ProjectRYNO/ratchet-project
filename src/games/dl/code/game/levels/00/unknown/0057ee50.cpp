// Level image 00, .text piece unknown/0057ee50 at 0x0057ee50 (0x1080 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. SHARED(name,
// shared_name) marks one that other level images have too: decompile it once, in
// code/game/levels/shared/. The build links the compiled function, or the split's
// assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

INCLUDE_ASM("build/levels/00/asm/nonmatchings/unknown/0057ee50", func_0057EE50);
SAME_AS_BOOT(func_0057EE58, SpawnMoby_6295);
SAME_AS_BOOT(func_0057EFB0, SpawnMoby_6295s);
SAME_AS_BOOT(func_0057F258, SpawnMoby_8374);
SAME_AS_BOOT(func_0057F4A8, func_0041FD60);
SAME_AS_BOOT(func_0057F4C8, M9532_DamageSphere);
SAME_AS_BOOT(func_0057F5B0, M9532_Init);
SAME_AS_BOOT(func_0057F7E0, func_00438C80);
SAME_AS_BOOT(func_0057F7E8, SpawnMoby_9532);
INCLUDE_ASM("build/levels/00/asm/nonmatchings/unknown/0057ee50", func_0057FD68);
SAME_AS_BOOT(func_0057FDA8, SpawnMoby_9456);
INCLUDE_ASM("build/levels/00/asm/nonmatchings/unknown/0057ee50", func_0057FEB8);
