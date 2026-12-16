#include "common.h"

#define MEDIUS_DFIELD_SECTION(name) __attribute__((section(".medius_dfield_" #name)))

// Retained assembly and compiled functions keep their original retail slots.
#if !defined(M2CTX) && !defined(PERMUTER) && !defined(ALLOW_NONMATCHING)
#undef INCLUDE_ASM
#define INCLUDE_ASM(FOLDER, NAME) \
    __asm__(".section .medius_dfield_" #NAME ",\"ax\",@progbits\n" \
            ".set noat\n.set noreorder\n" \
            ".include \"" FOLDER "/" #NAME ".s\"\n" \
            ".set reorder\n.set at\n.text\n")
#endif

typedef struct { // 0x1C
    /* 0x00 */ unsigned short fieldId;
    /* 0x04 */ int rt_typeId;
    /* 0x08 */ void *constraint;
    /* 0x0C */ void *check;
    /* 0x10 */ unsigned int size;
    /* 0x14 */ void *pack;
    /* 0x18 */ unsigned int numElem;
} MediusDFieldDef;

typedef struct { // 0x8
    /* 0x0 */ MediusDFieldDef *def;
    /* 0x4 */ void *pFieldData;
} MediusDField;
unsigned int getSize(MediusDField *f);
extern void PrintTypeId(unsigned int typeId);
void PrintValueByTypeId_(unsigned int typeId, void *data);

unsigned short MEDIUS_DFIELD_SECTION(getFieldId) getFieldId(MediusDField *f)
{
    MediusDFieldDef *d;
    if (!f) return 0;
    d = f->def;
    return d->fieldId;
}

unsigned int MEDIUS_DFIELD_SECTION(getTypeId) getTypeId(MediusDField *f)
{
    MediusDFieldDef *d;
    if (!f) return 0;
    d = f->def;
    return d->rt_typeId;
}

unsigned int MEDIUS_DFIELD_SECTION(getSize) getSize(MediusDField *f)
{
    unsigned int r = 0;
    if (f && f->def) r = f->def->size;
    return r;
}

void *memcpy(void *, const void *, unsigned int);

int MEDIUS_DFIELD_SECTION(copy) copy(MediusDField *dst, MediusDField *src)
{
    MediusDFieldDef *d;
    if (!dst) return -0x15;
    if (!src) return -0x15;
    d = dst->def;
    if (!d) return -0x15;
    if (d != src->def) return -0x15;
    if (!dst->pFieldData) return -0x15;
    if (!src->pFieldData) return -0x15;
    if (!d->size) return -0x15;
    memcpy(dst->pFieldData, src->pFieldData, d->size);
    return 0;
}

int MEDIUS_DFIELD_SECTION(get) get(MediusDField *f, void *buf, unsigned int size)
{
    MediusDFieldDef *d;
    if (!f) return -0x15;
    if (!buf) return -0x15;
    d = f->def;
    if (!d) return -0x15;
    if (!f->pFieldData) return -0x15;
    if (!d->size) return -0x15;
    if (d->rt_typeId == 0xB) {
        if (size < d->size) return -0x15;
    } else if (d->size != size) return -0x15;
    memcpy(buf, f->pFieldData, size);
    return 0;
}

int MEDIUS_DFIELD_SECTION(set) set(MediusDField *f, void *data, unsigned int size)
{
    MediusDFieldDef *d;
    if (!f) return -0x15;
    if (!data) return -0x15;
    d = f->def;
    if (!d) return -0x15;
    if (!f->pFieldData) return -0x15;
    if (!d->size) return -0x15;
    if (d->size != size) return -0x15;
    memcpy(f->pFieldData, data, size);
    return 0;
}

void MEDIUS_DFIELD_SECTION(PrintValueByTypeId_) PrintValueByTypeId_(unsigned int typeId, void *data)
{
}

int MEDIUS_DFIELD_SECTION(print) print(MediusDField *f)
{
    if (!f) return -0x15;
    if (!f->pFieldData) return -0x15;
    {
        unsigned int id = f->def->rt_typeId;
        if (f->def->numElem >= 2) {
            PrintTypeId(id);
            PrintValueByTypeId_(id, f->pFieldData);
        } else {
            PrintTypeId(id);
            PrintValueByTypeId_(id, f->pFieldData);
        }
    }
    return 0;
}
