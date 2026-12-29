#include "common.h"
#include "game_section.h"
#include "game_vu0.h"
#include "../mathfunc_inline.h"
#include "GameController.h"
#include "Hero.h"
#include "LocalHero.h"
#include "../network/nw.h"
#include "../network/nwObjects.h"
#include "../hud.h"
#include "../gameglobals.h"
#include "../globals.h"
#include "../group_control.h"
#include "../help.h"
#include "../mobyutil.h"
extern u32 g_NetMessageId[19];
s32 NetSendApplicationMessage(u8, HDME, s32, u32, s32, const void *) __asm__("NetSendApplicationMessage");
void GB_SendGameStateCallback(s32) __asm__("GB_SendGameStateCallback");
void GB_GameControllerEndGame(s32, s32) __asm__("FUN_00544548");
void GB_GameControllerSessionMasterEndGame(s32) __asm__("GB_GameControllerSessionMasterEndGame");

extern LocalHero g_LocalHero[];
extern s32 s_juggernautIndex;
void ConvertToJuggernaut(Hero *) __asm__("ConvertToJuggernaut");
void UnconvertJuggernaut(Hero *) __asm__("UnconvertJuggernaut");
void SendConvertToJuggernaut(Hero *) __asm__("SendConvertToJuggernaut");
void Help_QueueMessageOnce(s16, s16, s32) __asm__("Help_QueueMessageOnce");
void GB_UpdateJuggernaut() __asm__("GB_UpdateJuggernaut");
void srand(u32) __asm__("srand");
s32 GB_GetRandomFirstRez(Hero *, s32 *, s32) __asm__("GB_GetRandomFirstRez");
u8 bMPHudInitialized GAME_GP_DATA = false;
void GUI_SetMPScoreMax(s32) __asm__("GUI_SetMPScoreMax");
s32 GetJuggSafeTeam(Hero *) __asm__("GetJuggSafeTeam");
void GUI_AddMPTeam(s32, bool) __asm__("GUI_AddMPTeam");
void GUI_SetHudPanelVisibility(s32, s32, s32) __asm__("GUI_SetHudPanelVisibility");
void GB_SetupMPHud() __asm__("GB_SetupMPHud");
void GUI_SetMPTeamScore(s32, s32) __asm__("GUI_SetMPTeamScore");
void GUI_SetMPGameTimer(s32) __asm__("GUI_SetMPGameTimer");
void GB_UpdateMPHud() __asm__("GB_UpdateMPHud");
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
void FontSet(s32) __asm__("FontSet");
void FontPrintScaled(float, float, unsigned long, char *, s32, float) __asm__("FontPrintScaled");
u32 strlen(const char *) __asm__("strlen");
s32 GB_DisplayDroppedPlayerMsg(MobyInstance *) __asm__("GB_DisplayDroppedPlayerMsg");

struct NetTypeConnectionInfo;
extern Hero *g_Hero[10];
extern playerHillTime_t g_PlayerHillTimeList[10];
bool IsPlayerLinkHealthy(Hero *) __asm__("IsPlayerLinkHealthy");
void GB_UpdatePlayerHillReward(s32) __asm__("GB_UpdatePlayerHillReward");
void GB_UpdatePlayerHillTimeList() __asm__("GB_UpdatePlayerHillTimeList");
float Delt(float &, float, float) __asm__("Delt");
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

static inline void copyPlayerStats(tNW_GameStateMessage &msg)
{
	__builtin_memcpy(msg.vehicleTime, g_GameControllerData.playerStats.vehicleTime, sizeof(msg.vehicleTime));
	__builtin_memcpy(msg.vehicleWeaponKills, g_GameControllerData.playerStats.vehicleWeaponKills, sizeof(msg.vehicleWeaponKills));
	__builtin_memcpy(msg.vehicleWeaponDeaths, g_GameControllerData.playerStats.vehicleWeaponDeaths, sizeof(msg.vehicleWeaponDeaths));
	__builtin_memcpy(msg.vehicleRoadKills, g_GameControllerData.playerStats.vehicleRoadKills, sizeof(msg.vehicleRoadKills));
	__builtin_memcpy(msg.vehicleRoadDeaths, g_GameControllerData.playerStats.vehicleRoadDeaths, sizeof(msg.vehicleRoadDeaths));
	__builtin_memcpy(msg.vehicleShotsFired, g_GameControllerData.playerStats.vehicleShotsFired, sizeof(msg.vehicleShotsFired));
	__builtin_memcpy(msg.vehicleShotsHit, g_GameControllerData.playerStats.vehicleShotsHit, sizeof(msg.vehicleShotsHit));
	__builtin_memcpy(msg.playerKills, g_GameControllerData.playerStats.playerKills, sizeof(msg.playerKills));
	__builtin_memcpy(msg.playerDeaths, g_GameControllerData.playerStats.playerDeaths, sizeof(msg.playerDeaths));
	__builtin_memcpy(msg.suicides, g_GameControllerData.playerStats.suicides, sizeof(msg.suicides));
	__builtin_memcpy(msg.multiKills, g_GameControllerData.playerStats.multiKills, sizeof(msg.multiKills));
	__builtin_memcpy(msg.sniperKills, g_GameControllerData.playerStats.sniperKills, sizeof(msg.sniperKills));
	__builtin_memcpy(msg.wrenchKills, g_GameControllerData.playerStats.wrenchKills, sizeof(msg.wrenchKills));
	__builtin_memcpy(msg.conquestNodesCaptured, g_GameControllerData.playerStats.conquestNodesCaptured, sizeof(msg.conquestNodesCaptured));
	__builtin_memcpy(msg.conquestNodeSaves, g_GameControllerData.playerStats.conquestNodeSaves, sizeof(msg.conquestNodeSaves));
	__builtin_memcpy(msg.conquestDefensiveKills, g_GameControllerData.playerStats.conquestDefensiveKills, sizeof(msg.conquestDefensiveKills));
	__builtin_memcpy(msg.conquestPoints, g_GameControllerData.playerStats.conquestPoints, sizeof(msg.conquestPoints));
	__builtin_memcpy(msg.ctfFlagCaptures, g_GameControllerData.playerStats.ctfFlagCaptures, sizeof(msg.ctfFlagCaptures));
	__builtin_memcpy(msg.ctfFlagSaves, g_GameControllerData.playerStats.ctfFlagSaves, sizeof(msg.ctfFlagSaves));
	__builtin_memcpy(msg.kingHillHoldTime, g_GameControllerData.playerStats.kingHillHoldTime, sizeof(msg.kingHillHoldTime));
	__builtin_memcpy(msg.juggernautTime, g_GameControllerData.playerStats.juggernautTime, sizeof(msg.juggernautTime));
	__builtin_memcpy(msg.squats, g_GameControllerData.playerStats.squats, sizeof(msg.squats));
}

GAME_SECTION(GB_SendGameStateCallback) void GB_SendGameStateCallback(s32 sendToClientIndex)
{
	tNW_GameStateMessage msg;
	msg.gameState = g_GameControllerData.gameState;
	msg.numTeams = g_GameControllerData.numTeams;
	msg.timeEnd = g_GameControllerData.timeEnd;
	msg.timeStart = g_GameControllerData.timeStart;
	msg.winningTeam = -1;
	msg.winningPlayer = -1;
	g_nwInfo.MyStatsHaveDropPenalty = 0;
	msg.gameIsOver = 0;
	// Retail copies nine weapon rows, leaving the last row untouched.
	for (s32 i = 0; i < 9; ++i) {
		__builtin_memcpy(msg.weaponKills[i], g_GameControllerData.playerStats.weaponKills[i], sizeof(msg.weaponKills[i]));
		__builtin_memcpy(msg.weaponDeaths[i], g_GameControllerData.playerStats.weaponDeaths[i], sizeof(msg.weaponDeaths[i]));
		__builtin_memcpy(msg.weaponShotsFired[i], g_GameControllerData.playerStats.weaponShotsFired[i], sizeof(msg.weaponShotsFired[i]));
		__builtin_memcpy(msg.weaponShotsHit[i], g_GameControllerData.playerStats.weaponShotsHit[i], sizeof(msg.weaponShotsHit[i]));
	}
	copyPlayerStats(msg);
	for (s32 i = 0; i < 8; ++i)
		msg.baseTeam[i] = g_GameControllerData.allYourBaseGameData->baseTeam[i];
	if (!g_nwInfo.onlyLocalPlayers)
		NetSendApplicationMessage((u8)g_nwInfo.m_RussiaHouseTransportFlagHack | 0x40, g_nwInfo.MyConnectionIndex, sendToClientIndex, g_NetMessageId[0], sizeof(msg), &msg);
}

JUNK_ASM(func_00541058, "\taddiu $29, $29, 0x40\n\tnop\n");

extern s32 g_CurrentFontName;
extern s32 s_killTypeStringTags[] __asm__("D_3DDA40");
extern char fragFormat[] __asm__("D_220E00");
char *msg_string(s32) __asm__("msg_string");
s32 sprintf(char *, const char *, ...) __asm__("sprintf");
s32 GB_DisplayFragMess(MobyInstance *) __asm__("GB_DisplayFragMess");

GAME_SECTION(GB_DisplayFragMess) s32 GB_DisplayFragMess(MobyInstance *pMoby)
{
	if (Hud.noDraw) return 0;
	s32 ypos = 390;
	s32 spacing = 15;
	float textscale = 1.0f;
	switch (*gNumLocalHeroes) {
	case 1: ypos = 360; break;
	case 2: ypos = 156; spacing = 12; textscale = 0.95f; break;
	case 3: case 4: return 0;
	}
	s32 current_font = g_CurrentFontName;
	if (*gNumLocalHeroes > 1) FontSet(0);
	s32 maxLines = *gNumLocalHeroes < 3 ? 3 : 2;
	if (sNumDroppedPlayerMsgs) {
		maxLines -= sNumDroppedPlayerMsgs;
		ypos += sNumDroppedPlayerMsgs * spacing;
		if (maxLines < 0) maxLines = 0;
	}
	if (maxLines > 0) {
		GameData *data = &g_GameControllerData;
		s32 *kill = &data->fragMsg[0].killType;
		u8 *victim = (u8 *)&data->fragMsg[0].killee;
		s32 offset = 0;
		s32 remaining = maxLines;
		do {
			// The cursor points at killType between killer/killee and the two frame counts.
			if (kill[2] <= 0 && kill[1]) {
				char text[512];
				s32 killer = kill[-2];
				s32 killee = *(s32 *)(offset + (u32)victim);
				if (killee >= 0 && killer >= 0) {
					s32 killType = *kill;
					char *killString = msg_string(s_killTypeStringTags[killType]);
					sprintf(text, fragFormat, g_NW_GameSettings->playerNames[killer],
						killString, g_NW_GameSettings->playerNames[killee]);
					FontPrintScaled(13.0f, (float)ypos, (s32)0x90ffffff, text, strlen(text), textscale);
					ypos += spacing;
				}
			}
			kill += sizeof(FragMsg) / sizeof(s32);
			offset += sizeof(FragMsg);
		} while (--remaining);
	}
	FontSet(current_font);
	return 0;
}

// Header of tGameOverData in dltypes.txt.
typedef struct gameOverTeamStats {
	/* 0x00 */ s32 index[10];
	/* 0x28 */ float points[10];
	/* 0x50 */ s32 numPlayers;
	/* 0x54 */ s32 totalKills;
	/* 0x58 */ s32 totalDeaths;
	/* 0x5c */ s32 totalSuicides;
	/* 0x60 */ s32 conquestTicketScore;
} gameOverTeamStats_t;

typedef struct gameOverHeader {
	/* 0x00 */ s32 version;
	/* 0x04 */ s32 gameType;
	/* 0x08 */ s32 gameRules;
	/* 0x0c */ s32 gameSubRules;
	/* 0x10 */ s32 gameDuration;
	/* 0x14 */ s32 gameEndReason;
	/* 0x18 */ s32 teamPlay;
	/* 0x1c */ s32 winningTeam;
	/* 0x20 */ s32 winningPlayer;
	/* 0x24 */ s32 ctfPointsToWin;
	/* 0x028 */ gameOverTeamStats_t teamStats[10];
	/* 0x410 */ char playerNames[10][16];
	/* 0x4b0 */ s32 playerLocal[10];
	/* 0x4d8 */ s32 playerDropped[10];
	/* 0x500 */ s32 playerTeams[10];
	/* 0x528 */ s16 weaponKills[10][9];
	/* 0x5dc */ s16 weaponDeaths[10][9];
	/* 0x690 */ s16 vehicleRoadKills[10];
	/* 0x6a4 */ s16 playerKills[10];
	/* 0x6b8 */ s16 playerDeaths[10];
	/* 0x6cc */ s16 suicides[10];
	/* 0x6e0 */ s16 multiKills[10];
	/* 0x6f4 */ s16 sniperKills[10];
	/* 0x708 */ s16 wrenchKills[10];
	/* 0x71c */ u8 conquestNodesCaptured[10];
	/* 0x726 */ u8 conquestNodeSaves[10];
	/* 0x730 */ u8 conquestDefensiveKills[10];
	/* 0x73a */ u8 conquestPoints[10];
	/* 0x744 */ u8 ctfFlagCaptures[10];
	/* 0x74e */ u8 ctfFlagSaves[10];
	/* 0x758 */ float kingHillHoldTime[10];
	/* 0x780 */ float juggernautTime[10];
	/* 0x7a8 */ float totalBaseHealth[2];
	/* 0x7b0 */ s32 mediusGameID;
	/* 0x7b4 */ s32 unixGameStartTime;
	/* 0x7b8 */ char killsToWin;
	/* 0x7b9 */ char ladderUpdated;
	/* 0x7ba */ s16 reserved_0;
	/* 0x7bc */ float kingHillHoldTimeToWin;
	/* 0x7c0 */ s32 playerPoints[10];
	/* 0x7e8 */ s32 playerRank[10];
	/* 0x810 */ s32 accountIds[10];
	/* 0x838 */ s32 teamCaptureCounts[10];
	/* 0x860 */ s16 squats[10];
	/* 0x874 */ s16 vehicleSquats[10];
} gameOverHeader_t;

extern gameOverHeader_t mpGameOverData;
extern char winnerFormat[] __asm__("D_220E10");
extern char resultFormat[] __asm__("D_220E18");
extern s32 Level;
extern s32 screenMode;
extern HelpDef Help;
extern HelpDatum HelpDataMessages[];
extern SCRN Scrn;
char *GetTeamColorStr(s32) __asm__("GetTeamColorStr");
bool Help_QueueMessageOncePerLevel(s16, s16, s32) __asm__("Help_QueueMessageOncePerLevel");
bool Help_IsMessageInQueue(s16) __asm__("Help_IsMessageInQueue");
void GUI_CancelRadarSelect(s32) __asm__("GUI_CancelRadarSelect");
bool GUI_IsRadarSelectActive(s32) __asm__("GUI_IsRadarSelectActive");
s32 FontLen(char *, s32) __asm__("FontLen");
void DrawTextShadow(s32, s32, s32, s32, s32, s32) __asm__("DrawTextShadow");
void Gui_DrawRC1_Help_Decorator(float, float, float, float, s32, s32) __asm__("Gui_DrawRC1_Help_Decorator");
void FontPrint(float, float, unsigned long, char *, s32, float, float, s32, bool, unsigned long, float, float) __asm__("FontPrint");
s32 GB_DisplayGameOverMsg(MobyInstance *) __asm__("GB_DisplayGameOverMsg");

GAME_SECTION(GB_DisplayGameOverMsg) s32 GB_DisplayGameOverMsg(MobyInstance *pMoby)
{
	if (Hud.noDraw) return 0;

	u32 color = 0x80d6cbbe;
	char text[64];
	s32 tag = -1, flag = -1;
	if (mpGameOverData.winningPlayer != -1) {
		sprintf(text, winnerFormat, g_NW_GameSettings->playerNames[mpGameOverData.winningPlayer], msg_string(0x2cf0));
		bool won = false;
		s32 i = 0;
		LocalHero *hero = &g_LocalHero[i];
		for (; i < *gNumLocalHeroes; ++i, hero = &g_LocalHero[i]) {
			if (hero->mpIndex == mpGameOverData.winningPlayer) {
				won = true;
				break;
			}
		}
		if (won) {
			tag = 0x339f;
			flag = 0x7e0;
			Help_QueueMessageOncePerLevel(tag, flag, 2);
		} else {
			tag = 0x33a0;
			flag = 0x7e1;
			Help_QueueMessageOncePerLevel(tag, flag, 2);
		}
	} else if (mpGameOverData.winningTeam != -1) {
		sprintf(text, msg_string(0x1b9f), GetTeamColorStr(mpGameOverData.winningTeam));
		switch (mpGameOverData.winningTeam) {
		case 0:
			tag = 0x33a1;
			flag = 0x7e2;
			Help_QueueMessageOncePerLevel(tag, flag, 2);
			break;
		case 1:
			tag = 0x33a2;
			flag = 0x7e3;
			Help_QueueMessageOncePerLevel(tag, flag, 2);
			break;
		case 2:
			tag = 0x33a3;
			flag = 0x7e4;
			Help_QueueMessageOncePerLevel(tag, flag, 2);
			break;
		case 3:
			tag = 0x33a4;
			flag = 0x7e5;
			Help_QueueMessageOncePerLevel(tag, flag, 2);
			break;
		case 4:
			tag = 0x33a7;
			flag = 0x7e8;
			Help_QueueMessageOncePerLevel(tag, flag, 2);
			break;
		case 5:
			tag = 0x33a6;
			flag = 0x7e7;
			Help_QueueMessageOncePerLevel(tag, flag, 2);
			break;
		case 6:
			tag = 0x34f1;
			flag = 0x7fc;
			Help_QueueMessageOncePerLevel(tag, flag, 2);
			break;
		case 7:
			tag = 0x33a5;
			flag = 0x7e6;
			Help_QueueMessageOncePerLevel(tag, flag, 2);
			break;
		default: {
			bool won = false;
			s32 i = 0;
			LocalHero *hero = &g_LocalHero[i];
			for (; i < *gNumLocalHeroes; ++i, hero = &g_LocalHero[i]) {
				if (hero->mpTeam == mpGameOverData.winningTeam) {
					won = true;
					break;
				}
			}
			if (won) {
				tag = 0x339f;
				flag = 0x7e0;
				Help_QueueMessageOncePerLevel(tag, flag, 2);
			} else {
				tag = 0x33a0;
				flag = 0x7e1;
				Help_QueueMessageOncePerLevel(tag, flag, 2);
			}
			break;
		}
		}
	} else if (g_GameControllerData.gameEndReason != 1) {
		tag = 0x34f3;
		flag = 0x7fe;
		Help_QueueMessageOncePerLevel(tag, flag, 2);
		sprintf(text, resultFormat, msg_string(0x3477));
	} else {
		tag = 0x34f4;
		flag = 0x7ff;
		Help_QueueMessageOncePerLevel(tag, flag, 2);
		sprintf(text, resultFormat, msg_string(0x185e));
	}

	if (tag != -1 && flag != -1) {
		if ((HelpDataMessages[flag].level_die & (1 << ((Level - 1) % 20))) &&
			!Help.suspend && !Help_IsMessageInQueue(tag)) {
			Help.suspend = 1;
			Help.suspend_timer = 60;
		}
		HelpDataMessages[0x7fd].level_die |= 1 << ((Level - 1) % 20);
		HelpDataMessages[0x7fe].level_die |= 1 << ((Level - 1) % 20);
		HelpDataMessages[0x7ff].level_die |= 1 << ((Level - 1) % 20);
		HelpDataMessages[0x800].level_die |= 1 << ((Level - 1) % 20);
	}

	LocalHero *hero = g_LocalHero;
	for (s32 i = 0; i < *gNumLocalHeroes; ++i, hero = &g_LocalHero[i]) {
		GUI_SetHudPanelVisibility(hero->slot, 0x20, 0);
		if (GUI_IsRadarSelectActive(hero->slot)) GUI_CancelRadarSelect(hero->slot);
	}

	s32 current = g_CurrentFontName;
	s32 x = 0, y = 0, height = 0, font = 1;
	switch (screenMode) {
	case 0:
		y = -140;
		height = 40;
		break;
	case 2:
	case 3:
		x = 20;
		y = -60;
		height = 20;
		font = 0;
		break;
	case 1:
		y = -60;
		height = 20;
		font = 0;
		break;
	}
	FontSet(font);
	s32 width = (FontLen(text, -1) + 10) / 2;
	DrawTextShadow(Scrn.size_y / 2 + y, Scrn.size_y / 2 + y + height,
		Scrn.size_x / 2 - width + x, Scrn.size_x / 2 + width + x, 0x33, 0x33423e39);
	Gui_DrawRC1_Help_Decorator(Scrn.size_y / 2 + y, Scrn.size_y / 2 + y + height,
		Scrn.size_x / 2 - width + x, Scrn.size_x / 2 + width + x, 0x33, 0x6080786d);

	register s32 py __asm__("$6") = Scrn.size_y / 2 + y + 2;
	s32 px = Scrn.size_x / 2 + x;
	float offset = 2.0f;
	FontPrint(px, py, color, text, -1, 1.0f, 1.0f, 1, true, 0x80000000, offset, offset);
	FontSet(current);
	return 0;
}

s32 g_CurrentFontName GAME_GP_DATA = 0;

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

GAME_SECTION(GB_UpdateJuggernaut) void GB_UpdateJuggernaut()
{
	if (s_juggernautIndex >= 0) {
		Hero *pJuggernaut = g_Hero[s_juggernautIndex];
		if (pJuggernaut) {
			if (pJuggernaut->mpTeam != 1 || pJuggernaut->maxHP != 200.0f)
				ConvertToJuggernaut(pJuggernaut);
			LocalHero *pLocalHero = g_LocalHero;
			for (s32 iLoop = 0; iLoop < *gNumLocalHeroes; ++iLoop, pLocalHero = &g_LocalHero[iLoop]) {
				if (pLocalHero == pJuggernaut)
					Help_QueueMessageOnce(0x2f6e, 0x64f, 2);
				else
					Help_QueueMessageOnce(0x2f71, 0x652, 2);
			}
		}
	}
	for (s32 i = 0; i < 10; ++i) {
		Hero *pHero = g_Hero[i];
		if (pHero && pHero->mpIndex != s_juggernautIndex && (pHero->mpTeam == 1 || pHero->maxHP == 200.0f))
			UnconvertJuggernaut(pHero);
	}
	bool isJuggernaut = false;
	for (s32 i = 0; i < 10; ++i) {
		Hero *pHero = g_Hero[i];
		if (pHero && pHero->mpTeam == 1 && pHero->maxHP == 200.0f &&
			(pHero->m_shortTermLinkDirtyTime < g_nwInfo.DLTweaks.m_linkDirtyShortTermMax || g_nwInfo.onlyLocalPlayers)) {
			isJuggernaut = true;
			if (!g_GameControllerData.gameIsOver)
				g_GameControllerData.playerStats.juggernautTime[i] += 1.0f / 60.0f;
			break;
		}
	}
	if (g_nwInfo.SessionMaster && !isJuggernaut) {
		s32 i = MB_rand(10);
		Hero *pNewJuggernaut = g_Hero[i];
		if (!pNewJuggernaut || !IsPlayerLinkHealthy(pNewJuggernaut) || pNewJuggernaut->hitPoints <= 0.0f) return;
		s32 state = pNewJuggernaut->state;
		if (state == 0x39 || state == 0x68 || state == 0x6a || state == 0x76 ||
			state == 0x7a || state == 0x7b || state == 0x7e || state == 0x7f ||
			state == 0x94 || state == 0x99 || GB_VehicleIsHeroInDeadVehicle(pNewJuggernaut)) return;
		SendConvertToJuggernaut(pNewJuggernaut);
	}
}

extern nwPlayerData_t g_LocalNetPlayerData[4] __asm__("D_002121A0");
extern tNW_GameSettings g_LocalGameSettingObject;
extern s32 gShowNetworkDisconnectError;
extern char helpTextOn[] __asm__("D_171D3D"); // bootSettings.HelpTextOn
void nwEnableGleamingTheCube(s32) __asm__("nwEnableGleamingTheCube");
void nwLeaveGame() __asm__("nwLeaveGame");
s32 NetUpdate() __asm__("NetUpdate");
void nwDisableGleamingTheCube() __asm__("nwDisableGleamingTheCube");
void GB_CheckForCheaters() __asm__("GB_CheckForCheaters");

GAME_SECTION(GB_CheckForCheaters) void GB_CheckForCheaters()
{
	Hero *pLocalHero = &g_LocalHero[0];
	if (*gNumLocalHeroes <= 0) return;
	if (!IsPlayerLinkHealthy(pLocalHero)) {
		pLocalHero->m_accumLinkDirtyTime += 1.0f / 60.0f;
		pLocalHero->m_shortTermLinkDirtyTime += 1.0f / 60.0f;
	} else {
		pLocalHero->m_accumLinkDirtyTime = (pLocalHero->m_accumLinkDirtyTime - 0.1f * (1.0f / 60.0f)) >? 0.0f;
		pLocalHero->m_shortTermLinkDirtyTime = (pLocalHero->m_shortTermLinkDirtyTime - 0.9f * (1.0f / 60.0f)) >? 0.0f;
	}
	if (pLocalHero->m_accumLinkDirtyTime > g_nwInfo.DLTweaks.m_linkDirtyMax) {
		((volatile Hero *)pLocalHero)->m_shortTermLinkDirtyTime = 0.0f;
	} else if (pLocalHero->m_shortTermLinkDirtyTime > g_nwInfo.DLTweaks.m_linkDirtyShortTermMax) {
		pLocalHero->m_shortTermLinkDirtyTime = 0.0f;
	} else {
		return;
	}

	s32 error = 1;
	GB_STORE_DISCONNECT_FLAGS(gShowNetworkDisconnectError, helpTextOn[0], error);
	pLocalHero->m_accumLinkDirtyTime = 0.0f;

	s32 i = 0;
	if (*gNumLocalHeroes > 0) {
		nwPlayerData_t *save = g_LocalNetPlayerData;
		do {
			register nwPlayerData_t *pSave __asm__("$16") = save;
			Hero *pHero = GB_GetLocalHeroFromSlot(i);
			if (pHero && pHero->pNetPlayer && pHero->pNetPlayer->pNetPlayerData)
				FastMemCopy(pSave, pHero->pNetPlayer->pNetPlayerData, sizeof(nwPlayerData_t));
			save = pSave + 1;
		} while (++i < *gNumLocalHeroes);
	}
	FastMemCopy(&g_LocalGameSettingObject, g_NW_GameSettings, sizeof(tNW_GameSettings));
	g_NW_GameSettings = &g_LocalGameSettingObject;
	nwEnableGleamingTheCube(g_nwInfo.MyClientIndex);
	nwLeaveGame();
	NetUpdate();
	nwDisableGleamingTheCube();
	g_nwInfo.SessionMaster = g_nwInfo.onlyLocalPlayers = 1;
	for (s32 i = 0; i < *gNumLocalHeroes; ++i) {
		Hero *pHero = GB_GetLocalHeroFromSlot(i);
		if (pHero && pHero->pNetPlayer)
			pHero->pNetPlayer->pNetPlayerData = &g_LocalNetPlayerData[i];
	}
}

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

#include "HeroInitBodyState.h"
#include "GadgetBox.h"
extern s32 g_gameType;
char *strcpy(char *, const char *) __asm__("strcpy");
void actuator_killWave(s32, PAD *) __asm__("actuator_killWave");
void actuator_dbgstopwave(PAD *) __asm__("actuator_dbgstopwave");
void UpdatePad(PAD &) __asm__("UpdatePad");
extern void *pRegistered_FontDraws;
void RegisterDrawFunction(void *&, void (*)(MobyInstance *), MobyInstance *) __asm__("RegisterDrawFunction");
extern s32 g_newlevel, screenMode, nwLobbyInitIntoScreen;
extern s32 gNumLocalHeroesInLastGame;
u8 g_bBailOut __asm__("g_bBailOut") GAME_GP_DATA = 0;
void ControllerSettingsToLobbyStorage() __asm__("ControllerSettingsToLobbyStorage");
void SwitchToLevel(s32, bool, s32) __asm__("SwitchToLevel");
void FastMemSet(void *, s32, s32) __asm__("FastMemSet");
s32 GetTeamCount() __asm__("GetTeamCount");
extern s32 sDroppedPlayerFrames[10];

static inline void stopPadWave(s32 slot)
{
	Hero *h = GB_GetLocalHeroFromSlot(slot);
	if (!h)
		return;
	if (h->pPad) {
		actuator_killWave(0, h->pPad);
		h->pPad->act_direct[0] = 0;
		h->pPad->act_direct[1] = 0;
		UpdatePad(*h->pPad);
	}
	actuator_dbgstopwave(h->pPad);
}

static inline void tickFragMessages()
{
	if (!g_GameControllerData.fragDisplayCount || !g_NW_GameSettings)
		return;
	RegisterDrawFunction(pRegistered_FontDraws, (void (*)(MobyInstance *))GB_DisplayFragMess, 0);
	s32 i = 0;
	for (s32 left = 2; left >= 0; --left, ++i) {
		s32 &display = g_GameControllerData.fragMsg[i].displayFramesLeft;
		s32 &delay = g_GameControllerData.fragMsg[i].delayFrames;
		if (delay)
			--delay;
		else if (display && !--display)
			--g_GameControllerData.fragDisplayCount;
	}
}

void GB_UpdateGameController() __asm__("FUN_00542168");
/* Not byte-exact yet: 17 instruction words differ from retail. */
GAME_SECTION(FUN_00542168) void GB_UpdateGameController()
{

	if (g_GameControllerData.gameIsOver) {
		s32 i = 0;
		if (*gNumLocalHeroes > 0) {
			do {
				stopPadWave(i);
			} while (++i <= *gNumLocalHeroes - 1);
		}
		RegisterDrawFunction(pRegistered_FontDraws, (void (*)(MobyInstance *))GB_DisplayGameOverMsg,
		                     GB_GetLocalHeroFromSlot(0)->pMoby);
		tickFragMessages();
		GB_UpdatePlayerHillTimeList();
		GB_UpdateMPHud();
		__typeof__(g_nwInfo) *net = &g_nwInfo;
		if (net->NetFrameTime - g_GameControllerData.gameIsOver < 5000 || g_newlevel)
			return;
		if (net->m_bMediusConnected) {
			if (net->onlyLocalPlayers)
				nwLobbyInitIntoScreen = 1;
			else
				nwLobbyInitIntoScreen = 4;
		} else {
			nwLobbyInitIntoScreen = 5;
		}
		ControllerSettingsToLobbyStorage();
		screenMode = 0;
		for (s32 slot = 0; slot < *gNumLocalHeroes; ++slot)
			stopPadWave(slot);
		gNumLocalHeroesInLastGame = *gNumLocalHeroes;
		*gNumLocalHeroes = 1;
		SwitchToLevel(0, true, -1);
		return;
	}
	// Expired messages are replaced by the last active one.
	if (sNumDroppedPlayerMsgs) {
		for (s32 i = 0; i < sNumDroppedPlayerMsgs; i++) {
			if (!--sDroppedPlayerFrames[i] && i < --sNumDroppedPlayerMsgs) {
				sDroppedPlayerFrames[i] = sDroppedPlayerFrames[sNumDroppedPlayerMsgs];
				strcpy(sDroppedPlayerMsg[i], sDroppedPlayerMsg[sNumDroppedPlayerMsgs]);
			}
		}
		RegisterDrawFunction(pRegistered_FontDraws, (void (*)(MobyInstance *))GB_DisplayDroppedPlayerMsg, 0);
	}
	g_GameControllerData.numTeams = GetTeamCount();
	if (g_NW_GameOptions->gameFlags[10])
		g_GameControllerData.numNodes = g_GameControllerData.numTeams;
	if (!g_GameControllerData.numStartPlayers || !g_GameControllerData.numStartTeams) {
		GB_GetNumStartPlayersAndTeams();
		GB_SetupMPHud();
	}
	tNW_GameSettings *settings = g_NW_GameSettings;
	if (settings) {
		switch ((u8)settings->gameRules) {
		case 0:
			if (!*(u8 *)&g_NW_GameOptions->gameFlags[10] && !*(u8 *)&g_NW_GameOptions->gameFlags[0x23])
				Help_QueueMessageOnce(0x2f58, 0x639, 2);
			break;
		case 1:
			Help_QueueMessageOnce(0x2f73, 0x654, 2);
			break;
		case 2:
			Help_QueueMessageOnce(0x2f77, 0x658, 2);
			break;
		case 3:
			Help_QueueMessageOnce(0x2f6b, 0x64c, 2);
			break;
		case 4:
			Help_QueueMessageOnce(0x2f6d, 0x64e, 2);
			break;
		}
	}
	if (g_GameControllerData.timeStart == -1) {
		g_GameControllerData.timeStart = g_nwInfo.NetFrameTime;
		g_GameControllerData.gameState = 1;
		if (g_nwInfo.SessionMaster)
			GB_SendGameStateCallback(-1);
	}
	if (g_gameType == 1 && g_nwInfo.NetFrameTime - g_GameControllerData.timeStart > 1000) {
		if (*(u8 *)&g_NW_GameOptions->gameFlags[0x32])
			GB_UpdateJuggernaut();
		GB_CheckForCheaters();
	}
	if (g_bBailOut || (g_GameControllerData.timeEnd != -1 &&
	                   g_GameControllerData.timeEnd <= g_nwInfo.NetFrameTime - g_GameControllerData.timeStart))
		GB_GameControllerSessionMasterEndGame(1);
	tNW_Info *nw = &g_nwInfo;
	s32 elapsed = nw->NetFrameTime - g_GameControllerData.timeStart;
	if (!*(u8 *)&nw->MyStatsHaveDropPenalty && elapsed > 0 && nw->DLTweaks.m_dropPenaltyStart * 1000 < elapsed)
		GB_StartGameStatsAdjust();
	if (g_nwInfo.SessionMaster && !g_GameControllerData.gameIsOver) {
		if (!g_nwInfo.onlyLocalPlayers && g_nwInfo.NetFrameTime > 30000) {
			if (g_NW_GameOptions->gameFlags[0x22]) {
				if (g_GameControllerData.numStartTeams > 1) {
					s32 count = 0, team = -1;
					s32 teamPlayerCount[10];
					FastMemSet(teamPlayerCount, 0, sizeof(teamPlayerCount));
					for (s32 i = 0; i < 10; i++) {
						if (g_NW_GameSettings->playerClients[i] == 0xff || !g_Hero[i])
							continue;
						Hero *h = g_Hero[i];
						s64 connected = 0;
						if (h->state != HERO_STATE_DROPPED && h->pNetPlayer) {
							s32 valid = h->pNetPlayer->pNetPlayerData != 0;
							connected = valid;
						}
						if (!(s8)connected)
							continue;
						u32 t = g_Hero[i]->mpTeam;
						if (t >= 10)
							continue;
						if (!teamPlayerCount[t]) {
							++count;
							team = t;
						}
						++teamPlayerCount[t];
					}
					if (count == 1 && team != -1) {
						g_GameControllerData.winningTeam = team;
						GB_GameControllerSessionMasterEndGame(9);
					}
				}
			} else if (g_GameControllerData.numStartPlayers > 1) {
				s32 count = 0;
				s32 player = -1;
				Hero **heroes = g_Hero;
				for (s32 i = 0; i < 10; i++, ++heroes) {
					if (g_NW_GameSettings->playerClients[i] == 0xff || !*heroes)
						continue;
					Hero *h = *heroes;
					s64 connected = 0;
					if (h->state != HERO_STATE_DROPPED && h->pNetPlayer) {
						s32 valid = h->pNetPlayer->pNetPlayerData != 0;
						connected = valid;
					}
					if ((s8)connected) {
						++count;
						player = i;
					}
				}
				if (count == 1 && player != -1) {
					g_GameControllerData.winningPlayer = player;
					GB_GameControllerSessionMasterEndGame(9);
				}
			}
		}
		// Check the ticket, flag and node limits independently.
		{
			s32 tickets = (u8)g_NW_GameOptions->gameFlags[0x1b] * 10;
			s32 ticketTie = 0;
			s32 ticketTeam = -1;
			if (tickets > 0) {
				for (s32 t = 0; t < g_GameControllerData.numTeams; t++)
					if (g_GameControllerData.teamStats.teamTicketScore[t] >= tickets) {
						if (ticketTeam == -1 && !ticketTie)
							ticketTeam = t;
						else {
							ticketTeam = -1;
							ticketTie = 1;
						}
					}
				if (ticketTeam != -1 || ticketTie == 1) {
					g_GameControllerData.winningTeam = ticketTeam;
					GB_GameControllerSessionMasterEndGame(4);
				}
			}
			if (*(u8 *)&g_NW_GameOptions->gameFlags[0x1a]) {
				s32 tie = 0;
				s32 team = -1;
				for (s32 t = 0; t < 10; t++)
					if (g_GameControllerData.teamStats.flagCaptureCounts[t] >= (u32)g_NW_GameOptions->gameFlags[0x1a]) {
						if (team == -1 && !tie)
							team = t;
						else {
							team = -1;
							tie = 1;
						}
					}
				if (team != -1 || tie == 1) {
					g_GameControllerData.winningTeam = team;
					GB_GameControllerSessionMasterEndGame(5);
				}
			}
		}
		if (*(u8 *)&g_NW_GameOptions->gameFlags[0x1c]) {
			s32 team = -1;
			s32 tie = 0;
			for (s32 t = 0; t < g_GameControllerData.numTeams; t++) {
				s32 nodes = g_GameControllerData.numNodes;
				if ((nodes & 1) == 0 && --nodes < 0)
					nodes = 0;
				if (g_GameControllerData.teamStats.numNodesOwned[t] > nodes / 2) {
					if (team == -1 && !tie)
						team = t;
					else {
						team = -1;
						tie = 1;
					}
				}
			}
			if (team != -1 || tie == 1) {
				g_GameControllerData.winningTeam = team;
				GB_GameControllerSessionMasterEndGame(6);
			}
		}
		// Juggernaut scores kills per player even in a team game.
		if (*(u8 *)&g_NW_GameOptions->gameFlags[0x19]) {
			s32 teams = g_NW_GameOptions->gameFlags[0x22];
			register s32 tie __asm__("$17") = 0;
			register s32 i __asm__("$7") = 0;
			register s32 team __asm__("$15") = -1;
			register s32 player __asm__("$18") = -1;
		checkScore:
			{
				register s32 next __asm__("$13");
				if (teams && !g_NW_GameOptions->gameFlags[0x32]) {
					register s32 kills __asm__("$10") = 0;
					char (*names)[16] = g_nwInfo.deletedPlayerName;
					for (s32 j = 0; j < 10; ++j) {
						if ((g_NW_GameSettings->playerClients[j] != 0xff &&
						     (u8)g_NW_GameSettings->playerTeams[j] == i) ||
						    (*(u8 *)names[j] && (u8)g_nwInfo.deletedPlayerTeam[j] == i))
							kills += g_GameControllerData.playerStats.playerKills[j] -
							         g_GameControllerData.playerStats.suicides[j];
					}
					next = i + 1;
					register s32 below __asm__("$2") = kills < g_NW_GameOptions->gameFlags[0x19];
					if (!below) {
						if (team == -1 && !tie)
							team = i;
						else {
							team = -1;
							tie = 1;
						}
					}
				} else {
					register s32 empty __asm__("$9") = 0xff;
					next = i + 1;
					s32 client = g_NW_GameSettings->playerClients[i];
					if (client == empty)
						goto nextScore;
					register Hero *hero __asm__("$6") = g_Hero[i];
					if (hero && g_GameControllerData.playerStats.playerKills[i] -
					        g_GameControllerData.playerStats.suicides[i] >=
					    g_NW_GameOptions->gameFlags[0x19]) {
						if (player == -1 && !tie) {
							if (!g_NW_GameOptions->gameFlags[0x32])
								team = hero->mpTeam;
							player = i;
						} else {
							team = -1;
							player = -1;
							tie = 1;
						}
					}
				}
			nextScore:
				i = next;
			}
			if (i < 10) {
				teams = g_NW_GameOptions->gameFlags[0x22];
				goto checkScore;
			}
			// If no team won, team is -1 and doubles as the player sentinel.
			if (team != -1 || player != team || tie == 1) {
				g_GameControllerData.winningTeam = team;
				g_GameControllerData.winningPlayer = player;
				GB_GameControllerSessionMasterEndGame(2);
			}
		}
		if (*(u8 *)&g_NW_GameOptions->gameFlags[0x1d]) {
			// Check both the displayed and internal hill timers for ties.
			float goal = (u8)g_NW_GameOptions->gameFlags[0x1d] * 30.0f;
			if (g_NW_GameOptions->gameFlags[0x22]) {
				s32 tie = 0;
				s32 team = -1;
				s32 internalTie = 0;
				s32 internal = -1;
				for (s32 t = 0; t < 10; t++) {
					float time = 0, internalTime = 0;
					for (s32 i = 0; i < 10; i++) {
						if ((g_NW_GameSettings->playerClients[i] != 0xff &&
						     (u8)g_NW_GameSettings->playerTeams[i] == t) ||
						    ((g_nwInfo.deletedPlayerName[i][0] & 0xff) && (u8)g_nwInfo.deletedPlayerTeam[i] == t)) {
							time += g_GameControllerData.playerStats.kingHillHoldTime[i];
							internalTime += g_GameControllerData.playerStats.internalKingHillHoldTime[i];
						}
					}
					if (goal <= time) {
						if (team == -1 && !tie)
							team = t;
						else {
							team = -1;
							tie = 1;
						}
					}
					if (goal <= internalTime) {
						if (internal == -1 && !internalTie)
							internal = t;
						else {
							internal = -1;
							internalTie = 1;
						}
					}
				}
				if ((team != -1 && !internalTie) || tie == 1) {
					g_GameControllerData.winningTeam = team;
					GB_GameControllerSessionMasterEndGame(7);
				}
			} else {
				s32 tie = 0;
				s32 team = -1;
				s32 player = -1;
				s32 internalTie = 0;
				s32 internal = -1;
				for (s32 i = 0; i < 10; i++) {
					if (g_NW_GameSettings->playerClients[i] == 0xff || !g_Hero[i])
						continue;
					if (goal <= g_GameControllerData.playerStats.kingHillHoldTime[i]) {
						if (player == -1 && !tie) {
							player = i;
							team = g_Hero[i]->mpTeam;
						} else {
							team = -1;
							player = -1;
							tie = 1;
						}
					}
					if (goal <= g_GameControllerData.playerStats.internalKingHillHoldTime[i]) {
						if (internal == -1 && !internalTie)
							internal = i;
						else {
							internal = -1;
							internalTie = 1;
						}
					}
				}
				if ((player != -1 && !internalTie) || tie == 1) {
					g_GameControllerData.winningTeam = team;
					g_GameControllerData.winningPlayer = player;
					GB_GameControllerSessionMasterEndGame(7);
				}
			}
		}
		// Check the surviving players and teams for elimination modes.
		if (g_NW_GameOptions->gameFlags[0x1e] || g_NW_GameOptions->gameFlags[0x24] < 0) {
			s32 team = -1, player = -1, remaining = 0, active = 0, teams = 0;
			for (s32 i = 0; i < 10; i++) {
				if (g_NW_GameSettings->playerClients[i] == 0xff)
					continue;
				register Hero *candidate __asm__("$3") = g_Hero[i];
				if (!candidate)
					continue;
				s64 connected = 0;
				if (candidate->state != HERO_STATE_DROPPED && candidate->pNetPlayer) {
					s32 valid = candidate->pNetPlayer->pNetPlayerData != 0;
					connected = valid;
				}
				if (!(s8)connected)
					continue;
				++active;
				Hero *h = g_Hero[i];
				if (!(h->hitPoints > 0) || h->hitPoints <= 0)
					continue;
				register s32 state __asm__("$3") = h->state;
				// Keep the short-lived state comparisons separate from the loop-invariant dropped state.
#define SKIP_ELIMINATED_STATE(value) { \
	register s32 excluded __asm__("$2") = (value); \
	if (state == excluded) \
		continue; \
}
				SKIP_ELIMINATED_STATE(HERO_STATE_DEATH)
				SKIP_ELIMINATED_STATE(HERO_STATE_QUICKSAND_SINK)
				SKIP_ELIMINATED_STATE(HERO_STATE_DROWN)
				SKIP_ELIMINATED_STATE(HERO_STATE_DEATH_FALL)
				SKIP_ELIMINATED_STATE(HERO_STATE_DEATHSAND_SINK)
				SKIP_ELIMINATED_STATE(HERO_STATE_LAVA_DEATH)
				SKIP_ELIMINATED_STATE(HERO_STATE_ICEWATER_FREEZE)
				SKIP_ELIMINATED_STATE(HERO_STATE_ELECTRIC_DEATH)
				SKIP_ELIMINATED_STATE(HERO_STATE_DEATH_NO_FALL)
				SKIP_ELIMINATED_STATE(HERO_STATE_WAIT_FOR_RESURRECT)
#undef SKIP_ELIMINATED_STATE
				if (GB_VehicleIsHeroInDeadVehicle(h))
					continue;
				player = i;
				++remaining;
				register s32 noTeam __asm__("$2") = -1;
				if (team == noTeam) {
					++teams;
					team = g_Hero[i]->mpTeam;
				} else if (team != g_Hero[i]->mpTeam)
					++teams;
				else
					player = -1;
			}
			if (g_NW_GameOptions->gameFlags[0x22] && teams <= 1) {
				if ((g_GameControllerData.numStartTeams > 1 || !teams) &&
				    (g_GameControllerData.numStartPlayers < 2 || active > 1)) {
					g_GameControllerData.winningTeam = team;
					GB_GameControllerSessionMasterEndGame(8);
				}
			} else if (!*(volatile u8 *)&g_NW_GameOptions->gameFlags[0x22] && remaining < 2 &&
			           (g_GameControllerData.numStartPlayers < 2 ? !remaining : active > 1)) {
				g_GameControllerData.winningPlayer = player;
				GB_GameControllerSessionMasterEndGame(8);
			}
		}
	}
	tickFragMessages();
	GB_UpdateMPHud();
	GB_UpdateNodesOwnedList();
	GB_UpdatePlayerHillTimeList();
	GB_UpdateNodeLockDown();
}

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

#include "HeroInitBodyState.h"
#include "GadgetBox.h"
extern s32 g_gameType;
extern u32 kInvalidUID;
bool Help_QueueMessage(s16, s16, s16, void *, float, float, float, float) __asm__("Help_QueueMessage");
LocalHero *GB_GetLocalHeroFromHero(Hero *) __asm__("GB_GetLocalHeroFromHero");
void GUI_PrintMPSpecialKill(s32, s32, s32) __asm__("GUI_PrintMPSpecialKill");
void CreditKill(Hero *, tNW_KillDeathMessage *) __asm__("CreditKill");
u64 HasGadget(GadgetBox *, s32) __asm__("HasGadget");
s32 GetGadgetAmmo(GadgetBox *, s32) __asm__("GetGadgetAmmo");
void SetGadgetAmmo(GadgetBox *, s32, s32) __asm__("SetGadgetAmmo");

#define KILL_MESSAGE_DEAD(h) ((h)->hitPoints <= 0.0f || \
	(h)->state == HERO_STATE_DEATH || (h)->state == HERO_STATE_QUICKSAND_SINK || \
	(h)->state == HERO_STATE_DROWN || (h)->state == HERO_STATE_DEATH_FALL || \
	(h)->state == HERO_STATE_DEATHSAND_SINK || (h)->state == HERO_STATE_LAVA_DEATH || \
	(h)->state == HERO_STATE_ICEWATER_FREEZE || (h)->state == HERO_STATE_ELECTRIC_DEATH || \
	(h)->state == HERO_STATE_DEATH_NO_FALL || (h)->state == HERO_STATE_WAIT_FOR_RESURRECT || \
	GB_VehicleIsHeroInDeadVehicle(h))

GAME_SECTION(_GameControllerHandleReceivedKillMessage) void _GameControllerHandleReceivedKillMessage(tNW_KillDeathMessage *msg)
{
	s32 weapon = msg->killingWeapon < 0 ? -1 : GB_GadgetIdToIndex(msg->killingWeapon);
	s32 gameRules = (u8)g_NW_GameSettings->gameRules;
	if (g_GameControllerData.gameIsOver && g_NW_GameOptions->gameFlags[0x1e]) {
		if (msg->killingPlayerIndex >= 0) {
			++g_GameControllerData.playerStats.playerKills[msg->killingPlayerIndex];
			++mpGameOverData.playerKills[msg->killingPlayerIndex];
			if (msg->deathData & 2) {
				++g_GameControllerData.playerStats.conquestNodeSaves[msg->killingPlayerIndex];
				++mpGameOverData.conquestNodeSaves[msg->killingPlayerIndex];
			}
			if (msg->deathData & 4) {
				++g_GameControllerData.playerStats.vehicleRoadKills[msg->killingPlayerIndex];
				++mpGameOverData.vehicleRoadKills[msg->killingPlayerIndex];
			}
			if (msg->deathData & 1) {
				++g_GameControllerData.playerStats.conquestDefensiveKills[msg->killingPlayerIndex];
				++mpGameOverData.conquestDefensiveKills[msg->killingPlayerIndex];
			}
			if (msg->deathData & 16) {
				++g_GameControllerData.playerStats.sniperKills[msg->killingPlayerIndex];
				++mpGameOverData.sniperKills[msg->killingPlayerIndex];
			}
			if (msg->deathData & 8) {
				++g_GameControllerData.playerStats.wrenchKills[msg->killingPlayerIndex];
				++mpGameOverData.wrenchKills[msg->killingPlayerIndex];
			}
			if (msg->deathData & 32) {
				++g_GameControllerData.playerStats.multiKills[msg->killingPlayerIndex];
				++mpGameOverData.multiKills[msg->killingPlayerIndex];
			}
			if ((u32)weapon < 9) {
				++g_GameControllerData.playerStats.weaponKills[msg->killingPlayerIndex][weapon];
				++mpGameOverData.weaponKills[msg->killingPlayerIndex][weapon];
			}
		}
		if (msg->deadPlayerIndex >= 0) {
			++g_GameControllerData.playerStats.playerDeaths[msg->deadPlayerIndex];
			++mpGameOverData.playerDeaths[msg->deadPlayerIndex];
			if (msg->deathData & 4) ++g_GameControllerData.playerStats.vehicleRoadDeaths[msg->deadPlayerIndex];
			if ((u32)weapon < 9) {
				++g_GameControllerData.playerStats.weaponDeaths[msg->deadPlayerIndex][weapon];
				++mpGameOverData.weaponDeaths[msg->deadPlayerIndex][weapon];
			}
			if (msg->killerUID == kInvalidUID) {
				++g_GameControllerData.playerStats.suicides[msg->deadPlayerIndex];
				++mpGameOverData.suicides[msg->deadPlayerIndex];
			}
		}
	}
	if (g_GameControllerData.gameIsOver && g_GameControllerData.gameIsOver < msg->netFrameTime) return;
	if (msg->killingPlayerIndex >= 0) {
		++g_GameControllerData.playerStats.playerKills[msg->killingPlayerIndex];
		Hero *killer = g_Hero[msg->killingPlayerIndex];
		if (msg->deathData & 2) {
			++g_GameControllerData.playerStats.conquestNodeSaves[msg->killingPlayerIndex];
			if (gameRules == 0 && killer->isLocal) GUI_PrintMPSpecialKill(GB_GetLocalHeroFromHero(killer)->slot, 0x7596, 1);
		}
		if (msg->deathData & 4) {
			++g_GameControllerData.playerStats.vehicleRoadKills[msg->killingPlayerIndex];
			if (gameRules == 0 && killer->isLocal) GUI_PrintMPSpecialKill(GB_GetLocalHeroFromHero(killer)->slot, 0x7597, 1);
		}
		if (msg->deathData & 1) {
			++g_GameControllerData.playerStats.conquestDefensiveKills[msg->killingPlayerIndex];
			if (gameRules == 0 && killer->isLocal) GUI_PrintMPSpecialKill(GB_GetLocalHeroFromHero(killer)->slot, 0x7592, 1);
		}
		if (msg->deathData & 16) {
			++g_GameControllerData.playerStats.sniperKills[msg->killingPlayerIndex];
			if (gameRules == 0 && killer->isLocal) GUI_PrintMPSpecialKill(GB_GetLocalHeroFromHero(killer)->slot, 0x7598, 1);
		}
		if (msg->deathData & 8) {
			++g_GameControllerData.playerStats.wrenchKills[msg->killingPlayerIndex];
			if (gameRules == 0 && killer->isLocal) GUI_PrintMPSpecialKill(GB_GetLocalHeroFromHero(killer)->slot, 0x7594, 1);
		}
		if (msg->deathData & 32) {
			++g_GameControllerData.playerStats.multiKills[msg->killingPlayerIndex];
			if (gameRules == 0 && killer->isLocal) GUI_PrintMPSpecialKill(GB_GetLocalHeroFromHero(killer)->slot, 0x7595, 1);
		}
		if (killer) {
			CreditKill(killer, msg);
			if (g_gameType == 1) {
				if (!gameRules && killer->isLocal && msg->iTag >= 0 && msg->iTagFlg >= 0) {
					Help_QueueMessage(msg->iTag, msg->iTagFlg, 2, 0, 0.0f, 1.0f, 0.0f, 64.0f);
					Help_QueueMessageOnce(0x2f61, 0x642, 2);
				}
				if (((u8 *)g_NW_GameOptions->gameFlags)[0x32]) {
					if (killer->mpTeam != 1) {
						if (g_nwInfo.SessionMaster) {
							if (!KILL_MESSAGE_DEAD(killer)) SendConvertToJuggernaut(killer);
							else {
								Hero *juggernaut = g_Hero[s_juggernautIndex];
								if (juggernaut && KILL_MESSAGE_DEAD(juggernaut)) ClearJuggernaut();
							}
						}
					} else {
						s32 hp = ((u8)g_NW_GameSettings->numPlayers + 3) * g_NW_GameOptions->gameFlags[0x33];
						IncHitPoints(killer, hp);
						for (s32 i = 0; i < 20; i++) {
							GadgetDef gadget = GadgetBox::GetGadgetDef(i, 0);
							if (gadget.isWeapon && HasGadget(killer->pGadgetBox, i)) {
								s32 maxAmmo = GetGadgetMaxAmmo(killer->pGadgetBox, i);
								s16 ammo = GetGadgetAmmo(killer->pGadgetBox, i) + maxAmmo / 2;
								SetGadgetAmmo(killer->pGadgetBox, i, (s16)(ammo <? maxAmmo));
							}
						}
						if (killer->isLocal && hp > 0) Help_QueueMessageOnce(0x2f6f, 0x650, 2);
					}
				}
			}
		}
		if ((u32)weapon < 9) ++g_GameControllerData.playerStats.weaponKills[msg->killingPlayerIndex][weapon];
	}
	if (g_gameType == 1) {
		Hero *dead = g_Hero[msg->deadPlayerIndex];
		if (dead) {
			if (msg->killingPlayerIndex >= 0) {
				if (!gameRules && dead->isLocal && msg->iTag >= 0 && msg->iTagFlg >= 0)
					Help_QueueMessage(msg->iTag, msg->iTagFlg, 2, 0, 0.0f, 1.0f, 0.0f, 64.0f);
			} else if (((u8 *)g_NW_GameOptions->gameFlags)[0x32] && dead->mpTeam == 1 && g_nwInfo.SessionMaster) {
				Hero *juggernaut = g_Hero[s_juggernautIndex];
				if (juggernaut && KILL_MESSAGE_DEAD(juggernaut)) ClearJuggernaut();
			}
			if (((u8 *)g_NW_GameOptions->gameFlags)[0x32] && dead->mpTeam != 1 && g_NW_GameOptions->gameFlags[0x34] && dead->isLocal) Help_QueueMessageOnce(0x2f72, 0x653, 2);
		}
	}
	if (msg->deadPlayerIndex >= 0) {
		++g_GameControllerData.playerStats.playerDeaths[msg->deadPlayerIndex];
		if (msg->deathData & 4) ++g_GameControllerData.playerStats.vehicleRoadDeaths[msg->deadPlayerIndex];
		if ((u32)weapon < 9) ++g_GameControllerData.playerStats.weaponDeaths[msg->deadPlayerIndex][weapon];
		if (msg->killerUID == kInvalidUID) ++g_GameControllerData.playerStats.suicides[msg->deadPlayerIndex];
	}
	GB_GameControllerDisplayKillMessage(msg->killingPlayerIndex, msg->deadPlayerIndex, msg->killType);
}

#undef KILL_MESSAGE_DEAD

GAME_SECTION(GB_GameControllerSessionMasterEndGame) void GB_GameControllerSessionMasterEndGame(s32 gameEndReason)
{
	if (!g_nwInfo.SessionMaster) return;
	tNW_GameStateMessage msg;
	(u8 &)msg.gameState = 0x82;
	msg.numTeams = g_GameControllerData.numTeams;
	msg.timeEnd = g_GameControllerData.timeEnd;
	msg.timeStart = g_GameControllerData.timeStart;
	msg.winningTeam = g_GameControllerData.winningTeam;
	msg.winningPlayer = g_GameControllerData.winningPlayer;
	msg.gameIsOver = g_nwInfo.NetFrameTime;
	msg.gameType = gameEndReason;
	__builtin_memcpy(msg.teamTicketScore, g_GameControllerData.teamStats.teamTicketScore, sizeof(msg.teamTicketScore));
	// Retail copies nine weapon rows, leaving the last row untouched.
	for (s32 i = 0; i < 9; ++i) {
		__builtin_memcpy(msg.weaponKills[i], g_GameControllerData.playerStats.weaponKills[i], sizeof(msg.weaponKills[i]));
		__builtin_memcpy(msg.weaponDeaths[i], g_GameControllerData.playerStats.weaponDeaths[i], sizeof(msg.weaponDeaths[i]));
		__builtin_memcpy(msg.weaponShotsFired[i], g_GameControllerData.playerStats.weaponShotsFired[i], sizeof(msg.weaponShotsFired[i]));
		__builtin_memcpy(msg.weaponShotsHit[i], g_GameControllerData.playerStats.weaponShotsHit[i], sizeof(msg.weaponShotsHit[i]));
	}
	copyPlayerStats(msg);
	__builtin_memcpy(msg.vehicleSquats, g_GameControllerData.playerStats.vehicleSquats, sizeof(msg.vehicleSquats));
	__builtin_memcpy(msg.ticketScore, g_GameControllerData.playerStats.ticketScore, sizeof(msg.ticketScore));
	if (!g_nwInfo.onlyLocalPlayers)
		NetSendApplicationMessage((u8)g_nwInfo.m_RussiaHouseTransportFlagHack | 0x40, g_nwInfo.MyConnectionIndex, -1, g_NetMessageId[0], sizeof(msg), &msg);
	GB_GameControllerEndGame(gameEndReason, g_nwInfo.NetFrameTime);
}

char *strcpy(char *,const char *) __asm__("strcpy");
void actuator_killWave(s32,PAD *) __asm__("actuator_killWave");
void actuator_dbgstopwave(PAD *) __asm__("actuator_dbgstopwave");
void UpdatePad(PAD &) __asm__("UpdatePad");
extern void *pRegistered_FontDraws;
void RegisterDrawFunction(void *&,void (*)(MobyInstance *),MobyInstance *) __asm__("RegisterDrawFunction");
void Help_Kill() __asm__("Help_Kill");
void Help_Reset() __asm__("Help_Reset");
typedef char checkGameOverSize[sizeof(gameOverHeader_t)==0x888 ? 1 : -1];
static inline bool gameConnected(Hero *hero)
{
	register long connected __asm__("$4")=0;
	if(hero->state!=HERO_STATE_DROPPED && hero->pNetPlayer){
		register s32 ready __asm__("$2")=hero->pNetPlayer->pNetPlayerData!=0;
		connected=ready;
	}
	register s32 flag __asm__("$2")=(u8)connected;
	return flag;
}
#define TEAM_MEMBER(p,t) ((g_NW_GameSettings->playerClients[p]!=0xff && (u8)g_NW_GameSettings->playerTeams[p]==t) || ((g_nwInfo.deletedPlayerName[p][0]&0xff) && (u8)g_nwInfo.deletedPlayerTeam[p]==t))
// Retail addresses these arrays in gameOverHeader_t independently.
extern char resultNames[][16] __asm__("mpGameOverData+0x410");
extern s32 resultIds[] __asm__("mpGameOverData+0x810");
extern s32 resultTeams[] __asm__("mpGameOverData+0x500");
extern s32 resultLocal[] __asm__("mpGameOverData+0x4b0");

/* Not byte-exact yet: 16 instruction words differ from retail. */
GAME_SECTION(FUN_00544548) void GB_GameControllerEndGame(s32 gameEndReason, s32 gameIsOver)
{
	g_GameControllerData.gameState = 2;
	g_GameControllerData.gameEndReason = gameEndReason;
	g_GameControllerData.gameIsOver = gameIsOver;
	GB_EndGameStatsAdjust();
	memset(&mpGameOverData, 0, sizeof(mpGameOverData));
	mpGameOverData.version = 5;
	mpGameOverData.gameRules = (u8)g_NW_GameSettings->gameRules;
	mpGameOverData.gameType = (u8)g_NW_GameSettings->gameType;
	mpGameOverData.teamPlay = g_NW_GameOptions->gameFlags[0x22];
	if (!*(u8 *)&g_NW_GameSettings->gameRules)
		mpGameOverData.gameSubRules = g_NW_GameOptions->gameFlags[0x23] || g_NW_GameOptions->gameFlags[10];
	mpGameOverData.gameEndReason = gameEndReason;
	s32 gameType = (u8)g_NW_GameSettings->gameRules;
	if (!g_GameControllerData.allYourBaseGameData->baseTeam[0]) {
		mpGameOverData.totalBaseHealth[0] = g_GameControllerData.allYourBaseGameData->totalHudHealth[0];
		mpGameOverData.totalBaseHealth[1] = g_GameControllerData.allYourBaseGameData->totalHudHealth[1];
	} else {
		mpGameOverData.totalBaseHealth[1] = g_GameControllerData.allYourBaseGameData->totalHudHealth[0];
		mpGameOverData.totalBaseHealth[0] = g_GameControllerData.allYourBaseGameData->totalHudHealth[1];
	}
	if (g_GameControllerData.ctfGameData)
		mpGameOverData.ctfPointsToWin = g_NW_GameOptions->gameFlags[0x1a];

	for (s32 i = 0; i < 10; i++) {
		tNW_GameSettings *settings = g_NW_GameSettings;
		char *source;
		if (settings && ((source = settings->playerNames[i])[0] & 0xff)) {
			resultIds[i] = settings->accountIds[i];
			strcpy(resultNames[i], source);
		} else {
			resultIds[i] = -1;
			resultNames[i][0] = 0;
		}
		if (mpGameOverData.teamPlay && (gameType == 1 || gameType == 2 || gameType == 3) && !g_Hero[i] &&
		    (g_nwInfo.deletedPlayerName[i][0] & 0xff)) {
			resultIds[i] = g_nwInfo.deletedPlayerAccountId[i];
			strcpy(resultNames[i], g_nwInfo.deletedPlayerName[i]);
			s32 mpTeam = (u8)g_nwInfo.deletedPlayerTeam[i];
			mpGameOverData.playerTeams[i] = mpTeam;
			s32 idx = mpGameOverData.teamStats[mpTeam].numPlayers;
			mpGameOverData.teamStats[mpTeam].index[idx] = i;
			mpGameOverData.teamStats[mpTeam].numPlayers++;
			register s32 dropped __asm__("$6") = 1;
			mpGameOverData.playerDropped[i] = dropped;
		}
		Hero **heroes = g_Hero;
		Hero **active = heroes + i;
		s32 *local = resultLocal;
		Hero *hero = *active;
		s32 *flag = local + i;
		*flag = 0;
		if (hero) {
			if (hero->isLocal) {
				*flag = 1;
				if (hero->pPad) {
					actuator_killWave(0, hero->pPad);
					hero->pPad->act_direct[0] = 0;
					hero->pPad->act_direct[1] = 0;
					UpdatePad(*hero->pPad);
				}
				actuator_dbgstopwave(hero->pPad);
			}
			Hero **players = g_Hero;
			Hero **slot = players + i;
			s32 team = GetJuggSafeTeam(*slot);
			register s32 *teams __asm__("$6") = resultTeams;
			Hero *player = *slot;
			teams[i] = team;
			s32 *count = &mpGameOverData.teamStats[player->mpTeam].numPlayers;
			s32 idx = *count;
			// Retail adds the team and slot offsets before the 0x28 teamStats displacement.
			const u32 teamStatsOffset = (char *)mpGameOverData.teamStats - (char *)&mpGameOverData;
			char *entry = (char *)&mpGameOverData + (idx * sizeof(s32) + player->mpTeam * sizeof(gameOverTeamStats_t));
			*(s32 *)(entry + teamStatsOffset) = i;
			gameOverTeamStats_t *stats = &mpGameOverData.teamStats[player->mpTeam];
			++stats->numPlayers;
		} else if (((u8 *)g_NW_GameOptions->gameFlags)[0x32])
			mpGameOverData.playerTeams[i] = i;
		for (s32 j = 0; j < 9; j++) {
			mpGameOverData.weaponKills[i][j] = g_GameControllerData.playerStats.weaponKills[i][j];
			mpGameOverData.weaponDeaths[i][j] = g_GameControllerData.playerStats.weaponDeaths[i][j];
		}
		mpGameOverData.vehicleRoadKills[i] = g_GameControllerData.playerStats.vehicleRoadKills[i];
		mpGameOverData.playerKills[i] = g_GameControllerData.playerStats.playerKills[i];
		mpGameOverData.playerDeaths[i] = g_GameControllerData.playerStats.playerDeaths[i];
		mpGameOverData.suicides[i] = g_GameControllerData.playerStats.suicides[i];
		mpGameOverData.multiKills[i] = g_GameControllerData.playerStats.multiKills[i];
		mpGameOverData.sniperKills[i] = g_GameControllerData.playerStats.sniperKills[i];
		mpGameOverData.wrenchKills[i] = g_GameControllerData.playerStats.wrenchKills[i];
		mpGameOverData.conquestNodesCaptured[i] = g_GameControllerData.playerStats.conquestNodesCaptured[i];
		mpGameOverData.conquestNodeSaves[i] = g_GameControllerData.playerStats.conquestNodeSaves[i];
		mpGameOverData.conquestDefensiveKills[i] = g_GameControllerData.playerStats.conquestDefensiveKills[i];
		mpGameOverData.conquestPoints[i] = g_GameControllerData.playerStats.conquestPoints[i];
		mpGameOverData.ctfFlagCaptures[i] = g_GameControllerData.playerStats.ctfFlagCaptures[i];
		mpGameOverData.ctfFlagSaves[i] = g_GameControllerData.playerStats.ctfFlagSaves[i];
		mpGameOverData.kingHillHoldTime[i] = g_GameControllerData.playerStats.kingHillHoldTime[i];
		mpGameOverData.juggernautTime[i] = g_GameControllerData.playerStats.juggernautTime[i];
		mpGameOverData.teamCaptureCounts[i] = g_GameControllerData.teamStats.flagCaptureCounts[i];
		mpGameOverData.squats[i] = g_GameControllerData.playerStats.squats[i];
		mpGameOverData.vehicleSquats[i] = g_GameControllerData.playerStats.vehicleSquats[i];
		if (i < 10)
			mpGameOverData.teamStats[i].conquestTicketScore = g_GameControllerData.teamStats.teamTicketScore[i];
	}
	mpGameOverData.gameDuration = g_nwInfo.NetFrameTime - g_GameControllerData.timeStart;
	if (g_GameControllerData.timeEnd != -1)
		mpGameOverData.gameDuration = mpGameOverData.gameDuration <? g_GameControllerData.timeEnd;
	for (s32 i = 0; i < 10; i++) {
		mpGameOverData.playerPoints[i] = GB_GetPlayerScore(i);
		if (mpGameOverData.gameRules == 4 && g_Hero[i])
			mpGameOverData.playerTeams[i] = GetJuggSafeTeam(g_Hero[i]);
	}
	switch (gameEndReason) {
	case 10:
	case 1: {
		mpGameOverData.winningTeam = -1;
		mpGameOverData.winningPlayer = -1;
		if (g_NW_GameOptions->gameFlags[0x19] || g_NW_GameOptions->gameFlags[0x1e] || gameType == 2 || gameType == 4) {
			if (g_NW_GameOptions->gameFlags[0x1e]) {
				s32 winningPlayer = -1;
				bool tie = false;
				s32 players = 0;
				s32 i = 0;
				for (; i < 10; i++) {
					if (g_NW_GameSettings->playerClients[i] != 0xff && g_Hero[i] && gameConnected(g_Hero[i])) {
						players++;
						if (!(g_Hero[i]->hitPoints > 0))
							continue;
						if (g_Hero[i]->hitPoints <= 0.0f)
							continue;
						s32 state = g_Hero[i]->state;
						if (!(state == HERO_STATE_DEATH || state == HERO_STATE_QUICKSAND_SINK ||
						      state == HERO_STATE_DROWN || state == HERO_STATE_DEATH_FALL ||
						      state == HERO_STATE_DEATHSAND_SINK || state == HERO_STATE_LAVA_DEATH ||
						      state == ({
							      register s32 code __asm__("$2") = HERO_STATE_ICEWATER_FREEZE;
							      code;
						      }) ||
						      state == ({
							      register s32 code __asm__("$2") = HERO_STATE_ELECTRIC_DEATH;
							      code;
						      }) ||
						      state == ({
							      register s32 code __asm__("$2") = HERO_STATE_DEATH_NO_FALL;
							      code;
						      }) ||
						      state == ({
							      register s32 code __asm__("$2") = HERO_STATE_WAIT_FOR_RESURRECT;
							      code;
						      }) ||
						      GB_VehicleIsHeroInDeadVehicle(g_Hero[i]))) {
							register s32 sentinel __asm__("$2") = -1;
							if (winningPlayer != sentinel) {
								winningPlayer = -1;
								tie = true;
								break;
							}
							winningPlayer = i;
							tie = false;
						}
					}
				}
				if (!tie)
					mpGameOverData.winningPlayer = winningPlayer;
				else {
					mpGameOverData.winningPlayer = -1;
					if (g_GameControllerData.numStartPlayers > 1 && players < 2)
						g_GameControllerData.gameEndReason = 1;
					else
						g_GameControllerData.gameEndReason = 8;
				}
			} else if (g_NW_GameOptions->gameFlags[0x22] && !g_NW_GameOptions->gameFlags[0x32]) {
				s32 bestTeam = -1, bestScore = -1000, bestDeaths = -1000;
				bool tie = false;
				for (s32 t = 0; t < 10; t++) {
					s32 kills = 0, deaths = 0;
					for (s32 p = 0; p < 10; p++) {
						if (TEAM_MEMBER(p, t)) {
							kills += mpGameOverData.playerKills[p] - mpGameOverData.suicides[p];
							deaths += mpGameOverData.playerDeaths[p];
						}
					}
					if (kills > bestScore || (kills == bestScore && deaths < bestDeaths)) {
						bestScore = kills;
						bestDeaths = deaths;
						bestTeam = t;
						tie = false;
					} else if (kills == bestScore && deaths == bestDeaths)
						tie = true;
				}
				if (!tie)
					mpGameOverData.winningTeam = bestTeam;
				else {
					mpGameOverData.winningTeam = -1;
					g_GameControllerData.gameEndReason = 2;
				}
			} else {
				register s32 bestPlayer __asm__("$9") = -1;
				register s32 bestScore __asm__("$8") = -1000;
				register s32 tie __asm__("$14") = 0;
				for (s32 i = 0; i < 10; i++) {
					if (g_NW_GameSettings->playerClients[i] == 0xff)
						continue;
					// Keep the byte offset used by the retail halfword lookup.
					u32 deathOffset = i * sizeof(s16);
					s32 score = mpGameOverData.playerKills[i] - mpGameOverData.suicides[i];
					if (score > bestScore || (score == bestScore && mpGameOverData.playerDeaths[deathOffset / sizeof(s16)] <
					    mpGameOverData.playerDeaths[bestPlayer])) {
						bestScore = score;
						bestPlayer = i;
						tie = false;
					} else if (score == bestScore && mpGameOverData.playerDeaths[deathOffset / sizeof(s16)] ==
					    mpGameOverData.playerDeaths[bestPlayer])
						tie = true;
				}
				if (!tie) {
					if (!g_NW_GameOptions->gameFlags[0x32])
						mpGameOverData.winningTeam = mpGameOverData.playerTeams[bestPlayer];
					mpGameOverData.winningPlayer = bestPlayer;
				} else {
					mpGameOverData.winningTeam = -1;
					mpGameOverData.winningPlayer = -1;
					g_GameControllerData.gameEndReason = 2;
				}
			}
		} else if (g_NW_GameOptions->gameFlags[0x1a] || gameType == 1) {
			s32 best = 0, winner = -1;
			bool tie = false;
			for (s32 i = 0; i < 10; i++) {
				s32 score = g_GameControllerData.teamStats.flagCaptureCounts[i];
				if (score > best) {
					best = score;
					winner = i;
					tie = false;
				} else if (score == best) {
					winner = -1;
					tie = true;
				}
			}
			if (!tie)
				mpGameOverData.winningTeam = winner;
			else {
				mpGameOverData.winningTeam = -1;
				g_GameControllerData.gameEndReason = 5;
			}
		} else if (g_NW_GameOptions->gameFlags[0x1b] || ((u8 *)g_NW_GameOptions->gameFlags)[0x1c] || !gameType) {
			if (((u8 *)g_NW_GameOptions->gameFlags)[0x1c]) {
				s32 best = 0, winner = -1;
				bool tie = false;
				for (s32 i = 0; i < g_GameControllerData.numTeams; i++) {
					s32 score = g_GameControllerData.teamStats.numNodesOwned[i];
					if (score > best) {
						best = score;
						winner = i;
						tie = false;
					} else if (score == best) {
						winner = -1;
						tie = true;
					}
				}
				if (!tie)
					mpGameOverData.winningTeam = winner;
				else {
					mpGameOverData.winningTeam = -1;
					g_GameControllerData.gameEndReason = 6;
				}
			} else {
				s32 best = 0, winner = -1;
				bool tie = false;
				for (s32 i = 0; i < g_GameControllerData.numTeams; i++) {
					s32 score = g_GameControllerData.teamStats.teamTicketScore[i];
					if (score > best) {
						best = score;
						winner = i;
						tie = false;
					} else if (score == best) {
						winner = -1;
						tie = true;
					}
				}
				if (!tie)
					mpGameOverData.winningTeam = winner;
				else {
					mpGameOverData.winningTeam = -1;
					g_GameControllerData.gameEndReason = 4;
				}
			}
		} else if (g_NW_GameOptions->gameFlags[0x1d] || gameType == 3) {
			if (g_NW_GameOptions->gameFlags[0x22]) {
				s32 best = 0, winner = -1;
				bool tie = false;
				for (s32 i = 0; i < 10; i++) {
					s32 score = 0;
					for (s32 p = 0; p < 10; p++)
						if (TEAM_MEMBER(p, i))
							score += (s32)g_GameControllerData.playerStats.internalKingHillHoldTime[p];
					if (score > best) {
						best = score;
						winner = i;
						tie = false;
					} else if (score == best) {
						winner = -1;
						tie = true;
					}
				}
				if (!tie)
					mpGameOverData.winningTeam = winner;
				else {
					mpGameOverData.winningTeam = -1;
					g_GameControllerData.gameEndReason = 7;
				}
			} else {
				s32 best = 0, winner = -1;
				bool tie = false;
				for (s32 i = 0; i < 10; i++) {
					if (g_NW_GameSettings->playerClients[i] == 0xff || !g_Hero[i])
						continue;
					s32 score = (s32)g_GameControllerData.playerStats.internalKingHillHoldTime[i];
					if (score > best) {
						best = score;
						winner = i;
						tie = false;
					} else if (score == best) {
						winner = -1;
						tie = true;
					}
				}
				if (!tie)
					mpGameOverData.winningPlayer = winner;
				else {
					mpGameOverData.winningPlayer = -1;
					g_GameControllerData.gameEndReason = 7;
				}
			}
		}
		mpGameOverData.gameEndReason = g_GameControllerData.gameEndReason;
	} break;
	case 2 ... 9: {
		register volatile GameData *data __asm__("$2") = &g_GameControllerData;
		register volatile gameOverHeader_t *result __asm__("$5") = &mpGameOverData;
		register s32 winningPlayer __asm__("$3") = data->winningPlayer;
		s32 winningTeam = data->winningTeam;
		result->winningPlayer = winningPlayer;
		register volatile s32 *teamField __asm__("$5") = &mpGameOverData.winningTeam;
		*teamField = winningTeam;
	} break;
	}
	RegisterDrawFunction(pRegistered_FontDraws, (void (*)(MobyInstance *))GB_DisplayGameOverMsg,
	                     GB_GetLocalHeroFromSlot(0)->pMoby);
	register u32 cursor __asm__("$7") = (u32)g_Hero;
	s32 remaining = 9;
	Hero *pLoopHero = g_Hero[0];
	do {
		if (pLoopHero) {
			if (mpGameOverData.winningPlayer != -1) {
				if (pLoopHero->mpIndex != mpGameOverData.winningPlayer)
					pLoopHero->timers.explodeTimer = 180;
			} else if (mpGameOverData.winningTeam != -1 && pLoopHero->mpTeam != mpGameOverData.winningTeam) {
				pLoopHero->timers.explodeTimer = 180;
			}
		}
		// The retail branch delay slot preloads the next word even on exit.
		// The final read is the first word of ObjectList and is discarded.
		cursor += sizeof(Hero *);
		__builtin_memcpy(&pLoopHero, (const u32 *)cursor, sizeof(pLoopHero));
	} while (--remaining >= 0);
	Help_Kill();
	Help_Reset();
}
#undef TEAM_MEMBER

s32 CollSphere_Fix(vec4 *, float, s32, MobyInstance *) __asm__("CollSphere_Fix");
s32 CollLine_Fix(vec4 *, vec4 *, s32, MobyInstance *, s32) __asm__("CollLine_Fix");
bool GB_CheckResurrectionSpot(vec4, vec4, Hero *) __asm__("GB_CheckResurrectionSpot");

GAME_SECTION(GB_CheckResurrectionSpot) bool GB_CheckResurrectionSpot(vec4 pos, vec4 upVec, Hero *pHero)
{
	bool valid = true;
	if (CollSphere_Fix(&pos, pHero->coll.radius, 0x24, pHero->pMoby)) valid = false;
	else {
		vec4 p1, p2;
		s128 scale;
		s128 offset;
		s128 down = upVec.v;
		s128 end = pos.v;

		// Check for ground along the local up axis from +2.0 to -30.0.
		scale = vecFromBits((s32)0x40000000);
		s32 downScale = (s32)0xc1f00000;
		offset = vecCopy(down);
		vec4 *a = &p1;
		offset = vecScale3(offset, scale);
		vecStore(p1.v, end);
		((volatile vec4 &)p2).v = end;
		vec4 *b = &p2;
		scale = vecFromBits(downScale);
		register s32 mask __asm__("$6") = 0x1022;
		down = vecScale3(down, scale);
		register s32 zero __asm__("$8") = 0;
		s128 start;
		start = vecCopy(end);
		MobyInstance *moby = pHero->pMoby;
		start = vecAdd3(start, offset);
		end = vecAdd3(end, down);
		p1.v = start;
		p2.v = end;
		if (!CollLine_Fix(a, b, mask, moby, zero)) valid = false;
	}
	return valid;
}

extern Cuboid *Cuboids;
float GetGroundZ(vec4, int, float, moby *, float) __asm__("GetGroundZ");
void SetRotZ(mtx3 *, float) __asm__("SetRotZ");
void GB_FindValidResurrectionSpot(s32, vec4 &, Hero *) __asm__("GB_FindValidResurrectionSpot");

extern vec4 CollOutputPush;
GAME_SECTION(GB_FindValidResurrectionSpot) void GB_FindValidResurrectionSpot(s32 whichPt, vec4 &pos, Hero *pHero)
{
	mtx3 rot;
	s128 lenSq[1];
	vec4 lenRet[1];
	vec4 up[1], center[1], origin[1], one[1];
	s32 count = 0;
	while (CollSphere_Fix(&pos, pHero->coll.radius, 0x24, pHero->pMoby) && count < 4) {
		s128 p = pos.v;
		++count;
		s128 push = CollOutputPush.v;
		push = vecSub3Free(push, p);
		p = vecAdd3Free(p, push);
		pos.v = p;
	}
	if (GB_CheckResurrectionSpot(pos, Cuboids[whichPt].matrix.m_v2, pHero))
		return;

	s32 found = 0;
	float radiusScale = 4.0f;

	vec4 centerPos;
	register Cuboid *cb __asm__("$3") = Cuboids;
	cb = (Cuboid *)(sizeof(Cuboid) * whichPt + (s32)cb);
	s128 cv = cb->pos.v;
	((volatile vec4 *)center)[0].v = cv;
	register s128 av __asm__("$3") = cb->matrix.m_v2.v;
	{
		register s32 raw __asm__("$3");
		float base = pHero->coll.radius * 1.05f;
		s128 cp;
		long bits;
		s128 axis, scale __asm__("vf2");
		GB_RESURRECTION_INPUTS(cp, up[0].v, raw, bits, axis, scale, center[0].v, av, base);
		centerPos.v = cp;
		axis = vecScale3Free(axis, scale);
		up[0].v = axis;
	}
	float ground = GetGroundZ(centerPos, 0, 1.0f, 0, 32.0f);
	{
		register s32 raw __asm__("$3") = floatBits(ground);
		register s128 ones __asm__("vf1");
		ones = vecOneFree();
		register long bits __asm__("$2") = raw;
		register s128 o __asm__("vf2");
		register s128 z __asm__("vf5");
		VU0_OP("sqc2 %3, %0\n\tlqc2 %1, %4\n\tqmtc2.ni %5, %2" : "=m"(one[0].v), "=j"(o), "=j"(z) : "j"(ones),
			   "m"(center[0].v), "r"(bits));
		o = vecSetZFree(o, z);
		register s128 u __asm__("vf1") = up[0].v;
		VU0_OP("vadd.xyz %0, %0, %1" : "+j"(o) : "j"(u));
		origin[0].v = o;
	}
	s32 i = 0;
	do {

		SetRotZ(&rot, 0.7852731347084045f);
		s128 ones = one[0].v;
		register s128 axis __asm__("vf4") = Cuboids[whichPt].matrix.m_v0.v;
		s128 scale;
		float radius = pHero->coll.radius * radiusScale;
		scale = vecFromBitsFree(floatBits(radius));
		register s128 offset __asm__("vf3") = axis;
		register s128 len __asm__("vf1");
		VU0_OP("vmul.xyzw %0, %1, %1" : "=j"(len) : "j"(offset));
		s128 acc;
		acc = accSum2Free(len);
		len = accAddZSelf(len, ones, acc);
		qRsqrt(scale, len);
		vec4 candidate[1];
		vec4 saved[1];
		register s128 result __asm__("vf1");
		s32 j;
		s32 itmp;
		itmp = vecBits(len);
		lenSq[0] = len;
		if (itmp) {
			qWait();
			offset = axis;
			offset = qScale3(offset);
		} else {
			goto zero;
		success:
			{
				pos.v = result;
				found = 1;
				goto done;
			}
		zero:
			offset = vecZero3Free();
		}
		j = 0;
		if (!found) {
			s32 yes = 1;
			do {
				Cuboid *ref = Cuboids;
				register Hero *who __asm__("$6") = pHero;
				s128 a;
				a = origin[0].v;
				VU0_OP("vadd.xyz %0, %0, %1" : "+j"(a) : "j"(offset));

				s128 upNormal = ref[whichPt].matrix.m_v2.v;
				register s128 point __asm__("$4") = a;
				VU0_ASM("sqc2 %1, %0" : "=m"(candidate[0].v) : "j"(a));
				saved[0].v = offset;
				s32 passed = ((bool (*)(s128, s128, Hero *))GB_CheckResurrectionSpot)(point, upNormal, who);
				result = candidate[0].v;
				offset = saved[0].v;
				if (passed == yes)
					goto success;
				VU0_OP("vmulax.xyzw ACC, %1, %2x" : "=j"(acc) : "j"(rot.m_v0.v), "j"(offset));
				VU0_OP("vmadday.xyzw ACC, %1, %2y" : "+j"(acc) : "j"(rot.m_v1.v), "j"(offset));
				VU0_OP("vmaddaz.xyzw ACC, %1, %2z" : "+j"(acc) : "j"(rot.m_v2.v), "j"(offset));
				VU0_OP("vmaddw.xyzw %0, vf0, %0w" : "+j"(offset) : "j"(acc));
			} while (++j < 8 && !found);
		}
	done:;
		++i;
		register float step __asm__("$f0") = 4.0f;
		radiusScale += step;
	} while (i < 2 && !found);
}

GAME_SECTION(GB_GetRandomFirstRez) s32 GB_GetRandomFirstRez(Hero *pHero, s32 *resurrectionPts, s32 maxResurrectionPoints)
{
	s32 whichPt;
	s32 availResurrectionPts[64];
	s32 playerCount[64];
	s32 numPts = 0;
	memset(availResurrectionPts, -1, sizeof(availResurrectionPts));
	memset(playerCount, 0, sizeof(playerCount));
	for (s32 i = 0; i < maxResurrectionPoints; ++i) {
		if (resurrectionPts[i] != -1)
			availResurrectionPts[numPts++] = resurrectionPts[i];
	}
	s32 playersPerPoint = 0;
	srand(g_NW_GameSettings->spawnSeed);
	for (s32 i = 0; i < 10; ++i) {
		whichPt = -1;
		do {
			s32 rand;
			for (s32 numTries = 0; numTries < 8; ++numTries) {
				rand = MB_rand(numPts);
				if (playerCount[rand] <= playersPerPoint) {
					whichPt = availResurrectionPts[rand];
					++playerCount[rand];
					break;
				}
			}
			if (whichPt != -1) break;
			s32 start = rand;
			for (++rand; rand < numPts; ++rand) {
				if (playerCount[rand] <= playersPerPoint) {
					whichPt = availResurrectionPts[rand];
					++playerCount[rand];
					break;
				}
			}
			if (whichPt != -1) break;
			for (rand = 0; rand < start; ++rand) {
				if (playerCount[rand] <= playersPerPoint) {
					whichPt = availResurrectionPts[rand];
					++playerCount[rand];
					break;
				}
			}
			if (whichPt != -1) break;
			if (++playersPerPoint > 3) break;
		} while (whichPt == -1);
		if (whichPt == -1) {
			s32 rand = MB_rand(numPts);
			whichPt = availResurrectionPts[rand];
			++playerCount[rand];
		}
		if (i == pHero->mpIndex) break;
	}
	return whichPt;
}

#include "HeroMath.h"
#include "../mathutil.h"
extern MathUtilities D_222010;
extern MobyInstance *MobyInstances, *MobyInstanceChain;
extern vec4 CollOutput[];
float D_220E50 __asm__("D_220E50") GAME_GP_DATA = 0;
extern u8 Paths[];
float MB_randRange(float,float) __asm__("MB_randRange");
float FastArcTan(float,float) __asm__("FastArcTan");
void GB_GetResurrectionSpot(Hero *, vec4 &, vec4f &, bool) __asm__("GB_GetResurrectionSpot");

static inline float spotY(s128 v)
{
	return vecLowFloat(wordsYzxFree(v));
}

static inline void addSpotOffset(vec4 &pos, s128 delta)
{
	s128 p = pos.v;
	s128 d = vecFromBitsFree(delta);
	p = vecAdd3Free(p, d);
	*(volatile s128 *)&pos = p;
	s128 lift = vecFromBitsFree(0x3fc00000);
	p = vecAddZ(p, lift);
	pos.v = p;
}

/* Not byte-exact yet: 18 instruction words differ from retail. */
GAME_SECTION(GB_GetResurrectionSpot) void GB_GetResurrectionSpot(Hero *hero, vec4 &point, vec4f &rotation, bool first)
{
	Hero *pHero = hero;
	register vec4 *where __asm__("$18") = &point;
	bool firstRez = first;
	typedef struct spawnFrame {
		/* 0x000 */ union {
			/* 0x000 */ struct {
				/* 0x000 */ float score[64];
				/* 0x100 */ s128 temp[2];
				/* 0x120 */ float top[64];
				/* 0x220 */ s32 picks[64];
			} ranking;
			/* 0x000 */ struct {
				/* 0x000 */ vec4f rotation;
				/* 0x010 */ s128 matrix[3];
				/* 0x040 */ union {
					/* 0x00 */ volatile float trig[4];
					/* 0x00 */ s128 length;
				};
			} node;
			/* 0x000 */ s128 length;
		} work;
		/* 0x320 */ vec4 start;
		/* 0x330 */ vec4 end;
		/* 0x340 */ vec4f *rotation;
		/* 0x344 */ s32 *nodePoints;
		/* 0x348 */ MobyInstance *friendly;
		/* 0x350 */ vec4 rise;
		/* 0x360 */ s128 direction;
	} spawnFrame_t;
	spawnFrame_t frame;
	s32 *selectedPoint;
	frame.rotation = &rotation;

	register s32 friendlyNodeCount __asm__("$19") = 0;
	s32 whichPt = -1;
	s32 *resurrectionPts = 0;
	s32 playerRespawnType = g_NW_GameOptions->gameFlags[0x25];
	float furthest = 0;
	frame.nodePoints = 0;
	frame.friendly = 0;

#define BASE_DATA (g_GameControllerData.allYourBaseGameData)
#define DM_DATA (g_GameControllerData.deathMatchGameData)
	switch (playerRespawnType) {
	case 0:
	case 1:
	case 2:
		if (pHero->mpTeam == 0) {
			resurrectionPts = BASE_DATA->team1_spawnPts;
		} else if (pHero->mpTeam == 1) {
			LocalPlayerYourBaseGameData *data = BASE_DATA;
			resurrectionPts = data->team2_spawnPts;
		} else if (pHero->mpTeam == 2) {
			LocalPlayerYourBaseGameData *data = BASE_DATA;
			resurrectionPts = data->team3_spawnPts;
		} else if (pHero->mpTeam == 3) {
			LocalPlayerYourBaseGameData *data = BASE_DATA;
			resurrectionPts = data->team4_spawnPts;
		}
		{
			register s32 *pt __asm__("$3") = BASE_DATA->nodeResurrectionPts;
			frame.nodePoints = pt;
		}
		if (playerRespawnType == 0) {
			if (pHero->isLocal) {
				for (register MobyInstance *node __asm__("$16") = MobyInstanceChain; node; node = node->pChain) {
					if (node->oClass == 0x2075 && *((u8 *)node->pVar + 0x2e4) == pHero->mpTeam) {
						register MobyInstance *selected __asm__("$5") =
						    MB_rand(++friendlyNodeCount) == 0 ? node : frame.friendly;
						frame.friendly = selected;
					}
				}
			}
			if (playerRespawnType == 0 && !firstRez && pHero->isLocal && !((LocalHero *)pHero)->pRespawnDest &&
			    !friendlyNodeCount) {
				playerRespawnType = 3;
				resurrectionPts = DM_DATA->resurrectionPts;
			}
		}
		break;
	case 3:
		resurrectionPts = DM_DATA->resurrectionPts;
		break;
	default:
		resurrectionPts = BASE_DATA->team1_spawnPts;
		{
			register s32 *pt __asm__("$7") = BASE_DATA->nodeResurrectionPts;
			frame.nodePoints = pt;
		}
		break;
	}
	Hero **const roster = g_Hero;
	if (playerRespawnType == 3) {
		if (firstRez) {
			whichPt = GB_GetRandomFirstRez(pHero, resurrectionPts, 64);
		} else if (DM_DATA->randomSpawn) {
			register s32 count __asm__("$6") = MB_rand(64);
			s32 i = 0;
			while (count > 0 || resurrectionPts[i] == -1) {
				if (++i >= 64)
					i = 0;
				if (count > 0 && resurrectionPts[i] != -1)
					--count;
			}
			whichPt = resurrectionPts[i];
		} else {
			memset(frame.work.ranking.score, 0, sizeof(frame.work.ranking.score));
			register Hero **all __asm__("$9") = roster;
			register Hero **players __asm__("$11") = all;
			for (register s32 j __asm__("$6") = 0; j < 10; ++j, ++all, ++players) {
				if (!*all)
					continue;
				Cuboid *cubes = Cuboids;
				s32 absent = -1;
				Hero **current = players;
				s128 unit = vecOneFree();
				float *sp = frame.work.ranking.score;
				s32 *pt = resurrectionPts;
				float *end = frame.work.ranking.score + 64;
				do {
					if (*pt != absent) {
						s128 diff = (*current)->pos.v;
						diff = vecSub3Free(diff, cubes[*pt].pos.v);
						diff = vecSquareSelfFree(diff);
						diff = accAddZSelfFree(diff, unit, accSum2Free(diff));
						qSqrt(diff);
						frame.work.ranking.temp[0] = diff;
						qWait();
						diff = qRead();
						float range = 40.0f;
						s128 dBits = vecToGpr(diff);
						float d = vecLowFloatOrdered(dBits);
						frame.work.ranking.temp[1] = diff;
						if (d >= range)
							*sp += (1.0f - (d - range) * (d - range) * (1.0f / 16384.0f)) * 1000.0f;
						else
							*sp += (1.0f - (d - range) * (d - range) * (1.0f / 256.0f)) * 1000.0f;
					}
					++sp;
					++pt;
				} while ((s32)sp < (s32)end);
			}
			float *bestScores = frame.work.ranking.top;
			s32 *bestPicks = frame.work.ranking.picks;
			enum { mineListOffset = 0x3f8 };
			s32 self = pHero->mpIndex;
			register s32 j __asm__("$6") = 0;
			do {
				s32 nextPlayer = j + 1;
				if (j != self) {
					register s32 row __asm__("$4") = j * 0x80;
					s32 k = 1;
					s32 stride = row;
					s32 n = *(s16 *)(row + (u32)(Paths + mineListOffset));
					if (n > 0) {
						MobyInstance *objects = MobyInstances;
						Cuboid *boxes = Cuboids;
						do {
							register MobyInstance *mine __asm__("$3") = &objects[*(s16 *)(k * 2 + row + (u32)(Paths + mineListOffset))];
							s32 next = k + 1;
							if (mine) {
								register s32 i __asm__("$5") = 0;
								s32 absent = -1;
								register Cuboid *cubeBase __asm__("$7") = boxes;
								s128 unit = vecOneFree();
								float *sp = frame.work.ranking.score;
								s32 *pt = resurrectionPts;
								for (; i < 64; ++i, ++sp, ++pt) {
									if (*pt == absent)
										continue;
									register s128 diff __asm__("vf1") = mine->pos.v;
									diff = vecSub3Free(diff, cubeBase[*pt].pos.v);
									diff = vecSquareSelfFree(diff);
									diff = accAddZSelfFree(diff, unit, accSum2Free(diff));
									qSqrt(diff);
									frame.work.ranking.temp[0] = diff;
									qWait();
									diff = qRead();
									float d = vecLowFloatOrdered(diff);
									frame.work.ranking.temp[1] = diff;
									if (d < 4.0f)
										*sp += -1000.0f;
								}
							}
							row = stride;
							k = next;
						} while (k <= *(s16 *)(row + (u32)(Paths + mineListOffset)));
					}
				}
				j = nextPlayer;
			} while (j < 10);
			if ((u8)g_NW_GameSettings->gameRules == 1) {
				register s32 absent __asm__("$20") = -1;
				register float *sp __asm__("$11") = frame.work.ranking.score;
				register s32 *pt __asm__("$9") = resurrectionPts;
				s32 *last = resurrectionPts + 64;
				do {
					if (*pt != absent) {
						s32 team = pHero->mpTeam;
						s32 j = 0;
						s32 *curPt = pt;
						GameData *data = &g_GameControllerData;
						float *curScore = sp;
						for (; j < 3; ++j) {
							if (team != 0 && *curPt == data->allYourBaseGameData->team1_spawnPts[j])
								*curScore = 0.0f;
							if (pHero->mpTeam != 1 && *curPt == data->allYourBaseGameData->team2_spawnPts[j])
								*curScore = 0.0f;
							if (pHero->mpTeam != 2 && *curPt == data->allYourBaseGameData->team3_spawnPts[j])
								*curScore = 0.0f;
							if (pHero->mpTeam != 3 && *curPt == data->allYourBaseGameData->team4_spawnPts[j])
								*curScore = 0.0f;
						}
					}
					++pt;
					++sp;
				} while ((s32)pt < (s32)last);
			}
			{
				register s32 empty __asm__("$4") = -1;
				s32 *picks = bestPicks;
				float *top = bestScores;
				s32 left = 63;
				do {
					*top++ = -1000000.0f;
					*picks++ = empty;
				} while (--left >= 0);
			}
			register s32 i __asm__("$5") = 0;
			DeathMatchGameData *settings = DM_DATA;
			register float *topCursor __asm__("$19") = bestScores;
			register s32 *pickCursor __asm__("$16") = bestPicks;
			do {
				s32 j = 0;
				register s32 nextIndex __asm__("$13") = i + 1;
				if (settings->smartSpawnPts > 0) {
					register s32 offset __asm__("$2") = i * 4;
					GameData *data = &g_GameControllerData;
					register s32 *pt __asm__("$3") = (s32 *)(offset + (u32)resurrectionPts);
					register float *score __asm__("$4") = (float *)((u32)frame.work.ranking.score + offset);
					DeathMatchGameData *dm = data->deathMatchGameData;
					float *sourceScore = score;
					s32 *sourcePt = pt;
					s32 absent = -1;
					s32 *pick = pickCursor;
					float *top = topCursor;
					register float *scoreBase __asm__("$10") = bestScores;
					register s32 *pickBase __asm__("$11") = bestPicks;
					do {
						if (*pt != absent && *score > *top) {
							s32 limit = j + 1;
							s32 k = data->deathMatchGameData->smartSpawnPts - 1;
							if (k >= limit) {
								s32 *dstPick = (s32 *)(k * sizeof(*pickBase) + (u32)pickBase);
								float *dstScore = (float *)(k * sizeof(*scoreBase) + (u32)scoreBase);
								do {
									--k;
									*dstScore = dstScore[-1];
									--dstScore;
									*dstPick = dstPick[-1];
									--dstPick;
								} while (k >= limit);
							}
							*top = *sourceScore;
							*pick = *sourcePt;
							break;
						}
						++j;
						++pick;
						++top;
					} while (j < dm->smartSpawnPts);
				}
				i = nextIndex;
			} while (i < 64);

			s32 randPt = MB_rand(DM_DATA->smartSpawnPts);
			register DeathMatchGameData *ptr __asm__("$2") = DM_DATA;
			register s32 n __asm__("$2") = ptr->smartSpawnPts;
			register s32 left __asm__("$5") = n;
			if (n > 0) {
				do {
				} while (--left);
			}
			whichPt = frame.work.ranking.picks[randPt];
		}
	} else if (playerRespawnType == 0) {
		if (pHero->isLocal && ((LocalHero *)pHero)->pRespawnDest) {
			*where = ((LocalHero *)pHero)->pRespawnDest->pos;
			s128 delta = D_222010.GetVectorSphere(2.0f, (float)pHero->mpIndex * 6.2831855f * 0.125f, 0.0f);
			s128 p = where->v;
			s32 bits = 0x3fc00000;
			s128 d = vecFromBits(delta);
			p = vecAdd3Free(p, d);
			s128 lift = vecFromBits(bits);
			static_cast<volatile s128 &>(where->v) = p;
			p = vecAddZ(p, lift);
			where->v = p;
			register MobyInstance *dest __asm__("$3") = ((LocalHero *)pHero)->pRespawnDest;
			s128 rotBits = *(s128 *)&dest->rot;
			register vec4f *outRotation __asm__("$3") = frame.rotation;
			*(s128 *)outRotation = rotBits;
			((LocalHero *)pHero)->pRespawnDest = 0;
			return;
		}
		if (pHero->isLocal && frame.friendly) {
			s32 unitBits, xZero;
			s128 lo;
			MMI_ASM("lui %1,0x3f80\n\taddiu %2,$0,0\n\tpextlw %0,%1,%2" : "=r"(lo), "=r"(unitBits), "=r"(xZero));
			s128 posBits = frame.friendly->pos.v;
			register s32 wZero __asm__("$6") = fastZeroOrdered();
			register s32 zZero __asm__("$5") = fastZeroOrdered();
			register s128 hi __asm__("$2");
			MMI_ASM("pextlw %0,%1,%2" : "=r"(hi) : "r"(wZero), "r"(zZero));
			float zero = 0.0f;
			register s128 eastBits __asm__("$5") = wordsJoinLow(hi, lo);
			where->v = posBits;
			register s128 east __asm__("vf4");
			VU0_ASM("qmtc2.ni %1,%0" : "=j"(east) : "r"(eastBits));
			frame.direction = east;
			float angle = MB_randRange(zero, 6.282185f);
			register s32 xb __asm__("$2");
			FLOAT_BITS_ORDERED(xb, zero);
			s32 zb = floatBits(angle);
			register s128 yb __asm__("$5");
			MMI_ASM("por %0,$0,%1" : "=r"(yb) : "r"(xb));
			s128 sc = vecFromBits(xb);
			s128 xp = vecSinCos(sc);
			float distance = 2.0f;
			sc = vecFromBits(yb);
			register float sx __asm__("$f5") = vecLowFloatOrdered(xp);
			s128 yp = vecSinCos(sc);
			s128 xc = wordsYzx(xp);
			float sy = vecLowFloatOrdered(yp);
			sc = vecFromBits(zb);
			register s128 zp __asm__("$4") = vecSinCos(sc);
			register float sxsy __asm__("$f4") = sx * sy;
			s128 zc;
			MMI_ASM("prot3w %0,%1" : "=&r"(zc) : "r"(zp));
			register float sz __asm__("$f11") = vecLowFloatOrdered(zp);
			register float cz __asm__("$f12") = vecLowFloatOrdered(zc);
			register float cx __asm__("$f7") = vecLowFloatOrdered(xc);
			frame.work.node.trig[0] = sx;
			register float cxsy __asm__("$f6") = cx * sy;
			frame.work.node.trig[0] = sy;
			s128 yc = wordsYzx(yp);
			float my = sxsy * sz;
			register float cy __asm__("$f10") = vecLowFloatOrdered(yc);
			s32 scaleBits;
			FLOAT_BITS_ORDERED(scaleBits, distance);
			float mx = cx * sz;
			float yy = cx * cz;
			register s128 scale __asm__("vf3") = vecFromBits(scaleBits);
			sy = -sy;
			frame.work.node.trig[1] = cx;
			float neg = -cz;
			register s128 dir __asm__("vf4") = vecLoad(frame.direction);
			sxsy = cz * sxsy;
			frame.work.node.trig[1] = cy;
			register float ax __asm__("$f2") = cy * cz;
			register s128 one __asm__("vf2") = vecOne();
			register float ay __asm__("$f1") = cy * sz;
			neg *= sx;
			frame.work.node.trig[0] = sz;
			register float nx __asm__("$f13") = sx * sz;
			float nz = cxsy * sz;
			frame.work.node.trig[1] = cz;
			frame.work.node.rotation.x = 0;
			frame.work.node.rotation.y = 0;
			register s32 zeroX __asm__("$6") = floatBits(zero);
			register s32 az __asm__("$7");
			FLOAT_BITS_ORDERED(az, sy);
			float bx = sxsy - mx;
			s128 xhi;
			MMI_OP("pextlw %0,%1,%2" : "=r"(xhi) : "r"(zeroX), "r"(az));
			yy += my;
			frame.work.node.rotation.z = angle;
			cxsy *= cz;
			frame.work.node.rotation.w = 0;
			register float aby __asm__("$8") = ay;
			register s32 abx __asm__("$9");
			FLOAT_BITS_ORDERED(abx, ax);
			sx = cy * sx;
			s128 xlo;
			MMI_ASM("pextlw %0,%1,%2" : "=&r"(xlo) : "r"(aby), "r"(abx));
			s128 x = wordsJoinLow(xhi, xlo);
			register s32 bby __asm__("$6");
			FLOAT_BITS_ORDERED(bby, yy);
			register s32 bbx __asm__("$7");
			FLOAT_BITS_ORDERED(bbx, bx);
			s128 row = vecFromBits(x);
			cxsy += nx;
			s128 ylo = wordsMergeLowNew(bby, bbx);
			neg += nz;
			accMulX(row, dir);
			s128 yhi;
			// Reuse the two low-pair registers as scratch for the upper pair.
			MMI_ASM("pextlw %2,%3,%4" : "=r"(bby), "=r"(bbx), "=r"(yhi) : "r"(zero), "r"(sx));
			cx *= cy;
			s128 y = wordsJoinLow(yhi, ylo);
			register s32 cby __asm__("$7");
			FLOAT_BITS_ORDERED(cby, neg);
			register s32 cbx __asm__("$8");
			FLOAT_BITS_ORDERED(cbx, cxsy);
			row = vecFromBits(y);
			register s128 zlo __asm__("$2") = wordsMergeLow(cby, cbx);
			accMaddY(row, dir);
			s128 zhi;
			MMI_ASM("pextlw %2,%3,%4" : "=r"(bby), "=r"(bbx), "=r"(zhi) : "r"(zero), "r"(cx));
			frame.work.node.matrix[0] = x;
			s128 z = wordsJoinLow(zhi, zlo);
			frame.work.node.matrix[1] = y;
			row = vecFromBits(z);
			frame.work.node.matrix[2] = z;
			accMaddZ(row, dir);
			dir = accAddW(dir);
			register s128 sq __asm__("vf1");
			VU0_OP("vmul.xyzw %0,%1,%1" : "=j"(sq) : "j"(dir));
			register s128 original __asm__("vf5") = vecCopy(dir);
			one = accAddZFree(one, sq, accSum2Free(sq));
			qRsqrt(scale, one);
			register s128 length __asm__("$2") = vecToGpr(one);
			frame.work.node.length = one;
			if ((s64)length) {
				qWait();
				one = original;
				one = qScale3(one);
			} else {
				one = vecClear3Free(dir);
			}
			register s32 liftBits __asm__("$2") = 0x3fc00000;
			s128 base = where->v;
			base = vecAdd3Free(base, one);
			vecStore(where->v, base);
			one = vecFromBitsV0Free(liftBits);

			base = vecAddZFree(base, one);
			where->v = base;
			// Retail stores the friendly node rotation locally and leaves the output unchanged.
			__builtin_memcpy(&frame.work.node.rotation, &frame.friendly->rot, sizeof(vec4f));
			return;
		}
		whichPt = resurrectionPts[(u8)g_NW_GameSettings->teamSpawnPtIdx[pHero->mpTeam]];
	} else if (playerRespawnType == 1) {
		if (pHero->isLocal && ((LocalHero *)pHero)->pRespawnDest) {
			*where = ((LocalHero *)pHero)->pRespawnDest->pos;
			*(s128 *)frame.rotation = *(s128 *)&((LocalHero *)pHero)->pRespawnDest->rot;
			((LocalHero *)pHero)->pRespawnDest = 0;
			return;
		}
		whichPt = resurrectionPts[(u8)g_NW_GameSettings->teamSpawnPtIdx[pHero->mpTeam]];
	} else if (playerRespawnType == 2) {
		if (firstRez) {
			typedef MobyInstance *(*getTeamDest_t)(s32);
			getTeamDest_t *iface = (getTeamDest_t *)MobyGetInterface(0x266e, 0, 0x18);
			if (iface && iface[3]) {
				MobyInstance *dest = iface[3](pHero->mpTeam);
				if (dest) {
					*where = dest->pos;
					s128 delta = D_222010.GetVectorSphere(2.0f, (float)pHero->mpIndex * 6.2831855f * 0.125f, 0.0f);
					s128 p = where->v;
					s32 bits = 0x3fc00000;
					s128 d = vecFromBits(delta);
					p = vecAdd3Free(p, d);
					s128 lift = vecFromBits(bits);
					static_cast<volatile s128 &>(where->v) = p;
					p = vecAddZ(p, lift);
					where->v = p;
					s128 rot = *(s128 *)&dest->rot;
					*(s128 *)frame.rotation = rot;
					register s128 pos __asm__("$3") = static_cast<volatile s128 &>(where->v);
					register s128 origin __asm__("$2") = dest->pos.v;
					s128 py = wordsYzx(pos);
					float y = vecLowFloat(py);
					float dy = vecYFloat(origin);
					float x = vecLowFloatOrdered(pos);
					float dx = vecLowFloat(origin);
					float heading = FastArcTan(x - dx, y - dy);
					register vec4f *angles __asm__("$4") = frame.rotation;
					angles->z = heading;
					return;
				}
			}
		}
		whichPt = resurrectionPts[MB_rand(3)];
	} else if (pHero->pNetPlayer) {
		const volatile s32 &heroTeam = pHero->mpTeam;
		s32 i = pHero->pNetPlayer->homeBaseIndex;
		if (i != -1) {
			volatile GameData *data = &g_GameControllerData;
			if (heroTeam == data->allYourBaseGameData->baseTeam[i]) {
				selectedPoint = (s32 *)(i * sizeof(s32) + (u32)resurrectionPts);
				goto selectPoint;
			}
		} else {
			register s32 node __asm__("$2") = pHero->pNetPlayer->homeNodeIndex;
			if (node != -1) {
				register s32 offset __asm__("$5") = node * sizeof(s32);
				volatile GameData *data = &g_GameControllerData;
				s32 team = heroTeam;
				LocalPlayerYourBaseGameData *base = data->allYourBaseGameData;
				if (team == base->nodeTeam[node]) {
					register s32 *points __asm__("$7") = frame.nodePoints;
					selectedPoint = (s32 *)(offset + (u32)points);
					goto selectPoint;
				}
			}
		}
	}
	goto afterSelect;
selectPoint:
	whichPt = *selectedPoint;
afterSelect:
	if (whichPt == -1) {
		register Cuboid *boxes __asm__("$9") = static_cast<Cuboid *volatile &>(Cuboids);
		volatile GameData *data = &g_GameControllerData;
		resurrectionPts = data->deathMatchGameData->resurrectionPts;
		register s32 i __asm__("$5") = 0;
		register Hero **heroes __asm__("$10") = g_Hero;
		s32 missing = -1;
		do {
			register s32 off __asm__("$2") = i * sizeof(s32);
			register s32 after __asm__("$13") = i + 1;
			s32 *entry = (s32 *)(off + (u32)resurrectionPts);
			s32 idx = off;
			s32 candidate = *entry;
			if (candidate != missing) {
				float subfurthest = 0;
				Hero *other = g_Hero[0];
				register s128 center __asm__("vf3") = boxes[candidate].pos.v;
				register s128 one __asm__("vf2") = vecOne();
				register u32 cursor __asm__("$4") = (u32)heroes;
				register s32 remaining __asm__("$5") = 9;
				do {
					if (other && other != pHero) {
						s128 diff = other->pos.v;
						diff = vecSub3Free(diff, center);
						diff = vecSquareSelfFree(diff);
						diff = accAddZSelfFree(diff, one, accSum2Free(diff));
						float d = vecLowFloatOrdered(diff);
						frame.work.length = diff;
						if (subfurthest < d)
							subfurthest = d;
					}
					cursor += sizeof(Hero *);
					Hero *next;
					// The final read reaches ObjectList after g_Hero[9] and is discarded.
					__builtin_memcpy(&next, (const u32 *)cursor, sizeof(next));
					other = next;
				} while (--remaining >= 0);
				if (furthest < subfurthest || whichPt == missing) {
					whichPt = *(s32 *)(idx + (u32)resurrectionPts);
					furthest = subfurthest;
				}
			}
			i = after;
		} while (i < 64);
		if (whichPt == -1) {
			whichPt = resurrectionPts[0];
			if (whichPt == -1)
				return;
		}
	}
	*where = Cuboids[whichPt].pos;
	register s128 elevated __asm__("vf1");
	vec4 *position;
	register Hero *owner __asm__("$6");
	float extra;
	register s32 candidate __asm__("$4");
	/* Retail repeats the sphere offset in both respawn paths. */
	if (playerRespawnType == 3) {
		s128 delta =
		    D_222010.GetVectorSphere(pHero->coll.radius * 4.0f, (float)pHero->mpIndex * 6.2831855f * 0.125f, 0.0f);
		elevated = vecLoad(where->v);
		candidate = whichPt;
		s128 step = vecFromBitsFree(delta);
		extra = 1.05f;
		elevated = vecAdd3(elevated, step);
		position = where;
	} else {
		s128 delta =
		    D_222010.GetVectorSphere(pHero->coll.radius * 4.0f, (float)pHero->mpIndex * 6.2831855f * 0.125f, 0.0f);
		elevated = where->v;
		candidate = whichPt;
		register s128 step __asm__("vf4");
		VU0_ASM("qmtc2.ni %1,%0" : "=j"(step) : "r"(delta));
		extra = 1.05f;
		elevated = vecAdd3Free(elevated, step);
		position = where;
	}
	owner = pHero;
	static_cast<volatile s128 &>(where->v) = elevated;
	float scale = pHero->coll.radius * extra;
	s128 offset = vecLoad(Cuboids[whichPt].matrix.m_v2.v);
	register s32 bits __asm__("$7") = floatBits(scale);
	register s32 transfer __asm__("$3") = bits;
	register s128 radius __asm__("vf3");
	VU0_ASM("qmtc2.ni %1,%0" : "=j"(radius) : "r"(transfer));
	offset = vecScale3Free(offset, radius);

	elevated = vecAdd3Free(elevated, offset);
	where->v = elevated;
	frame.rise.v = offset;
	GB_FindValidResurrectionSpot(candidate, *position, owner);
	s128 p = where->v;
	s128 d = frame.rise.v;
	p = vecSub3Free(p, d);
	where->v = p;
	s128 end = vecLoad(where->v);
	register s128 start __asm__("vf2");
	s128 probe;
	s128 height;
	register s128 depth __asm__("vf2");
	s32 top = 0x40000000;
	register Cuboid *volume __asm__("$2") = Cuboids;
	s32 bottom = 0xc1f00000;
	vec4 *from = &frame.start;
	height = vecFromBitsFree(top);
	vecStore(frame.start.v, end);
	Cuboid *box = (Cuboid *)(whichPt * sizeof(Cuboid) + (u32)volume);
	vecStore(frame.end.v, end);
	vec4 *to = &frame.end;
	start = vecCopy(end);
	register s32 mask __asm__("$6") = 0x1022;
	register s32 flags __asm__("$8") = 0;
	probe = vecLoad(box->matrix.m_v2.v);
	probe = vecScale3Free(probe, height);
	start = vecAdd3Free(start, probe);
	frame.start.v = start;
	VU0_OP("qmtc2.ni %1,%0" : "=j"(depth) : "r"(bottom));
	probe = box->matrix.m_v2.v;
	probe = vecScale3Free(probe, depth);
	end = vecAdd3Free(end, probe);
	to->v = end;
	if (CollLine_Fix(from, to, mask, pHero->pMoby, flags)) {
		register s128 unit __asm__("vf2");
		*where = CollOutput[2];
		unit = vecOneFree();
		s128 normal = CollOutput[4].v;
		register s128 amount __asm__("vf3");
		s128 push;
		register s128 squared __asm__("vf1");
		s32 bits;
		FLOAT_BITS_ORDERED(bits, static_cast<volatile float &>(D_220E50));

		push = vecCopy(normal);
		amount = vecFromBits(bits);
		VU0_ASM("vmul.xyzw %0,%1,%1" : "=j"(squared) : "j"(push));
		unit = accAddZFree(unit, squared, accSum2Free(squared));
		qRsqrt(amount, unit);
		register s128 length __asm__("$2") = vecToGpr(unit);
		frame.work.length = unit;
		if ((s64)length) {
			push = qWaitScale3(normal);
		} else {
			push = vecZero3();
		}
		s128 hit = where->v;
		hit = vecAdd3Free(hit, push);
		where->v = hit;
	}
	s128 rot = *(volatile s128 *)&Cuboids[whichPt].rot;
	register vec4f *dest __asm__("$2") = static_cast<vec4f *volatile &>(frame.rotation);
	*(s128 *)dest = rot;
#undef DM_DATA
#undef BASE_DATA
}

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

GAME_SECTION(GB_UpdatePlayerHillTimeList) void GB_UpdatePlayerHillTimeList()
{
	for (s32 playerIdx = 0; playerIdx < 10; ++playerIdx) {
		if (!g_GameControllerData.gameIsOver && g_Hero[playerIdx] &&
			IsPlayerLinkHealthy(g_Hero[playerIdx]) && g_PlayerHillTimeList[playerIdx].captureTime > 0) {
			g_GameControllerData.playerStats.internalKingHillHoldTime[playerIdx] +=
				(float)(g_nwInfo.NetFrameTime - g_PlayerHillTimeList[playerIdx].lastUpdateTime) / 1000.0f;
			GB_UpdatePlayerHillReward(playerIdx);
			g_PlayerHillTimeList[playerIdx].lastUpdateTime = g_nwInfo.NetFrameTime;
		}
		if (g_Hero[playerIdx]) {
			register GameData *data __asm__("$2") = &g_GameControllerData;
			if (data->gameIsOver) {
				g_PlayerHillTimeList[playerIdx].captureTime = 0;
				g_GameControllerData.playerStats.internalKingHillHoldTime[playerIdx] = g_GameControllerData.playerStats.kingHillHoldTime[playerIdx];
			} else {
				Delt(g_GameControllerData.playerStats.kingHillHoldTime[playerIdx],
					g_GameControllerData.playerStats.internalKingHillHoldTime[playerIdx], 1.0f / 60.0f);
			}
			if (((u8 *)g_NW_GameOptions->gameFlags)[0x1d]) {
				// Keep the scale and limit as separate temporaries for SN register allocation.
				float limit = 30.0f;
				float seconds = ((u8 *)g_NW_GameOptions->gameFlags)[0x1d] * limit;
				limit = seconds;
				float &internal = g_GameControllerData.playerStats.internalKingHillHoldTime[playerIdx];
				float &visible = g_GameControllerData.playerStats.kingHillHoldTime[playerIdx];
				internal = (internal <? limit) >? 0.0f;
				visible = (visible <? limit) >? 0.0f;
			}
		}
	}
}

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

GAME_SECTION(GB_SetupMPHud) void GB_SetupMPHud()
{
	if (bMPHudInitialized) return;
	bMPHudInitialized = true;
	u8 gameType = g_NW_GameSettings->gameRules;
	s32 iPanel = 0x40;
	if (gameType != 0) {
		iPanel = 0x200;
		if (gameType == 3) {
			if (((u8 *)g_NW_GameOptions->gameFlags)[0x1d]) {
				GUI_SetMPScoreMax(30 * g_NW_GameOptions->gameFlags[0x1d]);
			} else if (g_NW_GameOptions->gameFlags[0x22]) {
				s32 maxPlayers = 1;
				s32 numPlayers[10];
				memset(numPlayers, 0, sizeof(numPlayers));
				for (s32 i = 0; i < 10; ++i) {
					if (g_NW_GameSettings->playerClients[i] != 0xff && g_Hero[i]) {
						s32 team = g_Hero[i]->mpTeam;
						++numPlayers[team];
						if (maxPlayers < numPlayers[team]) maxPlayers = numPlayers[team];
					}
				}
				GUI_SetMPScoreMax(g_NW_GameOptions->gameFlags[0x18] * 60 * maxPlayers);
			} else GUI_SetMPScoreMax(g_NW_GameOptions->gameFlags[0x18] * 60);
		} else if (((u8 *)g_NW_GameOptions->gameFlags)[0x19]) {
			GUI_SetMPScoreMax(g_NW_GameOptions->gameFlags[0x19]);
		} else if (((u8 *)g_NW_GameOptions->gameFlags)[0x1a]) {
			GUI_SetMPScoreMax(g_NW_GameOptions->gameFlags[0x1a]);
		}
	}
	u8 bTeamAdded[10];
	memset(bTeamAdded, 0, sizeof(bTeamAdded));
	for (s32 i = 0; i < 10; ++i) {
		if (g_NW_GameSettings->playerClients[i] != 0xff && g_Hero[i] && !bTeamAdded[GetJuggSafeTeam(g_Hero[i])] && g_Hero[i]->isLocal) {
			GUI_AddMPTeam(GetJuggSafeTeam(g_Hero[i]), g_Hero[i]->isLocal != 0);
			bTeamAdded[GetJuggSafeTeam(g_Hero[i])] = true;
		}
	}
	for (s32 i = 0; i < 10; ++i) {
		if (g_NW_GameSettings->playerClients[i] != 0xff && g_Hero[i] && !bTeamAdded[GetJuggSafeTeam(g_Hero[i])]) {
			GUI_AddMPTeam(GetJuggSafeTeam(g_Hero[i]), g_Hero[i]->isLocal != 0);
			bTeamAdded[GetJuggSafeTeam(g_Hero[i])] = true;
		}
	}
	for (s32 i = 0; i < *gNumLocalHeroes; ++i)
		GUI_SetHudPanelVisibility(i, iPanel, 1);
}

GAME_SECTION(GB_UpdateMPHud) void GB_UpdateMPHud()
{
	u8 gameType = g_NW_GameSettings->gameRules;
	if (g_GameControllerData.timeEnd == -1) GUI_SetMPGameTimer(-1);
	else {
		s32 time_elapsed = g_nwInfo.NetFrameTime - g_GameControllerData.timeStart;
		s32 time_remaining = g_GameControllerData.timeEnd - time_elapsed;
		if (time_remaining < 0) time_remaining = 0;
		GUI_SetMPGameTimer(time_remaining);
	}
	if (((u8 *)g_NW_GameOptions->gameFlags)[0x1d] || gameType == 3) {
		if (g_NW_GameOptions->gameFlags[0x22]) {
			for (s32 team = 0; team < 10; ++team) {
				float teamHoldTime = 0.0f;
				for (s32 i = 0; i < 10; ++i) {
					if ((g_NW_GameSettings->playerClients[i] != 0xff && (u8)g_NW_GameSettings->playerTeams[i] == team) ||
						((u8)g_nwInfo.deletedPlayerName[i][0] > 0 && (u8)g_nwInfo.deletedPlayerTeam[i] == team))
						teamHoldTime += g_GameControllerData.playerStats.kingHillHoldTime[i];
				}
				GUI_SetMPTeamScore(team, (s32)teamHoldTime);
			}
		} else {
			for (s32 i = 0; i < 10; ++i) {
				if (g_NW_GameSettings->playerClients[i] != 0xff && g_Hero[i])
					GUI_SetMPTeamScore(g_Hero[i]->mpTeam, (s32)g_GameControllerData.playerStats.kingHillHoldTime[i]);
			}
		}
	} else if (((u8 *)g_NW_GameOptions->gameFlags)[0x19] || gameType == 2 || gameType == 4) {
		if (g_NW_GameOptions->gameFlags[0x22] && !g_NW_GameOptions->gameFlags[0x32]) {
			for (s32 team = 0; team < 10; ++team) {
				s32 teamScore = 0;
				for (s32 i = 0; i < 10; ++i) {
					if ((g_NW_GameSettings->playerClients[i] != 0xff && (u8)g_NW_GameSettings->playerTeams[i] == team) ||
						((u8)g_nwInfo.deletedPlayerName[i][0] > 0 && (u8)g_nwInfo.deletedPlayerTeam[i] == team))
						teamScore += GB_GetPlayerScore(i);
				}
				GUI_SetMPTeamScore(team, teamScore);
			}
		} else {
			for (s32 i = 0; i < 10; ++i) {
				if (g_NW_GameSettings->playerClients[i] != 0xff && g_Hero[i])
					GUI_SetMPTeamScore(GetJuggSafeTeam(g_Hero[i]), GB_GetPlayerScore(i));
			}
		}
	} else if (((u8 *)g_NW_GameOptions->gameFlags)[0x1a] || gameType == 1) {
		for (s32 i = 0; i < 10; ++i)
			GUI_SetMPTeamScore(i, g_GameControllerData.teamStats.flagCaptureCounts[i]);
	}
}
