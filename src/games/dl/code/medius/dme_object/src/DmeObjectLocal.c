#include "common.h"

#define MEDIUS_OBJL_SECTION(name) __attribute__((section(".medius_objl_" #name)))

// Retained assembly and compiled functions keep their original retail slots.
#if !defined(M2CTX) && !defined(PERMUTER) && !defined(ALLOW_NONMATCHING)
#undef INCLUDE_ASM
#define INCLUDE_ASM(FOLDER, NAME) \
    __asm__(".section .medius_objl_" #NAME ",\"ax\",@progbits\n" \
            ".set noat\n.set noreorder\n" \
            ".include \"" FOLDER "/" #NAME ".s\"\n" \
            ".set reorder\n.set at\n.text\n")
#endif

typedef struct NetTypeObjectInfo_ { // 0x50
    /* 0x00 */ unsigned int Index;
    /* 0x04 */ int Status;
    /* 0x08 */ unsigned char StructureIndex;
    /* 0x09 */ unsigned char FilterType;
    /* 0x0a */ unsigned char LifespanType;
    /* 0x0b */ unsigned char LatencyCritical;
    /* 0x0c */ int OwnerClientIndex;
    /* 0x10 */ int CreatorClientIndex;
    /* 0x14 */ char Name[16];
    /* 0x24 */ char pad24[0x38 - 0x24];
    /* 0x38 */ unsigned int FullUpdateInterval;
    /* 0x3C */ unsigned int LastFullUpdate;
    /* 0x40 */ int *pClientUpdate;
    /* 0x44 */ char pad44[0x4C - 0x44];
    /* 0x4c */ struct NetTypeObjectInfo_ *next;
} NetTypeObjectInfo;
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
    int Time;
    unsigned int ClientObjectIndex;
    int NetObjectBufferStart;
    int NetObjectBufferCount;
    unsigned int NetDataStreamStart;
    unsigned int NetDataStreamCount;
} NetTypeClient;

typedef struct {
    /* 0x00 */ unsigned int nStartPos;
    /* 0x04 */ unsigned int nEndPos;
    /* 0x08 */ unsigned int nSize;
    /* 0x0C */ unsigned int nUsed;
    /* 0x10 */ unsigned char *pBuf;
    /* 0x14 */ unsigned char *pScratchBuf;
} RT_CIRC_BUF;
typedef struct { // 0x44
    /* 0x00 */ unsigned char Status;
    /* 0x01 */ unsigned char Field1;
    /* 0x02 */ unsigned char bHasBuffer;
    /* 0x03 */ unsigned char Type;
    /* 0x04 */ unsigned char BufferComplete;
    /* 0x05 */ unsigned char bFlag5;
    /* 0x06 */ char pad6[2];
    /* 0x08 */ int Field8;
    /* 0x0C */ int OwnerClientIndex;
    /* 0x10 */ void *pBuffer;
    /* 0x14 */ int Field14;
    /* 0x18 */ int Field18;
    /* 0x1C */ int Field1C;
    /* 0x20 */ int Field20;
    /* 0x24 */ unsigned short Field24;
    /* 0x26 */ unsigned short Field26;
    /* 0x28 */ int Field28;
    /* 0x2C */ RT_CIRC_BUF CircBuf;
} NetTypeDataStream;

typedef struct {
    int bIsSet;
    int ErrorCode;
} NetJoinOutParams;

typedef struct {
    int bDefaultSet;
} NetJoinInParams;

typedef struct {
    int Type;
    void *pConnInfo;
    int ClientIndex;
    void *pUserData;
} NetTypeClientJoinData;
typedef struct NetTypeClientInfo {
    unsigned char pad0[0xC];
    int ClientStatus;
    int Field10;
    int Field14;
    int Field18;
    unsigned int SMMigrateOrder;
    int bConnected;
} NetTypeClientInfo;
typedef struct NetConnInfo {
    NetTypeClientInfo *ppClientInfo[256];
    NetTypeClientInfo *pMyClientInfo;
    int MyClientIndex;
    int SessionMasterClientIndex;
    char pad40C[0x45C - 0x40C];
    /* 0x45C */ int Field45C;
    int MaxClients;
    char pad464[0x478 - 0x464];
    void (*pfCallback)(void *);
    void *pCallbackData;
    /* 0x480 */ int (*pfRequestCallback)(void *);
    /* 0x484 */ void *pRequestCallbackData;
} NetConnInfo;
typedef struct {
    char pad0[0xFC];
    /* 0x0FC */ unsigned int MaxFields;
    /* 0x100 */ unsigned int MaxObjects;
    char pad104[0x10C - 0x104];
    /* 0x10C */ unsigned int MaxDataStreams;
    char pad110[0x11C - 0x110];
    /* 0x11C */ unsigned int nDataStreamTypes;
    /* 0x120 */ int nObjects;
    /* 0x124 */ int bAccepted;
    /* 0x128 */ int bJoined;
    /* 0x12C */ NetTypeObjectInfo *UpdateList;
    /* 0x130 */ NetTypeDataStream *DataStreams;
    char pad134[4];
    /* 0x138 */ NetConnInfo *ConnInfo;
    /* 0x13C */ int State; /* 0x140 */ void (*pfJoinCallback)(void *); /* 0x144 */ void *pJoinCallbackData;
    /* 0x148 */ void (*pfClientJoinCallback)(NetTypeClientJoinData *);
    /* 0x14C */ void *pClientJoinCallbackData;
    /* 0x150 */ void (*pfSMCallback)(void *); /* 0x154 */ void *pSMCallbackData;
    /* 0x158 */ void (**CreationCallbacks)(int, int);
    /* 0x15C */ void (**UpdateCallbacks)(int, int, int);
    /* 0x160 */ void (**DeletionCallbacks)(int, int);
    char pad164[0x14]; /* 0x178 */ void **DataStreamCallbacks2;
    /* 0x17C */ NetTypeObjectInfo **Objects;
} MediusObjectLocals;

typedef struct {
    char pad0[0x10];
    int Time;
} DmeGlobals;
typedef struct {
    void *pConnInfo;
    int ClientIndex;
    int ObjectIndex;
    int Status;
    void *pUserData;
} NetTypeOwnershipData;
typedef struct {
    unsigned char Channel, b5, b3, b1, b2;
    char pad5;
    unsigned short Off14, Off18, Size;
} DataStreamPacketHeader;
extern MediusObjectLocals *gObjectInterfacePtr;
// DmeObjectLocal module state: connection info, object callbacks and the object table.
extern MediusObjectLocals mediusObjectLocals;

NetTypeDataStream *NetGetStreamChannel(int Channel);
extern NetTypeDataStream *NetIGetDataStream(int);
extern int NetJoin2(NetJoinInParams *);
extern NetTypeClient *NetIGetClient(void *, int);
extern int SendGroupedFieldUpdate(void *, int, int);
int NetFreeRemoteObject(int ObjectIndex);
int NetFreeLocalObject(int ObjectIndex);
extern int NetISendMyClientUpdate(void *, int);
int RemoveFromObjectUpdateList(int ObjectIndex);
extern int strcmp(const char *, const char *);
extern int rt_circ_buf_get_avail(RT_CIRC_BUF *, unsigned int *);
extern int rt_circ_buf_destroy(RT_CIRC_BUF *);
extern void DmeFree(void *);
extern void *memset(void *, int, unsigned int);
extern int NetISendMessage(NetSendMessageInParams *, NetSendMessageOutParams *, int);
extern DmeGlobals *gDmeGlobals;
NetTypeObjectInfo *NetIGetObject(int ObjectIndex);
extern NetTypeClient *NetCreateClient(void *, int);
extern void *NetGetClientInfo(void *, int);
extern void *memcpy(void *, const void *, unsigned int);
void ReserveNetObjectsAndDataStreamsForClient(NetTypeClient *ThisClient);
int NetIDataStreamBytesFree(unsigned int *pBytesFree, int Channel);
extern int rt_circ_buf_store(RT_CIRC_BUF *buffer, unsigned char *source, unsigned int size);
extern int rt_circ_buf_normalize(RT_CIRC_BUF *buffer, int force);
void RemoteObjectDelete(int ClientIndex, int ObjectIndex);
void RemoteObjectUpdate(int ClientIndex, int ObjectIndex, int FieldIndex);
int NetIGetSessionMasterClientIndex(int *pIndex, NetConnInfo *pConnInfo);
int NetSetSessionMasterClientIndex(NetConnInfo *pConnInfo, int idx);
extern int AcceptClientIntoGame(NetConnInfo *, int, int, int);
extern int NetISendObjectFullUpdate(int, NetTypeObjectInfo *, int);
extern int rt_circ_buf_is_wrapped(RT_CIRC_BUF *, unsigned int *);
extern int rt_circ_buf_get_start_used_ptr(RT_CIRC_BUF *, unsigned char **);
extern void *DMEmalloc(unsigned int);
extern int rt_circ_buf_create(RT_CIRC_BUF *buffer, unsigned int size, unsigned char *scratch);
extern int NetFindNextSessionMaster(NetConnInfo *, int, int *);
extern void NetFreeClient(NetConnInfo *, int);
extern int AddToObjectUpdateList(int);

int MEDIUS_OBJL_SECTION(InitObjectUpdateList) InitObjectUpdateList(void)
{
    gObjectInterfacePtr->UpdateList = 0;
    return 0;
}

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/dme_object/src/DmeObjectLocal", AddToObjectUpdateList);

int MEDIUS_OBJL_SECTION(RemoveFromObjectUpdateList) RemoveFromObjectUpdateList(int ObjectIndex)
{
    NetTypeObjectInfo *obj = NetIGetObject(ObjectIndex);
    NetTypeObjectInfo *cur;
    MediusObjectLocals *g;
    if (obj) {
        g = gObjectInterfacePtr;
        if (obj == g->UpdateList) {
            g->UpdateList = obj->next;
        } else {
            for (cur = g->UpdateList; cur; cur = cur->next) {
                if (obj == cur->next) {
                    cur->next = obj->next;
                    break;
                }
            }
        }
        obj->next = 0;
    }
    return 0;
}

NetTypeObjectInfo *MEDIUS_OBJL_SECTION(NetIGetObject) NetIGetObject(int ObjectIndex)
{
    if ((unsigned int)ObjectIndex < gObjectInterfacePtr->MaxObjects) {
        return mediusObjectLocals.Objects[ObjectIndex];
    }
    return 0;
}

int MEDIUS_OBJL_SECTION(NetGetMyPersistantObjectCount) NetGetMyPersistantObjectCount(unsigned short *pCount)
{
    NetConnInfo *conn;
    unsigned int i = 0;
    NetTypeObjectInfo *obj;

    if (!pCount) return 0x17;
    *pCount = 0;
    conn = mediusObjectLocals.ConnInfo;
    if (!conn) return 0;
    if (conn->MyClientIndex == 0x100) return 8;
    for (; i < gObjectInterfacePtr->MaxObjects; i++) {
        obj = NetIGetObject(i);
        if (obj && (obj->LifespanType == 3 || obj->LifespanType == 4) && conn->MyClientIndex == obj->CreatorClientIndex) {
            (*pCount)++;
        }
    }
    return 0;
}

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/dme_object/src/DmeObjectLocal", NetIGetDataStream);

NetTypeDataStream *MEDIUS_OBJL_SECTION(NetGetStreamChannel) NetGetStreamChannel(int Channel)
{
    unsigned int i;
    if ((unsigned int)Channel < gObjectInterfacePtr->MaxDataStreams) {
        if (!mediusObjectLocals.DataStreams) {
            mediusObjectLocals.DataStreams = DMEmalloc(gObjectInterfacePtr->MaxDataStreams * sizeof(NetTypeDataStream));
            if (!mediusObjectLocals.DataStreams) return 0;
            for (i = 0; i < gObjectInterfacePtr->MaxDataStreams; i++) {
                mediusObjectLocals.DataStreams[i].Status = 0;
            }
        }
        return &mediusObjectLocals.DataStreams[Channel];
    }
    return 0;
}

int MEDIUS_OBJL_SECTION(NetIGetSessionMasterClientIndex) NetIGetSessionMasterClientIndex(int *pIndex, NetConnInfo *pConnInfo)
{
    if (!pIndex) return 0x17;
    *pIndex = 0x100;
    if (!pConnInfo) return 0x17;
    *pIndex = pConnInfo->SessionMasterClientIndex;
    return 0;
}

void MEDIUS_OBJL_SECTION(RemoteObjectCreation) RemoteObjectCreation(int ClientIndex, int ObjectIndex)
{
    NetTypeObjectInfo *obj;
    void (*cb)(int, int);
    if ((unsigned int)ClientIndex < 0x100 && (obj = NetIGetObject(ObjectIndex)) != 0
        && (cb = mediusObjectLocals.CreationCallbacks[obj->StructureIndex]) != 0) {
        cb(ClientIndex, ObjectIndex);
    }
}

void MEDIUS_OBJL_SECTION(RemoteObjectUpdate) RemoteObjectUpdate(int ClientIndex, int ObjectIndex, int FieldIndex)
{
    NetTypeObjectInfo *obj;
    void (*cb)(int, int, int);
    if ((unsigned int)FieldIndex < gObjectInterfacePtr->MaxFields || FieldIndex == -2 || FieldIndex == -1) {
        if ((obj = NetIGetObject(ObjectIndex)) != 0 && (cb = mediusObjectLocals.UpdateCallbacks[obj->StructureIndex]) != 0) {
            cb(ClientIndex, ObjectIndex, FieldIndex);
        }
    }
}

void MEDIUS_OBJL_SECTION(RemoteObjectDelete) RemoteObjectDelete(int ClientIndex, int ObjectIndex)
{
    NetTypeObjectInfo *obj;
    void (*cb)(int, int);
    if ((unsigned int)ClientIndex < 0x100 && (obj = NetIGetObject(ObjectIndex)) != 0
        && (cb = mediusObjectLocals.DeletionCallbacks[obj->StructureIndex]) != 0) {
        cb(ClientIndex, ObjectIndex);
    }
}

int MEDIUS_OBJL_SECTION(NetFreeRemoteObject) NetFreeRemoteObject(int ObjectIndex)
{
    NetConnInfo *conn = mediusObjectLocals.ConnInfo;
    NetTypeObjectInfo *obj;
    NetTypeClient *c;
    if (!conn) return 8;
    obj = NetIGetObject(ObjectIndex);
    if (!obj) return 8;
    RemoteObjectDelete(obj->CreatorClientIndex, ObjectIndex);
    obj = NetIGetObject(ObjectIndex);
    if (obj) {
        RemoveFromObjectUpdateList(ObjectIndex);
        obj->Status = 1;
        c = NetIGetClient(conn, obj->CreatorClientIndex);
        if (c) {
            if (ObjectIndex < c->NetObjectBufferStart || ObjectIndex >= c->NetObjectBufferStart + c->NetObjectBufferCount) {
                obj->Status = 0;
            }
        }
        DmeFree((char *)obj + 0x28);
        DmeFree((char *)obj + 0x24);
        DmeFree((char *)obj + 0x40);
        DmeFree((char *)obj + 0x44);
        DmeFree(&obj);
        mediusObjectLocals.Objects[ObjectIndex] = 0;
    }
    return 0;
}

int MEDIUS_OBJL_SECTION(NetFreeLocalObject) NetFreeLocalObject(int ObjectIndex)
{
    NetSendMessageInParams in;
    NetSendMessageOutParams out;
    unsigned short Index;

    if ((unsigned int)ObjectIndex >= gObjectInterfacePtr->MaxObjects) return 0x17;
    if (!mediusObjectLocals.ConnInfo) return 8;
    NetFreeRemoteObject(ObjectIndex);
    Index = ObjectIndex;
    memset(&in, 0, 0x40);
    in.TransportFlags = 0x50;
    in.ConnectionHandle = mediusObjectLocals.ConnInfo;
    in.TargetClient = -1;
    in.max_id = 0x100;
    in.MessageType = 0xA;
    in.MessageLength = 2;
    in.MessageData = (unsigned char *)&Index;
    NetISendMessage(&in, &out, 0);
    return 0;
}

int MEDIUS_OBJL_SECTION(NetIFreeObject) NetIFreeObject(int ObjectIndex)
{
    NetConnInfo *conn = mediusObjectLocals.ConnInfo;
    NetTypeObjectInfo *obj;
    if (!conn) return 8;
    obj = NetIGetObject(ObjectIndex);
    if (!obj) return 8;
    if (obj->CreatorClientIndex == conn->MyClientIndex) {
        NetFreeLocalObject(ObjectIndex);
        return 0;
    }
    if (obj->OwnerClientIndex == conn->MyClientIndex) {
        RemoveFromObjectUpdateList(ObjectIndex);
    }
    NetFreeRemoteObject(ObjectIndex);
    return 0;
}

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/dme_object/src/DmeObjectLocal", LocalObjectName2Index);

int MEDIUS_OBJL_SECTION(FindFreeLocalObject) FindFreeLocalObject(void)
{
    NetConnInfo *conn = mediusObjectLocals.ConnInfo;
    NetTypeClient *client;
    NetTypeObjectInfo *obj;
    int i, idx;
    if (!conn) return -1;
    client = NetIGetClient(conn, conn->MyClientIndex);
    if (!client) return -1;
    for (i = 0; i < client->NetObjectBufferCount; ) {
        idx = i + client->NetObjectBufferStart;
        i++;
        obj = NetIGetObject(idx);
        if (obj && obj->Status != 2) return idx;
    }
    return -1;
}

int MEDIUS_OBJL_SECTION(NetIFreeAllObjects) NetIFreeAllObjects(void)
{
    unsigned int i;
    for (i = 0; i < gObjectInterfacePtr->MaxObjects; i++) {
        if (mediusObjectLocals.Objects[i] == 0) continue;
        NetFreeRemoteObject(i);
    }
    return 0;
}

int MEDIUS_OBJL_SECTION(NetIJoin) NetIJoin(NetJoinInParams *pInParams, NetJoinOutParams *pOutParams)
{
    int result;
    if (!pOutParams) return 0x17;
    pOutParams->ErrorCode = 0x1E;
    pOutParams->bIsSet = 1;
    if (!pInParams) {
        pOutParams->ErrorCode = 0x17;
        return 0x17;
    }
    if (!pInParams->bDefaultSet) {
        pOutParams->ErrorCode = 0x26;
        return 0x26;
    }
    result = NetJoin2(pInParams);
    pOutParams->ErrorCode = result;
    return result;
}

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/dme_object/src/DmeObjectLocal", NetJoin2);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/dme_object/src/DmeObjectLocal", NetIRequestCreateRemoteNamedObject);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/dme_object/src/DmeObjectLocal", NetICreateObject);

int MEDIUS_OBJL_SECTION(NetIOpenDataStream) NetIOpenDataStream(int *pChannel, int Size, int Target, int Type, int bHasBuffer, int Field8, int Field1, int Field24, int Extra)
{
    NetConnInfo *conn;
    NetTypeClient *client;
    NetTypeDataStream *ds;
    unsigned int i;
    int idx;
    unsigned char *buf;

    if (!pChannel) return 0x17;
    *pChannel = -1;
    if (Size < 0) return 0x17;
    if (Target < 0) return 0x17;
    conn = mediusObjectLocals.ConnInfo;
    if (!conn) return 0xF;
    if ((unsigned int)Type >= mediusObjectLocals.nDataStreamTypes) return 0x17;
    if (conn->MyClientIndex == 0x100) return 0x15;
    client = NetIGetClient(conn, conn->MyClientIndex);
    if (!client) return 0x15;
    if (!client->NetDataStreamCount) return 0x14;
    for (i = 0; i < client->NetDataStreamCount; ) {
        idx = i + client->NetDataStreamStart;
        i++;
        ds = NetGetStreamChannel(idx);
        if (!ds) return 0x14;
        if (ds->Status != 2) {
            buf = DMEmalloc(Size);
            ds->pBuffer = buf;
            if (!buf) {
                ds->Status = 0;
                return 0x16;
            }
            if (rt_circ_buf_create(&ds->CircBuf, Size, buf)) {
                DmeFree(&ds->pBuffer);
                return 0x14;
            }
            ds->Status = 2;
            ds->Field24 = Field24;
            ds->OwnerClientIndex = conn->MyClientIndex;
            ds->Field20 = Target;
            ds->Type = Type;
            ds->bHasBuffer = bHasBuffer;
            ds->Field26 = Extra;
            ds->Field14 = (int)ds->pBuffer + Size;
            ds->Field18 = (int)ds->pBuffer;
            ds->Field1 = Field1;
            ds->Field8 = Field8;
            ds->BufferComplete = 0;
            ds->Field28 = 0;
            ds->Field1C = 0;
            if (Field8 == -1) ds->bFlag5 = 1;
            else ds->bFlag5 = 0;
            *pChannel = idx;
            return 0;
        }
    }
    return 0x14;
}

int MEDIUS_OBJL_SECTION(NetIEndDataStream) NetIEndDataStream(int Channel)
{
    NetConnInfo *conn;
    NetTypeDataStream *ds;
    if ((unsigned int)Channel >= gObjectInterfacePtr->MaxDataStreams) return 0x17;
    conn = mediusObjectLocals.ConnInfo;
    if (!conn) return 9;
    ds = NetIGetDataStream(Channel);
    if (!ds) return 9;
    if (ds->OwnerClientIndex != conn->MyClientIndex) return 9;
    ds->BufferComplete = 1;
    return 0;
}

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/dme_object/src/DmeObjectLocal", NetIRequestObjectPrivateOwnership);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/dme_object/src/DmeObjectLocal", NetIReleaseObjectPrivateOwnership);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/dme_object/src/DmeObjectLocal", CheckFieldsForUpdate);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/dme_object/src/DmeObjectLocal", SendGroupedFieldUpdate);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/dme_object/src/DmeObjectLocal", NetISendObjectFullUpdate);

int MEDIUS_OBJL_SECTION(NetIAddToDataStream) NetIAddToDataStream(unsigned int Channel, unsigned char *pData, int nBytes)
{
    int BytesFree = 0;
    NetTypeDataStream *ds;
    int result;
    if (Channel >= gObjectInterfacePtr->MaxDataStreams) return 0x17;
    if (!pData) return 0x17;
    if (nBytes <= 0) return 0x17;
    result = NetIDataStreamBytesFree((unsigned int *)&BytesFree, Channel);
    if (result) return result;
    if (BytesFree < nBytes) return 0x1F;
    ds = NetGetStreamChannel(Channel);
    if (!ds) return 0x17;
    if (!mediusObjectLocals.ConnInfo) return 8;
    if (mediusObjectLocals.ConnInfo->MyClientIndex != ds->OwnerClientIndex) return 9;
    if (rt_circ_buf_store(&ds->CircBuf, pData, nBytes)) return 0x1F;
    rt_circ_buf_normalize(&ds->CircBuf, 1);
    memcpy(ds->pBuffer, ds->CircBuf.pBuf, ds->CircBuf.nSize);
    return 0;
}

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/dme_object/src/DmeObjectLocal", ElementErrorExceedsThreshold);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/dme_object/src/DmeObjectLocal", GlobalFieldErrorExceedsThreshold);

int MEDIUS_OBJL_SECTION(NetGetDataStreamPacket) NetGetDataStreamPacket(unsigned char *pOut, int Channel, int Size)
{
    DataStreamPacketHeader hdr;
    unsigned char *start = 0;
    unsigned int wrapped = 0;
    NetTypeDataStream *ds;
    int base;
    int o14;
    int o18;
    if (!pOut) return 0;
    if (Size < 1) return 0;
    ds = NetGetStreamChannel(Channel);
    if (!ds) return 0;
    hdr.Channel = Channel;
    hdr.b5 = ds->bFlag5;
    hdr.b3 = ds->Type;
    hdr.b1 = ds->Field1;
    hdr.b2 = ds->bHasBuffer;
    hdr.Size = Size;
    base = (int)ds->pBuffer;
    o14 = ds->Field14;
    o18 = ds->Field18;
    hdr.Off14 = o14 - base;
    hdr.Off18 = o18 - base;
    memcpy(pOut, &hdr, 0xC);
    if (rt_circ_buf_is_wrapped(&ds->CircBuf, &wrapped)) return 0;
    if (wrapped) {
        if (rt_circ_buf_normalize(&ds->CircBuf, 1)) return 0;
        memcpy(ds->pBuffer, ds->CircBuf.pBuf, ds->CircBuf.nSize);
    }
    if (rt_circ_buf_get_start_used_ptr(&ds->CircBuf, &start)) return 0;
    memcpy(pOut + 0xC, start, Size);
    return Size + 0xC;
}

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/dme_object/src/DmeObjectLocal", SendCloseDataStream);

int MEDIUS_OBJL_SECTION(NetIDataStreamBytesFree) NetIDataStreamBytesFree(unsigned int *pBytesFree, int Channel)
{
    unsigned int nAvail = 0;
    NetTypeDataStream *ds;
    int result;

    if (!pBytesFree) return 0x17;
    *pBytesFree = 0;
    ds = NetGetStreamChannel(Channel);
    if (!ds) return 0x17;
    if (ds->Status != 2) return 9;
    if (ds->BufferComplete) return 9;
    if (&ds->CircBuf == 0) return 9;
    if (rt_circ_buf_get_avail(&ds->CircBuf, &nAvail) == 0) {
        *pBytesFree = nAvail;
        return 0;
    }
    return 9;
}

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/dme_object/src/DmeObjectLocal", SendClientDataStreams);

int MEDIUS_OBJL_SECTION(NetISendFieldUpdates) NetISendFieldUpdates(int ObjectIndex)
{
    return SendGroupedFieldUpdate(NetIGetObject(ObjectIndex), 0, 0);
}

void MEDIUS_OBJL_SECTION(SendClientNetObjectUpdates) SendClientNetObjectUpdates(void)
{
    NetConnInfo *conn;
    int me;
    int k;
    NetTypeObjectInfo *obj;
    NetTypeClient *c;
    conn = mediusObjectLocals.ConnInfo;
    if (!conn) return;
    me = conn->MyClientIndex;
    if ((unsigned int)me >= 0x100) return;
    for (obj = mediusObjectLocals.UpdateList; obj; obj = obj->next) {
        if (obj->LastFullUpdate == 0) {
            NetISendObjectFullUpdate(-1, obj, 1);
            continue;
        }
        if (obj->FullUpdateInterval != 0 && obj->LastFullUpdate + obj->FullUpdateInterval < (unsigned int)gDmeGlobals->Time) {
            NetISendObjectFullUpdate(-1, obj, 0);
            continue;
        }
        for (k = 0; k < conn->MaxClients; k++) {
            c = NetIGetClient(conn, k);
            if (c && k != me && obj->pClientUpdate[k] == 0 && c->Time != 0) {
                NetISendObjectFullUpdate(k, obj, 1);
            }
        }
        SendGroupedFieldUpdate(obj, 0, 0);
    }
}

int MEDIUS_OBJL_SECTION(NetSetSessionMasterClientIndex) NetSetSessionMasterClientIndex(NetConnInfo *pConnInfo, int idx)
{
    int result = 0x17;
    if (pConnInfo) {
        pConnInfo->SessionMasterClientIndex = idx;
        result = 0;
    }
    return result;
}

int MEDIUS_OBJL_SECTION(NetCompleteJoin) NetCompleteJoin(void)
{
    NetConnInfo *conn = mediusObjectLocals.ConnInfo;
    int i = 0;
    NetTypeClientInfo *ci;
    NetTypeClientInfo *my;
    int r;
    int data[2];

    if (!conn) return 0;
    {
        if (gObjectInterfacePtr->bJoined == 0) {
            my = conn->pMyClientInfo;
            if (!my) return 8;
            if ((unsigned int)(my->ClientStatus - 4) >= 2) return 0;
            for (; i < 0x100; i++) {
                if (i != conn->MyClientIndex) {
                    ci = NetGetClientInfo(conn, i);
                    if (ci && ci->bConnected == 1) {
                        if (ci->ClientStatus == 0) return 0;
                    }
                }
            }
            r = NetISendMyClientUpdate(conn, -1);
            if (r) return r;
            gObjectInterfacePtr->bJoined = 1;
            if (mediusObjectLocals.pfJoinCallback) {
                data[0] = 0;
                data[1] = (int)mediusObjectLocals.pJoinCallbackData;
                mediusObjectLocals.pfJoinCallback(data);
                mediusObjectLocals.pfJoinCallback = 0;
                mediusObjectLocals.pJoinCallbackData = 0;
            }
        }
    }
    return 0;
}

int MEDIUS_OBJL_SECTION(NetFreeAllDataStreams) NetFreeAllDataStreams(void)
{
    unsigned int i;

    if (!mediusObjectLocals.DataStreams) return 0;
    for (i = 0; i < gObjectInterfacePtr->MaxDataStreams; i++) {
        if (mediusObjectLocals.DataStreams[i].pBuffer) {
            DmeFree(&mediusObjectLocals.DataStreams[i].pBuffer);
        }
        if (&mediusObjectLocals.DataStreams[i].CircBuf != 0) {
            rt_circ_buf_destroy(&mediusObjectLocals.DataStreams[i].CircBuf);
        }
    }
    return 0;
}

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/dme_object/src/DmeObjectLocal", NetILeave);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/dme_object/src/DmeObjectLocal", MyClientJoins);

void MEDIUS_OBJL_SECTION(NetClientJoins) NetClientJoins(void *pConnInfo, unsigned int ClientIndex)
{
    NetTypeClient *client;
    NetTypeObjectInfo *obj;
    NetTypeClientJoinData data;
    if (ClientIndex >= 0x100) return;
    if (!pConnInfo) return;
    client = NetIGetClient(pConnInfo, ClientIndex);
    if (!client) client = NetCreateClient(pConnInfo, ClientIndex);
    if (!NetGetClientInfo(pConnInfo, ClientIndex)) return;
    client->Time = gDmeGlobals->Time;
    ReserveNetObjectsAndDataStreamsForClient(client);
    for (obj = mediusObjectLocals.UpdateList; obj; obj = obj->next) {
        obj->pClientUpdate[ClientIndex] = 0;
    }
    if (gObjectInterfacePtr->pfClientJoinCallback) {
        data.Type = 0;
        data.pUserData = gObjectInterfacePtr->pClientJoinCallbackData;
        data.pConnInfo = pConnInfo;
        data.ClientIndex = ClientIndex;
        gObjectInterfacePtr->pfClientJoinCallback(&data);
    }
    NetISendMyClientUpdate(pConnInfo, ClientIndex);
}

void MEDIUS_OBJL_SECTION(ReserveNetObjectsAndDataStreamsForClient) ReserveNetObjectsAndDataStreamsForClient(NetTypeClient *ThisClient)
{
    unsigned int i;
    NetTypeDataStream *ds;
    if (ThisClient && ThisClient->NetDataStreamStart < gObjectInterfacePtr->MaxDataStreams) {
        for (i = 0; i < ThisClient->NetDataStreamCount; i++) {
            ds = NetIGetDataStream(i + ThisClient->NetDataStreamStart);
            if (ds) ds->Status = 1;
        }
    }
}

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/dme_object/src/DmeObjectLocal", DmeObjectResolveInterface);

int MEDIUS_OBJL_SECTION(NetISetMyClientObject) NetISetMyClientObject(int ObjectIndex)
{
    NetConnInfo *conn = mediusObjectLocals.ConnInfo;
    NetTypeClient *client;
    NetTypeObjectInfo *obj;
    if (!conn) return 8;
    client = NetIGetClient(conn, conn->MyClientIndex);
    if (!client) return 0x15;
    obj = NetIGetObject(ObjectIndex);
    if (!obj) return 0x1E;
    if (obj->OwnerClientIndex != conn->MyClientIndex) return 8;
    client->ClientObjectIndex = ObjectIndex;
    NetISendMyClientUpdate(conn, -1);
    return 0;
}

void MEDIUS_OBJL_SECTION(NetClientLeaves) NetClientLeaves(NetConnInfo *pConnInfo, int ClientIndex)
{
    int cur;
    int next = 0x100;
    NetTypeClientInfo *ci;
    NetTypeClient *c;
    NetTypeObjectInfo *obj;
    NetTypeDataStream *ds;
    NetTypeClientJoinData jd;
    NetTypeOwnershipData e;
    int i;
    unsigned int j;

    if (!pConnInfo) return;
    if (pConnInfo != mediusObjectLocals.ConnInfo) return;
    ci = NetGetClientInfo(pConnInfo, ClientIndex);
    if (!ci) return;
    ci->Field14 = 0;
    ci->Field10 = 0;
    ci->ClientStatus = 2;
    c = NetIGetClient(pConnInfo, ClientIndex);
    if (!c) return;
    NetIGetSessionMasterClientIndex(&cur, pConnInfo);
    next = cur;
    if (ClientIndex == cur) {
        if (NetFindNextSessionMaster(pConnInfo, ClientIndex, &next)) return;
        if (next == 0x100) return;
    }
    if (gObjectInterfacePtr->pfClientJoinCallback) {
        jd.Type = 1;
        jd.pUserData = gObjectInterfacePtr->pClientJoinCallbackData;
        jd.pConnInfo = pConnInfo;
        jd.ClientIndex = ClientIndex;
        gObjectInterfacePtr->pfClientJoinCallback(&jd);
    }
    for (i = 0; i < mediusObjectLocals.nObjects; i++) {
        obj = NetIGetObject(i);
        if (obj && obj->Status == 2) {
            obj->pClientUpdate[ClientIndex] = 0;
            if (obj->CreatorClientIndex == ClientIndex) {
                if ((unsigned char)(obj->LifespanType - 3) < 2) {
                    NetIGetSessionMasterClientIndex(&obj->CreatorClientIndex, pConnInfo);
                    if (pConnInfo->MyClientIndex == obj->CreatorClientIndex) AddToObjectUpdateList(i);
                    if (obj->OwnerClientIndex == ClientIndex) {
                        obj->OwnerClientIndex = -1;
                        if (!pConnInfo->pfCallback) {
                            RemoteObjectUpdate(obj->OwnerClientIndex, i, -2);
                        } else {
                            memset(&e, 0, 0x14);
                            e.ClientIndex = obj->OwnerClientIndex;
                            e.pUserData = pConnInfo->pCallbackData;
                            e.pConnInfo = pConnInfo;
                            e.ObjectIndex = i;
                            e.Status = 4;
                            pConnInfo->pfCallback(&e);
                        }
                    }
                } else {
                    NetFreeRemoteObject(i);
                }
            } else if (obj->OwnerClientIndex == ClientIndex) {
                obj->OwnerClientIndex = -1;
                if (pConnInfo->MyClientIndex == obj->CreatorClientIndex) AddToObjectUpdateList(i);
                if (!pConnInfo->pfCallback) {
                    RemoteObjectUpdate(obj->OwnerClientIndex, i, -2);
                } else {
                    memset(&e, 0, 0x14);
                    e.ClientIndex = obj->OwnerClientIndex;
                    e.pUserData = pConnInfo->pCallbackData;
                    e.pConnInfo = pConnInfo;
                    e.ObjectIndex = i;
                    e.Status = 4;
                    pConnInfo->pfCallback(&e);
                }
            }
        }
    }
    if (c->NetDataStreamStart < gObjectInterfacePtr->MaxDataStreams) {
        for (j = 0; j < c->NetDataStreamCount; j++) {
            ds = NetIGetDataStream(j + c->NetDataStreamStart);
            if (ds) {
                if (ds->Status == 2 && ds->bHasBuffer) DmeFree(&ds->pBuffer);
                ds->Status = 0;
            }
        }
    }
    NetFreeClient(pConnInfo, ClientIndex);
}

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/dme_object/src/DmeObjectLocal", NetFindNextSessionMaster);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/dme_object/src/DmeObjectLocal", CreateGlobalObjectInfo);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/dme_object/src/DmeObjectLocal", DestroyGlobalObjectInfo);
