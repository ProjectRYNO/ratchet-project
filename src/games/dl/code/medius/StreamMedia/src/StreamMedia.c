#include "common.h"
#include "sequence.h"

#define MEDIUS_SMEDIA_SECTION(name) __attribute__((section(".medius_smedia_" #name)))

// Retained assembly and compiled functions keep their original retail slots.
#if !defined(M2CTX) && !defined(PERMUTER) && !defined(ALLOW_NONMATCHING)
#undef INCLUDE_ASM
#define INCLUDE_ASM(FOLDER, NAME) \
    __asm__(".section .medius_smedia_" #NAME ",\"ax\",@progbits\n" \
            ".set noat\n.set noreorder\n" \
            ".include \"" FOLDER "/" #NAME ".s\"\n" \
            ".set reorder\n.set at\n.text\n")
#endif

typedef struct {
    unsigned int MaxClients;
    int bInUse;
    char pad8[8];
    unsigned int NumChannels;
    unsigned int MaxIncomingAudioStreams;
    unsigned int RecordNoDataTimeout;
    char pad1C[0x2C];
    int (*pfCallback)(void *);
    void *pCallbackData;
    char pad50[0x28];
    unsigned char CurrentChannel;
    char pad79[3];
    int bOwnAudioBuffer;
    unsigned int LastSendTime[2];
    unsigned short *aChannelOwners;
    unsigned short *pPeerIndex;
    struct StreamMediaPeer *aPeers;
    void **p94;
    int pad98;
    void *pCodec;
    void *pJpeg[4];
    CVSequence **aVSeq;
} NetTypeStreamMediaInfo;

typedef struct {
    char pad0[0x404];
    int MyClientIndex;
    char pad408[0x58];
    int MaxClients;
    char pad464[0x10];
    void *pP2P;
    char pad478[0x10];
    NetTypeStreamMediaInfo *pStreamMediaInfo;
} NetTypeConnectionInfo;

typedef struct {
    /* 0x0 */ NetTypeConnectionInfo *ConnectionHandle;
    /* 0x4 */ unsigned int ClientIndex;
    /* 0x8 */ int bInChannel;
    /* 0xc */ unsigned int ChannelNum;
} NetStreamMediaClientInfo;
typedef struct {
    /* 0x0 */ int pad0;
    /* 0x4 */ NetTypeConnectionInfo *ConnectionHandle;
    /* 0x8 */ unsigned int ClientIndex;
    /* 0xc */ int bIgnore;
} NetStreamMediaIgnoreParams;
typedef struct { // 0x8
    /* 0x0 */ unsigned int Addr[2];
} RT_LINKADDRESS;
typedef struct { // 0x18
    /* 0x00 */ RT_LINKADDRESS ExtIP;
    /* 0x08 */ RT_LINKADDRESS IntIP;
    /* 0x10 */ unsigned int ExtPort;
    /* 0x14 */ unsigned int IntPort;
} RT_P2P_ADDRESS_LIST;
typedef struct {
    /* 0x0 */ char pad0[8];
    /* 0x8 */ RT_P2P_ADDRESS_LIST Address;
} NetStreamMediaHostInfoPacket;
typedef struct { // 0x24
    /* 0x00 */ char pad0[8];
    /* 0x08 */ RT_P2P_ADDRESS_LIST Address;
    /* 0x20 */ int Channel;
} NetStreamMediaAddressMsg;
typedef struct {
    /* 0x00 */ NetTypeConnectionInfo *ConnectionHandle;
    /* 0x04 */ char TransportFlags;
    /* 0x08 */ int MessageType;
    /* 0x0C */ int TargetClient;
    /* 0x10 */ char pad10[0x24];
    /* 0x34 */ int max_id;
    /* 0x38 */ int MessageLength;
    /* 0x3C */ unsigned char *MessageData;
} NetSendMessageInParams;
typedef struct {
    char pad0[0x30];
} NetSendMessageOutParams;
typedef struct StreamMediaPeer { // 0xc
    /* 0x0 */ void *pCodec;
    /* 0x4 */ CSequence *pSequence;
    /* 0x8 */ unsigned short PeerIndex;
} StreamMediaPeer;
typedef struct { // 0x18
    /* 0x00 */ int pad0;
    /* 0x04 */ int PeerIndex;
    /* 0x08 */ char pad8[0xC];
    /* 0x14 */ void *pUserData;
} StreamMediaEvent;
typedef struct {
    char pad0[0xC];
    void (*pfFree)(void *);
    int pad10;
    void (*pfFreeEncoder)(void *);
} VCODEC_JPEG_INTERFACE;
extern char *gP2PInterfacePtr;

// Declared short so NetStreamMediaGetMyPeerIndex keeps retail's jal + jr instead of a
// tail call; the real return type is int (MEDIUS.md batch 23).
extern short NetMapRtError(int);
extern void StreamMediaResolveInterface(void);
extern int NetStreamMediaDisconnect(NetTypeConnectionInfo *);
extern int StreamMediaSendHostQuery(NetTypeConnectionInfo *, int);
extern int NetIStreamMediaQuitChannel(NetTypeConnectionInfo *, unsigned int);
extern int NetStreamMediaDestroyInfo(NetTypeConnectionInfo *);
extern NetTypeStreamMediaInfo *NetStreamMediaGetValidInfo(NetTypeConnectionInfo *);

extern int NetStreamMediaSendMyIndexInfo(NetTypeConnectionInfo *, unsigned short, int);
extern int NetStreamMediaSendAddressInfo(NetTypeConnectionInfo *, int, int);
extern int NetStreamMediaRecordAudio(NetTypeConnectionInfo *);
extern int NetStreamMediaPlayAudio(NetTypeConnectionInfo *);
extern int NetStreamMediaRecordVideo(NetTypeConnectionInfo *);
extern int NetStreamMediaPlayVideo(NetTypeConnectionInfo *);
extern int NetIStreamMediaEndRecording(NetTypeConnectionInfo *, int);
extern int rt_time_elapsed(void *, unsigned int *);
extern unsigned short *NetStreamMediaGetChannelOwners(NetTypeConnectionInfo *, unsigned char);
extern void p2p_connect_cb(void);
int NetIStreamMediaJoinChannel(NetTypeConnectionInfo *pConnInfo, unsigned int ChannelNum);
extern int NetISendMessage(NetSendMessageInParams *, NetSendMessageOutParams *, int);
extern void *memset(void *, int, unsigned int);
extern int NetStreamMediaRemoteClientConnects(NetTypeConnectionInfo *, int);
extern VCODEC_JPEG_INTERFACE *gVCodecJPEGInterfacePtr;
extern void DestroyVSequence(CVSequence *);
extern void DestroySequence(CSequence *);
extern void DestroyCodec(void *);
extern void rt_memory_free(void *);
extern void rt_time_start(void *);
typedef struct {
    NetTypeConnectionInfo *ConnectionHandle;
    unsigned int ChannelNum;
    unsigned int ClientCount;
} NetStreamMediaChannelInfo;

int MEDIUS_SMEDIA_SECTION(NetIStreamMediaJoinChannel) NetIStreamMediaJoinChannel(NetTypeConnectionInfo *pConnInfo, unsigned int ChannelNum)
{
    NetTypeStreamMediaInfo *info = NetStreamMediaGetValidInfo(pConnInfo);
    int result;

    if (!info) return 0x17;
    if (ChannelNum >= info->NumChannels) return 0x17;
    if (info->CurrentChannel == ChannelNum) return 0;
    if (info->CurrentChannel != 0xFF) {
        NetIStreamMediaQuitChannel(pConnInfo, info->CurrentChannel);
    }
    result = NetMapRtError((*(int (**)(void *, unsigned char))(gP2PInterfacePtr + 0x60))(pConnInfo->pP2P, ChannelNum));
    if (result == 0) {
        info->CurrentChannel = ChannelNum;
    }
    return result;
}

int MEDIUS_SMEDIA_SECTION(NetIStreamMediaQuitChannel) NetIStreamMediaQuitChannel(NetTypeConnectionInfo *pConnInfo, unsigned int ChannelNum)
{
    NetTypeStreamMediaInfo *info;
    unsigned short *pOwners;
    unsigned int i;
    int result = 0;

    info = NetStreamMediaGetValidInfo(pConnInfo);
    if (!info) return 0x17;
    if (ChannelNum >= info->NumChannels) return 0x17;
    if (ChannelNum != info->CurrentChannel) return 0x17;
    if ((unsigned char)ChannelNum != 0xFF) {
        result = NetMapRtError((*(int (**)(void *, unsigned int))(gP2PInterfacePtr + 0x64))(pConnInfo->pP2P, ChannelNum));
        if (result == 0) {
            pOwners = NetStreamMediaGetChannelOwners(pConnInfo, info->CurrentChannel);
            if (pOwners) {
                for (i = 0; i < info->MaxIncomingAudioStreams; i++) {
                    pOwners[i] = 0xFFFE;
                }
            }
            info->CurrentChannel = 0xFF;
        }
    }
    return result;
}

int MEDIUS_SMEDIA_SECTION(NetIStreamMediaGetChannelInfo) NetIStreamMediaGetChannelInfo(NetTypeConnectionInfo *pConnInfo, unsigned int ChannelNum, NetStreamMediaChannelInfo *pChannelInfo)
{
    unsigned int count[4];
    count[0] = 0;
    if (!pChannelInfo) return 0x17;
    pChannelInfo->ConnectionHandle = pConnInfo;
    pChannelInfo->ChannelNum = ChannelNum;
    pChannelInfo->ClientCount = 0;
    if (!pConnInfo) return 0x17;
    if (!NetStreamMediaGetValidInfo(pConnInfo)) return 0x17;
    {
        int err = NetMapRtError((*(int (**)(void *, unsigned char, unsigned int *))(gP2PInterfacePtr + 0x70))(pConnInfo->pP2P, ChannelNum, count));
        pChannelInfo->ClientCount = count[0];
        return err;
    }
}

int MEDIUS_SMEDIA_SECTION(NetIStreamMediaGetClientInfo) NetIStreamMediaGetClientInfo(NetTypeConnectionInfo *pConnInfo, unsigned int ClientIndex, NetStreamMediaClientInfo *pClientInfo)
{
    NetTypeStreamMediaInfo *info;
    unsigned int bInChannel[4];
    unsigned short peerIndex;
    unsigned int i;

    bInChannel[0] = 0;
    if (!pClientInfo) return 0x17;
    pClientInfo->ConnectionHandle = pConnInfo;
    pClientInfo->ClientIndex = ClientIndex;
    pClientInfo->bInChannel = 0;
    pClientInfo->ChannelNum = 0;
    if (ClientIndex >= 0x100) return 0x17;
    info = NetStreamMediaGetValidInfo(pConnInfo);
    if (!info) return 0x17;
    peerIndex = info->pPeerIndex[ClientIndex];
    for (i = 0; i < info->NumChannels; i++) {
        if (NetMapRtError((*(int (**)(void *, unsigned char, unsigned short, unsigned int *))(gP2PInterfacePtr + 0x74))(pConnInfo->pP2P, i, peerIndex, bInChannel)) == 0 && bInChannel[0]) {
            pClientInfo->bInChannel = 1;
            pClientInfo->ChannelNum = i;
            break;
        }
    }
    return 0;
}

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/StreamMedia/src/StreamMedia", NetIStreamMediaEndRecording);

int MEDIUS_SMEDIA_SECTION(NetIStreamMediaGetCurrentChannelState) NetIStreamMediaGetCurrentChannelState(NetTypeConnectionInfo *pConnInfo, int *pState)
{
    NetTypeStreamMediaInfo *info;
    unsigned short *pOwners;
    unsigned int count[4];
    unsigned int i;
    int bFree = 0;
    int result;

    if (!pState) return 0x17;
    info = NetStreamMediaGetValidInfo(pConnInfo);
    if (!info) return 0x17;
    pOwners = NetStreamMediaGetChannelOwners(pConnInfo, info->CurrentChannel);
    if (pOwners) {
        for (i = 0; i < info->MaxIncomingAudioStreams; i++) {
            if (pOwners[i] == 0xFFFE) bFree = 1;
        }
    }
    result = NetMapRtError((*(int (**)(void *, unsigned char, unsigned int *))(gP2PInterfacePtr + 0x70))(pConnInfo->pP2P, info->CurrentChannel, count));
    if (result) return result;
    if (count[0] < 2) {
        *pState = 0;
    } else if (info->bOwnAudioBuffer) {
        *pState = 1;
    } else if (bFree) {
        *pState = 1;
    } else if (pConnInfo->pStreamMediaInfo->MaxIncomingAudioStreams + 1 == count[0]) {
        *pState = 1;
    } else {
        *pState = 0;
    }
    return 0;
}

int MEDIUS_SMEDIA_SECTION(NetIStreamMediaSetIgnoreState) NetIStreamMediaSetIgnoreState(NetStreamMediaIgnoreParams *pParams)
{
    NetTypeConnectionInfo *pConnInfo;
    NetTypeStreamMediaInfo *info;
    unsigned int i;
    int state;
    int result;

    if (!pParams) return 0x17;
    if (pParams->ClientIndex >= 0x100) return 0x17;
    pConnInfo = pParams->ConnectionHandle;
    info = NetStreamMediaGetValidInfo(pConnInfo);
    if (!info) return 0x17;
    state = pParams->bIgnore ? 3 : 0;
    for (i = 0; i < info->NumChannels; i++) {
        result = NetMapRtError((*(int (**)(void *, unsigned char, unsigned short, int))(gP2PInterfacePtr + 0x6C))(pConnInfo->pP2P, i, pParams->ClientIndex, state));
        if (result) return result;
    }
    return 0;
}

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/StreamMedia/src/StreamMedia", NetStreamMediaUpdate);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/StreamMedia/src/StreamMedia", NetStreamMediaRecordAudio);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/StreamMedia/src/StreamMedia", NetStreamMediaRequestBuffer);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/StreamMedia/src/StreamMedia", NetStreamMediaAudioEncodeAndSend);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/StreamMedia/src/StreamMedia", NetStreamMediaGetChannelOwners);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/StreamMedia/src/StreamMedia", NetStreamMediaPlayAudio);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/StreamMedia/src/StreamMedia", NetStreamMediaRecordVideo);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/StreamMedia/src/StreamMedia", NetStreamMediaPlayVideo);

void MEDIUS_SMEDIA_SECTION(NetStreamMediaResolveAddrCB) NetStreamMediaResolveAddrCB(void *pData)
{
}

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/StreamMedia/src/StreamMedia", NetStreamMediaEnableOnConnection);

int MEDIUS_SMEDIA_SECTION(NetStreamMediaDisableOnConnection) NetStreamMediaDisableOnConnection(NetTypeConnectionInfo *pConnInfo)
{
    NetTypeStreamMediaInfo *info = NetStreamMediaGetValidInfo(pConnInfo);
    if (!info) return 0x17;
    if (info->CurrentChannel != 0xFF) {
        NetIStreamMediaQuitChannel(pConnInfo, info->CurrentChannel);
    }
    info->bInUse = 0;
    NetStreamMediaDestroyInfo(pConnInfo);
    return 0;
}

int MEDIUS_SMEDIA_SECTION(NetStreamMediaHost) NetStreamMediaHost(NetTypeConnectionInfo *pConnInfo, int ClientIndex)
{
    NetTypeStreamMediaInfo *info = NetStreamMediaGetValidInfo(pConnInfo);
    int result = 0x17;
    if (info) {
        result = NetMapRtError((*(int (**)(void *, unsigned short *))(gP2PInterfacePtr + 0x2C))(pConnInfo->pP2P, info->pPeerIndex + ClientIndex));
    }
    return result;
}

int MEDIUS_SMEDIA_SECTION(NetStreamMediaIsEnabledOnConnection) NetStreamMediaIsEnabledOnConnection(NetTypeConnectionInfo *pConnInfo)
{
    return NetStreamMediaGetValidInfo(pConnInfo) != 0;
}

int MEDIUS_SMEDIA_SECTION(StreamMediaClientInfoPacketHandler) StreamMediaClientInfoPacketHandler(NetTypeConnectionInfo *pConnInfo, int WorldID, unsigned int SourceClientIndex, NetStreamMediaHostInfoPacket *pPacket)
{
    RT_P2P_ADDRESS_LIST addr;

    if (!pConnInfo) return -1;
    if (SourceClientIndex >= 0x100) return -1;
    addr.ExtIP = pPacket->Address.ExtIP;
    addr.IntIP = pPacket->Address.IntIP;
    addr.ExtPort = pPacket->Address.ExtPort;
    addr.IntPort = pPacket->Address.IntPort;
    NetMapRtError((*(int (**)(void *, RT_P2P_ADDRESS_LIST *))(gP2PInterfacePtr + 0x30))(pConnInfo->pP2P, &addr));
    return 0x24;
}

int MEDIUS_SMEDIA_SECTION(StreamMediaHostInfoPacketHandler) StreamMediaHostInfoPacketHandler(NetTypeConnectionInfo *pConnInfo, int WorldID, unsigned int SourceClientIndex, NetStreamMediaHostInfoPacket *pPacket)
{
    NetTypeStreamMediaInfo *info;
    RT_P2P_ADDRESS_LIST addr;

    if (!pConnInfo) return -1;
    if (SourceClientIndex >= 0x100) return -1;
    info = NetStreamMediaGetValidInfo(pConnInfo);
    if (!info) return -1;
    addr.ExtIP = pPacket->Address.ExtIP;
    addr.IntIP = pPacket->Address.IntIP;
    addr.ExtPort = pPacket->Address.ExtPort;
    addr.IntPort = pPacket->Address.IntPort;
    NetMapRtError((*(int (**)(void *, RT_P2P_ADDRESS_LIST *, void *))(gP2PInterfacePtr + 0x34))(pConnInfo->pP2P, &addr, p2p_connect_cb));
    if (info->CurrentChannel != 0xFF) {
        (*(int (**)(void *, unsigned char))(gP2PInterfacePtr + 0x60))(pConnInfo->pP2P, info->CurrentChannel);
    }
    NetStreamMediaSendAddressInfo(pConnInfo, SourceClientIndex, 0);
    return 0x24;
}

int MEDIUS_SMEDIA_SECTION(StreamMediaIndexInfoPacketHandler) StreamMediaIndexInfoPacketHandler(NetTypeConnectionInfo *pConnInfo, int WorldID, int SourceClientIndex, void *pVoid)
{
    NetTypeStreamMediaInfo *info;
    if (!pConnInfo) return -1;
    if (!pVoid) return -1;
    info = NetStreamMediaGetValidInfo(pConnInfo);
    if (!info) return -1;
    if (((unsigned int *)pVoid)[1] >= info->MaxClients) return -1;
    info->pPeerIndex[((unsigned int *)pVoid)[1]] = *(unsigned short *)pVoid;
    NetStreamMediaSendMyIndexInfo(pConnInfo, *(unsigned short *)pVoid, 1);
    return 8;
}

int MEDIUS_SMEDIA_SECTION(StreamMediaIndexInfoResponse) StreamMediaIndexInfoResponse(NetTypeConnectionInfo *pConnInfo, int WorldID, int SourceClientIndex, void *pVoid)
{
    NetTypeStreamMediaInfo *info;
    if (!pConnInfo) return -1;
    if (!pVoid) return -1;
    info = NetStreamMediaGetValidInfo(pConnInfo);
    if (!info) return -1;
    if (((unsigned int *)pVoid)[1] >= info->MaxClients) return -1;
    info->pPeerIndex[((unsigned int *)pVoid)[1]] = *(unsigned short *)pVoid;
    return 8;
}

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/StreamMedia/src/StreamMedia", StreamMediaBufferRequestHandler);

int MEDIUS_SMEDIA_SECTION(StreamMediaBufferGrantedHandler) StreamMediaBufferGrantedHandler(NetTypeConnectionInfo *pConnInfo, int WorldID, int SourceClientIndex, void *pThisPacket)
{
    NetTypeStreamMediaInfo *info;
    unsigned short *pOwners;
    unsigned int n;
    unsigned int slot;
    unsigned int i;

    info = NetStreamMediaGetValidInfo(pConnInfo);
    if (!info) return -1;
    if (((int *)pThisPacket)[1] == pConnInfo->MyClientIndex) {
        info->bOwnAudioBuffer = 1;
        rt_time_start(info->LastSendTime);
        return 8;
    }
    pOwners = NetStreamMediaGetChannelOwners(pConnInfo, ((unsigned char *)pThisPacket)[2]);
    if (pOwners) {
        n = info->MaxIncomingAudioStreams;
        slot = n;
        for (i = 0; i < info->MaxIncomingAudioStreams; i++) {
            if (*(unsigned short *)pThisPacket == pOwners[i]) {
                slot = n;
                break;
            }
            if (*(unsigned short *)pThisPacket == info->aPeers[i].PeerIndex) {
                slot = i;
                break;
            }
            if (slot == n && pOwners[i] == 0xFFFE) slot = i;
        }
        if (slot != n) {
            pOwners[slot] = *(unsigned short *)pThisPacket;
            info->aPeers[slot].PeerIndex = 0xFFFE;
            InitSequence(info->aPeers[slot].pSequence);
        }
    }
    return 8;
}

int MEDIUS_SMEDIA_SECTION(StreamMediaBufferReleaseHandler) StreamMediaBufferReleaseHandler(NetTypeConnectionInfo *pConnInfo, int WorldID, int SourceClientIndex, void *pThisPacket)
{
    NetTypeStreamMediaInfo *info;
    unsigned short *pOwners;
    unsigned int i;
    unsigned int j;
    StreamMediaEvent ev;

    info = NetStreamMediaGetValidInfo(pConnInfo);
    if (!info) return 8;
    pOwners = NetStreamMediaGetChannelOwners(pConnInfo, ((unsigned char *)pThisPacket)[2]);
    if (!pOwners) return 8;
    for (i = 0; i < info->MaxIncomingAudioStreams; i++) {
        if (*(unsigned short *)pThisPacket == pOwners[i] || *(unsigned short *)pThisPacket == info->aPeers[i].PeerIndex) {
            pOwners[i] = 0xFFFE;
            info->aPeers[i].PeerIndex = 0xFFFE;
            InitSequence(info->aPeers[i].pSequence);
            if (info->pfCallback == 0) return 8;
            j = 0;
            for (;;) {
                if (j >= info->MaxClients) return 8;
                if (info->pPeerIndex[j] == *(unsigned short *)pThisPacket) break;
                j++;
            }
            memset(&ev, 0, 0x18);
            ev.PeerIndex = j;
            ev.pUserData = info->pCallbackData;
            info->pfCallback(&ev);
            return 8;
        }
    }
    return 8;
}

int MEDIUS_SMEDIA_SECTION(NetStreamMediaDisconnect) NetStreamMediaDisconnect(NetTypeConnectionInfo *pConnInfo)
{
    NetTypeStreamMediaInfo *info = NetStreamMediaGetValidInfo(pConnInfo);
    if (!info) return 0x17;
    if (info->CurrentChannel != 0xFF) {
        (*(int (**)(void *, int))(gP2PInterfacePtr + 0x64))(pConnInfo->pP2P, info->CurrentChannel);
    }
    (*(int (**)(void *))(gP2PInterfacePtr + 0x38))(pConnInfo->pP2P);
    return 0;
}

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/StreamMedia/src/StreamMedia", NetStreamMediaCreateInfo);

int MEDIUS_SMEDIA_SECTION(NetStreamMediaDestroyInfo) NetStreamMediaDestroyInfo(NetTypeConnectionInfo *pConnInfo)
{
    NetTypeStreamMediaInfo *info;
    unsigned int i;

    if (!pConnInfo) return 0x17;
    info = pConnInfo->pStreamMediaInfo;
    if (!info) return 0x17;
    if (info->pJpeg[3]) gVCodecJPEGInterfacePtr->pfFreeEncoder(info->pJpeg[3]);
    if (info->pJpeg[0]) gVCodecJPEGInterfacePtr->pfFree(info->pJpeg[0]);
    if (info->pJpeg[1]) gVCodecJPEGInterfacePtr->pfFree(info->pJpeg[1]);
    if (info->pJpeg[2]) gVCodecJPEGInterfacePtr->pfFree(info->pJpeg[2]);
    if (info->aVSeq) {
        for (i = 0; i < info->MaxClients; i++) {
            if (info->aVSeq[i]) DestroyVSequence(info->aVSeq[i]);
        }
        rt_memory_free(&info->aVSeq);
    }
    if (info->aPeers) {
        for (i = 0; i < info->MaxIncomingAudioStreams; i++) {
            if (info->aPeers[i].pSequence) DestroySequence(info->aPeers[i].pSequence);
            if (info->aPeers[i].pCodec) DestroyCodec(info->aPeers[i].pCodec);
        }
        rt_memory_free(&info->aPeers);
    }
    if (info->pCodec) DestroyCodec(info->pCodec);
    if (info->aChannelOwners) rt_memory_free(&info->aChannelOwners);
    if (info->p94) rt_memory_free(&info->p94);
    if (info->pPeerIndex) rt_memory_free(&info->pPeerIndex);
    rt_memory_free(&pConnInfo->pStreamMediaInfo);
    return 0;
}

NetTypeStreamMediaInfo *MEDIUS_SMEDIA_SECTION(NetStreamMediaGetValidInfo) NetStreamMediaGetValidInfo(NetTypeConnectionInfo *pConnInfo)
{
    NetTypeStreamMediaInfo *info;
    if (!pConnInfo) return 0;
    info = pConnInfo->pStreamMediaInfo;
    if (info && info->bInUse) return info;
    return 0;
}

int MEDIUS_SMEDIA_SECTION(NetStreamMediaRemoteClientConnects) NetStreamMediaRemoteClientConnects(NetTypeConnectionInfo *pConnInfo, int ClientIndex)
{
    unsigned short MyPeerIndex;
    unsigned short HostPeerIndex;
    int result;

    result = NetMapRtError((*(int (**)(void *, unsigned short *))(gP2PInterfacePtr + 0x14))(pConnInfo->pP2P, &MyPeerIndex));
    if (result) return result;
    result = NetMapRtError((*(int (**)(void *, unsigned short *))(gP2PInterfacePtr + 0x18))(pConnInfo->pP2P, &HostPeerIndex));
    if (result) return result;
    if (MyPeerIndex != 0xFFFE && HostPeerIndex == MyPeerIndex) {
        result = NetStreamMediaSendAddressInfo(pConnInfo, ClientIndex, 1);
        if (result) return result;
    }
    return 0;
}

int MEDIUS_SMEDIA_SECTION(NetStreamMediaRemoteClientDisconnects) NetStreamMediaRemoteClientDisconnects(NetTypeConnectionInfo *pConnInfo, unsigned int ClientIndex)
{
    NetTypeStreamMediaInfo *info;
    unsigned short *pOwners;
    unsigned int i;
    StreamMediaEvent ev;

    if (!pConnInfo) return 0x17;
    info = NetStreamMediaGetValidInfo(pConnInfo);
    if (!info) return 0x17;
    if (ClientIndex >= info->MaxClients) return 0x17;
    pOwners = NetStreamMediaGetChannelOwners(pConnInfo, info->CurrentChannel);
    if (!pOwners) return 0;
    for (i = 0; i < info->MaxIncomingAudioStreams; i++) {
        if (info->pPeerIndex[ClientIndex] == pOwners[i]) {
            pOwners[i] = 0xFFFE;
            info->aPeers[i].PeerIndex = 0xFFFE;
            InitSequence(info->aPeers[i].pSequence);
            if (info->pfCallback == 0) return 0;
            memset(&ev, 0, 0x18);
            ev.PeerIndex = ClientIndex;
            ev.pUserData = info->pCallbackData;
            info->pfCallback(&ev);
            return 0;
        }
        if (info->aPeers[i].PeerIndex == info->pPeerIndex[ClientIndex]) {
            pOwners[i] = 0xFFFE;
            info->aPeers[i].PeerIndex = 0xFFFE;
            InitSequence(info->aPeers[i].pSequence);
            return 0;
        }
    }
    return 0;
}

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/StreamMedia/src/StreamMedia", NetStreamMediaSendMyIndexInfo);

int MEDIUS_SMEDIA_SECTION(NetStreamMediaSetMyPeerIndex) NetStreamMediaSetMyPeerIndex(NetTypeConnectionInfo *pConnInfo, unsigned short PeerIndex)
{
    NetTypeStreamMediaInfo *info;
    if (!pConnInfo) return 0x17;
    info = NetStreamMediaGetValidInfo(pConnInfo);
    if (!info) return 0x17;
    if ((unsigned int)pConnInfo->MyClientIndex >= info->MaxClients) return 0x17;
    info->pPeerIndex[pConnInfo->MyClientIndex] = PeerIndex;
    return 0;
}

int MEDIUS_SMEDIA_SECTION(NetStreamMediaGetMyPeerIndex) NetStreamMediaGetMyPeerIndex(NetTypeConnectionInfo *pConnInfo)
{
    if (!pConnInfo) {
        return 0x17;
    }
    if (!pConnInfo->pP2P) {
        return 0xA;
    }
    return NetMapRtError((*(int (**)(void *))(gP2PInterfacePtr + 0x14))(pConnInfo->pP2P));
}

void MEDIUS_SMEDIA_SECTION(p2p_overlay_data_cb) p2p_overlay_data_cb(unsigned short peerIndex, unsigned char channel, int unused, unsigned char type, unsigned short size, void *pData, int len, NetTypeConnectionInfo *pConnInfo)
{
    NetTypeStreamMediaInfo *info;
    unsigned short *pOwners;
    unsigned int i, idx;
    int bNew;
    CVSequence *vseq;
    unsigned int flag;

    if (!pConnInfo) return;
    info = NetStreamMediaGetValidInfo(pConnInfo);
    if (!info) return;
    if (channel != info->CurrentChannel) return;
    if (!(type & 8)) {
        pOwners = NetStreamMediaGetChannelOwners(pConnInfo, channel);
        idx = info->MaxIncomingAudioStreams;
        bNew = 0;
        for (i = 0; i < info->MaxIncomingAudioStreams; i++) {
            if (peerIndex == pOwners[i]) {
                idx = i;
                bNew = 0;
                break;
            }
            if (peerIndex == info->aPeers[i].PeerIndex) {
                idx = i;
                bNew = 0;
                break;
            }
            if (idx == info->MaxIncomingAudioStreams && info->aPeers[i].PeerIndex == 0xFFFE && pOwners[i] == info->aPeers[i].PeerIndex) {
                bNew = 1;
                idx = i;
            }
        }
        if (idx == info->MaxIncomingAudioStreams) return;
        if (bNew) {
            InitSequence(info->aPeers[idx].pSequence);
            info->aPeers[idx].PeerIndex = peerIndex;
        }
        AddSequence(info->aPeers[idx].pSequence, type, size, pData, len);
    } else {
        vseq = info->aVSeq[peerIndex];
        if (vseq == 0) {
            vseq = CreateVSequence();
            if (vseq == 0) return;
            info->aVSeq[peerIndex] = vseq;
        }
        type &= 0xF7;
        if (type == 1)
            flag = 0x20000000;
        else if (type == 2)
            flag = 0x40000000;
        else
            flag = 0;
        AddVSequence(vseq, flag | size, pData, len);
    }
}

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/StreamMedia/src/StreamMedia", NetStreamMediaSendAddressInfo);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/StreamMedia/src/StreamMedia", StreamMediaSendHostQuery);

int MEDIUS_SMEDIA_SECTION(StreamMediaHostQueryHandler) StreamMediaHostQueryHandler(NetTypeConnectionInfo *pConnInfo, int WorldID, int SourceClientIndex, void *pThisPacket)
{
    NetSendMessageInParams in;
    NetSendMessageOutParams out;
    unsigned short MyPeerIndex;
    unsigned short HostPeerIndex;
    unsigned char data;
    int result;

    MyPeerIndex = 0xFFFE;
    HostPeerIndex = 0xFFFE;
    (*(int (**)(void *, unsigned short *))(gP2PInterfacePtr + 0x14))(pConnInfo->pP2P, &MyPeerIndex);
    (*(int (**)(void *, unsigned short *))(gP2PInterfacePtr + 0x18))(pConnInfo->pP2P, &HostPeerIndex);
    if (MyPeerIndex != 0xFFFE && MyPeerIndex == HostPeerIndex) {
        if (*(unsigned char *)pThisPacket != 0) {
            result = NetStreamMediaRemoteClientConnects(pConnInfo, SourceClientIndex);
            if (result != 0) return result;
        } else {
            data = 0;
            memset(&in, 0, 0x40);
            in.TransportFlags = 0x50;
            in.TargetClient = SourceClientIndex;
            in.max_id = pConnInfo->MaxClients;
            in.MessageType = 0x24;
            in.MessageLength = 1;
            in.MessageData = &data;
            in.ConnectionHandle = pConnInfo;
            result = NetISendMessage(&in, &out, 0);
            if (result != 0) return result;
        }
    }
    return 1;
}

int MEDIUS_SMEDIA_SECTION(StreamMediaHostResponseHandler) StreamMediaHostResponseHandler(NetTypeConnectionInfo *pConnInfo, int WorldID, int SourceClientIndex, void *pThisPacket)
{
    NetStreamMediaDisconnect(pConnInfo);
    StreamMediaSendHostQuery(pConnInfo, 0xFFFE);
    return 1;
}

int MEDIUS_SMEDIA_SECTION(NetUseStreamMedia) NetUseStreamMedia(void)
{
    StreamMediaResolveInterface();
    return 0;
}

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/StreamMedia/src/StreamMedia", StreamMediaResolveInterface);
