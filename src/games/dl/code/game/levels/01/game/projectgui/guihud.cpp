// Level image 01, .text piece game/projectgui/guihud at 0x005da6e0 (0xb10 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. SHARED(name,
// shared_name) marks one that other level images have too: decompile it once, in
// code/game/levels/shared/. The build links the compiled function, or the split's
// assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

SAME_AS_BOOT(GetHudEnterState, GetHudEnterState);
SAME_AS_BOOT(GetHudState, GetHudState);
SAME_AS_BOOT(GetHudExitState, GetHudExitState);
SAME_AS_BOOT(GuiHud_SetGamePanels, GuiHud_SetGamePanels);
SAME_AS_BOOT(GuiHud_Init, GuiHud_Init);
SAME_AS_BOOT(GuiHud_Start, GuiHud_Start);
SAME_AS_BOOT(GuiHud_Stop, GuiHud_Stop);
SAME_AS_BOOT(Init, Init);
SAME_AS_BOOT(Enter, Enter);
SAME_AS_BOOT(GuiHud_CanEnterMenu, GuiHud_CanEnterMenu);
SAME_AS_BOOT(GuiHud_WantsToEnterMenu, GuiHud_WantsToEnterMenu);
SAME_AS_BOOT(Update___dupe56, Update___dupe56);
SAME_AS_BOOT(Exit___dupe2, Exit___dupe2);
SAME_AS_BOOT(Deinit, InitForCheats);
SAME_AS_BOOT(GuiHud_SetPanelVisibility__Fiib, GuiHud_SetPanelVisibility);
SHARED(GuiHud_GetPanelVisibility__Fi, GuiHud_GetPanelVisibility__Fi);
SAME_AS_BOOT(GuiHud_PanelClosed, GuiHud_PanelClosed);
SAME_AS_BOOT(GuiHud_Lerp, GuiHud_Lerp);
SHARED(GuiHud_FinishTransition__Fv, GuiHud_FinishTransition__Fv);
SAME_AS_BOOT(GuiHud_ShowPlayer, GuiHud_ShowPlayer);
SAME_AS_BOOT(GuiHud_HidePlayer, GuiHud_HidePlayer);
SAME_AS_BOOT(func_005DB1E8, func_00438C80);
