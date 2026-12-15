#include "common.h"
#include "LargeInt.h"

#define MEDIUS_LINT_SECTION(name) __attribute__((section(".medius_lint_" #name)))

// Retained assembly and compiled functions keep their original retail slots.
#if !defined(M2CTX) && !defined(PERMUTER) && !defined(ALLOW_NONMATCHING)
#undef INCLUDE_ASM
#define INCLUDE_ASM(FOLDER, NAME) \
    __asm__(".section .medius_lint_" #NAME ",\"ax\",@progbits\n" \
            ".set noat\n.set noreorder\n" \
            ".include \"" FOLDER "/" #NAME ".s\"\n" \
            ".set reorder\n.set at\n.text\n")
#endif

extern void *memset(void *pointer, int value, unsigned int size);
extern void *memcpy(void *destination, const void *source, unsigned int size);

void MEDIUS_LINT_SECTION(lintSetSmallValue) lintSetSmallValue(lint *pI, unsigned int value)
{
    memset(pI, 0, sizeof(lint));
    pI->data[0] = value;
}

int MEDIUS_LINT_SECTION(IsEven) IsEven(lint *pI)
{
    return !(pI->data[0] & 1);
}

int MEDIUS_LINT_SECTION(IsZero) IsZero(lint *pI)
{
    int i;

    for (i = 0; i < LINT_WORDS; i++) {
        if (pI->data[i]) return 0;
    }
    return 1;
}

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/rt_crypt/src/LargeInt", func_01EACF30);

void MEDIUS_LINT_SECTION(lintSetBit) lintSetBit(lint *pI, unsigned int nBit)
{
    pI->data[nBit >> 5] |= 1 << nBit;
}

void MEDIUS_LINT_SECTION(lintIncrement) lintIncrement(lint *pI, unsigned int value)
{
    unsigned int i;
    unsigned int *p = pI->data;

    i = 0;
    goto test;
loop:
    i++;
    p++;
test:
    if (i < LINT_WORDS) {
        if (i != 0) {
            *p += 1;
            if (*p != 0) return;
            goto loop;
        } else {
            *p += value;
            if (*p < value) goto loop;
        }
    }
}

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/rt_crypt/src/LargeInt", func_01EACFB0);

void MEDIUS_LINT_SECTION(MOD) MOD(lint *pResult, lint *pI1, lint *pI2)
{
    lint tmp;

    memcpy(&tmp, pI1, sizeof(lint));
    MODIP(&tmp, pI2);
    memcpy(pResult, &tmp, sizeof(lint));
}

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/rt_crypt/src/LargeInt", func_01EAD018);

void MEDIUS_LINT_SECTION(QRMOD) QRMOD(lint *pX, lint *pM, lint *pQ, lint *pR)
{
    lint m;
    unsigned int nR, nM, nM0;

    memcpy(&m, pM, sizeof(lint));
    memcpy(pR, pX, sizeof(lint));
    nR = lintGetBits(pR);
    nM = lintGetBits(&m);
    lintSetSmallValue(pQ, 0);
    nM0 = nM;
    if (nM < nR) {
        ShiftLeft(&m, nR - nM);
        nM = nR;
    }
    while (nR >= nM0) {
        if (nR < nM) {
            ShiftRight(&m, nM - nR);
            nM = nR;
        }
        if (IsNotSmaller(pR, &m)) {
            lintSubIP(pR, &m);
            nR = lintGetBits(pR);
            lintSetBit(pQ, nM - nM0);
        } else if (nM0 < nM) {
            ShiftRight(&m, 1);
            nM--;
        } else {
            break;
        }
    }
}

void MULT(lint *pResult, lint *pI1, lint *pI2);
void XMOD(lint *pResult, lint *pI1, lint *pI2, lint *pMod);

void MEDIUS_LINT_SECTION(EMOD) EMOD(lint *pResult, lint *pBase, lint *pExp, lint *pMod)
{
    lint x;
    lint r;
    lint tmp;
    unsigned int nBits;
    unsigned int k;
    unsigned int n;
    unsigned int mask;
    unsigned int *p;
    unsigned int w;

    mask = 1;
    nBits = lintGetBits(pExp);
    k = lintGetBits(pMod);
    if (IsZero(pMod)) {
        memcpy(pResult, pMod, sizeof(lint));
        return;
    }
    lintSetSmallValue(&r, 1);
    nBits--;
    ShiftLeft(&r, k);
    ShiftLeft(&r, k);
    lintSubIP(&r, pMod);
    QRMOD(&r, pMod, &r, &x);
    lintIncrement(&r, 1);
    MOD(&x, pBase, pMod);
    mask <<= nBits % 32;
    n = nBits;
    w = n / 32;
    if (n != 0) {
    p = (unsigned int *)(w * 4 + (int)pExp);
    do {
        mask >>= 1;
        if (mask == 0) {
            mask = 0x80000000;
            p--;
        }
        MULT(&tmp, &x, &x);
        memcpy(&x, &tmp, sizeof(lint));
        ShiftRight(&tmp, k);
        MULT(&tmp, &tmp, &r);
        ShiftRight(&tmp, k);
        MULT(&tmp, &tmp, pMod);
        lintSubIP(&x, &tmp);
        MODIP(&x, pMod);
        if (mask & *p) XMOD(&x, &x, pBase, pMod);
        n--;
    } while (n != 0);
    }
    memcpy(pResult, &x, sizeof(lint));
}

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/rt_crypt/src/LargeInt", func_01EAD358);

void EMOD(lint *pResult, lint *pBase, lint *pExp, lint *pMod);
void MontPro(lint *pResult, lint *pI1, lint *pI2, lint *pMod, unsigned int nInv);
extern char D_196608[];
extern char D_196670[];
extern void (*D_1693C8)(void);
void __assert(const char *, int, const char *);

void MEDIUS_LINT_SECTION(EMODM) EMODM(lint *pResult, lint *pBase, lint *pExp, lint *pMod)
{
    lint x;
    lint a;
    unsigned int nBits;
    unsigned int k;
    unsigned int n;
    unsigned int mask;
    unsigned int *p;
    unsigned int w;
    unsigned int m0;
    unsigned int inv;

    mask = 1;
    k = lintGetBits(pMod);
    nBits = lintGetBits(pExp);
    if (IsZero(pMod)) {
        __assert(D_196608, 0x5D9, D_196670);
        memcpy(pResult, pMod, sizeof(lint));
        return;
    }
    if (IsEven(pMod)) {
        __assert(D_196608, 0x5E3, D_196670);
        EMOD(pResult, pBase, pExp, pMod);
        return;
    }
    inv = pMod->data[0];
    m0 = inv;
    inv += ((inv + 2) & 4) << 1;
    inv *= 2 - m0 * inv;
    inv *= 2 - m0 * inv;
    inv *= 2 - m0 * inv;
    memcpy(&x, pBase, sizeof(lint));
    ShiftLeft(&x, k);
    inv = -inv;
    MODIP(&x, pMod);
    if (nBits == 0) {
        lintSetSmallValue(pResult, 1);
        return;
    }
    nBits--;
    memcpy(&a, &x, sizeof(lint));
    mask <<= nBits % 32;
    n = nBits;
    w = n / 32;
    if (n != 0) {
    p = (unsigned int *)(w * 4 + (int)pExp);
    do {
        mask >>= 1;
        if (mask == 0) {
            mask = 0x80000000;
            p--;
        }
        MontPro(&a, &a, &a, pMod, inv);
        if (mask & *p) MontPro(&a, &a, &x, pMod, inv);
        if (D_1693C8) D_1693C8();
        n--;
    } while (n != 0);
    }
    lintSetSmallValue(&x, 1);
    MontPro(&a, &a, &x, pMod, inv);
    memcpy(pResult, &a, sizeof(lint));
}

