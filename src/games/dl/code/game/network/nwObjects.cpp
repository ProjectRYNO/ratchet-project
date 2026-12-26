#include "common.h"
#include "game_section.h"
#include "types.h"
#include "nw.h"
#include "nwObjects.h"

// GP-relative .sdata aliases for globals defined in retail's nwObjects.cpp.
s32 s_PendingNetPlayerDeletes __asm__("gPendingNetPlayerDeletes") GAME_GP_DATA = 0;
struct tNW_GameSettings *s_GameSettingsHandle[1] __asm__("g_NW_GameSettings") GAME_GP_DATA = {0};
nwGameOptions_t *s_GameOptionsHandle __asm__("g_NW_GameOptions") GAME_GP_DATA = 0;

#define g_NW_GameSettings (s_GameSettingsHandle[0])
#define g_NW_GameOptions s_GameOptionsHandle

struct GameSettings { // 0xc4, recovered from dltypes.txt
    /* 0x00 */ int PalMode;
    /* 0x04 */ char HelpVoiceOn;
    /* 0x05 */ char HelpTextOn;
    /* 0x06 */ char SubtitlesActive;
    /* 0x08 */ int Stereo;
    /* 0x0c */ int MusicVolume;
    /* 0x10 */ int EffectsVolume;
    /* 0x14 */ int VoVolume;
    /* 0x18 */ int CameraElevationDir[3][4];
    /* 0x48 */ int CameraAzimuthDir[3][4];
    /* 0x78 */ int CameraRotateSpeed[3][4];
    /* 0xa8 */ unsigned char FirstPersonModeOn[10];
    /* 0xb2 */ char _was_NTSCProgessive;
    /* 0xb3 */ char Wide;
    /* 0xb4 */ char ControllerVibrationOn[8];
    /* 0xbc */ char QuickSelectPauseOn;
    /* 0xbd */ char Language;
    /* 0xbe */ char AuxSetting2;
    /* 0xbf */ char AuxSetting3;
    /* 0xc0 */ char AuxSetting4;
    /* 0xc1 */ char AutoSaveOn;
};

typedef void (*tNW_RemotePlayerCallback)(void);

extern s32 Level __asm__("Level");
extern u8 nwIsGleamingTheCubeEnabled(void) __asm__("nwIsGleamingTheCubeEnabled");
extern s32 nwGetGleamingTheCubeClientIndex(void) __asm__("nwGetGleamingTheCubeClientIndex");
extern void *memset(void *, s32, s32) __asm__("memset");
extern void *memcpy(void *, const void *, s32) __asm__("memcpy");
extern char *strcpy(char *, const char *) __asm__("strcpy");
extern char *strncpy(char *, const char *, s32) __asm__("strncpy");
extern s32 strlen(const char *) __asm__("strlen");
extern s32 sprintf(char *, const char *, ...) __asm__("sprintf");
extern s32 rand(void) __asm__("rand");
extern s32 nwGetTeam(s32, s32, s32, s32) __asm__("nwGetTeam");
extern s32 nwIsIgnored(s32) __asm__("nwIsIgnored");
extern s32 nwIsPlayerBlocked(s32) __asm__("nwIsPlayerBlocked");
extern s32 nwGetUniqueId(s32) __asm__("nwGetUniqueId");
extern void nwForceWorldReportNextUpdate(void) __asm__("nwForceWorldReportNextUpdate");
extern void nwSetDefaultGameSetupFlags(void) __asm__("nwSetDefaultGameSetupFlags");
extern void nwInitGameObjsArray(void) __asm__("nwInitGameObjsArray");
extern void nwPlayerInfoCallback(MediusPlayerInfoResponse *, void *) __asm__("nwPlayerInfoCallback");
extern void nwRemoteNetPlayerDeletionComplete(tNW_Player *) __asm__("nwRemoteNetPlayerDeletionComplete");

extern tNW_Player g_NetPlayer[] __asm__("D_1F31380");
extern nwPlayerData_t g_LocalNetPlayerData[] __asm__("D_002121A0");
extern int gCameraElevationSettings[3][10] __asm__("D_171E00");
extern int gCameraAzimuthSettings[3][10] __asm__("D_171E78");
extern int gCameraRotationSettings[3][10] __asm__("gCameraRotationSettings");
extern GameSettings bootSettings __asm__("bootSettings");
extern struct tNW_GameSettings g_LocalGameSettingObject __asm__("g_LocalGameSettingObject");
extern nwGameOptions_t g_LocalGameOptions __asm__("g_LocalGameOptions");
extern nwGameOptions_t mpGameSetup __asm__("mpGameSetup");
extern nwGameOptions_t mpGameSetupDefault __asm__("mpGameSetupDefault");
extern s32 nwCreateGameRules __asm__("nwCreateGameSettings");
extern s32 nwCreateGameType __asm__("D_21DBC4");
extern s32 worldUpdateTime[1] __asm__("worldUpdateTime");

extern tNW_RemotePlayerCallback g_RemotePlayerCreationCallback __asm__("D_21DBE8");
extern tNW_RemotePlayerCallback g_RemotePlayerDeletionCallback __asm__("D_21DBEC");

extern char D_1A4D30[] __asm__("D_1A4D30");
extern char D_21DFF8[] __asm__("D_21DFF8");
char s_PlayerNameFormat[] __asm__("D_21E008") GAME_GP_DATA = "%s";
extern char s_PlayerNameFormatAbs[] __asm__("D_21E008");
extern char D_21E010[] __asm__("D_21E010");

extern u32 g_NetPlayerDataFieldIndexMasks[] __asm__("g_NetPlayerDataFieldIndexMasks");
extern s32 g_NW_GameSettingsTypeId __asm__("g_NW_GameSettingsTypeId");
extern s32 g_NW_PlayerDataTypeId __asm__("g_NW_PlayerDataTypeId");
extern u32 g_NW_PlayerSetupMessageId __asm__("D_21DBD8");
extern u32 g_NW_PlayerHasHeadSetMessageId __asm__("D_21DBDC");
extern u32 g_NW_ClientJoinMessageId __asm__("D_21DBE0");
extern u32 g_NW_ClientJoinResponseId __asm__("g_NW_ClientJoinResponseId");
extern u32 g_NW_GameOptionsMessageId __asm__("g_NW_GameOptionsMessageId");

extern s32 NetRegisterObjectStart(void) __asm__("NetRegisterObjectStart");
extern s32 NetObjectField(s32 *, s32, s32, s32, s32, NetTypeBroadcastSchedule *) __asm__("NetObjectField");
extern s32 NetRegisterStructure(s32 *, const char *, s32) __asm__("NetRegisterStructure");
extern s32 NetRegisterRemoteObjectCallback(s32, void *, void *, void *) __asm__("NetRegisterRemoteObjectCallback");
extern s32 NetRegisterApplicationMessage(u32 *, void *) __asm__("NetRegisterApplicationMessage");
extern s32 NetGetObject(NetTypeObject **, ...) __asm__("NetGetObject");
extern s32 NetCreateObject(s32 *, s32, s32, s32, s32, s32, s32, void *, const char *, s32) __asm__("NetCreateObject");
extern s32 NetSendObjectFullUpdate(s32, s32) __asm__("NetSendObjectFullUpdate");
extern s32 NetReleaseObjectPrivateOwnership(s32) __asm__("NetReleaseObjectPrivateOwnership");
extern s32 NetSetMyClientObject(s32) __asm__("NetSetMyClientObject");
extern s32 NetSendApplicationMessage(s32, s32, s32, s32, s32, void *) __asm__("NetSendApplicationMessage");
extern s32 MediusGetMySessionKey(char *) __asm__("MediusGetMySessionKey");
extern s32 MediusGetPlayerInfo(MediusPlayerInfoRequest *, void (*)(MediusPlayerInfoResponse *, void *), s32) __asm__("MediusGetPlayerInfo");
extern u64 GetTimerSystemTime(void) __asm__("GetTimerSystemTime");
extern u64 __udivdi3(u64, u64) __asm__("__udivdi3");

extern void nwRemoteNetGameSettingsCreationCallback(s32, s32) __asm__("nwRemoteNetGameSettingsCreationCallback");
extern void nwRemoteNetGameSettingsUpdateCallback(s32, s32, s32) __asm__("nwRemoteNetGameSettingsUpdateCallback");
extern void nwRemoteNetGameSettingsDeletionCallback(void) __asm__("nwRemoteNetGameSettingsDeletionCallback");
extern void nwRemoteNetPlayerDataCreationCallback(void) __asm__("nwRemoteNetPlayerDataCreationCallback");
extern void nwRemoteNetPlayerDataUpdateCallback(s32, s32, s32) __asm__("nwRemoteNetPlayerDataUpdateCallback");
extern void nwRemoteNetPlayerDataDeletionCallback(void) __asm__("nwRemoteNetPlayerDataDeletionCallback");
extern s32 nwPlayerHasHeadSetMessageCallback(s32, s32, s32, void *) __asm__("nwPlayerHasHeadSetMessageCallback");
extern s32 nwPlayerSetupMessageCallback(s32, s32, s32, tNW_PlayerSetupMessage *) __asm__("nwPlayerSetupMessageCallback");
extern s32 nwClientJoinMessageCallback(s32, s32, s32, tNW_ClientJoinMessage *) __asm__("nwClientJoinMessageCallback");
extern s32 nwClientJoinResponseCallback(s32, s32, s32, tNW_JoinResponseMessage *) __asm__("nwClientJoinResponseCallback");
extern s32 nwGameOptionsMessageCallback(s32, s32, s32, void *) __asm__("nwGameOptionsMessageCallback");

GAME_SECTION(nwGameOverObjectCleanUp) void nwGameOverObjectCleanUp(void) {
    s32 i;

    if (nwIsGleamingTheCubeEnabled() == 0) {
        g_NW_GameSettings = 0;
        g_nwInfo.onlyLocalPlayers = 0;
        g_NW_GameOptions = 0;
    }
    memset(&g_LocalGameSettingObject, 0, 0x1C4);
    i = 9;
    do {
        g_NetPlayer[i].pNetPlayerData = 0;
    } while (--i >= 0);
    s_PendingNetPlayerDeletes = 0;
    g_nwInfo.m_LastWorldReportTime = 0;
    g_nwInfo.m_LastPlayerReportTime = 0;
    g_nwInfo.IsGameRanked = 0;
    g_nwInfo.TimeBanditsHack = 0;
}

GAME_SECTION(nwInitGameObjsArray) void nwInitGameObjsArray(void) {
    tNW_Player *p;
    tNW_Player *end;

    p = g_NetPlayer;
    end = p + 10;
    s_PendingNetPlayerDeletes = 0;
    do {
        if (nwIsGleamingTheCubeEnabled() == 0 || p->netClientIndex != nwGetGleamingTheCubeClientIndex()) {
            memset(p, 0, 0xAD0);
            p->netClientIndex = -1;
            p->bLocal = 0;
            p->bSpawned = 0;
            p->bCallbackCalled = 0;
            p->pNetPlayerData = 0;
        }
        p++;
    } while ((s32)p < (s32)end);
    if (Level != 0) {
        g_nwInfo.GameLevel = Level;
    }
}

#define FIELD_OFFSET(base, field) ((s32)&((base).field) - (s32)&(base))

GAME_SECTION(nwRegisterObjects) s32 nwRegisterObjects(void) {
    nwPlayerData_t t1;
    NetTypeBroadcastSchedule ra;
    NetTypeBroadcastSchedule rb;
    struct tNW_GameSettings t2;
    s32 n;

    ra.MinUpdateInterval = 0x7530;
    ra.ErrorThresholdType = 2;
    n = 0;
    ra.ThresholdData.ErrorThresholdMagnitude = 0.0f;
    ra.TransportFlags = 0x40;
    rb.MinUpdateInterval = 0x32;
    rb.ErrorThresholdType = 2;
    rb.ThresholdData.ErrorThresholdMagnitude = 0.0f;
    rb.TransportFlags = 0x50;
    nwInitGameObjsArray();
    g_NW_GameSettings = 0;
    NetRegisterObjectStart();
    NetObjectField(&n, FIELD_OFFSET(t1, vPosition), 0x10, 6, 4, &ra);
    g_NetPlayerDataFieldIndexMasks[0] = 1 << n;
    NetObjectField(&n, FIELD_OFFSET(t1, vRotation), 0xC, 0xD, 1, &ra);
    g_NetPlayerDataFieldIndexMasks[1] = 1 << n;
    NetObjectField(&n, FIELD_OFFSET(t1, timeStamp), 4, 4, 1, &ra);
    g_NetPlayerDataFieldIndexMasks[2] = 1 << n;
    n++;
    g_NetPlayerDataFieldIndexMasks[3] = 1 << n;
    NetObjectField(&n, FIELD_OFFSET(t1, accountId), 4, 4, 1, &rb);
    g_NetPlayerDataFieldIndexMasks[4] = 1 << n;
    NetObjectField(&n, FIELD_OFFSET(t1, UID), 4, 5, 1, &rb);
    g_NetPlayerDataFieldIndexMasks[5] = 1 << n;
    NetObjectField(&n, FIELD_OFFSET(t1, playerType), 4, 4, 1, &rb);
    g_NetPlayerDataFieldIndexMasks[6] = 1 << n;
    NetObjectField(&n, FIELD_OFFSET(t1, playerTeam), 4, 4, 1, &rb);
    g_NetPlayerDataFieldIndexMasks[7] = 1 << n;
    NetObjectField(&n, FIELD_OFFSET(t1, hitPoints), 4, 6, 1, &rb);
    g_NetPlayerDataFieldIndexMasks[8] = 1 << n;
    NetObjectField(&n, FIELD_OFFSET(t1, handGadget), 4, 4, 1, &rb);
    g_NetPlayerDataFieldIndexMasks[9] = 1 << n;
    NetObjectField(&n, FIELD_OFFSET(t1, lastKeepAlive), 4, 4, 1, &rb);
    g_NetPlayerDataFieldIndexMasks[10] = 1 << n;
    NetObjectField(&n, FIELD_OFFSET(t1, gadgetsWithAmmo), 2, 3, 1, &rb);
    g_NetPlayerDataFieldIndexMasks[13] = 1 << n;
    NetObjectField(&n, FIELD_OFFSET(t1, remoteTarget), 4, 4, 1, &rb);
    g_NetPlayerDataFieldIndexMasks[14] = 1 << n;
    NetObjectField(&n, FIELD_OFFSET(t1, playerIndex), 4, 4, 1, &rb);
    g_NetPlayerDataFieldIndexMasks[15] = 1 << n;
    NetObjectField(&n, FIELD_OFFSET(t1, cameraElevationSettings), 4, 4, 3, &rb);
    g_NetPlayerDataFieldIndexMasks[16] = 1 << n;
    NetObjectField(&n, FIELD_OFFSET(t1, cameraAzimuthSettings), 4, 4, 3, &rb);
    g_NetPlayerDataFieldIndexMasks[17] = 1 << n;
    NetObjectField(&n, FIELD_OFFSET(t1, cameraRotationSettings), 4, 4, 3, &rb);
    g_NetPlayerDataFieldIndexMasks[18] = 1 << n;
    NetObjectField(&n, FIELD_OFFSET(t1, fpsMode), 2, 3, 1, &rb);
    g_NetPlayerDataFieldIndexMasks[19] = 1 << n;
    NetRegisterStructure(&g_NW_PlayerDataTypeId, D_21DFF8, 0xC0);
    NetRegisterRemoteObjectCallback(g_NW_PlayerDataTypeId, (void *)nwRemoteNetPlayerDataCreationCallback, (void *)nwRemoteNetPlayerDataUpdateCallback, (void *)nwRemoteNetPlayerDataDeletionCallback);
    n = 0;
    NetRegisterObjectStart();
    NetObjectField(&n, FIELD_OFFSET(t2, playerSkins), 1, 1, 0xA, &rb);
    NetObjectField(&n, FIELD_OFFSET(t2, playerTeams), 1, 1, 0xA, &rb);
    NetObjectField(&n, FIELD_OFFSET(t2, playerClients), 1, 1, 0xA, &rb);
    NetObjectField(&n, FIELD_OFFSET(t2, playerState), 1, 1, 0xA, &rb);
    NetObjectField(&n, FIELD_OFFSET(t2, numPlayers), 1, 1, 1, &rb);
    NetObjectField(&n, FIELD_OFFSET(t2, gameStartTime), 4, 4, 1, &rb);
    NetObjectField(&n, FIELD_OFFSET(t2, gameLoadStartTime), 4, 4, 1, &rb);
    NetObjectField(&n, FIELD_OFFSET(t2, gameLevel), 2, 2, 1, &rb);
    NetObjectField(&n, FIELD_OFFSET(t2, superCheat), 1, 1, 1, &rb);
    NetObjectField(&n, FIELD_OFFSET(t2, numPlayersAtStart), 1, 1, 1, &rb);
    NetObjectField(&n, FIELD_OFFSET(t2, gameRules), 1, 1, 1, &rb);
    NetObjectField(&n, FIELD_OFFSET(t2, gameType), 1, 1, 1, &rb);
    NetObjectField(&n, FIELD_OFFSET(t2, playerHeadSet), 2, 3, 1, &rb);
    NetObjectField(&n, FIELD_OFFSET(t2, playerNamesOn), 1, 1, 1, &rb);
    NetObjectField(&n, FIELD_OFFSET(t2, teamSpawnPtIdx), 1, 1, 0xA, &rb);
    NetObjectField(&n, FIELD_OFFSET(t2, spawnSeed), 4, 5, 1, &rb);
    NetObjectField(&n, FIELD_OFFSET(t2, accountIds), 4, 4, 0xA, &rb);
    NetObjectField(&n, FIELD_OFFSET(t2, playerRank), 4, 6, 0xA, &rb);
    NetObjectField(&n, FIELD_OFFSET(t2, playerRankDeviation), 4, 6, 0xA, &rb);
    NetRegisterStructure(&g_NW_GameSettingsTypeId, D_1A4D30, 0x1C4);
    NetRegisterRemoteObjectCallback(g_NW_GameSettingsTypeId, (void *)nwRemoteNetGameSettingsCreationCallback, (void *)nwRemoteNetGameSettingsUpdateCallback, (void *)nwRemoteNetGameSettingsDeletionCallback);
    NetRegisterApplicationMessage(&g_NW_ClientJoinMessageId, (void *)nwClientJoinMessageCallback);
    NetRegisterApplicationMessage(&g_NW_PlayerSetupMessageId, (void *)nwPlayerSetupMessageCallback);
    NetRegisterApplicationMessage(&g_NW_ClientJoinResponseId, (void *)nwClientJoinResponseCallback);
    NetRegisterApplicationMessage(&g_NW_PlayerHasHeadSetMessageId, (void *)nwPlayerHasHeadSetMessageCallback);
    NetRegisterApplicationMessage(&g_NW_GameOptionsMessageId, (void *)nwGameOptionsMessageCallback);
    return 0;
}

#undef FIELD_OFFSET

GAME_SECTION(nwRegisterRemotePlayerCreationCallback) void nwRegisterRemotePlayerCreationCallback(s32 arg0) {
    g_RemotePlayerCreationCallback = (tNW_RemotePlayerCallback)arg0;
}

GAME_SECTION(nwRegisterRemotePlayerDeletionCallback) void nwRegisterRemotePlayerDeletionCallback(s32 arg0) {
    g_RemotePlayerDeletionCallback = (tNW_RemotePlayerCallback)arg0;
}

GAME_SECTION(nwRemoteNetPlayerCreationComplete) void nwRemoteNetPlayerCreationComplete(tNW_Player *player) {
    if (g_RemotePlayerCreationCallback != 0) {
        g_RemotePlayerCreationCallback();
        player->bCallbackCalled = 1;
        return;
    }
    player->bCallbackCalled = 0;
}

GAME_SECTION(nwPlayerInfoCallback) void nwPlayerInfoCallback(MediusPlayerInfoResponse *pResponse, void *pArg) {
    u8 playerIndex;
    tNW_Player *player;

    playerIndex = (u8)pResponse->MessageID[1];
    player = g_NetPlayer + playerIndex;
    if (player != 0) {
        strcpy(player->accountName, pResponse->AccountName);
    }
}

GAME_SECTION(nwRemoteNetPlayerDeletionComplete) void nwRemoteNetPlayerDeletionComplete(tNW_Player *player) {
    s32 clientIndex;

    if (g_RemotePlayerDeletionCallback != 0) {
        g_RemotePlayerDeletionCallback();
    }
    clientIndex = player->netClientIndex;
    if ((g_nwInfo.MyClientIndex != clientIndex || g_nwInfo.onlyLocalPlayers == 0) &&
        (nwIsGleamingTheCubeEnabled() == 0 || nwGetGleamingTheCubeClientIndex() != player->netClientIndex)) {
        player->bLocal = 0;
        player->bSpawned = 0;
        player->netClientIndex = -1;
        player->bCallbackCalled = 0;
    }
}

GAME_SECTION(nwRemoteNetGameSettingsCreationCallback) void nwRemoteNetGameSettingsCreationCallback(s32 arg0, s32 arg1) {
    NetTypeObject *obj = 0;
    if (NetGetObject(&obj, arg1) == 0 && g_NW_GameSettings == 0) {
        struct tNW_GameSettings *settings = (struct tNW_GameSettings *)obj->CurrentObjectData;
        g_NW_GameSettings = settings;
        settings->netObjectIndex = arg1;
    }
}

GAME_SECTION(nwRemoteNetGameSettingsUpdateCallback) void nwRemoteNetGameSettingsUpdateCallback(int arg0, int arg1, int arg2) {
    if (arg2 != -2) {
        struct tNW_GameSettings *settings = g_NW_GameSettings;
        g_nwInfo.NumPlayers = settings->numPlayers;
        g_nwInfo.superCheat = *(u8 *)&settings->superCheat;
    }
}

GAME_SECTION(nwRemoteNetGameSettingsDeletionCallback) void nwRemoteNetGameSettingsDeletionCallback(void) {
    if (nwIsGleamingTheCubeEnabled() == 0 || g_NW_GameSettings != &g_LocalGameSettingObject) {
        g_NW_GameSettings = 0;
    }
}

GAME_SECTION(nwReleaseGameSettingsObject) void nwReleaseGameSettingsObject(void) {
    if (g_nwInfo.onlyLocalPlayers == 0) {
        NetSendObjectFullUpdate(-1, g_NW_GameSettings->netObjectIndex);
        NetReleaseObjectPrivateOwnership(g_NW_GameSettings->netObjectIndex);
    }
}

GAME_SECTION(nwRemoteNetPlayerDataCreationCallback) void nwRemoteNetPlayerDataCreationCallback(void) {
    NetTypeObject *object = 0;
    nwPlayerData_t *data;
    tNW_Player *player;
    s32 clientIndex;
    s32 i;

    if (NetGetObject(&object) == 0) {
        data = (nwPlayerData_t *)object->CurrentObjectData;
        player = &g_NetPlayer[data->playerIndex];
        if (player->pNetPlayerData == 0) {
            clientIndex = object->CreatorClientIndex;
            player->bLocal = 0;
            player->netClientIndex = clientIndex;
            player->bSpawned = 1;
            player->lastActiveSeqNum = -1;
            memset(player->padMessageElems, 0, 0xA40);
            player->pNetPlayerData = data;
            i = 0;
            do {
                player->pNetPlayerData->cGadgetLevel[i] = 0xFF;
                i++;
            } while (i < 0x20);
            player->pNetPlayerData->updated = 0;
            player->bCallbackCalled = 0;
        }
    }
}

GAME_SECTION(nwRemoteNetPlayerDataUpdateCallback) void nwRemoteNetPlayerDataUpdateCallback(s32 arg0, s32 arg1, s32 arg2) {
    NetTypeObject *object;
    nwPlayerData_t *data;

    if (arg2 != -2) {
        object = 0;
        if (NetGetObject(&object) == 0) {
            data = (nwPlayerData_t *)object->CurrentObjectData;
            data->updated = data->updated | (1 << arg2);
        }
    }
}

GAME_SECTION(nwRemoteNetPlayerDataDeletionCallback) void nwRemoteNetPlayerDataDeletionCallback(void) {
    NetTypeObject *object;
    nwPlayerData_t *data;
    tNW_Player *player;

    s_PendingNetPlayerDeletes = s_PendingNetPlayerDeletes + 1;
    object = 0;
    if (NetGetObject(&object) == 0) {
        data = (nwPlayerData_t *)object->CurrentObjectData;
        player = &g_NetPlayer[data->playerIndex];
        if (player != 0) {
            player->bGiveMeTheDasBoot = 1;
            if (player->pNetPlayerData != 0) {
                player->pNetPlayerData = 0;
            }
        }
    }
}

GAME_SECTION(nwCleanUp) void nwCleanUp(void) {
    tNW_Player *p;
    tNW_Player *end;

    p = g_NetPlayer;
    end = p + 10;
    do {
        if (p->bGiveMeTheDasBoot != 0) {
            s32 loaded = s_PendingNetPlayerDeletes;
            tNW_Player *q = p;
            __asm__("" : "+r"(q) : "r"(loaded));
            s_PendingNetPlayerDeletes = loaded - 1;
            nwRemoteNetPlayerDeletionComplete(q);
            p->bGiveMeTheDasBoot = 0;
        }
        p++;
    } while ((s32)p < (s32)end);
}

GAME_SECTION(nwGetTeam) s32 nwGetTeam(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 var_a2 = arg2;

    if (arg1 != 0) {
        if ((u32)(arg0 - 2) < 3U) {
            if (arg2 >= g_nwInfo.MaxPlayers) {
                var_a2 = arg2 - g_nwInfo.MaxPlayers;
            } else {
                var_a2 = (arg2 <= -1) ? (g_nwInfo.MaxPlayers + arg2) : arg2;
            }
        } else if (arg0 == 1) {
            var_a2 = ((u32)arg2 >= 4U) ? (arg2 & 3) : arg2;
        } else {
            var_a2 = ((u32)arg2 >= 2U) ? (arg2 & 1) : arg2;
        }
    } else {
        var_a2 = arg3;
    }
    return var_a2;
}

GAME_SECTION(nwIsPlayerBlocked) s32 nwIsPlayerBlocked(s32 arg0) {
    s32 i;

    for (i = 0; i < 16; i++) {
        if (g_nwInfo.m_BlockedPlayers[i] == arg0) {
            return 1;
        }
    }
    return nwIsIgnored(arg0);
}

GAME_SECTION(nwBlockPlayer) void nwBlockPlayer(s32 v) {
    s32 i = g_nwInfo.m_BlockedPlayerQueueIdx;
    s32 *arr = g_nwInfo.m_BlockedPlayers;

    arr[i] = v;
    i++;
    g_nwInfo.m_BlockedPlayerQueueIdx = i;
    if (i >= 16) {
        g_nwInfo.m_BlockedPlayerQueueIdx = 0;
    }
}

GAME_SECTION(nwClearBlockedPlayers) void nwClearBlockedPlayers(void) {
    s32 i;
    for (i = 0; i < 16; i++) {
        g_nwInfo.m_BlockedPlayers[i] = -1;
    }
    g_nwInfo.m_BlockedPlayerQueueIdx = 0;
}

GAME_SECTION(nwUnblockPlayer) s32 nwUnblockPlayer(s32 arg0) {
    s32 found = 0;
    s32 i;

    for (i = 0; i < 16; i++) {
        if (g_nwInfo.m_BlockedPlayers[i] == arg0) {
            found = 1;
            g_nwInfo.m_BlockedPlayers[i] = -1;
            break;
        }
    }
    return found;
}

GAME_SECTION(nwPlayerHasHeadSetMessageCallback) s32 nwPlayerHasHeadSetMessageCallback(s32 a0, s32 a1, s32 a2, s32 *a3) {
    s32 i;
    u8 *p;

    p = (u8 *)g_NW_GameSettings;
    if (g_nwInfo.SessionMaster != 0 && p != 0) {
        i = 0;
        while (i < 10) {
            if (g_NW_GameSettings->playerClients[i] == a2) {
                s32 bit = 1 << a2;
                if (*a3 != 0) {
                    g_NW_GameSettings->playerHeadSet |= bit;
                } else {
                    g_NW_GameSettings->playerHeadSet &= ~bit;
                }
                break;
            }
            i++;
        }
    }
    return 4;
}

GAME_SECTION(nwPlayerSetupMessageCallback) s32 nwPlayerSetupMessageCallback(s32 a0, s32 a1, s32 a2, tNW_PlayerSetupMessage *msg) {
    struct tNW_GameSettings *p;
    u32 t;
    u8 k;

    if (g_nwInfo.SessionMaster != 0) {
        p = g_NW_GameSettings;
        if (p != 0) {
            t = msg->state;
            k = t;
            if (k == 1) {
                if (p->playerClients[msg->playerIndex] != 0xFF && p->playerClients[msg->playerIndex] == a2) {
                    if (p->playerState[0] >= 7) {
                        g_nwInfo.sendMessageData[msg->playerIndex] = 3;
                        g_nwInfo.sendMessageToPlayerClient[msg->playerIndex] = a2;
                    } else {
                        g_nwInfo.sendMessageToPlayerClient[msg->playerIndex] = a2;
                        g_nwInfo.sendMessageData[msg->playerIndex] = 2;
                        p->playerState[msg->playerIndex] = 0;
                    }
                }
            } else {
                if (p->playerClients[msg->playerIndex] != 0xFF && p->playerClients[msg->playerIndex] == a2) {
                    if (p->playerState[0] >= 7) {
                        if (k >= 7) {
                            p->playerState[msg->playerIndex] = t;
                        }
                    } else {
                        if (k != 6) {
                            strncpy(p->playerNames[msg->playerIndex], msg->name, 0x10);
                            g_NW_GameSettings->playerNames[msg->playerIndex][15] = 0;
                            strncpy(g_NW_GameSettings->playerClanTags[msg->playerIndex], msg->clanTag, 4);
                            g_NW_GameSettings->playerClanTags[msg->playerIndex][4] = 0;
                            g_NW_GameSettings->playerTeams[msg->playerIndex] = nwGetTeam(*(u8 *)&g_NW_GameSettings->gameRules, g_NW_GameOptions->gameFlags[0x22] != 0, msg->team, msg->playerIndex);
                            g_NW_GameSettings->playerSkins[msg->playerIndex] = msg->skin;
                        }
                        g_NW_GameSettings->playerState[msg->playerIndex] = msg->state;
                    }
                }
            }
        }
    } else {
        g_nwInfo.receivedMessage = 1;
        g_nwInfo.receivedMessageData = msg->state;
        g_nwInfo.receivedMessagePlayerIdx = msg->playerIndex;
    }
    return 0x20;
}

GAME_SECTION(nwClientJoinResponseCallback) s32 nwClientJoinResponseCallback(s32 arg0, s32 arg1, s32 arg2, tNW_JoinResponseMessage *response) {
    s32 i;

    if (g_nwInfo.MyClientIndex == response->joiningClient) {
        s32 v = response->status;
        g_nwInfo.m_bWaitingForJoinResponse = 0;
        g_nwInfo.m_JoinResponse = v;
    }
    if (response->status == 1) {
        for (i = 0; i < 10; i++) {
            if (strlen(response->name[i]) != 0) {
                sprintf(g_NW_GameSettings->playerNames[i], s_PlayerNameFormatAbs, response->name[i]);
                sprintf(g_NW_GameSettings->playerClanTags[i], s_PlayerNameFormatAbs, response->clanTag[i]);
            }
        }
    }
    return 0xF8;
}

// Matching helper: the original source copied through an 11x u64 view, which
// GCC lowers to paired ld/sd instructions.
typedef struct { u64 words[11]; } GameOptionsCopyBlob;

GAME_SECTION(nwSetDefaultGameSetupFlags) void nwSetDefaultGameSetupFlags(void) {
    *(GameOptionsCopyBlob *)&mpGameSetup = *(const GameOptionsCopyBlob *)&mpGameSetupDefault;
}

GAME_SECTION(nwSetGameSetupFlagsForGameType) void nwSetGameSetupFlagsForGameType(s32 arg0) {
    nwSetDefaultGameSetupFlags();
    switch (arg0) {
        case 0:
            mpGameSetup.gameFlags[0xB] = 0;
            mpGameSetup.gameFlags[0x9] = 1;
            mpGameSetup.gameFlags[0xF] = 1;
            mpGameSetup.gameFlags[0x10] = 1;
            mpGameSetup.gameFlags[0x8] = 0;
            mpGameSetup.gameFlags[0x19] = 0;
            mpGameSetup.gameFlags[0x1A] = 0;
            mpGameSetup.gameFlags[0x1D] = 0;
            mpGameSetup.gameFlags[0x2F] = 1;
            mpGameSetup.gameFlags[0x25] = 0;
            break;
        case 1:
            mpGameSetup.gameFlags[0xB] = 1;
            mpGameSetup.gameFlags[0x9] = 0;
            mpGameSetup.gameFlags[0xF] = 0;
            mpGameSetup.gameFlags[0x10] = 0;
            mpGameSetup.gameFlags[0x8] = 0;
            mpGameSetup.gameFlags[0x19] = 0;
            mpGameSetup.gameFlags[0x1B] = 0;
            mpGameSetup.gameFlags[0x1D] = 0;
            mpGameSetup.gameFlags[0x12] = 1;
            mpGameSetup.gameFlags[0x25] = 2;
            break;
        case 2:
            mpGameSetup.gameFlags[0x9] = 0;
            mpGameSetup.gameFlags[0xF] = 0;
            mpGameSetup.gameFlags[0x10] = 0;
            mpGameSetup.gameFlags[0x8] = 0;
            mpGameSetup.gameFlags[0xC] = 1;
            mpGameSetup.gameFlags[0x6] = 0;
            mpGameSetup.gameFlags[0x7] = 0;
            mpGameSetup.gameFlags[0x1A] = 0;
            mpGameSetup.gameFlags[0x1B] = 0;
            mpGameSetup.gameFlags[0x1D] = 0;
            mpGameSetup.gameFlags[0x25] = 3;
            mpGameSetup.gameFlags[0xD] = 1;
            mpGameSetup.gameFlags[0xB] = 0;
            break;
        case 3:
            mpGameSetup.gameFlags[0x9] = 0;
            mpGameSetup.gameFlags[0xF] = 0;
            mpGameSetup.gameFlags[0x10] = 0;
            mpGameSetup.gameFlags[0x8] = 0;
            mpGameSetup.gameFlags[0xC] = 0;
            mpGameSetup.gameFlags[0xD] = 1;
            mpGameSetup.gameFlags[0x19] = 0;
            mpGameSetup.gameFlags[0x1A] = 0;
            mpGameSetup.gameFlags[0x1B] = 0;
            mpGameSetup.gameFlags[0x25] = 3;
            mpGameSetup.gameFlags[0x13] = 1;
            mpGameSetup.gameFlags[0xB] = 0;
            break;
        case 4:
            mpGameSetup.gameFlags[0xB] = 0;
            mpGameSetup.gameFlags[0x9] = 0;
            mpGameSetup.gameFlags[0xF] = 0;
            mpGameSetup.gameFlags[0x10] = 0;
            mpGameSetup.gameFlags[0x8] = 0;
            mpGameSetup.gameFlags[0x19] = 0xA;
            mpGameSetup.gameFlags[0xC] = 1;
            mpGameSetup.gameFlags[0xD] = 1;
            mpGameSetup.gameFlags[0x6] = 0;
            mpGameSetup.gameFlags[0x7] = 0;
            mpGameSetup.gameFlags[0x1A] = 0;
            mpGameSetup.gameFlags[0x1B] = 0;
            mpGameSetup.gameFlags[0x1D] = 0;
            mpGameSetup.gameFlags[0x22] = 0;
            mpGameSetup.gameFlags[0x18] = 0xA;
            mpGameSetup.gameFlags[0x25] = 3;
            mpGameSetup.gameFlags[0x32] = 1;
            mpGameSetup.gameFlags[0x34] = 0;
            break;
    }
}

GAME_SECTION(nwSendGameOptionsCallback) void nwSendGameOptionsCallback(s32 arg0) {
    if (g_nwInfo.onlyLocalPlayers == 0) {
        NetSendApplicationMessage(g_nwInfo.m_RussiaHouseTransportFlagHack | 0x40, (s32)g_nwInfo.MyConnectionIndex, arg0, g_NW_GameOptionsMessageId, 0x58, &g_LocalGameOptions);
    }
}

GAME_SECTION(nwGameOptionsMessageCallback) s32 nwGameOptionsMessageCallback(s32 unused0, s32 unused1, s32 unused2, void *arg3) {
    g_NW_GameOptions = &g_LocalGameOptions;
    memcpy(&g_LocalGameOptions, arg3, 0x58);
    return 0x58;
}

static inline void startPacket(tNW_Player *player, nwPlayerPadInputMessageListElem_t *entry) {
    player->pActivePadMsg = entry;
    player->padMessageCurDecodePos = 0;
    player->activePadFrame = 0;
    player->lastActiveSeqNum = player->pActivePadMsg->msg.sequenceNum;
    if (worldUpdateTime[0] - player->receivedActivePadMsgFrame < 600)
        player->numConseqSkips++;
    else
        player->numConseqSkips = 0;
    if (player->numConseqSkips > 10 && player->jitterThrottleFrames > 4)
        player->jitterThrottleFrames = 4;
    player->receivedActivePadMsgFrame = worldUpdateTime[0];
}

GAME_SECTION(InsertPadMsg) void InsertPadMsg(tNW_Player *player, nwPlayerPadInputMessage_t *packet) {
    s32 seq = packet->sequenceNum;
    s32 prior = player->lastActiveSeqNum;
    s32 difference;
    s32 wrapped;
    nwPlayerPadInputMessageListElem_t *prev;
    nwPlayerPadInputMessageListElem_t *next;
    nwPlayerPadInputMessageListElem_t *entry;
    s32 i;

    if (prior >= seq)
        difference = prior - seq;
    else {
        s32 wrapped = seq - 256;
        difference = prior - wrapped;
    }
    if (difference < 100)
        return;
    if (worldUpdateTime[0] - player->receivedActivePadMsgFrame > 600)
        player->numConseqSkips = 0;
    if (player->numBufferedPadMessageElems == 0) {
        player->pPadMsgListTail = &player->padMessageElems[0];
        player->pPadMsgListTail->pPrev = NULL;
        player->pPadMsgListTail->pNext = NULL;
        player->pPadMsgListTail->msg = *packet;
        player->pPadMsgListTail->inUse = 1;
        player->numBufferedPadMessageElems++;
        if (player->receivedActivePadMsgFrame)
            startPacket(player, player->pPadMsgListTail);
        else
            player->jitterThrottleFrames = 2;
        return;
    }
    if (player->numBufferedPadMessageElems == 16) {
        s32 last = player->pPadMsgListTail->msg.sequenceNum;
        if (seq < last && last - seq < 100)
            return;
        if (last < seq) {
            s32 wrapped = seq - 256;
            if (last - wrapped < 100)
                return;
        }
        player->pPadMsgListTail->msg = *packet;
        return;
    }
    prev = NULL;
    wrapped = seq - 256;
    for (next = player->pPadMsgListTail; next; next = next->pPrev) {
        s32 current = next->msg.sequenceNum;
        if (current == seq)
            return;
        if (!((seq < current && current - seq < 100) || (current < seq && current - wrapped < 100)))
            break;
        if (next == player->pActivePadMsg)
            break;
        prev = next;
    }
    for (i = 0; i < 16; i++) {
        if (!player->padMessageElems[i].inUse) {
            entry = &player->padMessageElems[i];
            entry->inUse = 1;
            entry->pNext = prev;
            entry->msg = *packet;
            if (!prev) {
                entry->pPrev = player->pPadMsgListTail;
                player->pPadMsgListTail->pNext = entry;
                player->pPadMsgListTail = entry;
            } else {
                entry->pPrev = next;
                prev->pPrev = entry;
                if (next)
                    next->pNext = entry;
            }
            break;
        }
    }
    player->numBufferedPadMessageElems++;
    if (!player->pActivePadMsg) {
        next = player->pPadMsgListTail;
        while (next->pPrev)
            next = next->pPrev;
        startPacket(player, next);
    }
}

GAME_SECTION(IncrementActivePadMsg) void IncrementActivePadMsg(tNW_Player *player) {
    s32 remaining;
    s32 now;
    nwPlayerPadInputMessageListElem_t *node;
    nwPlayerPadInputMessageListElem_t *current;
    nwPlayerPadInputMessageListElem_t *next;

    node = player->pActivePadMsg;
    player->activePadFrame = 0;
    if (node != NULL) {
        node->inUse = 0;
        remaining = (s32)((u32)(player->numBufferedPadMessageElems) - 1U);
        player->pActivePadMsg = player->pActivePadMsg->pNext;
        player->numBufferedPadMessageElems = remaining;
        if (remaining >= 4) {
            register s32 nowr __asm__("$3");
            __asm__ volatile("lui %0,%%hi(worldUpdateTime)\n\tlw %0,%%lo(worldUpdateTime)(%0)" : "=r"(nowr) : : "memory");
            now = nowr;
            if (((s32)((u32)now - (u32)(player->receivedActivePadMsgFrame))) >= 0x385) {
                player->receivedActivePadMsgFrame = (s32)((u32)now - 0x258U);
                if (player->jitterThrottleFrames <= 0) {
                    player->jitterThrottleFrames = 1;
                }
            }
        }
        next = player->pActivePadMsg;
        if (next != NULL) {
            if (player->pullBack != 0) {
                next->inUse = 0;
                player->pActivePadMsg = player->pActivePadMsg->pNext;
                player->numBufferedPadMessageElems = (s32)((s32)((u32)player->numBufferedPadMessageElems - 1U));
                goto block_8;
            }
        } else {
block_8:
            if (player->pullBack != 0) {
                if (player->numBufferedPadMessageElems < ((s32)((f32)(player->jitterThrottleFrames) * 0.25f) + 3)) {
                    player->pullBack = 0;
                }
            }
        }
        if (((s32)((f32)(player->jitterThrottleFrames) * 0.25f) + 4) < player->numBufferedPadMessageElems) {
            player->pullBack = 1;
        }
        current = player->pActivePadMsg;
        if (current != NULL) {
            current->pPrev = 0;
            player->padMessageCurDecodePos = 0;
            player->lastActiveSeqNum = player->pActivePadMsg->msg.sequenceNum;
        } else {
            player->pPadMsgListTail = 0;
        }
    }
}

typedef struct { u8 b[32]; } Bytes32;
typedef struct { u8 b[24]; } Bytes24;

static __inline__ s32 cycle_count(void) {
    s32 count;
    __asm__ __volatile__("mfc0 %0, $9\n\tsync.p" : "=r"(count));
    return count;
}

static __inline__ void copy_settings(u8 *to, const u8 *from) {
    if (((s32)from | (s32)to) & 7) {
        const u8 *end = from + 64;
        do {
            *(Bytes32 *)to = *(const Bytes32 *)from;
            from += 32;
            to += 32;
        } while (from != end);
    } else {
        const u8 *end = from + 64;
        do {
            do {
                __asm__("ld %0, 0(%4)\n\tld %1, 8(%4)\n\tld %2, 16(%4)\n\tld %3, 24(%4)"
                        : "=&r,m"(((s64 *)to)[0]), "=&r,m"(((s64 *)to)[1]), "=&r,m"(((s64 *)to)[2]), "=&r,m"(((s64 *)to)[3])
                        : "r,r"(from), "r,I"(to) : "memory");
            } while (0);
            from += 32;
            to += 32;
        } while (from != end);
    }
    *(Bytes24 *)to = *(const Bytes24 *)from;
}

GAME_SECTION(nwCreateLocalGame) s32 nwCreateLocalGame(void) {
    union {
        struct tNW_GameSettings session;
        MediusPlayerInfoRequest message;
    } u;
    s32 time;
    s32 handle;
    NetTypeObject *created;
    s32 mode;
    s32 i, j;
    s32 *level;

    if (g_NW_GameSettings) {
        return 1;
    }
    mode = nwCreateGameRules;
    memset(&u.session, 0, sizeof(u.session));
    u.session.gameStartTime = -1;
    u.session.numPlayers = g_nwInfo.NumLocalPlayers + g_nwInfo.NumLocalBots;
    u.session.gameLoadStartTime = -1;
    u.session.gameLevel = g_nwInfo.GameLevel;
    u.session.superCheat = *(u8 *)&g_nwInfo.superCheat;
    u.session.gameRules = nwCreateGameRules;
    u.session.gameType = nwCreateGameType;
    u.session.playerNamesOn = 1;
    u.session.playerHeadSet = 0;
    for (j = 0; j < 10; j++) {
        u.session.teamSpawnPtIdx[j] = rand() % 3;
    }
    u.session.spawnSeed = time = cycle_count();
    copy_settings((u8 *)&g_LocalGameOptions, (const u8 *)&mpGameSetup);
    g_NW_GameOptions = &g_LocalGameOptions;
    for (i = 0; i < 10; i++) {
        s32 players = g_nwInfo.NumLocalPlayers + g_nwInfo.NumLocalBots;
        level = g_nwInfo.MyStats.rank;
        if (i < players) {
            if (i == 0) {
                sprintf(u.session.playerNames[i], s_PlayerNameFormat, g_nwInfo.MyUserName);
                sprintf(u.session.playerClanTags[0], s_PlayerNameFormat, g_nwInfo.MyTag);
                u.session.playerRank[0] = level[mode];
                u.session.accountIds[0] = g_nwInfo.MyAccountId;
            } else {
                sprintf(u.session.playerNames[i], D_21E010, g_nwInfo.MyUserName, i + 1);
                u.session.playerRank[i] = level[mode] > 0 ? 0 : level[mode];
                u.session.accountIds[i] = -1;
            }
            u.session.playerState[i] = 0;
            u.session.playerClients[i] = g_nwInfo.MyClientIndex;
            u.session.playerTeams[i] = nwGetTeam(*(u8 *)&u.session.gameRules, mpGameSetup.gameFlags[0x22] != 0, g_nwInfo.MyTeam, i);
            u.session.playerSkins[i] = *(u8 *)&g_nwInfo.MySkin;
            u.session.playerTypes[i] = 3;
        } else {
            u.session.playerNames[i][0] = 0;
            u.session.playerClanTags[i][0] = 0;
            u.session.playerState[i] = 0;
            u.session.playerClients[i] = 0xFF;
            u.session.playerTeams[i] = 0xFF;
            u.session.playerSkins[i] = 0xFF;
            u.session.playerTypes[i] = 0;
            u.session.accountIds[i] = -1;
            u.session.playerRank[i] = -1.0f;
            u.session.playerRankDeviation[i] = -1.0f;
        }
    }
    __asm__("" : : "m"(time));
    if (g_nwInfo.onlyLocalPlayers == 0) {
        if (NetCreateObject(&handle, 1, 4, 0, 0, 0, 0, &u.session, D_1A4D30, g_NW_GameSettingsTypeId)) {
            return 1;
        }
        if (NetGetObject(&created, handle)) {
            return 1;
        }
        if (created == 0) {
            return 1;
        }
        g_NW_GameSettings = (struct tNW_GameSettings *)created->CurrentObjectData;
        g_NW_GameSettings->netObjectIndex = handle;
    } else {
        g_NW_GameSettings = &g_LocalGameSettingObject;
        *g_NW_GameSettings = u.session;
        g_NW_GameSettings->netObjectIndex = -1;
    }
    g_nwInfo.NumPlayers = g_NW_GameSettings->numPlayers;
    if (g_nwInfo.onlyLocalPlayers == 0) {
        if (Level <= 0 || (Level >= 0x29 && Level < 0x51) || Level == 0x1A0A || Level == 0x25EC) {
            NetSendObjectFullUpdate(-1, handle);
        }
        level = (s32 *)&g_nwInfo;
        if (((tNW_Info *)level)->onlyLocalPlayers == 0) {
            s32 player = ((tNW_Info *)level)->MyAccountId;
            u8 kind = ((tNW_Info *)level)->MyClientIndex;
            u.message.AccountID = player;
            u.message.MessageID[0] = kind;
            u.message.MessageID[1] = 0;
            MediusGetMySessionKey(u.message.SessionKey);
            MediusGetPlayerInfo(&u.message, nwPlayerInfoCallback, 0);
        }
    }
    return 0;
}

typedef int vu0_q __attribute__((mode(TI)));

GAME_SECTION(nwCreateLocalNetPlayer) s32 nwCreateLocalNetPlayer(s32 id, vu0_q *place, f32 *angles, s32 body_type, f32 health, s32 team, s32 weapon_id, s32 unused, tNW_Player **out) {
    tNW_Player *slot = &g_NetPlayer[id];
    nwPlayerData_t request;
    s32 handle;
    slot->bLocal = 1;
    slot->bSpawned = 1;
    if (out != 0) {
        *out = 0;
    }
    if (slot->pNetPlayerData == 0) {
        nwPlayerData_t *r = &request;
        NetTypeObject *object;
        s32 i, j;
        memset(r, 0, sizeof(request));
        request.accountId = g_nwInfo.MyAccountId;
        request.UID = nwGetUniqueId(0);
        request.playerType = body_type;
        request.playerTeam = team;
        request.hitPoints = health;
        request.handGadget = weapon_id;
        request.timeStamp = g_nwInfo.NetFrameTime;
        request.vPosition = *(vec4 *)place;
        request.lastKeepAlive = 0;
        request.remoteTarget = 0;
        for (i = 0; i < 32; i++) {
            request.cGadgetLevel[i] = 0xFF;
        }
        request.gadgetsWithAmmo = 0;
        request.fpsMode = bootSettings.FirstPersonModeOn[id];
        for (j = 0; j < 3; j++) {
            request.cameraElevationSettings[j] = gCameraElevationSettings[j][id];
            request.cameraAzimuthSettings[j] = gCameraAzimuthSettings[j][id];
            request.cameraRotationSettings[j] = gCameraRotationSettings[j][id];
        }
        request.vRotation.x = angles[0];
        request.vRotation.y = angles[1];
        request.vRotation.z = angles[2];
        request.playerIndex = id;
        __builtin_memcpy(&request.rank, &g_nwInfo.MyStats.rank, sizeof(request.rank));
        if (g_nwInfo.onlyLocalPlayers == 0) {
            if (NetCreateObject(&handle, 1, 2, 0, 0, 0, 0, &request, D_21DFF8, g_NW_PlayerDataTypeId) != 0) {
                return 1;
            }
            if (NetGetObject(&object, handle) != 0) {
                return 1;
            }
            if (object == 0) {
                return 1;
            }
            slot->pNetPlayerData = (nwPlayerData_t *)object->CurrentObjectData;
            if (Level <= 0 || (Level >= 41 && Level <= 80) || Level == 0x1A0A || Level == 0x25EC) {
                NetSendObjectFullUpdate(-1, handle);
            }
        } else {
            g_LocalNetPlayerData[id] = request;
            slot->pNetPlayerData = &g_LocalNetPlayerData[id];
        }
    } else {
        if (out != 0) {
            *out = slot;
        }
        return 1;
    }
    if (g_nwInfo.onlyLocalPlayers == 0
        && (Level <= 0 || (Level >= 41 && Level <= 80) || Level == 0x1A0A || Level == 0x25EC)) {
        NetSetMyClientObject(handle);
    }
    slot->netClientIndex = g_nwInfo.MyClientIndex;
    if (out != 0) {
        *out = slot;
    }
    return 0;
}

#define IS_OPEN() (Level <= 0 || (Level >= 41 && Level <= 80) || Level == 6666 || Level == 9708)
static __inline__ void drop(tReservations *slots, s32 k) {
    g_nwInfo.NumReservations--;
    slots[k] = slots[g_nwInfo.NumReservations];
}
static __inline__ void copy_slot(tReservations *to, const tReservations *from) {
    *to = *from;
}

GAME_SECTION(nwClientJoinMessageCallback) s32 nwClientJoinMessageCallback(s32 a0, s32 a1, s32 id, tNW_ClientJoinMessage *request) {
    tNW_JoinResponseMessage reply;
    tReservations kept[10];
    if (g_nwInfo.SessionMaster != 0 && g_NW_GameSettings != 0) {
        memset(&reply, 0, sizeof(reply));
        reply.status = 1;
        reply.joiningClient = id;
        if (g_NW_GameSettings->playerState[0] >= 7) {
            reply.status = 5;
        }
        if (nwIsPlayerBlocked(request->accountID) != 0) {
            reply.status = 7;
        }
        if (reply.status == 1) {
            s32 i;
            for (i = 0; i < g_nwInfo.MaxPlayers; i++) {
                if (g_NW_GameSettings->playerClients[i] == id) {
                    reply.status = 3;
                }
            }
        }
        if (reply.status == 1) {
            s32 wanted = request->numPlayers + request->extraPartySlots;
            s32 free = 0;
            s32 open;
            s32 now;
            s32 i, k, n;
            for (i = 0; i < g_nwInfo.MaxPlayers; i++) {
                if (g_NW_GameSettings->playerClients[i] == 0xFF) {
                    free++;
                }
            }
            now = __udivdi3(GetTimerSystemTime(), 0x24000);
            for (k = 0; k < g_nwInfo.NumReservations; k++) {
                if (g_nwInfo.Reservations[k].m_timeout < now) {
                    drop(g_nwInfo.Reservations, k);
                }
            }
            open = free;
            for (n = 0; n < g_nwInfo.NumReservations; n++) {
                if (g_nwInfo.Reservations[n].m_id != request->partyID) {
                    open--;
                }
            }
            if (open < wanted) {
                reply.status = 2;
            }
        }
        if (reply.status == 1) {
            s32 found = 0;
            s32 i;
            for (i = 0; i < g_nwInfo.NumClients; i++) {
                if (g_nwInfo.ClientIndex[i] == id) {
                    found = 1;
                }
            }
            if (!found) {
                reply.status = 3;
            }
        }
        if (reply.status == 1) {
            s32 mode = nwCreateGameRules;
            s32 first = -1;
            s32 count = 0;
            s32 i;
            g_NW_GameSettings->numPlayers += request->numPlayers;
            g_nwInfo.NumPlayers = g_NW_GameSettings->numPlayers;
            for (i = 0; i < g_nwInfo.MaxPlayers; i++) {
                if (g_NW_GameSettings->playerClients[i] == 0xFF) {
                    if (count < request->numPlayers) {
                        g_NW_GameSettings->playerClients[i] = id;
                        if (first == -1) {
                            first = i;
                        }
                        sprintf(g_NW_GameSettings->playerNames[i], s_PlayerNameFormatAbs, request->name[count]);
                        sprintf(g_NW_GameSettings->playerClanTags[i], s_PlayerNameFormatAbs, request->clanTag);
                        sprintf(reply.name[i], s_PlayerNameFormatAbs, request->name[count]);
                        sprintf(reply.clanTag[i], s_PlayerNameFormatAbs, request->clanTag);
                        g_NW_GameSettings->playerState[i] = 0;
                        g_NW_GameSettings->playerTeams[i] = nwGetTeam(*(u8 *)&g_NW_GameSettings->gameRules, g_NW_GameOptions->gameFlags[0x22] != 0, request->team[count], i);
                        g_NW_GameSettings->playerSkins[i] = request->skinBytes[count][0];
                        g_NW_GameSettings->accountIds[i] = request->accountID;
                        if (count == 0) {
                            g_NW_GameSettings->playerRank[i] = request->rank[mode];
                        } else {
                            g_NW_GameSettings->playerRank[i] = request->rank[mode] > 0 ? 0 : request->rank[mode];
                        }
                        count++;
                    }
                } else {
                    sprintf(reply.name[i], s_PlayerNameFormatAbs, g_NW_GameSettings->playerNames[i]);
                    sprintf(reply.clanTag[i], s_PlayerNameFormatAbs, g_NW_GameSettings->playerClanTags[i]);
                }
            }
            if (request->partyID != -1) {
                s32 total = 0;
                s32 left = request->numPlayers;
                s32 i, k, n;
                for (i = 0; i < g_nwInfo.NumReservations; i++) {
                    if (left == 0 || g_nwInfo.Reservations[i].m_id != request->partyID) {
                        kept[total] = g_nwInfo.Reservations[i];
                        total++;
                    } else {
                        left--;
                    }
                }
                for (k = 0; k < total; k++) {
                    copy_slot(&g_nwInfo.Reservations[k], &kept[k]);
                }
                g_nwInfo.NumReservations = total;
                if (request->extraPartySlots > 0) {
                    for (n = 0; n < request->extraPartySlots; n++) {
                        u64 cycles = GetTimerSystemTime();
                        s32 *time = &g_nwInfo.Reservations[g_nwInfo.NumReservations].m_timeout;
                        *time = (s32)__udivdi3(cycles, 0x24000) + 10000;
                        g_nwInfo.Reservations[g_nwInfo.NumReservations].m_id = request->partyID;
                        g_nwInfo.NumReservations++;
                    }
                    if (first != -1) {
                        g_nwInfo.LeaderPartyIDs[first] = request->partyID;
                    }
                }
            }
            if (IS_OPEN()) {
                NetSendObjectFullUpdate(-1, g_NW_GameSettings->netObjectIndex);
            }
            nwForceWorldReportNextUpdate();
        }
        if (IS_OPEN()) {
            if (g_nwInfo.onlyLocalPlayers == 0) {
                NetSendApplicationMessage(g_nwInfo.m_RussiaHouseTransportFlagHack | 0x50, (s32)g_nwInfo.MyConnectionIndex, -1, g_NW_ClientJoinResponseId, sizeof(reply), &reply);
            }
        }
    }
    return 88;
}
#undef IS_OPEN
