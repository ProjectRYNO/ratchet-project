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
    /* 0x01 */ unsigned char Field1;
    /* 0x02 */ unsigned char bHasBuffer;
    /* 0x03 */ unsigned char Type;
    /* 0x04 */ unsigned char BufferComplete;
    /* 0x05 */ unsigned char bFlag5;
    /* 0x06 */ char pad6[6];
    /* 0x0C */ int OwnerClientIndex;
    /* 0x10 */ void *pBuffer;
    /* 0x14 */ int Field14;
    /* 0x18 */ int Field18;
    /* 0x1C */ int Field1C;
    /* 0x20 */ int Field20;
    /* 0x24 */ int Field24;
    /* 0x28 */ int Field28;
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
    char pad148[0x170 - 0x148];
    /* 0x170 */ void (**DataStreamUpdateCallbacks)(int, int, unsigned char *, int);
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
extern int rt_circ_buf_create(RT_CIRC_BUF *, unsigned int, unsigned char *);
extern int rt_circ_buf_get_avail(RT_CIRC_BUF *, unsigned int *);
extern int rt_circ_buf_free(RT_CIRC_BUF *, unsigned int);
extern int rt_circ_buf_store(RT_CIRC_BUF *, unsigned char *, unsigned int);
extern int rt_circ_buf_normalize(RT_CIRC_BUF *, int);
extern void *DMEmalloc(unsigned int);
extern void *memcpy(void *, const void *, unsigned int);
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

int MEDIUS_OBJMSG_SECTION(DataStreamUpdatePacketHandler) DataStreamUpdatePacketHandler(HDME pConnInfo, int WorldID, int SourceClientIndex, unsigned char *p)
{
    int sm = 0x100;
    unsigned int avail;
    NetTypeDataStream *ds;
    unsigned char *buf;
    unsigned char *data;
    RT_CIRC_BUF *cb;
    NetTypeClient *c;
    int i;
    unsigned int n;
    void (*cbk)(int, int, unsigned char *, int);

    if (!pConnInfo) return -1;
    ds = NetGetStreamChannel(p[0]);
    if (!ds) return *(unsigned short *)(p + 0xA) + 0xC;
    if (ds->Status != 2) {
        if (p[4] != 0) {
            buf = DMEmalloc(*(unsigned short *)(p + 6));
            ds->pBuffer = buf;
            if (!buf) {
                ds->Status = 0;
                return *(unsigned short *)(p + 0xA) + 0xC;
            }
            if (rt_circ_buf_create(&ds->CircBuf, *(unsigned short *)(p + 6), buf)) {
                DmeFree(&ds->pBuffer);
                return *(unsigned short *)(p + 0xA) + 0xC;
            }
            ds->Field14 = (int)ds->pBuffer + *(unsigned short *)(p + 6);
            ds->Type = p[2];
            ds->bFlag5 = p[1];
            ds->Field18 = (int)ds->pBuffer;
            ds->Field1C = 0;
            ds->Field1 = p[3];
            ds->bHasBuffer = p[4];
            ds->Field20 = 0x15F90;
            ds->BufferComplete = 0;
            ds->Field28 = 0;
        }
        ds->Status = 2;
        NetIGetSessionMasterClientIndex(&sm, pConnInfo);
        if (SourceClientIndex != sm) {
            ds->OwnerClientIndex = SourceClientIndex;
        } else {
            for (i = 0; i < 0x100; i++) {
                c = NetIGetClient(pConnInfo, i);
                if (!c) continue;
                if ((unsigned int)(p[0] - c->NetDataStreamStart) < (unsigned int)c->NetDataStreamCount) {
                    ds->OwnerClientIndex = i;
                    break;
                }
            }
        }
    }
    data = p + 0xC;
    if (p[4]) {
        cb = &ds->CircBuf;
        avail = 0;
        if (!rt_circ_buf_get_avail(cb, &avail)) {
            if (p[3]) {
                if (!rt_circ_buf_free(cb, *(unsigned short *)(p + 0xA) - avail)) {
                    rt_circ_buf_store(cb, data, *(unsigned short *)(p + 0xA));
                    rt_circ_buf_normalize(cb, 1);
                    memcpy(ds->pBuffer, ds->CircBuf.pBuf, ds->CircBuf.nSize);
                }
            } else if (avail != 0) {
                n = *(unsigned short *)(p + 0xA);
                if (n >= avail) n = avail;
                avail = n;
                rt_circ_buf_store(cb, data, n);
                memcpy(ds->pBuffer, ds->CircBuf.pBuf, ds->CircBuf.nSize);
            }
        }
    }
    cbk = gObjectInterfacePtr->DataStreamUpdateCallbacks[p[2]];
    if (cbk) cbk(SourceClientIndex, p[0], data, *(unsigned short *)(p + 0xA));
    ds->Field28 = gDmeGlobals->Time;
    return *(unsigned short *)(p + 0xA) + 0xC;
}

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
