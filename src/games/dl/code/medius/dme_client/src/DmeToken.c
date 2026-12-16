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

typedef unsigned char RT_U1BYTE;
typedef unsigned short RT_U2BYTE;
typedef unsigned int RT_U4BYTE;
typedef enum { RT_RESULT_OK = 0 } RT_RESULT;
typedef enum { NetErrorNone = 0, NetErrorTokenError = 49 } NetErrorCode;
extern void rt_token_check_ownership(RT_U4BYTE token, RT_U4BYTE *owner, void *system);
extern RT_RESULT rt_token_grant_ownership(RT_U4BYTE token, RT_U4BYTE *owner, void *system);
extern RT_RESULT rt_token_release_ownership(RT_U4BYTE token, RT_U4BYTE owner, void *system);
extern void rt_token_list_check_ownership(RT_U1BYTE *list, RT_U4BYTE size, RT_U4BYTE base, RT_U2BYTE *owners,
                                               RT_U4BYTE *ownerCount, void *system);
extern RT_RESULT rt_token_list_grant_ownership(RT_U1BYTE *list, RT_U4BYTE size, RT_U4BYTE base, RT_U4BYTE owner,
                                               void *system);
extern RT_RESULT rt_token_list_release_ownership(RT_U1BYTE *list, RT_U4BYTE size, RT_U4BYTE base, RT_U4BYTE owner,
                                                 void *system);

NetErrorCode MEDIUS_DMETOKEN_SECTION(HostProcessTokenMessage) HostProcessTokenMessage(NetTypeConnectionInfo *pConnInfo, RT_U4BYTE TokenID, RT_U2BYTE *OwnerID, RT_U1BYTE *pTokenList, RT_U4BYTE TokenListSize, RT_U4BYTE BaseID, RT_U2BYTE *pOwnerList, RT_U4BYTE *OwnerListSize, RT_U4BYTE *TokenMsgType, RT_U4BYTE PeerIndex)
{
    int err = 0;
    RT_U4BYTE owner = 0;

    switch (*TokenMsgType) {
    case 1:
        rt_token_check_ownership(TokenID, &owner, pConnInfo->pTokenList);
        *TokenMsgType = 7;
        *OwnerID = owner;
        break;
    case 2:
        owner = PeerIndex;
        if (rt_token_grant_ownership(TokenID, &owner, pConnInfo->pTokenList) != RT_RESULT_OK) {
            err = 0xDAC7;
            break;
        }
        *TokenMsgType = 8;
        *OwnerID = owner;
        break;
    case 3:
        owner = PeerIndex;
        if (rt_token_release_ownership(TokenID, PeerIndex, pConnInfo->pTokenList) != RT_RESULT_OK) {
            err = 0xDAC7;
            break;
        }
        *TokenMsgType = 10;
        *OwnerID = 0xFFFF;
        break;
    case 4:
        rt_token_list_check_ownership(pTokenList, TokenListSize, BaseID, pOwnerList, OwnerListSize,
                                      pConnInfo->pTokenList);
        *TokenMsgType = 11;
        break;
    case 5:
        owner = PeerIndex;
        if (rt_token_list_grant_ownership(pTokenList, TokenListSize, BaseID, PeerIndex,
                                          pConnInfo->pTokenList) == RT_RESULT_OK) {
            *TokenMsgType = 12;
            *OwnerID = owner;
            *OwnerListSize = 1;
            *pOwnerList = owner;
        } else {
            err = 0xDAC7;
        }
        break;
    case 6:
        owner = PeerIndex;
        if (rt_token_list_release_ownership(pTokenList, TokenListSize, BaseID, PeerIndex,
                                            pConnInfo->pTokenList) == RT_RESULT_OK) {
            *TokenMsgType = 14;
            *OwnerListSize = 1;
            *pOwnerList = 0xFFFF;
        } else {
            err = 0xDAC7;
        }
        break;
    }
    return err ? NetErrorTokenError : NetErrorNone;
}

typedef struct {
    void *pConnInfo;
    RT_U4BYTE TokenID;
    RT_U4BYTE OwnerID;
    int fC;
    void *pUserData;
} NetTokenCallbackData;
typedef struct {
    char pad0[0x40C];
    void *pTokenList;
    char pad410[0x58];
    int ConnectionType;
    char pad46C[8];
    void *pP2P;
    char pad478[0x20];
    void (*pTokenCallback)(NetTokenCallbackData *);
    void *pTokenUserData;
    int bUseToken;
} NetTokenConnInfo;
extern int rt_token_update_ownership(RT_U4BYTE tokenID, RT_U4BYTE ownerID, void *pTokenSystem);
extern int rt_token_list_update_ownership(RT_U1BYTE *pList, RT_U4BYTE nBytes, RT_U4BYTE firstID, RT_U2BYTE *pOwners, RT_U4BYTE mode, void *pTokenSystem);
extern void rt_token_free_owner(RT_U4BYTE OwnerID, void *pTokenSystem);

void MEDIUS_DMETOKEN_SECTION(TokenEvent) TokenEvent(NetTokenConnInfo *pConnInfo, RT_U4BYTE OwnerID, RT_U4BYTE TokenID, RT_U1BYTE *pTokenList, RT_U4BYTE TokenListSize, RT_U4BYTE BaseID, RT_U2BYTE *pOwnerList, RT_U4BYTE OwnerListSize, RT_U4BYTE MsgType)
{
    NetTokenCallbackData Data;
    RT_U4BYTE i, bit, idx, id;
    RT_U4BYTE owner;
    RT_U1BYTE mask;

    if (MsgType - 7 >= 9) return;
    if (pConnInfo->bUseToken) {
        if (MsgType == 7 || MsgType == 8 || MsgType == 10 || MsgType == 9) {
            if (rt_token_update_ownership(TokenID, OwnerID, pConnInfo->pTokenList) != 0) return;
            if (pConnInfo->ConnectionType == 2) {
                switch (MsgType) {
                case 8:
                    if ((*(int (**)(void *, int, int, void *, int, int, int))(gP2PInterfacePtr + 0x84))(pConnInfo->pP2P, OwnerID & 0xFFFF, TokenID & 0xFFFF, 0, 0, 0, 1) != 0) return;
                    break;
                case 10:
                    if ((*(int (**)(void *, int, int, void *, int, int, int))(gP2PInterfacePtr + 0x84))(pConnInfo->pP2P, OwnerID & 0xFFFF, TokenID & 0xFFFF, 0, 0, 0, 0) != 0) return;
                    break;
                }
            }
        } else if (MsgType == 11 || MsgType == 12 || MsgType == 14 || MsgType == 13) {
            if (rt_token_list_update_ownership(pTokenList, TokenListSize, BaseID, pOwnerList, OwnerListSize, pConnInfo->pTokenList) != 0) return;
            if (pConnInfo->ConnectionType == 2) {
                switch (MsgType) {
                case 12:
                    if ((*(int (**)(void *, int, int, void *, int, int, int))(gP2PInterfacePtr + 0x84))(pConnInfo->pP2P, *pOwnerList, 0, pTokenList, TokenListSize, BaseID, 1) != 0) return;
                    break;
                case 14:
                    if ((*(int (**)(void *, int, int, void *, int, int, int))(gP2PInterfacePtr + 0x84))(pConnInfo->pP2P, *pOwnerList, 0, pTokenList, TokenListSize, BaseID, 0) != 0) return;
                    break;
                }
            }
        } else {
            rt_token_free_owner(OwnerID, pConnInfo->pTokenList);
        }
    }
    if (pConnInfo->pTokenCallback == 0) return;
    if (MsgType == 15) return;
    if (pConnInfo == 0) return;
    memset(&Data, 0, sizeof(Data));
    Data.pUserData = pConnInfo->pTokenUserData;
    if (MsgType == 7 || MsgType == 8 || MsgType == 10 || MsgType == 9) {
        Data.OwnerID = OwnerID;
        Data.TokenID = TokenID;
        Data.pConnInfo = pConnInfo;
        pConnInfo->pTokenCallback(&Data);
        return;
    }
    idx = 0;
    owner = 0xFFFF;
    if (OwnerListSize == 1) owner = *pOwnerList;
    for (i = 0; i < TokenListSize; i++) {
        for (bit = 0; bit < 8; bit++) {
            mask = 1 << bit;
            if (pTokenList[i] & mask) {
                id = i * 8 + bit + BaseID;
                if (OwnerListSize >= 2) owner = pOwnerList[idx];
                Data.TokenID = id;
                Data.pConnInfo = pConnInfo;
                idx++;
                Data.OwnerID = owner;
                pConnInfo->pTokenCallback(&Data);
            }
        }
    }
}

void MEDIUS_DMETOKEN_SECTION(TokenHostEvent) TokenHostEvent(NetTokenConnInfo *pConnInfo, RT_U4BYTE TokenID, RT_U1BYTE *pTokenList, RT_U4BYTE TokenListSize, RT_U4BYTE BaseID, RT_U4BYTE MsgType, RT_U4BYTE PeerIndex)
{
    RT_U2BYTE OwnerList[0x3F8];
    RT_U2BYTE OwnerID;
    RT_U4BYTE TokenMsgType;
    RT_U4BYTE OwnerListSize;
    RT_U4BYTE i, bit, idx, id;
    RT_U1BYTE mask;
    RT_U2BYTE *pOwners = OwnerList;

    OwnerID = 0xFFFF;
    OwnerListSize = 0;
    TokenMsgType = MsgType;
    if (pConnInfo->bUseToken == 0) return;
    memset(pOwners, 0, sizeof(OwnerList));
    if (HostProcessTokenMessage((NetTypeConnectionInfo *)pConnInfo, TokenID, &OwnerID, pTokenList, TokenListSize, BaseID, pOwners, &OwnerListSize, &TokenMsgType, PeerIndex) != NetErrorNone) return;
    if (MsgType - 1 < 3) {
        if ((*(int (**)(void *, int, int, int, int))(gP2PInterfacePtr + 0x7C))(pConnInfo->pP2P, TokenID, OwnerID, TokenMsgType, PeerIndex & 0xFFFF) != 0) return;
    } else {
        if ((*(int (**)(void *, int, int, void *, int, void *, int, int))(gP2PInterfacePtr + 0x80))(pConnInfo->pP2P, BaseID, TokenListSize & 0xFF, pTokenList, TokenMsgType, pOwners, OwnerListSize, PeerIndex & 0xFFFF) != 0) return;
    }
    {
        NetTokenCallbackData Data;

        if (pConnInfo->pTokenCallback == 0) return;
        if (pConnInfo == 0) return;
        memset(&Data, 0, sizeof(Data));
        Data.pUserData = pConnInfo->pTokenUserData;
        if (TokenMsgType == 7 || TokenMsgType == 8 || TokenMsgType == 10 || TokenMsgType == 9) {
            Data.TokenID = TokenID;
            Data.OwnerID = OwnerID;
            Data.pConnInfo = pConnInfo;
            pConnInfo->pTokenCallback(&Data);
            return;
        }
        idx = 0;
        if (OwnerListSize == 1) OwnerID = OwnerList[0];
        for (i = 0; i < TokenListSize; i++) {
            for (bit = 0; bit < 8; bit++) {
                mask = 1 << bit;
                if (pTokenList[i] & mask) {
                    id = i * 8 + bit + BaseID;
                    if (OwnerListSize >= 2) OwnerID = OwnerList[idx];
                    Data.TokenID = id;
                    Data.pConnInfo = pConnInfo;
                    idx++;
                    Data.OwnerID = OwnerID;
                    pConnInfo->pTokenCallback(&Data);
                }
            }
        }
    }
}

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
