// Level image mp, .text piece game/projectgui/hud/hudmpnode at 0x00559e18 (0x13d0 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. SHARED(name,
// shared_name) marks one that other level images have too: decompile it once, in
// code/game/levels/shared/. The build links the compiled function, or the split's
// assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

SAME_AS_BOOT(GetHudMPNodeState, GetMenuSkinScreenState);
SAME_AS_BOOT(HudMPNode_Init, HudMPNode_Init);
SAME_AS_BOOT(HudMPNode_Show, HudBossHealth_Show);
SAME_AS_BOOT(HudMPNode_Hide, HudMPNode_Hide);
SAME_AS_BOOT(CommonInit___dupe2, CommonInit___dupe2);
SAME_AS_BOOT(CommonDeinit___dupe2, CommonDeinit___dupe2);
SAME_AS_BOOT(CommonUpdate___dupe2, CommonUpdate___dupe2);
SAME_AS_BOOT(HudMPNode_UpdateValues, HudMPNode_UpdateValues);
SAME_AS_BOOT(HudMPNode_UpdateDeltas, HudMPNode_UpdateDeltas);
SAME_AS_BOOT(HudMPNode_GetOrderedTeams, HudMPNode_GetOrderedTeams);
SAME_AS_BOOT(HudMPNode_UpdateWidgets, HudMPNode_UpdateWidgets);
SAME_AS_BOOT(HudMPNode_UpdatePulse, HudMPNode_UpdatePulse);
SAME_AS_BOOT(HudMPNode_UpdateNodeCount, HudMPNode_UpdateNodeCount);
SAME_AS_BOOT(HudMPNode_UpdateNumNodesFull, HudMPNode_UpdateNumNodesFull);
SAME_AS_BOOT(HudMPNode_UpdateNumNodesSplit, HudMPNode_UpdateNumNodesSplit);
SAME_AS_BOOT(HudMPNode_CreateCommonWidgets, HudMPNode_CreateCommonWidgets);
SAME_AS_BOOT(HudMPNode_ClearCommonWidgets, BoltHud_ClearWidgets);
SAME_AS_BOOT(func_0055AE88, HudMPNode_SetNodeCount);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/projectgui/hud/hudmpnode", func_0055AEB0);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/projectgui/hud/hudmpnode", func_0055AF40);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/projectgui/hud/hudmpnode", func_0055AFF8);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/projectgui/hud/hudmpnode", func_0055B098);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/projectgui/hud/hudmpnode", func_0055B130);
SAME_AS_BOOT(func_0055B1E0, func_004AE038);
