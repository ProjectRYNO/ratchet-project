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
    char pad1C[0x24];
    void (*pfRecord)(void *);
    void *pRecordData;
    int (*pfCallback)(void *);
    void *pCallbackData;
    int u50;
    int u54;
    void (*pfVideoRecord)(void *);
    void *pVideoRecordData;
    int (*pf60)(void *);
    int u64;
    int pfDataRecord;
    int pDataRecordData;
    int (*pf70)(void *);
    char *u74;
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
    int pad0;
    int (*pf4)(int, int, void *, void *, void *, void *);
    int pad8;
    void (*pfFree)(void *);
    int pad10;
    void (*pfFreeEncoder)(void *);
    int (*pf18)(void *, void *, void *, void *);
} VCODEC_JPEG_INTERFACE;
extern char *gP2PInterfacePtr;

// Declared short so NetStreamMediaGetMyPeerIndex keeps retail's jal + jr instead of a
// tail call; the real return type is int (MEDIUS.md batch 23).
extern short NetMapRtError(int);
extern void StreamMediaResolveInterface(void);
extern int NetStreamMediaDisconnect(NetTypeConnectionInfo *);
extern int StreamMediaSendHostQuery(NetTypeConnectionInfo *, unsigned short);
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
extern unsigned short *NetStreamMediaGetChannelOwners(NetTypeConnectionInfo *, unsigned int);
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
extern int rt_time_start(void *);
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

typedef struct { void *p; int len; } NetSendEntry;
typedef struct { NetSendEntry e[8]; int total; int count; } NetSendList;
typedef struct { // 0x30
    /* 0x00 */ int ErrorCode;
    /* 0x04 */ int TargetClient;
    /* 0x08 */ int bitmask[8];
    /* 0x28 */ int base_id;
    /* 0x2c */ int max_id;
} NetSendMessageDest;
typedef struct { // 0x8
    /* 0x0 */ unsigned short PeerIndex;
    /* 0x2 */ unsigned char Channel;
    /* 0x3 */ unsigned char pad3;
    /* 0x4 */ int ClientIndex;
} NetStreamMediaEndMsg;
extern int NetSendMessageByUDP(char Flags, NetTypeConnectionInfo *pConnInfo, NetSendMessageDest *pOut, NetSendList *pList);
extern int NetBitMaskSet(void *pBitMask, int index);

int MEDIUS_SMEDIA_SECTION(NetIStreamMediaEndRecording) NetIStreamMediaEndRecording(NetTypeConnectionInfo *pConnInfo, int bUnused)
{
    NetTypeStreamMediaInfo *info;
    NetStreamMediaEndMsg msg;
    unsigned char hdr[2];
    NetSendMessageDest dest;
    NetSendList list;
    unsigned int i;
    int result;
    unsigned short idx;

    info = NetStreamMediaGetValidInfo(pConnInfo);
    if (!info) return 0x17;
    result = NetMapRtError((*(int (**)(void *, void *))(gP2PInterfacePtr + 0x14))(pConnInfo->pP2P, &msg));
    if (result != 0) return result;
    msg.ClientIndex = pConnInfo->MyClientIndex;
    msg.Channel = info->CurrentChannel;
    if (info->CurrentChannel == 0xFF) return result;
    if (info->bOwnAudioBuffer == 0) return result;
    hdr[1] = 0x20;
    list.count = 0;
    list.total = 0;
    hdr[0] = 0;
    list.e[list.count].p = &msg;
    list.e[list.count].len = 8;
    list.total += 8;
    list.count++;
    if (list.count < 8) {
        list.e[list.count].p = hdr;
        list.e[list.count].len = 2;
        list.total += 2;
        list.count++;
    }
    memset(&dest, 0, 0x30);
    dest.TargetClient = 0x100;
    dest.max_id = info->MaxClients;
    for (i = 0; i < info->MaxClients; i++) {
        if (info->pPeerIndex[i] != 0xFFFE)
            NetBitMaskSet(dest.bitmask, info->pPeerIndex[i]);
    }
    NetSendMessageByUDP(0x50, pConnInfo, &dest, &list);
    info->bOwnAudioBuffer = 0;
    return 0;
}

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

int MEDIUS_SMEDIA_SECTION(NetStreamMediaUpdate) NetStreamMediaUpdate(NetTypeConnectionInfo *pConnInfo, int bProcess)
{
    NetTypeStreamMediaInfo *info = NetStreamMediaGetValidInfo(pConnInfo);
    unsigned int elapsed;
    int result;

    if (!info) return 0x17;
    if (bProcess) {
        if (info->CurrentChannel == 0xFF) return 0;
        result = NetStreamMediaRecordAudio(pConnInfo);
        if (result) return result;
        result = NetStreamMediaPlayAudio(pConnInfo);
        if (result) return result;
        result = NetStreamMediaRecordVideo(pConnInfo);
        if (result) return result;
        result = NetStreamMediaPlayVideo(pConnInfo);
        if (result) return result;
    }
    if (info->bOwnAudioBuffer) {
        rt_time_elapsed(info->LastSendTime, &elapsed);
        if (info->RecordNoDataTimeout < elapsed) {
            NetIStreamMediaEndRecording(pConnInfo, 0);
        }
    }
    return 0;
}

typedef struct {
    int a0;
    char *pBuf;
    int size;
    int c;
    unsigned char flag;
    char pad11[3];
    void *pData;
} NetStreamMediaAudioMsg;
extern int NetStreamMediaAudioEncodeAndSend(NetTypeConnectionInfo *, NetStreamMediaAudioMsg *);
int NetStreamMediaRequestBuffer(NetTypeConnectionInfo *pConnInfo);
int MEDIUS_SMEDIA_SECTION(NetStreamMediaRecordAudio) NetStreamMediaRecordAudio(NetTypeConnectionInfo *pConnInfo)
{
    NetStreamMediaAudioMsg msg;
    unsigned int myIndex;
    unsigned int nPeers = 0;
    int isIn = 0;
    unsigned int i;
    int found = 0;
    unsigned short *pOwners;
    int result;
    NetTypeStreamMediaInfo *info = NetStreamMediaGetValidInfo(pConnInfo);

    if (!info) return 0x17;
    {
        int e = NetMapRtError((*(int (**)(void *, unsigned int *))(gP2PInterfacePtr + 0x14))(pConnInfo->pP2P, &myIndex));
        if (e) return e;
    }
    if ((unsigned short)myIndex == 0xFFFE) return 0;
    {
        int e = NetMapRtError((*(int (**)(void *, unsigned char, unsigned short, int *))(gP2PInterfacePtr + 0x74))(pConnInfo->pP2P, info->CurrentChannel, (unsigned short)myIndex, &isIn));
        if (e) return e;
    }
    if (!isIn) return 0;
    {
        int e = NetMapRtError((*(int (**)(void *, unsigned char, unsigned int *))(gP2PInterfacePtr + 0x70))(pConnInfo->pP2P, info->CurrentChannel, &nPeers));
        if (e) return e;
    }
    if (nPeers < 2) return 0;
    if (!info->bOwnAudioBuffer) {
        pOwners = NetStreamMediaGetChannelOwners(pConnInfo, info->CurrentChannel);
        if (pOwners) {
            for (i = 0; i < info->MaxIncomingAudioStreams; i++) {
                if (pOwners[i] == 0xFFFE) found = 1;
            }
        }
    }
    if (info->bOwnAudioBuffer || found || info->MaxIncomingAudioStreams + 1 == nPeers) {
        msg.pBuf = (char *)info->p94;
        msg.flag = 0;
        msg.size = 0x800;
        msg.pData = info->pRecordData;
        msg.a0 = 0;
        msg.c = 0;
        if (info->pfRecord) info->pfRecord(&msg);
        if (msg.c) {
            msg.pBuf = (char *)info->p94;
            if (!info->bOwnAudioBuffer) {
                result = NetStreamMediaRequestBuffer(pConnInfo);
                if (result) return result;
            }
            result = NetStreamMediaAudioEncodeAndSend(pConnInfo, &msg);
            if (result) return result;
        }
    }
    return 0;
}

typedef struct { unsigned short my; unsigned char ch; unsigned char pad3; int client; } SMReq;
int MEDIUS_SMEDIA_SECTION(NetStreamMediaRequestBuffer) NetStreamMediaRequestBuffer(NetTypeConnectionInfo *pConnInfo)
{
    NetTypeStreamMediaInfo *info;
    unsigned short *pOwners;
    unsigned int i;
    unsigned short host;
    unsigned int count;
    int found, err, e;
    unsigned int n;
    SMReq req;
    unsigned char msg[2];
    NetSendMessageDest out;
    NetSendList vec;

    info = NetStreamMediaGetValidInfo(pConnInfo);
    if (!info) return 0x1E;
    err = NetMapRtError((*(int (**)(void *, unsigned short *))(gP2PInterfacePtr + 0x14))(pConnInfo->pP2P, &req.my));
    if (err) return err;
    req.ch = info->CurrentChannel;
    req.client = pConnInfo->MyClientIndex;
    err = NetMapRtError((*(int (**)(void *, unsigned short *))(gP2PInterfacePtr + 0x18))(pConnInfo->pP2P, &host));
    if (err) return err;
    err = NetMapRtError((*(int (**)(void *, unsigned char, unsigned int *))(gP2PInterfacePtr + 0x70))(pConnInfo->pP2P, info->CurrentChannel, &count));
    if (err) return err;
    if (req.my == host) {
        pOwners = NetStreamMediaGetChannelOwners(pConnInfo, req.ch);
        if (!pOwners) return 0;
        n = info->MaxIncomingAudioStreams;
        found = (n + 1 == count);
        if (!found) {
            for (i = 0; i < n; i++) {
                if (pOwners[i] == 0xFFFE) { found = 1; break; }
            }
        }
        if (found) {
            info->bOwnAudioBuffer = 1;
            rt_time_start(info->LastSendTime);
            msg[1] = 0x1F;
            msg[0] = 0;
            vec.count = 0;
            vec.total = 0;
            vec.e[vec.count].p = &req;
            vec.e[vec.count].len = 8;
            vec.total += 8;
            vec.count++;
            if (vec.count < 8) {
                vec.e[vec.count].p = msg;
                vec.e[vec.count].len = 2;
                vec.total += 2;
                vec.count++;
            }
            memset(&out, 0, 0x30);
            out.TargetClient = 0x100;
            out.max_id = info->MaxClients;
            for (i = 0; i < info->MaxClients; i++) {
                if (info->pPeerIndex[i] != 0xFFFE) NetBitMaskSet(out.bitmask, info->pPeerIndex[i]);
            }
            e = NetSendMessageByUDP(0x50, pConnInfo, &out, &vec);
            if (e) return e;
        }
    } else {
        msg[1] = 0x1E;
        msg[0] = 0;
        vec.count = 0;
        vec.total = 0;
        vec.e[vec.count].p = &req;
        vec.e[vec.count].len = 8;
        vec.total += 8;
        vec.count++;
        if (vec.count < 8) {
            vec.e[vec.count].p = msg;
            vec.e[vec.count].len = 2;
            vec.total += 2;
            vec.count++;
        }
        memset(&out, 0, 0x30);
        out.TargetClient = host;
        out.max_id = info->MaxClients;
        e = NetSendMessageByUDP(0x10, pConnInfo, &out, &vec);
        if (e) return e;
    }
    return 0;
}

extern char mediusObjectLocals[];
extern int GetCodecType(void *);
extern void *CreateCodec(unsigned int, int);
extern void InitCodec(void *);
extern int GetEncodedFrameSize(void *);
extern int EncodeData(void *, char *, int, void *, int);
extern int NetConvertTransportFlags(char, unsigned short *);
int MEDIUS_SMEDIA_SECTION(NetStreamMediaAudioEncodeAndSend) NetStreamMediaAudioEncodeAndSend(NetTypeConnectionInfo *pConnInfo, NetStreamMediaAudioMsg *pMsg)
{
    NetSendList list;
    unsigned short tflags = 0;
    NetTypeStreamMediaInfo *info;
    unsigned int len = 0;
    char *data;
    int frame;
    int n;
    int err;
    char *buf;

    info = NetStreamMediaGetValidInfo(pConnInfo);
    if (!info) return 0x17;
    if ((unsigned int)pMsg->a0 < 2) {
        data = pMsg->pBuf;
        if (pMsg->c) {
            do {
                len = pMsg->c;
                if (len > 0xF8) len = 0xF8;
                list.count = 0;
                list.total = 0;
                list.e[list.count].p = data;
                list.e[list.count].len = len;
                list.total += len;
                list.count++;
                data += len;
                NetConvertTransportFlags(pMsg->flag, &tflags);
                err = NetMapRtError((*(int (**)(void *, unsigned char, int, unsigned short, unsigned char, NetSendList *))(gP2PInterfacePtr + 0x78))(pConnInfo->pP2P, info->CurrentChannel, 0, tflags, pMsg->a0, &list));
                if (err) return err;
                pMsg->c -= len;
            } while (pMsg->c);
        }
    } else {
        if (info->pCodec) {
            if (pMsg->a0 != GetCodecType(info->pCodec)) {
                DestroyCodec(info->pCodec);
                info->pCodec = 0;
                info->pCodec = CreateCodec(pMsg->a0, 1);
                InitCodec(info->pCodec);
            }
        } else {
            info->pCodec = CreateCodec(pMsg->a0, 1);
            InitCodec(info->pCodec);
        }
        if (!info->pCodec) return 0x16;
        frame = GetEncodedFrameSize(info->pCodec) * 4;
        buf = mediusObjectLocals + 0x188;
        do {
            n = EncodeData(info->pCodec, pMsg->pBuf, pMsg->c, buf, frame);
            pMsg->c = 0;
            if (!n) goto out;
            list.count = 0;
            list.total = 0;
            list.e[list.count].p = buf;
            list.e[list.count].len = n;
            list.total += n;
            list.count++;
            err = NetMapRtError((*(int (**)(void *, unsigned char, int, unsigned short, unsigned char, NetSendList *))(gP2PInterfacePtr + 0x78))(pConnInfo->pP2P, info->CurrentChannel, 0, 0, pMsg->a0, &list));
        } while (!err);
        return err;
    }
out:
    rt_time_start(info->LastSendTime);
    return 0;
}

unsigned short *MEDIUS_SMEDIA_SECTION(NetStreamMediaGetChannelOwners) NetStreamMediaGetChannelOwners(NetTypeConnectionInfo *pConnInfo, unsigned int ChannelNum)
{
    NetTypeStreamMediaInfo *info = NetStreamMediaGetValidInfo(pConnInfo);
    if (info == 0) return 0;
    if (info->CurrentChannel == 0xFF || ChannelNum >= info->NumChannels || info->aChannelOwners == 0) return 0;
    return info->aChannelOwners + ChannelNum * info->MaxIncomingAudioStreams;
}

typedef struct {
    unsigned int type;
    unsigned int id;
    char *pBuf;
    int n;
    int z;
    void *pUserData;
} NetStreamMediaPlayEvent;
extern char mediusObjectLocals[];
extern int GetCodecType(void *);
extern void *CreateCodec(unsigned int, int);
extern void InitCodec(void *);
extern int GetSequenceData(CSequence *, unsigned int *, void *, int);
extern int DecodeData(void *, void *, int, void *, int);
int MEDIUS_SMEDIA_SECTION(NetStreamMediaPlayAudio) NetStreamMediaPlayAudio(NetTypeConnectionInfo *pConnInfo)
{
    NetTypeStreamMediaInfo *info;
    NetStreamMediaPlayEvent ev;
    StreamMediaPeer *peer;
    unsigned short *pOwners;
    unsigned int type;
    unsigned int i, k, id, pid;
    int n;
    int len;

    info = NetStreamMediaGetValidInfo(pConnInfo);
    if (!info) return 0x1E;
    for (i = 0; i < info->MaxIncomingAudioStreams; i++) {
        peer = &info->aPeers[i];
        pOwners = NetStreamMediaGetChannelOwners(pConnInfo, info->CurrentChannel);
        do {
            n = GetSequenceData(peer->pSequence, &type, mediusObjectLocals + 0x280, 0xF8);
            if (n == 0) break;
            id = 0x100;
            pid = 0xFFFE;
            if (pOwners[i] != 0xFFFE)
                pid = pOwners[i];
            else if (peer->PeerIndex != 0xFFFE)
                pid = peer->PeerIndex;
            for (k = 0; k < info->MaxClients; k++) {
                if (info->pPeerIndex[k] == pid) {
                    id = k;
                    break;
                }
            }
            if (type < 2) {
                ev.type = type;
                ev.id = id;
                ev.pBuf = mediusObjectLocals + 0x280;
                ev.pUserData = info->pCallbackData;
                ev.n = n;
                ev.z = 0;
                if (info->pfCallback) info->pfCallback(&ev);
            } else {
                if (peer->pCodec) {
                    if (type != GetCodecType(peer->pCodec)) {
                        DestroyCodec(peer->pCodec);
                        peer->pCodec = 0;
                        peer->pCodec = CreateCodec(type, 2);
                        InitCodec(peer->pCodec);
                    }
                } else {
                    peer->pCodec = CreateCodec(type, 2);
                    InitCodec(peer->pCodec);
                }
                if (!peer->pCodec) return 0x16;
                len = DecodeData(peer->pCodec, mediusObjectLocals + 0x280, n, info->p94, info->pad98);
                ev.type = type;
                ev.id = id;
                ev.pBuf = (char *)info->p94;
                ev.n = len;
                ev.z = 0;
                ev.pUserData = info->pCallbackData;
                if (info->pfCallback) info->pfCallback(&ev);
            }
        } while (n != 0);
    }
    return 0;
}

typedef struct {
    int pJpeg0;
    int pJpeg1;
    int pJpeg2;
    int bReady;
    int pUserData;
} NetStreamMediaVideoMsg;
typedef struct {
    void * pBuf;
    void * size;
    void * len;
    char flags;
    char pad0D[3];
    int pUserData;
} NetStreamMediaDataMsg;

int MEDIUS_SMEDIA_SECTION(NetStreamMediaRecordVideo) NetStreamMediaRecordVideo(NetTypeConnectionInfo *pConnInfo)
{
    NetSendList list;
    NetStreamMediaVideoMsg vmsg;
    NetStreamMediaDataMsg dmsg;
    unsigned short tflags;
    unsigned int nPeers;
    int offset = 0;
    int n;
    int end;
    int len;
    int flags;
    int err;
    NetTypeStreamMediaInfo *info = NetStreamMediaGetValidInfo(pConnInfo);

    if (!info) return 0x1E;
    err = NetMapRtError((*(int (**)(void *, unsigned char, unsigned int *))(gP2PInterfacePtr + 0x70))(pConnInfo->pP2P, info->CurrentChannel, &nPeers));
    if (err) return err;
    if (info->pfVideoRecord && nPeers >= 2) {
        vmsg.pJpeg0 = (int)info->pJpeg[0];
        vmsg.pJpeg1 = (int)info->pJpeg[1];
        vmsg.pJpeg2 = (int)info->pJpeg[2];
        vmsg.pUserData = (int)info->pVideoRecordData;
        vmsg.bReady = 0;
        info->pfVideoRecord(&vmsg);
        if (vmsg.bReady) {
            n = (*(int (**)(int, int, void *, void *, void *, void *))gVCodecJPEGInterfacePtr)(info->u50, info->u54, info->pJpeg[0], info->pJpeg[1], info->pJpeg[2], info->p94);
            if (n <= 0) return 0;
            do {
                if (offset == 0) {
                    flags = 1;
                    end = 0x1F8;
                } else {
                    end = offset + 0x1F8;
                    flags = (end < n) ? 0 : 2;
                }
                len = (n < end) ? n - offset : 0x1F8;
                list.count = 0;
                list.total = 0;
                list.e[list.count].p = (char *)info->p94 + offset;
                list.e[list.count].len = len;
                offset += len;
                list.total += len;
                list.count++;
                err = NetMapRtError((*(int (**)(void *, unsigned char, int, int, int, NetSendList *))(gP2PInterfacePtr + 0x78))(pConnInfo->pP2P, info->CurrentChannel, 1, 0, flags | 8, &list));
                if (err) return err;
            } while (offset < n);
        }
    } else if (info->pfDataRecord && nPeers >= 2) {
        dmsg.pBuf = (void *)info->p94;
        dmsg.size = (void *)info->pad98;
        dmsg.flags = 0;
        dmsg.pUserData = (int)info->pDataRecordData;
        dmsg.len = (void *)0;
        ((void (*)(void *))info->pfDataRecord)(&dmsg);
        n = (int)dmsg.len;
        if (n <= 0) return 0;
        NetConvertTransportFlags(dmsg.flags, &tflags);
        while (offset < n) {
            if (offset == 0) {
                flags = 3;
                end = 0x1F8;
            } else {
                end = offset + 0x1F8;
                flags = (end < n) ? 0 : 4;
            }
            len = (n < end) ? n - offset : 0x1F8;
            list.count = 0;
            list.total = 0;
            list.e[list.count].p = (char *)info->p94 + offset;
            list.e[list.count].len = len;
            offset += len;
            list.total += len;
            list.count++;
            err = NetMapRtError((*(int (**)(void *, unsigned char, int, int, int, NetSendList *))(gP2PInterfacePtr + 0x78))(pConnInfo->pP2P, info->CurrentChannel, 2, tflags, flags | 8, &list));
            if (err) return err;
        }
    }
    return 0;
}

extern int GetVSequenceData(CVSequence *seq, void *buf, int size);
int MEDIUS_SMEDIA_SECTION(NetStreamMediaPlayVideo) NetStreamMediaPlayVideo(NetTypeConnectionInfo *pConnInfo)
{
    NetTypeStreamMediaInfo *info = NetStreamMediaGetValidInfo(pConnInfo);
    unsigned int id = 0x100;
    int i, k, n;
    struct { unsigned int id; void *jpeg; unsigned int z; void *user; } s0;
    struct { unsigned int id; void *buf; int n; unsigned int z; void *user; } s1;

    if (!info) return 0x1E;
    for (i = 0; i < (int)info->MaxClients; i++) {
        if (info->aVSeq) {
            n = GetVSequenceData(info->aVSeq[i], info->p94, info->pad98);
            for (k = 0; k < (int)info->MaxClients; k++) {
                if (info->pPeerIndex[k] == i) {
                    id = k;
                    break;
                }
            }
            if (n > 0) {
                if (info->pf60) {
                    gVCodecJPEGInterfacePtr->pf4(info->u50, info->u54, info->pJpeg[0], info->pJpeg[1], info->pJpeg[2], info->p94);
                    gVCodecJPEGInterfacePtr->pf18(info->pJpeg[0], info->pJpeg[1], info->pJpeg[2], info->pJpeg[3]);
                    s0.jpeg = info->pJpeg[3];
                    s0.user = (void *)info->u64;
                    s0.id = id;
                    s0.z = 0;
                    info->pf60(&s0);
                } else if (info->pf70) {
                    s1.buf = info->p94;
                    s1.n = n;
                    s1.user = info->u74;
                    s1.id = id;
                    s1.z = 0;
                    info->pf70(&s1);
                }
            }
        }
    }
    return 0;
}

void MEDIUS_SMEDIA_SECTION(NetStreamMediaResolveAddrCB) NetStreamMediaResolveAddrCB(void *pData)
{
}

typedef struct { // 0x18
    int AddressType;
    char Address[16];
    unsigned int Port;
} NetAddress;
typedef struct {
    int bDefaultSet;
    void (*pfCallback)(void *);
    NetAddress Address;
} NetResolveAddrInParams;
typedef struct {
    int bEnable;
    int pad4;
    unsigned int f8;
    char pad0C[8];
    int f14;
    int f18;
    int f1C;
} NetStreamMediaParams;
extern int NetCreateP2PInfo(NetTypeConnectionInfo *, int, int, unsigned int, int, int, int, unsigned int, int, void *);
extern NetTypeStreamMediaInfo *NetStreamMediaCreateInfo(unsigned int, NetStreamMediaParams *);
extern int NetGetNatService(NetAddress **);
extern int NetSetDefaultResolveAddrParams(void *);
extern int NetIResolveAddr(void *, void *);
extern void *memcpy(void *, const void *, unsigned int);
extern void NetStreamMediaResolveAddrCB(void *pData);
void p2p_overlay_data_cb(unsigned short peerIndex, unsigned char channel, int unused, unsigned char type, unsigned short size, void *pData, int len, NetTypeConnectionInfo *pConnInfo);

int MEDIUS_SMEDIA_SECTION(NetStreamMediaEnableOnConnection) NetStreamMediaEnableOnConnection(NetTypeConnectionInfo *pConnInfo, unsigned int MaxClients, NetStreamMediaParams *pParams)
{
    NetResolveAddrInParams in;
    char out[0x10];
    NetAddress *pNat;
    NetTypeStreamMediaInfo *info;
    int err;

    pNat = 0;
    if (!pConnInfo) return 0x17;
    if (pParams->bEnable == 0) return 0x17;
    if (pParams->f8 > 0x40) return 0x17;
    if (*(int *)((char *)pConnInfo + 0x468) != 2) {
        err = NetCreateP2PInfo(pConnInfo, 1, 0, MaxClients, pParams->f14, pParams->f18, 1, pParams->f8, pParams->f1C, p2p_overlay_data_cb);
        if (err != 0) return err;
    }
    info = NetStreamMediaCreateInfo(MaxClients, pParams);
    pConnInfo->pStreamMediaInfo = info;
    if (!info) return 0x29;
    memcpy((char *)info + 8, pParams, 0x70);
    info->bInUse = 1;
    if (info->RecordNoDataTimeout == 0) {
        info->RecordNoDataTimeout = 0x9C4;
    }
    err = NetGetNatService(&pNat);
    if (err != 0) return err;
    if (pNat == 0) return 0xA;
    if (pNat->AddressType == 3) {
        err = NetSetDefaultResolveAddrParams(&in);
        if (err != 0) return err;
        in.Address = *pNat;
        in.pfCallback = NetStreamMediaResolveAddrCB;
        err = NetIResolveAddr(&in, out);
        if (err != 0) return err;
    }
    return 0;
}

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

int MEDIUS_SMEDIA_SECTION(StreamMediaBufferRequestHandler) StreamMediaBufferRequestHandler(NetTypeConnectionInfo *pConnInfo, int WorldID, int SourceClientIndex, void *pThisPacket)
{
    NetTypeStreamMediaInfo *info;
    unsigned short *pOwners;
    unsigned int slot;
    unsigned int i;
    unsigned int j;
    unsigned short my, host;
    unsigned int count;
    int granted = 0;
    unsigned char msg[2];
    NetSendMessageDest out;
    NetSendList vec;

    if (!pConnInfo) return -1;
    if (!pThisPacket) return -1;
    info = NetStreamMediaGetValidInfo(pConnInfo);
    if (!info) return -1;
    if (info->MaxClients <= ((unsigned int *)pThisPacket)[1]) return -1;
    (*(int (**)(void *, unsigned short *))(gP2PInterfacePtr + 0x14))(pConnInfo->pP2P, &my);
    (*(int (**)(void *, unsigned short *))(gP2PInterfacePtr + 0x18))(pConnInfo->pP2P, &host);
    if (my == 0xFFFE || my != host) return 8;
    pOwners = NetStreamMediaGetChannelOwners(pConnInfo, ((unsigned char *)pThisPacket)[2]);
    if (!pOwners) return 8;
    slot = i = info->MaxIncomingAudioStreams;
    __asm__ volatile("" : "+r"(slot)); // fake match: scheduling
    while (i-- > 0) {
        if (pOwners[i] == 0xFFFE) {
            if (slot == info->MaxIncomingAudioStreams && info->bOwnAudioBuffer) {
                count = 0;
                (*(int (**)(void *, unsigned char, unsigned int *))(gP2PInterfacePtr + 0x70))(pConnInfo->pP2P, info->CurrentChannel, &count);
                if (info->MaxIncomingAudioStreams + 1 < count) { slot = i; continue; }
            }
            slot = i;
            granted = 1;
        } else if (*(unsigned short *)pThisPacket == pOwners[i]) {
            slot = i;
            granted = 0;
            break;
        } else if (*(unsigned short *)pThisPacket == info->aPeers[i].PeerIndex) {
            slot = i;
            granted = 1;
            break;
        }
    }
    if (granted == 0) goto out;
    pOwners[slot] = *(unsigned short *)pThisPacket;
    info->aPeers[slot].PeerIndex = 0xFFFE;
    InitSequence(info->aPeers[slot].pSequence);
    msg[1] = 0x1F;
    msg[0] = 0;
    vec.count = 0;
    vec.total = 0;
    vec.e[vec.count].p = pThisPacket;
    vec.e[vec.count].len = 8;
    vec.total += 8;
    vec.count++;
    if (vec.count < 8) {
        vec.e[vec.count].p = msg;
        vec.e[vec.count].len = 2;
        vec.total += 2;
        vec.count++;
    }
    memset(&out, 0, 0x30);
    out.TargetClient = 0x100;
    out.max_id = info->MaxClients;
    for (j = 0; j < info->MaxClients; j++) {
        if (info->pPeerIndex[j] != 0xFFFE) NetBitMaskSet(out.bitmask, info->pPeerIndex[j]);
    }
    NetSendMessageByUDP(0x50, pConnInfo, &out, &vec);
out:
    return 8;
}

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

typedef struct { char pad0[8]; void *(*pfCreate)(int, int); void (*pfFree)(void *); void *(*pfCreateEnc)(int, int); void (*pfFreeEnc)(void *); } SMJ;
typedef struct { char pad0[8]; unsigned int NumChannels; unsigned int MaxIncoming; char pad10[0x38]; int w; int h; void *bEncode; char pad54[0xC]; int bDecode; } SMCParams;
extern int rt_memory_allocate_init_zero(void *, unsigned long);

NetTypeStreamMediaInfo *MEDIUS_SMEDIA_SECTION(NetStreamMediaCreateInfo) NetStreamMediaCreateInfo(unsigned int nClients, NetStreamMediaParams *pP)
{
    SMCParams *pParams = (SMCParams *)pP;
    NetTypeStreamMediaInfo *info;
    int fail = 1;
    unsigned int i;
    int w, h;

    if (nClients - 1 < 0x100) goto alloc;
    return 0;
body:
    info->pad98 = 0x800;
    if (pParams->bEncode) {
        w = pParams->w;
        h = pParams->h;
        if (rt_memory_allocate_init_zero(&info->aVSeq, nClients * 4)) goto post;
        info->pJpeg[0] = ((SMJ *)gVCodecJPEGInterfacePtr)->pfCreate(w, h);
        info->pJpeg[1] = ((SMJ *)gVCodecJPEGInterfacePtr)->pfCreate(w / 2, h / 2);
        info->pJpeg[2] = ((SMJ *)gVCodecJPEGInterfacePtr)->pfCreate(w / 2, h / 2);
        info->pJpeg[3] = ((SMJ *)gVCodecJPEGInterfacePtr)->pfCreateEnc(w, h);
        if (!info->pJpeg[0] || !info->pJpeg[1] || !info->pJpeg[2] || !info->pJpeg[3]) goto post;
        info->pad98 = 0x7E00;
    } else if (pParams->bDecode) {
        if (rt_memory_allocate_init_zero(&info->aVSeq, nClients * 4)) goto post;
        info->pad98 = 0x7E00;
    }
    if (rt_memory_allocate_init_zero(&info->p94, (unsigned int)info->pad98)) goto post;
    if (rt_memory_allocate_init_zero(&info->aChannelOwners, pParams->MaxIncoming * pParams->NumChannels * 2)) goto post;
    if (rt_memory_allocate_init_zero(&info->aPeers, pParams->MaxIncoming * 12)) goto post;
    i = 0;
    if (pParams->MaxIncoming) do {
        info->aPeers[i].PeerIndex = 0xFFFE;
        info->aPeers[i].pSequence = CreateSequence();
        if (!info->aPeers[i].pSequence) break;
    } while (++i < pParams->MaxIncoming);
    fail = 0;
    goto post;
alloc:
    if (!rt_memory_allocate_init_zero(&info, 0xB4) && !rt_memory_allocate_init_zero(&info->pPeerIndex, nClients * 2)) goto body;
post:
    if (fail) {
        if (info->pJpeg[3]) ((SMJ *)gVCodecJPEGInterfacePtr)->pfFreeEnc(info->pJpeg[3]);
        if (info->pJpeg[0]) ((SMJ *)gVCodecJPEGInterfacePtr)->pfFree(info->pJpeg[0]);
        if (info->pJpeg[1]) ((SMJ *)gVCodecJPEGInterfacePtr)->pfFree(info->pJpeg[1]);
        if (info->pJpeg[2]) ((SMJ *)gVCodecJPEGInterfacePtr)->pfFree(info->pJpeg[2]);
        for (i = 0; i < pParams->MaxIncoming; i++) DestroySequence(info->aPeers[i].pSequence);
        rt_memory_free(&info->aVSeq);
        rt_memory_free(&info->aPeers);
        rt_memory_free(&info->aChannelOwners);
        rt_memory_free(&info->p94);
        rt_memory_free(&info->pPeerIndex);
        rt_memory_free(&info);
        return 0;
    }
    for (i = 0; i < pParams->NumChannels * pParams->MaxIncoming; i++) info->aChannelOwners[i] = 0xFFFE;
    for (i = 0; i < nClients; i++) info->pPeerIndex[i] = 0xFFFE;
    info->MaxClients = nClients;
    info->CurrentChannel = 0xFF;
    return info;
}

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

int MEDIUS_SMEDIA_SECTION(NetStreamMediaSendMyIndexInfo) NetStreamMediaSendMyIndexInfo(NetTypeConnectionInfo *pConnInfo, unsigned short PeerIndex, int bResponse)
{
    NetStreamMediaEndMsg msg;
    unsigned char hdr[2];
    NetSendMessageDest dest;
    NetSendList list;

    (*(int (**)(void *, void *))(gP2PInterfacePtr + 0x14))(pConnInfo->pP2P, &msg);
    msg.ClientIndex = pConnInfo->MyClientIndex;
    hdr[0] = 0;
    { int c; if (bResponse) c = 0x1D; else c = 0x1C; hdr[1] = c; }
    list.count = 0;
    list.total = 0;
    list.e[list.count].p = &msg;
    list.e[list.count].len = 8;
    list.total += 8;
    list.count++;
    if (list.count < 8) {
        list.e[list.count].p = hdr;
        list.e[list.count].len = 2;
        list.total += 2;
        list.count++;
    }
    memset(&dest, 0, 0x30);
    dest.TargetClient = PeerIndex;
    dest.max_id = pConnInfo->MaxClients;
    return NetSendMessageByUDP(0x50, pConnInfo, &dest, &list);
}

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

int MEDIUS_SMEDIA_SECTION(NetStreamMediaSendAddressInfo) NetStreamMediaSendAddressInfo(NetTypeConnectionInfo *pConnInfo, int ClientIndex, int bResponse)
{
    NetTypeStreamMediaInfo *info;
    NetStreamMediaAddressMsg msg;
    NetSendMessageInParams in;
    NetSendMessageOutParams out;
    int err;
    int type;

    if (!pConnInfo) return 0x17;
    info = NetStreamMediaGetValidInfo(pConnInfo);
    if (!info) return 0x1E;
    err = NetMapRtError((*(int (**)(void *, void *))(gP2PInterfacePtr + 0x1C))(pConnInfo->pP2P, &msg));
    if (err) return err;
    msg.Channel = info->CurrentChannel;
    err = NetMapRtError((*(int (**)(void *, int, void *, void *))(gP2PInterfacePtr + 0x10))(pConnInfo->pP2P, 0, &msg.Address.ExtIP, &msg.Address.ExtPort));
    if (err) return err;
    err = NetMapRtError((*(int (**)(void *, int, void *, void *))(gP2PInterfacePtr + 0x10))(pConnInfo->pP2P, 1, &msg.Address.IntIP, &msg.Address.IntPort));
    if (err) return err;
    if (bResponse) type = 0x1B; else type = 0x18;
    memset(&in, 0, 0x40);
    in.TransportFlags = 0x50;
    in.TargetClient = ClientIndex;
    in.max_id = pConnInfo->MaxClients;
    in.MessageType = type;
    in.MessageLength = 0x24;
    in.MessageData = (unsigned char *)&msg;
    in.ConnectionHandle = pConnInfo;
    return NetISendMessage(&in, &out, 0);
}

extern int NetGenerateClientList(NetTypeConnectionInfo *, int *);
int MEDIUS_SMEDIA_SECTION(StreamMediaSendHostQuery) StreamMediaSendHostQuery(NetTypeConnectionInfo *pConnInfo, unsigned short HostIndex)
{
    NetSendMessageInParams in;
    NetSendMessageOutParams out;
    unsigned char bHost[1];
    unsigned short hostIndex = 0xFFFE;
    int result;

    memset(&in, 0, 0x40);
    in.ConnectionHandle = pConnInfo;
    in.TransportFlags = 0x50;
    NetGenerateClientList(pConnInfo, &in.TargetClient);
    in.MessageData = bHost;
    in.MessageType = 0x23;
    in.MessageLength = 1;
    (*(int (**)(void *, unsigned short *))(gP2PInterfacePtr + 0x14))(pConnInfo->pP2P, &hostIndex);
    if (hostIndex != 0xFFFE && hostIndex == HostIndex) {
        bHost[0] = 0;
        result = NetISendMessage(&in, &out, 0);
        if (result != 0) return result;
    } else if (hostIndex == 0xFFFE) {
        bHost[0] = 1;
        result = NetISendMessage(&in, &out, 0);
        if (result != 0) return result;
    }
    return 0;
}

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

int StreamMediaBufferRequestHandler(NetTypeConnectionInfo *pConnInfo, int WorldID, int SourceClientIndex, void *pThisPacket);
typedef struct {
    void *Update;
    void *Enable;
    void *Disable;
    void *Host;
    void *RemoteClientConnects;
    void *RemoteClientDisconnects;
    void *IsEnabled;
    void *SendMyIndexInfo;
    void *SetMyPeerIndex;
    void *GetMyPeerIndex;
    void *Disconnect;
    void *JoinChannel;
    void *QuitChannel;
    void *GetChannelInfo;
    void *GetClientInfo;
    void *EndRecording;
    void *GetCurrentChannelState;
    void *SetIgnoreState;
    void *ClientInfoPacketHandler;
    void *HostInfoPacketHandler;
    void *IndexInfoPacketHandler;
    void *IndexInfoResponse;
    void *BufferRequestHandler;
    void *BufferGrantedHandler;
    void *BufferReleaseHandler;
    void *SendHostQuery;
    void *HostQueryHandler;
    void *HostResponseHandler;
    void *OverlayDataCb;
} StreamMediaInterface;
extern StreamMediaInterface *gStreamMediaInterfacePtr;
void MEDIUS_SMEDIA_SECTION(StreamMediaResolveInterface) StreamMediaResolveInterface(void)
{
    StreamMediaInterface *p = (StreamMediaInterface *)(mediusObjectLocals + 0x378);

    p->Update = (void *)NetStreamMediaUpdate;
    p->Enable = (void *)NetStreamMediaEnableOnConnection;
    p->Disable = (void *)NetStreamMediaDisableOnConnection;
    p->Host = (void *)NetStreamMediaHost;
    p->IsEnabled = (void *)NetStreamMediaIsEnabledOnConnection;
    p->RemoteClientConnects = (void *)NetStreamMediaRemoteClientConnects;
    p->RemoteClientDisconnects = (void *)NetStreamMediaRemoteClientDisconnects;
    p->SendMyIndexInfo = (void *)NetStreamMediaSendMyIndexInfo;
    p->SetMyPeerIndex = (void *)NetStreamMediaSetMyPeerIndex;
    p->GetMyPeerIndex = (void *)NetStreamMediaGetMyPeerIndex;
    p->JoinChannel = (void *)NetIStreamMediaJoinChannel;
    p->QuitChannel = (void *)NetIStreamMediaQuitChannel;
    p->GetChannelInfo = (void *)NetIStreamMediaGetChannelInfo;
    p->GetClientInfo = (void *)NetIStreamMediaGetClientInfo;
    p->EndRecording = (void *)NetIStreamMediaEndRecording;
    p->GetCurrentChannelState = (void *)NetIStreamMediaGetCurrentChannelState;
    p->SetIgnoreState = (void *)NetIStreamMediaSetIgnoreState;
    p->ClientInfoPacketHandler = (void *)StreamMediaClientInfoPacketHandler;
    p->HostInfoPacketHandler = (void *)StreamMediaHostInfoPacketHandler;
    p->IndexInfoPacketHandler = (void *)StreamMediaIndexInfoPacketHandler;
    p->IndexInfoResponse = (void *)StreamMediaIndexInfoResponse;
    p->BufferRequestHandler = (void *)StreamMediaBufferRequestHandler;
    p->BufferGrantedHandler = (void *)StreamMediaBufferGrantedHandler;
    p->BufferReleaseHandler = (void *)StreamMediaBufferReleaseHandler;
    p->OverlayDataCb = (void *)p2p_overlay_data_cb;
    p->Disconnect = (void *)NetStreamMediaDisconnect;
    p->SendHostQuery = (void *)StreamMediaSendHostQuery;
    p->HostQueryHandler = (void *)StreamMediaHostQueryHandler;
    p->HostResponseHandler = (void *)StreamMediaHostResponseHandler;
    gStreamMediaInterfacePtr = p;
}
