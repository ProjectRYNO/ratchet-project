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
    char pad408[0x45C - 0x408];
    int Field45C;
    int MaxClients;
    char pad464[0x478 - 0x464];
    void (*pfCallback)(NetTypeOwnershipData *);
    void *pCallbackData;
    /* 0x480 */ int (*pfRequestCallback)(void *);
    /* 0x484 */ void *pRequestCallbackData;
} NetConnInfo;

typedef NetConnInfo *HDME;

typedef struct NetFieldDef {
    int Offset;
    /* 0x04 */ int ElemSize;
    /* 0x08 */ int Count;
    char pad0C[0x14];
} NetFieldDef;
typedef struct NetStructDef { // 0x30
    int pad0;
    /* 0x04 */ int nFields;
    char pad8[0x20];
    /* 0x28 */ NetFieldDef **Fields;
    /* 0x2C */ int *Offsets;
} NetStructDef;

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
    char pad148[0x16C - 0x148];
    /* 0x16C */ struct NetStructDef *Structs;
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
    char Name[12];
} NetTypeClient;
typedef struct {
    char pad0[8];
    /* 0x08 */ unsigned char StructureIndex;
    char pad9[3];
    /* 0x0C */ int OwnerClientIndex;
    /* 0x10 */ int CreatorClientIndex;
    char pad14[0x24 - 0x14];
    /* 0x24 */ char *pData;
    /* 0x28 */ char *pOld;
    char pad2C[0x44 - 0x2C];
    /* 0x44 */ int *pTimes;
} NetTypeObjectInfo;
struct NetTypeOwnershipData_ {
    HDME pConnInfo;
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
extern void AcceptClientIntoGame(HDME pConnInfo, int ClientIndex, int a, int b);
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
    unsigned char Client;
    unsigned char pad1;
    unsigned short ObjectIndex;
    unsigned char Status;
    unsigned char pad5[3];
} OwnershipReplyMsg;
typedef struct {
    void *pConnInfo;
    int ClientIndex;
    int ObjectIndex;
    void *pUserData;
} NetTypeOwnershipRequestData;
typedef enum { NetCS0, NetCS5 = 5, NetCSMax = 0xFFFFFF } NetClientStatusE;
extern int NetISendMessage(NetSendMessageInParams *, NetSendMessageOutParams *, int);
extern unsigned char NetClientIndexToClientIndexPacket(int ClientIndex);
extern int RemoveFromObjectUpdateList(int);

int MEDIUS_OBJMSG_SECTION(DeleteNetObjectPacketHandler) DeleteNetObjectPacketHandler(HDME pConnInfo, int WorldID, int SourceClientIndex, void *pVoid)
{
    NetFreeRemoteObject(*(unsigned short *)pVoid);
    return 2;
}

void MEDIUS_OBJMSG_SECTION(ElectSessionMaster) ElectSessionMaster(HDME pConnInfo)
{
    int count = 0;
    int best = 0x100;
    unsigned int i;
    int status;
    NetTypeClientInfo *ci;
    NetTypeClient *c;
    int d[2];

    if (!pConnInfo) return;
    if (pConnInfo->Field45C) return;
    if ((unsigned int)(gObjectInterfacePtr->State - 1) >= 2) return;
    for (i = 0; i < 0x100; i++) {
        ci = NetGetClientInfo(pConnInfo, i);
        if (ci && ci->bConnected) {
            status = ci->ClientStatus;
            if (status == 0) return;
            if (status == 5) return;
            if (status == 3 && best == 0x100) best = i;
            if (status == 4) count++;
        }
    }
    if (count) return;
    if (best != pConnInfo->MyClientIndex) return;
    c = NetIGetClient(pConnInfo, best);
    if (!c) {
        pConnInfo->ppClientInfo[best]->ClientStatus = 2;
        SendMyClientStatus(pConnInfo, -1);
        if (gObjectInterfacePtr->pfJoinCallback) {
            d[0] = 0x16;
            d[1] = (int)gObjectInterfacePtr->pJoinCallbackData;
            gObjectInterfacePtr->pfJoinCallback(d);
            gObjectInterfacePtr->pfJoinCallback = 0;
            gObjectInterfacePtr->pJoinCallbackData = 0;
            return;
        }
    }
    pConnInfo->ppClientInfo[best]->ClientStatus = 5;
    pConnInfo->ppClientInfo[best]->SMMigrateOrder = 1;
    NetSetSessionMasterClientIndex(pConnInfo, best);
    SendMyClientStatus(pConnInfo, -1);
    c->NetObjectBufferStart = 0;
    c->NetDataStreamStart = 0;
    gObjectInterfacePtr->bAccepted = 1;
    NetISetMyClientReceiveBroadcast(pConnInfo, 1);
    MyClientJoins(pConnInfo, best);
    if (gObjectInterfacePtr->pfJoinCallback) {
        d[0] = 0;
        d[1] = (int)gObjectInterfacePtr->pJoinCallbackData;
        gObjectInterfacePtr->pfJoinCallback(d);
        gObjectInterfacePtr->pfJoinCallback = 0;
        gObjectInterfacePtr->pJoinCallbackData = 0;
    }
    for (i = 0; i < 0x100; i++) {
        ci = NetGetClientInfo(pConnInfo, i);
        if (ci && ci->bConnected && ci->ClientStatus == 3) {
            if (best != i) AcceptClientIntoGame(pConnInfo, i, ci->Field10, ci->Field14);
        }
    }
}

typedef struct { int a0; int elemSize; int count; } NOFField;
typedef struct { unsigned int size; int nFields; char pad8[0x20]; NOFField **fds; int *offs; } NOFStruct;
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
    unsigned char *p24;
    unsigned char *p28;
    char pad2C[8];
    int ObjTime;
    unsigned int FullUpdateInterval;
    unsigned int LastFullUpdate;
    void *p40;
    int *p44;
    char pad48[8];
} NOFObj;
extern int LocalObjectName2Index(char *, HDME);
extern int FindFreeLocalObject(void);
extern void RemoteObjectCreation(int, int);

int MEDIUS_OBJMSG_SECTION(NetObjectFullUpdatePacketHandler) NetObjectFullUpdatePacketHandler(HDME pConnInfo, int WorldID, unsigned int SourceClientIndex, unsigned char *pkt)
{
    NOFObj *obj = 0;
    int bCreated = 0;
    int idx;
    int total;
    int i;
    int n;
    NOFStruct *st;
    MediusObjectLocals *g = gObjectInterfacePtr;

    if (pConnInfo != g->ConnInfo) return -1;
    if (SourceClientIndex >= 0x100) return -1;
    if (!pConnInfo) return -1;
    {
        register char *base __asm__("$5") = *(char **)((char *)g + 0x16C); // fake match: register pinning
        st = (NOFStruct *)(base + pkt[1] * 0x30);
    }
    idx = *(unsigned short *)(pkt + 8);
    if (pkt[0] == pConnInfo->MyClientIndex) {
        if (gObjectInterfacePtr->Objects[idx] == 0) {
            obj = 0;
            if (LocalObjectName2Index((char *)pkt + 0x14, pConnInfo) < 0) {
                idx = FindFreeLocalObject();
                if (idx >= 0) obj = (NOFObj *)NetIGetObject(idx);
            } else {
                total = 0x24;
                for (i = 0; i < st->nFields; i++) {
                    register NOFField *e __asm__("$2") = st->fds[i]; // fake match: register pinning
                    register int c __asm__("$3") = e->count; // fake match: register pinning
                    register int es __asm__("$2") = e->elemSize; // fake match: register pinning
                    register int m __asm__("$5") = es * c; // fake match: register pinning
                    total += m;
                }
                return total;
            }
        }
    }
    if (gObjectInterfacePtr->Objects[idx] == 0) {
        obj = DMEmalloc(0x50);
        if (!obj) return 0x24;
        obj->Status = 2;
        obj->CreatorClientIndex = pkt[0];
        obj->ObjTime = *(int *)(pkt + 0xC);
        obj->FullUpdateInterval = *(unsigned int *)(pkt + 0x10);
        obj->LastFullUpdate = 0;
        obj->p24 = DMEmalloc(st->size);
        obj->p28 = DMEmalloc(st->size);
        obj->p40 = DMEmalloc(pConnInfo->MaxClients << 2);
        obj->p44 = DMEmalloc(st->nFields << 2);
        if (!obj->p24 || !obj->p28 || !obj->p40 || !obj->p44) {
            DmeFree(&obj->p24);
            DmeFree(&obj->p28);
            DmeFree(&obj->p40);
            DmeFree(&obj->p44);
            DmeFree(&obj);
            return 0x24;
        }
        if (*(int *)((char *)gObjectInterfacePtr + 0x120) < idx + 1) *(int *)((char *)gObjectInterfacePtr + 0x120) = idx + 1;
        bCreated = 1;
        obj->Index = idx;
        gObjectInterfacePtr->Objects[idx] = obj;
    } else {
        obj = (NOFObj *)NetIGetObject(idx);
    }
    if (!obj) return 0x24;
    obj->OwnerClientIndex = *(short *)(pkt + 6);
    total = 0x24;
    obj->StructureIndex = pkt[1];
    strcpy(obj->Name, (char *)pkt + 0x14);
    obj->FilterType = pkt[2];
    obj->LifespanType = pkt[4];
    obj->LatencyCritical = pkt[3];
    {
        unsigned char *p = pkt + total;
        for (i = 0; i < st->nFields; i++) {
            {
                register NOFField **fa __asm__("$2") = st->fds; // fake match: register pinning
                register NOFField *e __asm__("$2") = fa[i]; // fake match: register pinning
                register int c __asm__("$3") = e->count; // fake match: register pinning
                register int es __asm__("$2") = e->elemSize; // fake match: register pinning
                n = es * c;
            }
            if (obj) memcpy(obj->p24 + st->offs[i], p, n);
            obj->p44[i] = gDmeGlobals->Time;
            p += n;
            total += n;
        }
    }
    memcpy(obj->p28, obj->p24, st->size);
    obj->LastFullUpdate = gDmeGlobals->Time;
    if (bCreated) {
        RemoteObjectCreation(obj->CreatorClientIndex, idx);
        return total;
    }
    RemoteObjectUpdate(obj->CreatorClientIndex, idx, -1);
    return total;
}



typedef struct {
    unsigned char kind, count;
    unsigned short id;
} FieldUpdateHeader;

int MEDIUS_OBJMSG_SECTION(FieldUpdatePacketHandler) FieldUpdatePacketHandler(int conn, int b, unsigned int sender, FieldUpdateHeader *header) {
    unsigned int i = 0;
    int length;
    unsigned char *p;
    NetStructDef *object_class;
    NetTypeObjectInfo *object;
    NetFieldDef *field;
    unsigned int field_index;
    if (sender >= 256)
        return -1;
    if (header->id >= (unsigned int)gObjectInterfacePtr->MaxObjects)
        return -1;
    object_class = &gObjectInterfacePtr->Structs[header->kind];
    length = 4;
    p = (unsigned char *)(header + 1);
    if (!object_class)
        return -1;
    object = NetIGetObject(header->id);
    if (!object) {
        while (i < header->count) {
            field_index = *p++;
            if ((int)field_index >= object_class->nFields)
                return -1;
            length++;
            field = (NetFieldDef *)object_class->Fields[field_index];
            if (!field)
                return -1;
            i++;
            p += field->ElemSize * field->Count;
            length += field->ElemSize * field->Count;
        }
    } else {
        if (object->StructureIndex != header->kind)
            return -1;
        i = 0;
        while (i < header->count) {
            unsigned char *first, *second;
            field_index = *p++;
            if ((int)field_index >= object_class->nFields)
                return -1;
            length++;
            field = (NetFieldDef *)object_class->Fields[field_index];
            if (!field)
                return -1;
            i++;
            first = (unsigned char *)object->pData + object_class->Offsets[field_index];
            second = (unsigned char *)object->pOld + object_class->Offsets[field_index];
            memcpy(first, p, field->ElemSize * field->Count);
            memcpy(second, p, field->ElemSize * field->Count);
            p += field->ElemSize * field->Count;
            length += field->ElemSize * field->Count;
            object->pTimes[field_index] = gDmeGlobals->Time;
            RemoteObjectUpdate(object->OwnerClientIndex, header->id, field_index);
        }
    }
    return length;
}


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

int MEDIUS_OBJMSG_SECTION(RequestOwnershipPacketHandler) RequestOwnershipPacketHandler(HDME pConnInfo, int WorldID, int SourceClientIndex, unsigned char *p)
{
    NetSendMessageInParams in;
    NetSendMessageOutParams out;
    OwnershipReplyMsg msg;
    NetTypeOwnershipRequestData d;
    NetTypeOwnershipData e;
    NetTypeObjectInfo *obj;
    unsigned short idx;
    int owner;
    int status;

    if (pConnInfo != gObjectInterfacePtr->ConnInfo) return -1;
    idx = *(unsigned short *)p;
    obj = NetIGetObject(idx);
    if (!obj) return -1;
    if (!pConnInfo) return -1;
    memset(&in, 0, 0x40);
    in.TransportFlags = 0x50;
    in.max_id = pConnInfo->MaxClients;
    in.MessageType = 0xC;
    in.MessageLength = 6;
    in.MessageData = (unsigned char *)&msg;
    in.ConnectionHandle = pConnInfo;
    if (obj->CreatorClientIndex == pConnInfo->MyClientIndex) {
        owner = obj->OwnerClientIndex;
        if (owner == -1) {
            if (!pConnInfo->pfRequestCallback) {
                obj->OwnerClientIndex = SourceClientIndex;
                RemoveFromObjectUpdateList(idx);
                RemoteObjectUpdate(obj->OwnerClientIndex, idx, -2);
                msg.Client = NetClientIndexToClientIndexPacket(SourceClientIndex);
                msg.ObjectIndex = idx;
                msg.Status = 1;
                in.TargetClient = owner;
                NetISendMessage(&in, &out, 0);
                return 2;
            }
            memset(&d, 0, 0x10);
            d.pConnInfo = gObjectInterfacePtr->ConnInfo;
            d.pUserData = pConnInfo->pRequestCallbackData;
            d.ClientIndex = SourceClientIndex;
            d.ObjectIndex = idx;
            msg.Client = NetClientIndexToClientIndexPacket(SourceClientIndex);
            msg.ObjectIndex = idx;
            status = pConnInfo->pfRequestCallback(&d);
            if (status == 1) {
                obj->OwnerClientIndex = SourceClientIndex;
                RemoveFromObjectUpdateList(idx);
                if (!pConnInfo->pfCallback) {
                    RemoteObjectUpdate(obj->OwnerClientIndex, idx, -2);
                } else {
                    memset(&e, 0, 0x14);
                    e.pConnInfo = gObjectInterfacePtr->ConnInfo;
                    e.ClientIndex = ((NetTypeObjectInfo *)obj)->OwnerClientIndex;
                    e.ObjectIndex = idx;
                    e.pUserData = pConnInfo->pCallbackData;
                    e.Status = status;
                    pConnInfo->pfCallback(&e);
                }
                msg.Status = status;
                in.TargetClient = -1;
                NetISendMessage(&in, &out, 0);
                return 2;
            }
            msg.Status = 2;
            in.TargetClient = SourceClientIndex;
            NetISendMessage(&in, &out, 0);
            return 2;
        }
        msg.Client = NetClientIndexToClientIndexPacket(SourceClientIndex);
        msg.ObjectIndex = idx;
        msg.Status = 3;
        in.TargetClient = SourceClientIndex;
        NetISendMessage(&in, &out, 0);
    }
    return 2;
}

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

int MEDIUS_OBJMSG_SECTION(ReleaseOwnershipPacketHandler) ReleaseOwnershipPacketHandler(HDME pConnInfo, int WorldID, int SourceClientIndex, unsigned char *p)
{
    NetTypeObjectInfo *obj;
    NetTypeOwnershipData d;
    if (p == 0) return -1;
    obj = NetIGetObject(*(unsigned short *)p);
    if (obj == 0) return 2;
    obj->OwnerClientIndex = -1;
    if (pConnInfo->MyClientIndex == obj->CreatorClientIndex) {
        AddToObjectUpdateList(*(unsigned short *)p);
    }
    if (pConnInfo->pfCallback == 0) {
        RemoteObjectUpdate(obj->OwnerClientIndex, *(unsigned short *)p, -2);
    } else {
    memset(&d, 0, sizeof(d));
    d.pConnInfo = gObjectInterfacePtr->ConnInfo;
    d.ClientIndex = obj->OwnerClientIndex;
    d.ObjectIndex = *(unsigned short *)p;
    d.Status = 4;
    d.pUserData = pConnInfo->pCallbackData;
    pConnInfo->pfCallback(&d);
    }
    return 2;
}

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

int MEDIUS_OBJMSG_SECTION(ArbitrateJoinPacketHandler) ArbitrateJoinPacketHandler(HDME pConnInfo, int WorldID, int SourceClientIndex, unsigned char *pVoid)
{
    NetTypeClientInfo *info;
    int idx;
    if (pConnInfo == 0) return -1;
    if ((unsigned int)SourceClientIndex >= 0x100) return -1;
    info = NetGetClientInfo(pConnInfo, pVoid[1]);
    if (info == 0) return -1;
    if (info->bConnected == 0) return -1;
    idx = pConnInfo->MyClientIndex;
    *(NetClientStatusE *)&info->ClientStatus = pVoid[0];
    if (idx == 0x100) return -1;
    SendMyClientStatus(pConnInfo, pVoid[1]);
    if (pConnInfo->ppClientInfo[idx]->ClientStatus == 5) {
        AcceptClientIntoGame(pConnInfo, pVoid[1], pVoid[2], pVoid[3]);
    }
    return 4;
}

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

int MEDIUS_OBJMSG_SECTION(GetFreeNetObjectBlock) GetFreeNetObjectBlock(unsigned int nCount)
{
    int i;
    int k;
    int bFree;
    HDME conn;
    NetTypeClient *c;
    int start;
    if (nCount >= gObjectInterfacePtr->MaxObjects) return -1;
    conn = gObjectInterfacePtr->ConnInfo;
    if (!conn) return -1;
    for (i = 0; (unsigned int)i < gObjectInterfacePtr->MaxObjects - nCount; i++) {
        bFree = 1;
        for (k = 0; k < conn->MaxClients; k++) {
            c = NetIGetClient(conn, k);
            if (c) {
                start = c->NetObjectBufferStart;
                if (i >= start && i < start + c->NetObjectBufferCount) {
                    bFree = 0;
                    break;
                }
            }
        }
        if (bFree) {
            if (gObjectInterfacePtr->Objects[i] == 0) {
                for (k = i + 1; k < (int)(i + nCount); k++) {
                    if (gObjectInterfacePtr->Objects[k] != 0) {
                        bFree = 0;
                        break;
                    }
                }
                if (bFree) return i;
            }
        }
    }
    return -1;
}

extern int GetFreeNetObjectBlock(unsigned int nCount);
extern int FindFreeDataStreamBlock(unsigned int nCount);
void MEDIUS_OBJMSG_SECTION(AcceptClientIntoGame) AcceptClientIntoGame(HDME pConnInfo, int ClientIndex, int nObjects, int nStreams)
{
    NetSendMessageInParams in;
    NetSendMessageOutParams out;
    unsigned short data[2];
    int sm;
    int ord;
    unsigned int i;
    unsigned int order;
    NetTypeClient *c;
    NetTypeClientInfo *info;
    int v;

    if (!pConnInfo) return;
    if ((unsigned int)ClientIndex >= 0x100) return;
    NetIGetSessionMasterClientIndex(&sm, pConnInfo);
    if (sm == 0x100) return;
    if ((unsigned int)sm >= 0x100) return;
    if (!NetGetClientInfo(pConnInfo, ClientIndex)) return;
    if (pConnInfo->MyClientIndex != sm) return;
    if (NetIGetClient(pConnInfo, ClientIndex)) return;
    c = NetCreateClient(pConnInfo, ClientIndex);
    if (!c) return;
    if (nObjects) {
        v = (unsigned short)GetFreeNetObjectBlock(nObjects);
        c->NetObjectBufferStart = v;
        if (v != -1) c->NetObjectBufferCount = nObjects;
    }
    if (nStreams) {
        v = (unsigned short)FindFreeDataStreamBlock(nStreams);
        c->NetDataStreamStart = v;
        if (v != -1) c->NetDataStreamCount = nStreams;
    }
    data[0] = c->NetObjectBufferStart;
    data[1] = c->NetDataStreamStart;
    memset(&in, 0, 0x40);
    in.TransportFlags = 0x50;
    in.max_id = pConnInfo->MaxClients;
    in.MessageType = 9;
    in.MessageLength = 4;
    in.MessageData = (unsigned char *)data;
    in.ConnectionHandle = pConnInfo;
    in.TargetClient = ClientIndex;
    NetISendMessage(&in, &out, 0);
    i = 0;
    order = 0;
    do {
        info = NetGetClientInfo(pConnInfo, i);
        i++;
        if (info) {
            if (order < info->SMMigrateOrder) order = info->SMMigrateOrder;
        }
    } while (i < 0x100);
    order++;
    if (order > 0xFFFFFFE) order = 1;
    ord = order;
    info = NetGetClientInfo(pConnInfo, ClientIndex);
    if (info) info->SMMigrateOrder = ord;
    memset(&in, 0, 0x40);
    in.TransportFlags = 0x50;
    in.TargetClient = ClientIndex;
    in.max_id = pConnInfo->MaxClients;
    in.MessageType = 0x17;
    in.MessageLength = 4;
    in.MessageData = (unsigned char *)&ord;
    in.ConnectionHandle = pConnInfo;
    NetISendMessage(&in, &out, 0);
}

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

typedef struct {
    /* 0x00 */ unsigned char ClientIndex;
    /* 0x01 */ char pad1[7];
    /* 0x08 */ unsigned short ClientObjectIndex;
    /* 0x0A */ unsigned short NetObjectBufferStart;
    /* 0x0C */ unsigned short NetObjectBufferCount;
    /* 0x0E */ unsigned short NetDataStreamStart;
    /* 0x10 */ unsigned short NetDataStreamCount;
    /* 0x12 */ char pad12[4];
    /* 0x16 */ char Name[12];
} NetClientUpdateMsg;
extern NetTypeClient *NetCreateClient(HDME, int);
extern int NetClientJoins(HDME, int);
extern char *strcpy(char *, const char *);

int MEDIUS_OBJMSG_SECTION(ClientUpdatePacketHandler) ClientUpdatePacketHandler(HDME pConnInfo, int WorldID, int SourceClientIndex, void *pVoid)
{
    NetClientUpdateMsg *msg = pVoid;
    NetTypeClient *client;
    unsigned int ClientIndex;
    int st;
    if (pConnInfo == 0) {
        return 0x24;
    }
    if (pConnInfo->pMyClientInfo == 0) {
        return 0x24;
    }
    st = pConnInfo->pMyClientInfo->ClientStatus;
    if (st == 4 || st == 5) {
        ClientIndex = msg->ClientIndex;
        if (ClientIndex >= 0x100) return 0x24;
        {
            client = NetIGetClient(pConnInfo, ClientIndex);
            if (client == 0) {
                client = NetCreateClient(pConnInfo, ClientIndex);
                if (client == 0) {
                    return 0x24;
                }
            }
    client->ClientObjectIndex = msg->ClientObjectIndex;
    client->NetObjectBufferStart = msg->NetObjectBufferStart;
    client->NetObjectBufferCount = msg->NetObjectBufferCount;
    client->NetDataStreamStart = msg->NetDataStreamStart;
    client->NetDataStreamCount = msg->NetDataStreamCount;
    strcpy(client->Name, msg->Name);
    if (client->Time == 0) {
        NetClientJoins(pConnInfo, ClientIndex);
    }
        }
    }
    return 0x24;
}
