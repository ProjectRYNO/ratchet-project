#include "common.h"
#include "../../rt_util/rt_pack.h"

#define MEDIUS_DARGS_SECTION(name) __attribute__((section(".medius_dargs_" #name)))

// Retained assembly and compiled functions keep their original retail slots.
#if !defined(M2CTX) && !defined(PERMUTER) && !defined(ALLOW_NONMATCHING)
#undef INCLUDE_ASM
#define INCLUDE_ASM(FOLDER, NAME) \
    __asm__(".section .medius_dargs_" #NAME ",\"ax\",@progbits\n" \
            ".set noat\n.set noreorder\n" \
            ".include \"" FOLDER "/" #NAME ".s\"\n" \
            ".set reorder\n.set at\n.text\n")
#endif

typedef unsigned short MediusDFieldId;
typedef unsigned int MediusDFieldMask;

typedef struct { // 0x1C
    /* 0x00 */ MediusDFieldId fieldId;
    /* 0x04 */ int rt_typeId;
    /* 0x08 */ void *constraint;
    /* 0x0C */ int (*check)(void *pFieldData, void *constraint);
    /* 0x10 */ unsigned int size;
    /* 0x14 */ int (*pack)(int mode, RT_PACK_BUFFER *buffer, void *pFieldData);
    /* 0x18 */ unsigned int numElem;
} MediusDFieldDef;

typedef struct { // 0x10
    /* 0x0 */ unsigned int metaTypeId;
    /* 0x4 */ unsigned short numFields;
    /* 0x8 */ MediusDFieldDef **fieldDef;
    /* 0xC */ MediusDFieldMask fieldMask;
} MediusDMetaType;

typedef struct { // 0x14
    /* 0x00 */ RT_PACK_BUFFER *buffer;
    /* 0x04 */ MediusDMetaType *pMetaType;
    /* 0x08 */ unsigned int shadowMask;
    /* 0x0C */ unsigned int fieldMask;
    /* 0x10 */ MediusDFieldId firstId;
} MediusDArgList;

MediusDFieldId FindFirstFieldId_(MediusDArgList *pArgList);
MediusDFieldDef *GetTopFieldDef_(MediusDArgList *pArgList);

typedef struct { // 0x8
    /* 0x0 */ MediusDFieldDef *def;
    /* 0x4 */ void *pFieldData;
} MediusDField;
typedef struct { // 0xC
    /* 0x0 */ MediusDMetaType *(*create)();
    /* 0x4 */ void (*destroy)();
    /* 0x8 */ MediusDField (*getThisField)(MediusDMetaType *pMetaType, MediusDFieldId id, void *pFieldData);
} MediusDMetaTypeInterface;
extern const MediusDMetaTypeInterface MediusDMetaType_I;
int FlushField_(MediusDArgList *pArgList, MediusDField field);

int MEDIUS_DARGS_SECTION(construct) construct(void *memory, RT_PACK_BUFFER *pMsg, MediusDMetaType *pMetaType, MediusDFieldMask fieldMask)
{
    int result = -0x15;
    if (memory && pMsg && pMetaType) {
        MediusDArgList *pArgList = (MediusDArgList *)memory;
        pArgList->fieldMask = fieldMask;
        pArgList->buffer = pMsg;
        pArgList->pMetaType = pMetaType;
        pArgList->shadowMask = fieldMask;
        pArgList->firstId = 0;
        result = 0;
    }
    return result;
}

int MEDIUS_DARGS_SECTION(destruct) destruct(MediusDArgList *pArgList)
{
    int result = -0x15;
    if (pArgList) {
        pArgList->fieldMask = 0;
        pArgList->pMetaType = 0;
        pArgList->buffer = 0;
        pArgList->firstId = 0xFFFF;
        result = 0;
    }
    return result;
}

MediusDFieldId MEDIUS_DARGS_SECTION(FindFirstFieldId_) FindFirstFieldId_(MediusDArgList *pArgList)
{
    MediusDFieldId id;
    unsigned int mask;
    if (pArgList == 0) return 0xFFFF;
    mask = pArgList->fieldMask;
    for (id = pArgList->firstId; id < 32; id++) {
        unsigned int bits = mask >> id;
        if (bits & 1) {
            pArgList->firstId = id;
            return id;
        }
        if (bits == 0) return 0xFFFF;
    }
    pArgList->firstId = 0xFFFF;
    return 0xFFFF;
}

MediusDFieldId MEDIUS_DARGS_SECTION(getTopFieldId) getTopFieldId(MediusDArgList *pArgList)
{
    MediusDFieldId id = 0xFFFF;
    if (pArgList) id = FindFirstFieldId_(pArgList);
    return id;
}

MediusDFieldDef *MEDIUS_DARGS_SECTION(GetTopFieldDef_) GetTopFieldDef_(MediusDArgList *pArgList)
{
    MediusDFieldId id;
    if (pArgList == 0) return 0;
    id = FindFirstFieldId_(pArgList);
    if (id == 0xFFFF) return 0;
    return pArgList->pMetaType->fieldDef[id];
}

int MEDIUS_DARGS_SECTION(getTopTypeId) getTopTypeId(MediusDArgList *pArgList)
{
    MediusDFieldDef *def = GetTopFieldDef_(pArgList);
    if (def == 0) return 0;
    return def->rt_typeId;
}

typedef struct { // 0x1C, based at 0x00199018 (MediusDField_I is the print slot at +0x18)
    /* 0x00 */ MediusDFieldId (*getFieldId)(MediusDField *f);
    /* 0x04 */ unsigned int (*getTypeId)(MediusDField *f);
    /* 0x08 */ unsigned int (*getSize)(MediusDField *f);
    /* 0x0C */ int (*copy)(MediusDField *dst, MediusDField *src);
    /* 0x10 */ int (*get)(MediusDField *f, void *buf, unsigned int size);
    /* 0x14 */ int (*set)(MediusDField *f, void *data, unsigned int size);
    /* 0x18 */ int (*print)(MediusDField *f);
} MediusDFieldInterface;
extern const MediusDFieldInterface D_199018;
#define MEDIUS_DFIELD_I D_199018

static __inline__ int UnpackField_(RT_PACK_BUFFER *buffer, MediusDField *pField)
{
    MediusDField field;
    int numElem = pField->def->numElem;
    unsigned int size = pField->def->size;
    int i;
    if (numElem >= 2) size /= numElem;
    field = *pField;
    for (i = 0; i < numElem; i++) {
        if (!pField->def->pack(2, buffer, field.pFieldData)) return 0;
        if (!pField->def->check(pField->pFieldData, pField->def->constraint)) {
            MEDIUS_DFIELD_I.print(pField);
            return 0;
        }
        field.pFieldData = (char *)field.pFieldData + size;
    }
    return 1;
}

static __inline__ int PackField_(RT_PACK_BUFFER *buffer, MediusDField *pField)
{
    MediusDField field;
    int numElem = pField->def->numElem;
    unsigned int size = pField->def->size;
    int i;
    if (numElem >= 2) size /= numElem;
    field = *pField;
    for (i = 0; i < numElem; i++) {
        if (!pField->def->check(pField->pFieldData, pField->def->constraint)) {
            MEDIUS_DFIELD_I.print(pField);
            return 0;
        }
        if (!pField->def->pack(1, buffer, field.pFieldData)) return 0;
        field.pFieldData = (char *)field.pFieldData + size;
    }
    return 1;
}

typedef struct MediusDType_ MediusDType;
typedef struct { // 0x40, based at 0x001994A8 (MediusDType_I is the getMask slot at +0x28)
    /* 0x00 */ void *create;
    /* 0x04 */ void *destroy;
    /* 0x08 */ MediusDField (*getField)(MediusDType *pType, unsigned short fieldIndex, void *pObjData);
    /* 0x0C */ MediusDField (*findField)(MediusDType *pType, MediusDFieldId fieldId, void *pObjData);
    /* 0x10 */ void *getThisField;
    /* 0x14 */ MediusDFieldId (*getFieldId)(MediusDType *pType, unsigned short fieldIndex);
    /* 0x18 */ void *getFieldIndex;
    /* 0x1C */ unsigned short (*getNumFields)(MediusDType *pType);
    /* 0x20 */ void *getObjectSize;
    /* 0x24 */ void *getObjectDataSize;
    /* 0x28 */ MediusDFieldMask (*getMask)(MediusDType *pType);
    /* 0x2C */ void *getMaskFromList;
    /* 0x30 */ void *createMask;
    /* 0x34 */ MediusDMetaType *(*getMetaType)(MediusDType *pType);
    /* 0x38 */ MediusDFieldMask (*getMetaMask)(MediusDType *pType);
} MediusDTypeInterface;
extern const MediusDTypeInterface D_1994A8;

int MEDIUS_DARGS_SECTION(popField) popField(MediusDArgList *pArgList, MediusDField *pField)
{
    MediusDFieldId id;
    if (pArgList == 0) return -0x15;
    id = FindFirstFieldId_(pArgList);
    if (id == 0xFFFF) return -0xC;
    if (pField->def->fieldId != id) return -0xC;
    if (!UnpackField_(pArgList->buffer, pField)) return -0x15;
    pArgList->fieldMask &= ~(1 << pField->def->fieldId);
    return 0;
}

int MEDIUS_DARGS_SECTION(popFieldData) popFieldData(MediusDArgList *pArgList, void *pFieldData, unsigned int size)
{
    MediusDField field;
    MediusDMetaType *pMetaType;
    MediusDFieldId id;
    field.pFieldData = pFieldData;
    if (pFieldData == 0) return -0x15;
    if (size == 0) return -0x15;
    if (pArgList == 0) return -0x15;
    pMetaType = pArgList->pMetaType;
    if (pMetaType == 0) return -0x15;
    id = FindFirstFieldId_(pArgList);
    if (id == 0xFFFF) return -0xC;
    field.def = pMetaType->fieldDef[id];
    if (field.def->rt_typeId == 0xB) {
        if (size < field.def->size) return -0x15;
    } else if (field.def->size != size) return -0x15;
    if (!UnpackField_(pArgList->buffer, &field)) return -0x15;
    pArgList->fieldMask &= ~(1 << field.def->fieldId);
    return 0;
}

int MEDIUS_DARGS_SECTION(pushField) pushField(MediusDArgList *pArgList, MediusDField *pField)
{
    MediusDFieldId id;
    unsigned int mask;
    if (pArgList == 0) return -0x15;
    id = pField->def->fieldId;
    mask = 0xFFFFFFFF >> (31 - id);
    if (id == 0xFFFF) return -0x15;
    if (pArgList->fieldMask & ~mask) return -0x15;
    if (!PackField_(pArgList->buffer, pField)) return -0x15;
    pArgList->fieldMask |= 1 << id;
    return 0;
}

int MEDIUS_DARGS_SECTION(pushRowData) pushRowData(MediusDArgList *pArgList, MediusDType *pType, MediusDFieldMask fieldMask, void *pRowData)
{
    MediusDField field;
    unsigned short numFields = D_1994A8.getNumFields(pType);
    unsigned short i;
    if (pArgList == 0) return -0x15;
    if (pType == 0) return -0x15;
    if (pRowData == 0) return -0x15;
    if (pArgList->pMetaType != D_1994A8.getMetaType(pType)) return -0x15;
    for (i = 0; i < numFields; i++) {
        if (fieldMask & (1 << D_1994A8.getFieldId(pType, i))) {
            field = D_1994A8.getField(pType, i, pRowData);
            pushField(pArgList, &field);
        }
    }
    return 0;
}

int MEDIUS_DARGS_SECTION(FlushField_) FlushField_(MediusDArgList *pArgList, MediusDField field)
{
    field.pFieldData = __builtin_alloca(MEDIUS_DFIELD_I.getSize(&field));
    if (pArgList == 0) return 0;
    if (UnpackField_(pArgList->buffer, &field)) return 1;
    return 0;
}

int MEDIUS_DARGS_SECTION(MediusDArgList_popRowData) MediusDArgList_popRowData(MediusDArgList *pArgList, MediusDType *pType, void *pRowData)
{
    MediusDField field;
    MediusDFieldId id;
    if (pArgList == 0) return -0x15;
    if (pType == 0) return -0x15;
    if (pRowData == 0) return -0x15;
    if (pArgList->pMetaType != D_1994A8.getMetaType(pType)) return -0x15;
    while ((id = getTopFieldId(pArgList)) != 0xFFFF) {
        field = D_1994A8.findField(pType, id, pRowData);
        if (field.def != 0) {
            popField(pArgList, &field);
        } else {
            field = MediusDMetaType_I.getThisField(pArgList->pMetaType, id, 0);
            if (!FlushField_(pArgList, field)) return -0x15;
            pArgList->fieldMask &= ~(1 << id);
        }
    }
    return 0;
}

unsigned short MEDIUS_DARGS_SECTION(getNumArguments) getNumArguments(MediusDArgList *pArgList)
{
    unsigned short count = 0;
    unsigned int bits;
    unsigned int m;
    if (pArgList) {
        m = pArgList->fieldMask;
        bits = (m & 0x55555555) + ((m >> 1) & 0x55555555);
        bits = (bits & 0x33333333) + ((bits >> 2) & 0x33333333);
        bits = (bits & 0x0F0F0F0F) + ((bits >> 4) & 0x0F0F0F0F);
        bits = (bits & 0x00FF00FF) + ((bits >> 8) & 0x00FF00FF);
        bits = (bits & 0xFFFF) + (bits >> 16);
        count = bits;
    }
    return count;
}

unsigned int MEDIUS_DARGS_SECTION(getObjectSize) getObjectSize(void)
{
    return sizeof(MediusDArgList);
}

void MEDIUS_DARGS_SECTION(rewindMask) rewindMask(MediusDArgList *pArgList)
{
    if (pArgList) {
        pArgList->firstId = 0;
        pArgList->fieldMask = pArgList->shadowMask;
    }
}

int MEDIUS_DARGS_SECTION(flush) flush(MediusDArgList *pArgList)
{
    MediusDFieldId id;
    MediusDField field;
    if (pArgList == 0) return -0x15;
    id = FindFirstFieldId_(pArgList);
    while (id != 0xFFFF && pArgList->fieldMask) {
        field = MediusDMetaType_I.getThisField(pArgList->pMetaType, id, 0);
        if (FlushField_(pArgList, field) == 0) return -0x15;
        pArgList->fieldMask &= ~(1 << id);
        id = FindFirstFieldId_(pArgList);
    }
    return 0;
}

int MEDIUS_DARGS_SECTION(MediusDArgList_print) MediusDArgList_print(MediusDArgList *pArgList)
{
    return -0x14;
}
