#include "common.h"

#define MEDIUS_KMCLIENT_SECTION(name) __attribute__((section(".medius_kmclient_" #name)))

// Retained assembly and compiled functions keep their original retail slots.
#if !defined(M2CTX) && !defined(PERMUTER) && !defined(ALLOW_NONMATCHING)
#undef INCLUDE_ASM
#define INCLUDE_ASM(FOLDER, NAME) \
    __asm__(".section .medius_kmclient_" #NAME ",\"ax\",@progbits\n" \
            ".set noat\n.set noreorder\n" \
            ".include \"" FOLDER "/" #NAME ".s\"\n" \
            ".set reorder\n.set at\n.text\n")
#endif

typedef struct { unsigned char key[64]; } MEDIUS_PUBLIC_KEY;
extern MEDIUS_PUBLIC_KEY D_16AC28;

int MEDIUS_KMCLIENT_SECTION(KM_GetMediusPublicKey) KM_GetMediusPublicKey(MEDIUS_PUBLIC_KEY *pKey)
{
    if (pKey) {
        *pKey = D_16AC28;
        do { } while (0);
        return 0;
    }
    return -1;
}
