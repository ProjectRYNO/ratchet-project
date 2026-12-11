#include "common.h"

#define MEDIUS_CLIENTMGR_SECTION(name) __attribute__((section(".medius_clientmgr_" #name)))

// Retained assembly and compiled functions keep their original retail slots.
#if !defined(M2CTX) && !defined(PERMUTER) && !defined(ALLOW_NONMATCHING)
#undef INCLUDE_ASM
#define INCLUDE_ASM(FOLDER, NAME) \
    __asm__(".section .medius_clientmgr_" #NAME ",\"ax\",@progbits\n" \
            ".set noat\n.set noreorder\n" \
            ".include \"" FOLDER "/" #NAME ".s\"\n" \
            ".set reorder\n.set at\n.text\n")
#endif

typedef struct NetConnInfo NetConnInfo;
typedef NetConnInfo *HDME;

typedef struct NetTypeClientInfo {
    unsigned char pad0[0xC];
    int ClientStatus;
} NetTypeClientInfo;

typedef struct {
    /* 0x000 */ char pad000[0x128];
    /* 0x128 */ int nClients;
    /* 0x12C */ char pad12C[0xC];
    /* 0x138 */ HDME pConnInfo;
} medius_ObjectInterface;

extern medius_ObjectInterface *gObjectInterfacePtr;
/* 0x001B6A50: client pointer table (256 entries) */
extern void **mediusClientTable;

extern void *DMEmalloc(unsigned int size);
extern void DmeFree(void **BlockPtr);
extern void *memset(void *, int, unsigned int);
extern HDME NetGetConnInfo(unsigned int ConnectionID);
extern NetTypeClientInfo *NetGetClientInfo(HDME pConnInfo, int ClientIndex);
void NetFreeClient(HDME pConnInfo, unsigned int ClientIndex);

void MEDIUS_CLIENTMGR_SECTION(NetInitializeClients) NetInitializeClients(void)
{
    mediusClientTable = DMEmalloc(0x400);
    if (gObjectInterfacePtr) {
        gObjectInterfacePtr->nClients = 0;
    }
    memset(mediusClientTable, 0, 0x400);
}

void *MEDIUS_CLIENTMGR_SECTION(NetIGetClient) NetIGetClient(HDME pConnInfo, unsigned int ClientIndex)
{
    if (gObjectInterfacePtr && pConnInfo && pConnInfo == gObjectInterfacePtr->pConnInfo && ClientIndex < 0x100 && mediusClientTable) {
        return mediusClientTable[ClientIndex];
    }
    return 0;
}

int MEDIUS_CLIENTMGR_SECTION(NetIGetClientStatus) NetIGetClientStatus(int *pStatus, HDME pConnInfo, unsigned int ClientIndex)
{
    NetTypeClientInfo *pInfo;
    if (pStatus == 0) {
        return 0x17;
    }
    *pStatus = 0;
    if (ClientIndex < 0x100) {
        pInfo = NetGetClientInfo(pConnInfo, ClientIndex);
        if (pInfo != 0) {
            *pStatus = pInfo->ClientStatus;
        }
        return 0;
    }
    return 8;
}

void *MEDIUS_CLIENTMGR_SECTION(NetCreateClient) NetCreateClient(HDME pConnInfo, unsigned int ClientIndex)
{
    if (ClientIndex >= 0x100) {
        return 0;
    }
    if (pConnInfo == 0) {
        return 0;
    }
    return mediusClientTable[ClientIndex] = DMEmalloc(0x24);
}

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/dme_object/src/ClientMgr", NetFreeClient);

void MEDIUS_CLIENTMGR_SECTION(NetFreeClients) NetFreeClients(HDME pConnInfo)
{
    int i;
    if (pConnInfo != 0 && mediusClientTable != 0) {
        for (i = 0; i < 0x100; i++) {
            NetFreeClient(pConnInfo, i);
        }
    }
    if (gObjectInterfacePtr) {
        gObjectInterfacePtr->nClients = 0;
    }
}

void MEDIUS_CLIENTMGR_SECTION(NetFreeAllClients) NetFreeAllClients(void)
{
    unsigned int i;
    if (mediusClientTable != 0) {
        for (i = 0; i < 4; i++) {
            NetFreeClients(NetGetConnInfo(i));
        }
    }
    if (gObjectInterfacePtr) {
        gObjectInterfacePtr->nClients = 0;
    }
}

void MEDIUS_CLIENTMGR_SECTION(NetFreeClientPointers) NetFreeClientPointers(void)
{
    DmeFree((void **)&mediusClientTable);
}

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/dme_object/src/ClientMgr", NetISendMyClientUpdate);
