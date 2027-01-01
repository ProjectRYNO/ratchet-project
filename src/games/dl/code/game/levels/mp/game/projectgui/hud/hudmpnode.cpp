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

#include "levels/include/projectgui/hud/hudmpnode.h"

extern "C" int sprintf(char *, const char *, ...);
extern const char D_21F050[] __asm__("D_21F050");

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
GAME_SECTION(func_0055AEB0) void HudMPNode_SetTeamNodes(int iTeam, int iCount)
{
	MPTeamData_s *pTeam[2];

	HudMPNode_GetOrderedTeams(&pTeam[0], &pTeam[1]);
	if (pTeam[0]->iTeam == iTeam) {
		iTeam = 0;
	} else if (pTeam[1]->iTeam == iTeam) {
		iTeam = 1;
	}
	if (HudMPNode_TeamData[iTeam].iNodes != iCount) {
		HudMPNode_TeamData[iTeam].iNodes = iCount;
		HudMPNode_CommonData.bUpdate = 1;
	}
}

GAME_SECTION(func_0055AF40) void HudMPNode_SelectTeamUpgrade(int iTeam, int iSlot, int iIcon)
{
	MPTeamData_s *pTeam[2];

	HudMPNode_GetOrderedTeams(&pTeam[0], &pTeam[1]);
	if (pTeam[0]->iTeam == iTeam) {
		iTeam = 0;
	} else if (pTeam[1]->iTeam == iTeam) {
		iTeam = 1;
	}
	HudMPNode_CommonData.bUpdate = 1;
	HudMPNode_TeamData[iTeam].iInProgress = iSlot;
	HudMPNode_TeamData[iTeam].iNew = -1;
	HudMPNode_TeamData[iTeam].vUpgrades[iSlot] = iIcon;
	HudMPNode_TeamData[iTeam].fPulse = 0;
}

GAME_SECTION(func_0055AFF8) void HudMPNode_ActivateTeamUpgrade(int iTeam, int iSlot)
{
	MPTeamData_s *pTeam[2];

	HudMPNode_GetOrderedTeams(&pTeam[0], &pTeam[1]);
	if (pTeam[0]->iTeam == iTeam) {
		iTeam = 0;
	} else if (pTeam[1]->iTeam == iTeam) {
		iTeam = 1;
	}
	HudMPNode_CommonData.bUpdate = 1;
	HudMPNode_TeamData[iTeam].iInProgress = -1;
	HudMPNode_TeamData[iTeam].iNew = iSlot;
	HudMPNode_TeamData[iTeam].fPulse = 1.0f;
}

GAME_SECTION(func_0055B098) void HudMPNode_CancelTeamUpgrade(int iTeam)
{
	MPTeamData_s *pTeam[2];

	HudMPNode_GetOrderedTeams(&pTeam[0], &pTeam[1]);
	if (pTeam[0]->iTeam == iTeam) {
		iTeam = 0;
	} else if (pTeam[1]->iTeam == iTeam) {
		iTeam = 1;
	}
	HudMPNode_TeamData[iTeam].vUpgrades[HudMPNode_TeamData[iTeam].iInProgress] = 0;
	HudMPNode_TeamData[iTeam].iInProgress = -1;
	HudMPNode_CommonData.bUpdate = 1;
}


GAME_SECTION(func_0055B130) void HudMPNode_SetTeamTimer(int iTeam, float fSeconds)
{
	MPTeamData_s *pTeam[2];
	int iTimer;

	HudMPNode_GetOrderedTeams(&pTeam[0], &pTeam[1]);
	if (pTeam[0]->iTeam == iTeam) {
		iTeam = 0;
	} else if (pTeam[1]->iTeam == iTeam) {
		iTeam = 1;
	}
	iTimer = (int)fSeconds;
	if (iTimer != HudMPNode_TeamData[iTeam].iTimer) {
		HudMPNode_TeamData[iTeam].iTimer = iTimer;
		if (iTimer == 0) {
			HudMPNode_TeamData[iTeam].zTimer[0] = 0;
		} else {
			sprintf(HudMPNode_TeamData[iTeam].zTimer, D_21F050, iTimer);
		}
	}
}

SAME_AS_BOOT(func_0055B1E0, func_004AE038);
