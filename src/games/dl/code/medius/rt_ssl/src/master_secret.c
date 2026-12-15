#include "common.h"

#define MEDIUS_MASTERSECRET_SECTION(name) __attribute__((section(".medius_mastersecret_" #name)))

// Retained assembly and compiled functions keep their original retail slots.
#if !defined(M2CTX) && !defined(PERMUTER) && !defined(ALLOW_NONMATCHING)
#undef INCLUDE_ASM
#define INCLUDE_ASM(FOLDER, NAME) \
    __asm__(".section .medius_mastersecret_" #NAME ",\"ax\",@progbits\n" \
            ".set noat\n.set noreorder\n" \
            ".include \"" FOLDER "/" #NAME ".s\"\n" \
            ".set reorder\n.set at\n.text\n")
#endif

typedef struct { unsigned char b[0x60]; } CMS_MD5_CTX;
typedef struct { unsigned char b[0x60]; } CMS_SHA_CTX;
void md5Init(CMS_MD5_CTX *ctx);
void md5Update(CMS_MD5_CTX *ctx, unsigned char *data, unsigned int len);
void md5Final(unsigned char *digest, CMS_MD5_CTX *ctx);
void SHAInit(CMS_SHA_CTX *ctx);
void SHAUpdate(CMS_SHA_CTX *ctx, unsigned char *data, unsigned int len);
void SHAFinal(CMS_SHA_CTX *ctx, unsigned char *digest, unsigned int len);
extern char mediusSSLMasterLabelA[];
extern char mediusSSLMasterLabelBB[];
extern char mediusSSLMasterLabelCCC[];

void MEDIUS_MASTERSECRET_SECTION(CalcMasterSecret) CalcMasterSecret(unsigned char *out, unsigned char *preMaster, unsigned char *clientRandom, unsigned char *serverRandom)
{
    CMS_MD5_CTX ctx;
    CMS_MD5_CTX work;
    CMS_SHA_CTX sha;
    unsigned char digest[0x20];

    md5Init(&ctx);
    md5Update(&ctx, preMaster, 0x30);
    work = ctx;
    SHAInit(&sha);
    SHAUpdate(&sha, (unsigned char *)mediusSSLMasterLabelA, 1);
    SHAUpdate(&sha, preMaster, 0x30);
    SHAUpdate(&sha, clientRandom, 0x20);
    SHAUpdate(&sha, serverRandom, 0x20);
    SHAFinal(&sha, digest, 0x14);
    md5Update(&work, digest, 0x14);
    md5Final(out, &work);
    work = ctx;
    SHAInit(&sha);
    SHAUpdate(&sha, (unsigned char *)mediusSSLMasterLabelBB, 2);
    SHAUpdate(&sha, preMaster, 0x30);
    SHAUpdate(&sha, clientRandom, 0x20);
    SHAUpdate(&sha, serverRandom, 0x20);
    SHAFinal(&sha, digest, 0x14);
    md5Update(&work, digest, 0x14);
    md5Final(out + 0x10, &work);
    work = ctx;
    SHAInit(&sha);
    SHAUpdate(&sha, (unsigned char *)mediusSSLMasterLabelCCC, 3);
    SHAUpdate(&sha, preMaster, 0x30);
    SHAUpdate(&sha, clientRandom, 0x20);
    SHAUpdate(&sha, serverRandom, 0x20);
    SHAFinal(&sha, digest, 0x14);
    md5Update(&work, digest, 0x14);
    md5Final(out + 0x20, &work);
}

extern char D_19A4A0[];
extern char D_19A4A8[];
extern char D_19A4F8[];
extern void __assert(const char *file, int line, const char *msg);

void MEDIUS_MASTERSECRET_SECTION(CalcKeysFromMaster) CalcKeysFromMaster(unsigned char *pSSL)
{
    CMS_MD5_CTX ctx;
    CMS_MD5_CTX work;
    CMS_SHA_CTX sha;
    unsigned char digest[0x20];
    unsigned char key[0x10];

    if (*(int *)(pSSL + 4) == 3 || *(int *)(pSSL + 4) == 4) {
        md5Init(&ctx);
        md5Update(&ctx, pSSL + 0xE0, 0x30);
        work = ctx;
        SHAInit(&sha);
        SHAUpdate(&sha, (unsigned char *)mediusSSLMasterLabelA, 1);
        SHAUpdate(&sha, pSSL + 0xE0, 0x30);
        SHAUpdate(&sha, pSSL + 0x90, 0x20);
        SHAUpdate(&sha, pSSL + 0x70, 0x20);
        SHAFinal(&sha, digest, 0x14);
        md5Update(&work, digest, 0x14);
        md5Final(pSSL + 0x110, &work);
        work = ctx;
        SHAInit(&sha);
        SHAUpdate(&sha, (unsigned char *)mediusSSLMasterLabelBB, 2);
        SHAUpdate(&sha, pSSL + 0xE0, 0x30);
        SHAUpdate(&sha, pSSL + 0x90, 0x20);
        SHAUpdate(&sha, pSSL + 0x70, 0x20);
        SHAFinal(&sha, digest, 0x14);
        md5Update(&work, digest, 0x14);
        md5Final(pSSL + 0x120, &work);
        work = ctx;
        SHAInit(&sha);
        SHAUpdate(&sha, (unsigned char *)mediusSSLMasterLabelCCC, 3);
        SHAUpdate(&sha, pSSL + 0xE0, 0x30);
        SHAUpdate(&sha, pSSL + 0x90, 0x20);
        SHAUpdate(&sha, pSSL + 0x70, 0x20);
        SHAFinal(&sha, digest, 0x14);
        md5Update(&work, digest, 0x14);
    }
    if (*(int *)(pSSL + 4) == 4) {
        md5Final(pSSL + 0x130, &work);
        work = ctx;
        SHAInit(&sha);
        SHAUpdate(&sha, (unsigned char *)D_19A4A0, 4);
        SHAUpdate(&sha, pSSL + 0xE0, 0x30);
        SHAUpdate(&sha, pSSL + 0x90, 0x20);
        SHAUpdate(&sha, pSSL + 0x70, 0x20);
        SHAFinal(&sha, digest, 0x14);
        md5Update(&work, digest, 0x14);
        md5Final(pSSL + 0x140, &work);
    } else if (*(int *)(pSSL + 4) == 3) {
        md5Final(key, &work);
        md5Init(&work);
        md5Update(&work, key, 5);
        md5Update(&work, pSSL + 0x70, 0x20);
        md5Update(&work, pSSL + 0x90, 0x20);
        md5Final(pSSL + 0x130, &work);
        md5Init(&work);
        md5Update(&work, key + 5, 5);
        md5Update(&work, pSSL + 0x90, 0x20);
        md5Update(&work, pSSL + 0x70, 0x20);
        md5Final(pSSL + 0x140, &work);
    } else {
        __assert(D_19A4A8, 0x130, D_19A4F8);
    }
}
