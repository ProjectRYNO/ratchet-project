#include "common.h"
#include "rt_crypt.h"
#include "SHA1.h"
#include "../../rt_crypt/src/rt_crypt.h"

#define MEDIUS_CRYPT_SECTION(name) __attribute__((section(".medius_crypt_" #name)))

// Retained assembly and compiled functions keep their original retail slots.
#if !defined(M2CTX) && !defined(PERMUTER) && !defined(ALLOW_NONMATCHING)
#undef INCLUDE_ASM
#define INCLUDE_ASM(FOLDER, NAME) \
    __asm__(".section .medius_crypt_" #NAME ",\"ax\",@progbits\n" \
            ".set noat\n.set noreorder\n" \
            ".include \"" FOLDER "/" #NAME ".s\"\n" \
            ".set reorder\n.set at\n.text\n")
#endif

#define RT_CIPHER_512BIT_SHA1 1
#define NetErrorNone 0

extern void *memset(void *pointer, int value, unsigned int size);
extern void *memcpy(void *destination, const void *source, unsigned int size);
extern int rt_memory_allocate(void **pointer, unsigned long size);
extern int rt_memory_free(void **pointer);
extern void setNewSeed(unsigned int skew);
extern unsigned int randomMT(void);

// "rt_crypt version: 2.10.2" (rodata).
extern char rtCryptVersionString[];
// Set once InitializePRNG has seeded the Mersenne Twister.
extern unsigned char rtCryptPrngSeeded;
unsigned int RSAEncrypt(RSA_KEY *pPublicKey, unsigned char *pPlainText, unsigned char *pCypherText, int cbBytes);
unsigned int RSADecrypt(RSA_KEY *pPublicKey, RSA_KEY *pPrivateKey, unsigned char *pCypherText, unsigned char *pPlainText, int cbBytes);
void RCSaltyInitialize(RCDATA *pData, RC_KEY *pKey, unsigned int nSalt);
void RCEncrypt(RCDATA *pData, unsigned char *pBuffer, unsigned int nBytes);
void RCDecrypt(RCDATA *pData, unsigned char *pBuffer, unsigned int nBytes);
void GetSoftwareKeyPair(RSA_KEY *pPublicKey, RSA_KEY *pPrivateKey);

typedef struct { // 0x7C
    /* 0x00 */ KEY_MASTER *(*GetKeyMaster)(unsigned int nMasterID);
    /* 0x04 */ KEY_CHAIN *(*GetKeyChain)(KEY_MASTER *pKeyMaster, unsigned int nID);
    /* 0x08 */ unsigned int (*KM_Encrypt2)(KEY_MASTER *pKeyMaster, KEY_CHAIN *pKeyChain, unsigned char *pBuffer, unsigned int nBytes);
    /* 0x0C */ unsigned int (*KM_Decrypt2)(KEY_MASTER *pKeyMaster, KEY_CHAIN *pKeyChain, unsigned int nSignature, unsigned char *pBuffer, unsigned int nBytes);
    /* 0x10 */ char *(*KM_GetVersionStringPtr)(void);
    /* 0x14 */ unsigned int (*KM_Create)(unsigned int nMasterID, unsigned int nID);
    /* 0x18 */ unsigned int (*KM_SetPublicKey)(unsigned int nMasterID, unsigned int nClientID, RSA_KEY *pKey);
    /* 0x1C */ unsigned int (*KM_GetPublicKey)(unsigned int nMasterID, unsigned int nClientID, RSA_KEY *pKey);
    /* 0x20 */ unsigned int (*KM_SetLocalKeyPair)(unsigned int nMasterID, RSA_KEYPAIR *pKeyPair);
    /* 0x24 */ unsigned int (*KM_SetGameSessionKey)(unsigned int nMasterID, unsigned int nGameID, RC_KEY *pKey);
    /* 0x28 */ unsigned int (*KM_GetGameSessionKey)(unsigned int nMasterID, unsigned int nGameID, RC_KEY *pKey);
    /* 0x2C */ unsigned int (*KM_AddSymmetricKey)(unsigned int nMasterID, unsigned int nID, RC_KEY *pKey);
    /* 0x30 */ unsigned int (*KM_GetSymmetricKey)(unsigned int nMasterID, unsigned int nID, RC_KEY *pKey);
    /* 0x34 */ int (*KM_CompareSymmetricKey)(unsigned int nMasterID, unsigned int nID, RC_KEY *pKey);
    /* 0x38 */ int (*KM_DeleteSymmetricKey)(unsigned int nMasterID, unsigned int nID);
    /* 0x3C */ unsigned int (*KM_Encrypt)(unsigned int nMasterID, unsigned int nID, unsigned char *pBuffer, unsigned int nBytes);
    /* 0x40 */ unsigned int (*KM_Decrypt)(unsigned int nMasterID, unsigned int nID, unsigned int nSignature, unsigned char *pBuffer, unsigned int nBytes);
    /* 0x44 */ unsigned int (*KM_CopyKeys)(unsigned int nSrcMasterID, unsigned int nSrcID, unsigned int nDestMasterID, unsigned int nDestID);
    /* 0x48 */ unsigned int (*KM_DigiSign)(unsigned int nMasterID, unsigned int nID, RSA_KEY *pPublicKey, RSA_KEY *pPrivateKey, unsigned char *pSignature);
    /* 0x4C */ unsigned int (*KM_DigiVerify)(unsigned int nMasterID, unsigned int nID, RSA_KEY *pPublicKey, unsigned char *pSignature);
    /* 0x50 */ void (*KM_DeleteKeys)(unsigned int nMasterID, unsigned int nID);
    /* 0x54 */ void (*KM_CreateRandomRCKey)(RC_KEY *pNewKey);
    /* 0x58 */ void (*KM_SetLocalClientID)(unsigned int nKeyMaster, unsigned int nClientID);
    /* 0x5C */ void (*KM_Destroy)(unsigned int nMasterID);
    /* 0x60 */ void (*KM_Cleanup)(unsigned int nMasterType);
    /* 0x64 */ void (*KM_SHA1)(unsigned char *pMessage, unsigned int cbMessageSize, unsigned char *pDigest, unsigned int cbDigestSize);
    /* 0x68 */ void (*KM_MD5)(unsigned char *pMessage, unsigned int cbMessageSize, unsigned char *digest);
    /* 0x6C */ void (*KM_Salted_SHA1)(unsigned char *pSalt, unsigned int cbSaltSize, unsigned char *pMessage, unsigned int cbMessageSize, unsigned char *pDigest, unsigned int cbDigestSize);
    /* 0x70 */ void (*KM_Salted_MD5)(unsigned char *pSalt, unsigned int cbSaltSize, unsigned char *pMessage, unsigned int cbMessageSize, unsigned char *Digest);
    /* 0x74 */ void (*KM_RSAAdjust)(unsigned char *pMessage, RSA_KEY *pPubKey);
    /* 0x78 */ void (*GetSoftwareKeyPair)(RSA_KEY *pPublicKey, RSA_KEY *pPrivateKey);
} RT_CRYPT_INTERFACE;

// Filled by rt_crypt_resolve_interface (core.bss, directly after rtTimebaseQueryTimer).
extern RT_CRYPT_INTERFACE gCryptInterface;
extern RT_CRYPT_INTERFACE *gCryptInterfacePtr;
void KM_MD5(unsigned char *pMessage, unsigned int cbMessageSize, unsigned char *digest);
void KM_Salted_MD5(unsigned char *pSalt, unsigned int cbSaltSize, unsigned char *pMessage, unsigned int cbMessageSize,
                   unsigned char *Digest);

int MEDIUS_CRYPT_SECTION(NetUseCrypt) NetUseCrypt(void)
{
    rt_crypt_resolve_interface();
    return NetErrorNone;
}

void MEDIUS_CRYPT_SECTION(rt_crypt_resolve_interface) rt_crypt_resolve_interface(void)
{
    gCryptInterface.GetKeyMaster = GetKeyMaster;
    gCryptInterface.GetKeyChain = GetKeyChain;
    gCryptInterface.KM_Encrypt2 = KM_Encrypt2;
    gCryptInterface.KM_Decrypt2 = KM_Decrypt2;
    gCryptInterface.KM_GetVersionStringPtr = KM_GetVersionStringPtr;
    gCryptInterface.KM_Create = KM_Create;
    gCryptInterface.KM_SetPublicKey = KM_SetPublicKey;
    gCryptInterface.KM_GetPublicKey = KM_GetPublicKey;
    gCryptInterface.KM_SetLocalKeyPair = KM_SetLocalKeyPair;
    gCryptInterface.KM_SetGameSessionKey = KM_SetGameSessionKey;
    gCryptInterface.KM_GetGameSessionKey = KM_GetGameSessionKey;
    gCryptInterface.KM_AddSymmetricKey = KM_AddSymmetricKey;
    gCryptInterface.KM_GetSymmetricKey = KM_GetSymmetricKey;
    gCryptInterface.KM_CompareSymmetricKey = KM_CompareSymmetricKey;
    gCryptInterface.KM_DeleteSymmetricKey = KM_DeleteSymmetricKey;
    gCryptInterface.KM_Encrypt = KM_Encrypt;
    gCryptInterface.KM_Decrypt = KM_Decrypt;
    gCryptInterface.KM_CopyKeys = KM_CopyKeys;
    gCryptInterface.KM_DigiSign = KM_DigiSign;
    gCryptInterface.KM_DigiVerify = KM_DigiVerify;
    gCryptInterface.KM_DeleteKeys = KM_DeleteKeys;
    gCryptInterface.KM_CreateRandomRCKey = KM_CreateRandomRCKey;
    gCryptInterface.KM_SetLocalClientID = KM_SetLocalClientID;
    gCryptInterface.KM_Destroy = KM_Destroy;
    gCryptInterface.KM_Cleanup = KM_Cleanup;
    gCryptInterface.KM_SHA1 = KM_SHA1;
    gCryptInterface.KM_MD5 = KM_MD5;
    gCryptInterface.KM_Salted_SHA1 = KM_Salted_SHA1;
    gCryptInterface.KM_Salted_MD5 = KM_Salted_MD5;
    gCryptInterface.KM_RSAAdjust = KM_RSAAdjust;
    gCryptInterface.GetSoftwareKeyPair = GetSoftwareKeyPair;
    gCryptInterfacePtr = &gCryptInterface;
}

unsigned int MEDIUS_CRYPT_SECTION(IsNullRCKey) IsNullRCKey(RC_KEY *pKey)
{
    unsigned int i;

    if (pKey) {
        for (i = 0; i < 64; i++) {
            if (pKey->key[i]) return 0;
        }
    }
    return 1;
}

KEY_CHAIN *MEDIUS_CRYPT_SECTION(NewKeyChain) NewKeyChain(void)
{
    void *pMem;
    KEY_CHAIN *pKeyChain;

    rt_memory_allocate(&pMem, sizeof(KEY_CHAIN));
    pKeyChain = pMem;
    if (pKeyChain) {
        pKeyChain->prev = 0;
        pKeyChain->eCypherType = RT_CIPHER_512BIT_SHA1;
        pKeyChain->next = 0;
        pKeyChain->pPubKey = 0;
        pKeyChain->pEncrypt = 0;
        pKeyChain->pDecrypt = 0;
        pKeyChain->pPeerKey = 0;
        pKeyChain->nID = 0;
    }
    return pKeyChain;
}

void MEDIUS_CRYPT_SECTION(DeleteKeyChain) DeleteKeyChain(KEY_CHAIN *pKeyChain)
{
    void *pMem;

    pMem = pKeyChain;
    if (pKeyChain) {
        if (pKeyChain->pPubKey) rt_memory_free((void **)&pKeyChain->pPubKey);
        if (pKeyChain->pPeerKey) rt_memory_free((void **)&pKeyChain->pPeerKey);
        if (pKeyChain->pEncrypt) rt_memory_free((void **)&pKeyChain->pEncrypt);
        if (pKeyChain->pDecrypt) rt_memory_free((void **)&pKeyChain->pDecrypt);
        rt_memory_free(&pMem);
    }
}

void MEDIUS_CRYPT_SECTION(AppendKeyChain) AppendKeyChain(KEY_MASTER *pKeyMaster, KEY_CHAIN *pKeyChain)
{
    KEY_CHAIN *pLast;

    if (pKeyMaster) {
        pKeyChain->next = 0;
        if (pKeyMaster->first) {
            pLast = pKeyMaster->last;
            pKeyChain->prev = pLast;
            pLast->next = pKeyChain;
        } else {
            pKeyMaster->first = pKeyChain;
            pKeyChain->prev = 0;
        }
        pKeyMaster->last = pKeyChain;
    }
}

KEY_CHAIN *MEDIUS_CRYPT_SECTION(GetKeyChain) GetKeyChain(KEY_MASTER *pKeyMaster, unsigned int nID)
{
    KEY_CHAIN *pKeyChain = 0;

    nID &= 0x1FFFFFFF;
    if (pKeyMaster) pKeyChain = pKeyMaster->first;
    while (pKeyChain && pKeyChain->nID != nID) pKeyChain = pKeyChain->next;
    return pKeyChain;
}

void MEDIUS_CRYPT_SECTION(RemoveKeyChain) RemoveKeyChain(KEY_MASTER *pKeyMaster, KEY_CHAIN *pKeyChain)
{
    if (pKeyMaster && pKeyChain) {
        if (pKeyChain->next) pKeyChain->next->prev = pKeyChain->prev;
        else pKeyMaster->last = pKeyChain->prev;
        if (pKeyChain->prev) pKeyChain->prev->next = pKeyChain->next;
        else pKeyMaster->first = pKeyChain->next;
    }
}

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/rt_crypt/src/rt_crypt", func_01EB30B0);

char *MEDIUS_CRYPT_SECTION(KM_GetVersionStringPtr) KM_GetVersionStringPtr(void)
{
    return rtCryptVersionString;
}

void MEDIUS_CRYPT_SECTION(KM_SHA1) KM_SHA1(unsigned char *pMessage, unsigned int cbMessageSize, unsigned char *pDigest, unsigned int cbDigestSize)
{
    SHA_CTX context;

    SHAInit(&context);
    SHAUpdate(&context, pMessage, cbMessageSize);
    SHAFinal(&context, pDigest, cbDigestSize);
}

void MEDIUS_CRYPT_SECTION(KM_Salted_SHA1) KM_Salted_SHA1(unsigned char *pSalt, unsigned int cbSaltSize, unsigned char *pMessage, unsigned int cbMessageSize, unsigned char *pDigest, unsigned int cbDigestSize)
{
    SHA_CTX context;

    SHAInit(&context);
    if (pSalt && cbSaltSize) SHAUpdate(&context, pSalt, cbSaltSize);
    SHAUpdate(&context, pMessage, cbMessageSize);
    SHAFinal(&context, pDigest, cbDigestSize);
}

unsigned int MEDIUS_CRYPT_SECTION(KM_Create) KM_Create(unsigned int nMasterID, unsigned int nClientID)
{
    KEY_MASTER *pKeyMaster;
    void *pMem;

    if (GetKeyMaster(nMasterID)) return 0;
    rt_memory_allocate(&pMem, sizeof(KEY_MASTER));
    pKeyMaster = pMem;
    memset(pKeyMaster, 0, sizeof(KEY_MASTER));
    if (!pKeyMaster) return 0xFFFFFFFF;
    pKeyMaster->nClientID = nClientID;
    pKeyMaster->nMasterID = nMasterID;
    pKeyMaster->nGameID = 0;
    if (gCryptGlobals->gpKeyMaster) {
        pKeyMaster->prev = gCryptGlobals->gpKeyMaster->prev;
        pKeyMaster->prev->next = pKeyMaster;
    } else {
        gCryptGlobals->gpKeyMaster = pKeyMaster;
    }
    gCryptGlobals->gpKeyMaster->prev = pKeyMaster;
    pKeyMaster->next = gCryptGlobals->gpKeyMaster;
    if (nMasterID == KM_FLAG_UDP) {
        KM_SetLocalKeyPair(KM_FLAG_UDP, &gCryptGlobals->gUDPKeyPair);
    } else if ((int)nMasterID < 0) {
        KM_SetLocalKeyPair(nMasterID, &gCryptGlobals->gServerKeyPair);
    } else {
        KM_SetLocalKeyPair(nMasterID, &gCryptGlobals->gClientKeyPair);
    }
    return 0;
}

void MEDIUS_CRYPT_SECTION(KM_SetLocalClientID) KM_SetLocalClientID(unsigned int nKeyMaster, unsigned int nClientID)
{
    KEY_MASTER *pKeyMaster = GetKeyMaster(nKeyMaster);

    if (pKeyMaster) pKeyMaster->nClientID = nClientID;
}

unsigned int MEDIUS_CRYPT_SECTION(KM_SetPublicKey) KM_SetPublicKey(unsigned int nMasterID, unsigned int nClientID, RSA_KEY *pKey)
{
    KEY_MASTER *pKeyMaster;
    KEY_CHAIN *pKeyChain;

    pKeyMaster = GetKeyMaster(nMasterID);
    if (!pKeyMaster) return 0xFFFFFFFF;
    pKeyChain = GetKeyChain(pKeyMaster, nClientID);
    if (IsNullRSAKey(pKey)) {
        if (pKeyChain && pKeyChain->pPubKey) memset(pKeyChain->pPubKey, 0, sizeof(RSA_KEY));
    } else {
        if (!pKeyChain) {
            pKeyChain = NewKeyChain();
            pKeyChain->nID = nClientID;
            AppendKeyChain(pKeyMaster, pKeyChain);
        }
        if (!pKeyChain->pPubKey) rt_memory_allocate((void **)&pKeyChain->pPubKey, sizeof(RSA_KEY));
        memcpy(pKeyChain->pPubKey, pKey, sizeof(RSA_KEY));
    }
    return 0;
}

unsigned int MEDIUS_CRYPT_SECTION(KM_GetPublicKey) KM_GetPublicKey(unsigned int nMasterID, unsigned int nClientID, RSA_KEY *pKey)
{
    KEY_MASTER *pKeyMaster;
    KEY_CHAIN *pKeyChain;

    pKeyMaster = GetKeyMaster(nMasterID);
    if (pKeyMaster && (pKeyChain = GetKeyChain(pKeyMaster, nClientID)) && !IsNullRSAKey(pKeyChain->pPubKey)) {
        memcpy(pKey, pKeyChain->pPubKey, sizeof(RSA_KEY));
        return 0;
    }
    if (pKey) memset(pKey, 0, sizeof(RSA_KEY));
    return 0xFFFFFFFF;
}

unsigned int MEDIUS_CRYPT_SECTION(KM_SetLocalKeyPair) KM_SetLocalKeyPair(unsigned int nMasterID, RSA_KEYPAIR *pKeyPair)
{
    KEY_MASTER *pKeyMaster;

    pKeyMaster = GetKeyMaster(nMasterID);
    if (!pKeyMaster) return 0xFFFFFFFF;
    if (IsNullRSAKey(&pKeyPair->publicKey) || IsNullRSAKey(&pKeyPair->privateKey)) {
        if (pKeyMaster->pPubKey) memset(pKeyMaster->pPubKey, 0, sizeof(RSA_KEY));
        if (pKeyMaster->pPriKey) memset(pKeyMaster->pPriKey, 0, sizeof(RSA_KEY));
    } else {
        if (!pKeyMaster->pPubKey) rt_memory_allocate((void **)&pKeyMaster->pPubKey, sizeof(RSA_KEY));
        if (!pKeyMaster->pPriKey) rt_memory_allocate((void **)&pKeyMaster->pPriKey, sizeof(RSA_KEY));
        memcpy(pKeyMaster->pPubKey, &pKeyPair->publicKey, sizeof(RSA_KEY));
        memcpy(pKeyMaster->pPriKey, &pKeyPair->privateKey, sizeof(RSA_KEY));
    }
    return 0;
}

unsigned int MEDIUS_CRYPT_SECTION(KM_SetGameSessionKey) KM_SetGameSessionKey(unsigned int nMasterID, unsigned int nGameID, RC_KEY *pKey)
{
    KEY_MASTER *pKeyMaster;
    unsigned int result;

    pKeyMaster = GetKeyMaster(nMasterID);
    if (!pKeyMaster) return 0xFFFFFFFF;
    if (IsNullRCKey(pKey)) return 0xFFFFFFFF;
        if (!pKeyMaster->pGameKey) rt_memory_allocate((void **)&pKeyMaster->pGameKey, sizeof(RC_KEY));
        if (!pKeyMaster->pEncrypt) rt_memory_allocate((void **)&pKeyMaster->pEncrypt, sizeof(RCDATA));
        if (!pKeyMaster->pDecrypt) rt_memory_allocate((void **)&pKeyMaster->pDecrypt, sizeof(RCDATA));
        pKeyMaster->nGameID = nGameID;
        memcpy(pKeyMaster->pGameKey, pKey, sizeof(RC_KEY));
        RCInitialize(pKeyMaster->pEncrypt, pKey);
        RCInitialize(pKeyMaster->pDecrypt, pKey);
    return 0;
}

unsigned int MEDIUS_CRYPT_SECTION(KM_GetGameSessionKey) KM_GetGameSessionKey(unsigned int nMasterID, unsigned int nGameID, RC_KEY *pKey)
{
    KEY_MASTER *pKeyMaster = GetKeyMaster(nMasterID);

    if (pKey) {
        if (pKeyMaster && !IsNullRCKey(pKeyMaster->pGameKey)) {
            memcpy(pKey, pKeyMaster->pGameKey, sizeof(RC_KEY));
            return 0;
        }
        memset(pKey, 0, sizeof(RC_KEY));
    }
    return 0xFFFFFFFF;
}

unsigned int MEDIUS_CRYPT_SECTION(KM_AddSymmetricKey) KM_AddSymmetricKey(unsigned int nMasterID, unsigned int nID, RC_KEY *pKey)
{
    KEY_MASTER *pKeyMaster;
    KEY_CHAIN *pKeyChain;
    unsigned int result;

    pKeyMaster = GetKeyMaster(nMasterID);
    if (!pKeyMaster) return 0xFFFFFFFF;
    if (IsNullRCKey(pKey)) return 0xFFFFFFFF;
        pKeyChain = GetKeyChain(pKeyMaster, nID);
        if (!pKeyChain) {
            pKeyChain = NewKeyChain();
            pKeyChain->nID = nID;
            AppendKeyChain(pKeyMaster, pKeyChain);
        }
        if (!pKeyChain->pPeerKey) rt_memory_allocate((void **)&pKeyChain->pPeerKey, sizeof(RC_KEY));
        if (!pKeyChain->pEncrypt) rt_memory_allocate((void **)&pKeyChain->pEncrypt, sizeof(RCDATA));
        if (!pKeyChain->pDecrypt) rt_memory_allocate((void **)&pKeyChain->pDecrypt, sizeof(RCDATA));
        memcpy(pKeyChain->pPeerKey, pKey, sizeof(RC_KEY));
        RCInitialize(pKeyChain->pEncrypt, pKey);
        RCInitialize(pKeyChain->pDecrypt, pKey);
    return 0;
}

unsigned int MEDIUS_CRYPT_SECTION(KM_GetSymmetricKey) KM_GetSymmetricKey(unsigned int nMasterID, unsigned int nID, RC_KEY *pKey)
{
    KEY_MASTER *pKeyMaster;
    KEY_CHAIN *pKeyChain;

    pKeyMaster = GetKeyMaster(nMasterID);
    if (!pKeyMaster || !pKey) return 0xFFFFFFFF;
    pKeyChain = GetKeyChain(pKeyMaster, nID);
    if (!pKeyChain || IsNullRCKey(pKeyChain->pPeerKey)) {
        memset(pKey, 0, sizeof(RC_KEY));
        return 0xFFFFFFFF;
    }
    memcpy(pKey, pKeyChain->pPeerKey, sizeof(RC_KEY));
    return 0;
}

int MEDIUS_CRYPT_SECTION(KM_CompareSymmetricKey) KM_CompareSymmetricKey(unsigned int nMasterID, unsigned int nID, RC_KEY *pKey)
{
    RC_KEY key;
    int i;

    if (IsNullRCKey(pKey)) return -1;
    if (KM_GetSymmetricKey(nMasterID, nID, &key)) return 1;
    i = 63;
    do {
        if (pKey->key[i] > key.key[i]) return 1;
        if (pKey->key[i] < key.key[i]) return -1;
    } while (i-- > 0);
    return 0;
}

int MEDIUS_CRYPT_SECTION(KM_DeleteSymmetricKey) KM_DeleteSymmetricKey(unsigned int nMasterID, unsigned int nID)
{
    KEY_MASTER *pKeyMaster;
    KEY_CHAIN *pKeyChain;

    pKeyMaster = GetKeyMaster(nMasterID);
    if (pKeyMaster && (pKeyChain = GetKeyChain(pKeyMaster, nID))) {
        if (pKeyChain->pPeerKey) memset(pKeyChain->pPeerKey, 0, 0x40);
        if (pKeyChain->pEncrypt) memset(pKeyChain->pEncrypt, 0, 0x10C);
        if (!pKeyChain->pDecrypt) memset(pKeyChain->pDecrypt, 0, 0x10C);
    }
}

unsigned int MEDIUS_CRYPT_SECTION(KM_CopyKeys) KM_CopyKeys(unsigned int nSrcMasterID, unsigned int nSrcID, unsigned int nDestMasterID, unsigned int nDestID)
{
    KEY_MASTER *pKeyMaster;
    KEY_CHAIN *pSrc;
    KEY_CHAIN *pDest;

    pKeyMaster = GetKeyMaster(nSrcMasterID);
    if (!pKeyMaster) return 0xFFFFFFFF;
    pSrc = GetKeyChain(pKeyMaster, nSrcID);
    if (!pSrc) return 0xFFFFFFFF;
    pKeyMaster = GetKeyMaster(nDestMasterID);
    if (!pKeyMaster) return 0xFFFFFFFF;
    pDest = GetKeyChain(pKeyMaster, nDestID);
    if (!pDest) {
        pDest = NewKeyChain();
        pDest->nID = nDestID;
        AppendKeyChain(pKeyMaster, pDest);
    }
    if (!IsNullRSAKey(pSrc->pPubKey)) KM_SetPublicKey(nDestMasterID, nDestID, pSrc->pPubKey);
    if (IsNullRCKey(pSrc->pPeerKey)) return 0;
    KM_AddSymmetricKey(nDestMasterID, nDestID, pSrc->pPeerKey);
    memcpy(pDest->pEncrypt, pSrc->pEncrypt, sizeof(RCDATA));
    memcpy(pDest->pDecrypt, pSrc->pDecrypt, sizeof(RCDATA));
    return 0;
}

unsigned int MEDIUS_CRYPT_SECTION(KM_DigiSign) KM_DigiSign(unsigned int nMasterID, unsigned int nID, RSA_KEY *pPublicKey, RSA_KEY *pPrivateKey, unsigned char *pSignature)
{
    KEY_MASTER *pKeyMaster;
    KEY_CHAIN *pKeyChain;

    if (!pSignature || IsNullRSAKey(pPublicKey) || IsNullRSAKey(pPrivateKey)) {
        return 0xFFFFFFFF;
    }
    pKeyMaster = GetKeyMaster(nMasterID);
    if (!pKeyMaster) {
        return 0xFFFFFFFF;
    }
    pKeyChain = GetKeyChain(pKeyMaster, nID);
    if (!pKeyChain) {
        return 0xFFFFFFFF;
    }
    if (IsNullRCKey(pKeyChain->pPeerKey)) {
        return 0xFFFFFFFF;
    }
    KM_SHA1((unsigned char *)pKeyChain->pPeerKey, 4, pSignature, 0x40);
    RSADecrypt(pPublicKey, pPrivateKey, pSignature, pSignature, 0x40);
    return 0;
}

unsigned int MEDIUS_CRYPT_SECTION(KM_DigiVerify) KM_DigiVerify(unsigned int nMasterID, unsigned int nID, RSA_KEY *pPublicKey, unsigned char *pSignature)
{
    KEY_MASTER *pKeyMaster;
    KEY_CHAIN *pKeyChain;
    unsigned int digest[16];
    unsigned int plain[16];
    unsigned int i;

    if (!pSignature || IsNullRSAKey(pPublicKey)) {
        return 0xFFFFFFFF;
    }
    pKeyMaster = GetKeyMaster(nMasterID);
    if (!pKeyMaster) {
        return 0xFFFFFFFF;
    }
    pKeyChain = GetKeyChain(pKeyMaster, nID);
    if (!pKeyChain) {
        return 0xFFFFFFFF;
    }
    if (IsNullRCKey(pKeyChain->pPeerKey)) {
        return 0xFFFFFFFF;
    }
    KM_SHA1((unsigned char *)pKeyChain->pPeerKey, 4, (unsigned char *)digest, 0x40);
    RSAEncrypt(pPublicKey, pSignature, (unsigned char *)plain, 0x40);
    for (i = 0; i < 16; i++) {
        if (digest[i] != plain[i]) {
            return 0xFFFFFFFF;
        }
    }
    return 0;
}

void MEDIUS_CRYPT_SECTION(KM_DeleteKeys) KM_DeleteKeys(unsigned int nMasterID, unsigned int nID)
{
    KEY_MASTER *pKeyMaster;
    KEY_CHAIN *pKeyChain;

    pKeyMaster = GetKeyMaster(nMasterID);
    pKeyChain = GetKeyChain(pKeyMaster, nID);
    if (pKeyChain) {
        RemoveKeyChain(pKeyMaster, pKeyChain);
        DeleteKeyChain(pKeyChain);
    }
}

void MEDIUS_CRYPT_SECTION(KM_Destroy) KM_Destroy(unsigned int nMasterID)
{
    KEY_MASTER *pKeyMaster;
    KEY_CHAIN *pKeyChain;
    void *pMem;

    pKeyMaster = GetKeyMaster(nMasterID);
    if (!pKeyMaster) return;
    while ((pKeyChain = pKeyMaster->last)) {
        RemoveKeyChain(pKeyMaster, pKeyChain);
        DeleteKeyChain(pKeyChain);
    }
    if (pKeyMaster->pPriKey) rt_memory_free((void **)&pKeyMaster->pPriKey);
    if (pKeyMaster->pPubKey) {
        pMem = pKeyMaster->pPubKey;
        rt_memory_free(&pMem);
        pKeyMaster->pPubKey = 0;
    }
    if (pKeyMaster->pGameKey) rt_memory_free((void **)&pKeyMaster->pGameKey);
    if (pKeyMaster->pEncrypt) rt_memory_free((void **)&pKeyMaster->pEncrypt);
    if (pKeyMaster->pDecrypt) rt_memory_free((void **)&pKeyMaster->pDecrypt);
    if (gCryptGlobals->gpKeyMaster == pKeyMaster) gCryptGlobals->gpKeyMaster = pKeyMaster->next;
    pKeyMaster->next->prev = pKeyMaster->prev;
    pKeyMaster->prev->next = pKeyMaster->next;
    if (gCryptGlobals->gpKeyMaster == pKeyMaster) gCryptGlobals->gpKeyMaster = 0;
    pMem = pKeyMaster;
    rt_memory_free(&pMem);
}

void MEDIUS_CRYPT_SECTION(KM_Cleanup) KM_Cleanup(unsigned int nMasterType)
{
    KEY_MASTER *pKeyMaster;
    unsigned int nID;

    pKeyMaster = gCryptGlobals->gpKeyMaster;
    while (pKeyMaster) {
        nID = pKeyMaster->nMasterID;
        if ((nMasterType == KM_FLAG_UDP && nID == nMasterType)
            || (nMasterType == KM_FLAG_SERVER && nID == (nID & 0x7FFFFFFF) + nMasterType)
            || (nMasterType == 0 && nID == (nID & 0x7FFFFFFF))) {
            KM_Destroy(nID);
            pKeyMaster = gCryptGlobals->gpKeyMaster;
        } else {
            pKeyMaster = pKeyMaster->next;
            if (pKeyMaster == gCryptGlobals->gpKeyMaster) pKeyMaster = 0;
        }
    }
}

void MEDIUS_CRYPT_SECTION(InitializePRNG) InitializePRNG(void)
{
    if (!rtCryptPrngSeeded) {
        rtCryptPrngSeeded = 1;
        setNewSeed(0x035D2325);
    }
}

void MEDIUS_CRYPT_SECTION(KM_CreateRandomRCKey) KM_CreateRandomRCKey(RC_KEY *pNewKey)
{
    unsigned char i;

    InitializePRNG();
    for (i = 0; i < 16; i++) ((unsigned int *)pNewKey->key)[i] = randomMT();
}

unsigned int MEDIUS_CRYPT_SECTION(KM_Encrypt) KM_Encrypt(unsigned int nMasterID, unsigned int nID, unsigned char *pBuffer, unsigned int nBytes)
{
    RSA_KEYPAIR keyPair;
    RSA_KEYPAIR localKeyPair;
    unsigned int nSalt;
    unsigned int nResult;
    KEY_MASTER *pKeyMaster;
    KEY_CHAIN *pKeyChain;

    pKeyChain = 0;
    nResult = 0;
    pKeyMaster = GetKeyMaster(nMasterID);
    nSalt = 0;
    if (nBytes && pBuffer) {
        KM_SHA1(pBuffer, nBytes, (unsigned char *)&nSalt, 4);
        nSalt &= 0x1FFFFFFF;
    } else {
        nBytes = 0;
    }
    if (!pKeyMaster) return 0;
    if (nID == 0xFFFE && !IsNullRCKey(pKeyMaster->pGameKey)) {
        nResult = (nSalt & 0x1FFFFFFF) | 0x20000000;
        if (nBytes) {
            RCSaltyInitialize(pKeyMaster->pEncrypt, pKeyMaster->pGameKey, nResult);
            RCEncrypt(pKeyMaster->pEncrypt, pBuffer, nBytes);
        }
        return nResult;
    }
    if (nID == 0xFFFD) {
        GetSoftwareKeyPair(&keyPair.publicKey, &keyPair.privateKey);
        if (!IsNullRSAKey(&keyPair.publicKey)) {
            nResult = (nSalt & 0x1FFFFFFF) | 0x80000000;
            if (nBytes) RSAEncrypt(&keyPair.publicKey, pBuffer, pBuffer, nBytes);
        }
        return nResult;
    }
    if (nID != 0xFFFF || pKeyMaster->nClientID != nID) pKeyChain = GetKeyChain(pKeyMaster, nID);
    if (pKeyChain || nID == 0xFFFF) {
        if (pKeyChain && !IsNullRCKey(pKeyChain->pPeerKey)) {
            nResult = (nSalt & 0x1FFFFFFF) | 0x60000000;
            if (nBytes) {
                RCSaltyInitialize(pKeyChain->pEncrypt, pKeyChain->pPeerKey, nResult);
                RCEncrypt(pKeyChain->pEncrypt, pBuffer, nBytes);
            }
        } else if (!IsNullRCKey(pKeyMaster->pGameKey)
                   && (nID == 0xFFFF || pKeyMaster->nClientID != 0xFFFF || !pKeyChain || IsNullRSAKey(pKeyChain->pPubKey))) {
            nResult = (nSalt & 0x1FFFFFFF) | 0x20000000;
            if (nBytes) {
                RCSaltyInitialize(pKeyMaster->pEncrypt, pKeyMaster->pGameKey, nResult);
                RCEncrypt(pKeyMaster->pEncrypt, pBuffer, nBytes);
            }
        } else if (pKeyChain && !IsNullRSAKey(pKeyChain->pPubKey)
                   && (pKeyMaster->nClientID == 0xFFFF || IsNullRCKey(pKeyChain->pPeerKey))) {
            nResult = (nSalt & 0x1FFFFFFF) | 0xE0000000;
            if (nBytes) RSAEncrypt(pKeyChain->pPubKey, pBuffer, pBuffer, nBytes);
        } else if (nID != 0xFFFF && !IsNullRSAKey(pKeyMaster->pPubKey) && pKeyMaster->nClientID != 0xFFFF) {
            if (pKeyMaster->nMasterID == 0xFFFFFFFF || !(pKeyMaster->nMasterID & 0x80000000)) {
                GetSoftwareKeyPair(&localKeyPair.publicKey, &localKeyPair.privateKey);
                if (!IsNullRSAKey(&localKeyPair.publicKey)) {
                    nResult = (nSalt & 0x1FFFFFFF) | 0x80000000;
                    if (nBytes) RSAEncrypt(&localKeyPair.publicKey, pBuffer, pBuffer, nBytes);
                }
            }
        }
    }
    return nResult;
}

unsigned int MEDIUS_CRYPT_SECTION(KM_Encrypt2) KM_Encrypt2(KEY_MASTER *pKeyMaster, KEY_CHAIN *pKeyChain, unsigned char *pBuffer, unsigned int nBytes)
{
    RSA_KEYPAIR keyPair;
    unsigned int nSalt;
    unsigned int nResult;

    nResult = 0;
    nSalt = 0;
    if (nBytes && pBuffer) {
        KM_SHA1(pBuffer, nBytes, (unsigned char *)&nSalt, 4);
        nSalt &= 0x1FFFFFFF;
    } else {
        nBytes = 0;
    }
    if (!pKeyMaster) return 0;
    if (pKeyChain && !IsNullRCKey(pKeyChain->pPeerKey)) {
        nResult = (nSalt & 0x1FFFFFFF) | 0x60000000;
        if (nBytes) {
            RCSaltyInitialize(pKeyChain->pEncrypt, pKeyChain->pPeerKey, nResult);
            RCEncrypt(pKeyChain->pEncrypt, pBuffer, nBytes);
        }
    } else if (!IsNullRCKey(pKeyMaster->pGameKey)
               && (pKeyMaster->nClientID != 0xFFFF || !pKeyChain || IsNullRSAKey(pKeyChain->pPubKey))) {
        nResult = (nSalt & 0x1FFFFFFF) | 0x20000000;
        if (nBytes) {
            RCSaltyInitialize(pKeyMaster->pEncrypt, pKeyMaster->pGameKey, nResult);
            RCEncrypt(pKeyMaster->pEncrypt, pBuffer, nBytes);
        }
    } else if (pKeyChain && !IsNullRSAKey(pKeyChain->pPubKey)
               && (pKeyMaster->nClientID == 0xFFFF || IsNullRCKey(pKeyChain->pPeerKey))) {
        nResult = (nSalt & 0x1FFFFFFF) | 0xE0000000;
        if (nBytes) RSAEncrypt(pKeyChain->pPubKey, pBuffer, pBuffer, nBytes);
    } else if (pKeyChain->nID != 0xFFFF && !IsNullRSAKey(pKeyMaster->pPubKey) && pKeyMaster->nClientID != 0xFFFF) {
        if (pKeyMaster->nMasterID == 0xFFFFFFFF || !(pKeyMaster->nMasterID & 0x80000000)) {
            GetSoftwareKeyPair(&keyPair.publicKey, &keyPair.privateKey);
            if (!IsNullRSAKey(&keyPair.publicKey)) {
                nResult = (nSalt & 0x1FFFFFFF) | 0x80000000;
                if (nBytes) RSAEncrypt(&keyPair.publicKey, pBuffer, pBuffer, nBytes);
            }
        }
    }
    return nResult;
}

unsigned int MEDIUS_CRYPT_SECTION(KM_Decrypt) KM_Decrypt(unsigned int nMasterID, unsigned int nID, unsigned int nSignature, unsigned char *pBuffer, unsigned int nBytes)
{
    RSA_KEYPAIR keyPair;
    RSA_KEYPAIR localKeyPair;
    unsigned int nSalt;
    unsigned int nResult;
    KEY_MASTER *pKeyMaster;
    KEY_CHAIN *pKeyChain;

    nResult = 0;
    pKeyMaster = GetKeyMaster(nMasterID);
    nSalt = 0;
    if (!pKeyMaster) return 0xFFFFFFFF;
    switch (nSignature & 0xE0000000) {
    case 0xE0000000:
        RSADecrypt(pKeyMaster->pPubKey, pKeyMaster->pPriKey, pBuffer, pBuffer, nBytes);
        break;
    case 0x80000000:
        GetSoftwareKeyPair(&keyPair.publicKey, &keyPair.privateKey);
        RSADecrypt(&keyPair.publicKey, &keyPair.privateKey, pBuffer, pBuffer, nBytes);
        break;
    case 0x60000000:
        pKeyChain = GetKeyChain(pKeyMaster, nID);
        if (!pKeyChain || IsNullRCKey(pKeyChain->pPeerKey)) {
            nResult = 0xFFFFFFFF;
        } else {
            RCSaltyInitialize(pKeyChain->pDecrypt, pKeyChain->pPeerKey, nSignature);
            RCDecrypt(pKeyChain->pDecrypt, pBuffer, nBytes);
        }
        break;
    case 0x20000000:
        if (IsNullRCKey(pKeyMaster->pGameKey)) {
            nResult = 0xFFFFFFFF;
        } else {
            RCSaltyInitialize(pKeyMaster->pDecrypt, pKeyMaster->pGameKey, nSignature);
            RCDecrypt(pKeyMaster->pDecrypt, pBuffer, nBytes);
        }
        break;
    case 0x40000000:
        nResult = 0xFFFFFFFF;
        break;
    case 0x00000000:
        break;
    default:
        nResult = 0xFFFFFFFF;
        break;
    }
    if (nBytes && !nResult) {
        KM_SHA1(pBuffer, nBytes, (unsigned char *)&nSalt, 4);
        nSalt = (nSalt & 0x1FFFFFFF) | (nSignature & 0xE0000000);
        if (nSignature != nSalt
            && ((nSignature & 0xE0000000) == 0xE0000000 || (nSignature & 0xE0000000) == 0x80000000)) {
            if ((nSignature & 0xE0000000) == 0x80000000) {
                GetSoftwareKeyPair(&localKeyPair.publicKey, &localKeyPair.privateKey);
                KM_RSAAdjust(pBuffer, &localKeyPair.publicKey);
            } else {
                KM_RSAAdjust(pBuffer, pKeyMaster->pPubKey);
            }
            KM_SHA1(pBuffer, nBytes, (unsigned char *)&nSalt, 4);
            nSalt = (nSalt & 0x1FFFFFFF) | (nSignature & 0xE0000000);
        }
        if (nSignature != nSalt) nResult = 0xFFFFFFFE;
    }
    return nResult;
}

unsigned int MEDIUS_CRYPT_SECTION(KM_Decrypt2) KM_Decrypt2(KEY_MASTER *pKeyMaster, KEY_CHAIN *pKeyChain, unsigned int nSignature, unsigned char *pBuffer, unsigned int nBytes)
{
    RSA_KEYPAIR keyPair;
    RSA_KEYPAIR localKeyPair;
    unsigned int nSalt;
    unsigned int nResult;

    nResult = 0;
    nSalt = 0;
    if (!pKeyMaster) return 0xFFFFFFFF;
    switch (nSignature & 0xE0000000) {
    case 0xE0000000:
        RSADecrypt(pKeyMaster->pPubKey, pKeyMaster->pPriKey, pBuffer, pBuffer, nBytes);
        break;
    case 0x80000000:
        GetSoftwareKeyPair(&keyPair.publicKey, &keyPair.privateKey);
        RSADecrypt(&keyPair.publicKey, &keyPair.privateKey, pBuffer, pBuffer, nBytes);
        break;
    case 0x60000000:
        if (!pKeyChain || IsNullRCKey(pKeyChain->pPeerKey)) {
            nResult = 0xFFFFFFFF;
        } else {
            RCSaltyInitialize(pKeyChain->pDecrypt, pKeyChain->pPeerKey, nSignature);
            RCDecrypt(pKeyChain->pDecrypt, pBuffer, nBytes);
        }
        break;
    case 0x20000000:
        if (IsNullRCKey(pKeyMaster->pGameKey)) {
            nResult = 0xFFFFFFFF;
        } else {
            RCSaltyInitialize(pKeyMaster->pDecrypt, pKeyMaster->pGameKey, nSignature);
            RCDecrypt(pKeyMaster->pDecrypt, pBuffer, nBytes);
        }
        break;
    case 0x40000000:
        nResult = 0xFFFFFFFF;
        break;
    case 0x00000000:
        break;
    default:
        nResult = 0xFFFFFFFF;
        break;
    }
    if (nBytes && !nResult) {
        KM_SHA1(pBuffer, nBytes, (unsigned char *)&nSalt, 4);
        nSalt = (nSalt & 0x1FFFFFFF) | (nSignature & 0xE0000000);
        if (nSignature != nSalt && (nSignature & 0xE0000000) == 0xE0000000) {
            if ((nSignature & 0xE0000000) == 0x80000000) {
                GetSoftwareKeyPair(&localKeyPair.publicKey, &localKeyPair.privateKey);
                KM_RSAAdjust(pBuffer, &localKeyPair.publicKey);
            } else {
                KM_RSAAdjust(pBuffer, pKeyMaster->pPubKey);
            }
            KM_SHA1(pBuffer, nBytes, (unsigned char *)&nSalt, 4);
            nSalt = (nSalt & 0x1FFFFFFF) | (nSignature & 0xE0000000);
        }
        if (nSignature != nSalt) nResult = 0xFFFFFFFE;
    }
    return nResult;
}

void MEDIUS_CRYPT_SECTION(KM_RSAAdjust) KM_RSAAdjust(unsigned char *pMessage, RSA_KEY *pPubKey)
{
    unsigned char message[512];
    unsigned char key[512];

    memset(message, 0, sizeof(message));
    memset(key, 0, sizeof(key));
    memcpy(message, pMessage, sizeof(RSA_KEY));
    memcpy(key, pPubKey, sizeof(RSA_KEY));
    lintAddIP(message, key);
    memcpy(pMessage, message, sizeof(RSA_KEY));
}

void MEDIUS_CRYPT_SECTION(GetSoftwareKeyPair) GetSoftwareKeyPair(RSA_KEY *pPublicKey, RSA_KEY *pPrivateKey)
{
    *pPublicKey = gCryptGlobals->gAppKeyPair.publicKey;
    *pPrivateKey = gCryptGlobals->gAppKeyPair.privateKey;
}
