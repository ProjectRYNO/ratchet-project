// Level image 05, .text piece game/projectgui/hud/hudbosshealth at 0x005ccaf8 (0x818 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. SHARED(name,
// shared_name) marks one that other level images have too: decompile it once, in
// code/game/levels/shared/. The build links the compiled function, or the split's
// assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

SAME_AS_BOOT(HudBossHealth_Init, HudBossHealth_Init);
SAME_AS_BOOT(HudBossHealth_Show, HudBossHealth_Show);
SAME_AS_BOOT(HudBossHealth_Hide, HudBossHealth_Hide);
SAME_AS_BOOT(Init___dupe12, Init___dupe12);
SAME_AS_BOOT(Deinit___dupe11, Deinit___dupe11);
SAME_AS_BOOT(Update___dupe73, Update___dupe73);
SAME_AS_BOOT(HudBoss_UpdateDeltas, HudBoss_UpdateDeltas);
SAME_AS_BOOT(HudBoss_UpdateWidgets, HudBoss_UpdateWidgets);
SAME_AS_BOOT(HudBoss_UpdatePulse, HudBoss_UpdatePulse);
SAME_AS_BOOT(HudBoss_UpdateFancy, InitForCheats);
SHARED(func_005CD190, func_01_005F6C60);
SAME_AS_BOOT(func_005CD1C8, InitForCheats);
SHARED(func_005CD1D0, func_01_005F6C98);
SAME_AS_BOOT(HudBoss_CreateWidgets, HudBoss_CreateWidgets);
SAME_AS_BOOT(HudBoss_ClearWidgets, HudBoss_ClearWidgets);
SAME_AS_BOOT(func_005CD308, func_004AE038);
