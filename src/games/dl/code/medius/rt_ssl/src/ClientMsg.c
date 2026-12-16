#include "common.h"

#define MEDIUS_CLIENTMSG_SECTION(name) __attribute__((section(".medius_clientmsg_" #name)))

// Retained assembly and compiled functions keep their original retail slots.
#if !defined(M2CTX) && !defined(PERMUTER) && !defined(ALLOW_NONMATCHING)
#undef INCLUDE_ASM
#define INCLUDE_ASM(FOLDER, NAME) \
    __asm__(".section .medius_clientmsg_" #NAME ",\"ax\",@progbits\n" \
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
    unsigned char pad414x[0x414 - 0x414];
    unsigned int uiServerMessageSize;
    unsigned int uiAppoutMessageSize;
    unsigned char *serverMsg;
    unsigned char *appoutMsg;
    unsigned char netoutMsg[2048];
} SSL;
extern SSL_MALLOC gMallocFunc;
extern SSL_FREE gFreeFunc;
extern SSL_RANDOM gRandomFunc;
extern unsigned int guiServerMessageSize;
extern unsigned int guiAppoutMessageSize;
extern int nSSLInstanceCount;
extern char mediusSSLLibSourceFile[];
extern char mediusClientMsgSourceFile[];
extern char mediusClientMsgAssertZero[];
void __assert(const char *, int, const char *);
int memcmp(const void *, const void *, unsigned int);
void *memset(void *, int, unsigned int);
void CalcMasterSecret(unsigned char *a, unsigned char *b, unsigned char *c, unsigned char *d);
void CalcKeysFromMaster(SSL *pSSL);
void RC4Init(void *state, void *key, int len);
unsigned int CalculateMAC(SSL *pSSL, int bClient, unsigned char *out, unsigned char cType, unsigned char *pMsg, unsigned int nLen);
typedef struct TBSCERTIFICATE TBSCERTIFICATE;
typedef void (*CERT_FREE)(TBSCERTIFICATE *);
typedef void *(*CERT_ALLOC)(unsigned int);
TBSCERTIFICATE *CreateCertificate(unsigned int status, CERT_ALLOC pAlloc, CERT_FREE pFree, unsigned int time);
unsigned int ParseCertificate(TBSCERTIFICATE *pCert, unsigned char *pData, unsigned int nSize);
unsigned int AuthenticateCertificate(TBSCERTIFICATE *pCert);
TBSCERTIFICATE *InsertCertificate(TBSCERTIFICATE *pCert);
void DestroyCertificate(TBSCERTIFICATE *pCert);

void *memcpy(void *, const void *, unsigned int);
void RC4Code(void *state, unsigned char *data, unsigned int len);
unsigned int CreateFinishedMsg(SSL *pSSL, int bClient, unsigned char *pMsg, unsigned int nSize);
void md5Update(void *ctx, unsigned char *data, unsigned int len);
void SHAUpdate(void *ctx, unsigned char *data, unsigned int len);
unsigned int CreateChangeCipherSpecMsg(SSL *pSSL, unsigned char *pMsg);
int VerifyServerMAC(SSL *pSSL, unsigned char cType, unsigned char *pMsg, unsigned int *pnLen);

typedef struct { unsigned char b[0x10]; } SSL_RAND16;
extern unsigned char SSL_RSA_WITH_RC4_128_MD5[];
void md5Init(void *ctx);
void SHAInit(void *ctx);

unsigned int MEDIUS_CLIENTMSG_SECTION(CreateClientHelloMsg) CreateClientHelloMsg(SSL *pSSL, unsigned char *pMsg, unsigned int nSize)
{
    unsigned char *q = pSSL->serverRandom.b;
    unsigned char *p;
    unsigned char *body;
    unsigned int len;
    unsigned int total;
    unsigned int i;
    unsigned char *cs;
    unsigned int t;
    unsigned int u;

    md5Init(pSSL->md5Ctx);
    SHAInit(pSSL->shaCtx);
    memset(pSSL->clientRandom, 0, 0x20);
    memset(q, 0, 0x20);
    if (pSSL->sessionIdLen == 0) {
        body = pMsg + 2;
        pMsg[0] = 0x80;
        pMsg[1] = 0;
        pMsg[2] = 1;
        pMsg[3] = 3;
        pMsg[4] = 0;
        pMsg[5] = 0;
        pMsg[6] = 3;
        pMsg[7] = 0;
        pMsg[8] = 0;
        pMsg[9] = 0;
        pMsg[0xA] = 0x10;
        pMsg[0xB] = SSL_RSA_WITH_RC4_128_MD5[0];
        pMsg[0xC] = SSL_RSA_WITH_RC4_128_MD5[1];
        pMsg[0xD] = SSL_RSA_WITH_RC4_128_MD5[2];
        q = pMsg + 0xE;
        i = 0x10;
        do {
            unsigned int r = pSSL->pRandom();
            q[--i] = r;
            t = r >> 8;
            q[--i] = t;
            t = r >> 16;
            q[--i] = t;
            t = r >> 24;
            q[--i] = t;
        } while (i != 0);
        *(SSL_RAND16 *)(pSSL->clientRandom + 0x10) = *(SSL_RAND16 *)q;
        q += 0x10;
        len = q - body;
        total = q - pMsg;
        pMsg[1] = len;
    } else {
        pSSL->clientRandom[0] = pSSL->timeNow >> 24;
        pSSL->clientRandom[1] = ((volatile unsigned short *)&pSSL->timeNow)[1];
        pSSL->clientRandom[2] = pSSL->timeNow >> 8;
        pSSL->clientRandom[3] = pSSL->timeNow;
        p = pSSL->clientRandom + 4;
        if (p < q) {
            do {
                unsigned int r = pSSL->pRandom();
                *p++ = r;
                u = r >> 8;
                *p++ = u;
                u = r >> 16;
                *p++ = u;
                u = r >> 24;
                *p++ = u;
            } while (p < q);
        }
        body = pMsg + 5;
        pMsg[1] = 3;
        pMsg[0] = 0x16;
        pMsg[2] = 0;
        pMsg[3] = 0;
        pMsg[4] = 0;
        pMsg[5] = 1;
        pMsg[9] = 3;
        pMsg[6] = 0;
        pMsg[7] = 0;
        pMsg[8] = 0;
        pMsg[0xA] = 0;
        q = pMsg + 0x2C;
        __builtin_memcpy(pMsg + 0xB, pSSL->clientRandom, 0x20);
        pMsg[0x2B] = pSSL->sessionIdLen;
        memcpy(q, pSSL->clientRandom - pSSL->sessionIdLen, pSSL->sessionIdLen);
        q += pSSL->sessionIdLen;
        *q++ = 0;
        *q++ = 2;
        *q++ = SSL_RSA_WITH_RC4_128_MD5[1];
        *q++ = SSL_RSA_WITH_RC4_128_MD5[2];
        *q++ = 1;
        *q++ = 0;
        len = q - body;
        total = q - pMsg;
        pMsg[4] = len;
        pMsg[3] = len >> 8;
        len -= 4;
        pMsg[8] = len;
        pMsg[7] = len >> 8;
        len += 4;
    }
    md5Update(pSSL->md5Ctx, body, len);
    SHAUpdate(pSSL->shaCtx, body, len);
    return total;
}

// assert string "NULL != pSSL->pServerCert" (0x00199E40)
extern char D_199E40[];
typedef struct { unsigned char b[0x30]; } SSL_PREMASTER_BLOCK;
unsigned int GetCertificatePubKeyLen(TBSCERTIFICATE *pCert);
unsigned int EncryptByCertificate(TBSCERTIFICATE *pCert, unsigned char *pData, unsigned int nDataSize);

unsigned int MEDIUS_CLIENTMSG_SECTION(CreateClientKeyExchangeMsg) CreateClientKeyExchangeMsg(SSL *pSSL, unsigned char *pMsg, unsigned int nSize)
{
    unsigned int keyLen;
    unsigned int n;
    unsigned char *p;
    unsigned char *q;
    unsigned char *d;
    unsigned int rnd;
    unsigned int t;
    unsigned int r;
    unsigned char *pRec;
    unsigned int recLen;
    unsigned char b;

    if (!pSSL->pServerCert) __assert(mediusClientMsgSourceFile, 0x148, D_199E40);
    if (!pSSL->pServerCert) return 0;
    n = 0x30;
    keyLen = GetCertificatePubKeyLen((TBSCERTIFICATE *)pSSL->pServerCert);
    if (!keyLen) {
        __asm__("" ::: "$2"); // fake match: scheduling
        return 0;
    }
    p = pSSL->preMaster + 0x30;
    do {
        p--;
        rnd = pSSL->pRandom();
        n -= 4;
        *p = rnd;
        p--;
        t = rnd >> 8;
        *p = t;
        t = rnd >> 16;
        p--;
        *p = t;
        t = rnd >> 24;
        p--;
        *p = t;
    } while (n);
    recLen = keyLen + 4;
    pSSL->preMaster[0] = 3;
    pSSL->preMaster[1] = 0;
    q = pMsg + 9;
    pMsg[0] = 0x16;
    pMsg[1] = 3;
    pMsg[3] = recLen >> 8;
    pRec = pMsg + 5;
    pMsg[2] = 0;
    pMsg[4] = recLen;
    *pRec = 0x10;
    pMsg[6] = keyLen >> 16;
    pMsg[7] = keyLen >> 8;
    pMsg[8] = keyLen;
    n = keyLen - 0x30;
    if (n) {
        do {
            do {
                b = pSSL->pRandom();
            } while (b == 0);
            n--;
            q[n] = b;
        } while (n);
    }
    p = q + keyLen;
    d = p - 0x30;
    r = p - pMsg;
    q[1] = 2;
    q[0] = 0;
    d[-1] = 0;
    *(SSL_PREMASTER_BLOCK *)d = *(SSL_PREMASTER_BLOCK *)pSSL->preMaster;
    EncryptByCertificate((TBSCERTIFICATE *)pSSL->pServerCert, q, keyLen);
    md5Update(pSSL->md5Ctx, pRec, recLen);
    SHAUpdate(pSSL->shaCtx, pRec, recLen);
    return r;
}

unsigned int MEDIUS_CLIENTMSG_SECTION(CreateChangeCipherSpecMsg) CreateChangeCipherSpecMsg(SSL *pSSL, unsigned char *pMsg)
{
    pMsg[0] = 0x14;
    pMsg[1] = 3;
    pMsg[2] = 0;
    pMsg[3] = 0;
    pMsg[4] = 1;
    pMsg[5] = 1;
    if (pSSL->eClientCipher == 0 && pSSL->eServerCipher == 0) {
        CalcMasterSecret(pSSL->masterSecret, pSSL->preMaster, pSSL->clientRandom, pSSL->serverRandom.b);
        CalcKeysFromMaster(pSSL);
    }
    pSSL->eClientCipher = pSSL->ePendingCipher;
    if (pSSL->ePendingCipher == 3 || pSSL->ePendingCipher == 4) {
        RC4Init(pSSL->clientRC4, pSSL->clientKey, 0x10);
    } else {
        __assert(mediusClientMsgSourceFile, 0x1D0, mediusClientMsgAssertZero);
    }
    pSSL->seqClientLo = 0;
    pSSL->seqClientHi = 0;
    return 6;
}

extern char D_199E68[];

unsigned int MEDIUS_CLIENTMSG_SECTION(CreateClientFinishedMsg) CreateClientFinishedMsg(SSL *pSSL, unsigned char *pMsg)
{
    unsigned char *p;
    unsigned char *start;
    unsigned char *body;
    unsigned int len, macLen, r, n, total;
    unsigned int c;

    p = pMsg;
    start = p;
    c = pSSL->eClientCipher;
    if (c < 3) goto bad;
    if (c < 5) {
        macLen = 0x10;
    } else if (c == 5) {
        macLen = 0x14;
    } else {
bad:
        __assert(mediusClientMsgSourceFile, 0x1F1, mediusClientMsgAssertZero);
        macLen = 0x10;
    }
    *p++ = 0x16;
    *p++ = 3;
    *p++ = 0;
    *p++ = 0;
    len = macLen + 0x28;
    *p++ = len;
    len -= macLen;
    body = p;
    len -= 4;
    *p++ = 0x14;
    *p++ = len >> 16;
    *p++ = len >> 8;
    *p++ = len;
    r = CreateFinishedMsg(pSSL, 1, p, 0x24);
    len += 4;
    p += r;
    n = p - body;
    md5Update(pSSL->md5Ctx, body, n);
    SHAUpdate(pSSL->shaCtx, body, n);
    r = CalculateMAC(pSSL, 1, p, *start, body, len);
    len += macLen;
    p += r;
    RC4Code(pSSL->clientRC4, body, len);
    total = p - start;
    if ((unsigned char)(p - body) != len) __assert(mediusClientMsgSourceFile, 0x226, D_199E68);
    return total;
}

int MEDIUS_CLIENTMSG_SECTION(VerifyServerMAC) VerifyServerMAC(SSL *pSSL, unsigned char cType, unsigned char *pMsg, unsigned int *pnLen)
{
    unsigned char mac[32];
    unsigned int macLen;
    unsigned int n;
    unsigned int r;
    unsigned int c = pSSL->eServerCipher;
    if (c < 3) goto bad;
    if (c < 5) {
        macLen = 0x10;
    } else if (c == 5) {
        macLen = 0x14;
    } else {
bad:
        __assert(mediusClientMsgSourceFile, 0x24A, mediusClientMsgAssertZero);
        macLen = 0;
    }
    n = *pnLen;
    if (n < macLen) return -1;
    r = CalculateMAC(pSSL, 0, mac, cType, pMsg, n - macLen);
    *pnLen = n - macLen;
    return memcmp(pMsg + (n - macLen), mac, r);
}
