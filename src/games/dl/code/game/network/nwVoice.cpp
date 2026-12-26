#include "common.h"
#include "game_section.h"
#include "types.h"
#include "nw.h"

s32 gFrame __asm__("D_21E098") GAME_GP_DATA = 0;
s32 gIsTalking __asm__("gIsTalking") GAME_GP_DATA = 0;
s32 gFramesRemaining __asm__("gFramesRemaining") GAME_GP_DATA = 0;
void *gpstNellyMoser __asm__("gpstNellyMoser") GAME_GP_DATA = 0;
s32 sNumClientIndexMapEntries __asm__("D_21E0AC") GAME_GP_DATA = 0;
s32 *sClientIndexMap __asm__("D_21E0B0") GAME_GP_DATA = 0;
s32 bAppRecordReady_2503 __asm__("D_21E0C0") GAME_GP_DATA = 0;
s32 iStartRecordingTime_2504 __asm__("D_21E0C4") GAME_GP_DATA = 0;
s32 iCurrentTime_2505 __asm__("D_21E0C8") GAME_GP_DATA = 0;
u8 prevFrameTalking_2506 __asm__("D_21E0CC") GAME_GP_DATA = 0;
s32 thisFrame_2507 __asm__("D_21E0D0") GAME_GP_DATA = 0;
s32 nBytesEncoded_2515 __asm__("D_21E0D4") GAME_GP_DATA = 0;

extern stAudioInfo gstAudioInfoData __asm__("D_2120D0");
extern struct tNW_GameSettings *g_NW_GameSettings __asm__("g_NW_GameSettings");
extern s32 gIntelligentFrameRate __asm__("gIntelligentFrameRate");
extern s32 gVoiceFrame __asm__("gVoiceFrame");
extern s32 gAudioRemaining __asm__("gAudioRemaining");
extern s32 gMultiDecMap[10] __asm__("gMultiDecMap");
extern s32 gVoiceIgnore[10] __asm__("D_212738");
typedef struct AudioDecodedBuffer { u8 data[6][320]; } AudioDecodedBuffer;
extern AudioDecodedBuffer gDecodedBuffer __asm__("D_0021B2D0");
extern u8 encBuff[] __asm__("D_21B2B0");
extern NetStreamMediaChannelInfo gChannelInfo __asm__("D_21DC00");
extern NetStreamMediaChannelStateData gChannelStateData __asm__("D_21DC10");
extern s32 g_NW_PlayerHasHeadSetMessageId __asm__("D_21DBDC");

extern s32 AppAudioOnFrame(void) __asm__("AppAudioOnFrame");
extern s32 AppStartRecording(s32 *) __asm__("AppStartRecording");
extern s32 AppAudioIsHeadsetAttached(void) __asm__("AppAudioIsHeadsetAttached");
extern s32 nwVoiceClientLookup(s32) __asm__("nwVoiceClientLookup");
extern s32 nmsReadyForMultiDecode(void) __asm__("nmsReadyForMultiDecode");
extern s32 nmsMultiDecode(void *, void *) __asm__("nmsMultiDecode");
extern void nmsMultiDecodeUpdate(void) __asm__("nmsMultiDecodeUpdate");
extern s32 nmsBufferIsFree(s32) __asm__("nmsBufferIsFree");
extern void VoiceProcess(void) __asm__("VoiceProcess");
extern s32 NetStreamMediaGetChannelInfo(HDME, s32, NetStreamMediaChannelInfo *) __asm__("NetStreamMediaGetChannelInfo");
extern s32 NetStreamMediaGetCurrentChannelState(HDME, NetStreamMediaChannelStateData *) __asm__("NetStreamMediaGetCurrentChannelState");
extern s32 NetStreamMediaEndRecording(HDME, s32) __asm__("NetStreamMediaEndRecording");
extern s32 NetGetMyClientIndex(s32 *, HDME) __asm__("NetGetMyClientIndex");
extern s32 NetGetLocalTime(s32 *) __asm__("NetGetLocalTime");
extern s32 NetSendApplicationMessage(s32, HDME, s32, s32, s32, void *) __asm__("NetSendApplicationMessage");
extern s32 *gNumLocalHeroes __asm__("gNumLocalHeroes");
extern void *memcpy(void *, const void *, s32) __asm__("memcpy");
extern s32 AudioInput(u8 *, s32) __asm__("AudioInput");
extern s32 AudioOutput(u8 *, s32) __asm__("AudioOutput");
extern u8 *VoiceGetNextOutputBuffer(void) __asm__("VoiceGetNextOutputBuffer");
extern u8 *VoiceGetNextInputBuffer(void) __asm__("VoiceGetNextInputBuffer");
extern s32 nmsEncode(void *, void *, void *, void *) __asm__("nmsEncode");
extern void nmsFrameInit(void) __asm__("nmsFrameInit");
extern void nmsFrameDeInit(void) __asm__("nmsFrameDeInit");
extern s32 nmsFindFreeBuffer(void) __asm__("nmsFindFreeBuffer");
extern void nmsAddBlockToBuffer(s32, void *) __asm__("nmsAddBlockToBuffer");
extern s32 NetStreamMediaJoinChannel(HDME, s32) __asm__("NetStreamMediaJoinChannel");
extern void NetSetDefaultStreamMediaParams(NetStreamMediaParams *) __asm__("NetSetDefaultStreamMediaParams");

void nwVoiceUpdate(void) __asm__("nwVoiceUpdate");
void nwAudioPlayCallback(NetStreamMediaAudioPlayData *arg0) __asm__("nwAudioPlayCallback");
void nwAudioRecordCallback(NetStreamMediaAudioRecordData *arg0) __asm__("nwAudioRecordCallback");
void nwVoiceSetStreamMediaParams(NetStreamMediaParams *arg0) __asm__("nwVoiceSetStreamMediaParams");
void nwVoiceFrameInit(void) __asm__("nwVoiceFrameInit");
void nwVoiceFrameDeInit(void) __asm__("nwVoiceFrameDeInit");
void nwVoiceEnableGlobalChat(s32 arg0) __asm__("nwVoiceEnableGlobalChat");
void nwVoiceIgnore(u32 a0, u32 a1) __asm__("nwVoiceIgnore");
s32 nwVoiceIsTalking(u32 arg0) __asm__("nwVoiceIsTalking");
s32 nwVoiceClientLookup(s32 arg0) __asm__("nwVoiceClientLookup");
void nwVoiceSetIndexMap(s32 arg0, s32 arg1) __asm__("nwVoiceSetIndexMap");

GAME_SECTION(nwVoiceUpdate) void nwVoiceUpdate(void) {
    s32 id;
    s32 message;
    s32 status;
    s32 connection;
    s32 primary = 1;
    s32 idx;
    s32 i;
    s32 ready;
    u8 *block;
    void *destination;

    connection = (s32)g_nwInfo.MyConnectionIndex;
    if (!connection) {
        connection = (s32)g_nwInfo.MediusConnectionIndex;
        primary = 0;
        if (!connection)
            return;
    }
    gFrame++;
    gstAudioInfoData.bAudioPlaying = 0;
    AppAudioOnFrame();
    NetStreamMediaGetChannelInfo((HDME)connection, gstAudioInfoData.iJoinedChannel, &gChannelInfo);
    NetStreamMediaGetCurrentChannelState((HDME)connection, &gChannelStateData);
    if (!bAppRecordReady_2503)
        AppStartRecording(&bAppRecordReady_2503);
    if (primary) {
        s32 found;
        s32 i;
        struct tNW_GameSettings *peers = g_NW_GameSettings;
        found = 0;
        for (i = 0; !found && i < 10; i++) {
            if (peers && peers->playerClients[i] != 255 && peers->playerClients[i] != g_nwInfo.MyClientIndex)
                found = 1;
        }
        if (!found)
            gIsTalking = 0;
    } else {
        s32 found;
        s32 i;
        NetGetMyClientIndex(&id, g_nwInfo.MediusConnectionIndex);
        id = nwVoiceClientLookup(id);
        found = 0;
        for (i = 0; !found && i < sNumClientIndexMapEntries; i++) {
            if (sClientIndexMap[i] != -1 && sClientIndexMap[i] != id)
                found = 1;
        }
        if (!found)
            gIsTalking = 0;
    }
    if (gIsTalking && bAppRecordReady_2503 && AppAudioIsHeadsetAttached())
        ready = 1;
    else
        ready = 0;
    if (!prevFrameTalking_2506) {
        if (ready) {
            if (!gstAudioInfoData.eAudioRecordingState && gChannelStateData.bCanRecord == 1 && AppAudioIsHeadsetAttached())
                gstAudioInfoData.eAudioRecordingState = 2;
        } else {
            goto reset;
        }
    } else if (ready) {
        if (bAppRecordReady_2503 == 1 && gstAudioInfoData.eAudioRecordingState == 2) {
            NetGetLocalTime(&iStartRecordingTime_2504);
            gstAudioInfoData.eAudioRecordingState = 1;
        }
    } else if (gstAudioInfoData.eAudioRecordingState == 1) {
        NetStreamMediaEndRecording((HDME)connection, gstAudioInfoData.iAudioType);
        gstAudioInfoData.iTickRecord = 0;
        gstAudioInfoData.eAudioRecordingState = 0;
        iStartRecordingTime_2504 = 0;
    } else if (gstAudioInfoData.eAudioRecordingState == 2) {
        gstAudioInfoData.iTickRecord = 0;
        gstAudioInfoData.eAudioRecordingState = 0;
        iStartRecordingTime_2504 = 0;
    }
    goto update;
reset:
    if (gstAudioInfoData.eAudioRecordingState) {
        gstAudioInfoData.iTickRecord = 0;
        gstAudioInfoData.eAudioRecordingState = 0;
        iStartRecordingTime_2504 = 0;
    }
update:
    NetGetLocalTime(&iCurrentTime_2505);
    if (gFrame % 30 == 0 && gstAudioInfoData.eAudioRecordingState == 1)
        gstAudioInfoData.iTickRecord++;
    prevFrameTalking_2506 = ready;
    if ((thisFrame_2507 != gVoiceFrame || gIntelligentFrameRate == 30 || *gNumLocalHeroes >= 2) && gAudioRemaining < 120000 && nmsReadyForMultiDecode()) {
        block = gDecodedBuffer.data[6 - gFramesRemaining];
        thisFrame_2507 = gVoiceFrame;
        idx = 1;
        do {
            --idx;
            nmsMultiDecode(gpstNellyMoser, block);
            if (--gFramesRemaining == 0)
                goto complete;
        } while (idx);
        goto flush;
complete:
        {
            destination = (void *)VoiceGetNextOutputBuffer();
            if (destination) {
                *(AudioDecodedBuffer *)destination = gDecodedBuffer;
                gFramesRemaining = 6;
            }
        }
flush:
        g_nwInfo.INukedTheMicroCode = 1;
    }
    nmsMultiDecodeUpdate();
    for (i = 0; i < 10; i++) {
        if (gMultiDecMap[i] != -1 && nmsBufferIsFree(gMultiDecMap[i]) == 1)
            gMultiDecMap[i] = -1;
    }
    VoiceProcess();
    if (primary && gVoiceFrame % 60 == 0) {
        status = AppAudioIsHeadsetAttached();
        if (g_nwInfo.SessionMaster) {
            struct tNW_GameSettings *peers = g_NW_GameSettings;
            if (peers) {
                s32 mask = 1 << g_nwInfo.SessionMasterClientIndex;
                if (status)
                    peers->playerHeadSet |= mask;
                else
                    peers->playerHeadSet &= ~mask;
            }
        } else if (g_nwInfo.State >= 10) {
            message = status;
            if (g_nwInfo.onlyLocalPlayers)
                return;
            NetSendApplicationMessage(g_nwInfo.m_RussiaHouseTransportFlagHack | 0x50, (HDME)connection, g_nwInfo.SessionMasterClientIndex, g_NW_PlayerHasHeadSetMessageId, 4, &message);
        }
    }
}

GAME_SECTION(nwAudioPlayCallback) void nwAudioPlayCallback(NetStreamMediaAudioPlayData *arg0) {
    s32 ok;
    s32 id;
    s32 slot;
    s32 tmp;
    s32 i;
    u32 off;
    u8 *buf;

    if (AppAudioIsHeadsetAttached() == 0) {
        arg0->BytesRead = arg0->BufSize;
        return;
    }
    ok = 1;
    id = arg0->ClientIndex;
    if (g_nwInfo.MyConnectionIndex == 0) {
        id = nwVoiceClientLookup(id);
    }
    if (id == -1 || arg0 == 0 || arg0->BufSize == 0) {
        return;
    }
    if (arg0->AudioType == ok) {
        off = 0;
        slot = -1;
        buf = arg0->pBuffer;
        if (gVoiceIgnore[id] != 0) {
            arg0->BytesRead = arg0->BufSize;
            return;
        }
        if (gMultiDecMap[id] != -1) {
            slot = gMultiDecMap[id];
        } else {
            tmp = nmsFindFreeBuffer();
            if (tmp != -1) {
                for (i = 0; i < 10; i++) {
                    if (gMultiDecMap[i] == tmp) {
                        gMultiDecMap[i] = -1;
                    }
                }
                gMultiDecMap[id] = tmp;
                slot = tmp;
            } else {
                arg0->BytesRead = arg0->BufSize;
                return;
            }
        }
        for (; off < arg0->BufSize; off += 8) {
            nmsAddBlockToBuffer(slot, buf + off);
        }
        arg0->BytesRead = off;
    } else {
        gstAudioInfoData.bAudioPlaying = ok;
        arg0->BytesRead = AudioOutput((u8 *)arg0->pBuffer, arg0->BufSize);
        gstAudioInfoData.iClientIndexPlaying = id;
    }
}

GAME_SECTION(nwAudioRecordCallback) void nwAudioRecordCallback(NetStreamMediaAudioRecordData *arg0) {
    s16 sp0;
    s32 mode;
    u8 *dst;
    s32 count;
    s32 len;
    s32 v;
    s32 ret;

    if (arg0 == NULL || g_nwInfo.m_bVoiceEnabled == 0) {
        return;
    }
    arg0->BytesStored = 0;
    mode = gstAudioInfoData.iAudioType;
    arg0->AudioType = (NetStreamMediaAudioType)mode;
    if (mode == 1) {
        dst = arg0->pBuffer;
        count = (gIntelligentFrameRate == 0x1E) + 1;
        len = nBytesEncoded_2515;
        while (--count != -1 && len < 0x20) {
            sp0 = 0;
            v = (s32)VoiceGetNextInputBuffer();
            if (v != 0) {
                ret = nmsEncode(gpstNellyMoser, (void *)v, encBuff + nBytesEncoded_2515, &sp0);
                gIsTalking = sp0;
                if (sp0 != 0) {
                    nBytesEncoded_2515 += ret;
                }
            }
            len = nBytesEncoded_2515;
        }
        if (len < 0x20) {
            g_nwInfo.INukedTheMicroCode = 1;
            return;
        }
        memcpy(dst, encBuff, len);
        arg0->BytesStored = nBytesEncoded_2515;
        g_nwInfo.INukedTheMicroCode = 1;
        nBytesEncoded_2515 = 0;
    } else {
        arg0->BytesStored = AudioInput((u8 *)arg0->pBuffer, arg0->BufSize);
    }
}

GAME_SECTION(nwVoiceSetStreamMediaParams) void nwVoiceSetStreamMediaParams(NetStreamMediaParams *p) {
    NetSetDefaultStreamMediaParams(p);
    p->GridType = NetStreamMediaGridTypeRelay;
    p->bUseStreamMedia = 1;
    p->SendBufferSize = 0x4000;
    p->MaxIncomingAudioStreams = 4;
    p->NumChannels = 5;
    p->AudioDataCharacteristics.nChannelsIn = 1;
    p->RecvBufferSize = 0x4000;
    p->pfAudioPlayCallback = nwAudioPlayCallback;
    p->AudioDataCharacteristics.nBitsPerSampleIn = 0x10;
    p->AudioDataCharacteristics.nSampleRateIn = 0x1F40;
    p->pfAudioRecordCallback = nwAudioRecordCallback;
    p->AudioDataCharacteristics.nChannelsOut = 1;
    p->AudioDataCharacteristics.nBitsPerSampleOut = 0x10;
    p->AudioDataCharacteristics.nSampleRateOut = 0x1F40;
}

GAME_SECTION(nwVoiceFrameInit) void nwVoiceFrameInit(void) {
    nmsFrameInit();
}

GAME_SECTION(nwVoiceFrameDeInit) void nwVoiceFrameDeInit(void) {
    nmsFrameDeInit();
}

GAME_SECTION(nwVoiceEnableGlobalChat) void nwVoiceEnableGlobalChat(s32 arg0) {
    s32 v;
    s32 i;

    v = (s32)g_nwInfo.MyConnectionIndex;
    if (v == 0) {
        v = (s32)g_nwInfo.MediusConnectionIndex;
        if (v == 0) {
            return;
        }
    }
    if (g_NW_GameSettings == 0) {
        return;
    }
    for (i = 0; i < 0xA; i++) {
        if (g_NW_GameSettings->playerClients[i] == g_nwInfo.MyClientIndex) {
            g_nwInfo.MyTeam = g_NW_GameSettings->playerTeams[i];
            break;
        }
    }
    if (arg0 != 0) {
        if (gstAudioInfoData.iJoinedChannel != 0) {
            gstAudioInfoData.iJoinedChannel = 0;
            NetStreamMediaJoinChannel((HDME)v, 0);
        }
    } else {
        if (gstAudioInfoData.iJoinedChannel == 0) {
            gstAudioInfoData.iJoinedChannel = g_nwInfo.MyTeam + 1;
            NetStreamMediaJoinChannel((HDME)v, gstAudioInfoData.iJoinedChannel);
        }
    }
}

GAME_SECTION(nwVoiceIgnore) void nwVoiceIgnore(u32 a0, u32 a1) {
    if (a0 < 0xA) {
        gVoiceIgnore[a0] = a1 != 0;
    }
}

GAME_SECTION(nwVoiceIsTalking) s32 nwVoiceIsTalking(u32 arg0) {
    s32 *p;
    s32 sp0;
    u32 var_s0;
    s32 var_s1;

    p = (s32 *)&g_nwInfo;
    var_s0 = arg0;
    var_s1 = 0;
    sp0 = p[4];
    if (p[2] == 0) {
        NetGetMyClientIndex(&sp0, g_nwInfo.MediusConnectionIndex);
        sp0 = nwVoiceClientLookup(sp0);
        var_s0 = nwVoiceClientLookup(var_s0);
    }
    if (var_s0 < 0xA) {
        if (var_s0 == (u32)sp0) {
            var_s1 = gIsTalking;
        } else {
            var_s1 = gMultiDecMap[var_s0] != 0xFFFFFFFF;
        }
    }
    return var_s1;
}

GAME_SECTION(nwVoiceClientLookup) s32 nwVoiceClientLookup(s32 arg0) {
    s32 result = -1;
    s32 i;

    for (i = 0; i < sNumClientIndexMapEntries; i++) {
        if (arg0 == sClientIndexMap[i]) {
            result = i;
            break;
        }
    }
    return result;
}

GAME_SECTION(nwVoiceSetIndexMap) void nwVoiceSetIndexMap(s32 arg0, s32 arg1) {
    sNumClientIndexMapEntries = arg0;
    sClientIndexMap = (s32 *)arg1;
}
