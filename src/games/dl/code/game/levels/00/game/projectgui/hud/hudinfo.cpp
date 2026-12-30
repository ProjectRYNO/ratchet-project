// Level image 00, .text piece game/projectgui/hud/hudinfo at 0x0062a8c8 (0x25e8 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. SHARED(name,
// shared_name) marks one that other level images have too: decompile it once, in
// code/game/levels/shared/. The build links the compiled function, or the split's
// assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

SAME_AS_BOOT(GetHudInfoState, GetMenuSkinScreenState);
SAME_AS_BOOT(MasterInit, MasterInit);
SAME_AS_BOOT(MasterDeinit, MasterDeinit);
SAME_AS_BOOT(MasterUpdate, MasterUpdate);
SAME_AS_BOOT(HudInfo_UpdateTicker, HudInfo_UpdateTicker);
SAME_AS_BOOT(HudInfo_UpdateWarning, HudInfo_UpdateWarning);
SAME_AS_BOOT(HudMPInfo_PrintSpecialKill, HudMPInfo_PrintSpecialKill);
SAME_AS_BOOT(HudInfo_UpdateSpecialKill, HudInfo_UpdateSpecialKill);
SAME_AS_BOOT(GetHudInfoState___dupe2, GetMenuState);
SAME_AS_BOOT(PlayerInit, PlayerInit);
SAME_AS_BOOT(PlayerDeinit, PlayerDeinit);
SAME_AS_BOOT(PlayerUpdate, PlayerUpdate);
SAME_AS_BOOT(HudInfo_UpdatePrompt, HudInfo_UpdatePrompt);
SAME_AS_BOOT(HudInfo_UpdatePickup, HudInfo_UpdatePickup);
SAME_AS_BOOT(HudInfo_UpdateTimer, HudInfo_UpdateTimer);
SAME_AS_BOOT(HudInfo_UpdateScore, HudInfo_UpdateScore);
SAME_AS_BOOT(HudInfo_UpdatePlayerTicker, HudInfo_UpdatePlayerTicker);
SAME_AS_BOOT(HudInfo_Init, HudInfo_Init);
SAME_AS_BOOT(HudInfo_Show, HudInfo_Show);
SAME_AS_BOOT(HudInfo_Hide, HudInfo_Hide);
SAME_AS_BOOT(HudInfo_Show___dupe2, HudInfo_Show___dupe2);
SAME_AS_BOOT(func_0062C8F0, HudInfo_Hide___dupe2);
SHARED(func_0062C970, func_0054E668);
SAME_AS_BOOT(HudInfo_PrintPrompt, HudInfo_PrintPrompt);
SAME_AS_BOOT(HudInfo_PrintTimer, HudInfo_PrintTimer);
SAME_AS_BOOT(func_0062CE88, func_0044F930);
SAME_AS_BOOT(HudInfo_SetPromptLerp, HudInfo_SetPromptLerp);
