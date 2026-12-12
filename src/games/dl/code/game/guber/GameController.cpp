#include "common.h"
#include "game_section.h"
#include "GameController.h"
#include "Hero.h"
#include "../network/nw.h"
#include "../network/nwObjects.h"
#include "../hud.h"
#include "../mobyutil.h"
extern MobyInstance *MobyInstances;
extern MobyInstance *MobyInstanceEnd;
typedef struct nodeInterface {
	/* 0x00 */ void *unknown[7];
	/* 0x1c */ s32 (*lockDown)(MobyInstance *);
	/* 0x20 */ s32 (*isLockedDown)(MobyInstance *);
} nodeInterface_t;
void *MobyGetInterface(s32, s32, s32) __asm__("MobyGetInterface___dupe2");
s32 MB_rand(s32) __asm__("MB_rand");
void GUI_SetMPNodeCount(s32) __asm__("GUI_SetMPNodeCount");
void GB_UpdateNodeLockDown() __asm__("GB_UpdateNodeLockDown");


extern s32 *gNumLocalHeroes;
extern hudGlobals Hud;
extern char sDroppedPlayerMsg[10][48];
extern s32 sNumDroppedPlayerMsgs;
s32 g_CurrentFontName GAME_GP_DATA = 0;
void FontSet(s32) __asm__("FUN_00454350");
void FontPrintScaled(float, float, unsigned long, char *, s32, float) __asm__("FontPrintScaled");
u32 strlen(const char *) __asm__("strlen");
s32 GB_DisplayDroppedPlayerMsg(MobyInstance *) __asm__("GB_DisplayDroppedPlayerMsg");

struct NetTypeConnectionInfo;
extern Hero *g_Hero[10];
extern playerHillTime_t g_PlayerHillTimeList[10];
bool IsPlayerLinkHealthy(Hero *) __asm__("IsPlayerLinkHealthy");
void GB_UpdatePlayerHillReward(s32) __asm__("GB_UpdatePlayerHillReward");
bool GB_VehicleIsHeroInDeadVehicle(Hero *) __asm__("GB_VehicleIsHeroInDeadVehicle");
void IncHitPoints(Hero *, float) __asm__("IncHitPoints");
s16 GetGadgetMaxAmmo(GadgetBox *, s32) __asm__("GetGadgetMaxAmmo");
s32 GadgetAmmoAdd(GadgetBox *, s32, s32) __asm__("GadgetAmmoAdd");
extern GameData g_GameControllerData;
extern nodesOwned_t g_NodesOwnedList[16];
void GB_UpdateNodesOwnedList() __asm__("GB_UpdateNodesOwnedList");
Hero *GB_GetLocalHeroFromSlot(s32) __asm__("GB_GetLocalHeroFromSlot");
void GB_GameControllerDisplayKillMessage(s32, s32, s32) __asm__("GB_GameControllerDisplayKillMessage");
extern tNW_Info g_nwInfo;
extern tNW_GameSettings *g_NW_GameSettings;
extern nwGameOptions_t *g_NW_GameOptions;
extern tNW_KillDeathMessage _pendingKillMessages[20];
s32 _numPendingKillMessages GAME_GP_DATA = 0;
void FastMemCopy(void *, const void *, s32) __asm__("FastMemCopy");
void *memset(void *, s32, u32) __asm__("memset");
s32 GB_ConvertToJuggernautMsgCB(NetTypeConnectionInfo *, s32, s32, void *) __asm__("GB_ConvertToJuggernautMsgCB");
void ClearJuggernaut() __asm__("ClearJuggernaut");
void GB_GetNumStartPlayersAndTeams() __asm__("GB_GetNumStartPlayersAndTeams");
void GB_GameControllerHandleReceivedKillMessages() __asm__("GB_GameControllerHandleReceivedKillMessages");
void GB_GameControllerKillReceieved(tNW_KillDeathMessage *) __asm__("GB_GameControllerKillReceieved");
void _GameControllerHandleReceivedKillMessage(tNW_KillDeathMessage *) __asm__("_GameControllerHandleReceivedKillMessage");
s32 GB_GadgetIdToIndex(s32) __asm__("GB_GadgetIdToIndex");
s32 GB_IndexToGadgetId(s32) __asm__("GB_IndexToGadgetId");
bool GB_IsWeaponEnabled(s32) __asm__("GB_IsWeaponEnabled");
void GB_StartGameStatsAdjust() __asm__("GB_StartGameStatsAdjust");
void GB_EndGameStatsAdjust() __asm__("GB_EndGameStatsAdjust");
s32 GB_GetPlayerScore(s32) __asm__("GB_GetPlayerScore");

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/GameController", GB_SendGameStateCallback);

JUNK_ASM(func_00541058, "\taddiu $29, $29, 0x40\n\tnop\n");

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/GameController", GB_DisplayFragMess);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/GameController", GB_DisplayGameOverMsg);

GAME_SECTION(GB_DisplayDroppedPlayerMsg) s32 GB_DisplayDroppedPlayerMsg(MobyInstance *pMoby)
{
	if (Hud.noDraw) return 0;
	s32 ypos = 390;
	s32 spacing = 15;
	float textscale = 1.0f;
	switch (*gNumLocalHeroes) {
	case 1: ypos = 360; break;
	case 2: ypos = 156; spacing = 12; textscale = 0.95f; break;
	case 3: case 4: ypos = 168; spacing = 12; textscale = 0.8f; break;
	}
	s32 current_font = g_CurrentFontName;
	if (*gNumLocalHeroes > 1) FontSet(0);
	for (s32 i = 0; i < sNumDroppedPlayerMsgs; ++i) {
		FontPrintScaled(13.0f, (float)ypos, (s32)0x90ffffff, sDroppedPlayerMsg[i], strlen(sDroppedPlayerMsg[i]), textscale);
		ypos += spacing;
	}
	FontSet(current_font);
	return 0;
}

GAME_SECTION(ClearJuggernaut) void ClearJuggernaut()
{
	signed char playerIndex = -1;
	GB_ConvertToJuggernautMsgCB(0, 0, 0, &playerIndex);
}

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/GameController", FUN_00541b68);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/GameController", GB_CheckForCheaters);

GAME_SECTION(GB_GetNumStartPlayersAndTeams) void GB_GetNumStartPlayersAndTeams()
{
	u8 teams[11];
	memset(teams, 0, 11);
	for (s32 i = 0; i < 10; ++i) {
		Hero *hero = g_Hero[i];
		if (hero) {
			++g_GameControllerData.numStartPlayers;
			if (hero->mpTeam < 11 && !teams[hero->mpTeam]) {
				++g_GameControllerData.numStartTeams;
				teams[hero->mpTeam] = true;
			}
		}
	}
}

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/GameController", FUN_00542168);

GAME_SECTION(GB_GameControllerDisplayKillMessage) void GB_GameControllerDisplayKillMessage(s32 killer, s32 killee, s32 killType)
{
	s32 fragIndex = 0;
	s32 leastFramesRemaining = g_GameControllerData.fragMsg[0].displayFramesLeft;
	++g_GameControllerData.fragDisplayCount;
	if (*gNumLocalHeroes < 3) {
		if (g_GameControllerData.fragDisplayCount > 3) g_GameControllerData.fragDisplayCount = 3;
	} else if (g_GameControllerData.fragDisplayCount > 2) g_GameControllerData.fragDisplayCount = 2;
	if (leastFramesRemaining > 0) {
		for (s32 i = 0; i < (*gNumLocalHeroes < 3 ? 3 : 2); ++i) {
			if (g_GameControllerData.fragMsg[i].displayFramesLeft < leastFramesRemaining) {
				leastFramesRemaining = g_GameControllerData.fragMsg[i].displayFramesLeft;
				fragIndex = i;
			}
		}
	}
	s32 localIndex = -1;
	Hero *pHero = GB_GetLocalHeroFromSlot(0);
	if (pHero) localIndex = pHero->mpIndex;
	if (killer == localIndex) {
		g_GameControllerData.fragMsg[fragIndex].delayFrames = 0;
		g_GameControllerData.fragMsg[fragIndex].displayFramesLeft = 180;
	} else {
		g_GameControllerData.fragMsg[fragIndex].delayFrames = 0;
		g_GameControllerData.fragMsg[fragIndex].displayFramesLeft = 120;
	}
	g_GameControllerData.fragMsg[fragIndex].killer = killer;
	g_GameControllerData.fragMsg[fragIndex].killee = killee;
	g_GameControllerData.fragMsg[fragIndex].killType = killType;
}

GAME_SECTION(GB_GameControllerHandleReceivedKillMessages) void GB_GameControllerHandleReceivedKillMessages()
{
	for (s32 i = 0; i < _numPendingKillMessages; ++i) _GameControllerHandleReceivedKillMessage(&_pendingKillMessages[i]);
	_numPendingKillMessages = 0;
}

GAME_SECTION(GB_GameControllerKillReceieved) void GB_GameControllerKillReceieved(tNW_KillDeathMessage *message)
{
	FastMemCopy(&_pendingKillMessages[_numPendingKillMessages], message, sizeof(tNW_KillDeathMessage));
	++_numPendingKillMessages;
}

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/GameController", _GameControllerHandleReceivedKillMessage);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/GameController", GB_GameControllerSessionMasterEndGame);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/GameController", FUN_00544548);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/GameController", GB_CheckResurrectionSpot);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/GameController", GB_FindValidResurrectionSpot);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/GameController", GB_GetRandomFirstRez);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/GameController", GB_GetResurrectionSpot);

GAME_SECTION(GB_GadgetIdToIndex) s32 GB_GadgetIdToIndex(s32 gadgetId)
{
	s32 index = -1;
	switch (gadgetId) {
	case 1: index = 0; break;
	case 2: index = 1; break;
	case 3: index = 2; break;
	case 4: index = 3; break;
	case 5: index = 4; break;
	case 6: index = 5; break;
	case 7: index = 6; break;
	case 15: index = 7; break;
	case 8: index = 8; break;
	}
	return index;
}

GAME_SECTION(GB_IndexToGadgetId) s32 GB_IndexToGadgetId(s32 index)
{
	s32 gadgetId = -1;
	switch (index) {
	case 0: gadgetId = 2; break;
	case 1: gadgetId = 5; break;
	case 2: gadgetId = 3; break;
	case 3: gadgetId = 4; break;
	case 4: gadgetId = 7; break;
	case 5: gadgetId = 6; break;
	case 8: gadgetId = 1; break;
	}
	return gadgetId;
}

GAME_SECTION(GB_IsWeaponEnabled) bool GB_IsWeaponEnabled(s32 gadgetId)
{
	bool enabled = true;
	if (g_NW_GameSettings) {
		u32 flags = g_NW_GameOptions->weaponFlags;
		if ((u32)gadgetId < 20) {
			if ((flags & (1 << gadgetId)) != 0) enabled = true;
			else enabled = false;
		}
	}
	return enabled;
}

JUNK_ASM(func_00546A60, "\tdaddu $2, $6, $0\n\tnop\n");

GAME_SECTION(GB_StartGameStatsAdjust) void GB_StartGameStatsAdjust()
{
	u8 teams[10];
	s32 numPlayers = 0;
	s32 numTeams = 0;
	memset(teams, 0, 10);
	g_nwInfo.IsGameRanked = 1;
	for (s32 i = 0; i < 10; ++i) {
		if (!g_Hero[i]) continue;
		if (!teams[g_Hero[i]->mpTeam]) {
			teams[g_Hero[i]->mpTeam] = 1;
			++numTeams;
		}
		++numPlayers;
		s32 clientIdx = g_Hero[i]->pNetPlayer->netClientIndex;
		s32 team = g_Hero[i]->mpTeam;
		for (s32 j = i + 1; j < 10; ++j) {
			if (g_Hero[j] && g_Hero[j]->pNetPlayer->netClientIndex == clientIdx && g_Hero[j]->mpTeam != team) {
				g_nwInfo.IsGameRanked = 0;
				break;
			}
		}
	}
	if (!g_nwInfo.IsGameRanked || numPlayers < 2 || numTeams < 2) g_nwInfo.IsGameRanked = 0;
	g_nwInfo.MyStatsHaveDropPenalty = 1;
}

GAME_SECTION(GB_EndGameStatsAdjust) void GB_EndGameStatsAdjust()
{
}

GAME_SECTION(GB_GetPlayerScore) s32 GB_GetPlayerScore(s32 player)
{
	u8 rules = (u8)g_NW_GameSettings->gameRules;
	if (rules != 0) {
		s32 kills = g_GameControllerData.playerStats.playerKills[player] - g_GameControllerData.playerStats.suicides[player];
		if (rules == 3) kills = 0;
		return kills + (u32)g_GameControllerData.playerStats.ctfFlagCaptures[player] * 10 + (s32)g_GameControllerData.playerStats.kingHillHoldTime[player];
	}
	return g_GameControllerData.playerStats.ticketScore[player];
}

GAME_SECTION(GB_UpdateNodesOwnedList) void GB_UpdateNodesOwnedList()
{
	if (g_NW_GameOptions->gameFlags[10]) return;
	float nodeHoldTime = (float)(u8)g_NW_GameOptions->gameFlags[0x2b];
	if (nodeHoldTime <= 0.0f) return;
	nodeHoldTime *= 1000.0f;
	for (s32 nodeOffset = 0; nodeOffset < 16; ++nodeOffset) {
		if (g_NodesOwnedList[nodeOffset].UID != -1 && g_NodesOwnedList[nodeOffset].team != 10) {
			s32 timeElapse = g_nwInfo.NetFrameTime - g_NodesOwnedList[nodeOffset].lastUpdateTime;
			g_NodesOwnedList[nodeOffset].lastUpdateTime = g_nwInfo.NetFrameTime;
			g_GameControllerData.teamStats.nodeHoldTime[g_NodesOwnedList[nodeOffset].team] += (float)timeElapse;
		}
	}
	for (s32 team = 0; team < 10; ++team) {
		if (g_GameControllerData.teamStats.nodeHoldTime[team] > nodeHoldTime) {
			s16 points = (s16)(s32)(g_GameControllerData.teamStats.nodeHoldTime[team] / nodeHoldTime);
			g_GameControllerData.teamStats.teamTicketScore[team] += points;
			g_GameControllerData.teamStats.nodeHoldTime[team] -= (float)points * nodeHoldTime;
		}
	}
}

GAME_SECTION(GB_UpdatePlayerHillReward) void GB_UpdatePlayerHillReward(s32 playerIdx)
{
	Hero *pHero = g_Hero[playerIdx];
	if (!pHero || !pHero->isLocal) return;
	s32 timeTotal = g_nwInfo.NetFrameTime - g_PlayerHillTimeList[playerIdx].captureTime;
	s32 timeLast = g_PlayerHillTimeList[playerIdx].lastUpdateTime - g_PlayerHillTimeList[playerIdx].captureTime;
	s32 secondsElapsed = (s32)(timeTotal / 1000.0f) - (s32)(timeLast / 1000.0f);
	s32 gadgetId = pHero->gadgets[0].id;
	if (gadgetId != g_PlayerHillTimeList[playerIdx].gadgetId) {
		g_PlayerHillTimeList[playerIdx].gadgetId = gadgetId;
		g_PlayerHillTimeList[playerIdx].gadgetAmmo = 0.0f;
	}
	if (secondsElapsed <= 0 || pHero->hitPoints <= 0.0f) return;
	s32 state = pHero->state;
	if (state == 0x39 || state == 0x68 || state == 0x6a || state == 0x76 ||
		state == 0x7a || state == 0x7b || state == 0x7e || state == 0x7f ||
		state == 0x94 || state == 0x99 || GB_VehicleIsHeroInDeadVehicle(pHero)) return;
	IncHitPoints(pHero, 2.0f * secondsElapsed);
	g_PlayerHillTimeList[playerIdx].gadgetAmmo += GetGadgetMaxAmmo(pHero->pGadgetBox, gadgetId) * 0.05f * secondsElapsed;
	s32 iAmmo = (s32)g_PlayerHillTimeList[playerIdx].gadgetAmmo;
	if (iAmmo) {
		GadgetAmmoAdd(pHero->pGadgetBox, gadgetId, iAmmo);
		g_PlayerHillTimeList[playerIdx].gadgetAmmo -= iAmmo;
	}
}

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/GameController", GB_UpdatePlayerHillTimeList);

GAME_SECTION(GB_UpdateNodeLockDown) void GB_UpdateNodeLockDown()
{
	if (!((u8 *)g_NW_GameOptions->gameFlags)[0x23]) return;
	if (g_nwInfo.SessionMaster) {
		if (g_GameControllerData.numNodes & 1) return;
		s32 numNodes = 0;
		MobyInstance *nodes[16];
		for (MobyInstance *pMobyList = MobyInstances; pMobyList != MobyInstanceEnd; ++pMobyList) {
			if (pMobyList->oClass == 0x2075 && ((u8 *)pMobyList->pVar)[0x2dd])
				nodes[numNodes++] = pMobyList;
		}
		if (numNodes) {
			s32 index = MB_rand(numNodes);
			if (nodes[index]) {
				nodeInterface_t *pInterface = (nodeInterface_t *)MobyGetInterface(0x2075, 0, sizeof(nodeInterface_t));
				if (pInterface && pInterface->lockDown && pInterface->lockDown(nodes[index]) == 1) {
					--g_GameControllerData.numNodes;
					if (g_GameControllerData.numNodes < 0) g_GameControllerData.numNodes = 0;
					GUI_SetMPNodeCount(g_GameControllerData.numNodes);
				}
			}
		}
	}
	if (g_GameControllerData.numNodes & 1) return;
	{
		s32 numNodes = 0;
		nodeInterface_t *pInterface = (nodeInterface_t *)MobyGetInterface(0x2075, 0, sizeof(nodeInterface_t));
		if (pInterface && pInterface->isLockedDown) {
			for (MobyInstance *pMobyList = MobyInstances; pMobyList != MobyInstanceEnd; ++pMobyList) {
				if (pMobyList->oClass == 0x2075 && !pInterface->isLockedDown(pMobyList)) ++numNodes;
			}
		}
		g_GameControllerData.numNodes = numNodes;
		GUI_SetMPNodeCount(numNodes);
	}
}

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/GameController", GB_SetupMPHud);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/GameController", GB_UpdateMPHud);
