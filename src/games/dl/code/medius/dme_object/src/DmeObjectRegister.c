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

// One registered field: 0x20-byte entries in MediusObjectLocals.FieldArr. A Type of 0x10 or
// more names a child structure, Structs[Type - 0x10].
typedef struct RField { // 0x20
    /* 0x00 */ int Offset;
    /* 0x04 */ int ElemSize;
    /* 0x08 */ int Count;
    /* 0x0C */ int Type;
    /* 0x10 */ int Interval;
    /* 0x14 */ int bUpdate;
    /* 0x18 */ char pad18[4];
    /* 0x1C */ int Bits;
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
    /* 0x114 */ char pad114[4];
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

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/dme_object/src/DmeObjectRegister", NetIRegisterObjectStart);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/dme_object/src/DmeObjectRegister", NetIObjectField);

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

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/dme_object/src/DmeObjectRegister", NetIRegisterStructure);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/dme_object/src/DmeObjectRegister", NetIRegisterObjectFilter);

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
