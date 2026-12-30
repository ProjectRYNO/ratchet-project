// Level image 01, .text piece game/projectgui/hud/hudhealth at 0x005e68c8 (0x1420 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. SHARED(name,
// shared_name) marks one that other level images have too: decompile it once, in
// code/game/levels/shared/. The build links the compiled function, or the split's
// assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

SAME_AS_BOOT(GetHealthHudState, GetMenuState);
SAME_AS_BOOT(HudHealth_Init, HudHealth_Init);
SAME_AS_BOOT(HudHealth_Show, GuiHud_Start);
SAME_AS_BOOT(HudHealth_Hide, HudBolt_Hide);
SAME_AS_BOOT(Init___dupe5, Init___dupe5);
SAME_AS_BOOT(Deinit___dupe5, Deinit___dupe5);
SAME_AS_BOOT(Update___dupe67, Update___dupe67);
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/projectgui/hud/hudhealth", func_005E6C68);
SAME_AS_BOOT(HealthHud_UpdateOpen, HealthHud_UpdateOpen);
SAME_AS_BOOT(HealthHud_UpdateValues, HealthHud_UpdateValues);
SAME_AS_BOOT(HealthHud_UpdateDeltas, HealthHud_UpdateDeltas);
SAME_AS_BOOT(HealthHud_UpdateWidgets, HealthHud_UpdateWidgets);
SAME_AS_BOOT(HealthHud_UpdatePulse, HealthHud_UpdatePulse);
SAME_AS_BOOT(HealthHud_CreateWidgets, HealthHud_CreateWidgets);
SAME_AS_BOOT(HealthHud_ClearWidgets, HealthHud_ClearWidgets);
SAME_AS_BOOT(func_005E7CD8, func_004AF730);
