#include "common.h"

#define MEDIUS_CLIENTMGR_SECTION(name) __attribute__((section(".medius_clientmgr_" #name)))

// Retained assembly and compiled functions keep their original retail slots.
#if !defined(M2CTX) && !defined(PERMUTER) && !defined(ALLOW_NONMATCHING)
#undef INCLUDE_ASM
#define INCLUDE_ASM(FOLDER, NAME) \
    __asm__(".section .medius_clientmgr_" #NAME ",\"ax\",@progbits\n" \
            ".set noat\n.set noreorder\n" \
            ".include \"" FOLDER "/" #NAME ".s\"\n" \
            ".set reorder\n.set at\n.text\n")
#endif

typedef struct NetConnInfo NetConnInfo;
typedef NetConnInfo *HDME;

typedef struct NetTypeClientInfo {
    unsigned char pad0[0xC];
    int ClientStatus;
} NetTypeClientInfo;

typedef struct {
    /* 0x000 */ char pad000[0x128];
    /* 0x128 */ int nClients;
    /* 0x12C */ char pad12C[0xC];
    /* 0x138 */ HDME pConnInfo;
} medius_ObjectInterface;

extern medius_ObjectInterface *gObjectInterfacePtr;
/* 0x001B6A50: client pointer table (256 entries) */
extern void **mediusClientTable;

extern void *DMEmalloc(unsigned int size);
extern void DmeFree(void **BlockPtr);
extern void *memset(void *, int, unsigned int);
extern HDME NetGetConnInfo(unsigned int ConnectionID);
extern NetTypeClientInfo *NetGetClientInfo(HDME pConnInfo, int ClientIndex);
void NetFreeClient(HDME pConnInfo, unsigned int ClientIndex);

void MEDIUS_CLIENTMGR_SECTION(NetInitializeClients) NetInitializeClients(void)
{
    mediusClientTable = DMEmalloc(0x400);
    if (gObjectInterfacePtr) {
        gObjectInterfacePtr->nClients = 0;
    }
    memset(mediusClientTable, 0, 0x400);
}

void *MEDIUS_CLIENTMGR_SECTION(NetIGetClient) NetIGetClient(HDME pConnInfo, unsigned int ClientIndex)
{
    if (gObjectInterfacePtr && pConnInfo && pConnInfo == gObjectInterfacePtr->pConnInfo && ClientIndex < 0x100 && mediusClientTable) {
        return mediusClientTable[ClientIndex];
    }
    return 0;
}

int MEDIUS_CLIENTMGR_SECTION(NetIGetClientStatus) NetIGetClientStatus(int *pStatus, HDME pConnInfo, unsigned int ClientIndex)
{
    NetTypeClientInfo *pInfo;
    if (pStatus == 0) {
        return 0x17;
    }
    *pStatus = 0;
    if (ClientIndex < 0x100) {
        pInfo = NetGetClientInfo(pConnInfo, ClientIndex);
        if (pInfo != 0) {
            *pStatus = pInfo->ClientStatus;
        }
        return 0;
    }
    return 8;
}

void *MEDIUS_CLIENTMGR_SECTION(NetCreateClient) NetCreateClient(HDME pConnInfo, unsigned int ClientIndex)
{
    if (ClientIndex >= 0x100) {
        return 0;
    }
    if (pConnInfo == 0) {
        return 0;
    }
    return mediusClientTable[ClientIndex] = DMEmalloc(0x24);
}

void MEDIUS_CLIENTMGR_SECTION(NetFreeClient) NetFreeClient(HDME pConnInfo, unsigned int ClientIndex)
{
    if (ClientIndex < 0x100 && pConnInfo != 0) {
        DmeFree(&mediusClientTable[ClientIndex]);
        gObjectInterfacePtr = gObjectInterfacePtr;
    }
}

void MEDIUS_CLIENTMGR_SECTION(NetFreeClients) NetFreeClients(HDME pConnInfo)
{
    int i;
    if (pConnInfo != 0 && mediusClientTable != 0) {
        for (i = 0; i < 0x100; i++) {
            NetFreeClient(pConnInfo, i);
        }
    }
    if (gObjectInterfacePtr) {
        gObjectInterfacePtr->nClients = 0;
    }
}

void MEDIUS_CLIENTMGR_SECTION(NetFreeAllClients) NetFreeAllClients(void)
{
    unsigned int i;
    if (mediusClientTable != 0) {
        for (i = 0; i < 4; i++) {
            NetFreeClients(NetGetConnInfo(i));
        }
    }
    if (gObjectInterfacePtr) {
        gObjectInterfacePtr->nClients = 0;
    }
}

void MEDIUS_CLIENTMGR_SECTION(NetFreeClientPointers) NetFreeClientPointers(void)
{
    DmeFree((void **)&mediusClientTable);
}

typedef struct {
    unsigned char pad0[0xC];
    int ClientStatus;
} CMClientInfo;
typedef struct {
    void *ppClientInfo[256];
    CMClientInfo *pMyClientInfo;
    int MyClientIndex;
    char pad408[0x460 - 0x408];
    int MaxClients;
} CMConn;
typedef struct {
    char pad0[4];
    int Field4;
    int Field8;
    int FieldC;
    int Field10;
    int Field14;
    char Name[0x10];
} NetTypeMyClientData;
typedef struct {
    /* 0x000 */ char pad000[0x48];
    /* 0x048 */ NetTypeMyClientData *(*pfGetMyClientData)(HDME, int);
    char pad4C[0x138 - 0x4C];
    /* 0x138 */ CMConn *pConnInfo;
} CMObjIf;
typedef struct {
    /* 0x00 */ void *ConnectionHandle;
    /* 0x04 */ char TransportFlags;
    /* 0x08 */ int MessageType;
    /* 0x0C */ int TargetClient;
    /* 0x10 */ char pad10[0x24];
    /* 0x34 */ int max_id;
    /* 0x38 */ int MessageLength;
    /* 0x3C */ unsigned char *MessageData;
} NetSendMessageInParams;
typedef struct {
    char pad00[0x30];
} NetSendMessageOutParams;
typedef struct {
    unsigned char ClientIndexByte;
    char pad1[7];
    unsigned short A8;
    unsigned short AA;
    unsigned short AC;
    unsigned short AE;
    unsigned short A10;
    char pad12[4];
    char Name[0xC];
    char pad22[2];
} MyClientUpdatePacket;
extern int NetISendMessage(NetSendMessageInParams *, NetSendMessageOutParams *, int);
extern int NetClientIndexToClientIndexPacket(int);
extern char *strncpy(char *, const char *, unsigned int);

int MEDIUS_CLIENTMGR_SECTION(NetISendMyClientUpdate) NetISendMyClientUpdate(HDME pConnInfo, int TargetClient)
{
    MyClientUpdatePacket pkt;
    NetSendMessageInParams in;
    NetSendMessageOutParams out;
    NetTypeMyClientData *cd = 0;
    CMClientInfo *my;
    int max;
    if ((unsigned int)(TargetClient + 1) >= 0x101) return 0x17;
    if (!pConnInfo) return 8;
    my = ((CMConn *)pConnInfo)->pMyClientInfo;
    if (!my) return 8;
    if (gObjectInterfacePtr) {
        cd = ((CMObjIf *)gObjectInterfacePtr)->pfGetMyClientData(pConnInfo, ((CMConn *)pConnInfo)->MyClientIndex);
    }
    if (cd && gObjectInterfacePtr && (unsigned int)(my->ClientStatus - 4) < 2) {
        pkt.ClientIndexByte = NetClientIndexToClientIndexPacket(((CMConn *)pConnInfo)->MyClientIndex);
        pkt.A8 = cd->Field4;
        pkt.AA = cd->Field8;
        pkt.AC = cd->FieldC;
        pkt.AE = cd->Field10;
        pkt.A10 = cd->Field14;
        strncpy(pkt.Name, cd->Name, 0xC);
        memset(&in, 0, 0x40);
        in.TransportFlags = 0x50;
        in.TargetClient = TargetClient;
        in.MessageData = (unsigned char *)&pkt;
        in.ConnectionHandle = ((CMObjIf *)gObjectInterfacePtr)->pConnInfo;
        max = ((CMObjIf *)gObjectInterfacePtr)->pConnInfo->MaxClients;
        in.MessageType = 0xF;
        in.max_id = max;
        in.MessageLength = 0x24;
        NetISendMessage(&in, &out, 0);
        return 0;
    }
    return 0x15;
}
