// GAME_EXTRA_FLAGS: @stackargs
#include "common.h"
#include "game_section.h"
#include "types.h"
#include "nw.h"
#include "stack_args.h"

// Globals defined in retail's nw.cpp .sdata (the final link resolves their addresses).
u8 s_GetMyIpPending __asm__("D_21DFA4") GAME_GP_DATA = 0;
s32 s_FastUpdateFrameCounter __asm__("D_21DFA8") GAME_GP_DATA = 0;
s32 s_RemoteJoinOccurred __asm__("D_21DF9C") GAME_GP_DATA = 0;
s32 s_FrameTimeCounter __asm__("D_21DFAC") GAME_GP_DATA = 0;
s32 s_GleamingTheCubeClientIndex __asm__("D_21DFB4") GAME_GP_DATA = 0;
u8 s_GleamingTheCubeEnabled __asm__("D_21DFB2") GAME_GP_DATA = 0;

typedef struct { s32 x[100]; } LadderStatsBlock;
typedef struct { u8 bytes[0x100]; } Block100;
typedef struct { s32 w[0x100]; } Block1024;
typedef struct { s32 w[0x64]; } LadderStatsCopy;
#define NW_FIELD_OFFSET(type, field) ((s32)&(((type *)0)->field))

extern s32 Level __asm__("Level");
extern s32 g_gameType __asm__("g_gameType");
extern s32 g_gameRules __asm__("g_gameRules");
extern s32 gPendingNetPlayerDeletes __asm__("gPendingNetPlayerDeletes");
// Matching helper: retail declares g_NW_GameSettings as an object containing the
// pointer; this single-member handle keeps GCC's load/scheduling identical.
struct tNW_GameSettingsPtr { struct tNW_GameSettings *settings; };
extern struct tNW_GameSettingsPtr g_NW_GameSettings __asm__("g_NW_GameSettings");
extern stAudioInfo gstAudioInfoData __asm__("D_2120D0");
extern u16 s_MediusMessageID[] __asm__("D_21DFB0");
extern void (*s_GuiSetBusyCallbacks[])(void) __asm__("D_00172414");
extern void (*s_GuiRefreshCallbacks[])(void) __asm__("D_00172418");
extern void (*s_GetPlayerTypeCallback)(void) __asm__("D_21DFA0");
extern u8 sbDisconnectComplete __asm__("D_21DF98");
extern void (*s_JoinCallback)(void) __asm__("D_21DB94");
extern s32 g_totalGamesWithCheaters __asm__("D_21DA64");
extern s32 g_consecutiveGamesWithCheaters __asm__("D_21DA68");
extern u8 g_lastGameDidNotHaveCheater_lui __asm__("D_0021DA6C__lui");
extern u8 g_lastGameDidNotHaveCheater __asm__("g_lastGameDidNotHaveCheater");
extern s32 s_Microprogram0[] __asm__("D_10F1E0");
extern s32 s_Microprogram1[] __asm__("D_1170D0");

extern u64 GetTimerSystemTime(void) __asm__("GetTimerSystemTime");
extern u64 __udivdi3(u64, u64) __asm__("__udivdi3");
extern void *memset(void *, s32, s32) __asm__("memset");
extern void *memcpy(void *, const void *, s32) __asm__("memcpy");
extern char *strncpy(char *, const char *, s32) __asm__("strncpy");
extern char *strcpy(char *, const char *) __asm__("strcpy");
extern s32 DelayThread(s32) __asm__("DelayThread");
extern void srand(s32) __asm__("srand");
extern s32 rand(void) __asm__("rand");
extern void VoiceStop(void) __asm__("VoiceStop");

extern s32 NetUpdate(void) __asm__("NetUpdate");
extern s32 NetSetDefaultDisconnectParams(NetDisconnectParams *) __asm__("NetSetDefaultDisconnectParams");
extern s32 NetDisconnect(NetDisconnectParams *) __asm__("NetDisconnect");
extern s32 NetSetDefaultJoinParams(NetJoinInParams *) __asm__("NetSetDefaultJoinParams");
extern s32 NetJoin(NetJoinInParams *, NetJoinOutParams *) __asm__("NetJoin");
extern s32 NetStreamMediaJoinChannel(HDME, s32) __asm__("NetStreamMediaJoinChannel");
extern s32 NetLeave(HDME) __asm__("NetLeave");
extern s32 NetSetSendAggregationInterval(HDME, s32, s32) __asm__("NetSetSendAggregationInterval");
extern s32 NetGetMyClientIndex(s32 *, HDME) __asm__("NetGetMyClientIndex");
extern s32 NetGetSessionMasterClientIndex(s32 *, HDME) __asm__("NetGetSessionMasterClientIndex");
extern s32 NetGetNetUpdateErrors(NetUpdateConnErrors *) __asm__("NetGetNetUpdateErrors");
extern s32 NetSetDefaultConnectParams(NetConnectInParams *) __asm__("NetSetDefaultConnectParams");
extern s32 NetConnect(NetConnectInParams *, NetConnectOutParams *) __asm__("NetConnect");
extern s32 NetSetDefaultHostPeerToPeerParams(NetHostPeerToPeerInParams *) __asm__("NetSetDefaultHostPeerToPeerParams");
extern s32 NetHostPeerToPeer(NetHostPeerToPeerInParams *, NetHostPeerToPeerOutParams *) __asm__("NetHostPeerToPeer");
extern s32 NetGetConnectStatus(s32 *, HDME) __asm__("NetGetConnectStatus");
extern s32 NetGetLocalTime(s32 *) __asm__("NetGetLocalTime");
extern s32 NetGetTime(HDME, s32 *) __asm__("NetGetTime");

extern s32 nwMGCL_Get_MediusWorldID(void) __asm__("nwMGCL_Get_MediusWorldID");
extern MediusWorldStatus nwMGCL_Get_WorldStatus(void) __asm__("nwMGCL_Get_WorldStatus");
extern u8 nwMGCL_Connected(void) __asm__("nwMGCL_Connected");
extern s32 nwMGCL_Update(void) __asm__("nwMGCL_Update");
extern u8 nwMGCL_AmICurrentHost(void) __asm__("nwMGCL_AmICurrentHost");
extern u8 nwMGCL_IsConnected(void) __asm__("nwMGCL_IsConnected");
extern s32 MediusGetMySessionKey(char *) __asm__("MediusGetMySessionKey");
extern s32 MediusSendPlayerReport(MediusPlayerReport *) __asm__("MediusSendPlayerReport");
extern s32 MediusSendWorldReport(MediusWorldReport *) __asm__("MediusSendWorldReport");
extern s32 MediusSendEndGameReport(MediusEndGameReport *) __asm__("MediusSendEndGameReport");
extern s32 MediusUpdate(void) __asm__("MediusUpdate");
extern s32 MediusUpdateUniverseInformation(void) __asm__("MediusUpdateUniverseInformation");
extern s32 MediusUpdateBare(void) __asm__("MediusUpdateBare");
extern s32 MediusGetMyIP(MediusGetMyIPRequest *, MediusGetMyIPCallback, void *) __asm__("MediusGetMyIP");
extern s32 MediusUpdateLadderStatsWide(MediusUpdateLadderStatsWideRequest *, MediusStatusResponseCallback, void *) __asm__("MediusUpdateLadderStatsWide");
extern s32 MediusAccountUpdateStats(MediusAccountUpdateStatsRequest *, MediusStatusResponseCallback, void *) __asm__("MediusAccountUpdateStats");
extern s32 MediusGetLadderStatsWide(MediusGetLadderStatsWideRequest *, MediusGetLadderStatsWideCallback, void *) __asm__("MediusGetLadderStatsWide");
extern s32 MediusUpdateClanStats(MediusUpdateClanStatsRequest *, MediusUpdateClanStatsCallback, void *) __asm__("MediusUpdateClanStats");

extern void nwGuiSetBusyCallback(void) __asm__("nwGuiSetBusyCallback");
extern void nwGuiRefreshCallback(void) __asm__("nwGuiRefreshCallback");
extern void nwLocalConnectCallback(NetTypeConnectCallbackData *) __asm__("nwLocalConnectCallback");
extern void nwLocalDisconnectCallback(NetTypeConnectCallbackData *) __asm__("nwLocalDisconnectCallback");
extern void nwRemoteConnectCallback(NetTypeClientConnectCallbackData *) __asm__("nwRemoteConnectCallback");
extern void nwRemoteDisconnectConnectCallback(NetTypeClientConnectCallbackData *) __asm__("nwRemoteDisconnectConnectCallback");
extern void nwLocalJoinCallback(NetCompletionData *) __asm__("nwLocalJoinCallback");
extern s32 nwDisconnect(void) __asm__("nwDisconnect");
extern s32 nwShutdown(void) __asm__("nwShutdown");
extern void nwPostJoin(void) __asm__("nwPostJoin");
extern void nwSyncTime(void) __asm__("nwSyncTime");
extern void nwSetMediusErrorCode(s32) __asm__("nwSetMediusErrorCode");
extern s32 nwGetLastMediusError(void) __asm__("nwGetLastMediusError");
extern s32 nwSendPlayerReport(s32, void *) __asm__("nwSendPlayerReport");
extern s32 nwSendWorldReport(s32) __asm__("nwSendWorldReport");
extern s32 nwAccountUpdateStats(void *, s32) __asm__("nwAccountUpdateStats");
extern void nwResetMyReportIntervalTimers(void) __asm__("nwResetMyReportIntervalTimers");
extern void nwCleanUp(void) __asm__("nwCleanUp");
extern void nwVoiceUpdate(void) __asm__("nwVoiceUpdate");
extern void nwVoiceFrameInit(void) __asm__("nwVoiceFrameInit");
extern void nwVoiceFrameDeInit(void) __asm__("nwVoiceFrameDeInit");
extern void nwVoiceSetStreamMediaParams(NetStreamMediaParams *) __asm__("nwVoiceSetStreamMediaParams");
extern void nwVoiceIgnore(s32, s32) __asm__("nwVoiceIgnore");
extern void nwInitGameObjsArray(void) __asm__("nwInitGameObjsArray");
extern void nwCreateLocalGame(void) __asm__("nwCreateLocalGame");
extern u8 nwIsGleamingTheCubeEnabled(void) __asm__("nwIsGleamingTheCubeEnabled");
extern s32 nwGetGleamingTheCubeClientIndex(void) __asm__("nwGetGleamingTheCubeClientIndex");
extern void nwUpdateWorldReportFromGame(void) __asm__("nwUpdateWorldReportFromGame");
extern void nwSetWorldReportGamestatsFromGame(void) __asm__("nwSetWorldReportGamestatsFromGame");
extern void nwUpdateLadderStatsCallback(MediusStatusResponse *, void *) __asm__("nwUpdateLadderStatsCallback");
extern void nwAccountUpdateStatsCallback(MediusStatusResponse *, void *) __asm__("nwAccountUpdateStatsCallback");
extern void nwGetLadderStatsCallback(MediusGetLadderStatsWideResponse *, void *) __asm__("nwGetLadderStatsCallback");
extern void nwUpdateClanStatsCallback(MediusUpdateClanStatsResponse *, void *) __asm__("func_0015C2C0");
extern void nwSMChangeCallback(NetSMChangeData *) __asm__("nwSMChangeCallback");
extern void nwSendGameOptionsCallback(s32) __asm__("nwSendGameOptionsCallback");
extern void nwNetworkEventCallback(const NetRemoteClientEventData *) __asm__("FUN_0015c2d8");
extern void nwSMQueuePush(MediusSystemMessageEntry *) __asm__("nwSMQueuePush");
extern void nwSMQueuePop(void) __asm__("nwSMQueuePop");
extern void nwGetMyIpCallback(MediusGetMyIPResponse *, void *) __asm__("nwGetMyIpCallback");
extern void _load_microprogram(void *) __asm__("_load_microprogram");

s32 nwSetGuiSetBusyCallback(tNW_GuiCallbackPtr cb) __asm__("nwSetGuiSetBusyCallback");
GAME_SECTION(nwSetGuiSetBusyCallback) s32 nwSetGuiSetBusyCallback(tNW_GuiCallbackPtr cb) {
    tNW_GuiCallbackPtr old = g_nwInfo.m_GuiSetBusyCallback;
    g_nwInfo.m_GuiSetBusyCallback = cb;
    return (s32)old;
}

s32 nwSetGuiRefreshCallback(tNW_GuiCallbackPtr cb) __asm__("nwSetGuiRefreshCallback");
GAME_SECTION(nwSetGuiRefreshCallback) s32 nwSetGuiRefreshCallback(tNW_GuiCallbackPtr cb) {
    tNW_GuiCallbackPtr old = g_nwInfo.m_GuiRefreshCallback;
    g_nwInfo.m_GuiRefreshCallback = cb;
    return (s32)old;
}

GAME_SECTION(nwGuiSetBusyCallback) void nwGuiSetBusyCallback(void) {
    if (s_GuiSetBusyCallbacks[0]) {
        s_GuiSetBusyCallbacks[0]();
    }
}

GAME_SECTION(nwGuiRefreshCallback) void nwGuiRefreshCallback(void) {
    if (s_GuiRefreshCallbacks[0]) {
        s_GuiRefreshCallbacks[0]();
    }
}

__asm__(".extern D_21DF98, 1\n");

GAME_SECTION(nwDisconnect) s32 nwDisconnect(void) {
    NetDisconnectParams req;
    s32 v;
    s32 start;
    s32 r;

    v = Level;
    if (v > 0 && (u32)(v - 0x29) >= 0x28 && v != 0x1A0A && v != 0x25EC) {
        g_nwInfo.MyConnectionIndex = 0;
        return 0;
    }
    start = __udivdi3(GetTimerSystemTime(), 0x24000);
    memset(&req, 0, 0x10);
    NetSetDefaultDisconnectParams(&req);
    req.pfLocalDisconnectCallback = nwLocalDisconnectCallback;
    req.ConnectionHandle = g_nwInfo.MyConnectionIndex;
    req.Reason = 1;
    sbDisconnectComplete = 0;
    NetDisconnect(&req);
    while (sbDisconnectComplete == 0) {
        nwGuiRefreshCallback();
        r = NetUpdate();
        if (r != 12 && r != 0) {
            g_nwInfo.State = eNW_STATE_CONNECTFAILURE;
            g_nwInfo.MyConnectionIndex = 0;
            return 1;
        }
        if ((s32)__udivdi3(GetTimerSystemTime(), 0x24000) - start > 15000) {
            g_nwInfo.State = eNW_STATE_CONNECTFAILURE;
            g_nwInfo.MyConnectionIndex = 0;
            return 1;
        }
    }
    g_nwInfo.m_bFlag1681 = 0;
    g_nwInfo.MyConnectionIndex = 0;
    return 0;
}

GAME_SECTION(nwJoinDebug) s32 nwJoinDebug(void) {
    NetJoinInParams join;
    NetJoinOutParams out;
    s32 i;
    s32 v;
    s32 r;
    s32 a;
    s32 b;

    s_GetMyIpPending = 0;
    g_nwInfo.m_RussiaHouseTransportFlagHack = 0;
    g_nwInfo.m_bSessionMasterLagging = 0;
    g_nwInfo.m_LastUdpPacketReceivedFromAnyone = 0;
    for (i = 0; i < 10; i++) {
        g_nwInfo.m_LastPacketReceived[i] = 0;
        g_nwInfo.m_LastUdpPacketReceived[i] = 0;
    }
    if (g_nwInfo.State >= eNW_STATE_JOINSUCCESS) {
        return 0;
    }
    v = g_nwInfo.onlyLocalPlayers;
    if (v == 1) {
        g_nwInfo.m_bVoiceEnabled = v;
        g_nwInfo.State = eNW_STATE_JOINSUCCESS;
        g_nwInfo.MyClientIndex = 0;
        nwPostJoin();
        return 0;
    }
    NetSetDefaultJoinParams(&join);
    join.ConnectionHandle = g_nwInfo.MyConnectionIndex;
    join.NetObjectCount = 5;
    join.SessionMasterStatus = 2;
    join.pfLocalJoinCallback = nwLocalJoinCallback;
    join.pfRemoteClientEventCallback = nwNetworkEventCallback;
    join.pfSMChangeCallback = nwSMChangeCallback;
    join.DataStreamCount = 0;
    strncpy(join.szClientName, g_nwInfo.MyUserName, 0xC);
    if (NetJoin(&join, &out) != 0) {
        return 1;
    }
    g_nwInfo.State = eNW_STATE_JOINPENDING;
    do {
        DelayThread(0x1F4);
        r = NetUpdate();
        if (r != 0 && r != 0xC) {
            nwShutdown();
            return 1;
        }
    } while (g_nwInfo.State == eNW_STATE_JOINPENDING);
    if (g_nwInfo.State != eNW_STATE_JOINSUCCESS) {
        return 1;
    }
    nwPostJoin();
    a = 0x5A;
    if (g_nwInfo.m_bZeroAggregation) {
        a = 0;
    }
    b = 0x5A;
    if (g_nwInfo.m_bZeroAggregation) {
        b = 0;
    }
    if (NetSetSendAggregationInterval(g_nwInfo.MyConnectionIndex, a, b) != 0) {
        return 1;
    }
    NetStreamMediaJoinChannel(g_nwInfo.MyConnectionIndex, 0);
    return 0;
}

GAME_SECTION(nwJoin) s32 nwJoin(void) {
    NetJoinInParams join;
    NetJoinOutParams out;
    s32 *p;
    tNW_Info *d;
    tNW_Info *d2;
    tNW_Info *d3;
    s32 mode;
    s32 var_v1;
    s32 temp_v0;
    s32 a1;
    s32 a2;

    if (g_nwInfo.State >= eNW_STATE_JOINSUCCESS) {
        return 0;
    }
    g_nwInfo.m_bSessionMasterLagging = 0;
    p = (s32 *)g_nwInfo.m_LastUdpPacketReceived;
    g_nwInfo.m_RussiaHouseTransportFlagHack = 0;
    // The two 10-entry timestamp arrays are 0x12C bytes apart in tNW_Info; keep
    // the single-pointer walk so the loop matches retail's code generation.
    var_v1 = 9;
    do {
        *(s32 *)((u8 *)p - 0x12C) = 0;
        var_v1 -= 1;
        *p = 0;
        p++;
    } while (var_v1 >= 0);
    s_GetMyIpPending = 0;
    d = &g_nwInfo;
    d->m_LastUdpPacketReceivedFromAnyone = 0;
    mode = d->onlyLocalPlayers;
    if (mode == 1) {
        g_nwInfo.State = eNW_STATE_JOINSUCCESS;
        if (Level == 0) {
            d->m_bVoiceEnabled = mode;
        }
        d->MyClientIndex = 0;
        nwPostJoin();
        return 0;
    }
    NetStreamMediaJoinChannel(d->MyConnectionIndex, 0);
    g_nwInfo.State = eNW_STATE_JOINPENDING;
    if (NetSetDefaultJoinParams(&join) != 0) {
        return 1;
    }
    join.ConnectionHandle = d->MyConnectionIndex;
    strncpy(join.szClientName, d->MyUserName, 0xC);
    join.NetObjectCount = 3;
    join.SessionMasterStatus = 2;
    join.pfLocalJoinCallback = nwLocalJoinCallback;
    join.pfRemoteClientEventCallback = nwNetworkEventCallback;
    join.pfSMChangeCallback = nwSMChangeCallback;
    join.DataStreamCount = 0;
    if (NetJoin(&join, &out) != 0) {
        return 1;
    }
    nwGuiSetBusyCallback();
    do {
        nwGuiRefreshCallback();
        temp_v0 = NetUpdate();
        if (temp_v0 != 0 && temp_v0 != 0xC) {
            nwShutdown();
            return 1;
        }
        var_v1 = g_nwInfo.State;
    } while (var_v1 == eNW_STATE_JOINPENDING);
    d2 = &g_nwInfo;
    if (var_v1 != eNW_STATE_JOINSUCCESS) {
        return 1;
    }
    nwPostJoin();
    if (d2->m_bZeroAggregation != 0) {
        a1 = 0;
        a2 = 0;
    } else if (d2->m_bPeer2PeerGame != 0) {
        a1 = 0x5A;
        a2 = 0x5A;
    } else {
        a1 = 0;
        a2 = 0x1E;
    }
    d3 = &g_nwInfo;
    return NetSetSendAggregationInterval(d3->MyConnectionIndex, a1, a2) != 0;
}

GAME_SECTION(nwFastUpdate) void nwFastUpdate(void) {
    s32 count = s_FastUpdateFrameCounter + 1;
    s_FastUpdateFrameCounter = count;
    g_nwInfo.NetFrameTime = g_nwInfo.NetFrameTime + 0x10 + (count % 3 != 0);
}

GAME_SECTION(nwUpdate) s32 nwUpdate(void) {
    NetUpdateConnErrors info;
    s32 i;
    s32 s2;
    s32 v1;
    s32 a1;
    s32 cnt;
    s32 last;

    if (g_nwInfo.State < 5) {
        return 0;
    }
    {
        if (g_nwInfo.fastNwUpdate != 0) {
            nwFastUpdate();
            return 0;
        } else {
            if (gPendingNetPlayerDeletes != 0) {
                nwCleanUp();
            }
            if (s_RemoteJoinOccurred != 0) {
                s_RemoteJoinOccurred = 0;
            }
            s2 = g_nwInfo.NetFrameTime;
            if (g_nwInfo.m_bMediusInitialized != 0) {
                nwSyncTime();
                if (g_nwInfo.m_bMUISUpdate != 0) {
                    nwSetMediusErrorCode(MediusUpdateUniverseInformation());
                    nwGetLastMediusError();
                } else {
                    if (nwMGCL_IsConnected() != 0) {
                        nwSetMediusErrorCode(MediusUpdateBare());
                    } else {
                        nwSetMediusErrorCode(MediusUpdate());
                    }
                    nwGetLastMediusError();
                }
                if ((nwMGCL_Connected() != 0) && (nwMGCL_Get_MediusWorldID() != -1)) {
                    if ((g_nwInfo.NetFrameTime >= (g_nwInfo.m_LastPlayerReportTime + 0x3A98)) || (g_nwInfo.m_bForcePlayerReport != 0)) {
                        nwSendPlayerReport(g_nwInfo.NetFrameTime, &g_nwInfo.MyStats);
                    }
                    if ((nwMGCL_AmICurrentHost() != 0) && (g_nwInfo.State >= 7) && ((g_nwInfo.NetFrameTime >= (g_nwInfo.m_LastWorldReportTime + 0x3A98)) || (g_nwInfo.m_bForceWorldReport != 0))) {
                        nwSendWorldReport(g_nwInfo.NetFrameTime);
                    }
                } else {
                    if (g_nwInfo.m_bForcePlayerReport != 0) {
                        nwAccountUpdateStats(&g_nwInfo.MyStats, 0);
                        g_nwInfo.m_bForcePlayerReport = 0;
                    }
                    nwResetMyReportIntervalTimers();
                }
                if (nwMGCL_IsConnected() != 0) {
                    nwVoiceFrameInit();
                    nwMGCL_Update();
                    g_nwInfo.m_LastNetError = 0;
                    info.SizeofNetUpdateErrors = 0x28;
                    NetGetNetUpdateErrors(&info);
                    for (i = 0; i < 4; i++) {
                        v1 = info.aErrors[i].NetError;
                        a1 = (s32)info.aErrors[i].ConnectionHandle;
                        if (v1 != 0) {
                            if ((s32)g_nwInfo.MyConnectionIndex == a1) {
                                g_nwInfo.m_LastNetError = v1;
                                g_nwInfo.m_LastGameServerNetError = v1;
                            } else if ((s32)g_nwInfo.MediusConnectionIndex == a1) {
                                g_nwInfo.m_LastNetError = v1;
                                g_nwInfo.m_LastMediusNetError = v1;
                            }
                            g_nwInfo.m_NumConsecutiveNetErrors = g_nwInfo.m_NumConsecutiveNetErrors + 1;
                        }
                    }
                    last = info.UDPError;
                    if (last != 0) {
                        g_nwInfo.m_LastNetError = last;
                    }
                    if (g_nwInfo.m_LastNetError == 0) {
                        g_nwInfo.m_NumConsecutiveNetErrors = 0;
                    }
                    nwVoiceFrameDeInit();
                }
            } else {
                nwSyncTime();
                nwVoiceFrameInit();
                if ((g_gameType != 0) || (g_gameRules != 0)) {
                    if ((g_nwInfo.originalOnlyLocalPlayers == 0) && ((Level <= 0) || ((u32)(Level - 0x29) < 0x28) || (Level == 0x1A0A) || (Level == 0x25EC))) {
                        NetUpdate();
                    }
                }
                nwVoiceFrameDeInit();
            }
            if ((g_nwInfo.onlyLocalPlayers == 0) && (g_nwInfo.NetFrameTime <= g_nwInfo.LastTrueNetFrameTime)) {
                if (g_nwInfo.TimeBanditsHack < 0xF0) {
                    g_nwInfo.TimeBanditsHack = g_nwInfo.TimeBanditsHack + 1;
                }
            } else {
                g_nwInfo.TimeBanditsHack = g_nwInfo.TimeBanditsHack - 1;
                if (g_nwInfo.TimeBanditsHack < 0) {
                    g_nwInfo.TimeBanditsHack = 0;
                }
            }
            g_nwInfo.LastTrueNetFrameTime = g_nwInfo.NetFrameTime;
            if ((g_nwInfo.onlyLocalPlayers != 0) || (g_nwInfo.TimeBanditsHack >= 0x79)) {
                cnt = s_FrameTimeCounter + 1;
                s_FrameTimeCounter = cnt;
                g_nwInfo.NetFrameTime = s2 + 0x10 + ((cnt % 3) != 0);
            }
            if (g_nwInfo.MyConnectionIndex != 0) {
                if (g_nwInfo.State >= eNW_STATE_JOINSUCCESS) {
                    if ((g_nwInfo.onlyLocalPlayers == 0) && (g_nwInfo.NumClients >= 2) && (g_nwInfo.SessionMaster == 0) &&
                        ((g_nwInfo.NetFrameTime - g_nwInfo.m_LastPacketReceived[(u8)g_nwInfo.m_ClientIndexRemapper[g_nwInfo.SessionMasterClientIndex]]) >= 0x4B1)) {
                        g_nwInfo.m_bSessionMasterLagging = 1;
                    } else {
                        g_nwInfo.m_bSessionMasterLagging = 0;
                    }
                    if ((g_nwInfo.onlyLocalPlayers == 0) && (g_nwInfo.NumClients >= 2) && (Level != 0) &&
                        (g_nwInfo.m_LastUdpPacketReceivedFromAnyone < (g_nwInfo.NetFrameTime - 0x3E8))) {
                        if (s_GetMyIpPending == 0) {
                            *(u8 *)&info = 0;
                            MediusGetMySessionKey(((MediusGetMyIPRequest *)&info)->SessionKey);
                            if (MediusGetMyIP((MediusGetMyIPRequest *)&info, nwGetMyIpCallback, 0) == 0) {
                                s_GetMyIpPending = 1;
                            }
                        } else {
                            goto blk79;
                        }
                    } else {
blk79:
                        if ((g_nwInfo.NetFrameTime - 0x3E8) < g_nwInfo.m_LastUdpPacketReceivedFromAnyone) {
                            s_GetMyIpPending = 0;
                        }
                    }
                }
            }
            if (g_nwInfo.m_bVoiceEnabled != 0) {
                nwVoiceUpdate();
            }
            if (g_nwInfo.INukedTheMicroCode != 0) {
                _load_microprogram(s_Microprogram0);
                _load_microprogram(s_Microprogram1);
                g_nwInfo.INukedTheMicroCode = 0;
            }
        }
    }
    return 0;
}

GAME_SECTION(nwLocalConnectCallback) void nwLocalConnectCallback(NetTypeConnectCallbackData *data) {
}

GAME_SECTION(nwLocalDisconnectCallback) void nwLocalDisconnectCallback(NetTypeConnectCallbackData *data) {
    extern u8 D_001737E1_[] __asm__("D_001737E1_");
    D_001737E1_[0] = 1;
    sbDisconnectComplete = 1;
}

GAME_SECTION(nwRemoteConnectCallback) void nwRemoteConnectCallback(NetTypeClientConnectCallbackData *data) {
}

GAME_SECTION(nwRemoteDisconnectConnectCallback) void nwRemoteDisconnectConnectCallback(NetTypeClientConnectCallbackData *data) {
}

GAME_SECTION(nwLocalJoinCallback) void nwLocalJoinCallback(NetCompletionData *pCompletionData) {
    if (pCompletionData == 0 || pCompletionData->Result != 0) {
        g_nwInfo.State = eNW_STATE_JOINFAILURE;
        return;
    }
    if (NetGetMyClientIndex(&g_nwInfo.MyClientIndex, g_nwInfo.MyConnectionIndex) != 0) {
        g_nwInfo.State = eNW_STATE_JOINFAILURE;
        return;
    }
    g_nwInfo.State = eNW_STATE_JOINSUCCESS;
    g_nwInfo.m_bVoiceEnabled = 1;
    g_nwInfo.ClientIndex[g_nwInfo.NumClients] = g_nwInfo.MyClientIndex;
    g_nwInfo.m_ClientIndexRemapper[g_nwInfo.MyClientIndex] = g_nwInfo.NumClients;
    g_nwInfo.NumClients = g_nwInfo.NumClients + 1;
}

GAME_SECTION(nwLeaveGame) void nwLeaveGame(void) {
    MediusEndGameReport endGameReport;

    if (nwMGCL_AmICurrentHost() != 0) {
        if (g_nwInfo.m_bMediusConnected != 0) {
            nwUpdateWorldReportFromGame();
            g_nwInfo.m_WorldReport.WorldStatus = 3;
            nwSetMediusErrorCode(MediusSendWorldReport(&g_nwInfo.m_WorldReport));
            nwGetLastMediusError();
            endGameReport.FinalScore = 0;
            endGameReport.WinningPlayer[0] = 0;
            endGameReport.WinningTeam[0] = 0;
            MediusGetMySessionKey(endGameReport.SessionKey);
            endGameReport.MediusWorldID = nwMGCL_Get_MediusWorldID();
            nwSetMediusErrorCode(MediusSendEndGameReport(&endGameReport));
            nwGetLastMediusError();
        }
    }
    g_nwInfo.m_bVoiceEnabled = 0;
    VoiceStop();
    if (g_nwInfo.State == eNW_STATE_JOINSUCCESS) {
        NetLeave(g_nwInfo.MyConnectionIndex);
        g_nwInfo.State = eNW_STATE_CONNECTSUCCESS;
        nwDisconnect();
        g_nwInfo.SessionMaster = 0;
        g_nwInfo.State = eNW_STATE_NETREGISTERED;
        g_nwInfo.newSessionMaster = 0;
        if (nwIsGleamingTheCubeEnabled() == 0) {
            g_nwInfo.MyClientIndex = -1;
        }
        g_nwInfo.UniqueIdCnt = 1;
        g_nwInfo.MyConnectionIndex = 0;
        g_nwInfo.NumClients = 0;
        g_nwInfo.NumPlayers = 0;
        g_nwInfo.NumReservations = 0;
        if (nwIsGleamingTheCubeEnabled() == 0) {
            nwInitGameObjsArray();
        }
        nwResetMyReportIntervalTimers();
    }
}

GAME_SECTION(nwSetMediusErrorCode) void nwSetMediusErrorCode(s32 val) {
    g_nwInfo.m_LastMediusError = val;
}

GAME_SECTION(nwGetLastMediusError) s32 nwGetLastMediusError(void) {
    return g_nwInfo.m_LastMediusError;
}

GAME_SECTION(nwForcePlayerReportNextUpdate) void nwForcePlayerReportNextUpdate(void) {
    g_nwInfo.m_bForcePlayerReport = 1;
}

GAME_SECTION(nwSendPlayerReport) s32 nwSendPlayerReport(s32 arg0, void *arg1) {
    MediusPlayerReport report;
    s32 t;
    s32 r;
    s32 ret;

    t = nwMGCL_Get_MediusWorldID();
    if (t < 0) {
        ret = 0;
    } else {
        g_nwInfo.m_bForcePlayerReport = 0;
        g_nwInfo.m_LastPlayerReportTime = arg0;
        memset(&report, 0, 0x118);
        MediusGetMySessionKey(report.SessionKey);
        report.MediusWorldID = t;
        *(tNW_PlayerInfoStats *)report.Stats = *(tNW_PlayerInfoStats *)arg1;
        r = MediusSendPlayerReport(&report);
        nwSetMediusErrorCode(r);
        ret = nwGetLastMediusError() == 0;
    }
    return ret;
}

GAME_SECTION(nwInitializeWorldReportFromGameInfo) void nwInitializeWorldReportFromGameInfo(MediusGameInfoResponse *p_info) {
    g_nwInfo.m_WorldReport.MediusWorldID = nwMGCL_Get_MediusWorldID();
    g_nwInfo.m_WorldReport.PlayerCount = p_info->PlayerCount;
    strncpy(g_nwInfo.m_WorldReport.GameName, p_info->GameName, 0x40);
    *(Block100 *)g_nwInfo.m_WorldReport.GameStats = *(Block100 *)p_info->GameStats;
    g_nwInfo.m_WorldReport.MinPlayers = p_info->MinPlayers;
    g_nwInfo.m_WorldReport.MaxPlayers = p_info->MaxPlayers;
    g_nwInfo.m_WorldReport.GameLevel = p_info->GameLevel;
    g_nwInfo.m_WorldReport.PlayerSkillLevel = p_info->PlayerSkillLevel;
    g_nwInfo.m_WorldReport.RulesSet = p_info->RulesSet;
    g_nwInfo.m_WorldReport.GenericField1 = p_info->GenericField1;
    g_nwInfo.m_WorldReport.GenericField2 = p_info->GenericField2;
    g_nwInfo.m_WorldReport.GenericField3 = p_info->GenericField3;
    g_nwInfo.m_WorldReport.GenericField4 = p_info->GenericField4;
    g_nwInfo.m_WorldReport.GenericField5 = p_info->GenericField5;
    g_nwInfo.m_WorldReport.GenericField6 = p_info->GenericField6;
    g_nwInfo.m_WorldReport.GenericField7 = p_info->GenericField7;
    g_nwInfo.m_WorldReport.GenericField8 = p_info->GenericField8;
    g_nwInfo.m_WorldReport.WorldStatus = p_info->WorldStatus;
}

GAME_SECTION(nwSetWorldReportGamestatsFromGame) void nwSetWorldReportGamestatsFromGame(void) {
    memset(g_nwInfo.m_WorldReport.GameStats, 0, 0x100);
}

GAME_SECTION(nwUpdateWorldReportFromGame) void nwUpdateWorldReportFromGame(void)
{
    s32 first = nwMGCL_Get_MediusWorldID();
    g_nwInfo.m_WorldReport.MediusWorldID = first;
    g_nwInfo.m_WorldReport.WorldStatus = nwMGCL_Get_WorldStatus();
    g_nwInfo.m_WorldReport.PlayerCount = g_nwInfo.NumPlayers;
    nwSetWorldReportGamestatsFromGame();
}

GAME_SECTION(nwForceWorldReportNextUpdate) void nwForceWorldReportNextUpdate(void) {
    g_nwInfo.m_bForceWorldReport = 1;
}

GAME_SECTION(nwSendWorldReport) s32 nwSendWorldReport(s32 value) {
    s32 result;
    s32 counter;
    if (g_NW_GameSettings.settings != 0) {
        counter = 9;
        do {
            counter -= 1;
        } while (counter >= 0);
    }
    result = 0;
    if (nwMGCL_AmICurrentHost() != 0) {
        if (g_nwInfo.m_bMediusConnected != 0) {
            g_nwInfo.m_LastWorldReportTime = value;
            g_nwInfo.m_bForceWorldReport = 0;
            nwUpdateWorldReportFromGame();
            nwSetMediusErrorCode(MediusSendWorldReport(&g_nwInfo.m_WorldReport));
            result = nwGetLastMediusError() == 0;
        }
    }
    return result;
}

GAME_SECTION(nwUpdateLadderStats) s32 nwUpdateLadderStats(s32 which, LadderStatsBlock *src)
{
    MediusUpdateLadderStatsWideRequest req;
    s32 start;
    s32 ok;

    *(u16 *)req.MessageID = s_MediusMessageID[0];
    req.LadderType = which;
    *(LadderStatsBlock *)req.Stats = *src;
    g_nwInfo.m_bUpdateLadderStatsPending = 1;
    start = __udivdi3(GetTimerSystemTime(), 0x24000);
    nwSetMediusErrorCode(MediusUpdateLadderStatsWide(&req, nwUpdateLadderStatsCallback, 0));
    nwGuiSetBusyCallback();
    ok = 1;
    while (g_nwInfo.m_bUpdateLadderStatsPending != 0) {
        if (nwGetLastMediusError() != 0) {
            ok = 0;
            break;
        }
        nwGuiRefreshCallback();
        if ((s32)__udivdi3(GetTimerSystemTime(), 0x24000) - start >= 0x1389) {
            ok = 0;
            break;
        }
    }
    g_nwInfo.m_bUpdateLadderStatsPending = 0;
    if (ok != 0 && g_nwInfo.m_UpdateLadderStatsStatus != 0) {
        ok = 0;
    }
    return ok;
}

GAME_SECTION(nwVoiceOnlyUpdate) void nwVoiceOnlyUpdate(void) {
    if (g_nwInfo.m_bVoiceEnabled != 0) {
        nwVoiceUpdate();
    }
    if (g_nwInfo.INukedTheMicroCode != 0) {
        _load_microprogram(s_Microprogram0);
        _load_microprogram(s_Microprogram1);
        g_nwInfo.INukedTheMicroCode = 0;
    }
}

GAME_SECTION(nwUpdateLadderStatsCallback) void nwUpdateLadderStatsCallback(MediusStatusResponse *p_response, void *p_arg) {
    g_nwInfo.m_bUpdateLadderStatsPending = 0;
    g_nwInfo.m_UpdateLadderStatsStatus = p_response->StatusCode;
}

GAME_SECTION(nwAccountUpdateStats) s32 nwAccountUpdateStats(u8 *info, s32 wait) {
    MediusAccountUpdateStatsRequest req;
    u8 *p;
    s32 crc;
    s32 i;
    s32 start;
    s32 ok;
    s32 z;
    s32 poly;

    g_lastGameDidNotHaveCheater = g_lastGameDidNotHaveCheater_lui;
    memset(&req, 0, 0x126);
    *(u16 *)req.MessageID = s_MediusMessageID[0];
    strcpy(req.SessionKey, g_nwInfo.MySessionKey);
    g_nwInfo.m_bAccountUpdateStatsPending = 1;
    crc = -1;
    poly = 0xEDB88320;
    for (p = info; p < info + 0x28; p++) {
        crc ^= *p;
        for (i = 7; i >= 0; i--) {
            if (crc & 1) {
                crc = (crc >> 1) ^ poly;
            } else {
                crc >>= 1;
            }
        }
    }
    crc ^= 0x1725DFAD;
    // Byte-offset access keeps retail's store ordering/aliasing around these fields.
    *(s32 *)(info + NW_FIELD_OFFSET(tNW_PlayerInfoStats, totalGamesWithCheaters)) = g_totalGamesWithCheaters ^ (crc & 0xFFFF);
    *(s32 *)(info + NW_FIELD_OFFSET(tNW_PlayerInfoStats, consecutiveGamesWithCheaters)) = g_consecutiveGamesWithCheaters ^ ((u32)crc >> 16);
    z = g_lastGameDidNotHaveCheater == 0;
    info[NW_FIELD_OFFSET(tNW_PlayerInfoStats, lastGameHadCheater)] = crc ^ z;
    __builtin_memcpy(req.Stats, info, 0x34);
    start = __udivdi3(GetTimerSystemTime(), 0x24000);
    nwSetMediusErrorCode(MediusAccountUpdateStats(&req, nwAccountUpdateStatsCallback, 0));
    if (wait == 0) {
        return 1;
    }
    nwGuiSetBusyCallback();
    ok = 1;
    while (g_nwInfo.m_bAccountUpdateStatsPending != 0) {
        if (nwGetLastMediusError() != 0) {
            ok = 0;
            break;
        }
        nwGuiRefreshCallback();
        if ((s32)__udivdi3(GetTimerSystemTime(), 0x24000) - start >= 0x1389) {
            ok = 0;
            break;
        }
    }
    g_nwInfo.m_bAccountUpdateStatsPending = 0;
    if (ok != 0 && g_nwInfo.m_AccountUpdateStatsStatus != 0) {
        ok = 0;
    }
    return ok;
}

GAME_SECTION(nwAccountUpdateStatsCallback) void nwAccountUpdateStatsCallback(MediusStatusResponse *p_response, void *p_arg) {
    g_nwInfo.m_bAccountUpdateStatsPending = 0;
    g_nwInfo.m_AccountUpdateStatsStatus = p_response->StatusCode;
}

GAME_SECTION(nwGetLadderStats) s32 nwGetLadderStats(s32 arg0, s32 arg1, s32 arg2) {
    MediusGetLadderStatsWideRequest req;
    s32 start;
    s32 result;

    req.AccountID_or_ClanID = arg0;
    req.LadderType = arg1;
    *(u16 *)req.MessageID = s_MediusMessageID[0];
    g_nwInfo.m_bGetLadderStatsPending = 1;
    start = (s32)(GetTimerSystemTime() / 0x24000);
    g_nwInfo.m_LadderStatDest = (int *)arg2;
    nwSetMediusErrorCode(MediusGetLadderStatsWide(&req, nwGetLadderStatsCallback, 0));
    nwGuiSetBusyCallback();
    result = 1;
    while (g_nwInfo.m_bGetLadderStatsPending != 0) {
        if (nwGetLastMediusError() != 0) {
            result = 0;
            break;
        }
        nwGuiRefreshCallback();
        if ((s32)(GetTimerSystemTime() / 0x24000) - start > 5000) {
            result = 0;
            break;
        }
    }
    g_nwInfo.m_bGetLadderStatsPending = 0;
    if (result != 0 && g_nwInfo.m_GetLadderStatsStatus != 0) {
        result = 0;
    }
    return result;
}

GAME_SECTION(nwGetLadderStatsCallback) void nwGetLadderStatsCallback(MediusGetLadderStatsWideResponse *p_response, void *p_arg) {
    g_nwInfo.m_bGetLadderStatsPending = 0;
    *(LadderStatsCopy *)g_nwInfo.m_LadderStatDest = *(LadderStatsCopy *)p_response->Stats;
    g_nwInfo.m_GetLadderStatsStatus = p_response->StatusCode;
}

GAME_SECTION(nwUpdateClanStats) s32 nwUpdateClanStats(s32 arg0, Block100 *arg1) {
    MediusUpdateClanStatsRequest req;
    s32 start;
    s32 ok;

    *(u16 *)req.MessageID = s_MediusMessageID[0];
    MediusGetMySessionKey(req.SessionKey);
    req.ClanID = arg0;
    *(Block100 *)req.Stats = *arg1;
    g_nwInfo.m_bUpdateClanStatsPending = 1;
    start = __udivdi3(GetTimerSystemTime(), 0x24000);
    nwSetMediusErrorCode(MediusUpdateClanStats(&req, nwUpdateClanStatsCallback, 0));
    nwGuiSetBusyCallback();
    ok = 1;
    while (g_nwInfo.m_bUpdateClanStatsPending != 0) {
        if (nwGetLastMediusError() != 0) {
            ok = 0;
            break;
        }
        nwGuiRefreshCallback();
        if ((s32)__udivdi3(GetTimerSystemTime(), 0x24000) - start >= 0x1389) {
            ok = 0;
            break;
        }
    }
    g_nwInfo.m_bUpdateClanStatsPending = 0;
    if (ok != 0 && g_nwInfo.m_UpdateClanStatsStatus != 0) {
        ok = 0;
    }
    return ok;
}

GAME_SECTION(func_0015C2C0) void nwUpdateClanStatsCallback(MediusUpdateClanStatsResponse *p_response, void *p_arg) {
    g_nwInfo.m_bUpdateClanStatsPending = 0;
    g_nwInfo.m_UpdateClanStatsStatus = p_response->StatusCode;
}

GAME_SECTION(FUN_0015c2d8) void nwNetworkEventCallback(const NetRemoteClientEventData *event) {
    tReservations filtered[10];
    s32 remove, i, id, first, count;

    if (!event)
        return;
    if (event->EventType == 0) {
        g_nwInfo.ClientIndex[g_nwInfo.NumClients] = event->ClientIndex;
        g_nwInfo.m_ClientIndexRemapper[event->ClientIndex] = g_nwInfo.NumClients;
        ++g_nwInfo.NumClients;
        if (g_nwInfo.SessionMaster)
            nwSendGameOptionsCallback(event->ClientIndex);
    }
    if (event->EventType != 1)
        return;
    remove = 1;
    if (nwIsGleamingTheCubeEnabled() && event->ClientIndex == nwGetGleamingTheCubeClientIndex())
        remove = 0;

    if (g_NW_GameSettings.settings && remove) {
        first = -1;
        for (i = 0; i < 10; ++i) {
            if (g_NW_GameSettings.settings->playerClients[i] != event->ClientIndex)
                continue;
            if (first == -1)
                first = i;
            if (g_NW_GameSettings.settings->playerState[0] >= 7 && !g_nwInfo.playerHasBeenDeleted[i]) {
                strcpy(g_nwInfo.deletedPlayerName[i], g_NW_GameSettings.settings->playerNames[i]);
                g_nwInfo.deletedPlayerTeam[i] = g_NW_GameSettings.settings->playerTeams[i];
                g_nwInfo.deletedPlayerAccountId[i] = g_NW_GameSettings.settings->accountIds[i];
                g_nwInfo.playerHasBeenDeleted[i] = 1;
            }
            --g_NW_GameSettings.settings->numPlayers;
            g_nwInfo.NumPlayers = g_NW_GameSettings.settings->numPlayers;
            g_NW_GameSettings.settings->playerNames[i][0] = 0;
            if (i == 0 && g_nwInfo.SessionMaster && g_NW_GameSettings.settings->playerState[0] < 7)
                g_NW_GameSettings.settings->playerState[0] = 7;
            else if (i != 0)
                g_NW_GameSettings.settings->playerState[i] = 0;

            g_NW_GameSettings.settings->playerClients[i] = 0xFF;
            g_NW_GameSettings.settings->playerTeams[i] = 0xFF;
            g_NW_GameSettings.settings->accountIds[i] = -1;
            g_NW_GameSettings.settings->playerClanTags[i][0] = 0;
            g_NW_GameSettings.settings->playerTypes[i] = 0;
        }

        if (first != -1) {
            s32 key = g_nwInfo.LeaderPartyIDs[first];
            if (key != -1) {
                s32 kept = 0, k, j;
                for (k = 0; k < g_nwInfo.NumReservations; ++k) {
                    if (g_nwInfo.Reservations[k].m_id != key)
                        filtered[kept++] = g_nwInfo.Reservations[k];
                }
                for (j = 0; j < kept; ++j)
                    g_nwInfo.Reservations[j] = filtered[j];
                g_nwInfo.NumReservations = kept;
                g_nwInfo.LeaderPartyIDs[first] = -1;
            }
        }
        nwForceWorldReportNextUpdate();
    }

    if (remove) {
        s32 slot;
        for (slot = 0; slot < g_nwInfo.NumClients; ++slot) {
            if (g_nwInfo.ClientIndex[slot] == event->ClientIndex) {
                count = g_nwInfo.NumClients;
                id = g_nwInfo.ClientIndex[count - 1];
                g_nwInfo.ClientIndex[slot] = id;
                g_nwInfo.m_ClientIndexRemapper[id] = slot;
                break;
            }
        }
        --g_nwInfo.NumClients;
    }
}

GAME_SECTION(nwSMChangeCallback) void nwSMChangeCallback(NetSMChangeData *pSMChangeData) {
    s32 v = pSMChangeData->SMClientIndex;

    g_nwInfo.SessionMaster = 0;
    g_nwInfo.SessionMasterClientIndex = v;
    if (g_nwInfo.MyClientIndex == pSMChangeData->SMClientIndex) {
        g_nwInfo.SessionMaster = 1;
    }
    g_nwInfo.newSessionMaster = 1;
}

GAME_SECTION(nwGetUniqueId) s32 nwGetUniqueId(s32 arg0) {
    s32 temp_a2 = g_nwInfo.UniqueIdCnt;
    s32 hi = (g_nwInfo.MyClientIndex << 0x1C) | (arg0 << 0x18);
    g_nwInfo.UniqueIdCnt = temp_a2 + 1;
    return hi | temp_a2;
}

GAME_SECTION(nwSetGetPlayerTypeCallback) void nwSetGetPlayerTypeCallback(void (*callback)(void)) {
    s_GetPlayerTypeCallback = callback;
}

GAME_SECTION(nwResetMyReportIntervalTimers) void nwResetMyReportIntervalTimers(void) {
    g_nwInfo.m_LastWorldReportTime = 0;
    g_nwInfo.m_LastPlayerReportTime = 0;
}

GAME_SECTION(nwGetGleamingTheCubeClientIndex) s32 nwGetGleamingTheCubeClientIndex(void) {
    return s_GleamingTheCubeClientIndex;
}

GAME_SECTION(nwEnableGleamingTheCube) void nwEnableGleamingTheCube(s32 v) {
    s_GleamingTheCubeClientIndex = v;
    s_GleamingTheCubeEnabled = 1;
}

GAME_SECTION(nwDisableGleamingTheCube) void nwDisableGleamingTheCube(void) {
    s_GleamingTheCubeEnabled = 0;
    s_GleamingTheCubeClientIndex = -1;
}

GAME_SECTION(nwIsGleamingTheCubeEnabled) u8 nwIsGleamingTheCubeEnabled(void) {
    return s_GleamingTheCubeEnabled;
}

GAME_SECTION(nwSystemMessageCallback) void nwSystemMessageCallback(NetTypeSystemMessageData *pSysData) {
    MediusSystemMessageEntry entry;
    u32 n;

    memset(&entry, 0, 0x420);
    n = 0x400;
    if (pSysData->nMessageLength < 0x401) {
        n = pSysData->nMessageLength;
    }
    memcpy(entry.systemMessageText, pSysData->pMessage, n);
    entry.systemMessage = *pSysData;
    entry.systemMessage.pMessage = entry.systemMessageText;
    nwSMQueuePush(&entry);
}

GAME_SECTION(nwGotSystemMessage) s32 nwGotSystemMessage(void) {
    return g_nwInfo.SystemMessageQueue[0].bDirty != 0;
}

GAME_SECTION(nwSMQueuePush) void nwSMQueuePush(MediusSystemMessageEntry *entry) {
    s32 i;

    for (i = 0; i < 3; i++) {
        if (g_nwInfo.SystemMessageQueue[i].bDirty == 0) {
            break;
        }
    }
    if (i < 3) {
        g_nwInfo.SystemMessageQueue[i].systemMessage = entry->systemMessage;
        *(Block1024 *)g_nwInfo.SystemMessageQueue[i].systemMessageText = *(Block1024 *)entry->systemMessageText;
        g_nwInfo.SystemMessageQueue[i].bDirty = 1;
    }
}

GAME_SECTION(nwSMQueuePop) void nwSMQueuePop(void) {
    s32 i;

    for (i = 0; i < 2; i++) {
        g_nwInfo.SystemMessageQueue[i].systemMessage = g_nwInfo.SystemMessageQueue[i + 1].systemMessage;
        *(Block1024 *)g_nwInfo.SystemMessageQueue[i].systemMessageText = *(Block1024 *)g_nwInfo.SystemMessageQueue[i + 1].systemMessageText;
        g_nwInfo.SystemMessageQueue[i].bDirty = g_nwInfo.SystemMessageQueue[i + 1].bDirty;
    }
    memset(&g_nwInfo.SystemMessageQueue[2].systemMessage, 0, 0x1C);
    memset(g_nwInfo.SystemMessageQueue[2].systemMessageText, 0, 0x400);
    g_nwInfo.SystemMessageQueue[2].bDirty = 0;
}

GAME_SECTION(nwGetMyIpCallback) void nwGetMyIpCallback(MediusGetMyIPResponse *pResponse, void *arg) {
    s_GetMyIpPending = 0;
    g_nwInfo.m_LastUdpPacketReceivedFromAnyone = g_nwInfo.NetFrameTime;
}

GAME_SECTION(nwSetIgnoreListData) void nwSetIgnoreListData(s32 a, s32 b) {
    g_nwInfo.mpIgnoreListNumEntries = (int *)a;
    g_nwInfo.mpIgnoreListEntries = (int *)b;
}

GAME_SECTION(nwIsIgnored) s32 nwIsIgnored(s32 arg0) {
    s32 *cnt;
    s32 *tbl;
    s32 i;

    cnt = g_nwInfo.mpIgnoreListNumEntries;
    if (cnt != 0) {
        tbl = g_nwInfo.mpIgnoreListEntries;
        if (tbl != 0) {
            for (i = 0; i < *cnt; i++) {
                if (tbl[i] == arg0) {
                    return 1;
                }
            }
        }
    }
    return 0;
}

GAME_SECTION(_load_microprogram) void _load_microprogram(u64 *data) {
    {
        s32 spin = 0x10;
        while (*(volatile u32 *)0x10008000 & 0x100) {
            __asm__ volatile(
                ".set noreorder\n.set noat\n"
                "1:\n"
                "\tnop\n\tnop\n\tnop\n\tnop\n\tnop\n\tnop\n"
                "\tbgtz $0, 1b\n"
                "\tnop\n"
                "\taddi $0, $0, -0x2\n"
                "\tnop\n\tnop\n"
                ".set at\n.set reorder\n"
                : : "r"(spin) : "memory");
        }
    }
    *(volatile u32 *)0x10008020 = 0;
    *(volatile u32 *)0x10008030 = (u32)data & 0xfffffff;
    *(volatile u32 *)0x10008000 = 0x145;
    {
        s32 spin = 0x10;
        while (*(volatile u32 *)0x10008000 & 0x100) {
            __asm__ volatile(
                ".set noreorder\n.set noat\n"
                "1:\n"
                "\tnop\n\tnop\n\tnop\n\tnop\n\tnop\n\tnop\n"
                "\tbgtz $0, 1b\n"
                "\tnop\n"
                "\taddi $0, $0, -0x2\n"
                "\tnop\n\tnop\n"
                ".set at\n.set reorder\n"
                : : "r"(spin) : "memory");
        }
    }
}

static __inline__ s32 cycles(void) {
    unsigned int count;
    __asm__ __volatile__("mfc0 %0, $9" : "=r"(count));
    __asm__ __volatile__("sync.p");
    return count;
}

GAME_SECTION(nwConnect) s32 nwConnect(const NetConnectionInfo *address) {
    NetConnectInParams open;
    NetConnectOutParams opened;
    s32 state;
    s32 start;
    s32 error;
    s32 i;
    s32 port;

    g_nwInfo.m_bFlag1681 = 0;
    if (g_nwInfo.State >= eNW_STATE_CONNECTSUCCESS) {
        return 0;
    }
    if (Level == 0) {
        s32 player;
        nwInitGameObjsArray();
        g_NW_GameSettings.settings = 0;
        for (player = 0; player < 10; player++) {
            nwVoiceIgnore(player, 1);
        }
    }
    for (i = 0; i < 10; i++) {
        g_nwInfo.sendMessageToPlayerClient[i] = -1;
        g_nwInfo.playerHasBeenDeleted[i] = 0;
        g_nwInfo.deletedPlayerName[i][0] = 0;
        g_nwInfo.deletedPlayerTeam[i] = 0xFF;
        g_nwInfo.deletedPlayerAccountId[i] = -1;
    }
    if (g_nwInfo.onlyLocalPlayers == 1) {
        g_nwInfo.MyConnectionIndex = 0;
        g_nwInfo.State = eNW_STATE_CONNECTSUCCESS;
        return 0;
    }
    if (g_nwInfo.State >= eNW_STATE_JOINSUCCESS) {
        return 0;
    }
    s_RemoteJoinOccurred = 0;
    if (nwMGCL_AmICurrentHost() && g_nwInfo.m_bPeer2PeerGame) {
        g_nwInfo.State = eNW_STATE_CONNECTSUCCESS;
        return 0;
    }
    g_nwInfo.State = eNW_STATE_CONNECTPENDING;
    memset(&open, 0, sizeof(open));
    memset(&opened, 0, sizeof(opened));
    if (NetSetDefaultConnectParams(&open) != 0) {
        return 1;
    }
    srand((s32)cycles());
    port = rand() % 500 + 0x1964;
    open.ConnectionInfo = *address;
    open.pfLocalConnectCallback = nwLocalConnectCallback;
    open.pfLocalDisconnectCallback = nwLocalDisconnectCallback;
    open.pfRemoteClientConnectCallback = nwRemoteConnectCallback;
    open.pfRemoteClientDisconnectCallback = nwRemoteDisconnectConnectCallback;
    open.MaxClients = 10;
    open.pfPeerToPeerHostChangeCallback = 0;
    open.pHostChangeCallbackData = 0;
    open.AuxUDPBindPort = port;
    open.SendBufferSize = 0x4000;
    open.RecvBufferSize = 0x4000;
    nwVoiceSetStreamMediaParams(&open.StreamMediaParams);
    state = 2;
    if (NetConnect(&open, &opened) != 0) {
        return 1;
    }
    start = __udivdi3(GetTimerSystemTime(), 0x24000);
    nwGuiSetBusyCallback();
    while (state == 2) {
        nwGuiRefreshCallback();
        error = NetUpdate();
        if ((error != 12 && (error != 0 || (s32)__udivdi3(GetTimerSystemTime(), 0x24000) - start > 15000))
            || NetGetConnectStatus(&state, opened.ConnectionHandle) != 0) {
            goto failed;
        }
    }
    if (state == 1) {
        g_nwInfo.State = eNW_STATE_CONNECTSUCCESS;
        g_nwInfo.MyConnectionIndex = opened.ConnectionHandle;
        return 0;
    }
failed:
    g_nwInfo.State = eNW_STATE_CONNECTFAILURE;
    return 1;
}

GAME_SECTION(nwConnectDebug) s32 nwConnectDebug(const NetAddress *netAddress) {
    NetConnectInParams open;
    NetHostPeerToPeerInParams listen;
    NetConnectOutParams opened;
    NetHostPeerToPeerOutParams listened;
    s32 state;
    s32 waits;
    s32 error;

    g_nwInfo.m_bFlag1681 = 0;
    if (g_nwInfo.onlyLocalPlayers == 1) {
        g_nwInfo.MyConnectionIndex = 0;
        g_nwInfo.State = eNW_STATE_CONNECTSUCCESS;
        return 0;
    }
    if (g_nwInfo.State >= eNW_STATE_JOINSUCCESS) {
        return 0;
    }
    waits = netAddress == 0;
    if (!waits) {
        memset(&open, 0, sizeof(open));
        NetSetDefaultConnectParams(&open);
        open.ConnectionInfo.AddressList.aAddressList[0] = *netAddress;
        open.ConnectionInfo.Type = NetConnectionTypePeerToPeerUDP;
        open.pfLocalConnectCallback = nwLocalConnectCallback;
        open.pfLocalDisconnectCallback = 0;
        open.pfRemoteClientConnectCallback = nwRemoteConnectCallback;
        open.MaxClients = 0x10;
        open.pfRemoteClientDisconnectCallback = 0;
        open.pfPeerToPeerHostChangeCallback = 0;
        open.pHostChangeCallbackData = 0;
        open.SendBufferSize = 0x8000;
        open.RecvBufferSize = 0x8000;
        nwVoiceSetStreamMediaParams(&open.StreamMediaParams);
    }
    if (waits) {
        memset(&listen, 0, sizeof(listen));
        NetSetDefaultHostPeerToPeerParams(&listen);
        listen.MaxClients = 0x10;
        listen.pfLocalConnectCallback = nwLocalConnectCallback;
        listen.pfRemoteClientConnectCallback = 0;
        listen.pfRemoteClientDisconnectCallback = 0;
        nwVoiceSetStreamMediaParams(&listen.StreamMediaParams);
        error = NetHostPeerToPeer(&listen, &listened);
    } else {
        error = NetConnect(&open, &opened);
    }
    if (error != 0) {
        return 1;
    }
    g_nwInfo.MyConnectionIndex = waits ? listened.ConnectionHandle : opened.ConnectionHandle;
    nwGuiSetBusyCallback();
    state = 2;
    g_nwInfo.State = eNW_STATE_CONNECTPENDING;
    do {
        nwGuiRefreshCallback();
        error = NetUpdate();
        if (error != 0 && error != 12) {
            g_nwInfo.State = eNW_STATE_CONNECTFAILURE;
            return 1;
        }
        if (NetGetConnectStatus(&state, g_nwInfo.MyConnectionIndex) != 0) {
            g_nwInfo.State = eNW_STATE_CONNECTFAILURE;
            return 1;
        }
    } while (state == 2);
    if (state != 1) {
        g_nwInfo.State = eNW_STATE_CONNECTFAILURE;
        return 1;
    }
    g_nwInfo.State = eNW_STATE_CONNECTSUCCESS;
    return 0;
}

static __inline__ s32 since(tNW_Info *p, s32 now) {
    if (p->m_LastMediusUpdateTime == 0) return 0;
    return now - p->m_LastMediusUpdateTime;
}

GAME_SECTION(nwSyncTime) void nwSyncTime(void) {
    s32 v;
    s32 time;
    s32 now;
    s32 elapsed;
    tNW_Info *sync;

    v = Level;
    if (v > 0 && (u32)(v - 0x29) >= 0x28 && v != 0x1A0A && v != 0x25EC) {
        g_nwInfo.m_LastMediusUpdateTime = __udivdi3(GetTimerSystemTime(), 0x24000);
        return;
    }
    if (g_nwInfo.MyConnectionIndex == 0) {
        NetGetLocalTime(&time);
    } else {
        NetGetTime(g_nwInfo.MyConnectionIndex, &time);
    }
    now = __udivdi3(GetTimerSystemTime(), 0x24000);
    elapsed = since(&g_nwInfo, now);
    sync = &g_nwInfo;
    if (g_nwInfo.State >= 10) {
        if (time < sync->LastTrueNetFrameTime || elapsed + 100 < time - sync->LastTrueNetFrameTime) {
            sync->m_LastUdpPacketReceivedFromAnyone = time;
        } else if (__builtin_abs(time - sync->LastTrueNetFrameTime - elapsed) > 10) {
            g_nwInfo.m_LastUdpPacketReceivedFromAnyone = time;
        }
    }
    g_nwInfo.m_LastMediusUpdateTime = now;
    g_nwInfo.NetFrameTime = time;
}

GAME_SECTION(nwPostJoin) void nwPostJoin(void) {
    gstAudioInfoData.iMyClientIndex = g_nwInfo.MyClientIndex;
    if (g_nwInfo.onlyLocalPlayers == 1) {
        g_nwInfo.SessionMaster = 1;
        g_nwInfo.SessionMasterClientIndex = g_nwInfo.MyClientIndex;
        nwCreateLocalGame();
    } else {
        g_nwInfo.SessionMaster = 0;
        NetGetSessionMasterClientIndex(&g_nwInfo.SessionMasterClientIndex, g_nwInfo.MyConnectionIndex);
        if (g_nwInfo.MyClientIndex == g_nwInfo.SessionMasterClientIndex) {
            g_nwInfo.SessionMaster = 1;
            nwCreateLocalGame();
        }
    }
    g_nwInfo.JoinGameTime = g_nwInfo.NetFrameTime;
    if (s_JoinCallback != 0) {
        s_JoinCallback();
    }
}

#include "stack_args_front.h"

void nwInitializeWorldReportForNewGame(char *name, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6, s32 a7, s32 a8, s32 a9, s32 a10, s32 a11, s32 a12, s32 a13) STACK_ARGS;
GAME_SECTION(nwInitializeWorldReportForNewGame) void nwInitializeWorldReportForNewGame(char *name, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6, s32 a7, s32 a8, s32 a9, s32 a10, s32 a11, s32 a12, s32 a13)
{
    memset(&g_nwInfo.m_WorldReport, 0, sizeof(MediusWorldReport));
    g_nwInfo.m_WorldReport.MediusWorldID = nwMGCL_Get_MediusWorldID();
    g_nwInfo.m_WorldReport.PlayerCount = g_NW_GameSettings.settings->numPlayers;
    strcpy(g_nwInfo.m_WorldReport.GameName, name);
    g_nwInfo.m_WorldReport.MinPlayers = a1;
    g_nwInfo.m_WorldReport.MaxPlayers = a2;
    g_nwInfo.m_WorldReport.GameLevel = a3;
    g_nwInfo.m_WorldReport.PlayerSkillLevel = a4;
    g_nwInfo.m_WorldReport.RulesSet = a5;
    g_nwInfo.m_WorldReport.GenericField1 = a6;
    g_nwInfo.m_WorldReport.GenericField2 = a7;
    g_nwInfo.m_WorldReport.GenericField3 = a8;
    g_nwInfo.m_WorldReport.GenericField4 = a9;
    g_nwInfo.m_WorldReport.GenericField5 = a10;
    g_nwInfo.m_WorldReport.GenericField6 = a11;
    g_nwInfo.m_WorldReport.GenericField7 = a12;
    g_nwInfo.m_WorldReport.GenericField8 = a13;
    g_nwInfo.m_WorldReport.WorldStatus = nwMGCL_Get_WorldStatus();
}

JUNK_ASM(func_0015C718,
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x10\n"
);
/* skipped 0015C718: missing */
