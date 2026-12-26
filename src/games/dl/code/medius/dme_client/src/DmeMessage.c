#include "common.h"

#define MEDIUS_DMEMSG_SECTION(name) __attribute__((section(".medius_dmemsg_" #name)))

// Retained assembly and compiled functions keep their original retail slots.
#if !defined(M2CTX) && !defined(PERMUTER) && !defined(ALLOW_NONMATCHING)
#undef INCLUDE_ASM
#define INCLUDE_ASM(FOLDER, NAME) \
    __asm__(".section .medius_dmemsg_" #NAME ",\"ax\",@progbits\n" \
            ".set noat\n.set noreorder\n" \
            ".include \"" FOLDER "/" #NAME ".s\"\n" \
            ".set reorder\n.set at\n.text\n")
#endif

char *strncpy(char *, const char *, unsigned int);

typedef struct {
    unsigned int Addr[2];
} RT_LINKADDRESS;
typedef struct {
    /* 0x00 */ unsigned int SoftwareID;
    /* 0x04 */ char pad04[0xC];
    /* 0x10 */ int Time;
    /* 0x14 */ char pad14[0x4];
    /* 0x18 */ RT_LINKADDRESS CurrentUDPSource;
    /* 0x20 */ unsigned int CurrentUDPSourcePort;
    /* 0x24 */ int bInitialized;
    /* 0x28 */ char Mutex[4];
} DmeGlobals;
typedef struct {
    /* 0x000 */ char pad000[0x404];
    /* 0x404 */ int MyClientIndex;
    /* 0x408 */ char pad408[0x460 - 0x408];
    /* 0x460 */ int handle;
    /* 0x464 */ char pad464[4];
    /* 0x468 */ int ConnectionType;
    /* 0x46c */ unsigned int nDmeConnectionID;
    /* 0x470 */ unsigned int nMsgConnectionID;
} NetTypeConnectionInfo;
typedef struct { // 0x2c
    /* 0x00 */ RT_LINKADDRESS IPAddress;
    /* 0x08 */ unsigned int Port;
    /* 0x0c */ int ClientStatus;
    /* 0x10 */ unsigned int ObjectBufferCount;
    /* 0x14 */ unsigned int DataStreamCount;
    /* 0x18 */ unsigned short nPersistantObjs;
    /* 0x1c */ unsigned int SMMigrateOrder;
    /* 0x20 */ int bConnected;
    /* 0x24 */ int bDoInitialUpdate;
    /* 0x28 */ int bKickedConnectCB;
} NetTypeClientInfo;
typedef struct { // 0x28
    /* 0x00 */ int bitmask[8];
    /* 0x20 */ int base_id;
    /* 0x24 */ int max_id;
} NetBitMask;
typedef struct { // 0x2c
    /* 0x00 */ int TargetClient;
    /* 0x04 */ NetBitMask ClientMask;
} NetClientList;
typedef struct { // 0x40
    /* 0x00 */ NetTypeConnectionInfo *ConnectionHandle;
    /* 0x04 */ char TransportFlags;
    /* 0x08 */ int MessageType;
    /* 0x0c */ NetClientList DestClient;
    /* 0x38 */ int MessageLength;
    /* 0x3c */ unsigned char *MessageData;
} NetSendMessageInParams;
typedef struct { // 0x30
    /* 0x00 */ int ErrorCode;
    /* 0x04 */ NetClientList QueuedClient;
} NetSendMessageOutParams;
typedef void (*NetTypePingCallback)(int, char *, int);
typedef struct { // 0x20
    /* 0x00 */ RT_LINKADDRESS IpBinary;
    /* 0x08 */ unsigned int Port;
    /* 0x0c */ unsigned int PingType;
    /* 0x10 */ NetTypePingCallback Callback;
    /* 0x14 */ int TimeOfPingSent;
    /* 0x18 */ NetTypeConnectionInfo *pConnectionInfo;
    /* 0x1c */ int ClientIndex;
} NetTypePingInfo;
typedef struct {
    /* 0x00 */ char pad00[0x84];
    /* 0x84 */ unsigned int Port;
} medius_UDPInterface;
typedef struct {
    /* 0x00 */ char pad00[0x18];
    /* 0x18 */ int (*SetClientKey)(int ConnectionID, int ClientIndex, void *pKey);
} medius_CryptInterface;
typedef struct {
    /* 0x00 */ unsigned char pad0;
    /* 0x01 */ unsigned char ClientIndex;
    /* 0x02 */ char pad2[2];
    /* 0x04 */ RT_LINKADDRESS IP;
    /* 0x0C */ char Key[1];
} NetClientConnectsMsg;
typedef void *Handler;
typedef struct {
    char pad000[0xAC];
    /* 0x0AC */ Handler hAC;
    /* 0x0B0 */ Handler hB0;
    /* 0x0B4 */ Handler hB4;
    /* 0x0B8 */ Handler hB8;
    /* 0x0BC */ Handler hBC;
    /* 0x0C0 */ Handler hC0;
    /* 0x0C4 */ Handler hC4;
    /* 0x0C8 */ Handler hC8;
    /* 0x0CC */ Handler hCC;
    /* 0x0D0 */ Handler hD0;
    /* 0x0D4 */ Handler hD4;
    char pad0D8[0x10];
    /* 0x0E8 */ Handler hE8;
    /* 0x0EC */ Handler hEC;
} medius_ObjectInterface;
typedef struct {
    char pad00[0x48];
    /* 0x48 */ Handler h48;
    /* 0x4C */ Handler h4C;
    /* 0x50 */ Handler h50;
    /* 0x54 */ Handler h54;
    /* 0x58 */ Handler h58;
    /* 0x5C */ Handler h5C;
    /* 0x60 */ Handler h60;
    char pad64[4];
    /* 0x68 */ Handler h68;
    /* 0x6C */ Handler h6C;
} STREAM_MEDIA_INTERFACE;
extern DmeGlobals *gDmeGlobals;
extern medius_UDPInterface *gUDPInterfacePtr;
extern medius_CryptInterface *gCryptInterfacePtr;
extern medius_ObjectInterface *gObjectInterfacePtr;
extern STREAM_MEDIA_INTERFACE *gStreamMediaInterfacePtr;
extern int NetIRegParseMessage(unsigned int MessageType, int MessageClass, void *Parser);
int ServerVersionPacketHandler(char *pCtx, int a1, int a2, char *pVersion);
extern int PingPacketHandler();
int ClientConnectsPacketHandler(NetTypeConnectionInfo *pConnInfo, int WorldID, int SourceClientIndex, NetClientConnectsMsg *pMsg);
extern int RequestServersPacketHandler();
int ServerResponsePacketHandler(NetTypeConnectionInfo *pConnInfo, int WorldID, int SourceClientIndex, void *pMsg);
extern int UpdateClientStatusPacketHandler();
extern int LANFindPacketHandler();
extern int LANFindResultsPacketHandler();
extern int LANTextMessageHandler();
extern int LANRawMessageHandler();
int NetIGetMyExtIP(RT_LINKADDRESS *pIP);
unsigned int rt_comm_linkaddress_isequal(RT_LINKADDRESS LinkAddr1, RT_LINKADDRESS LinkAddr2);
void RemoteClientConnects(NetTypeConnectionInfo *pConnInfo, int ClientIndex, RT_LINKADDRESS IP, unsigned int Port);
int MEDIUS_DMEMSG_SECTION(ClientConnectsPacketHandler) ClientConnectsPacketHandler(NetTypeConnectionInfo *pConnInfo, int WorldID, int SourceClientIndex, NetClientConnectsMsg *pMsg)
{
    RT_LINKADDRESS IP;
    RT_LINKADDRESS MyExtIP;
    unsigned int Port = 0;
    unsigned int SourcePort;
    if (pConnInfo == 0) {
        return -1;
    }
    IP = pMsg->IP;
    NetIGetMyExtIP(&MyExtIP);
    if (gUDPInterfacePtr) {
        Port = gUDPInterfacePtr->Port;
    }
    if (!rt_comm_linkaddress_isequal(IP, MyExtIP) || pMsg->ClientIndex != pConnInfo->MyClientIndex) {
        if (gCryptInterfacePtr) {
            if (pConnInfo->ConnectionType == 2) {
                gCryptInterfacePtr->SetClientKey(-1, pMsg->ClientIndex, pMsg->Key);
            } else {
                gCryptInterfacePtr->SetClientKey(pConnInfo->nMsgConnectionID & 0x7FFFFFFF, pMsg->ClientIndex, pMsg->Key);
            }
        }
    }
    SourcePort = gDmeGlobals->CurrentUDPSourcePort;
    if (SourcePort == 0) {
        SourcePort = Port;
    }
    RemoteClientConnects(pConnInfo, pMsg->ClientIndex, IP, SourcePort);
    return 0x4C;
}

int MEDIUS_DMEMSG_SECTION(ServerVersionPacketHandler) ServerVersionPacketHandler(char *pCtx, int a1, int a2, char *pVersion)
{
    if (pCtx == 0) {
        return -1;
    }
    strncpy(pCtx + 0x418, pVersion, 0x10);
    return 0x10;
}

typedef struct { void *p; int len; } NetSendEntry;
typedef struct { NetSendEntry e[8]; int total; int count; } NetSendList;
typedef struct { unsigned int Port; RT_LINKADDRESS IP; } ServerRespBody;
typedef struct {
    /* 0x00 */ unsigned int SoftwareID;
    /* 0x04 */ RT_LINKADDRESS HostIP;
    /* 0x0C */ unsigned int HostPort;
} DmeGlobalsHost;
extern NetTypeConnectionInfo *NetGetConnInfo(unsigned int ConnectionID);
extern int NetIsPeerToPeerHost(NetTypeConnectionInfo *pConnInfo, int *pIsHost);
extern int NetIGetCurrentUDPSourceBinaryIP(RT_LINKADDRESS *pLinkAddr);
extern int NetIGetMyIntIP(RT_LINKADDRESS *pIP);
extern int NetISendTo(RT_LINKADDRESS addr, unsigned int port, unsigned int cls, unsigned int id, NetSendList *l);

int MEDIUS_DMEMSG_SECTION(RequestServersPacketHandler) RequestServersPacketHandler(NetTypeConnectionInfo *pConnInfo, int WorldID, int SourceClientIndex, unsigned int *pMsg)
{
    RT_LINKADDRESS srcIP;
    NetSendList list;
    ServerRespBody body;
    int isHost;
    unsigned int port;
    DmeGlobalsHost *g;

    isHost = 0;
    if (NetIsPeerToPeerHost(NetGetConnInfo(0), &isHost)) goto ret;
    NetIGetCurrentUDPSourceBinaryIP(&srcIP);
    g = (DmeGlobalsHost *)gDmeGlobals;
    if (g->HostPort == 0 && isHost == 0) goto ret;
    if (*pMsg != g->SoftwareID) goto ret;
    port = 0;
    if (gUDPInterfacePtr) port = gUDPInterfacePtr->Port;
    if (g->HostPort) {
        body.IP = g->HostIP;
    } else {
        NetIGetMyIntIP(&body.IP);
    }
    if (isHost) {
        body.Port = port;
    } else {
        body.Port = ((DmeGlobalsHost *)gDmeGlobals)->HostPort;
    }
    list.count = 0;
    list.total = 0;
    list.e[list.count].p = &body;
    list.e[list.count].len = 0xC;
    list.count++;
    list.total += 0xC;
    NetISendTo(srcIP, port, 0, 0x14, &list);
    return 4;
ret:
    return 4;
}

int MEDIUS_DMEMSG_SECTION(ServerResponsePacketHandler) ServerResponsePacketHandler(NetTypeConnectionInfo *pConnInfo, int WorldID, int SourceClientIndex, void *pMsg)
{
    return 12;
}




typedef enum { CS0, CS1, CS2, CS3, CS4, CS5 } UCSStatus;
typedef struct {
    /* 0x00 */ void *ConnectionHandle;
    /* 0x04 */ char TransportFlags;
    /* 0x08 */ int MessageType;
    /* 0x0C */ int TargetClient;
    /* 0x10 */ char pad10[0x24];
    /* 0x34 */ int max_id;
    /* 0x38 */ int MessageLength;
    /* 0x3C */ unsigned char *MessageData;
} UCSInParams;
typedef struct { char pad00[0x30]; } UCSOutParams;
typedef struct {
    char pad0[0xC];
    UCSStatus Status;
    int f10;
    int f14;
    unsigned short f18;
    unsigned short pad1A;
    int f1C;
    int f20;
    int pad24;
    int f28;
} UCSInfo;
typedef struct {
    void *pConn;
    int ClientIndex;
    RT_LINKADDRESS *pExt;
    int Status;
    int Field20;
    void *pUserData;
} UCSCbData;
typedef struct UCSConn {
    char pad0[0x400];
    UCSInfo *pMe;
    int MyClientIndex;
    char pad408[0x438 - 0x408];
    void (*pfCb)(UCSCbData *);
    void *pCbData;
    char pad440[0x460 - 0x440];
    int MaxClients;
} UCSConn;
typedef struct {
    char pad0[0x44];
    void (*h44)(UCSConn *, int);
    char pad48[0x94 - 0x48];
    void (*h94)(UCSConn *, int, int, int);
    char pad98[0xA8 - 0x98];
    void (*hA8)(UCSConn *, int, int, int);
} UCSObjIf;
extern UCSInfo *NetGetClientInfo();
extern void rt_comm_linkaddress_toext(char *, RT_LINKADDRESS);
extern int NetClientIndexToClientIndexPacket(int);
extern int NetISendMessage();
extern void *memset(void *, int, unsigned int);

typedef struct {
    int time;
    unsigned char index;
    signed char request;
} NetPingMessage;

extern NetTypePingInfo gPingInfo[];
extern int NetIGetLocalTime(void);
extern int NetIGetTime(NetTypeConnectionInfo *);

int MEDIUS_DMEMSG_SECTION(PingPacketHandler) PingPacketHandler(NetTypeConnectionInfo *connection, int index, int client, NetPingMessage *ping)
{
    if (ping->request != 0) {
        if (connection != 0 && client != 0x100) {
            NetTypeClientInfo *sender = (NetTypeClientInfo *)NetGetClientInfo(connection, client);

            if (sender == 0) {
                return 8;
            }
            if (sender->bConnected != 0) {
                NetPingMessage answer;
                NetSendMessageInParams request;
                NetSendMessageOutParams response;
                int now;

                now = NetIGetTime(connection);
                answer.index = ping->index;
                answer.time = now;
                answer.request = 0;
                memset(&request, 0, sizeof(request));
                request.ConnectionHandle = connection;
                request.TransportFlags = -0x80;
                request.DestClient.TargetClient = client;
                request.DestClient.ClientMask.max_id = connection->handle;
                request.MessageType = 1;
                request.MessageLength = sizeof(answer);
                request.MessageData = (unsigned char *)&answer;
                NetISendMessage(&request, &response, 0);
            }
        }
    } else {
        void (*answered)(int, char *, int);
        char address[0x10];
        int elapsed;

        NetIGetLocalTime();
        answered = gPingInfo[ping->index].Callback;
        if (answered != 0) {
            elapsed = NetIGetLocalTime() - gPingInfo[ping->index].TimeOfPingSent;
            rt_comm_linkaddress_toext(address, gPingInfo[ping->index].IpBinary);
            gDmeGlobals->CurrentUDPSource = gPingInfo[ping->index].IpBinary;
            gDmeGlobals->CurrentUDPSourcePort = gPingInfo[ping->index].Port;
            answered(0, address, elapsed);
            gPingInfo[ping->index].Callback = 0;
        }
    }
    return 8;
}

int MEDIUS_DMEMSG_SECTION(UpdateClientStatusPacketHandler) UpdateClientStatusPacketHandler(UCSConn *conn, int WorldID, unsigned int SourceClientIndex, unsigned char *p)
{
    UCSInfo *info;
    int c0;
    UCSStatus ms;
    UCSInfo *me;
    RT_LINKADDRESS ext;
    UCSCbData cb;
    unsigned char msg[4];
    UCSInParams in;
    UCSOutParams out;

    if (!conn) return 0x10;
    if (SourceClientIndex >= 0x100) return 0x10;
    info = NetGetClientInfo(conn, p[1]);
    if (!info) return -1;
    if (!info->f20) return 0x10;
    me = conn->pMe;
    if (!me) return 0x10;
    c0 = p[0];
    info->Status = c0;
    info->f10 = p[2];
    info->f14 = p[3];
    info->f18 = *(unsigned short *)(p + 4);
    if (c0 == 5) ((UCSObjIf *)gObjectInterfacePtr)->h44(conn, p[1]);
    if (conn->pfCb && info->f28 == 0) {
        rt_comm_linkaddress_toext((char *)&ext, *(RT_LINKADDRESS *)info);
        memset(&cb, 0, 0x18);
        cb.pConn = conn;
        cb.ClientIndex = p[1];
        cb.pExt = &ext;
        cb.Status = (int)info->Status;
        cb.pUserData = conn->pCbData;
        cb.Field20 = *(int *)(p + 0xC);
        conn->pfCb(&cb);
        info->f28 = 1;
        ms = me->Status;
        if (ms == 3) {
            info->Status = 0;
            msg[0] = ms;
            msg[1] = NetClientIndexToClientIndexPacket(conn->MyClientIndex);
            msg[2] = me->f10;
            msg[3] = me->f14;
            memset(&in, 0, 0x40);
            in.TransportFlags = 0x50;
            in.TargetClient = p[1];
            in.max_id = conn->MaxClients;
            in.MessageType = 0x15;
            in.MessageLength = 4;
            in.MessageData = msg;
            in.ConnectionHandle = conn;
            NetISendMessage(&in, &out, 0);
            return 0x10;
        }
    } else {
        ms = me->Status;
    }
    if (*(int *)(p + 8)) info->f1C = *(int *)(p + 8);
    switch (ms) {
    case 0:
    case 1:
    case 2:
    case 4:
        break;
    case 3:
        ((UCSObjIf *)gObjectInterfacePtr)->h94(conn, p[1], p[2], p[3]);
        break;
    case 5:
        if (p[0] == 3) ((UCSObjIf *)gObjectInterfacePtr)->hA8(conn, p[1], p[2], p[3]);
        break;
    }
    return 0x10;
}

void MEDIUS_DMEMSG_SECTION(RegisterDMEmessages) RegisterDMEmessages(void)
{
    NetIRegParseMessage(0, 0, ServerVersionPacketHandler);
    NetIRegParseMessage(1, 0, PingPacketHandler);
    NetIRegParseMessage(0x10, 0, ClientConnectsPacketHandler);
    NetIRegParseMessage(0x13, 0, RequestServersPacketHandler);
    NetIRegParseMessage(0x14, 0, ServerResponsePacketHandler);
    NetIRegParseMessage(0x16, 0, UpdateClientStatusPacketHandler);
    NetIRegParseMessage(0x19, 0, LANFindPacketHandler);
    NetIRegParseMessage(0x1A, 0, LANFindResultsPacketHandler);
    NetIRegParseMessage(0x21, 0, LANTextMessageHandler);
    NetIRegParseMessage(0x22, 0, LANRawMessageHandler);
    if (gObjectInterfacePtr) {
        NetIRegParseMessage(0xF, 0, gObjectInterfacePtr->hEC);
        NetIRegParseMessage(0x12, 0, gObjectInterfacePtr->hE8);
        NetIRegParseMessage(3, 0, gObjectInterfacePtr->hAC);
        NetIRegParseMessage(4, 0, gObjectInterfacePtr->hB0);
        NetIRegParseMessage(5, 0, gObjectInterfacePtr->hB4);
        NetIRegParseMessage(9, 0, gObjectInterfacePtr->hB8);
        NetIRegParseMessage(0xA, 0, gObjectInterfacePtr->hBC);
        NetIRegParseMessage(0xB, 0, gObjectInterfacePtr->hC0);
        NetIRegParseMessage(0xC, 0, gObjectInterfacePtr->hC4);
        NetIRegParseMessage(0xD, 0, gObjectInterfacePtr->hC8);
        NetIRegParseMessage(0xE, 0, gObjectInterfacePtr->hCC);
        NetIRegParseMessage(0x15, 0, gObjectInterfacePtr->hD0);
        NetIRegParseMessage(0x17, 0, gObjectInterfacePtr->hD4);
    }
    if (gStreamMediaInterfacePtr) {
        NetIRegParseMessage(0x18, 0, gStreamMediaInterfacePtr->h48);
        NetIRegParseMessage(0x1B, 0, gStreamMediaInterfacePtr->h4C);
        NetIRegParseMessage(0x1C, 0, gStreamMediaInterfacePtr->h50);
        NetIRegParseMessage(0x1D, 0, gStreamMediaInterfacePtr->h54);
        NetIRegParseMessage(0x1E, 0, gStreamMediaInterfacePtr->h58);
        NetIRegParseMessage(0x1F, 0, gStreamMediaInterfacePtr->h5C);
        NetIRegParseMessage(0x20, 0, gStreamMediaInterfacePtr->h60);
        NetIRegParseMessage(0x23, 0, gStreamMediaInterfacePtr->h68);
        NetIRegParseMessage(0x24, 0, gStreamMediaInterfacePtr->h6C);
    }
}
