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
    void (*pfCallback)(struct NetTypeOwnershipData_ *);
    void *pCallbackData;
    /* 0x480 */ int (*pfRequestCallback)(void *);
    /* 0x484 */ void *pRequestCallbackData;
} NetConnInfo;
typedef struct {
    char pad0[4];
    int Size;
    int Count;
    char padC[4];
    unsigned int Interval;
    int bUpdate;
    char pad18[4];
    unsigned char Bits;
} CffField;
typedef struct {
    char pad0[4];
    int nFields;
    char pad8[0x20];
    CffField **Fields;
    int *Offsets;
} CffStruct;
typedef struct {
    unsigned char StructureIndex;
    char pad1[0x1B];
    char *pData;
    char *pOld;
    int Mask24;
    int Mask28;
    char pad2C[0x10];
    unsigned int *pTimes;
} NetTypeObjectData;
typedef struct {
    char pad0[0x20];
    int Count;
    int Size;
} CffMask;
typedef struct {
    char pad0[0xF8];
    /* 0x0F8 */ unsigned int MaxStructures;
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
    /* 0x134 */ int Field134;
    /* 0x138 */ NetConnInfo *ConnInfo;
    /* 0x13C */ int State; /* 0x140 */ void (*pfJoinCallback)(int *); /* 0x144 */ void *pJoinCallbackData;
    /* 0x148 */ void (*pfClientJoinCallback)(NetTypeClientJoinData *);
    /* 0x14C */ void *pClientJoinCallbackData;
    /* 0x150 */ void (*pfSMCallback)(void *); /* 0x154 */ void *pSMCallbackData;
    /* 0x158 */ void (**CreationCallbacks)(int, int);
    /* 0x15C */ void (**UpdateCallbacks)(int, int, int);
    /* 0x160 */ void (**DeletionCallbacks)(int, int);
    char pad164[0x8];
    /* 0x16C */ CffStruct *Structures;
    char pad170[0x8]; /* 0x178 */ void **DataStreamCallbacks2;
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
int SendGroupedFieldUpdate(NetTypeObjectInfo *obj, unsigned char flags, unsigned char bForce);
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

int MEDIUS_OBJL_SECTION(AddToObjectUpdateList) AddToObjectUpdateList(int ObjectIndex)
{
    NetTypeObjectInfo *obj = NetIGetObject(ObjectIndex);
    NetTypeObjectInfo *cur;
    MediusObjectLocals *g;

    if (obj) {
        g = gObjectInterfacePtr;
        cur = g->UpdateList;
        if (!cur) {
            g->UpdateList = obj;
            obj->next = 0;
            cur = g->UpdateList;
        }
        __asm__(""); // fake match: scheduling
        for (; cur; cur = cur->next) {
            if (obj == cur) return 0;
            if (!cur->next) {
                cur->next = obj;
                obj->next = 0;
                return 0;
            }
        }
    }
    return 0;
}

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

NetTypeDataStream *MEDIUS_OBJL_SECTION(NetIGetDataStream) NetIGetDataStream(int Channel)
{
    NetTypeDataStream *ds;

    ds = NetGetStreamChannel(Channel);
    gObjectInterfacePtr = gObjectInterfacePtr;
    return ds;
}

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

int MEDIUS_OBJL_SECTION(LocalObjectName2Index) LocalObjectName2Index(char *Name, void *pConnInfo, int ClientIndex)
{
    NetTypeClient *c;
    NetTypeObjectInfo *obj;
    int idx;
    int i;

    if (Name) {
        c = NetIGetClient(pConnInfo, ClientIndex);
        if (c) {
            for (i = 0; i < c->NetObjectBufferCount; i++) {
                idx = i + c->NetObjectBufferStart;
                obj = NetIGetObject(idx);
                if (obj && obj->Status == 2 && !strcmp(obj->Name, Name)) return idx;
            }
        }
    }
    return -1;
}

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

typedef struct {
    /* 0x00 */ int bDefaultSet;
    /* 0x04 */ NetConnInfo *pConnInfo;
    /* 0x08 */ char Name[0xC];
    /* 0x14 */ unsigned int NumObjects;
    /* 0x18 */ unsigned int NumDataStreams;
    /* 0x1C */ void (*State)();
    /* 0x20 */ void (*pfJoinCallback)(int *);
    /* 0x24 */ void *pJoinCallbackData;
    /* 0x28 */ void (*pfClientJoinCallback)(NetTypeClientJoinData *);
    /* 0x2C */ void *pClientJoinCallbackData;
    /* 0x30 */ void (*pfSMCallback)(void *);
    /* 0x34 */ void *pSMCallbackData;
    /* 0x38 */ void (*pfOwnershipCallback)(struct NetTypeOwnershipData_ *);
    /* 0x3C */ void *pOwnershipCallbackData;
    /* 0x40 */ int (*pfRequestCallback)(void *);
    /* 0x44 */ void *pRequestCallbackData;
} Nj2In;
typedef struct {
    NetTypeClientInfo *ppClientInfo[256];
    NetTypeClientInfo *pMyClientInfo;
    int MyClientIndex;
    char pad408[0x454 - 0x408];
    /* 0x454 */ int ConnectStatus;
    char pad458[0x468 - 0x458];
    /* 0x468 */ int ConnectionType;
} Nj2Conn;
typedef struct {
    int Time;
    unsigned int ClientObjectIndex;
    int NetObjectBufferStart;
    int NetObjectBufferCount;
    unsigned int NetDataStreamStart;
    unsigned int NetDataStreamCount;
    char Name[0xC];
} Nj2Client;
extern int NetClientIndexToClientIndexPacket(int);
typedef enum { NJ2_CS0, NJ2_CS1 } Nj2ClientStatus;
extern void NetGenerateClientList(NetConnInfo *, int *);
extern int NetBitMaskIsSet(void *, int, int *);
extern void NetISetMyClientReceiveBroadcast(NetConnInfo *, int);
int MyClientJoins(void *pConnInfo, int ClientIndex);
extern char *strncpy(char *, const char *, unsigned int);
int MEDIUS_OBJL_SECTION(NetJoin2) NetJoin2(NetJoinInParams *pInParams)
{
    Nj2In *p = (Nj2In *)pInParams;
    NetConnInfo *conn;
    Nj2Client *c;
    NetTypeClientInfo *ci;
    unsigned char msg[16];
    NetSendMessageInParams in;
    NetSendMessageOutParams out;
    int me;
    int i;
    int cnt;
    int set;
    int r;
    void (*cb)(int *);

    if (!p) return 0x17;
    if (!p->bDefaultSet) return 0x26;
    conn = p->pConnInfo;
    if (!conn) return 0x17;
    if (p->NumObjects >= 0x100) return 0x17;
    if (p->NumDataStreams >= 0x100) return 0x17;
    cb = p->pfJoinCallback;
    if (!cb) return 0x17;
    if (mediusObjectLocals.ConnInfo) return 0x10;
    if (((Nj2Conn *)conn)->ConnectionType == 4) return 0xF;
    if (((Nj2Conn *)conn)->ConnectStatus != 1) return 0x17;
    mediusObjectLocals.pJoinCallbackData = p->pJoinCallbackData;
    gObjectInterfacePtr->pfClientJoinCallback = p->pfClientJoinCallback;
    gObjectInterfacePtr->pClientJoinCallbackData = p->pClientJoinCallbackData;
    gObjectInterfacePtr->pfSMCallback = p->pfSMCallback;
    gObjectInterfacePtr->pSMCallbackData = p->pSMCallbackData;
    conn->pfCallback = p->pfOwnershipCallback;
    conn->pCallbackData = p->pOwnershipCallbackData;
    conn->pfRequestCallback = p->pfRequestCallback;
    conn->pRequestCallbackData = p->pRequestCallbackData;
    gObjectInterfacePtr->State = (int)p->State;
    gObjectInterfacePtr->nObjects = 0;
    gObjectInterfacePtr->ConnInfo = conn;
    gObjectInterfacePtr->Field134 = 0;
    mediusObjectLocals.pfJoinCallback = cb;
    InitObjectUpdateList();
    c = (Nj2Client *)NetCreateClient(conn, conn->MyClientIndex);
    if (!c) return 0x16;
    me = conn->MyClientIndex;
    if (me == 0x100) return 8;
    ci = conn->pMyClientInfo;
    if (!ci) return 0x17;
    *(Nj2ClientStatus *)&ci->ClientStatus = 3;
    for (i = 0; i < conn->MaxClients; i++) {
        ci = NetGetClientInfo(conn, i);
        if (ci && ci->bConnected && i != me) ci->ClientStatus = 0;
    }
    c->NetObjectBufferStart = gObjectInterfacePtr->MaxObjects;
    c->NetObjectBufferCount = (unsigned short)p->NumObjects;
    c->NetDataStreamStart = gObjectInterfacePtr->MaxDataStreams;
    c->NetDataStreamCount = (unsigned short)p->NumDataStreams;
    strncpy(c->Name, p->Name, 0xB);
    c->Name[0xB] = 0;
    ci = conn->pMyClientInfo;
    if (!ci) return 0x17;
    ci->Field10 = p->NumObjects;
    ci->Field14 = p->NumDataStreams;
    msg[0] = 3;
    msg[1] = NetClientIndexToClientIndexPacket(conn->MyClientIndex);
    msg[2] = p->NumObjects;
    msg[3] = p->NumDataStreams;
    memset(&in, 0, 0x40);
    in.TransportFlags = 0x50;
    in.ConnectionHandle = conn;
    NetGenerateClientList(conn, &in.TargetClient);
    in.MessageType = 0x15;
    in.MessageLength = 4;
    in.MessageData = msg;
    cnt = 0;
    for (i = 0; i < in.max_id; i++) {
        NetBitMaskIsSet(in.pad10, i, &set);
        if (set) cnt++;
    }
    if (cnt) NetISendMessage(&in, &out, 0);
    ci = conn->pMyClientInfo;
    if (!ci) return 0x17;
    if (cnt | conn->Field45C) goto out0;
    ci->ClientStatus = 5;
    ci->SMMigrateOrder = 1;
    r = NetSetSessionMasterClientIndex(conn, me);
    if (r) return r;
    c->NetObjectBufferStart = 0;
    c->NetDataStreamStart = 0;
    gObjectInterfacePtr->bAccepted = 1;
    NetISetMyClientReceiveBroadcast(conn, 1);
    MyClientJoins(conn, me);
out0:
    return 0;
}

typedef struct { int pad0; int size4; int count8; } NCRElem;
typedef struct {
    int pad0;
    int count;
    char pad8[0x20];
    NCRElem **elems;
    int *offsets;
} NCREntry;
typedef struct {
    unsigned char b0, b1, b2, b3, b4;
    char pad5;
    unsigned short h6;
    unsigned short h8;
    unsigned short padA;
    int wC;
    int w10;
    char name[0x10];
} NCRPkt;
extern unsigned char D_NCRBuf[] __asm__("mediusClientTable");
extern int NetClientIndexToClientIndexPacket(int);
extern char *strcpy(char *, const char *);

int MEDIUS_OBJL_SECTION(NetIRequestCreateRemoteNamedObject) NetIRequestCreateRemoteNamedObject(int *pOut, int unused, int a2, int a3, int a4, int a5, int a6, unsigned char *data, char *name, unsigned int StructIdx, unsigned int ClientIdx)
{
    NCRPkt msg;
    char buf[0x200];
    NetSendMessageInParams in;
    NetSendMessageOutParams out;
    NCREntry *entry;
    int idx;
    int len;
    int i;
    int max;

    if (!pOut) return 0x17;
    if (!data) return 0x17;
    if (!name) return 0x17;
    if (StructIdx >= *(unsigned int *)((char *)gObjectInterfacePtr + 0xF8)) return 0x17;
    if (ClientIdx >= 0x100) return 0x17;
    if (!mediusObjectLocals.ConnInfo) return 0x17;
    idx = LocalObjectName2Index(name, mediusObjectLocals.ConnInfo, ClientIdx);
    *pOut = idx;
    if (idx != -1) return 0;
    entry = *(NCREntry **)((char *)&mediusObjectLocals + 0x16C) + StructIdx;
    strcpy(msg.name, name);
    msg.h6 = idx;
    msg.b0 = NetClientIndexToClientIndexPacket(ClientIdx);
    msg.b1 = StructIdx;
    msg.b2 = a4;
    msg.b4 = a2;
    msg.b3 = a6;
    msg.h8 = 0;
    msg.wC = gDmeGlobals->Time + a3;
    msg.w10 = a5;
    memcpy(D_NCRBuf + 8, &msg, 0x24);
    len = 0x24;
    for (i = 0; i < entry->count; i++) {
        NCRElem *e = entry->elems[i];
        int n = e->size4 * e->count8;
        memcpy(D_NCRBuf + 8 + len, data + entry->offsets[i], n);
        len += n;
    }
    memset(&in, 0, 0x40);
    in.TransportFlags = 0x50;
    in.TargetClient = ClientIdx;
    in.MessageData = D_NCRBuf + 8;
    in.ConnectionHandle = mediusObjectLocals.ConnInfo;
    max = mediusObjectLocals.ConnInfo->MaxClients;
    in.MessageType = 4;
    in.max_id = max;
    in.MessageLength = len;
    NetISendMessage(&in, &out, 0);
    return 0;
}

typedef struct {
    unsigned int Index;
    int Status;
    unsigned char StructureIndex;
    unsigned char FilterType;
    unsigned char LifespanType;
    unsigned char LatencyCritical;
    int OwnerClientIndex;
    int CreatorClientIndex;
    char Name[16];
    void *p24;
    void *p28;
    char pad2C[8];
    int ObjTime;
    unsigned int FullUpdateInterval;
    unsigned int LastFullUpdate;
    void *p40;
    unsigned int *p44;
    char pad48[8];
} NCOObj;
typedef struct { unsigned int size; unsigned int nClients; char pad[0x28]; } NCOStruct;
extern char *strncpy(char *, const char *, unsigned int);
int MEDIUS_OBJL_SECTION(NetICreateObject) NetICreateObject(int *pIndex, int mode, int a2, int a3, int a4, int a5, int a6, void *data, char *name, unsigned int cls)
{
    NCOObj *obj = 0;
    NetConnInfo *conn;
    NetTypeClient *client;
    NCOStruct *st;
    unsigned int i;
    unsigned int size;
    NCOObj *p;

    if (!pIndex) return 0x17;
    *pIndex = -1;
    if (!name) return 0x17;
    if (cls >= *(unsigned int *)((char *)gObjectInterfacePtr + 0xF8)) return 0x17;
    conn = mediusObjectLocals.ConnInfo;
    if (!conn) return 0x17;
    if (conn->MyClientIndex == 0x100) return 0x15;
    client = NetIGetClient(conn, conn->MyClientIndex);
    if (!client) return 0x15;
    if (client->NetObjectBufferCount <= 0) return 0x13;
    st = (NCOStruct *)(*(char **)((char *)&mediusObjectLocals + 0x16C) + cls * 0x30);
    for (i = client->NetObjectBufferStart; i < client->NetObjectBufferStart + client->NetObjectBufferCount; i++) {
        if (i >= gObjectInterfacePtr->MaxObjects) return 8;
        if (mediusObjectLocals.Objects[i] == 0) {
            size = *(unsigned int *)(*(char **)((char *)&mediusObjectLocals + 0x16C) + cls * 0x30);
            p = DMEmalloc(0x50);
            obj = p;
            if (!p) return 0x16;
            p->Status = 2;
            if (mode == 2) p->OwnerClientIndex = -1; else p->OwnerClientIndex = conn->MyClientIndex;
            p->CreatorClientIndex = conn->MyClientIndex;
            obj->LifespanType = a2;
            obj->LatencyCritical = a6;
            obj->FilterType = a4;
            obj->ObjTime = gDmeGlobals->Time + a3;
            obj->p24 = DMEmalloc(size);
            obj->p28 = DMEmalloc(size);
            obj->p40 = DMEmalloc(conn->MaxClients << 2);
            obj->p44 = DMEmalloc(st->nClients << 2);
            if (!obj->p24 || !obj->p28 || !obj->p40 || !obj->p44) {
                DmeFree(&obj->p24);
                DmeFree(&obj->p28);
                DmeFree(&obj->p40);
                DmeFree(&obj->p44);
                DmeFree(&obj);
                return 0x16;
            }
            strncpy(obj->Name, name, 0xF);
            obj->Name[15] = 0;
            obj->StructureIndex = cls;
            obj->LastFullUpdate = 0;
            obj->FullUpdateInterval = a5;
            if (data) memcpy(obj->p24, data, size);
            if ((unsigned int)mediusObjectLocals.nObjects < i + 1) mediusObjectLocals.nObjects = i + 1;
            obj->Index = i;
            mediusObjectLocals.Objects[i] = (NetTypeObjectInfo *)obj;
            AddToObjectUpdateList(i);
            *pIndex = i;
            return 0;
        }
    }
    return 0x13;
}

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

int GlobalFieldErrorExceedsThreshold(NetTypeObjectData *obj, int a, unsigned char fi);
extern int NetBitMaskSet(void *, int);

unsigned char MEDIUS_OBJL_SECTION(CheckFieldsForUpdate) CheckFieldsForUpdate(NetTypeObjectData *o, int a1, unsigned char bForce, CffMask *m, unsigned char *pFlags, unsigned char *buf, unsigned int *pLen)
{
    unsigned char count = 0;
    CffStruct *st;
    unsigned char i;
    CffField *f;
    char *pNew;
    char *pOld;
    int *pm;
    int sh;

    if (!buf) return 0;
    if (!pLen) return 0;
    if (!o) return 0;
    if (o->StructureIndex >= gObjectInterfacePtr->MaxStructures) return 0;
    st = mediusObjectLocals.Structures + o->StructureIndex;
    if (!st) return 0;
    m->Count = 0;
    m->Size = st->nFields;
    for (i = 0; i < st->nFields; i++) {
        if (*pLen >= 0x1FF) continue;
        f = st->Fields[i];
        if (!f) continue;
        if (i < 0x20) {
            pm = &o->Mask28;
            sh = i;
        } else {
            pm = &o->Mask24;
            sh = i >> 1;
        }
        if ((*pm >> sh) & 1) {
            pNew = o->pData + st->Offsets[i];
            pOld = o->pOld + st->Offsets[i];
        } else {
            if (!f->bUpdate) continue;
            if (!bForce) {
                if (!(o->pTimes[i] + f->Interval < (unsigned int)gDmeGlobals->Time)) continue;
            }
            pNew = o->pData + st->Offsets[i];
            pOld = o->pOld + st->Offsets[i];
            if (!GlobalFieldErrorExceedsThreshold(o, a1, i)) continue;
        }
        if (0x1FE - *pLen < f->Size * f->Count + 1) continue;
        *buf++ = i;
        (*pLen)++;
        memcpy(buf, pNew, f->Size * f->Count);
        buf += f->Size * f->Count;
        *pLen += f->Size * f->Count;
        count++;
        NetBitMaskSet(m, i);
        *pFlags |= f->Bits;
        memcpy(pOld, pNew, f->Size * f->Count);
        o->pTimes[i] = gDmeGlobals->Time;
    }
    return count;
}

typedef struct { unsigned char type, count; unsigned short idx; } GFUHdr;
typedef union { GFUHdr s; int w; } GFUHdrU;
typedef struct { int w[11]; } GFUBlk;
typedef struct {
    int Target;
    char pad4[0x28];
    int ObjectIndex;
    CffMask Mask;
    char pad58[0x58 - 0x30 - sizeof(CffMask)];
    int Flag58;
    void *Arg;
} GFUFilterBuf;
typedef struct { void (*fn)(GFUFilterBuf *, void *); void *arg; } GFUFilterEntry;
extern void NetGenerateJoinedClientList(NetConnInfo *, GFUFilterBuf *);

int MEDIUS_OBJL_SECTION(SendGroupedFieldUpdate) SendGroupedFieldUpdate(NetTypeObjectInfo *obj, unsigned char flags, unsigned char bForce)
{
    GFUHdr hdr;
    NetSendMessageInParams in;
    NetSendMessageOutParams out;
    GFUFilterBuf buf;
    unsigned int len;
    unsigned char *gb;

    len = 0;
    if (!obj) return 0x17;
    memset(&in, 0, 0x40);
    memset(&buf, 0, 0x60);
    len = 4;
    ((GFUHdrU *)&hdr)->w = 0;
    hdr.idx = obj->Index;
    hdr.type = obj->StructureIndex;
    gb = D_NCRBuf + 0x208;
    hdr.count = CheckFieldsForUpdate((NetTypeObjectData *)&obj->StructureIndex, obj->Index, bForce, &buf.Mask, (unsigned char *)&in.TransportFlags, gb + 4, &len);
    *(int *)gb = *(int *)&hdr;
    in.TransportFlags |= flags;
    in.ConnectionHandle = mediusObjectLocals.ConnInfo;
    in.max_id = mediusObjectLocals.ConnInfo->MaxClients;
    in.MessageType = 3;
    in.MessageLength = len;
    in.MessageData = gb;
    *(int *)((char *)obj + 0x30) = 0;
    *(int *)((char *)obj + 0x2C) = 0;
    if (!hdr.count) return 0;
    if (obj->FilterType) {
        NetGenerateJoinedClientList(mediusObjectLocals.ConnInfo, &buf);
        buf.Target = -1;
        buf.ObjectIndex = obj->Index;
        buf.Flag58 = 1;
        (*(GFUFilterEntry **)((char *)&mediusObjectLocals + 0x164))[obj->FilterType].fn(
            &buf, buf.Arg = (*(GFUFilterEntry **)((char *)&mediusObjectLocals + 0x164))[obj->FilterType].arg);
        *(GFUBlk *)&in.TargetClient = *(GFUBlk *)&buf;
    } else {
        in.TargetClient = -1;
    }
    return NetISendMessage(&in, &out, 0);
}
extern int NetBitMaskIsSet(void *, int, int *);

int MEDIUS_OBJL_SECTION(NetISendObjectFullUpdate) NetISendObjectFullUpdate(int ClientIndex, NetTypeObjectInfo *obj, int bSkipFilter)
{
    NCRPkt msg;
    NetSendMessageInParams in;
    NetSendMessageOutParams out;
    GFUFilterBuf buf;
    int isSet;
    NetConnInfo *conn;
    CffStruct *st;
    char *p;
    unsigned char *q;
    int len, n, i, r, j, k;

    if (!obj) return 0x17;
    conn = mediusObjectLocals.ConnInfo;
    if (!conn) return 8;
    if (obj->FilterType && !bSkipFilter) {
        memset(&buf, 0, 0x60);
        NetGenerateJoinedClientList(mediusObjectLocals.ConnInfo, &buf);
        buf.ObjectIndex = obj->Index;
        buf.Target = ClientIndex;
        buf.Flag58 = 0;
        (*(GFUFilterEntry **)((char *)&mediusObjectLocals + 0x164))[obj->FilterType].fn(
            &buf, buf.Arg = (*(GFUFilterEntry **)((char *)&mediusObjectLocals + 0x164))[obj->FilterType].arg);
        *(GFUBlk *)&in.TargetClient = *(GFUBlk *)&buf;
    }
    st = mediusObjectLocals.Structures + obj->StructureIndex;
    if (!st) return 10;
    if (obj->OwnerClientIndex != -1 && obj->OwnerClientIndex != conn->MyClientIndex) return 8;
    msg.b0 = NetClientIndexToClientIndexPacket(obj->CreatorClientIndex);
    msg.h6 = obj->OwnerClientIndex;
    msg.h8 = obj->Index;
    msg.b1 = obj->StructureIndex;
    msg.b2 = obj->FilterType;
    msg.b4 = obj->LifespanType;
    msg.b3 = obj->LatencyCritical;
    msg.wC = *(int *)((char *)obj + 0x34);
    msg.w10 = obj->FullUpdateInterval;
    strcpy(msg.name, obj->Name);
    memcpy(D_NCRBuf + 0x408, &msg, 0x24);
    len = 0x24;
    for (i = 0; i < st->nFields; i++) {
        p = (char *)st->Fields[i];
        if (!p) return 10;
        n = ((CffField *)p)->Size * ((CffField *)p)->Count;
        if (0x1FE - len < n) break;
        p = *(char **)((char *)obj + 0x24) + st->Offsets[i];
        memcpy(D_NCRBuf + 0x408 + len, p, n);
        len += n;
        (*(int **)((char *)obj + 0x44))[i] = gDmeGlobals->Time;
    }
    memset(&in, 0, 0x40);
    in.TransportFlags = 0x50;
    q = D_NCRBuf + 0x408;
    in.ConnectionHandle = conn;
    in.TargetClient = ClientIndex;
    in.max_id = conn->MaxClients;
    in.MessageType = 4;
    in.MessageLength = len;
    in.MessageData = q;
    r = NetISendMessage(&in, &out, 0);
    if (in.TargetClient == -1) {
        for (j = 0; j < conn->MaxClients; j++) obj->pClientUpdate[j] = gDmeGlobals->Time;
        obj->LastFullUpdate = gDmeGlobals->Time;
        memcpy(*(void **)((char *)obj + 0x28), *(void **)((char *)obj + 0x24), *(int *)st);
    } else if (in.TargetClient == 0x100) {
        if (r == 0) {
            for (k = 0; k < in.max_id; k++) {
                isSet = 0;
                NetBitMaskIsSet(in.pad10, k, &isSet);
                if (isSet) obj->pClientUpdate[k] = gDmeGlobals->Time;
            }
        }
    } else {
        if (r == 0) obj->pClientUpdate[ClientIndex] = gDmeGlobals->Time;
    }
    return 0;
}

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

typedef struct {
    int FieldIndex;
    int Unused;
    int a;
    int b;
    char *c;
    char *d;
} GfArgs;
typedef struct {
    char pad0[4];
    int Size;
    int Count;
    char padC[8];
    int Type;
    int Callback;
} NetTypeFieldDesc;
typedef struct {
    char pad0[0x28];
    NetTypeFieldDesc **Fields;
    int *Offsets;
} NetTypeStruct;
extern int ElementErrorExceedsThreshold(NetTypeFieldDesc *, char *, char *);

int MEDIUS_OBJL_SECTION(GlobalFieldErrorExceedsThreshold) GlobalFieldErrorExceedsThreshold(NetTypeObjectData *obj, int a, unsigned char fi)
{
    GfArgs args;
    NetTypeStruct *st;
    NetTypeFieldDesc *fld;
    int off;
    char *p1, *p2;
    int i;
    if (!obj) return 0;
    st = (NetTypeStruct *)(*(char **)((char *)&mediusObjectLocals + 0x16C) + obj->StructureIndex * 0x30);
    if (!st) return 0;
    fld = st->Fields[fi];
    if (!fld) return 0;
    off = st->Offsets[fi];
    p1 = obj->pData + off;
    if (!p1) return 0;
    p2 = obj->pOld + off;
    if (!p2) return 0;
    if (fld->Type == 5) {
        args.FieldIndex = a;
        args.Unused = fi;
        args.c = p1;
        args.d = p2;
        args.a = fld->Size;
        args.b = fld->Count;
        if (fld->Callback) return ((int (*)(void *))fld->Callback)(&args);
        return 0;
    }
    for (i = 0; i < fld->Count; i++) {
        if (ElementErrorExceedsThreshold(fld, p1, p2)) return 1;
        p1 += fld->Size;
        p2 += fld->Size;
    }
    return 0;
}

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

void MEDIUS_OBJL_SECTION(SendCloseDataStream) SendCloseDataStream(int TargetClient, unsigned int Channel)
{
    NetSendMessageInParams in;
    NetSendMessageOutParams out;
    int sm;
    unsigned char ch[1];
    NetTypeDataStream *ds;
    NetConnInfo *conn;

    if (Channel >= gObjectInterfacePtr->MaxObjects) return;
    conn = mediusObjectLocals.ConnInfo;
    if (!conn) return;
    ds = NetIGetDataStream(Channel);
    if (!ds) return;
    if (NetIGetSessionMasterClientIndex(&sm, conn)) return;
    if ((unsigned int)sm >= 0x100) return;
    if (gObjectInterfacePtr->DataStreamCallbacks2[ds->Type]) {
        if (conn->MyClientIndex != sm) {
            if (TargetClient == -1) TargetClient = sm;
        }
    }
    ch[0] = Channel;
    memset(&in, 0, 0x40);
    in.TransportFlags = 0x50;
    in.ConnectionHandle = conn; //@P
    in.TargetClient = TargetClient; //@P
    in.max_id = conn->MaxClients; //@P
    in.MessageType = 5; //@P
    in.MessageLength = 1; //@P
    in.MessageData = ch; //@P
    NetISendMessage(&in, &out, 0);
}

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

int MEDIUS_OBJL_SECTION(NetILeave) NetILeave(NetConnInfo *pConnInfo)
{
    NetSendMessageInParams in;
    NetSendMessageOutParams out;
    unsigned char buf;
    NetTypeClientInfo *my;
    int i;

    if (!pConnInfo) return 0x17;
    if (!mediusObjectLocals.ConnInfo) return 0x10;
    NetISetMyClientReceiveBroadcast(pConnInfo, 0);
    buf = NetClientIndexToClientIndexPacket(pConnInfo->MyClientIndex);
    memset(&in, 0, 0x40);
    in.ConnectionHandle = pConnInfo;
    in.TransportFlags = 0x50;
    in.TargetClient = -1;
    in.max_id = pConnInfo->MaxClients;
    in.MessageType = 0x12;
    in.MessageLength = 1;
    in.MessageData = &buf;
    NetISendMessage(&in, &out, 0);
    NetFreeAllDataStreams();
    NetIFreeAllObjects();
    NetFreeClients(pConnInfo);
    mediusObjectLocals.ConnInfo = 0;
    my = pConnInfo->pMyClientInfo;
    gObjectInterfacePtr->bAccepted = 0;
    gObjectInterfacePtr->bJoined = 0;
    if (!my) return 0x17;
    my->Field10 = 0;
    my->ClientStatus = 2;
    my->Field14 = 0;
    SendMyClientStatus(pConnInfo, -1);
    for (i = 0; i < 4; i++) {
        NetConnInfo *p = NetGetConnInfo(i);
        if (p) {
            NetSetSessionMasterClientIndex(p, 0x100);
            pConnInfo->pfCallback = 0;
            pConnInfo->pCallbackData = 0;
            pConnInfo->pfRequestCallback = 0;
            pConnInfo->pRequestCallbackData = 0;
        }
    }
    InitObjectUpdateList();
    mediusObjectLocals.pJoinCallbackData = 0;
    mediusObjectLocals.pfJoinCallback = 0;
    mediusObjectLocals.nObjects = 0;
    gObjectInterfacePtr->pfClientJoinCallback = 0;
    gObjectInterfacePtr->pClientJoinCallbackData = 0;
    gObjectInterfacePtr->pfSMCallback = 0;
    gObjectInterfacePtr->pSMCallbackData = 0;
    return 0;
}

int MEDIUS_OBJL_SECTION(MyClientJoins) MyClientJoins(void *pConnInfo, int ClientIndex)
{
    NetTypeClient *c = NetIGetClient(pConnInfo, ClientIndex);
    if (!c) {
        c = NetCreateClient(pConnInfo, ClientIndex);
        if (!c) return;
    }
    c->ClientObjectIndex = gObjectInterfacePtr->MaxObjects;
    return ((short (*)(NetTypeClient *))ReserveNetObjectsAndDataStreamsForClient)(c);
}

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

typedef enum { NetCS0, NetCS5 = 5, NetCSMax = 0xFFFFFF } NetClientStatusE;

int MEDIUS_OBJL_SECTION(NetFindNextSessionMaster) NetFindNextSessionMaster(NetConnInfo *conn, int ExcludeClient, int *pNewMaster)
{
    int i;
    unsigned int best = 0xFFFFFFF;
    unsigned int order;
    NetTypeClientInfo *ci;
    int data[3];
    if ((unsigned int)ExcludeClient >= 0x100) return 0x17;
    if (!pNewMaster) return 0x17;
    *pNewMaster = 0x100;
    if (!conn) return 0x17;
    for (i = 0; i < 0x100; i++) {
        if (ExcludeClient == i) continue;
        ci = NetGetClientInfo(conn, i);
        if (ci && ci->ClientStatus == 4) {
            order = ci->SMMigrateOrder;
            if (order != 0 && order < best) {
                *pNewMaster = i;
                best = order;
            }
        }
    }
    if (*pNewMaster != 0x100) {
        ci = NetGetClientInfo(conn, *pNewMaster);
        if (!ci) return 0x17;
        *(NetClientStatusE *)&ci->ClientStatus = NetCS5;
        NetSetSessionMasterClientIndex(conn, *pNewMaster);
        if (gObjectInterfacePtr->pfSMCallback) {
            data[0] = (int)conn;
            data[1] = *pNewMaster;
            data[2] = (int)gObjectInterfacePtr->pSMCallbackData;
            gObjectInterfacePtr->pfSMCallback(data);
        }
        for (i = 0; i < conn->MaxClients; i++) {
            ci = NetGetClientInfo(conn, i);
            if (ci && ci->bConnected && ci->ClientStatus == 3 && *pNewMaster != i) {
                AcceptClientIntoGame(conn, i, ci->Field10, ci->Field14);
            }
        }
    }
    return 0;
}

extern int rt_memory_allocate_init_zero(void *, unsigned long);
extern int NetMapRtError(int);
typedef struct {
    char pad0[0x28];
    void *a28;
    void *a2C;
} CgoiStruct;
typedef struct {
    char pad0[0xF8];
    unsigned int nF8;
    unsigned int nFC;
    unsigned int n100;
    unsigned int n104;
    unsigned int n108;
    char pad10C[0x158 - 0x10C];
    void *p158;
    void *p15C;
    void *p160;
    void *p164;
    void *p168;
    CgoiStruct *p16C;
    void *p170;
    void *p174;
    void *p178;
    void *p17C;
} CgoiView;
#define CGOI ((CgoiView *)gObjectInterfacePtr)
int MEDIUS_OBJL_SECTION(CreateGlobalObjectInfo) CreateGlobalObjectInfo(void)
{
    unsigned int i;
    int err;
    if (CGOI->nF8 && CGOI->nFC) {
        if ((err = NetMapRtError(rt_memory_allocate_init_zero(&CGOI->p158, CGOI->nF8 * 4)))) return err;
        if ((err = NetMapRtError(rt_memory_allocate_init_zero(&CGOI->p15C, CGOI->nF8 * 4)))) return err;
        if ((err = NetMapRtError(rt_memory_allocate_init_zero(&CGOI->p160, CGOI->nF8 * 4)))) return err;
        if ((err = NetMapRtError(rt_memory_allocate_init_zero(&CGOI->p168, CGOI->nF8 * CGOI->nFC * 0x20)))) return err;
        if ((err = NetMapRtError(rt_memory_allocate_init_zero(&CGOI->p16C, CGOI->nF8 * 0x30)))) return err;
        i = 0;
        if (CGOI->nF8) {
            do {
                if ((err = NetMapRtError(rt_memory_allocate_init_zero(&CGOI->p16C[i].a28, CGOI->nFC * 4)))) return err;
                if ((err = NetMapRtError(rt_memory_allocate_init_zero(&CGOI->p16C[i].a2C, CGOI->nFC * 4)))) return err;
            } while (++i < CGOI->nF8);
        }
    }
    if (CGOI->n100) {
        if ((err = NetMapRtError(rt_memory_allocate_init_zero(&CGOI->p17C, CGOI->n100 * 4)))) return err;
    }
    if (CGOI->n104) {
        if ((err = NetMapRtError(rt_memory_allocate_init_zero(&CGOI->p164, CGOI->n104 * 4)))) return err;
    }
    if (CGOI->n108) {
        if ((err = NetMapRtError(rt_memory_allocate_init_zero(&CGOI->p170, CGOI->n108 * 4)))) return err;
        if ((err = NetMapRtError(rt_memory_allocate_init_zero(&CGOI->p174, CGOI->n108 * 4)))) return err;
        if ((err = NetMapRtError(rt_memory_allocate_init_zero(&CGOI->p178, CGOI->n108 * 4)))) return err;
    }
    return 0;
}

extern int rt_memory_free(void **pointer);

typedef struct {
    char pad0[0x28];
    /* 0x28 */ void *Fields;
    /* 0x2C */ void *Offsets;
} DmeStructSlot;

typedef struct {
    char pad0[0xF8];
    /* 0x0F8 */ unsigned int MaxStructures;
    char padFC[0x158 - 0xFC];
    /* 0x158 */ void *CreationCallbacks;
    /* 0x15C */ void *UpdateCallbacks;
    /* 0x160 */ void *DeletionCallbacks;
    /* 0x164 */ void *Field164;
    /* 0x168 */ void *FieldArr;
    /* 0x16C */ void *Structs;
    /* 0x170 */ void *DataStreamCallbacks0;
    /* 0x174 */ void *DataStreamCallbacks1;
    /* 0x178 */ void *DataStreamCallbacks2;
    /* 0x17C */ void *Objects;
} DmeObjectLocalsView;

#define GOI ((DmeObjectLocalsView *)gObjectInterfacePtr)

int MEDIUS_OBJL_SECTION(DestroyGlobalObjectInfo) DestroyGlobalObjectInfo(void)
{
    unsigned int i;

    if (GOI->CreationCallbacks) rt_memory_free(&GOI->CreationCallbacks);
    if (GOI->UpdateCallbacks) rt_memory_free(&GOI->UpdateCallbacks);
    if (GOI->DeletionCallbacks) rt_memory_free(&GOI->DeletionCallbacks);
    if (GOI->FieldArr) rt_memory_free(&GOI->FieldArr);
    if (GOI->Structs) {
        for (i = 0; i < GOI->MaxStructures; i++) {
            if (((DmeStructSlot *)GOI->Structs)[i].Fields) rt_memory_free(&((DmeStructSlot *)GOI->Structs)[i].Fields);
            if (((DmeStructSlot *)GOI->Structs)[i].Offsets) rt_memory_free(&((DmeStructSlot *)GOI->Structs)[i].Offsets);
        }
        rt_memory_free(&GOI->Structs);
    }
    if (GOI->Objects) rt_memory_free(&GOI->Objects);
    if (GOI->Field164) rt_memory_free(&GOI->Field164);
    if (GOI->DataStreamCallbacks0) rt_memory_free(&GOI->DataStreamCallbacks0);
    if (GOI->DataStreamCallbacks1) rt_memory_free(&GOI->DataStreamCallbacks1);
    if (GOI->DataStreamCallbacks2) rt_memory_free(&GOI->DataStreamCallbacks2);
    return 0;
}
