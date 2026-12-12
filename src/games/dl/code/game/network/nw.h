#ifndef NETWORK_NW_H
#define NETWORK_NW_H

#include "types.h"

#include "../../medius/MediusClientLibrary/src/MediusRequests.h"

// Recovered data layouts from dltypes.txt and the prototype sources.
// Sizes/offsets use the PS2 ABI. See DOCS/types/RECOVERED_TYPES.md.

typedef struct { // 0x8c
    /* 0x00 */ short int ranksToLevels[10];
    /* 0x14 */ short int m_dropPenaltyStart;
    /* 0x16 */ short int m_linkDirtyMax;
    /* 0x18 */ short int m_linkDirtyShortTermMax;
    /* 0x1a */ short int m_dropTo30;
    /* 0x1c */ short int m_perPlayer;
    /* 0x1e */ short int m_perPlayerSiege;
    /* 0x20 */ short int m_hasHeadset;
    /* 0x22 */ short int m_perWeapon[9];
    /* 0x34 */ short int m_perVehicle[4];
    /* 0x3c */ short int m_perLevel[12];
    /* 0x54 */ short int m_perMajorMode[5];
    /* 0x60 */ float m_RANK_SPREAD;
    /* 0x64 */ float m_RANK_DIFF_LOW_CLAMP;
    /* 0x68 */ float m_RANK_DIFF_HIGH_CLAMP;
    /* 0x6c */ float m_RANK_VALUE;
    /* 0x70 */ float m_MIN_LOSE;
    /* 0x74 */ float m_MIN_LOSE_SPREAD;
    /* 0x78 */ float m_MAX_WIN_SPREAD;
    /* 0x7c */ float m_MAX_SCORE;
    /* 0x80 */ float m_DAMP_WINNING_LOW_CLAMP;
    /* 0x84 */ float m_MIN_ALWAYS_POSITIVE_RANK_DELTA;
    /* 0x88 */ float m_MAX_ADD_TO_RANK;
} tNW_DownloadedTweaks;

typedef struct { // 0x34
    /* 0x00 */ unsigned int crc;
    /* 0x04 */ int rank[6];
    /* 0x1c */ int padding[1];
    /* 0x20 */ char headsetAttached;
    /* 0x21 */ char isClanLeader;
    /* 0x22 */ char hasLocalPlayer;
    /* 0x23 */ char pad;
    /* 0x24 */ int clanID;
    /* 0x28 */ int totalGamesWithCheaters;
    /* 0x2c */ int consecutiveGamesWithCheaters;
    /* 0x30 */ char lastGameHadCheater;
} tNW_PlayerInfoStats;

typedef struct { // 0x8
    /* 0x0 */ int m_id;
    /* 0x4 */ int m_timeout;
} tReservations;

typedef struct NetTypeConnectionInfo *HDME;
typedef void (*tNW_GuiCallbackPtr)();

typedef struct { // 0x1c
    /* 0x00 */ HDME ConnectionHandle;
    /* 0x04 */ unsigned char Severity;
    /* 0x08 */ int eEncodingType;
    /* 0x0c */ int eLanguageType;
    /* 0x10 */ unsigned char bEndOfMessage;
    /* 0x12 */ unsigned short nMessageLength;
    /* 0x14 */ unsigned char *pMessage;
    /* 0x18 */ void *pUserData;
} NetTypeSystemMessageData;

typedef struct { // 0x420
    /* 0x000 */ unsigned char bDirty;
    /* 0x004 */ NetTypeSystemMessageData systemMessage;
    /* 0x020 */ unsigned char systemMessageText[1024];
} MediusSystemMessageEntry;

typedef struct { // 0x1a0
    /* 0x000 */ char MessageID[21];
    /* 0x018 */ int StatusCode;
    /* 0x01c */ int ApplicationID;
    /* 0x020 */ int MinPlayers;
    /* 0x024 */ int MaxPlayers;
    /* 0x028 */ int GameLevel;
    /* 0x02c */ int PlayerSkillLevel;
    /* 0x030 */ int PlayerCount;
    /* 0x034 */ char GameStats[256];
    /* 0x134 */ char GameName[64];
    /* 0x174 */ int RulesSet;
    /* 0x178 */ int GenericField1;
    /* 0x17c */ int GenericField2;
    /* 0x180 */ int GenericField3;
    /* 0x184 */ int GenericField4;
    /* 0x188 */ int GenericField5;
    /* 0x18c */ int GenericField6;
    /* 0x190 */ int GenericField7;
    /* 0x194 */ int GenericField8;
    /* 0x198 */ int WorldStatus;
    /* 0x19c */ int GameHostType;
} MediusGameInfoResponse;

typedef struct { // 0x6c
    /* 0x00 */ char strTournName[16];
    /* 0x10 */ char team1Name[24];
    /* 0x28 */ char team2Name[24];
    /* 0x40 */ char roundStartTimeString[36];
    /* 0x64 */ unsigned int roundStartTime;
    /* 0x68 */ unsigned int tournId;
} TourneyRoundInfo;

// Retail inserts 4 bytes before NetFrameTime; the 8-byte tail padding absorbs them, so the size stays 0x1680
// (the 0x1684 symbol spacing before the next global is alignment padding).
typedef struct tNW_Info { // 0x1680
	/* 0x0000 */ int State;
	/* 0x0004 */ unsigned int UniqueIdCnt;
	/* 0x0008 */ HDME MyConnectionIndex;
	/* 0x000c */ HDME MediusConnectionIndex;
	/* 0x0010 */ int MyClientIndex;
	/* 0x0014 */ int NumLocalPlayers;
	/* 0x0018 */ int NumLocalBots;
	/* 0x001c */ int NumClients;
	/* 0x0020 */ int NumPlayers;
	/* 0x0024 */ int MaxPlayers;
	/* 0x0028 */ int kbd_device;
	/* 0x002c */ int MyTeam;
	/* 0x0030 */ int MySkin;
	/* 0x0034 */ int MyAccountId;
	/* 0x0038 */ int GameSequenceNumber;
	/* 0x003c */ int NumReservations;
	/* 0x0040 */ tReservations Reservations[10];
	/* 0x0090 */ int LeaderPartyIDs[10];
	/* 0x00b8 */ unsigned char IsClanChallenge;
	/* 0x00bc */ int *mpIgnoreListNumEntries;
	/* 0x00c0 */ int *mpIgnoreListEntries;
	/* 0x00c4 */ char MySessionKey[17];
	/* 0x00d8 */ int MyClanId;
	/* 0x00dc */ char MyClanName[33];
	/* 0x00fd */ unsigned char ClanLeader;
	/* 0x00fe */ char MyUserName[15];
	/* 0x010d */ char MyPassword[15];
	/* 0x011c */ int MyAccountCityId;
	/* 0x0120 */ unsigned char MyLicenseAccepted;
	/* 0x0124 */ int MyMediusWorldId;
	/* 0x0128 */ int MyRoomWorldId;
	/* 0x012c */ int MyCityWorldId;
	/* 0x0130 */ unsigned int lastMediusServerTimeT;
	/* 0x0138 */ long lastMediusServerTimeReceived;
	/* 0x0140 */ unsigned int TourneyRoundBeginTime;
	/* 0x0144 */ char MyTag[5];
	/* 0x0149 */ char MyIp[20];
	/* 0x0160 */ tNW_PlayerInfoStats MyStats;
	/* 0x0194 */ char MyStatsHaveDropPenalty;
	/* 0x0195 */ char IsGameRanked;
	/* 0x0198 */ int GameLevel;
	/* 0x019c */ char GameName[64];
	/* 0x01dc */ char GamePassword[32];
	/* 0x01fc */ int PartyMemberIDs[4];
	/* 0x020c */ int PartyRoomID;
	/* 0x0210 */ int PartyID;
	/* 0x0214 */ int unk214; /* retail-only: GameName stays at 0x19c but NetFrameTime is at 0x218 and ClientIndex at 0x228 */
	/* 0x0218 */ int NetFrameTime;
	/* 0x021c */ int LastTrueNetFrameTime;
	/* 0x0220 */ int JoinGameTime;
	/* 0x0224 */ unsigned char ezNetCnfLoaded;
	/* 0x0225 */ unsigned char INukedTheMicroCode;
	/* 0x0228 */ int ClientIndex[10];
	/* 0x0250 */ unsigned char SessionMaster;
	/* 0x0251 */ unsigned char newSessionMaster;
	/* 0x0254 */ int SessionMasterClientIndex;
	/* 0x0258 */ int onlyLocalPlayers;
	/* 0x025c */ int originalOnlyLocalPlayers;
	/* 0x0260 */ unsigned char m_bPeer2PeerGame;
	/* 0x0261 */ unsigned char m_bUseEncryption;
	/* 0x0262 */ unsigned char m_bZeroAggregation;
	/* 0x0263 */ char m_UseAuxUdp;
	/* 0x0264 */ unsigned char m_bHardwarePresent;
	/* 0x0265 */ unsigned char m_bVoiceEnabled;
	/* 0x0266 */ char m_LobbyMUISIp[32];
	/* 0x0288 */ int m_LobbyMUISPort;
	/* 0x028c */ char m_LobbyMASIp[32];
	/* 0x02ac */ int m_LobbyMASPort;
	/* 0x02b0 */ int m_LastGameCreationTime;
	/* 0x02b4 */ tNW_GuiCallbackPtr m_GuiSetBusyCallback;
	/* 0x02b8 */ tNW_GuiCallbackPtr m_GuiRefreshCallback;
	/* 0x02bc */ int m_LastMediusError;
	/* 0x02c0 */ int m_LastMGCLError;
	/* 0x02c4 */ int m_LastNetError;
	/* 0x02c8 */ int m_LastMediusNetError;
	/* 0x02cc */ int m_LastGameServerNetError;
	/* 0x02d0 */ int m_NumConsecutiveNetErrors;
	/* 0x02d4 */ unsigned char m_bMediusInitialized;
	/* 0x02d5 */ unsigned char m_bMediusConnected;
	/* 0x02d6 */ unsigned char m_bMUISUpdate;
	/* 0x02d8 */ int m_LastMediusUpdateTime;
	/* 0x02dc */ int m_MoveGameWorldOnMe;
	/* 0x02e0 */ MediusGameInfoResponse m_GameInfo;
	/* 0x0480 */ unsigned char m_bForcePlayerReport;
	/* 0x0484 */ int m_LastPlayerReportTime;
	/* 0x0488 */ unsigned char m_bForceWorldReport;
	/* 0x048c */ int m_LastWorldReportTime;
	/* 0x0490 */ MediusWorldReport m_WorldReport;
	/* 0x0610 */ unsigned char m_bUpdateLadderStatsPending;
	/* 0x0614 */ int m_UpdateLadderStatsStatus;
	/* 0x0618 */ unsigned char m_bGetLadderStatsPending;
	/* 0x061c */ int *m_LadderStatDest;
	/* 0x0620 */ int m_GetLadderStatsStatus;
	/* 0x0624 */ unsigned char m_bUpdateClanStatsPending;
	/* 0x0628 */ int m_UpdateClanStatsStatus;
	/* 0x062c */ unsigned char m_bAccountUpdateStatsPending;
	/* 0x0630 */ int m_AccountUpdateStatsStatus;
	/* 0x0634 */ unsigned char m_bWaitingForJoinResponse;
	/* 0x0638 */ int m_JoinResponse;
	/* 0x063c */ short superCheat;
	/* 0x0640 */ int TimeBanditsHack;
	/* 0x0644 */ int sendMessageToPlayerClient[10];
	/* 0x066c */ int sendMessageData[10];
	/* 0x0694 */ int receivedMessage;
	/* 0x0698 */ int receivedMessageData;
	/* 0x069c */ int receivedMessagePlayerIdx;
	/* 0x06a0 */ int m_LastPacketReceived[10];
	/* 0x06c8 */ unsigned char m_bSessionMasterLagging;
	/* 0x06c9 */ char m_ClientIndexRemapper[256];
	/* 0x07cc */ int m_LastUdpPacketReceived[10];
	/* 0x07f4 */ int m_LastUdpPacketReceivedFromAnyone;
	/* 0x07f8 */ char m_RussiaHouseTransportFlagHack;
	/* 0x07f9 */ char playerHasBeenDeleted[10];
	/* 0x0803 */ char deletedPlayerName[10][16];
	/* 0x08a3 */ char deletedPlayerTeam[10];
	/* 0x08b0 */ int deletedPlayerAccountId[10];
	/* 0x08d8 */ MediusSystemMessageEntry SystemMessageQueue[3];
	/* 0x1538 */ int myUDPBindPort;
	/* 0x153c */ TourneyRoundInfo tourneyRoundInfo;
	/* 0x15a8 */ unsigned char tourneyYouAreEliminated;
	/* 0x15ac */ int m_BlockedPlayers[16];
	/* 0x15ec */ int m_BlockedPlayerQueueIdx;
	/* 0x15f0 */ tNW_DownloadedTweaks DLTweaks;
	/* 0x167c */ unsigned char fastNwUpdate;
} tNW_Info;


typedef struct nwGameOptions { // 0x58, PS2 ABI
	/* 0x00 */ signed char gameFlags[59];
	/* 0x3c */ u32 weaponFlags;
	/* 0x40 */ signed char pointValues[11];
	/* 0x4b */ u8 upgradeTimerMultipliers[11];
} nwGameOptions_t;

struct tNW_GameSettings { // 0x1c4
	/* 0x000 */ char playerNames[10][16];
	/* 0x0a0 */ char playerClanTags[10][8];
	/* 0x0f0 */ char playerSkins[10];
	/* 0x0fa */ char playerTeams[10];
	/* 0x104 */ unsigned char playerClients[10];
	/* 0x10e */ char playerState[10];
	/* 0x118 */ char playerTypes[10];
	/* 0x124 */ float playerRank[10];
	/* 0x14c */ float playerRankDeviation[10];
	/* 0x174 */ int accountIds[10];
	/* 0x19c */ int gameStartTime;
	/* 0x1a0 */ int gameLoadStartTime;
	/* 0x1a4 */ short gameLevel;
	/* 0x1a6 */ char numPlayers;
	/* 0x1a7 */ char superCheat;
	/* 0x1a8 */ char numPlayersAtStart;
	/* 0x1a9 */ char gameRules;
	/* 0x1aa */ char gameType;
	/* 0x1ac */ unsigned short playerHeadSet;
	/* 0x1ae */ char playerNamesOn;
	/* 0x1af */ char teamSpawnPtIdx[10];
	/* 0x1bc */ unsigned int spawnSeed;
	/* 0x1c0 */ int netObjectIndex;
};
#endif
