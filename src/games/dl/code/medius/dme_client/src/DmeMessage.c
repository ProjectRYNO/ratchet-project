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
    /* 0x408 */ char pad408[0x468 - 0x408];
    /* 0x468 */ int ConnectionType;
    /* 0x46c */ unsigned int nDmeConnectionID;
    /* 0x470 */ unsigned int nMsgConnectionID;
} NetTypeConnectionInfo;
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

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/dme_client/src/DmeMessage", RequestServersPacketHandler);

int MEDIUS_DMEMSG_SECTION(ServerResponsePacketHandler) ServerResponsePacketHandler(NetTypeConnectionInfo *pConnInfo, int WorldID, int SourceClientIndex, void *pMsg)
{
    return 12;
}

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/dme_client/src/DmeMessage", PingPacketHandler);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/dme_client/src/DmeMessage", UpdateClientStatusPacketHandler);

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
