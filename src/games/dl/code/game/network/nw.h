#ifndef NETWORK_NW_H
#define NETWORK_NW_H

#include "types.h"

#include "../../medius/MediusClientLibrary/src/MediusRequests.h"

// Recovered data layouts from dltypes.txt and the prototype sources.
// Sizes/offsets use the PS2 ABI. See DOCS/types/RECOVERED_TYPES.md.

typedef struct { unsigned int key[16]; } RSA_KEY;
typedef struct NetTypeConnectionInfo *HDME;
typedef struct { RSA_KEY publicKey; RSA_KEY privateKey; } RSA_KEYPAIR;

typedef struct { // 0x10
    /* 0x0 */ unsigned int UdpBindPort;
    /* 0x4 */ unsigned int UPnPMemoryCeiling;
    /* 0x8 */ int bEnableLANBroadcastComms;
    /* 0xc */ unsigned int GlobalBufferPoolSize;
} NetUsePeerToPeerInParams;

typedef struct { // 0x14
    /* 0x00 */ unsigned int MaxStructures;
    /* 0x04 */ unsigned int MaxFieldsPerStructure;
    /* 0x08 */ unsigned int MaxObjects;
    /* 0x0c */ unsigned int MaxDataStreamTypes;
    /* 0x10 */ unsigned int MaxDataStreams;
} NetUseObjectsInParams;

typedef void *(*NetMallocCallback)(s32);
typedef void *(*NetReallocCallback)(void *, s32);
typedef void (*NetFreeCallback)(void *);

typedef struct { // 0xc
    /* 0x0 */ NetMallocCallback pfMallocCallback;
    /* 0x4 */ NetReallocCallback pfReallocCallback;
    /* 0x8 */ NetFreeCallback pfFreeCallback;
} NetMemoryCallbackParams;

typedef enum {
    NetConnectivityNone = 0,
    NetConnectivityInternet = 1,
    NetConnectivityLAN = 2,
    ExtraNetConnectivityType = -1
} NetConnectivityType;

typedef struct {
    /* 0x0 */ int CharacterEncodingType;
    /* 0x4 */ int LanguageType;
} NetLocalizationParams;

typedef void (*NetTypeSystemMessageCallback)(void *);

typedef struct { // 0x6c
    /* 0x00 */ int bDefaultSet;
    /* 0x04 */ NetLocalizationParams Localization;
    /* 0x0c */ int ApplicationID;
    /* 0x10 */ unsigned char ApplicationName[72];
    /* 0x58 */ RSA_KEYPAIR *pLocalKeyPair;
    /* 0x5c */ RSA_KEYPAIR *pApplicationKeyPair;
    /* 0x60 */ NetConnectivityType ConnectivityType;
    /* 0x64 */ NetTypeSystemMessageCallback pfSystemMessageCallback;
    /* 0x68 */ void *pSystemMessageCallbackData;
} NetInitializeInParams;

typedef enum {
    NetErrorNone = 0,
    ExtraNetErrorCode = 16777215
} NetErrorCode;

typedef struct { // 0x18
    /* 0x00 */ int bIsSet;
    /* 0x04 */ NetErrorCode ErrorCode;
    /* 0x08 */ char szVersion[16];
} NetInitializeOutParams;

typedef struct stAudioControlDmeObject { // 0x4
    /* 0x0 */ int bGlobalChatEnabled;
} stAudioControlDmeObject;

typedef struct stAudioInfo { // 0x28
    /* 0x00 */ int eAudioRecordingState;
    /* 0x04 */ int bAudioPlaying;
    /* 0x08 */ int iAudioType;
    /* 0x0c */ int iClientIndexPlaying;
    /* 0x10 */ int iTickRecord;
    /* 0x14 */ int iJoinedChannel;
    /* 0x18 */ stAudioControlDmeObject *pstSharedAudioControlObject;
    /* 0x1c */ int bAudioObjectCreated;
    /* 0x20 */ int iAudioObjectIndex;
    /* 0x24 */ int iMyClientIndex;
} stAudioInfo;

typedef struct lgAudSamplingRequest { // 0x6
    /* 0x0 */ unsigned char Channels;
    /* 0x1 */ unsigned char BitResolution;
    /* 0x2 */ unsigned short SamplingRate;
    /* 0x4 */ unsigned short BufferMilliseconds;
} lgAudSamplingRequest;

typedef struct lgAudOpenParam { // 0xe
    /* 0x0 */ unsigned char Mode;
    /* 0x2 */ lgAudSamplingRequest RecordingFormat;
    /* 0x8 */ lgAudSamplingRequest PlaybackFormat;
} lgAudOpenParam;

typedef enum {
    eCOMMON_RESULT_OK = 0,
    eCOMMON_RESULT_ERROR = 1,
    eCOMMON_RESULT_INVALID_PARAM = 2,
    eCOMMON_RESTUL_EXTRA = 16777215
} eCOMMON_RESULT;

typedef enum {
    NetAddressNone = 0,
    NetAddressTypeExternal = 1,
    NetAddressTypeInternal = 2,
    NetAddressTypeNATService = 3,
    NetAddressTypeBinaryExternal = 4,
    NetAddressTypeBinaryInternal = 5,
    NetAddressTypeBinaryExternalVport = 6,
    NetAddressTypeBinaryInternalVport = 7,
    NetAddressTypeBinaryNATServices = 8,
    ExtraNetAddressType = -1
} NetAddressType;

typedef struct NetAddress { // 0x18
    /* 0x00 */ NetAddressType AddressType;
    /* 0x04 */ char Address[16];
    /* 0x14 */ unsigned int Port;
} NetAddress;

typedef struct NetAddressList { // 0x30
    /* 0x00 */ NetAddress aAddressList[2];
} NetAddressList;

typedef enum {
    NetConnectionNone = 0,
    NetConnectionTypeClientServerTCP = 1,
    NetConnectionTypePeerToPeerUDP = 2,
    NetConnectionTypeClientServerTCPAuxUDP = 3,
    NetConnectionTypeClientListenerTCP = 4,
    ExtraNetConnectionType = 16777215
} NetConnectionType;

typedef struct NetConnectionInfo { // 0x9c
    /* 0x00 */ NetConnectionType Type;
    /* 0x04 */ NetAddressList AddressList;
    /* 0x34 */ int WorldID;
    /* 0x38 */ RSA_KEY ServerKey;
    /* 0x78 */ char aSessionKey[17];
    /* 0x89 */ char aAccessKey[17];
} NetConnectionInfo;

typedef enum {
    WorldInactive = 0,
    WorldStaging = 1,
    WorldActive = 2,
    WorldClosed = 3,
    WorldPendingCreation = 4,
    WorldPendingConnectToGame = 5,
    ExtraMediusWorldStatus = 16777215
} MediusWorldStatus;

typedef enum {
    MGCL_ALERT_NONE = 0,
    MGCL_ALERT_LOW = 1,
    MGCL_ALERT_MID = 2,
    MGCL_ALERT_HIGH = 3,
    ExtraMGCLAlertCode = 16777215
} MGCL_ALERT_LEVEL;

typedef enum {
    MGCL_SUCCESS = 0,
    MGCL_CONNECTION_ERROR = -1,
    MGCL_CONNECTION_FAILED = -2,
    MGCL_DISCONNECT_FAILED = -3,
    MGCL_NOT_CONNECTED = -4,
    MGCL_SEND_FAILED = -5,
    MGCL_INITIALIZATION_FAILED = -6,
    MGCL_SHUTDOWN_ERROR = -7,
    MGCL_NETWORK_ERROR = -8,
    MGCL_AUTHENTICATION_FAILED = -9,
    MGCL_SESSIONBEGIN_FAILED = -10,
    MGCL_SESSIONEND_FAILED = -11,
    MGCL_UNSUCCESSFUL = -12,
    MGCL_INVALID_ARG = -13,
    MGCL_NATRESOLVE_FAILED = -14,
    MGCL_GAME_NAME_EXISTS = -15,
    MGCL_WORLDID_INUSE = -16,
    MGCL_DME_ERROR = -17,
    MGCL_CALL_MGCL_CLOSE_BEFORE_REINITIALIZING = -18,
    MGCL_NUM_GAME_WORLDS_PER_LOBBY_WORLD_EXCEEDED = -19,
    ExtraMGCLStatusCode = 16777215
} MGCL_ERROR_CODE;

typedef struct MediusServerReportType { // 0x20
    /* 0x00 */ char SessionKey[17];
    /* 0x12 */ short int MaxWorlds;
    /* 0x14 */ short int MaxPlayersPerWorld;
    /* 0x16 */ short int ActiveWorldCount;
    /* 0x18 */ short int TotalActivePlayers;
    /* 0x1c */ MGCL_ALERT_LEVEL AlertLevel;
} MediusServerReportType;

typedef struct tNW_MGCL_Data { // 0x188
    /* 0x000 */ unsigned char m_bMGCL_API_Initialized;
    /* 0x001 */ char m_MGCLSessionKey[17];
    /* 0x012 */ unsigned char m_bDone_MGCLConnect1_MAS;
    /* 0x013 */ unsigned char m_bDone_MGCLConnect2_MPS;
    /* 0x014 */ unsigned char m_bDone_MGCLSessionBegin;
    /* 0x015 */ unsigned char m_bDone_MGCLSessionEnd;
    /* 0x016 */ unsigned char m_bDone_MGCLAuthenticationSend;
    /* 0x018 */ int m_iDone_MGCLCreateGameOnSelf;
    /* 0x01c */ int m_iDone_MGCLEndGameOnSelf;
    /* 0x020 */ unsigned char m_bMGCL_CurrentHost;
    /* 0x021 */ unsigned char m_bMGCL_Connected;
    /* 0x022 */ unsigned char m_bForceSendMGCLReport;
    /* 0x023 */ unsigned char m_bSecurityDisabled;
    /* 0x024 */ char m_HostServer0_IP[32];
    /* 0x044 */ char m_HostServer0_Port[32];
    /* 0x064 */ char m_HostServer1_IP[32];
    /* 0x084 */ char m_HostServer1_Port[32];
    /* 0x0a4 */ int m_HostServer_WorldID;
    /* 0x0a8 */ unsigned char m_timerStarted;
    /* 0x0ac */ unsigned int m_timerStart;
    /* 0x0b0 */ unsigned int m_time_LastServerReportSent;
    /* 0x0b4 */ unsigned int m_time_LastPlayerReportSent;
    /* 0x0b8 */ unsigned int m_time_LastWorldReportSent;
    /* 0x0bc */ int m_MediusWorldID;
    /* 0x0c0 */ int m_regionId;
    /* 0x0c4 */ MediusWorldStatus m_WorldStatus;
    /* 0x0c8 */ int m_MediusServerResponse;
    /* 0x0cc */ NetConnectionInfo netConnectInfo_ForMPS;
    /* 0x168 */ MediusServerReportType serverReport;
} tNW_MGCL_Data;

typedef enum {
    NetStreamMediaAudioTypeRAW = 0,
    NetStreamMediaAudioTypeCUSTOM = 1,
    NetStreamMediaAudioTypeGSM = 2,
    NetStreamMediaAudioTypeLPC = 3,
    NetStreamMediaAudioTypeLPC10 = 4,
    ExtraNetStreamMediaAudioType = 16777215
} NetStreamMediaAudioType;

typedef struct NetStreamMediaAudioPlayData { // 0x18
    /* 0x00 */ NetStreamMediaAudioType AudioType;
    /* 0x04 */ int ClientIndex;
    /* 0x08 */ unsigned char *pBuffer;
    /* 0x0c */ unsigned int BufSize;
    /* 0x10 */ unsigned int BytesRead;
    /* 0x14 */ void *pUserData;
} NetStreamMediaAudioPlayData;

typedef struct NetStreamMediaAudioRecordData { // 0x18
    /* 0x00 */ NetStreamMediaAudioType AudioType;
    /* 0x04 */ unsigned char *pBuffer;
    /* 0x08 */ unsigned int BufSize;
    /* 0x0c */ unsigned int BytesStored;
    /* 0x10 */ char TransportFlags;
    /* 0x14 */ void *pUserData;
} NetStreamMediaAudioRecordData;

typedef struct NetStreamMediaChannelInfo { // 0xc
    /* 0x0 */ HDME ConnectionHandle;
    /* 0x4 */ unsigned int ChannelNum;
    /* 0x8 */ unsigned int ClientCount;
} NetStreamMediaChannelInfo;

typedef struct NetStreamMediaChannelStateData { // 0x4
    /* 0x0 */ int bCanRecord;
} NetStreamMediaChannelStateData;

typedef struct NetAudioDataCharacteristics { // 0x18
    /* 0x00 */ int nChannelsIn;
    /* 0x04 */ int nBitsPerSampleIn;
    /* 0x08 */ int nSampleRateIn;
    /* 0x0c */ int nChannelsOut;
    /* 0x10 */ int nBitsPerSampleOut;
    /* 0x14 */ int nSampleRateOut;
} NetAudioDataCharacteristics;

typedef enum {
    NetStreamMediaGridTypeRelay = 0,
    NetStreamMediaGridTypeDirect = 1,
    ExtraNetStreamMediaGridType = 16777215
} NetStreamMediaGridType;

typedef void (*NetTypeStreamMediaAudioRecordCallback)(NetStreamMediaAudioRecordData *);
typedef void (*NetTypeStreamMediaAudioPlayCallback)(NetStreamMediaAudioPlayData *);
typedef void (*NetTypeStreamMediaVideoRecordCallback)(void);
typedef void (*NetTypeStreamMediaVideoPlayCallback)(void);
typedef void (*NetTypeStreamMediaCustomVideoRecordCallback)(void);
typedef void (*NetTypeStreamMediaCustomVideoPlayCallback)(void);

typedef struct NetStreamMediaParams { // 0x70
    /* 0x00 */ int bDefaultSet;
    /* 0x04 */ int bUseStreamMedia;
    /* 0x08 */ unsigned int NumChannels;
    /* 0x0c */ unsigned int MaxIncomingAudioStreams;
    /* 0x10 */ unsigned int RecordNoDataTimeout;
    /* 0x14 */ unsigned int SendBufferSize;
    /* 0x18 */ unsigned int RecvBufferSize;
    /* 0x1c */ NetStreamMediaGridType GridType;
    /* 0x20 */ NetAudioDataCharacteristics AudioDataCharacteristics;
    /* 0x38 */ NetTypeStreamMediaAudioRecordCallback pfAudioRecordCallback;
    /* 0x3c */ void *pAudioRecordCallbackData;
    /* 0x40 */ NetTypeStreamMediaAudioPlayCallback pfAudioPlayCallback;
    /* 0x44 */ void *pAudioPlayCallbackData;
    /* 0x48 */ struct { int XSize; int YSize; } VideoDataCharacteristics;
    /* 0x50 */ NetTypeStreamMediaVideoRecordCallback pfVideoRecordCallback;
    /* 0x54 */ void *pVideoRecordCallbackData;
    /* 0x58 */ NetTypeStreamMediaVideoPlayCallback pfVideoPlayCallback;
    /* 0x5c */ void *pVideoPlayCallbackData;
    /* 0x60 */ NetTypeStreamMediaCustomVideoRecordCallback pfCustomVideoRecordCallback;
    /* 0x64 */ void *pCustomVideoRecordCallbackData;
    /* 0x68 */ NetTypeStreamMediaCustomVideoPlayCallback pfCustomVideoPlayCallback;
    /* 0x6c */ void *pCustomVideoPlayCallbackData;
} NetStreamMediaParams;

typedef struct tNW_PlayerHasHeadSetMessage { // 0x4
    /* 0x0 */ int hasHeadSet;
} tNW_PlayerHasHeadSetMessage;

typedef struct NCI_CODEC_IO_BLOCK { // 0x18
    /* 0x00 */ short int *pPCMBuffer;
    /* 0x04 */ short unsigned int wSamplesInPCMBuffer;
    /* 0x08 */ unsigned char *pNellyBuffer;
    /* 0x0c */ short unsigned int wNellyBufferSize;
    /* 0x0e */ short unsigned int wNellyBufferReadByteOffset;
    /* 0x10 */ unsigned char chNellyBufferReadBitOffset;
    /* 0x12 */ short unsigned int wNellyBufferWriteByteOffset;
    /* 0x14 */ unsigned char chNellyBufferWriteBitOffset;
} NCI_CODEC_IO_BLOCK;

typedef struct NCI_CODEC_INFO_BLOCK { // 0x70
    /* 0x00 */ short unsigned int wNCIVersion;
    /* 0x02 */ char sCodecVersion[32];
    /* 0x28 */ long unsigned int dwCodecClassID;
    /* 0x30 */ long unsigned int dwCodecID;
    /* 0x38 */ short unsigned int wSamplingRate;
    /* 0x3a */ short unsigned int wNumBitsPerSample;
    /* 0x3c */ short unsigned int wNumSamplesPerFrame;
    /* 0x3e */ short unsigned int wNumChannels;
    /* 0x40 */ short unsigned int wInterleaveBlockSize;
    /* 0x48 */ long unsigned int dwBitRate;
    /* 0x50 */ long unsigned int dwMinPacketBits;
    /* 0x58 */ long unsigned int dwAvgPacketBits;
    /* 0x60 */ long unsigned int dwMaxPacketBits;
    /* 0x68 */ short unsigned int wNumPrimeFlushFrames;
    /* 0x6a */ short unsigned int wNumPrimeFlushSamples;
} NCI_CODEC_INFO_BLOCK;

typedef struct NMS { // 0x70
    /* 0x00 */ void *pEncoderMem;
    /* 0x04 */ void *pDecoderMem1;
    /* 0x08 */ void *pDecoderMem2;
    /* 0x0c */ void *pDecoderMem3;
    /* 0x10 */ NCI_CODEC_IO_BLOCK IOBlockEncode;
    /* 0x28 */ NCI_CODEC_IO_BLOCK IOBlockDecode[3];
} NMS;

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
    /* 0x8c */ unsigned int pad8c;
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

typedef void (*tNW_MediusCallback)(void *, void *);

typedef struct tNW_MediusCallbacks { // 0x16c, retail inserts an extra callback slot before the prototype layout
	/* 0x000 */ tNW_MediusCallback m_RetailExtraCallback0;
	/* 0x004 */ tNW_MediusCallback m_AccountChangePasswordCallback;
	/* 0x008 */ tNW_MediusCallback m_AccountCreateCallback;
	/* 0x00c */ tNW_MediusCallback m_AccountDeleteCallback;
	/* 0x010 */ tNW_MediusCallback m_AccountGetIDCallback;
	/* 0x014 */ tNW_MediusCallback m_AccountLoginCallback;
	/* 0x018 */ tNW_MediusCallback m_AccountLogoutCallback;
	/* 0x01c */ tNW_MediusCallback m_BinaryMsgCallback;
	/* 0x020 */ tNW_MediusCallback m_BuddyAddBuddyCallback;
	/* 0x024 */ tNW_MediusCallback m_BuddyGetBuddyListCallback;
	/* 0x028 */ tNW_MediusCallback m_BuddyRemoveBuddyCallback;
	/* 0x02c */ tNW_MediusCallback m_ChatCallback;
	/* 0x030 */ tNW_MediusCallback m_ClanByIDCallback;
	/* 0x034 */ tNW_MediusCallback m_ClanByNameCallback;
	/* 0x038 */ tNW_MediusCallback m_ClanConfirmChallengeCallback;
	/* 0x03c */ tNW_MediusCallback m_ClanCreateClanCallback;
	/* 0x040 */ tNW_MediusCallback m_ClanDeleteMessageCallback;
	/* 0x044 */ tNW_MediusCallback m_ClanDisbandClanCallback;
	/* 0x048 */ tNW_MediusCallback m_ClanGetAllMessagesCallback;
	/* 0x04c */ tNW_MediusCallback m_ClanGetChallengeHistoryListCallback;
	/* 0x050 */ tNW_MediusCallback m_ClanGetChallengeListCallback;
	/* 0x054 */ tNW_MediusCallback m_ClanGetClanInfoCallback;
	/* 0x058 */ tNW_MediusCallback m_ClanGetInvitesCallback;
	/* 0x05c */ tNW_MediusCallback m_ClanGetLadderListCallback;
	/* 0x060 */ tNW_MediusCallback m_ClanGetMembersCallback;
	/* 0x064 */ tNW_MediusCallback m_ClanGetMyMessagesCallback;
	/* 0x068 */ tNW_MediusCallback m_ClanGetSentInvitesCallback;
	/* 0x06c */ tNW_MediusCallback m_ClanInvitePlayerCallback;
	/* 0x070 */ tNW_MediusCallback m_ClanInviteResponseCallback;
	/* 0x074 */ tNW_MediusCallback m_ClanInviteRevokeCallback;
	/* 0x078 */ tNW_MediusCallback m_ClanLadderPositionCallback;
	/* 0x07c */ tNW_MediusCallback m_ClanModifyMessageCallback;
	/* 0x080 */ tNW_MediusCallback m_ClanRemovePlayerCallback;
	/* 0x084 */ tNW_MediusCallback m_ClanRespondToChallengeCallback;
	/* 0x088 */ tNW_MediusCallback m_ClanRevokeChallengeCallback;
	/* 0x08c */ tNW_MediusCallback m_ClanSendChallengeCallback;
	/* 0x090 */ tNW_MediusCallback m_ClanSendMessageCallback;
	/* 0x094 */ tNW_MediusCallback m_ClanTransferClanLeadershipCallback;
	/* 0x098 */ tNW_MediusCallback m_ClanUpdateClanTagCallback;
	/* 0x09c */ tNW_MediusCallback m_ErrorMessageCallback;
	/* 0x0a0 */ tNW_MediusCallback m_FileCloseCallback;
	/* 0x0a4 */ tNW_MediusCallback m_FileCreateCallback;
	/* 0x0a8 */ tNW_MediusCallback m_FileDeleteCallback;
	/* 0x0ac */ tNW_MediusCallback m_FileDownloadCallback;
	/* 0x0b0 */ tNW_MediusCallback m_FileListCallback;
	/* 0x0b4 */ tNW_MediusCallback m_FileUploadCallback;
	/* 0x0b8 */ tNW_MediusCallback m_GameAcquireGameInfoCallback;
	/* 0x0bc */ tNW_MediusCallback m_GameAcquireGamePlayersCallback;
	/* 0x0c0 */ tNW_MediusCallback m_GameHostP2PConnectCallback;
	/* 0x0c4 */ tNW_MediusCallback m_GameJoinCallback;
	/* 0x0c8 */ tNW_MediusCallback m_GameFindCallback;
	/* 0x0cc */ tNW_MediusCallback m_GameListClearFilterCallback;
	/* 0x0d0 */ tNW_MediusCallback m_GameListGetGameListCallback;
	/* 0x0d4 */ tNW_MediusCallback m_GameListSetFilterCallback;
	/* 0x0d8 */ tNW_MediusCallback m_GameRefreshGameInfoCallback;
	/* 0x0dc */ tNW_MediusCallback m_GameRefreshGamePlayersCallback;
	/* 0x0e0 */ tNW_MediusCallback m_GetTotalRankingsCallback;
	/* 0x0e4 */ tNW_MediusCallback m_IgnoreListAddToIgnoreListCallback;
	/* 0x0e8 */ tNW_MediusCallback m_IgnoreListGetIgnoreListCallback;
	/* 0x0ec */ tNW_MediusCallback m_IgnoreListRemoveFromIgnoreListCallback;
	/* 0x0f0 */ tNW_MediusCallback m_LadderGetLadderListCallback;
	/* 0x0f4 */ tNW_MediusCallback m_LadderPositionCallback;
	/* 0x0f8 */ tNW_MediusCallback m_LocationQueryLocationsCallback;
	/* 0x0fc */ tNW_MediusCallback m_LocationSelectLocationCallback;
	/* 0x100 */ tNW_MediusCallback m_MediusVersionCallback;
	/* 0x104 */ tNW_MediusCallback m_PlayerFindPlayerCallback;
	/* 0x108 */ tNW_MediusCallback m_PlayerGetPlayerInfoCallback;
	/* 0x10c */ tNW_MediusCallback m_RoomClearRoomFilterCallback;
	/* 0x110 */ tNW_MediusCallback m_RoomCreateCallback;
	/* 0x114 */ tNW_MediusCallback m_RoomGetInfoCallback;
	/* 0x118 */ tNW_MediusCallback m_RoomJoinCallback;
	/* 0x11c */ tNW_MediusCallback m_RoomRefreshPlayerListCallback;
	/* 0x120 */ tNW_MediusCallback m_RoomRefreshRoomListCallback;
	/* 0x124 */ tNW_MediusCallback m_RoomSetRoomFilterCallback;
	/* 0x128 */ tNW_MediusCallback m_SessionBeginCallback;
	/* 0x12c */ tNW_MediusCallback m_SessionEndCallback;
	/* 0x130 */ tNW_MediusCallback m_SessionGetUniversesCallback;
	/* 0x134 */ tNW_MediusCallback m_SessionGetUniverseNewsCallback;
	/* 0x138 */ tNW_MediusCallback m_SessionMediusConnectCallback;
	/* 0x13c */ tNW_MediusCallback m_SessionRemoteClientConnectCallback;
	/* 0x140 */ tNW_MediusCallback m_SessionRemoteClientDisconnectCallback;
	/* 0x144 */ tNW_MediusCallback m_SetLocalizationParametersCallback;
	/* 0x148 */ tNW_MediusCallback m_UtilChatToggleCallback;
	/* 0x14c */ tNW_MediusCallback m_UtilFilterCallback;
	/* 0x150 */ tNW_MediusCallback m_UtilGetPolicyCallback;
	/* 0x154 */ tNW_MediusCallback m_UtilGetSecurityCallback;
	/* 0x158 */ tNW_MediusCallback m_UtilMarkMessageCallback;
	/* 0x15c */ tNW_MediusCallback m_UtilRefreshAnnouncementListCallback;
	/* 0x160 */ tNW_MediusCallback m_UtilUpdateServerTimeCallback;
	/* 0x164 */ tNW_MediusCallback m_UtilSetAutoChatHistoryCallback;
	/* 0x168 */ tNW_MediusCallback m_RetailExtraCallback168;
} tNW_MediusCallbacks;

extern tNW_MediusCallbacks g_nwCallbacks __asm__("g_nwCallbacks");

typedef struct { // 0x8
    /* 0x0 */ int OldMediusWorldID;
    /* 0x4 */ int NewMediusWorldID;
} MediusReassignGameMediusWorldID;

typedef enum {
    eNW_STATE_NONE = 0,
    eNW_STATE_NETCONFIGED = 1,
    eNW_STATE_IRXLOADED = 2,
    eNW_STATE_INTERFACEUP = 3,
    eNW_STATE_LIBINITED = 4,
    eNW_STATE_NETREGISTERED = 5,
    eNW_STATE_CONNECTPENDING = 6,
    eNW_STATE_CONNECTSUCCESS = 7,
    eNW_STATE_CONNECTFAILURE = 8,
    eNW_STATE_JOINPENDING = 9,
    eNW_STATE_JOINSUCCESS = 10,
    eNW_STATE_JOINFAILURE = 11,
    eNW_STATE_FINAL = 12
} eNW_STATE;

// Retail inserts 4 bytes before NetFrameTime relative to the prototype layout.
typedef struct tNW_Info { // 0x1688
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
	/* 0x0195 */ u8 IsGameRanked;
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
	/* 0x07f8 */ unsigned char m_RussiaHouseTransportFlagHack;
	/* 0x07f9 */ unsigned char playerHasBeenDeleted[10];
	/* 0x0803 */ char deletedPlayerName[10][16];
	/* 0x08a3 */ unsigned char deletedPlayerTeam[10];
	/* 0x08b0 */ int deletedPlayerAccountId[10];
	/* 0x08d8 */ MediusSystemMessageEntry SystemMessageQueue[3];
	/* 0x1538 */ int myUDPBindPort;
	/* 0x153c */ TourneyRoundInfo tourneyRoundInfo;
	/* 0x15a8 */ unsigned char tourneyYouAreEliminated;
	/* 0x15ac */ int m_BlockedPlayers[16];
	/* 0x15ec */ int m_BlockedPlayerQueueIdx;
	/* 0x15f0 */ tNW_DownloadedTweaks DLTweaks;
	/* 0x1680 */ unsigned char fastNwUpdate;
	/* 0x1681 */ unsigned char m_bFlag1681;
} tNW_Info;

extern tNW_Info g_nwInfo __asm__("g_nwInfo");


typedef struct nwGameOptions { // 0x58, PS2 ABI
	/* 0x00 */ signed char gameFlags[59];
	/* 0x3c */ u32 weaponFlags;
	/* 0x40 */ signed char pointValues[11];
	/* 0x4b */ u8 upgradeTimerMultipliers[11];
} nwGameOptions_t;

struct tNW_GameSettings { // 0x1c4
	/* 0x000 */ char playerNames[10][16];
	/* 0x0a0 */ char playerClanTags[10][8];
	/* 0x0f0 */ unsigned char playerSkins[10];
	/* 0x0fa */ unsigned char playerTeams[10];
	/* 0x104 */ unsigned char playerClients[10];
	/* 0x10e */ unsigned char playerState[10];
	/* 0x118 */ unsigned char playerTypes[10];
	/* 0x124 */ float playerRank[10];
	/* 0x14c */ float playerRankDeviation[10];
	/* 0x174 */ int accountIds[10];
	/* 0x19c */ int gameStartTime;
	/* 0x1a0 */ int gameLoadStartTime;
	/* 0x1a4 */ short gameLevel;
	/* 0x1a6 */ unsigned char numPlayers;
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
typedef enum {
    NetObjectOwnershipNone = 0,
    NetObjectOwnershipGranted = 1,
    NetObjectOwnershipDenied = 2,
    NetObjectOwnershipNotShared = 3,
    NetObjectOwnershipShared = 4,
    ExtraNetObjectOwnershipType = -1
} NetObjectOwnershipType;

typedef struct { // 0xc
    /* 0x0 */ void (*pfTokenOwnershipNotifyCallback)(void *);
    /* 0x4 */ void *pTokenOwnershipNotifyCallbackData;
    /* 0x8 */ int bUseToken;
} NetTokenParams;

typedef void (*NetTypeConnectCallback)(void *);
typedef void (*NetTypeClientConnectCallback)(void *);
typedef void (*NetTypeCompletionCallback)(void *);
typedef void (*NetTypeRemoteClientEventCallback)(void *);
typedef void (*NetTypeSMChangeCallback)(void *);
typedef void (*NetTypeOwnershipUpdateCallback)(void *);
typedef NetObjectOwnershipType (*NetTypeOwnershipRequestCallback)(void *);
typedef void (*NetTypePeerToPeerHostChangeCallback)(void *);
typedef void (*NetTypeSystemStatusCallback)(void *);

typedef struct { // 0x14
    /* 0x00 */ HDME ConnectionHandle;
    /* 0x04 */ int ConnectStatus;
    /* 0x08 */ int FailureReason;
    /* 0x0c */ NetErrorCode ErrorCode;
    /* 0x10 */ void *pUserData;
} NetTypeConnectCallbackData;

typedef struct { // 0x18
    /* 0x00 */ HDME ConnectionHandle;
    /* 0x04 */ int ClientIndex;
    /* 0x08 */ char *ClientIpString;
    /* 0x0c */ int ClientStatus;
    /* 0x10 */ int UserSpecified;
    /* 0x14 */ void *pUserData;
} NetTypeClientConnectCallbackData;

typedef struct { // 0x10
    /* 0x0 */ int EventType;
    /* 0x4 */ HDME ConnectionHandle;
    /* 0x8 */ int ClientIndex;
    /* 0xc */ void *pUserData;
} NetRemoteClientEventData;

typedef struct { // 0xc
    /* 0x0 */ HDME ConnectionHandle;
    /* 0x4 */ int SMClientIndex;
    /* 0x8 */ void *pUserData;
} NetSMChangeData;

typedef struct { // 0x8
    /* 0x0 */ NetErrorCode Result;
    /* 0x4 */ void *pUserData;
} NetCompletionData;

typedef struct { // 0xc
    /* 0x0 */ int bIsSet;
    /* 0x4 */ NetErrorCode ErrorCode;
    /* 0x8 */ HDME ConnectionHandle;
} NetConnectOutParams;

typedef struct { // 0xc
    /* 0x0 */ int bIsSet;
    /* 0x4 */ NetErrorCode ErrorCode;
    /* 0x8 */ HDME ConnectionHandle;
} NetHostPeerToPeerOutParams;

typedef struct { // 0x8
    /* 0x0 */ int bIsSet;
    /* 0x4 */ NetErrorCode ErrorCode;
} NetJoinOutParams;

typedef struct { // 0x10
    /* 0x0 */ HDME ConnectionHandle;
    /* 0x4 */ int Reason;
    /* 0x8 */ NetTypeConnectCallback pfLocalDisconnectCallback;
    /* 0xc */ void *pUserData;
} NetDisconnectParams;

typedef struct NetConnectInParams { // 0x164
    /* 0x000 */ int bDefaultSet;
    /* 0x004 */ int MaxClients;
    /* 0x008 */ NetConnectionInfo ConnectionInfo;
    /* 0x0a4 */ NetTypeConnectCallback pfLocalConnectCallback;
    /* 0x0a8 */ void *pLocalConnectCallbackData;
    /* 0x0ac */ NetTypeConnectCallback pfLocalDisconnectCallback;
    /* 0x0b0 */ void *pLocalDisconnectCallbackData;
    /* 0x0b4 */ NetTypeClientConnectCallback pfRemoteClientConnectCallback;
    /* 0x0b8 */ void *pRemoteClientConnectCallbackData;
    /* 0x0bc */ NetTypeClientConnectCallback pfRemoteClientDisconnectCallback;
    /* 0x0c0 */ void *pRemoteClientDisconnectCallbackData;
    /* 0x0c4 */ NetTypePeerToPeerHostChangeCallback pfPeerToPeerHostChangeCallback;
    /* 0x0c8 */ void *pHostChangeCallbackData;
    /* 0x0cc */ NetTypeSystemStatusCallback pfSystemStatusCallback;
    /* 0x0d0 */ void *pSystemStatusCallbackData;
    /* 0x0d4 */ NetStreamMediaParams StreamMediaParams;
    /* 0x144 */ int UserSpecified;
    /* 0x148 */ int AuxUDPBindPort;
    /* 0x14c */ NetTokenParams TokenParams;
    /* 0x158 */ int bUseTimeBase;
    /* 0x15c */ unsigned int SendBufferSize;
    /* 0x160 */ unsigned int RecvBufferSize;
} NetConnectInParams;

typedef struct NetHostPeerToPeerInParams { // 0xc0
    /* 0x00 */ int bDefaultSet;
    /* 0x04 */ NetTypeConnectCallback pfLocalConnectCallback;
    /* 0x08 */ void *pLocalConnectCallbackData;
    /* 0x0c */ NetTypeConnectCallback pfLocalDisconnectCallback;
    /* 0x10 */ void *pLocalDisconnectCallbackData;
    /* 0x14 */ NetTypeClientConnectCallback pfRemoteClientConnectCallback;
    /* 0x18 */ void *pRemoteClientConnectCallbackData;
    /* 0x1c */ NetTypeClientConnectCallback pfRemoteClientDisconnectCallback;
    /* 0x20 */ void *pRemoteClientDisconnectCallbackData;
    /* 0x24 */ NetTypeSystemStatusCallback pfSystemStatusCallback;
    /* 0x28 */ void *pSystemStatusCallbackData;
    /* 0x2c */ unsigned int MaxClients;
    /* 0x30 */ NetStreamMediaParams StreamMediaParams;
    /* 0xa0 */ int UserSpecified;
    /* 0xa4 */ int bEnabDisconnectFwd;
    /* 0xa8 */ NetTokenParams TokenParams;
    /* 0xb4 */ int bUseTimeBase;
    /* 0xb8 */ unsigned int SendBufferSize;
    /* 0xbc */ unsigned int RecvBufferSize;
} NetHostPeerToPeerInParams;

typedef struct { // 0x48
    /* 0x00 */ int bDefaultSet;
    /* 0x04 */ HDME ConnectionHandle;
    /* 0x08 */ char szClientName[12];
    /* 0x14 */ int NetObjectCount;
    /* 0x18 */ int DataStreamCount;
    /* 0x1c */ int SessionMasterStatus;
    /* 0x20 */ NetTypeCompletionCallback pfLocalJoinCallback;
    /* 0x24 */ void *pJoinCallbackData;
    /* 0x28 */ NetTypeRemoteClientEventCallback pfRemoteClientEventCallback;
    /* 0x2c */ void *pRemoteClientEventCallbackData;
    /* 0x30 */ NetTypeSMChangeCallback pfSMChangeCallback;
    /* 0x34 */ void *pSMChangeCallbackData;
    /* 0x38 */ NetTypeOwnershipUpdateCallback pfOwnershipUpdateCallback;
    /* 0x3c */ void *pOwnershipUpdateCallbackData;
    /* 0x40 */ NetTypeOwnershipRequestCallback pfOwnershipRequestCallback;
    /* 0x44 */ void *pOwnershipRequestCallbackData;
} NetJoinInParams;

typedef struct { // 0x8
    /* 0x0 */ HDME ConnectionHandle;
    /* 0x4 */ NetErrorCode NetError;
} NetUpdateError;

typedef struct { // 0x28
    /* 0x00 */ unsigned int SizeofNetUpdateErrors;
    /* 0x04 */ NetUpdateError aErrors[4];
    /* 0x24 */ NetErrorCode UDPError;
} NetUpdateConnErrors;

typedef struct { // 0x1c
    /* 0x00 */ char MessageID[21];
    /* 0x18 */ int StatusCode;
} MediusStatusResponse;

typedef struct { // 0x1b0
    /* 0x000 */ char MessageID[21];
    /* 0x018 */ int StatusCode;
    /* 0x01c */ int AccountID_or_ClanID;
    /* 0x020 */ int Stats[100];
} MediusGetLadderStatsWideResponse;

typedef struct { // 0x1c
    /* 0x00 */ char MessageID[21];
    /* 0x18 */ int StatusCode;
} MediusUpdateClanStatsResponse;

typedef struct { // 0x30
    /* 0x00 */ char MessageID[21];
    /* 0x15 */ char IP[20];
    /* 0x2c */ int StatusCode;
} MediusGetMyIPResponse;

typedef struct { // 0x148
    /* 0x000 */ char MessageID[21];
    /* 0x018 */ int StatusCode;
    /* 0x01c */ char AccountName[32];
    /* 0x03c */ int ApplicationID;
    /* 0x040 */ int PlayerStatus;
    /* 0x044 */ int ConnectionClass;
    /* 0x048 */ char Stats[256];
} MediusPlayerInfoResponse;

typedef void (*MediusStatusResponseCallback)(MediusStatusResponse *, void *);
typedef void (*MediusGetLadderStatsWideCallback)(MediusGetLadderStatsWideResponse *, void *);
typedef void (*MediusUpdateClanStatsCallback)(MediusUpdateClanStatsResponse *, void *);
typedef void (*MediusGetMyIPCallback)(MediusGetMyIPResponse *, void *);


#endif
