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
    void *pField30;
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

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/rt_ssl/src/ClientMsg", CreateClientHelloMsg);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/rt_ssl/src/ClientMsg", CreateClientKeyExchangeMsg);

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

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/rt_ssl/src/ClientMsg", CreateClientFinishedMsg);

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
