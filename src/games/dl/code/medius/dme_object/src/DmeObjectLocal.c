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

typedef struct NetTypeConnectionInfo NetTypeConnectionInfo;
typedef NetTypeConnectionInfo *HDME;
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
    /* 0x00 */ HDME ConnectionHandle;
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
typedef enum {
    NoThreshold = 0,
    ThresholdEquality = 1,
    ThresholdAbsoluteMagnitude = 2,
    ThresholdRatioMagnitude = 3,
    ThresholdAnchorDelta = 4,
    ThresholdCallback = 5,
    ExtraNetThresholdMethod = 0xFFFFFF
} NetThresholdMethod;
typedef int (*NetTypeErrorThresholdCallback)();
typedef struct {
    /* 0x00 */ unsigned int MinUpdateInterval;
    /* 0x04 */ NetThresholdMethod ErrorThresholdType;
    /* 0x08 */ union {
        /* 0x08 */ float ErrorThresholdMagnitude;
        /* 0x08 */ NetTypeErrorThresholdCallback pfThresholdCallback;
    } ThresholdData;
    /* 0x0C */ char TransportFlags;
} NetTypeBroadcastSchedule;
typedef struct {
    /* 0x00 */ int Offset;
    /* 0x04 */ int ElementSize;
    /* 0x08 */ int ElementCount;
    /* 0x0C */ int Type;
    /* 0x10 */ NetTypeBroadcastSchedule UpdateSchedule;
} NetTypeField;

typedef struct { // 0x44
    /* 0x00 */ unsigned char Status;
    /* 0x01 */ unsigned char CircularBuffer;
    /* 0x02 */ unsigned char RemoteBuffer;
    /* 0x03 */ unsigned char StreamType;
    /* 0x04 */ unsigned char BufferComplete;
    /* 0x05 */ unsigned char SendToAll;
    /* 0x06 */ char pad6[2];
    /* 0x08 */ int TargetClientIndex;
    /* 0x0C */ int OwnerClientIndex;
    /* 0x10 */ void *BufferStart;
    /* 0x14 */ int BufferEnd;
    /* 0x18 */ int ReadPtr;
    /* 0x1C */ int WritePtr;
    /* 0x20 */ int DataRate;
    /* 0x24 */ unsigned short MinPacketSize;
    /* 0x26 */ unsigned short MaxPacketSize;
    /* 0x28 */ int TimeOfLastUpdate;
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
typedef enum {
    NetObjectOwnershipNone = 0,
    NetObjectOwnershipGranted = 1,
    NetObjectOwnershipDenied = 2,
    NetObjectOwnershipNotShared = 3,
    NetObjectOwnershipShared = 4,
    ExtraNetObjectOwnershipType = -1
} NetObjectOwnershipType;
typedef struct {
    /* 0x00 */ HDME ConnectionHandle;
    /* 0x04 */ int ClientIndex;
    /* 0x08 */ int ObjectIndex;
    /* 0x0C */ void *pUserData;
} NetTypeOwnershipRequestData;
typedef struct {
    /* 0x00 */ HDME ConnectionHandle;
    /* 0x04 */ int ClientIndex;
    /* 0x08 */ int ObjectIndex;
    /* 0x0C */ int state;
    /* 0x10 */ void *pUserData;
} NetTypeOwnershipUpdateData;
typedef void (*NetTypeOwnershipUpdateCallback)(NetTypeOwnershipUpdateData *);
typedef int (*NetTypeOwnershipRequestCallback)(NetTypeOwnershipRequestData *);
typedef struct {
    /* 0x0 */ short unsigned int ObjectIndex;
} TypeRequestOwnershipPacket;
typedef struct {
    /* 0x0 */ unsigned char ClientIndex;
    /* 0x2 */ short unsigned int ObjectIndex;
    /* 0x4 */ unsigned char Ownership;
} TypeGrantOwnershipPacket;
typedef struct {
    /* 0x0 */ short unsigned int ObjectIndex;
} TypeReleaseOwnershipPacket;
typedef struct NetTypeConnectionInfo {
    NetTypeClientInfo *ppClientInfo[256];
    NetTypeClientInfo *pMyClientInfo;
    int MyClientIndex;
    int SessionMasterClientIndex;
    char pad40C[0x45C - 0x40C];
    /* 0x45C */ int Field45C;
    int MaxClients;
    char pad464[0x478 - 0x464];
    void (*pfOwnershipUpdateCallback)(NetTypeOwnershipUpdateData *);
    void *pOwnershipUpdateCallbackData;
    /* 0x480 */ int (*pfOwnershipRequestCallback)(NetTypeOwnershipRequestData *);
    /* 0x484 */ void *pOwnershipRequestCallbackData;
} NetTypeConnectionInfo;
typedef NetTypeConnectionInfo NetConnInfo;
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
    /* 0x000 */ void *NetIDataStreamBytesFree;
    /* 0x004 */ void *NetIAddToDataStream;
    /* 0x008 */ void *NetClientLeaves;
    /* 0x00c */ void *MyClientJoins;
    /* 0x010 */ void *NetIEndDataStream;
    /* 0x014 */ void *NetIOpenDataStream;
    /* 0x018 */ void *NetGetMyPersistantObjectCount;
    /* 0x01c */ void *NetILeave;
    /* 0x020 */ void *NetIRegisterDataStream;
    /* 0x024 */ void *NetClientJoins;
    /* 0x028 */ void *NetIGetObject;
    /* 0x02c */ void *NetIJoin;
    /* 0x030 */ void *NetIGetSessionMasterClientIndex;
    /* 0x034 */ void *NetIGetDataStream;
    /* 0x038 */ void *NetFreeRemoteObject;
    /* 0x03c */ void *RemoteObjectUpdate;
    /* 0x040 */ void *GetFreeNetObjectBlock;
    /* 0x044 */ void *NetSetSessionMasterClientIndex;
    /* 0x048 */ void *NetIGetClient;
    /* 0x04c */ void *NetInitializeClients;
    /* 0x050 */ void *NetCreateClient;
    /* 0x054 */ void *NetFreeClient;
    /* 0x058 */ void *NetFreeAllClients;
    /* 0x05c */ void *NetFreeClients;
    /* 0x060 */ void *NetFreeClientPointers;
    /* 0x064 */ void *NetIRegisterObjectStart;
    /* 0x068 */ void *NetIObjectField;
    /* 0x06c */ void *NetIRegisterStructure;
    /* 0x070 */ void *NetIRegisterRemoteObjectCallback;
    /* 0x074 */ void *NetIRegisterObjectFilter;
    /* 0x078 */ void *NetICreateObject;
    /* 0x07c */ void *NetIRequestCreateRemoteNamedObject;
    /* 0x080 */ void *NetISendObjectFullUpdate;
    /* 0x084 */ void *NetISetMyClientObject;
    /* 0x088 */ void *NetIFreeObject;
    /* 0x08c */ void *NetIRequestObjectPrivateOwnership;
    /* 0x090 */ void *NetIReleaseObjectPrivateOwnership;
    /* 0x094 */ void *ElectSessionMaster;
    /* 0x098 */ void *SendClientNetObjectUpdates;
    /* 0x09c */ void *SendClientDataStreams;
    /* 0x0a0 */ void *NetCompleteJoin;
    /* 0x0a4 */ void *NetIFreeAllObjects;
    /* 0x0a8 */ void *AcceptClientIntoGame;
    /* 0x0ac */ void *FieldUpdatePacketHandler;
    /* 0x0b0 */ void *NetObjectFullUpdatePacketHandler;
    /* 0x0b4 */ void *DataStreamEndPacketHandler;
    /* 0x0b8 */ void *AcceptClientPacketHandler;
    /* 0x0bc */ void *DeleteNetObjectPacketHandler;
    /* 0x0c0 */ void *RequestOwnershipPacketHandler;
    /* 0x0c4 */ void *GrantOwnershipPacketHandler;
    /* 0x0c8 */ void *ReleaseOwnershipPacketHandler;
    /* 0x0cc */ void *DataStreamUpdatePacketHandler;
    /* 0x0d0 */ void *ArbitrateJoinPacketHandler;
    /* 0x0d4 */ void *SMMigrateOrderPacketHandler;
    /* 0x0d8 */ void *StreamMediaClientInfoPacketHandler;
    /* 0x0dc */ void *NetISendFieldUpdates;
    /* 0x0e0 */ void *NetISendMyClientUpdate;
    /* 0x0e4 */ void *NetIGetClientStatus;
    /* 0x0e8 */ void *ClientLeavesPacketHandler;
    /* 0x0ec */ void *ClientUpdatePacketHandler;
    /* 0x0f0 */ void *CreateGlobalObjectInfo;
    /* 0x0f4 */ void *DestroyGlobalObjectInfo;
    /* 0x0F8 */ unsigned int MaxStructures;
    /* 0x0FC */ unsigned int MaxFields;
    /* 0x100 */ unsigned int MaxObjects;
    /* 0x104 */ unsigned int MaxObjectFilters;
    /* 0x108 */ unsigned int MaxDataStreamTypes;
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
    /* 0x164 */ NetTypeField *filter;
    /* 0x168 */ NetTypeField *NetFieldList;
    /* 0x16C */ CffStruct *Structures;
    /* 0x170 */ void *gapfDataStreamUpdateCallback;
    /* 0x174 */ void *gapfDataStreamEndCallback;
    /* 0x178 */ void **gapfDataStreamFilterCallback;
    /* 0x17C */ NetTypeObjectInfo **Objects;
} MediusObjectLocals;

typedef struct {
    char pad0[0x10];
    int Time;
} DmeGlobals;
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
    /* 0x38 */ void (*pfOwnershipCallback)(NetTypeOwnershipUpdateData *);
    /* 0x3C */ void *pOwnershipCallbackData;
    /* 0x40 */ int (*pfRequestCallback)(NetTypeOwnershipRequestData *);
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
    conn->pfOwnershipUpdateCallback = p->pfOwnershipCallback;
    conn->pOwnershipUpdateCallbackData = p->pOwnershipCallbackData;
    conn->pfOwnershipRequestCallback = p->pfRequestCallback;
    conn->pOwnershipRequestCallbackData = p->pRequestCallbackData;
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

int MEDIUS_OBJL_SECTION(NetIOpenDataStream) NetIOpenDataStream(int *pChannel, int Size, int DataRate, int StreamType, int RemoteBuffer, int TargetClientIndex, int CircularBuffer, int MinPacketSize, int MaxPacketSize)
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
    if (DataRate < 0) return 0x17;
    conn = mediusObjectLocals.ConnInfo;
    if (!conn) return 0xF;
    if ((unsigned int)StreamType >= mediusObjectLocals.nDataStreamTypes) return 0x17;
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
            ds->BufferStart = buf;
            if (!buf) {
                ds->Status = 0;
                return 0x16;
            }
            if (rt_circ_buf_create(&ds->CircBuf, Size, buf)) {
                DmeFree(&ds->BufferStart);
                return 0x14;
            }
            ds->Status = 2;
            ds->MinPacketSize = MinPacketSize;
            ds->OwnerClientIndex = conn->MyClientIndex;
            ds->DataRate = DataRate;
            ds->StreamType = StreamType;
            ds->RemoteBuffer = RemoteBuffer;
            ds->MaxPacketSize = MaxPacketSize;
            ds->BufferEnd = (int)ds->BufferStart + Size;
            ds->ReadPtr = (int)ds->BufferStart;
            ds->CircularBuffer = CircularBuffer;
            ds->TargetClientIndex = TargetClientIndex;
            ds->BufferComplete = 0;
            ds->TimeOfLastUpdate = 0;
            ds->WritePtr = 0;
            if (TargetClientIndex == -1) ds->SendToAll = 1;
            else ds->SendToAll = 0;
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



int MEDIUS_OBJL_SECTION(NetIRequestObjectPrivateOwnership) NetIRequestObjectPrivateOwnership(unsigned int ObjectIndex)
{
    NetSendMessageInParams req;
    NetSendMessageOutParams response;
    TypeGrantOwnershipPacket reply;
    NetTypeOwnershipRequestData check;
    NetTypeOwnershipUpdateData accepted, rejected;
    unsigned short key;
    NetConnInfo *conn = mediusObjectLocals.ConnInfo;
    NetTypeObjectInfo *record;
    int status;

    if (!conn)
        return 8;
    record = NetIGetObject(ObjectIndex);
    if (!record)
        return 8;
    memset(&req, 0, sizeof(req));
    req.TransportFlags = 0x50;
    req.ConnectionHandle = mediusObjectLocals.ConnInfo;
    req.max_id = ((NetConnInfo *)req.ConnectionHandle)->MaxClients;
    if (record->CreatorClientIndex != conn->MyClientIndex) {
        if (record->OwnerClientIndex != -1)
            goto unavailable;
        key = ObjectIndex;
        req.TargetClient = record->CreatorClientIndex;
        req.MessageType = 11;
        req.MessageLength = sizeof(key);
        req.MessageData = (unsigned char *)&key;
        NetISendMessage(&req, &response, 0);
        goto done;
    }
    if (record->OwnerClientIndex != -1)
        goto unavailable;
    status = 1;
    if (conn->pfOwnershipRequestCallback) {
        memset(&check, 0, sizeof(check));
        check.ConnectionHandle = conn;
        check.ClientIndex = conn->MyClientIndex;
        check.ObjectIndex = ObjectIndex;
        check.pUserData = conn->pOwnershipRequestCallbackData;
        status = conn->pfOwnershipRequestCallback(&check);
    }
    if (status == 1) {
        record->OwnerClientIndex = conn->MyClientIndex;
        if (!conn->pfOwnershipUpdateCallback) {
            RemoteObjectUpdate(record->OwnerClientIndex, ObjectIndex, -2);
        } else {
            memset(&accepted, 0, sizeof(accepted));
            accepted.ConnectionHandle = conn;
            accepted.ClientIndex = record->OwnerClientIndex;
            accepted.ObjectIndex = ObjectIndex;
            accepted.state = status;
            accepted.pUserData = conn->pOwnershipUpdateCallbackData;
            conn->pfOwnershipUpdateCallback(&accepted);
        }
        reply.ObjectIndex = ObjectIndex;
        reply.ClientIndex = NetClientIndexToClientIndexPacket(record->OwnerClientIndex);
        reply.Ownership = 1;
        req.TargetClient = -1;
        req.MessageType = 12;
        req.MessageLength = sizeof(reply);
        req.MessageData = (unsigned char *)&reply;
        NetISendMessage(&req, &response, 0);
    } else {
        if (!conn->pfOwnershipUpdateCallback)
            return 11;
        memset(&rejected, 0, sizeof(rejected));
        rejected.ConnectionHandle = conn;
        rejected.ClientIndex = record->OwnerClientIndex;
        rejected.ObjectIndex = ObjectIndex;
        rejected.state = status;
        rejected.pUserData = conn->pOwnershipUpdateCallbackData;
        conn->pfOwnershipUpdateCallback(&rejected);
    }
done:
    return 0;
unavailable:
    return 11;
}

int MEDIUS_OBJL_SECTION(NetIReleaseObjectPrivateOwnership) NetIReleaseObjectPrivateOwnership(int ObjectIndex)
{
    NetSendMessageInParams req;
    NetSendMessageOutParams response;
    NetTypeOwnershipUpdateData event;
    TypeReleaseOwnershipPacket key;
    NetConnInfo *conn = mediusObjectLocals.ConnInfo;
    NetTypeObjectInfo *record;

    if (!conn)
        return 8;
    record = NetIGetObject(ObjectIndex);
    if (!record)
        return 8;
    if (record->OwnerClientIndex == conn->MyClientIndex) {
        record->OwnerClientIndex = -1;
        if (record->CreatorClientIndex != conn->MyClientIndex)
            RemoveFromObjectUpdateList(ObjectIndex);
        key.ObjectIndex = ObjectIndex;
        SendGroupedFieldUpdate(record, 0x50, 1);
        memset(&req, 0, sizeof(req));
        req.TransportFlags = 0x50;
        req.ConnectionHandle = mediusObjectLocals.ConnInfo;
        req.TargetClient = -1;
        req.max_id = ((NetConnInfo *)req.ConnectionHandle)->MaxClients;
        req.MessageType = 13;
        req.MessageLength = sizeof(key);
        req.MessageData = (unsigned char *)&key;
        NetISendMessage(&req, &response, 0);
        if (!conn->pfOwnershipUpdateCallback) {
            RemoteObjectUpdate(record->OwnerClientIndex, ObjectIndex, -2);
        } else {
            memset(&event, 0, sizeof(event));
            event.ConnectionHandle = mediusObjectLocals.ConnInfo;
            event.ClientIndex = record->OwnerClientIndex;
            event.ObjectIndex = ObjectIndex;
            event.state = 4;
            event.pUserData = conn->pOwnershipUpdateCallbackData;
            conn->pfOwnershipUpdateCallback(&event);
        }
        return 0;
    }
    return 8;
}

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
    memcpy(ds->BufferStart, ds->CircBuf.pBuf, ds->CircBuf.nSize);
    return 0;
}



int MEDIUS_OBJL_SECTION(ElementErrorExceedsThreshold) ElementErrorExceedsThreshold(NetTypeField *ThisField, char *CurrentData, char *LastUpdateData)
{
    if (!ThisField)
        return 0;
    if (!CurrentData)
        return 0;
    if (!LastUpdateData)
        return 0;
    switch (ThisField->Type) {
    case 0: {
        int first = *(signed char *)CurrentData;
        int second = *(signed char *)LastUpdateData;
        int delta = first - second;
        signed char distance;
        distance = delta < 0 ? second - first : delta;
        if (ThisField->UpdateSchedule.ErrorThresholdType == ThresholdEquality)
            return distance != 0;
        return distance > (signed char)ThisField->UpdateSchedule.ThresholdData.ErrorThresholdMagnitude;
    }
    case 1: {
        int first = *(unsigned char *)CurrentData;
        int second = *(unsigned char *)LastUpdateData;
        int delta = first - second;
        unsigned char distance = delta;
        if (delta < 0)
            distance = second - first;
        if (ThisField->UpdateSchedule.ErrorThresholdType == ThresholdEquality)
            return distance != 0;
        return distance > (unsigned char)ThisField->UpdateSchedule.ThresholdData.ErrorThresholdMagnitude;
    }
    case 2: {
        int first = *(short *)CurrentData;
        int second = *(short *)LastUpdateData;
        int delta = first - second;
        short distance;
        distance = delta < 0 ? second - first : delta;
        if (ThisField->UpdateSchedule.ErrorThresholdType == ThresholdEquality)
            return distance != 0;
        return distance > (short)ThisField->UpdateSchedule.ThresholdData.ErrorThresholdMagnitude;
    }
    case 3: {
        int first = *(unsigned short *)CurrentData;
        int second = *(unsigned short *)LastUpdateData;
        int delta = (short)(first - second);
        unsigned short distance = delta < 0 ? -delta : delta;
        if (ThisField->UpdateSchedule.ErrorThresholdType == ThresholdEquality)
            return distance != 0;
        return distance > (unsigned short)ThisField->UpdateSchedule.ThresholdData.ErrorThresholdMagnitude;
    }
    case 4: {
        int delta = *(int *)CurrentData - *(int *)LastUpdateData;
        int distance;

        if (delta < 0)
            delta = *(int *)LastUpdateData - *(int *)CurrentData;
        distance = delta;
        if (ThisField->UpdateSchedule.ErrorThresholdType == ThresholdEquality)
            return distance != 0;
        return distance > (int)ThisField->UpdateSchedule.ThresholdData.ErrorThresholdMagnitude;
    }
    case 5: {
        int delta = *(unsigned int *)CurrentData - *(unsigned int *)LastUpdateData;
        unsigned int distance;
        if (delta < 0)
            distance = *(unsigned int *)LastUpdateData - *(unsigned int *)CurrentData;
        else
            distance = delta;
        if (ThisField->UpdateSchedule.ErrorThresholdType == ThresholdEquality)
            return distance != 0;
        return distance > (unsigned int)ThisField->UpdateSchedule.ThresholdData.ErrorThresholdMagnitude;
    }
    case 6: {
        float delta = *(float *)CurrentData - *(float *)LastUpdateData;
        float distance;

        if (delta < 0)
            delta = -delta;
        distance = delta;
        if (ThisField->UpdateSchedule.ErrorThresholdType == ThresholdEquality)
            return distance != 0;
        return distance > (float)ThisField->UpdateSchedule.ThresholdData.ErrorThresholdMagnitude;
    }
    case 7: {
        double d = *(double *)CurrentData - *(double *)LastUpdateData;
        if (d < 0.0)
            d = 0.0 - d;
        if (ThisField->UpdateSchedule.ErrorThresholdType == ThresholdEquality)
            return d != 0.0;
        return d > ThisField->UpdateSchedule.ThresholdData.ErrorThresholdMagnitude;
    }
    case 8: {
        int x = ((short *)CurrentData)[0] - ((short *)LastUpdateData)[0];
        int y = ((short *)CurrentData)[1] - ((short *)LastUpdateData)[1];
        return !(x * x + y * y <= ThisField->UpdateSchedule.ThresholdData.ErrorThresholdMagnitude * ThisField->UpdateSchedule.ThresholdData.ErrorThresholdMagnitude);
    }
    case 9: {
        int x = ((short *)CurrentData)[0] - ((short *)LastUpdateData)[0];
        int y = ((short *)CurrentData)[1] - ((short *)LastUpdateData)[1];
        int z = ((short *)CurrentData)[2] - ((short *)LastUpdateData)[2];
        return !(x * x + y * y + z * z <= ThisField->UpdateSchedule.ThresholdData.ErrorThresholdMagnitude * ThisField->UpdateSchedule.ThresholdData.ErrorThresholdMagnitude);
    }
    case 10: {
        int x = ((int *)CurrentData)[0] - ((int *)LastUpdateData)[0];
        int y = ((int *)CurrentData)[1] - ((int *)LastUpdateData)[1];
        return !(x * x + y * y <= ThisField->UpdateSchedule.ThresholdData.ErrorThresholdMagnitude * ThisField->UpdateSchedule.ThresholdData.ErrorThresholdMagnitude);
    }
    case 11: {
        int x = ((int *)CurrentData)[0] - ((int *)LastUpdateData)[0];
        int y = ((int *)CurrentData)[1] - ((int *)LastUpdateData)[1];
        int z = ((int *)CurrentData)[2] - ((int *)LastUpdateData)[2];
        return !(x * x + y * y + z * z <= ThisField->UpdateSchedule.ThresholdData.ErrorThresholdMagnitude * ThisField->UpdateSchedule.ThresholdData.ErrorThresholdMagnitude);
    }
    case 12: {
        float x = ((float *)CurrentData)[0] - ((float *)LastUpdateData)[0];
        float y = ((float *)CurrentData)[1] - ((float *)LastUpdateData)[1];
        return !(x * x + y * y <= ThisField->UpdateSchedule.ThresholdData.ErrorThresholdMagnitude * ThisField->UpdateSchedule.ThresholdData.ErrorThresholdMagnitude);
    }
    case 13: {
        float x = ((float *)CurrentData)[0] - ((float *)LastUpdateData)[0];
        float y = ((float *)CurrentData)[1] - ((float *)LastUpdateData)[1];
        float z = ((float *)CurrentData)[2] - ((float *)LastUpdateData)[2];
        return !(x * x + y * y + z * z <= ThisField->UpdateSchedule.ThresholdData.ErrorThresholdMagnitude * ThisField->UpdateSchedule.ThresholdData.ErrorThresholdMagnitude);
    }
    case 14: {
        double x = ((double *)CurrentData)[0] - ((double *)LastUpdateData)[0];
        double sum = x * x;
        double y = ((double *)CurrentData)[1] - ((double *)LastUpdateData)[1];
        return !(sum + y * y <= ThisField->UpdateSchedule.ThresholdData.ErrorThresholdMagnitude * ThisField->UpdateSchedule.ThresholdData.ErrorThresholdMagnitude);
    }
    case 15: {
        double x = ((double *)CurrentData)[0] - ((double *)LastUpdateData)[0];
        double sum = x * x;
        double y = ((double *)CurrentData)[1] - ((double *)LastUpdateData)[1];
        double two = sum + y * y;
        double z = ((double *)CurrentData)[2] - ((double *)LastUpdateData)[2];
        return !(two + z * z <= ThisField->UpdateSchedule.ThresholdData.ErrorThresholdMagnitude * ThisField->UpdateSchedule.ThresholdData.ErrorThresholdMagnitude);
    }
    }
    return 0;
}

typedef struct {
    int FieldIndex;
    int Unused;
    int a;
    int b;
    char *c;
    char *d;
} GfArgs;
typedef struct {
    /* 0x00 */ int TotalSize;
    /* 0x04 */ int FieldCount;
    /* 0x08 */ char Name[32];
    /* 0x28 */ NetTypeField **ChildFieldType;
    /* 0x2C */ int *ChildFieldOffset;
} NetTypeStructure;
extern int ElementErrorExceedsThreshold(NetTypeField *, char *, char *);

int MEDIUS_OBJL_SECTION(GlobalFieldErrorExceedsThreshold) GlobalFieldErrorExceedsThreshold(NetTypeObjectData *obj, int a, unsigned char fi)
{
    GfArgs args;
    NetTypeStructure *st;
    NetTypeField *fld;
    int off;
    char *p1, *p2;
    int i;
    if (!obj) return 0;
    st = (NetTypeStructure *)(*(char **)((char *)&mediusObjectLocals + 0x16C) + obj->StructureIndex * 0x30);
    if (!st) return 0;
    fld = st->ChildFieldType[fi];
    if (!fld) return 0;
    off = st->ChildFieldOffset[fi];
    p1 = obj->pData + off;
    if (!p1) return 0;
    p2 = obj->pOld + off;
    if (!p2) return 0;
    if (fld->UpdateSchedule.ErrorThresholdType == ThresholdCallback) {
        args.FieldIndex = a;
        args.Unused = fi;
        args.c = p1;
        args.d = p2;
        args.a = fld->ElementSize;
        args.b = fld->ElementCount;
        if (fld->UpdateSchedule.ThresholdData.pfThresholdCallback) return fld->UpdateSchedule.ThresholdData.pfThresholdCallback(&args);
        return 0;
    }
    for (i = 0; i < fld->ElementCount; i++) {
        if (ElementErrorExceedsThreshold(fld, p1, p2)) return 1;
        p1 += fld->ElementSize;
        p2 += fld->ElementSize;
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
    hdr.b5 = ds->SendToAll;
    hdr.b3 = ds->StreamType;
    hdr.b1 = ds->CircularBuffer;
    hdr.b2 = ds->RemoteBuffer;
    hdr.Size = Size;
    base = (int)ds->BufferStart;
    o14 = ds->BufferEnd;
    o18 = ds->ReadPtr;
    hdr.Off14 = o14 - base;
    hdr.Off18 = o18 - base;
    memcpy(pOut, &hdr, 0xC);
    if (rt_circ_buf_is_wrapped(&ds->CircBuf, &wrapped)) return 0;
    if (wrapped) {
        if (rt_circ_buf_normalize(&ds->CircBuf, 1)) return 0;
        memcpy(ds->BufferStart, ds->CircBuf.pBuf, ds->CircBuf.nSize);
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
    if (gObjectInterfacePtr->gapfDataStreamFilterCallback[ds->StreamType]) {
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


extern NetConnInfo *net_stream_context_list;
extern unsigned char net_stream_chunk_buffer[];
extern int rt_circ_buf_get_used(RT_CIRC_BUF *pCircBuf, unsigned int *pnUsed);
extern int rt_circ_buf_free(RT_CIRC_BUF *pCircBuf, unsigned int nBytes);

void MEDIUS_OBJL_SECTION(SendClientDataStreams) SendClientDataStreams(void) {
    NetSendMessageInParams msg;
    unsigned char result[0x30];
    unsigned int local_index = 256;
    unsigned int available;
    NetConnInfo *connection = net_stream_context_list;
    unsigned int i;
    NetTypeClient *group;

    if (!connection || !gObjectInterfacePtr->MaxDataStreams) return;
    group = NetIGetClient(connection, connection->MyClientIndex);
    if (!group || group->NetDataStreamStart >= gObjectInterfacePtr->MaxDataStreams) return;
    if (NetIGetSessionMasterClientIndex((int *)&local_index, connection) || local_index >= 256) return;
    for (i = 0; i < group->NetDataStreamCount; i++) {
        unsigned int stream_id = i + group->NetDataStreamStart;
        NetTypeDataStream *stream = NetGetStreamChannel(stream_id);
        unsigned int destination;
        RT_CIRC_BUF *queue;
        if (!stream || stream->Status != 2) continue;
        destination = stream->TargetClientIndex;
        if (gObjectInterfacePtr->gapfDataStreamFilterCallback[stream->StreamType] && connection->MyClientIndex != local_index && stream->SendToAll)
            destination = local_index;
        if (!&stream->CircBuf) continue;
        queue = &stream->CircBuf;
        available = 0;
        if (rt_circ_buf_get_used(queue, &available)) continue;
        if (available) {
            int elapsed_time = gDmeGlobals->Time - stream->TimeOfLastUpdate;
            unsigned int size;
            int message_size;
            available = stream->MaxPacketSize < available ? stream->MaxPacketSize : available;
            available = available < 256 ? available : 255;
            size = available;
            if (size * 1000U >= stream->DataRate * elapsed_time * 1.02) continue;
            message_size = NetGetDataStreamPacket(net_stream_chunk_buffer, stream_id, size);
            memset(&msg, 0, sizeof(msg));
            msg.TargetClient = destination;
            msg.TransportFlags = 0x50;
            msg.max_id = connection->MaxClients;
            msg.MessageType = 14;
            msg.MessageLength = message_size;
            msg.ConnectionHandle = connection;
            msg.MessageData = net_stream_chunk_buffer;
            if (NetISendMessage(&msg, (NetSendMessageOutParams *)result, 0)) continue;
            stream->TimeOfLastUpdate = gDmeGlobals->Time;
            rt_circ_buf_free(queue, available);
            rt_circ_buf_normalize(queue, 1);
            memcpy(stream->BufferStart, stream->CircBuf.pBuf, stream->CircBuf.nSize);
        } else if (stream->BufferComplete) {
            DmeFree(&stream->BufferStart);
            rt_circ_buf_destroy(queue);
            stream->BufferStart = 0;
            stream->Status = 1;
            SendCloseDataStream(destination, stream_id);
        }
    }
}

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
        if (mediusObjectLocals.DataStreams[i].BufferStart) {
            DmeFree(&mediusObjectLocals.DataStreams[i].BufferStart);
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
            pConnInfo->pfOwnershipUpdateCallback = 0;
            pConnInfo->pOwnershipUpdateCallbackData = 0;
            pConnInfo->pfOwnershipRequestCallback = 0;
            pConnInfo->pOwnershipRequestCallbackData = 0;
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




extern void NetClientLeaves();
extern int NetIRegisterDataStream();
extern int GetFreeNetObjectBlock();
extern void NetInitializeClients();
extern void NetFreeAllClients();
extern void NetFreeClients();
extern void NetFreeClientPointers();
extern int NetIRegisterObjectStart();
extern int NetIObjectField();
extern int NetIRegisterStructure();
extern int NetIRegisterRemoteObjectCallback();
extern int NetIRegisterObjectFilter();
extern int NetISetMyClientObject();
extern void ElectSessionMaster();
extern int FieldUpdatePacketHandler();
extern int NetObjectFullUpdatePacketHandler();
extern int DataStreamEndPacketHandler();
extern int AcceptClientPacketHandler();
extern int DeleteNetObjectPacketHandler();
extern int RequestOwnershipPacketHandler();
extern int GrantOwnershipPacketHandler();
extern int ReleaseOwnershipPacketHandler();
extern int DataStreamUpdatePacketHandler();
extern int ArbitrateJoinPacketHandler();
extern int SMMigrateOrderPacketHandler();
extern int StreamMediaClientInfoPacketHandler();
extern int NetIGetClientStatus();
extern int ClientLeavesPacketHandler();
extern int ClientUpdatePacketHandler();
extern int CreateGlobalObjectInfo();
extern int DestroyGlobalObjectInfo();

void MEDIUS_OBJL_SECTION(DmeObjectResolveInterface) DmeObjectResolveInterface(void) {
    mediusObjectLocals.NetIDataStreamBytesFree = (void *)NetIDataStreamBytesFree;
    mediusObjectLocals.NetIAddToDataStream = (void *)NetIAddToDataStream;
    mediusObjectLocals.NetClientLeaves = (void *)NetClientLeaves;
    mediusObjectLocals.MyClientJoins = (void *)MyClientJoins;
    mediusObjectLocals.NetIEndDataStream = (void *)NetIEndDataStream;
    mediusObjectLocals.NetIOpenDataStream = (void *)NetIOpenDataStream;
    mediusObjectLocals.NetGetMyPersistantObjectCount = (void *)NetGetMyPersistantObjectCount;
    mediusObjectLocals.NetILeave = (void *)NetILeave;
    mediusObjectLocals.NetIRegisterDataStream = (void *)NetIRegisterDataStream;
    mediusObjectLocals.NetClientJoins = (void *)NetClientJoins;
    mediusObjectLocals.NetIGetObject = (void *)NetIGetObject;
    mediusObjectLocals.NetIJoin = (void *)NetIJoin;
    mediusObjectLocals.NetIGetDataStream = (void *)NetIGetDataStream;
    mediusObjectLocals.NetFreeRemoteObject = (void *)NetFreeRemoteObject;
    mediusObjectLocals.RemoteObjectUpdate = (void *)RemoteObjectUpdate;
    mediusObjectLocals.GetFreeNetObjectBlock = (void *)GetFreeNetObjectBlock;
    mediusObjectLocals.NetIGetSessionMasterClientIndex = (void *)NetIGetSessionMasterClientIndex;
    mediusObjectLocals.NetSetSessionMasterClientIndex = (void *)NetSetSessionMasterClientIndex;
    mediusObjectLocals.NetIGetClient = (void *)NetIGetClient;
    mediusObjectLocals.NetInitializeClients = (void *)NetInitializeClients;
    mediusObjectLocals.NetCreateClient = (void *)NetCreateClient;
    mediusObjectLocals.NetFreeClient = (void *)NetFreeClient;
    mediusObjectLocals.NetFreeAllClients = (void *)NetFreeAllClients;
    mediusObjectLocals.NetFreeClients = (void *)NetFreeClients;
    mediusObjectLocals.NetFreeClientPointers = (void *)NetFreeClientPointers;
    mediusObjectLocals.NetIRegisterObjectStart = (void *)NetIRegisterObjectStart;
    mediusObjectLocals.NetIObjectField = (void *)NetIObjectField;
    mediusObjectLocals.NetIRegisterStructure = (void *)NetIRegisterStructure;
    mediusObjectLocals.NetIRegisterRemoteObjectCallback = (void *)NetIRegisterRemoteObjectCallback;
    mediusObjectLocals.NetIRegisterObjectFilter = (void *)NetIRegisterObjectFilter;
    mediusObjectLocals.NetICreateObject = (void *)NetICreateObject;
    mediusObjectLocals.NetIRequestCreateRemoteNamedObject = (void *)NetIRequestCreateRemoteNamedObject;
    mediusObjectLocals.NetISendObjectFullUpdate = (void *)NetISendObjectFullUpdate;
    mediusObjectLocals.NetISetMyClientObject = (void *)NetISetMyClientObject;
    mediusObjectLocals.NetIFreeObject = (void *)NetIFreeObject;
    mediusObjectLocals.NetIRequestObjectPrivateOwnership = (void *)NetIRequestObjectPrivateOwnership;
    mediusObjectLocals.NetIReleaseObjectPrivateOwnership = (void *)NetIReleaseObjectPrivateOwnership;
    mediusObjectLocals.ElectSessionMaster = (void *)ElectSessionMaster;
    mediusObjectLocals.SendClientNetObjectUpdates = (void *)SendClientNetObjectUpdates;
    mediusObjectLocals.SendClientDataStreams = (void *)SendClientDataStreams;
    mediusObjectLocals.NetCompleteJoin = (void *)NetCompleteJoin;
    mediusObjectLocals.NetIFreeAllObjects = (void *)NetIFreeAllObjects;
    mediusObjectLocals.AcceptClientIntoGame = (void *)AcceptClientIntoGame;
    mediusObjectLocals.FieldUpdatePacketHandler = (void *)FieldUpdatePacketHandler;
    mediusObjectLocals.NetObjectFullUpdatePacketHandler = (void *)NetObjectFullUpdatePacketHandler;
    mediusObjectLocals.DataStreamEndPacketHandler = (void *)DataStreamEndPacketHandler;
    mediusObjectLocals.AcceptClientPacketHandler = (void *)AcceptClientPacketHandler;
    mediusObjectLocals.DeleteNetObjectPacketHandler = (void *)DeleteNetObjectPacketHandler;
    mediusObjectLocals.RequestOwnershipPacketHandler = (void *)RequestOwnershipPacketHandler;
    mediusObjectLocals.GrantOwnershipPacketHandler = (void *)GrantOwnershipPacketHandler;
    mediusObjectLocals.ReleaseOwnershipPacketHandler = (void *)ReleaseOwnershipPacketHandler;
    mediusObjectLocals.DataStreamUpdatePacketHandler = (void *)DataStreamUpdatePacketHandler;
    mediusObjectLocals.ArbitrateJoinPacketHandler = (void *)ArbitrateJoinPacketHandler;
    mediusObjectLocals.SMMigrateOrderPacketHandler = (void *)SMMigrateOrderPacketHandler;
    mediusObjectLocals.NetISendFieldUpdates = (void *)NetISendFieldUpdates;
    mediusObjectLocals.NetISendMyClientUpdate = (void *)NetISendMyClientUpdate;
    mediusObjectLocals.NetIGetClientStatus = (void *)NetIGetClientStatus;
    mediusObjectLocals.ClientLeavesPacketHandler = (void *)ClientLeavesPacketHandler;
    mediusObjectLocals.ClientUpdatePacketHandler = (void *)ClientUpdatePacketHandler;
    mediusObjectLocals.nObjects = 0;
    mediusObjectLocals.CreateGlobalObjectInfo = (void *)CreateGlobalObjectInfo;
    mediusObjectLocals.DataStreams = 0;
    mediusObjectLocals.DestroyGlobalObjectInfo = (void *)DestroyGlobalObjectInfo;
    mediusObjectLocals.Field134 = 0;
    mediusObjectLocals.pJoinCallbackData = 0;
    mediusObjectLocals.pClientJoinCallbackData = 0;
    mediusObjectLocals.pfSMCallback = 0;
    mediusObjectLocals.pSMCallbackData = 0;
    mediusObjectLocals.MaxStructures = 0x10;
    mediusObjectLocals.MaxDataStreamTypes = 0x10;
    mediusObjectLocals.MaxObjects = 0x1000;
    mediusObjectLocals.bAccepted = 0;
    mediusObjectLocals.bJoined = 0;
    mediusObjectLocals.MaxFields = 0x40;
    mediusObjectLocals.MaxObjectFilters = 0x40;
    mediusObjectLocals.MaxDataStreams = 0x800;
    mediusObjectLocals.CreationCallbacks = 0;
    mediusObjectLocals.UpdateCallbacks = 0;
    mediusObjectLocals.DeletionCallbacks = 0;
    mediusObjectLocals.filter = 0;
    mediusObjectLocals.NetFieldList = 0;
    mediusObjectLocals.Structures = 0;
    mediusObjectLocals.gapfDataStreamUpdateCallback = 0;
    mediusObjectLocals.gapfDataStreamEndCallback = 0;
    mediusObjectLocals.gapfDataStreamFilterCallback = 0;
    mediusObjectLocals.Objects = 0;
    gObjectInterfacePtr = &mediusObjectLocals;
}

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
    NetTypeOwnershipUpdateData e;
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
                        if (!pConnInfo->pfOwnershipUpdateCallback) {
                            RemoteObjectUpdate(obj->OwnerClientIndex, i, -2);
                        } else {
                            memset(&e, 0, sizeof(e));
                            e.ClientIndex = obj->OwnerClientIndex;
                            e.pUserData = pConnInfo->pOwnershipUpdateCallbackData;
                            e.ConnectionHandle = pConnInfo;
                            e.ObjectIndex = i;
                            e.state = 4;
                            pConnInfo->pfOwnershipUpdateCallback(&e);
                        }
                    }
                } else {
                    NetFreeRemoteObject(i);
                }
            } else if (obj->OwnerClientIndex == ClientIndex) {
                obj->OwnerClientIndex = -1;
                if (pConnInfo->MyClientIndex == obj->CreatorClientIndex) AddToObjectUpdateList(i);
                if (!pConnInfo->pfOwnershipUpdateCallback) {
                    RemoteObjectUpdate(obj->OwnerClientIndex, i, -2);
                } else {
                    memset(&e, 0, sizeof(e));
                    e.ClientIndex = obj->OwnerClientIndex;
                    e.pUserData = pConnInfo->pOwnershipUpdateCallbackData;
                    e.ConnectionHandle = pConnInfo;
                    e.ObjectIndex = i;
                    e.state = 4;
                    pConnInfo->pfOwnershipUpdateCallback(&e);
                }
            }
        }
    }
    if (c->NetDataStreamStart < gObjectInterfacePtr->MaxDataStreams) {
        for (j = 0; j < c->NetDataStreamCount; j++) {
            ds = NetIGetDataStream(j + c->NetDataStreamStart);
            if (ds) {
                if (ds->Status == 2 && ds->RemoteBuffer) DmeFree(&ds->BufferStart);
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
