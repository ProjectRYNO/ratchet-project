#include "common.h"
#include "game_section.h"
#include "GameController.h"
#include "Hero.h"
#include "../network/nw.h"

struct NetTypeConnectionInfo;
extern Hero *g_Hero[10];
extern GameData g_GameControllerData;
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
void GB_EndGameStatsAdjust() __asm__("GB_EndGameStatsAdjust");
s32 GB_GetPlayerScore(s32) __asm__("GB_GetPlayerScore");

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/GameController", GB_SendGameStateCallback);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/GameController", func_00541058);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/GameController", GB_DisplayFragMess);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/GameController", GB_DisplayGameOverMsg);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/GameController", GB_DisplayDroppedPlayerMsg);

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

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/GameController", GB_GameControllerDisplayKillMessage);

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

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/GameController", GB_IsWeaponEnabled);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/GameController", func_00546A60);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/GameController", GB_StartGameStatsAdjust);

GAME_SECTION(GB_EndGameStatsAdjust) void GB_EndGameStatsAdjust()
{
}

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/GameController", GB_GetPlayerScore);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/GameController", GB_UpdateNodesOwnedList);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/GameController", GB_UpdatePlayerHillReward);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/GameController", GB_UpdatePlayerHillTimeList);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/GameController", GB_UpdateNodeLockDown);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/GameController", GB_SetupMPHud);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/GameController", GB_UpdateMPHud);
