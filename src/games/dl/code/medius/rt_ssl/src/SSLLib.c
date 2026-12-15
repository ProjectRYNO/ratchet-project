#include "common.h"

#define MEDIUS_SSL_SECTION(name) __attribute__((section(".medius_ssl_" #name)))

// Retained assembly and compiled functions keep their original retail slots.
#if !defined(M2CTX) && !defined(PERMUTER) && !defined(ALLOW_NONMATCHING)
#undef INCLUDE_ASM
#define INCLUDE_ASM(FOLDER, NAME) \
    __asm__(".section .medius_ssl_" #NAME ",\"ax\",@progbits\n" \
            ".set noat\n.set noreorder\n" \
            ".include \"" FOLDER "/" #NAME ".s\"\n" \
            ".set reorder\n.set at\n.text\n")
#endif

typedef void *(*SSL_MALLOC)(unsigned int);
typedef void (*SSL_FREE)(void *);
typedef unsigned int (*SSL_RANDOM)(void);
typedef struct { unsigned char b[0x20]; } SSL_RANDOMBLOCK;
typedef struct SSL {
    int eState;
    int ePendingCipher;
    int eClientCipher;
    int eServerCipher;
    unsigned int serverMsgOff;
    unsigned int serverMsgLen;
    unsigned int nNetOutSize;
    unsigned int nAppOutSize;
    unsigned int seqClientLo;
    unsigned int seqClientHi;
    unsigned int seqServerLo;
    unsigned int seqServerHi;
    int nError;
    void *pServerCert;
    unsigned int pad38;
    unsigned int timeNow;
    SSL_MALLOC pMalloc;
    SSL_FREE pFree;
    SSL_RANDOM pRandom;
    unsigned int sessionIdLen;
    unsigned char sessionId[0x20];
    unsigned char clientRandom[0x20];
    SSL_RANDOMBLOCK serverRandom;
    unsigned char preMaster[0x30];
    unsigned char masterSecret[0x30];
    unsigned char pad110[0x130 - 0x110];
    unsigned char clientKey[0x10];
    unsigned char serverKey[0x10];
    unsigned char shaCtx[0x60];
    unsigned char md5Ctx[0x60];
    unsigned char clientRC4[0x102];
    unsigned char serverRC4[0x102];
    unsigned int uiServerMessageSize;
    unsigned int uiAppoutMessageSize;
    unsigned char *serverMsg;
    unsigned char *appoutMsg;
    unsigned char netoutMsg[2048];
} SSL;


typedef struct TBSCERTIFICATE TBSCERTIFICATE;
typedef void (*CERT_FREE)(TBSCERTIFICATE *);
typedef void *(*CERT_ALLOC)(unsigned int);
extern SSL_MALLOC gMallocFunc;
extern SSL_FREE gFreeFunc;
extern SSL_RANDOM gRandomFunc;
extern unsigned int guiServerMessageSize;
extern unsigned int guiAppoutMessageSize;
extern int nSSLInstanceCount;
// SSLLib.c source path string used by assert (0x00199F28)
extern char mediusSSLLibSourceFile[];
// assert string "0 == nMsgSize" (0x0019A270)
extern char mediusSSLAssertZeroMsgSize[];
// assert string "pSSL->eState == SSLSTATE_SERVER_HELLO_DONE" (0x0019A280)
extern char mediusSSLAssertHelloDoneState[];
// assert string "nMsgLen == nMsgSize" (0x0019A2B0)
extern char mediusSSLAssertFinishedLen[];
// assert string on app-out buffer space (0x0019A310)
extern char mediusSSLAssertAppoutSpace[];

int memcmp(const void *, const void *, unsigned int);
void *memcpy(void *, const void *, unsigned int);
void __assert(const char *, int, const char *);
int rt_memory_allocate(void **p, unsigned long size);
void rt_memory_free(void **p);
unsigned int CreateNetMsg(SSL *pSSL, unsigned char cType, unsigned char *pMsg, unsigned int nSize);
unsigned int CreateFinishedMsg(SSL *pSSL, int bClient, unsigned char *pMsg, unsigned int nSize);
void CleanupCertificates(void);
void *DeleteCertificate(void *);
void DestroyCertificate(void *);
unsigned int randomMT(void);
void *MemAlloc(unsigned int nSize);
void MemFree(void *pData);

typedef void *(*SSL_MALLOC)(unsigned int);
typedef void (*SSL_FREE)(void *);
typedef unsigned int (*SSL_RANDOM)(void);
// assert string "nMsgSize == 2" in ParseAlertMsg (0x0019A3B8)
extern char mediusSSLAssertAlertMsgSize[];
extern char mediusSSLAssertRootCertStatus[];
extern char mediusSSLAssertMallocFunc[];
extern char mediusSSLAssertChangeCipherSize[];
extern char mediusSSLAssertChangeCipherByte[];
extern char mediusSSLAssertZero[];
void *memset(void *, int, unsigned int);
void CalcMasterSecret(unsigned char *a, unsigned char *b, unsigned char *c, unsigned char *d);
void CalcKeysFromMaster(SSL *pSSL);
void RC4Init(void *state, void *key, int len);
unsigned int CalculateMAC(SSL *pSSL, int bClient, unsigned char *out, unsigned char cType, unsigned char *pMsg, unsigned int nLen);
TBSCERTIFICATE *CreateCertificate(unsigned int status, CERT_ALLOC pAlloc, CERT_FREE pFree, unsigned int time);
unsigned int ParseCertificate(TBSCERTIFICATE *pCert, unsigned char *pData, unsigned int nSize);
unsigned int AuthenticateCertificate(TBSCERTIFICATE *pCert);
TBSCERTIFICATE *InsertCertificate(TBSCERTIFICATE *pCert);
extern char mediusSSLAssertCertMsgSize[];
extern char mediusSSLAssertCertParsed[];
extern char mediusSSLAssertZero[];
void RC4Code(void *state, unsigned char *data, unsigned int len);
extern char mediusSSLAssertCopySize[];
extern char mediusSSLAssertVerMajor[];
extern char mediusSSLAssertVerMinor[];
void *memmove(void *, const void *, unsigned int);
int VerifyServerMAC(SSL *pSSL, unsigned char cType, unsigned char *pMsg, unsigned int *pnLen);
unsigned int ParseChangeCipherSpec(SSL *pSSL, unsigned char *pMsg, unsigned int nMsgSize);
unsigned int ParseAlertMsg(SSL *pSSL, unsigned char *pMsg, unsigned int nMsgSize);
unsigned int ParseHandshake(SSL *pSSL, unsigned char *pMsg, unsigned int nMsgSize);
unsigned int ParseAppData(SSL *pSSL, unsigned char *pMsg, unsigned int nMsgSize);
void md5Update(void *ctx, unsigned char *data, unsigned int len);
void SHAUpdate(void *ctx, unsigned char *data, unsigned int len);
void md5Init(void *ctx);
void md5Final(unsigned char *out, void *ctx);
void SHAInit(void *ctx);
void SHAFinal(void *ctx, unsigned char *out, unsigned int len);
typedef struct { unsigned char b[0x60]; } SSL_HASHCTX;
extern char mediusSSLSenderClient[];
extern char mediusSSLSenderServer[];
extern char mediusSSLPad1[];
extern char mediusSSLPad2[];
extern char mediusSSLAssertFinishedMsgSize[];
unsigned int CreateAlertMsg(SSL *pSSL, unsigned char cCategory, unsigned char cType);

void *MEDIUS_SSL_SECTION(MemAlloc) MemAlloc(unsigned int nSize)
{
    void *p[4];
    p[0] = 0;
    rt_memory_allocate(p, nSize);
    return p[0];
}

void MEDIUS_SSL_SECTION(MemFree) MemFree(void *pData)
{
    void *p[4];
    p[0] = pData;
    rt_memory_free(p);
}

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/rt_ssl/src/SSLLib", func_01EDF468);

int MEDIUS_SSL_SECTION(SSL_Initialize) SSL_Initialize(SSL_MALLOC pMallocFunc, SSL_FREE pFreeFunc, SSL_RANDOM pRandomFunc, int a_iServerMsgSize, int a_iAppoutMsgSize)
{
    gMallocFunc = pMallocFunc;
    gFreeFunc = pFreeFunc;
    gRandomFunc = pRandomFunc;
    if (pMallocFunc == 0) {
        gMallocFunc = MemAlloc;
    }
    if (pFreeFunc == 0) {
        gFreeFunc = MemFree;
    }
    if (pRandomFunc == 0) {
        gRandomFunc = randomMT;
    }
    if (a_iServerMsgSize > 0) {
        guiServerMessageSize = a_iServerMsgSize;
    }
    if (a_iAppoutMsgSize > 0) {
        guiAppoutMessageSize = a_iAppoutMsgSize;
    }
    return 0;
}

int MEDIUS_SSL_SECTION(SSL_AddRootCertificate) SSL_AddRootCertificate(unsigned char *pData, unsigned int nLen, unsigned int time)
{
    TBSCERTIFICATE *p;
    unsigned int r;
    p = CreateCertificate(0x80, (CERT_ALLOC)gMallocFunc, (CERT_FREE)gFreeFunc, time);
    if (ParseCertificate(p, pData, nLen) != nLen) {
        DestroyCertificate(p);
        return -7;
    }
    r = AuthenticateCertificate(p);
    if (InsertCertificate(p) == 0) {
        DestroyCertificate(p);
        return -6;
    }
    if (r != 0xD4)
        __assert(mediusSSLLibSourceFile, 0xDF, mediusSSLAssertRootCertStatus);
    return 0;
}

int MEDIUS_SSL_SECTION(SSL_AddCRL) SSL_AddCRL(unsigned char *pCRL, unsigned int nLen)
{
    return 2;
}

int MEDIUS_SSL_SECTION(SSL_Create) SSL_Create(SSL **ppSSL)
{
    SSL *pSSL;
    if (gMallocFunc == 0) __assert(mediusSSLLibSourceFile, 0xFA, mediusSSLAssertMallocFunc);
    pSSL = (SSL *)gMallocFunc(0xC24);
    *ppSSL = pSSL;
    if (pSSL == 0) return -4;
    memset(pSSL, 0, 0xC24);
    pSSL->pMalloc = gMallocFunc;
    pSSL->pFree = gFreeFunc;
    pSSL->pRandom = gRandomFunc;
    pSSL->eState = 1;
    pSSL->uiServerMessageSize = guiServerMessageSize;
    pSSL->uiAppoutMessageSize = guiAppoutMessageSize;
    nSSLInstanceCount++;
    pSSL->serverMsg = gMallocFunc(guiServerMessageSize);
    pSSL->appoutMsg = gMallocFunc(guiAppoutMessageSize);
    pSSL->nError = 0;
    return 0;
}

int MEDIUS_SSL_SECTION(SSL_Destroy) SSL_Destroy(SSL *pSSL)
{
    if (pSSL != 0) {
        if (pSSL->pServerCert != 0) {
            DeleteCertificate(pSSL->pServerCert);
            DestroyCertificate(pSSL->pServerCert);
        }
        gFreeFunc(pSSL->appoutMsg);
        gFreeFunc(pSSL->serverMsg);
        gFreeFunc(pSSL);
        nSSLInstanceCount--;
    }
    return 0;
}

typedef enum { SCB_U0 = 1 } SCB_UE;
typedef struct {
    int eState;
    SCB_UE time;
    int pad8;
    unsigned int certStatus;
    unsigned char *pServerData;
    unsigned int nServerData;
    unsigned char *pAppData;
    unsigned int nAppData;
    unsigned char * pNetOut;
    unsigned int nNetOut;
    unsigned char * pAppOut;
    unsigned int nAppOut;
} SSL_CALLBACK_INFO;
unsigned int CreateClientHelloMsg(SSL *pSSL, unsigned char *pMsg, unsigned int nSize);
unsigned int CreateClientKeyExchangeMsg(SSL *pSSL, unsigned char *pMsg, unsigned int nSize);
unsigned int CreateChangeCipherSpecMsg(SSL *pSSL, unsigned char *pMsg, unsigned int nSize);
unsigned int CreateClientFinishedMsg(SSL *pSSL, unsigned char *pMsg, unsigned int nSize);

int MEDIUS_SSL_SECTION(SSL_Callback) SSL_Callback(SSL_CALLBACK_INFO *pInfo, SSL *pSSL)
{
    unsigned int nUsed;
    unsigned int nSize;
    int eNew, eOld;
    unsigned int time;

    if (pSSL == 0 || pInfo == 0) return -1;
    pInfo->nNetOut = 0;
    pInfo->nAppOut = 0;
    *(SCB_UE *)&pSSL->nNetOutSize = 0;
    *(SCB_UE *)&pSSL->nAppOutSize = 0;
    eNew = pInfo->eState;
    time = pInfo->time;
    eOld = pSSL->eState;
    pSSL->nError = 0;
    pInfo->pNetOut = 0;
    pInfo->pAppOut = 0;
    pSSL->timeNow = time;
    if (eNew != eOld) {
        pSSL->eState = eNew;
        switch (pSSL->eState) {
        case 3:
            pSSL->pad38 = pSSL->timeNow;
            pSSL->eState = 5;
            pSSL->eClientCipher = 0;
            pSSL->eServerCipher = 0;
            pSSL->serverMsgOff = 0;
            pSSL->serverMsgLen = 0;
            nSize = CreateClientHelloMsg(pSSL, pSSL->netoutMsg, 0x800);
            pSSL->nNetOutSize += nSize;
            pSSL->eState = 6;
            break;
        case 0x30:
            CreateAlertMsg(pSSL, 1, 0);
            pSSL->eState = 0x31;
            break;
        case 0x32:
            pSSL->eState = 2;
            break;
        }
    }
    pInfo->eState = pSSL->eState;
    nUsed = 0;
    while (pInfo->pServerData != 0 && nUsed < pInfo->nServerData) {
        nSize = pInfo->nServerData - nUsed;
        if (pSSL->uiServerMessageSize / 2 < nSize) nSize = pSSL->uiServerMessageSize / 2;
        nUsed += ParseServerMsg(pSSL, pInfo->pServerData + nUsed, nSize);
        if (pSSL->nError) return pSSL->nError;
    }
    do {
        pInfo->eState = pSSL->eState;
        switch (pSSL->eState) {
        case 9:
            pInfo->certStatus = AuthenticateCertificate(pSSL->pServerCert);
            if ((pInfo->certStatus & 0x14) == 0x14) {
                pInfo->eState = pSSL->eState = 0xA;
            } else {
                pInfo->eState = pSSL->eState = 0xB;
            }
            break;
        case 10:
            pSSL->eState = 0x10;
            break;
        case 15:
            pSSL->eState = 0x10;
            break;
        case 11:
        case 12:
            pSSL->eState = 0x33;
            break;
        case 16:
            nSize = CreateClientKeyExchangeMsg(pSSL, pSSL->netoutMsg + pSSL->nNetOutSize, 0x800 - pSSL->nNetOutSize);
            pSSL->nNetOutSize += nSize;
            pSSL->eState = 0x12;
            break;
        case 18:
            pSSL->nNetOutSize += CreateChangeCipherSpecMsg(pSSL, pSSL->netoutMsg + pSSL->nNetOutSize, 0x800 - pSSL->nNetOutSize);
            nSize = CreateClientFinishedMsg(pSSL, pSSL->netoutMsg + pSSL->nNetOutSize, 0x800 - pSSL->nNetOutSize);
            pSSL->nNetOutSize += nSize;
            pSSL->eState = 0x14;
            break;
        case 19:
            pSSL->nNetOutSize += CreateChangeCipherSpecMsg(pSSL, pSSL->netoutMsg + pSSL->nNetOutSize, 0x800 - pSSL->nNetOutSize);
            nSize = CreateClientFinishedMsg(pSSL, pSSL->netoutMsg + pSSL->nNetOutSize, 0x800 - pSSL->nNetOutSize);
            pSSL->nNetOutSize += nSize;
            pSSL->eState = 0x15;
            break;
        case 21:
            pSSL->eState = 0x20;
            break;
        case 0x33:
            pSSL->eState = 0x34;
            break;
        }
    } while (pInfo->eState != pSSL->eState);
    if (pInfo->nAppData != 0 && pInfo->pAppData != 0) {
        if (pSSL->eState != 0x20) return -5;
        CreateNetMsg(pSSL, 0x17, pInfo->pAppData, pInfo->nAppData);
    }
    if (pSSL->nNetOutSize) {
        pInfo->nNetOut = pSSL->nNetOutSize;
        pInfo->pNetOut = (unsigned char *)pSSL->netoutMsg;
    }
    if (pSSL->nAppOutSize) {
        pInfo->nAppOut = pSSL->nAppOutSize;
        pInfo->pAppOut = (unsigned char *)pSSL->appoutMsg;
    }
    return 0;
}

int MEDIUS_SSL_SECTION(SSL_Cleanup) SSL_Cleanup(void)
{
    CleanupCertificates();
    gRandomFunc = 0;
    gFreeFunc = 0;
    gMallocFunc = 0;
    guiServerMessageSize = 0;
    return 0;
}

unsigned int MEDIUS_SSL_SECTION(ParseServerMsg) ParseServerMsg(SSL *pSSL, unsigned char *pData, unsigned int nSize)
{
    unsigned int nMsgSize;
    unsigned int nLength;
    unsigned int nCipher;
    unsigned int nUsed;
    unsigned int nProcessed;
    unsigned int nCopySize;
    unsigned int nRecordSize;
    unsigned char *pMsg;
    unsigned char cType;
    unsigned char verMajor;
    unsigned char verMinor;

    nProcessed = 0;
    nUsed = 0;
    pSSL->nError = 0;
    while ((nSize || nProcessed) && !pSSL->nError) {
        if (pSSL->serverMsgOff && nSize) {
            if (pSSL->serverMsgLen) {
                memmove(pSSL->serverMsg, pSSL->serverMsg + pSSL->serverMsgOff, pSSL->serverMsgLen);
            }
            pSSL->serverMsgOff = 0;
        }
        nCopySize = pSSL->uiServerMessageSize - pSSL->serverMsgLen - pSSL->serverMsgOff;
        if (nSize < nCopySize) nCopySize = nSize;
        if (nCopySize) {
            if (pSSL->serverMsgOff + pSSL->serverMsgLen + nCopySize > pSSL->uiServerMessageSize) {
                pSSL->nError = -2;
                __assert(mediusSSLLibSourceFile, 0x287, mediusSSLAssertCopySize);
                break;
            }
            memcpy(pSSL->serverMsg + pSSL->serverMsgOff + pSSL->serverMsgLen, pData, nCopySize);
            nSize -= nCopySize;
            pData += nCopySize;
            nUsed += nCopySize;
            pSSL->serverMsgLen += nCopySize;
        } else if (!nProcessed) {
            break;
        }
        pMsg = pSSL->serverMsg + pSSL->serverMsgOff;
        nProcessed = 0;
        if (pSSL->serverMsgLen < 5) continue;
        cType = *pMsg++;
        verMajor = *pMsg++;
        verMinor = *pMsg++;
        nLength = *pMsg++;
        nLength <<= 8;
        nLength += *pMsg++;
        if (verMajor != 3 || verMinor != 0) {
            pSSL->nError = -2;
            if (verMajor != 3) __assert(mediusSSLLibSourceFile, 0x2B7, mediusSSLAssertVerMajor);
            if (verMinor != 0) __assert(mediusSSLLibSourceFile, 0x2B8, mediusSSLAssertVerMinor);
            break;
        }
        nRecordSize = nLength + 5;
        if (pSSL->serverMsgLen < nRecordSize) continue;
        nMsgSize = nLength;
        nCipher = pSSL->eServerCipher;
        switch (nCipher) {
        case 0:
            break;
        case 3:
        case 4:
        case 5:
            RC4Code(pSSL->serverRC4, pMsg, nMsgSize);
            if (VerifyServerMAC(pSSL, cType, pMsg, &nMsgSize)) pSSL->nError = -2;
            break;
        default:
            pSSL->nError = -2;
            break;
        }
        if (!pSSL->nError) {
            switch (cType) {
            case 0x14:
                ParseChangeCipherSpec(pSSL, pMsg, nMsgSize);
                break;
            case 0x15:
                ParseAlertMsg(pSSL, pMsg, nMsgSize);
                break;
            case 0x16:
                ParseHandshake(pSSL, pMsg, nMsgSize);
                break;
            case 0x17:
                ParseAppData(pSSL, pMsg, nMsgSize);
                break;
            default:
                __assert(mediusSSLLibSourceFile, 0x2F1, mediusSSLAssertZero);
                break;
            }
        }
        nProcessed = nRecordSize;
        pSSL->serverMsgOff += nProcessed;
        pSSL->serverMsgLen -= nProcessed;
    }
    if (pSSL->serverMsgLen >= pSSL->uiServerMessageSize) {
        pSSL->nError = -2;
        __assert(mediusSSLLibSourceFile, 0x301, mediusSSLAssertZero);
    }
    return nUsed;
}

extern char D_19A110[];
extern char D_19A128[];
unsigned int MEDIUS_SSL_SECTION(ParseHandshake) ParseHandshake(SSL *pSSL, unsigned char *pMsg, unsigned int nMsgSize)
{
    unsigned int nUsed = 0;
    unsigned char *pHdr;
    unsigned int len;
    unsigned int ret;
    unsigned int type;

    if (nMsgSize < 4) return -2;
    while (nUsed < nMsgSize) {
        pHdr = pMsg;
        nUsed += 4;
        len = pHdr[1];
        pMsg = pHdr + 4;
        len <<= 8;
        len += pHdr[2];
        len <<= 8;
        len += pHdr[3];
        type = pHdr[0];
        if (nMsgSize < nUsed + len) return -2;
        ret = len;
        switch (type) {
        case 0:
        case 12:
        case 13:
        case 15:
        case 16:
            break;
        case 2:
            ret = ParseServerHello(pSSL, pMsg, len);
            break;
        case 11:
            ret = ParseCertificateMsg(pSSL, pMsg, len);
            break;
        case 14:
            ret = ParseServerHelloDone(pSSL, pMsg, len);
            break;
        case 20:
            if (VerifyServerFinished(pSSL, pMsg, len) == 0) {
                if (pSSL->eState == 0x11) {
                    pSSL->eState = 0x13;
                } else if (pSSL->eState == 0x14) {
                    pSSL->eState = 0x15;
                } else {
                    __assert(mediusSSLLibSourceFile, 0x35E, mediusSSLAssertZero);
                }
            } else {
                __assert(mediusSSLLibSourceFile, 0x364, mediusSSLAssertZero);
            }
            break;
        }
        if (ret != len) __assert(mediusSSLLibSourceFile, 0x369, D_19A110);
        pMsg += ret;
        nUsed += ret;
        md5Update(pSSL->md5Ctx, pHdr, pMsg - pHdr);
        SHAUpdate(pSSL->shaCtx, pHdr, pMsg - pHdr);
    }
    if (nUsed != nMsgSize) __assert(mediusSSLLibSourceFile, 0x377, D_19A128);
    return nUsed;
}

unsigned int MEDIUS_SSL_SECTION(ParseChangeCipherSpec) ParseChangeCipherSpec(SSL *pSSL, unsigned char *pMsg, unsigned int nMsgSize)
{
    if (nMsgSize != 1) __assert(mediusSSLLibSourceFile, 0x385, mediusSSLAssertChangeCipherSize);
    if (pMsg[0] != 1) __assert(mediusSSLLibSourceFile, 0x386, mediusSSLAssertChangeCipherByte);
    if (pSSL->eClientCipher == 0 && pSSL->eServerCipher == 0) {
        CalcKeysFromMaster(pSSL);
    }
    pSSL->eServerCipher = pSSL->ePendingCipher;
    if (pSSL->ePendingCipher == 3 || pSSL->ePendingCipher == 4) {
        RC4Init(pSSL->serverRC4, pSSL->serverKey, 0x10);
    } else {
        __assert(mediusSSLLibSourceFile, 0x3AB, mediusSSLAssertZero);
    }
    pSSL->seqServerLo = 0;
    pSSL->seqServerHi = 0;
    return nMsgSize;
}

extern char D_19A1B8[];
extern char D_19A200[];
extern char D_19A218[];
unsigned int MEDIUS_SSL_SECTION(ParseServerHello) ParseServerHello(SSL *pSSL, unsigned char *pMsg, unsigned int nMsgSize)
{
    unsigned int n = 2;
    unsigned int len;
    unsigned int cipher;
    unsigned char verMajor, verMinor;

    verMajor = *pMsg++;
    verMinor = *pMsg++;
    if (verMajor != 3 || verMinor != 0) __assert(mediusSSLLibSourceFile, 0x3C9, D_19A1B8);
    pSSL->serverRandom = *(SSL_RANDOMBLOCK *)pMsg;
    pMsg += 0x20;
    n += 0x20;
    len = *pMsg++;
    n++;
    if (len != 0) {
        if (pSSL->sessionIdLen == len && memcmp(pSSL->sessionId, pMsg, len) == 0) {
            pSSL->eState = 0x11;
        } else {
            memcpy(pSSL->sessionId, pMsg, len);
        }
        pMsg += len;
        n += len;
    }
    pSSL->sessionIdLen = len;
    cipher = *pMsg++;
    cipher <<= 8;
    cipher += *pMsg;
    if (pMsg[1] != 0) __assert(mediusSSLLibSourceFile, 0x3F1, D_19A200);
    if (cipher != 3 && cipher != 4) __assert(mediusSSLLibSourceFile, 0x3F2, D_19A218);
    n += 3;
    pSSL->ePendingCipher = cipher;
    if (n != nMsgSize) __assert(mediusSSLLibSourceFile, 0x3F7, D_19A128);
    return n;
}

unsigned int MEDIUS_SSL_SECTION(ParseServerHelloDone) ParseServerHelloDone(SSL *pSSL, unsigned char *pMsg, unsigned int nMsgSize)
{
    if (nMsgSize != 0) {
        __assert(mediusSSLLibSourceFile, 0x405, mediusSSLAssertZeroMsgSize);
    }
    if (pSSL->eState != 8) {
        __assert(mediusSSLLibSourceFile, 0x408, mediusSSLAssertHelloDoneState);
    }
    pSSL->eState = 9;
    return nMsgSize;
}

unsigned int MEDIUS_SSL_SECTION(VerifyServerFinished) VerifyServerFinished(SSL *pSSL, unsigned char *pMsg, unsigned int nMsgSize)
{
    unsigned char buf[48];
    unsigned char len;
    len = CreateFinishedMsg(pSSL, 0, buf, 0x24);
    if (len != nMsgSize) {
        __assert(mediusSSLLibSourceFile, 0x423, mediusSSLAssertFinishedLen);
    }
    return memcmp(pMsg, buf, len | nMsgSize);
}

unsigned int MEDIUS_SSL_SECTION(ParseCertificateMsg) ParseCertificateMsg(SSL *pSSL, unsigned char *pMsg, unsigned int nMsgSize)
{
    unsigned int i = 3;
    unsigned int total, len, n;
    TBSCERTIFICATE *pCert;
    total = *pMsg++;
    total <<= 8;
    total += *pMsg++;
    total <<= 8;
    total += *pMsg++;
    if (total + i != nMsgSize) __assert(mediusSSLLibSourceFile, 0x440, mediusSSLAssertCertMsgSize);
    while (i < nMsgSize) {
        len = *pMsg++;
        len <<= 8;
        len += *pMsg++;
        len <<= 8;
        len += *pMsg++;
        pCert = CreateCertificate(0, (CERT_ALLOC)gMallocFunc, (CERT_FREE)gFreeFunc, pSSL->timeNow);
        i += 3;
        n = ParseCertificate(pCert, pMsg, len);
        pMsg += len;
        if (n != len) __assert(mediusSSLLibSourceFile, 0x451, mediusSSLAssertCertParsed);
        i += len;
        if (pSSL->pServerCert == 0) {
            pSSL->pServerCert = pCert;
        } else if (InsertCertificate(pCert) == 0) {
            DestroyCertificate(pCert);
        }
    }
    pSSL->eState = 8;
    return i;
}

unsigned int MEDIUS_SSL_SECTION(ParseAppData) ParseAppData(SSL *pSSL, unsigned char *pMsg, unsigned int nMsgSize)
{
    if (pSSL->uiAppoutMessageSize - pSSL->nAppOutSize < nMsgSize) {
        __assert(mediusSSLLibSourceFile, 0x470, mediusSSLAssertAppoutSpace);
    }
    memcpy(pSSL->appoutMsg + pSSL->nAppOutSize, pMsg, nMsgSize);
    pSSL->nAppOutSize += nMsgSize;
    return nMsgSize;
}

unsigned int MEDIUS_SSL_SECTION(CreateFinishedMsg) CreateFinishedMsg(SSL *pSSL, int bClient, unsigned char *pMsg, unsigned int nSize)
{
    SSL_HASHCTX md5 = *(SSL_HASHCTX *)pSSL->md5Ctx;
    SSL_HASHCTX sha;
    unsigned char *p;
    unsigned int len;

    md5Update(&md5, bClient ? (unsigned char *)mediusSSLSenderClient : (unsigned char *)mediusSSLSenderServer, 4);
    md5Update(&md5, pSSL->masterSecret, 0x30);
    md5Update(&md5, (unsigned char *)mediusSSLPad1, 0x30);
    md5Final(pMsg, &md5);
    p = pMsg + 0x10;
    md5Init(&md5);
    md5Update(&md5, pSSL->masterSecret, 0x30);
    md5Update(&md5, (unsigned char *)mediusSSLPad2, 0x30);
    md5Update(&md5, pMsg, 0x10);
    md5Final(pMsg, &md5);
    sha = *(SSL_HASHCTX *)pSSL->shaCtx;
    SHAUpdate(&sha, bClient ? (unsigned char *)mediusSSLSenderClient : (unsigned char *)mediusSSLSenderServer, 4);
    SHAUpdate(&sha, pSSL->masterSecret, 0x30);
    SHAUpdate(&sha, (unsigned char *)mediusSSLPad1, 0x28);
    SHAFinal(&sha, p, 0x14);
    SHAInit(&sha);
    SHAUpdate(&sha, pSSL->masterSecret, 0x30);
    SHAUpdate(&sha, (unsigned char *)mediusSSLPad2, 0x28);
    SHAUpdate(&sha, p, 0x14);
    SHAFinal(&sha, p, 0x14);
    p += 0x14;
    len = p - pMsg;
    if (nSize < len) __assert(mediusSSLLibSourceFile, 0x4A9, mediusSSLAssertFinishedMsgSize);
    return len;
}

unsigned int MEDIUS_SSL_SECTION(CalculateMAC) CalculateMAC(SSL *pSSL, int bClient, unsigned char *out, unsigned char cType, unsigned char *pMsg, unsigned int nLen)
{
    unsigned char seq[11];
    SSL_HASHCTX md5;
    SSL_HASHCTX sha;
    unsigned char *p;
    unsigned char *pKey;
    unsigned int lo;
    unsigned int hi;
    unsigned int cipher;
    unsigned int outLen;

    if (bClient) {
        lo = pSSL->seqClientLo;
        pKey = pSSL->pad110;
        cipher = pSSL->eClientCipher;
        hi = pSSL->seqClientHi;
        pSSL->seqClientLo = lo + 1;
        if (pSSL->seqClientLo == 0) pSSL->seqClientHi = hi + 1;
    } else {
        lo = pSSL->seqServerLo;
        pKey = pSSL->pad110 + 0x10;
        cipher = pSSL->eServerCipher;
        hi = pSSL->seqServerHi;
        pSSL->seqServerLo = lo + 1;
        if (pSSL->seqServerLo == 0) pSSL->seqServerHi = hi + 1;
    }
    p = seq;
    *p++ = hi >> 24;
    *p++ = hi >> 16;
    *p++ = hi >> 8;
    *p++ = hi;
    *p++ = lo >> 24;
    *p++ = lo >> 16;
    *p++ = lo >> 8;
    *p++ = lo;
    *p++ = cType;
    *p++ = nLen >> 8;
    *p++ = nLen;
    switch (cipher) {
    case 3:
    case 4:
        outLen = 0x10;
        md5Init(&md5);
        md5Update(&md5, pKey, 0x10);
        md5Update(&md5, (unsigned char *)mediusSSLPad1, 0x30);
        md5Update(&md5, seq, p - seq);
        md5Update(&md5, pMsg, nLen);
        md5Final(out, &md5);
        md5Init(&md5);
        md5Update(&md5, pKey, 0x10);
        md5Update(&md5, (unsigned char *)mediusSSLPad2, 0x30);
        md5Update(&md5, out, 0x10);
        md5Final(out, &md5);
        break;
    case 5:
        outLen = 0x14;
        SHAInit(&sha);
        SHAUpdate(&sha, pKey, 0x10);
        SHAUpdate(&sha, (unsigned char *)mediusSSLPad1, 0x28);
        SHAUpdate(&sha, seq, p - seq);
        SHAUpdate(&sha, pMsg, nLen);
        SHAFinal(&sha, out, 0x14);
        SHAInit(&sha);
        SHAUpdate(&sha, pKey, 0x10);
        SHAUpdate(&sha, (unsigned char *)mediusSSLPad2, 0x28);
        SHAUpdate(&sha, out, 0x14);
        SHAFinal(&sha, out, 0x14);
        break;
    default:
        outLen = 0;
        __assert(mediusSSLLibSourceFile, 0x51A, mediusSSLAssertZero);
        break;
    }
    return outLen;
}

extern char D_19A380[];
unsigned int MEDIUS_SSL_SECTION(CreateNetMsg) CreateNetMsg(SSL *pSSL, unsigned char cType, unsigned char *pMsg, unsigned int nSize)
{
    unsigned char *p;
    unsigned char *start;
    unsigned char *data;
    unsigned int len, macLen, r, n, total;
    unsigned int c;
    p = pSSL->netoutMsg + pSSL->nNetOutSize;
    start = p;
    c = pSSL->eClientCipher;
    if (c < 3) goto bad;
    if (c < 5) {
        macLen = 0x10;
    } else if (c == 5) {
        macLen = 0x14;
    } else {
bad:
        __assert(mediusSSLLibSourceFile, 0x53B, mediusSSLAssertZero);
        macLen = 0x10;
    }
    *p++ = cType;
    len = nSize + macLen;
    *p++ = 3;
    *p++ = 0;
    *p++ = len >> 8;
    *p++ = len;
    len -= macLen;
    memcpy(p, pMsg, nSize);
    data = p;
    p += len;
    r = CalculateMAC(pSSL, 1, p, *start, data, len);
    len += macLen;
    p += r;
    RC4Code(pSSL->clientRC4, data, len);
    total = p - start;
    if (p - data != len) __assert(mediusSSLLibSourceFile, 0x562, D_19A380);
    pSSL->nNetOutSize += total;
    return total;
}

unsigned int MEDIUS_SSL_SECTION(ParseAlertMsg) ParseAlertMsg(SSL *pSSL, unsigned char *pMsg, unsigned int nMsgSize)
{
    if (nMsgSize != 2) {
        __assert(mediusSSLLibSourceFile, 0x573, mediusSSLAssertAlertMsgSize);
    }
    if (pMsg[1] == 0) {
        CreateAlertMsg(pSSL, 1, 0);
        pSSL->eState = 0x31;
    } else {
        pSSL->eState = 0x31;
    }
    return nMsgSize;
}

unsigned int MEDIUS_SSL_SECTION(CreateAlertMsg) CreateAlertMsg(SSL *pSSL, unsigned char cCategory, unsigned char cType)
{
    unsigned char msg[2];
    msg[0] = cCategory;
    msg[1] = cType;
    return CreateNetMsg(pSSL, 0x15, msg, 2);
}
