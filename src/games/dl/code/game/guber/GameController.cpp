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
/* FUN_00542168 is compiled from updateGameController.c. */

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

/* FUN_00544548 is compiled from gameControllerEndGame.c. */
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

/* GB_GetResurrectionSpot is compiled from getResurrectionSpot.c. */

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
