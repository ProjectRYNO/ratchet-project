#include "common.h"

#define MEDIUS_RSA2048_SECTION(name) __attribute__((section(".medius_rsa2048_" #name)))

// Retained assembly and compiled functions keep their original retail slots.
#if !defined(M2CTX) && !defined(PERMUTER) && !defined(ALLOW_NONMATCHING)
#undef INCLUDE_ASM
#define INCLUDE_ASM(FOLDER, NAME) \
    __asm__(".section .medius_rsa2048_" #NAME ",\"ax\",@progbits\n" \
            ".set noat\n.set noreorder\n" \
            ".include \"" FOLDER "/" #NAME ".s\"\n" \
            ".set reorder\n.set at\n.text\n")
#endif

extern void *memset(void *pointer, int value, unsigned int size);
extern void EMODM(unsigned char *pResult, unsigned char *pBase, unsigned char *pExp, unsigned char *pMod);

void MEDIUS_RSA2048_SECTION(RSA2048Encrypt) RSA2048Encrypt(unsigned char *pMod, unsigned int nMod, unsigned int nExp, unsigned char *pData, unsigned int nData)
{
    unsigned char exp[0x200];
    unsigned char mod[0x200];
    unsigned char base[0x200];
    unsigned char result[0x200];
    unsigned int i;
    unsigned char *s;
    unsigned char *d;
    unsigned char *m;

    memset(exp, 0, sizeof(exp));
    memset(mod, 0, sizeof(mod));
    memset(base, 0, sizeof(base));
    memset(result, 0, sizeof(result));
    *(unsigned int *)exp = nExp;
    m = pMod;
    d = mod + nMod;
    for (i = 0; i < nMod; i++) *--d = *m++;
    s = pData;
    d = base + nData;
    for (i = 0; i < nData; i++) *--d = *s++;
    EMODM(result, base, exp, mod);
    s = pData;
    d = result + nData;
    for (i = 0; i < nData; i++) *s++ = *--d;
}
