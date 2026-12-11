#include "common.h"

#define MEDIUS_OBJMSG_SECTION(name) __attribute__((section(".medius_objmsg_" #name)))

// Retained assembly and compiled functions keep their original retail slots.
#if !defined(M2CTX) && !defined(PERMUTER) && !defined(ALLOW_NONMATCHING)
#undef INCLUDE_ASM
#define INCLUDE_ASM(FOLDER, NAME) \
    __asm__(".section .medius_objmsg_" #NAME ",\"ax\",@progbits\n" \
            ".set noat\n.set noreorder\n" \
            ".include \"" FOLDER "/" #NAME ".s\"\n" \
            ".set reorder\n.set at\n.text\n")
#endif

typedef struct NetTypeOwnershipData_ NetTypeOwnershipData;
typedef struct {
    unsigned int nStartPos, nEndPos, nSize, nUsed;
    unsigned char *pBuf;
    unsigned char *pScratchBuf;
} RT_CIRC_BUF;
typedef struct NetTypeClientInfo {
    unsigned char pad0[0xC];
    int ClientStatus;
    unsigned char pad10[0xC];
    unsigned int SMMigrateOrder;
    int bConnected;
} NetTypeClientInfo;

typedef struct NetConnInfo {
    NetTypeClientInfo *ppClientInfo[256];
    NetTypeClientInfo *pMyClientInfo;
    int MyClientIndex;
    char pad408[0x460 - 0x408];
    int MaxClients;
    char pad464[0x478 - 0x464];
    void (*pfCallback)(NetTypeOwnershipData *);
    void *pCallbackData;
} NetConnInfo;

typedef NetConnInfo *HDME;

typedef struct { // 0x44
    /* 0x00 */ unsigned char Status;
    /* 0x01 */ unsigned char pad1;
    /* 0x02 */ unsigned char bHasBuffer;
    /* 0x03 */ unsigned char Type;
    /* 0x04 */ unsigned char BufferComplete;
    /* 0x05 */ unsigned char bFlag5;
    /* 0x06 */ char pad6[6];
    /* 0x0C */ int OwnerClientIndex;
    /* 0x10 */ void *pBuffer;
    /* 0x14 */ int Field14;
    /* 0x18 */ int Field18;
    /* 0x1C */ char pad1C[0x2C - 0x1C];
    /* 0x2C */ RT_CIRC_BUF CircBuf;
} NetTypeDataStream;
typedef struct {
    char pad0[0x100];
    /* 0x100 */ unsigned int MaxObjects;
    char pad104[0x10C - 0x104];
    /* 0x10C */ unsigned int MaxDataStreams;
    char pad110[0x124 - 0x110];
    /* 0x124 */ int bAccepted;
    char pad128[0x138 - 0x128];
    /* 0x138 */ HDME ConnInfo;
    /* 0x13C */ int State;
    /* 0x140 */ void (*pfJoinCallback)(int *);
    /* 0x144 */ void *pJoinCallbackData;
    char pad148[0x174 - 0x148];
    /* 0x174 */ void (**DataStreamCallbacks1)(int, int);
    /* 0x178 */ void **DataStreamCallbacks2;
    /* 0x17C */ void **Objects;
} MediusObjectLocals;
typedef struct {
    int Time;
    unsigned int ClientObjectIndex;
    int NetObjectBufferStart;
    int NetObjectBufferCount;
    unsigned int NetDataStreamStart;
    unsigned int NetDataStreamCount;
} NetTypeClient;
typedef struct {
    char pad0[0xC];
    int OwnerClientIndex;
} NetTypeObjectInfo;
struct NetTypeOwnershipData_ {
    void *pConnInfo;
    int ClientIndex;
    int ObjectIndex;
    int Status;
    void *pUserData;
};
typedef struct { char pad0[0x10]; int Time; } DmeGlobals;
extern MediusObjectLocals *gObjectInterfacePtr;
extern int NetIGetSessionMasterClientIndex(int *SessionMasterClientIndex, HDME pConnInfo);
extern int NetClientLeaves(HDME pConnInfo, int ClientIndex);
extern int NetFreeRemoteObject(int);
extern int SendMyClientStatus(HDME pConnInfo, int TargetClientIndex);
extern NetTypeClientInfo *NetGetClientInfo(HDME pConnInfo, int ClientIndex);
extern int AcceptClientIntoGame(HDME pConnInfo, int ClientIndex, int a, int b);
extern NetTypeDataStream *NetIGetDataStream(int);
extern NetTypeClient *NetIGetClient(HDME, int);
extern NetTypeObjectInfo *NetIGetObject(int);
extern int AddToObjectUpdateList(int);
extern void RemoteObjectUpdate(int, int, int);
extern void *memset(void *, int, unsigned int);
extern void DmeFree(void *);
extern int rt_circ_buf_destroy(RT_CIRC_BUF *);
extern NetTypeDataStream *NetGetStreamChannel(int);
extern DmeGlobals *gDmeGlobals;
extern int NetILeave(HDME);
extern int NetSetSessionMasterClientIndex(HDME, int);
extern int NetISetMyClientReceiveBroadcast(HDME, int);
extern int MyClientJoins(HDME, int);

int MEDIUS_OBJMSG_SECTION(DeleteNetObjectPacketHandler) DeleteNetObjectPacketHandler(HDME pConnInfo, int WorldID, int SourceClientIndex, void *pVoid)
{
    NetFreeRemoteObject(*(unsigned short *)pVoid);
    return 2;
}

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/dme_object/src/DmeObjectMessage", ElectSessionMaster);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/dme_object/src/DmeObjectMessage", NetObjectFullUpdatePacketHandler);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/dme_object/src/DmeObjectMessage", FieldUpdatePacketHandler);

int MEDIUS_OBJMSG_SECTION(FindFreeDataStreamBlock) FindFreeDataStreamBlock(unsigned int nCount)
{
    unsigned int i;
    int j;
    int bFree;
    NetTypeDataStream *ds;
    if (nCount >= gObjectInterfacePtr->MaxDataStreams) {
        return -1;
    }
    for (i = 0; i < gObjectInterfacePtr->MaxDataStreams - nCount; i++) {
        ds = NetIGetDataStream(i);
        if (ds != 0 && ds->Status == 0) {
            bFree = 1;
            for (j = i + 1; j < (int)(i + nCount); ) {
                ds = NetIGetDataStream(j);
                j++;
                if (ds->Status != 0) {
                    bFree = 0;
                    break;
                }
            }
            if (bFree) {
                return i;
            }
        }
    }
    return -1;
}

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/dme_object/src/DmeObjectMessage", RequestOwnershipPacketHandler);

int MEDIUS_OBJMSG_SECTION(GrantOwnershipPacketHandler) GrantOwnershipPacketHandler(HDME pConnInfo, int WorldID, int SourceClientIndex, unsigned char *p)
{
    NetTypeObjectInfo *obj;
    int owner;
    NetTypeOwnershipData d;
    if (pConnInfo->pfCallback == 0) {
        if (p[4] == 1) {
            owner = p[0];
            obj = NetIGetObject(*(unsigned short *)(p + 2));
            if (obj) {
                obj->OwnerClientIndex = owner;
                if (owner == pConnInfo->MyClientIndex) AddToObjectUpdateList(*(unsigned short *)(p + 2));
                RemoteObjectUpdate(obj->OwnerClientIndex, *(unsigned short *)(p + 2), -2);
            }
        }
    } else {
        if (p[4] == 1) {
            obj = NetIGetObject(*(unsigned short *)(p + 2));
            if (obj) {
                owner = p[0];
                obj->OwnerClientIndex = owner;
                if (owner == pConnInfo->MyClientIndex) AddToObjectUpdateList(*(unsigned short *)(p + 2));
            }
        }
        memset(&d, 0, sizeof(d));
        d.pConnInfo = gObjectInterfacePtr->ConnInfo;
        d.ClientIndex = p[0];
        d.ObjectIndex = *(unsigned short *)(p + 2);
        d.Status = p[4];
        d.pUserData = pConnInfo->pCallbackData;
        pConnInfo->pfCallback(&d);
    }
    return 6;
}

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/dme_object/src/DmeObjectMessage", ReleaseOwnershipPacketHandler);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/dme_object/src/DmeObjectMessage", DataStreamUpdatePacketHandler);

int MEDIUS_OBJMSG_SECTION(DataStreamEndPacketHandler) DataStreamEndPacketHandler(HDME pConnInfo, int WorldID, int SourceClientIndex, unsigned char *p)
{
    int sm = 0x100;
    NetTypeDataStream *ds;
    if (pConnInfo == 0) return -1;
    ds = NetGetStreamChannel(p[0]);
    if (ds == 0) return 1;
    if (ds->Status == 2) {
    if (gObjectInterfacePtr->DataStreamCallbacks1[ds->Type]) {
        gObjectInterfacePtr->DataStreamCallbacks1[ds->Type](SourceClientIndex, p[0]);
    }
    NetIGetSessionMasterClientIndex(&sm, pConnInfo);
    if (pConnInfo->MyClientIndex == sm && ds->bFlag5 != 0 && gObjectInterfacePtr->DataStreamCallbacks2[ds->Type] != 0) {
        ds->BufferComplete = 1;
    } else {
        ds->Status = 1;
        if (ds->bHasBuffer) {
            DmeFree(&ds->pBuffer);
            rt_circ_buf_destroy(&ds->CircBuf);
            ds->pBuffer = 0;
            ds->Field14 = 0;
        }
    }
    }
    return 1;
}

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/dme_object/src/DmeObjectMessage", ArbitrateJoinPacketHandler);

int MEDIUS_OBJMSG_SECTION(SMMigrateOrderPacketHandler) SMMigrateOrderPacketHandler(HDME pConnInfo, int WorldID, int SourceClientIndex, void *pVoid)
{
    int SMIndex;
    NetTypeClientInfo *pInfo;
    SMIndex = 0x100;
    if (pConnInfo == 0) {
        return 4;
    }
    if ((unsigned int)SourceClientIndex >= 0x100) {
        return 4;
    }
    if (pConnInfo != gObjectInterfacePtr->ConnInfo) {
        return 4;
    }
    pInfo = pConnInfo->pMyClientInfo;
    if (pInfo == 0) {
        return 4;
    }
    if (NetIGetSessionMasterClientIndex(&SMIndex, pConnInfo) != 0) {
        return 4;
    }
    if (SMIndex != 0x100) {
        pInfo->SMMigrateOrder = *(unsigned int *)pVoid;
        SendMyClientStatus(pConnInfo, -1);
    }
    return 4;
}

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/dme_object/src/DmeObjectMessage", GetFreeNetObjectBlock);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/dme_object/src/DmeObjectMessage", AcceptClientIntoGame);

int MEDIUS_OBJMSG_SECTION(AcceptClientPacketHandler) AcceptClientPacketHandler(HDME pConnInfo, int WorldID, int SourceClientIndex, unsigned short *p)
{
    NetTypeClient *c;
    int me;
    int d[2];
    if (pConnInfo == 0) return -1;
    if ((unsigned int)SourceClientIndex >= 0x100) return -1;
    if (gObjectInterfacePtr->bAccepted != 0) return 4;
    me = pConnInfo->MyClientIndex;
    if (me == 0x100) return -1;
    c = NetIGetClient(pConnInfo, me);
    if (c == 0) return -1;
    if (gObjectInterfacePtr->State == 1) {
        NetILeave(pConnInfo);
        if (gObjectInterfacePtr->pfJoinCallback) {
            d[0] = 7;
            d[1] = (int)gObjectInterfacePtr->pJoinCallbackData;
            gObjectInterfacePtr->pfJoinCallback(d);
            gObjectInterfacePtr->pfJoinCallback = 0;
            gObjectInterfacePtr->pJoinCallbackData = 0;
        }
    } else {
        if (pConnInfo->pMyClientInfo == 0) return -1;
        pConnInfo->pMyClientInfo->ClientStatus = 4;
        SendMyClientStatus(pConnInfo, -1);
        NetSetSessionMasterClientIndex(pConnInfo, SourceClientIndex);
        gObjectInterfacePtr->bAccepted = 1;
        c->Time = gDmeGlobals->Time;
        c->NetObjectBufferStart = p[0];
        c->NetDataStreamStart = p[1];
        NetISetMyClientReceiveBroadcast(pConnInfo, 1);
        MyClientJoins(pConnInfo, me);
    }
    return 4;
}

int MEDIUS_OBJMSG_SECTION(ClientLeavesPacketHandler) ClientLeavesPacketHandler(HDME pConnInfo, int WorldID, int ClientIndex, void *pVoid)
{
    NetClientLeaves(pConnInfo, ClientIndex);
    return 1;
}

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/dme_object/src/DmeObjectMessage", ClientUpdatePacketHandler);
