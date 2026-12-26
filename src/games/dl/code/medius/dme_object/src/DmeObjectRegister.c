#include "common.h"

#define MEDIUS_OBJREG_SECTION(name) __attribute__((section(".medius_objreg_" #name)))

// Retained assembly and compiled functions keep their original retail slots.
#if !defined(M2CTX) && !defined(PERMUTER) && !defined(ALLOW_NONMATCHING)
#undef INCLUDE_ASM
#define INCLUDE_ASM(FOLDER, NAME) \
    __asm__(".section .medius_objreg_" #NAME ",\"ax\",@progbits\n" \
            ".set noat\n.set noreorder\n" \
            ".include \"" FOLDER "/" #NAME ".s\"\n" \
            ".set reorder\n.set at\n.text\n")
#endif

typedef struct { // 0x10
    /* 0x0 */ unsigned int MinUpdateInterval;
    /* 0x4 */ int ErrorThresholdType;
    /* 0x8 */ union {
        /* 0x8 */ float ErrorThresholdMagnitude;
        /* 0x8 */ int (*pfThresholdCallback)(void);
    } ThresholdData;
    /* 0xc */ char TransportFlags;
} NetTypeBroadcastSchedule;

// One registered field: 0x20-byte entries in MediusObjectLocals.FieldArr. A Type of 0x10 or
// more names a child structure, Structs[Type - 0x10].
typedef struct RField { // 0x20
    /* 0x00 */ int Offset;
    /* 0x04 */ int ElemSize;
    /* 0x08 */ int Count;
    /* 0x0C */ int Type;
    /* 0x10 */ NetTypeBroadcastSchedule UpdateSchedule;
} RField;

typedef struct RStruct { // 0x30
    /* 0x00 */ char pad0[4];
    /* 0x04 */ int nFields;
    /* 0x08 */ char Name[0x20];
    /* 0x28 */ RField **Fields;
    /* 0x2C */ int *Offsets;
} RStruct;

typedef struct {
    /* 0x000 */ char pad000[0xF8];
    /* 0x0F8 */ unsigned int MaxStructures;
    /* 0x0FC */ unsigned int MaxFieldsPerStructure;
    /* 0x100 */ unsigned int MaxObjects;
    /* 0x104 */ unsigned int MaxFilters;
    /* 0x108 */ unsigned int MaxDataStreamTypes;
    /* 0x10C */ unsigned int MaxDataStreams;
    /* 0x110 */ unsigned int nStructures;
    /* 0x114 */ int NetFieldCount;
    /* 0x118 */ unsigned int nFilters;
    /* 0x11C */ unsigned int nDataStreamTypes;
    /* 0x120 */ char pad120[0x158 - 0x120];
    /* 0x158 */ void **CreationCallbacks;
    /* 0x15C */ void **UpdateCallbacks;
    /* 0x160 */ void **DeletionCallbacks;
    /* 0x164 */ char pad164[4];
    /* 0x168 */ RField *FieldArr;
    /* 0x16C */ RStruct *Structs;
    /* 0x170 */ void **DataStreamCallbacks0;
    /* 0x174 */ void **DataStreamCallbacks1;
    /* 0x178 */ void **DataStreamCallbacks2;
} MediusObjectLocals;

extern MediusObjectLocals *gObjectInterfacePtr;

void RegisterChildStructure(RStruct *dst, RStruct *src, int base);

extern int mediusStubCodecHandle;
extern int D_169B38;
extern int *net_class_field_indices;
extern char mediusObjectLocals[];
int rt_memory_allocate_init_zero(void **p, unsigned long size);
extern int NetMapRtError(int rtError);
typedef struct { void *pfFilter; void *pFilterData; } RFilter;
typedef struct { unsigned int Index; char *Flags; } RFH;
typedef struct {
    char pad0[0x104];
    unsigned int MaxFilters;
    char pad108[0x118 - 0x108];
    unsigned int nFilters;
    char pad11C[0x164 - 0x11C];
    RFilter *Filters;
} RFilterView;
extern char *strncpy(char *, const char *, unsigned int);
extern int rt_memory_free(void **p);


int MEDIUS_OBJREG_SECTION(NetIRegisterObjectStart) NetIRegisterObjectStart(void)
{
    if (gObjectInterfacePtr->nStructures >= gObjectInterfacePtr->MaxStructures) {
        return 8;
    }
    D_169B38 = 0;
    NetMapRtError(rt_memory_allocate_init_zero((void **)(mediusObjectLocals + 0x180), gObjectInterfacePtr->MaxFieldsPerStructure * 4));
    mediusStubCodecHandle = mediusStubCodecHandle;
}


int MEDIUS_OBJREG_SECTION(NetIObjectField) NetIObjectField(int *FieldIndex, int FieldOffset, int ElementSize, int DataType, int ElementCount, NetTypeBroadcastSchedule *UpdateSchedule) {
    int total_size;
    unsigned int i;
    unsigned int n;
    unsigned int cnt;
    RField *field;
    RField *prev_field;

    total_size = 0;
    if (FieldIndex == 0) {
        return 0x17;
    }
    if (FieldOffset < 0) {
        return 0x17;
    }
    if (ElementSize <= 0) {
        return 0x17;
    }
    if (ElementCount <= 0) {
        return 0x17;
    }
    cnt = gObjectInterfacePtr->MaxFieldsPerStructure;
    if (D_169B38 >= cnt) {
        return 8;
    }
    n = gObjectInterfacePtr->NetFieldCount;
    if (n >= gObjectInterfacePtr->MaxStructures * cnt) {
        return 8;
    }
    for (i = 0; i < D_169B38; i++) {
        prev_field = &gObjectInterfacePtr->FieldArr[n - D_169B38 + i];
        total_size += prev_field->ElemSize * prev_field->Count;
    }
    total_size += ElementSize * ElementCount;
    if ((unsigned int)total_size >= 0x1DB) {
        return 0x1F;
    }
    field = gObjectInterfacePtr->FieldArr + gObjectInterfacePtr->NetFieldCount;
    if (field == 0) {
        return 0xA;
    }
    field->Offset = FieldOffset;
    field->ElemSize = ElementSize;
    field->Type = DataType;
    field->Count = ElementCount;
    if (UpdateSchedule != 0) {
        field->UpdateSchedule = *UpdateSchedule;
    }
    net_class_field_indices[D_169B38] = gObjectInterfacePtr->NetFieldCount;
    *FieldIndex = D_169B38;
    D_169B38++;
    gObjectInterfacePtr->NetFieldCount++;
    return 0;
}


void MEDIUS_OBJREG_SECTION(RegisterChildStructure) RegisterChildStructure(RStruct *dst, RStruct *src, int base)
{
    int i, j;
    RField *f;
    if (dst == 0) return;
    if (src == 0) return;
    for (i = 0; i < src->nFields; i++) {
        f = src->Fields[i];
        if (f->Type >= 0x10) {
            if (dst->nFields >= gObjectInterfacePtr->MaxFieldsPerStructure) return;
            for (j = 0; j < f->Count; j++) {
                RegisterChildStructure(dst, &gObjectInterfacePtr->Structs[f->Type - 0x10], base + f->Offset);
            }
        } else {
            dst->Offsets[dst->nFields] = base + f->Offset;
            dst->Fields[dst->nFields] = f;
            dst->nFields++;
        }
    }
}

int MEDIUS_OBJREG_SECTION(NetIRegisterStructure) NetIRegisterStructure(int *pIndex, char *Name, int nFields)
{
    unsigned int i = 0;
    RStruct *s;
    RField *f;
    unsigned int j;
    if (pIndex == 0) return 0x17;
    if (Name == 0) return 0x17;
    if (nFields <= 0) return 0x17;
    if (gObjectInterfacePtr->nStructures >= gObjectInterfacePtr->MaxStructures) return 8;
    s = &gObjectInterfacePtr->Structs[gObjectInterfacePtr->nStructures];
    if (s == 0) return 0xA;
    *(int *)s->pad0 = nFields;
    s->nFields = 0;
    strncpy(s->Name, Name, 0x20);
    for (; i < D_169B38; i++) {
        if (s->nFields >= gObjectInterfacePtr->MaxFieldsPerStructure) return 8;
        f = &gObjectInterfacePtr->FieldArr[(*(int **)(mediusObjectLocals + 0x180))[i]];
        if (f != 0) {
            if (f->Type >= 0x10) {
                for (j = 0; j < f->Count; j++) {
                    RegisterChildStructure(s, &gObjectInterfacePtr->Structs[f->Type - 0x10], f->Offset);
                }
            } else {
                s->Offsets[s->nFields] = f->Offset;
                s->Fields[s->nFields] = f;
                s->nFields++;
            }
        }
    }
    *pIndex = gObjectInterfacePtr->nStructures;
    gObjectInterfacePtr->nStructures++;
    rt_memory_free((void **)(mediusObjectLocals + 0x180));
    return 0;
}

int MEDIUS_OBJREG_SECTION(NetIRegisterObjectFilter) NetIRegisterObjectFilter(RFilter *pFilter, RFH *pFilterIndex)
{
    void *pf;
    void *d;
    unsigned int n;
    RFilterView *p;
    if (pFilter == 0) {
        return 0x17;
    }
    if (pFilterIndex == 0) {
        return 0x17;
    }
    pf = pFilter->pfFilter;
    if (pf == 0) {
        return 0x17;
    }
    p = (RFilterView *)gObjectInterfacePtr;
    n = p->nFilters;
    if (n >= p->MaxFilters) {
        return 0x13;
    }
    pFilterIndex->Index = n;
    d = pFilter->pFilterData;
    p->Filters[n].pfFilter = pf;
    p->Filters[n].pFilterData = d;
    p->nFilters++;
    pFilterIndex->Flags = 0;
    return 0;
}

int MEDIUS_OBJREG_SECTION(NetIRegisterRemoteObjectCallback) NetIRegisterRemoteObjectCallback(unsigned int NetStructureIndex, void *ObjectCreationCallback, void *ObjectUpdateCallback, void *ObjectDeletionCallback)
{
    if (NetStructureIndex >= gObjectInterfacePtr->MaxStructures) {
        return 0x17;
    }
    gObjectInterfacePtr->CreationCallbacks[NetStructureIndex] = ObjectCreationCallback;
    gObjectInterfacePtr->UpdateCallbacks[NetStructureIndex] = ObjectUpdateCallback;
    gObjectInterfacePtr->DeletionCallbacks[NetStructureIndex] = ObjectDeletionCallback;
    return 0;
}

int MEDIUS_OBJREG_SECTION(NetIRegisterDataStream) NetIRegisterDataStream(int *pDataStreamType, void *pCallback0, void *pCallback1, void *pCallback2)
{
    if (gObjectInterfacePtr->nDataStreamTypes >= gObjectInterfacePtr->MaxDataStreamTypes) {
        return 0x16;
    }
    if (pDataStreamType == 0) {
        return 0x17;
    }
    *pDataStreamType = -1;
    gObjectInterfacePtr->DataStreamCallbacks0[gObjectInterfacePtr->nDataStreamTypes] = pCallback0;
    gObjectInterfacePtr->DataStreamCallbacks1[gObjectInterfacePtr->nDataStreamTypes] = pCallback1;
    gObjectInterfacePtr->DataStreamCallbacks2[gObjectInterfacePtr->nDataStreamTypes] = pCallback2;
    *pDataStreamType = gObjectInterfacePtr->nDataStreamTypes;
    gObjectInterfacePtr->nDataStreamTypes++;
    return 0;
}
