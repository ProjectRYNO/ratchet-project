#include "common.h"

#define MEDIUS_DMETOKEN_SECTION(name) __attribute__((section(".medius_dmetoken_" #name)))

// Retained assembly and compiled functions keep their original retail slots.
#if !defined(M2CTX) && !defined(PERMUTER) && !defined(ALLOW_NONMATCHING)
#undef INCLUDE_ASM
#define INCLUDE_ASM(FOLDER, NAME) \
    __asm__(".section .medius_dmetoken_" #NAME ",\"ax\",@progbits\n" \
            ".set noat\n.set noreorder\n" \
            ".include \"" FOLDER "/" #NAME ".s\"\n" \
            ".set reorder\n.set at\n.text\n")
#endif

typedef struct {
    unsigned short PeerIndex;
    unsigned short pad2;
} TokenEntry;
typedef struct {
    int Active;
    unsigned int Count;
    TokenEntry *Entries;
} TokenList;
typedef struct {
    char pad0[0x40C];
    TokenList *pTokenList;
    char pad410[0x64];
    void *pP2P;
    char pad478[0x28];
    int f4A0;
} NetTypeConnectionInfo;
extern char *gP2PInterfacePtr;
extern void *memset(void *, int, unsigned int);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/dme_client/src/DmeToken", HostProcessTokenMessage);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/dme_client/src/DmeToken", TokenEvent);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/dme_client/src/DmeToken", TokenHostEvent);

void MEDIUS_DMETOKEN_SECTION(TokenNotifyEvent) TokenNotifyEvent(NetTypeConnectionInfo *pConnInfo, int Event)
{
    unsigned char mask[0x7F];
    unsigned short MyPeer;
    unsigned short i;
    unsigned char byteIdx;
    int first;
    int started;
    int rel;
    int err;

    if (pConnInfo->f4A0 == 0) return;
    if (pConnInfo->pTokenList->Active == 0) return;
    memset(mask, 0, 0x7F);
    byteIdx = 0;
    first = 0;
    started = 0;
    err = (*(int (**)(void *, unsigned short *))(gP2PInterfacePtr + 0x14))(pConnInfo->pP2P, &MyPeer);
    if (err != 0) return;
    for (i = 0; i < pConnInfo->pTokenList->Count; i++) {
        if (pConnInfo->pTokenList->Entries[i].PeerIndex == MyPeer) {
            if (!started) {
                first = i;
                started = 1;
            }
            rel = i - first;
            byteIdx = rel / 8;
            mask[byteIdx] |= 1 << (rel % 8);
        }
        if (started && i == first + 0x3F7) {
            started = 0;
            err = (*(int (**)(void *, int, int, void *, int, void *, int, int))(gP2PInterfacePtr + 0x80))(pConnInfo->pP2P, first, (byteIdx + 1) & 0xFF, mask, 0xB, &MyPeer, 1, Event & 0xFFFF);
            if (err != 0) return;
            memset(mask, 0, 0x7F);
        }
    }
    if (started) {
        (*(int (**)(void *, int, int, void *, int, void *, int, int))(gP2PInterfacePtr + 0x80))(pConnInfo->pP2P, first, (byteIdx + 1) & 0xFF, mask, 0xB, &MyPeer, 1, Event & 0xFFFF);
    }
}
