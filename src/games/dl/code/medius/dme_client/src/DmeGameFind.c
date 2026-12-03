#include "common.h"

#define MEDIUS_GAMEFIND_SECTION(name) __attribute__((section(".medius_gamefind_" #name)))

// Retained assembly and compiled functions keep their original retail slots.
#if !defined(M2CTX) && !defined(PERMUTER) && !defined(ALLOW_NONMATCHING)
#undef INCLUDE_ASM
#define INCLUDE_ASM(FOLDER, NAME) \
    __asm__(".section .medius_gamefind_" #NAME ",\"ax\",@progbits\n" \
            ".set noat\n.set noreorder\n" \
            ".include \"" FOLDER "/" #NAME ".s\"\n" \
            ".set reorder\n.set at\n.text\n")
#endif

typedef struct {
    /* 0x00 */ int Field0;
    /* 0x04 */ int Field4;
    /* 0x08 */ char pad08[0xB4 - 0x08];
    /* 0xB4 */ int FieldB4;
} NetLANFindRequest;

typedef struct {
    /* 0x00 */ int bReply;
    /* 0x04 */ char Reply[1];
} NetLANFindReply;

extern void (*mediusLANFindCallback)(NetLANFindRequest *, NetLANFindReply *);
extern int mediusLANFindReplyValue;
extern int SendLANFindReply(void *pReply, int a, int b);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/dme_client/src/DmeGameFind", LANFindGetMyPeerDesc);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/dme_client/src/DmeGameFind", LANFindPacketHandler);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/dme_client/src/DmeGameFind", LANFindResultsPacketHandler);

int MEDIUS_GAMEFIND_SECTION(SendLANFindResultsOnExchange) SendLANFindResultsOnExchange(NetLANFindRequest *pRequest, NetLANFindReply *pReply, int x)
{
    int v;
    pRequest->Field0 = x;
    v = mediusLANFindReplyValue;
    pReply->bReply = 1;
    pRequest->FieldB4 = v;
    if (mediusLANFindCallback) {
        mediusLANFindCallback(pRequest, pReply);
        if (pReply->bReply == 0) {
            return 0;
        }
    }
    return SendLANFindReply(pReply->Reply, pRequest->Field4, x);
}

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/dme_client/src/DmeGameFind", SendLANFindReply);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/dme_client/src/DmeGameFind", InitLANFindReply);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/dme_client/src/DmeGameFind", OnReceivedLANFindRequest);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/dme_client/src/DmeGameFind", OnReceivedLANFindReply);
