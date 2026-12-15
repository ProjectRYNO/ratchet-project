#include "common.h"

#define MEDIUS_X509_SECTION(name) __attribute__((section(".medius_x509_" #name)))

// Retained assembly and compiled functions keep their original retail slots.
#if !defined(M2CTX) && !defined(PERMUTER) && !defined(ALLOW_NONMATCHING)
#undef INCLUDE_ASM
#define INCLUDE_ASM(FOLDER, NAME) \
    __asm__(".section .medius_x509_" #NAME ",\"ax\",@progbits\n" \
            ".set noat\n.set noreorder\n" \
            ".include \"" FOLDER "/" #NAME ".s\"\n" \
            ".set reorder\n.set at\n.text\n")
#endif

typedef struct TBSCERTIFICATE TBSCERTIFICATE;
typedef void (*CERT_FREE)(TBSCERTIFICATE *);
typedef struct { unsigned char b[80]; } X509NAME;
typedef struct { unsigned int a, b; } DATETIME;
struct TBSCERTIFICATE {
    TBSCERTIFICATE *prev;
    TBSCERTIFICATE *next;
    TBSCERTIFICATE *pRootCert;
    CERT_FREE pFreeFunc;
    unsigned int version;
    unsigned int status;
    unsigned int hashAlgorithm;
    unsigned int serialLen;
    unsigned int pubKeyLen;
    unsigned int pubExp;
    unsigned int receiveTime;
    unsigned int validTime;
    DATETIME enableTime;
    DATETIME expireTime;
    unsigned char serialNum[20];
    unsigned char digest[20];
    X509NAME name;
    X509NAME issuer;
    unsigned char pubKey[256];
    unsigned char signature[256];
};

typedef void *(*CERT_ALLOC)(unsigned int);
typedef struct { unsigned int tag, cls, constructed, tagnum, length; } ASN1ITEM;
extern TBSCERTIFICATE *gpRootCerts;
extern TBSCERTIFICATE *gpInterMediateCerts;
extern TBSCERTIFICATE *gpScertRootCert;
int memcmp(const void *, const void *, unsigned int);
void __assert(const char *, int, const char *);
// x509.c source path string used by assert (0x0019A9A0)
extern char mediusX509SourceFile[];
// assert string "nDataSize == pCert->pubKeyLen" (0x0019AD18)
extern char mediusX509AssertPubKeyLen[];
extern unsigned char gScertSoftkeyRootCA[];
extern char mediusX509AssertRootCALen[];
extern char mediusX509AssertRootStatus[];
void *memset(void *, int, unsigned int);
unsigned int ParseCertificate(TBSCERTIFICATE *pCert, unsigned char *pData, unsigned int nSize);
unsigned int AuthenticateCertificate(TBSCERTIFICATE *pCert);
TBSCERTIFICATE *InsertCertificate(TBSCERTIFICATE *pCert);
void RSA2048Encrypt(unsigned char *, unsigned int, unsigned int, unsigned char *, unsigned int);
TBSCERTIFICATE *DeleteCertificate(TBSCERTIFICATE *pCert);
void DestroyCertificate(TBSCERTIFICATE *pCert);
unsigned int VerifySignature(TBSCERTIFICATE *pCert, TBSCERTIFICATE *pIssuer);
extern char D_19AC68[];
int sscanf(const char *, const char *, ...);
unsigned int GetOID(unsigned char *pMsg, unsigned int nMsgSize);
extern char D_19AC88[], D_19ACA0[], D_19ACB8[], D_19ACD0[], D_19ACE8[], D_19AD00[];
typedef struct { unsigned char b[0x100]; } X509_SIG256;

TBSCERTIFICATE *MEDIUS_X509_SECTION(InsertCertificate) InsertCertificate(TBSCERTIFICATE *pCert)
{
    TBSCERTIFICATE *p;
    TBSCERTIFICATE **ppList;
    TBSCERTIFICATE *head;
    TBSCERTIFICATE *tail;
    if (pCert == 0) {
        return 0;
    }
    p = FindCertificate(&pCert->name);
    if (p != 0) {
        if (p->status & 0x80) {
            return 0;
        }
        DestroyCertificate(DeleteCertificate(p));
    }
    if (pCert->status & 0x80) {
        ppList = &gpRootCerts;
    } else {
        ppList = &gpInterMediateCerts;
    }
    head = *ppList;
    if (head == 0) {
        *ppList = pCert;
        pCert->prev = pCert;
        pCert->next = pCert;
    } else {
        tail = head->prev;
        pCert->next = head;
        pCert->prev = tail;
        tail->next = pCert;
        pCert->next->prev = pCert;
    }
    return pCert;
}

TBSCERTIFICATE *MEDIUS_X509_SECTION(DeleteCertificate) DeleteCertificate(TBSCERTIFICATE *pCert)
{
    TBSCERTIFICATE *p;
    if (pCert == 0) return 0;
    if (pCert == gpInterMediateCerts) {
        gpInterMediateCerts = pCert->next;
        p = pCert;
        if (gpInterMediateCerts == pCert) gpInterMediateCerts = 0;
    } else if (pCert == gpRootCerts) {
        gpRootCerts = pCert->next;
        p = pCert;
        if (gpRootCerts == pCert) gpRootCerts = 0;
    } else {
        p = pCert;
        while (p != 0) {
            if (p == gpRootCerts) break;
            if (p == gpInterMediateCerts) break;
            p = p->next;
            if (p == pCert) { p = 0; break; }
        }
    }
    if (p == 0) return 0;
    pCert->next->prev = pCert->prev;
    pCert->prev->next = pCert->next;
    return pCert;
}

unsigned int MEDIUS_X509_SECTION(NotSameX509Name) NotSameX509Name(X509NAME *a, X509NAME *b)
{
    return memcmp(a, b, 0x10);
}

TBSCERTIFICATE *MEDIUS_X509_SECTION(FindCertificate) FindCertificate(X509NAME *pName)
{
    TBSCERTIFICATE *p;
    p = gpRootCerts;
    while (p != 0) {
        if (NotSameX509Name(&p->name, pName) == 0) {
            return p;
        }
        p = p->next;
        if (p == gpRootCerts) break;
    }
    p = gpInterMediateCerts;
    while (p != 0) {
        if (NotSameX509Name(&p->name, pName) == 0) {
            return p;
        }
        p = p->next;
        if (p == gpInterMediateCerts) break;
    }
    return 0;
}

int MEDIUS_X509_SECTION(GetASN1Item) GetASN1Item(ASN1ITEM *pItem, unsigned char *pData)
{
    unsigned char *p;
    ASN1ITEM *it;
    int n;
    unsigned int c;
    unsigned int len;
    p = pData;
    it = pItem;
    c = *p++;
    n = 1;
    it->cls = c & 0xC0;
    it->constructed = c & 0x20;
    it->tagnum = c & 0x1F;
    it->tag = c;
    if (c != 0) {
        len = *p++;
        n = 2;
        it->length = len;
        if (len & 0x80) {
            if (len == 0x81) {
                it->length = *p++;
                n = 3;
            } else if (len == 0x82) {
                n = 4;
                it->length = *p++ << 8;
                it->length += *p++;
            }
        }
    }
    if (it->tag == 3 && *p == 0) {
        it->length--;
        n++;
    }
    return n;
}

TBSCERTIFICATE *MEDIUS_X509_SECTION(CreateCertificate) CreateCertificate(unsigned int status, CERT_ALLOC pAlloc, CERT_FREE pFree, unsigned int time)
{
    TBSCERTIFICATE *pCert;
    if (!pAlloc) return 0;
    {
        if (status != 0x80 && gpScertRootCert == 0) {
            TBSCERTIFICATE *pRoot = CreateCertificate(0x80, pAlloc, pFree, time);
            unsigned int r;
            if (ParseCertificate(pRoot, gScertSoftkeyRootCA, 0x3BE) != 0x3BE)
                __assert(mediusX509SourceFile, 0x201, mediusX509AssertRootCALen);
            r = AuthenticateCertificate(pRoot);
            if (InsertCertificate(pRoot) == 0)
                DestroyCertificate(pRoot);
            else
                gpScertRootCert = pRoot;
            if (r != 0xD4)
                __assert(mediusX509SourceFile, 0x20F, mediusX509AssertRootStatus);
        }
        pCert = pAlloc(0x308);
        if (pCert) {
            memset(pCert, 0, 0x308);
            pCert->status = status;
            pCert->pFreeFunc = pFree;
            pCert->receiveTime = time;
        }
    }
    return pCert;
}

void MEDIUS_X509_SECTION(DestroyCertificate) DestroyCertificate(TBSCERTIFICATE *pCert)
{
    if (pCert != 0 && pCert->pFreeFunc != 0) {
        pCert->pFreeFunc(pCert);
        if (pCert == gpScertRootCert) {
            gpScertRootCert = 0;
        }
    }
}

void MEDIUS_X509_SECTION(CleanupCertificates) CleanupCertificates(void)
{
    TBSCERTIFICATE *p;
    while ((p = gpInterMediateCerts) != 0) {
        DeleteCertificate(p);
        DestroyCertificate(p);
    }
    while ((p = gpRootCerts) != 0) {
        DeleteCertificate(p);
        DestroyCertificate(p);
    }
    gpScertRootCert = 0;
}

extern char D_19AA88[], D_19AAA8[], D_19AAC8[], D_19AAE0[], D_19AAE8[], D_19AB08[], D_19AB18[], D_19AB38[], D_19AB60[], D_19ABB0[];
unsigned int ParseX509Name(X509NAME *pName, unsigned char *pData, unsigned int nSize);
unsigned int ParseUTCTime(DATETIME *pTime, unsigned char *str, unsigned int ret);
unsigned int ParseGENTime(DATETIME *pTime, unsigned char *str, unsigned int ret);
extern unsigned int ParseTBSCertificate(TBSCERTIFICATE *pCert, unsigned char *pData, unsigned int nSize);
extern void KM_MD2(unsigned char *, unsigned int, unsigned char *);
extern void KM_MD4(unsigned char *, unsigned int, unsigned char *);
extern void KM_MD5(unsigned char *, unsigned int, unsigned char *);
extern void KM_SHA1(unsigned char *, unsigned int, unsigned char *, unsigned int);
extern void *memcpy(void *, const void *, unsigned int);
extern char D_19AA70[];

unsigned int MEDIUS_X509_SECTION(ParseCertificate) ParseCertificate(TBSCERTIFICATE *pCert, unsigned char *pData, unsigned int nSize)
{
    struct { ASN1ITEM it; unsigned int x[8]; } item_;
#define item item_.it
    unsigned int total;
    unsigned int n;
    unsigned int tbsLen;
    unsigned char *tbs;
    unsigned int r;
    unsigned int oid;
    unsigned int sigAlg;

    n = GetASN1Item(&item, pData);
    total = 0;
    pData += n;
    total += n;
    if (item.tag != 0x30) return 0;
    n = GetASN1Item(&item, pData);
    tbs = pData;
    total += n;
    pData += n;
    if (item.tag != 0x30) return 0;
    tbsLen = n + item.length;
    r = ParseTBSCertificate(pCert, pData, item.length);
    if (r != item.length) return 0;
    pData += r;
    total += r;
    switch (pCert->hashAlgorithm) {
    case 1:
        KM_MD2(tbs, tbsLen, pCert->digest + 4);
        break;
    case 2:
        KM_MD4(tbs, tbsLen, pCert->digest + 4);
        break;
    case 3:
        KM_MD5(tbs, tbsLen, pCert->digest + 4);
        break;
    case 4:
        KM_SHA1(tbs, tbsLen, pCert->digest, 0x14);
        break;
    default:
        return 0;
    }
    n = GetASN1Item(&item, pData);
    pData += n;
    total += n;
    if (item.tag != 0x30) goto fail;
    n = GetASN1Item(&item, pData);
    pData += n;
    total += n;
    if (item.tag != 6) goto fail;
    oid = GetOID(pData, item.length);
    do { } while (0);
    pData += item.length;
    total += item.length;
    switch (oid) {
    case 8:
        sigAlg = 1;
        break;
    case 9:
        sigAlg = 2;
        break;
    case 10:
        sigAlg = 3;
        break;
    case 11:
        sigAlg = 4;
        break;
    default:
        goto fail;
    }
    if (sigAlg != pCert->hashAlgorithm) {
        pCert->status = (pCert->status & ~0x10) | 8;
    }
    n = GetASN1Item(&item, pData);
    pData += n;
    total += n;
    if (item.tag != 5) __assert(mediusX509SourceFile, 0x300, D_19AA70);
    total += item.length;
    do { } while (0);
    pData += item.length;
    n = GetASN1Item(&item, pData);
    pData += n;
    total += n;
    if (item.tag == 3) {
        memcpy((unsigned char *)pCert - item.length + 0x308, pData, item.length);
    } else {
fail:
        return 0;
    }
    total += item.length;
    return total == nSize ? total : 0;
}
#undef item

unsigned int MEDIUS_X509_SECTION(ParseTBSCertificate) ParseTBSCertificate(TBSCERTIFICATE *pCert, unsigned char *pData, unsigned int nSize)
{
    struct { ASN1ITEM it; unsigned int x[3]; } item_;
#define item item_.it
    unsigned int total;
    unsigned int n;
    unsigned int len;
    unsigned int oid;
    unsigned int oid2;
    unsigned int i;
    unsigned int r;

    total = 0;
    pCert->version = 0;
    for (;;) {
        n = GetASN1Item(&item, pData);
        pData += n;
        total += n;
        if (item.tag == 0xA0) {
            n = GetASN1Item(&item, pData);
            pData += n;
            total += n;
            if (item.tag != 2) __assert(mediusX509SourceFile, 0x355, D_19AA88);
            pCert->version = *pData;
            total++;
            pData++;
            continue;
        }
        if (item.tag != 2) __assert(mediusX509SourceFile, 0x35D, D_19AA88);
        if (item.tag == 2) {
            len = item.length;
            if (len > 20) len = 20;
            memcpy((unsigned char *)pCert - len + 0x54, pData + (item.length - len), len);
            pCert->serialLen = len;
        }
        pData += item.length;
        total += item.length;
        break;
    }

    n = GetASN1Item(&item, pData);
    pData += n;
    total += n;
    if (item.tag != 0x30) __assert(mediusX509SourceFile, 0x377, D_19AAA8);
    if (item.tag == 0x30) {
        n = GetASN1Item(&item, pData);
        pData += n;
        total += n;
        if (item.tag != 6) __assert(mediusX509SourceFile, 0x380, D_19AAC8);
        if (item.tag == 6) {
            oid = GetOID(pData, item.length);
            switch (oid) {
            case 8:
                pCert->hashAlgorithm = 1;
                break;
            case 9:
                pCert->hashAlgorithm = 2;
                break;
            case 10:
                pCert->hashAlgorithm = 3;
                break;
            case 11:
                pCert->hashAlgorithm = 4;
                break;
            default:
                __assert(mediusX509SourceFile, 0x394, D_19AAE0);
                break;
            }
        }
        pData += item.length;
        total += item.length;
        n = GetASN1Item(&item, pData);
        if (item.tag != 5) __assert(mediusX509SourceFile, 0x39C, D_19AA70);
        pData += n;
        total += n;
        pData += item.length;
        total += item.length;
    }

    n = GetASN1Item(&item, pData);
    pData += n;
    total += n;
    if (item.tag != 0x30) __assert(mediusX509SourceFile, 0x3A9, D_19AAA8);
    if (item.tag == 0x30) {
        if (ParseX509Name(&pCert->issuer, pData, item.length) != item.length) __assert(mediusX509SourceFile, 0x3AD, D_19AAE8);
    }
    pData += item.length;
    total += item.length;

    n = GetASN1Item(&item, pData);
    pData += n;
    total += n;
    if (item.tag != 0x30) __assert(mediusX509SourceFile, 0x3B7, D_19AAA8);
    if (item.tag == 0x30) {
        n = GetASN1Item(&item, pData);
        pData += n;
        total += n;
        if (item.tag == 0x17) {
            r = ParseUTCTime(&pCert->enableTime, pData, item.length);
        } else if (item.tag == 0x18) {
            r = ParseGENTime(&pCert->enableTime, pData, item.length);
        } else {
            __assert(mediusX509SourceFile, 0x3C9, D_19AAE0);
            r = item.length;
        }
        if (r != item.length) __assert(mediusX509SourceFile, 0x3CD, D_19AAE8);
        pData += r;
        total += r;
        n = GetASN1Item(&item, pData);
        pData += n;
        total += n;
        if (item.tag == 0x17) {
            r = ParseUTCTime(&pCert->expireTime, pData, item.length);
        } else if (item.tag == 0x18) {
            r = ParseGENTime(&pCert->expireTime, pData, item.length);
        } else {
            __assert(mediusX509SourceFile, 0x3E1, D_19AAE0);
            r = item.length;
        }
        if (r != item.length) __assert(mediusX509SourceFile, 0x3E5, D_19AAE8);
        pData += r;
        total += r;
    } else {
        pData += item.length;
        total += item.length;
    }

    n = GetASN1Item(&item, pData);
    pData += n;
    total += n;
    if (item.tag != 0x30) __assert(mediusX509SourceFile, 0x3F6, D_19AAA8);
    if (item.tag == 0x30) {
        if (ParseX509Name(&pCert->name, pData, item.length) != item.length) __assert(mediusX509SourceFile, 0x3FA, D_19AAE8);
    }
    pData += item.length;
    total += item.length;

    n = GetASN1Item(&item, pData);
    pData += n;
    total += n;
    if (item.tag != 0x30) __assert(mediusX509SourceFile, 0x404, D_19AAA8);
    if (item.tag != 0x30) goto skip;
    n = GetASN1Item(&item, pData);
    pData += n;
    total += n;
    if (item.tag != 0x30) __assert(mediusX509SourceFile, 0x40B, D_19AAA8);
    if (item.tag == 0x30) {
        oid2 = 0;
        n = GetASN1Item(&item, pData);
        pData += n;
        total += n;
        if (item.tag == 6) oid2 = GetOID(pData, item.length);
        if (oid2 != 1) __assert(mediusX509SourceFile, 0x417, D_19AB08);
        pData += item.length;
        total += item.length;
        n = GetASN1Item(&item, pData);
        pData += n;
        total += n;
        if (item.tag != 5) __assert(mediusX509SourceFile, 0x41F, D_19AA70);
        pData += item.length;
        total += item.length;
    } else {
        pData += item.length;
        total += item.length;
    }
    n = GetASN1Item(&item, pData);
    pData += n;
    total += n;
    if (item.tag != 3) __assert(mediusX509SourceFile, 0x42F, D_19AB18);
    if (item.tag != 3) goto skip;
    n = GetASN1Item(&item, pData);
    pData += n;
    total += n;
    if (item.tag != 0x30) __assert(mediusX509SourceFile, 0x436, D_19AAA8);
    if (item.tag != 0x30) goto skip;
    n = GetASN1Item(&item, pData);
    pData += n;
    total += n;
    if (item.tag != 2) __assert(mediusX509SourceFile, 0x43E, D_19AA88);
    if (item.tag == 2) {
        if (item.length & 1) {
            if (*pData == 0) {
                item.length--;
                pData++;
                total++;
            } else {
                __assert(mediusX509SourceFile, 0x44E, D_19AAE0);
            }
        }
        if (item.length > 0x100) __assert(mediusX509SourceFile, 0x451, D_19AB38);
        if (item.length <= 0x100) {
            memset(pCert->pubKey, 0, 0x100);
            memcpy((unsigned char *)pCert - item.length + 0x208, pData, item.length);
            pCert->pubKeyLen = item.length;
        }
    }
    pData += item.length;
    total += item.length;
    n = GetASN1Item(&item, pData);
    pData += n;
    total += n;
    if (item.tag != 2) __assert(mediusX509SourceFile, 0x465, D_19AA88);
    if (item.tag != 2) goto skip;
    pCert->pubExp = 0;
    for (i = 0; i < item.length; i++) {
        pCert->pubExp <<= 8;
        pCert->pubExp += *pData++;
        total++;
    }
    goto ext;
skip:
    pData += item.length;
    total += item.length;
ext:
    while (total < nSize) {
        n = GetASN1Item(&item, pData);
        pData += n;
        total += n;
        if ((item.tag & 0xE0) != 0xA0) __assert(mediusX509SourceFile, 0x492, D_19AB60);
        pData += item.length;
        total += item.length;
    }
    if (total != nSize) __assert(mediusX509SourceFile, 0x49A, D_19ABB0);
    return total;
}
#undef item

extern char D_19ABC8[], D_19ABE0[];
typedef struct { unsigned char b[0x40]; } X509NAME_STR;

unsigned int MEDIUS_X509_SECTION(ParseX509Name) ParseX509Name(X509NAME *pName, unsigned char *pData, unsigned int nSize)
{
    ASN1ITEM item;
    unsigned char buf[0x40];
    unsigned int pos = 0;
    unsigned int n;
    unsigned int oid;
    unsigned int len;
    KM_MD5(pData, nSize, (unsigned char *)pName);
    while (pos < nSize) {
        n = GetASN1Item(&item, pData);
        oid = 0;
        pData += n;
        pos += n;
        if (item.tag != 0x31) __assert(mediusX509SourceFile, 0x4C2, D_19ABC8);
        if (item.tag == 0x31) {
            n = GetASN1Item(&item, pData);
            pData += n;
            pos += n;
            if (item.tag != 0x30) __assert(mediusX509SourceFile, 0x4CE, D_19AAA8);
            if (item.tag == 0x30) {
                n = GetASN1Item(&item, pData);
                pData += n;
                pos += n;
                if (item.tag != 6) __assert(mediusX509SourceFile, 0x4DE, D_19AAC8);
                if (item.tag == 6) {
                    oid = GetOID(pData, item.length);
                }
                pData += item.length;
                pos += item.length;
                n = GetASN1Item(&item, pData);
                pData += n;
                pos += n;
                if (!(item.tag == 0x13 || item.tag == 0x16 || item.tag == 0x14))
                    __assert(mediusX509SourceFile, 0x4EE, D_19ABE0);
                if (item.tag == 0x13 || item.tag == 0x16 || item.tag == 0x14) {
                    len = item.length;
                    if (len >= 0x40) len = 0x3F;
                    memcpy(buf, pData, len);
                    buf[len] = 0;
                    switch (oid - 0x40) {
                    case 0:
                        *(X509NAME_STR *)(pName->b + 0x10) = *(X509NAME_STR *)buf;
                        break;
                    case 2:
                        *(X509NAME_STR *)(pName->b + 0x10) = *(X509NAME_STR *)buf;
                        break;
                    case 1:
                    case 3:
                    case 4:
                    case 5:
                        break;
                    }
                }
                pData += item.length;
                pos += item.length;
            } else {
                pData += item.length;
                pos += item.length;
            }
        } else {
            pData += item.length;
            pos += item.length;
        }
    }
    if (pos != nSize) __assert(mediusX509SourceFile, 0x519, D_19ABB0);
    return pos;
}

unsigned int MEDIUS_X509_SECTION(ParseUTCTime) ParseUTCTime(DATETIME *pTime, unsigned char *str, unsigned int ret)
{
    int v[6];
    int h;
    sscanf(str, D_19AC68, &v[0], &v[1], &v[2], &v[3], &v[4], &v[5]);
    pTime->b = 367 * v[0];
    pTime->b = pTime->b - 7 * (v[0] + (v[1] + 9) / 12) / 4;
    pTime->b = pTime->b + 275 * v[1] / 9 + (v[2] + 0x256839);
    if (v[0] >= 70)
        pTime->b += -36525;
    h = v[3];
    if (h >= 12) {
        h -= 12;
        v[3] = h;
        pTime->b++;
    } else {
        h += 12;
        v[3] = h;
    }
    pTime->a = (v[3] * 60 + v[4]) * 60 + v[5];
    return ret;
}

unsigned int MEDIUS_X509_SECTION(ParseGENTime) ParseGENTime(DATETIME *pTime, unsigned char *str, unsigned int ret)
{
    int v[6];
    int h;
    sscanf(str, D_19AC68, &v[0], &v[1], &v[2], &v[3], &v[4], &v[5]);
    pTime->b = 367 * v[0];
    pTime->b = pTime->b - 7 * (v[0] + (v[1] + 9) / 12) / 4;
    pTime->b = pTime->b + 275 * v[1] / 9 + (v[2] + 0x256839);
    if (v[0] >= 70)
        pTime->b += -36525;
    h = v[3];
    if (h >= 12) {
        h -= 12;
        v[3] = h;
        pTime->b++;
    } else {
        h += 12;
        v[3] = h;
    }
    pTime->a = (v[3] * 60 + v[4]) * 60 + v[5];
    return ret;
}

unsigned int MEDIUS_X509_SECTION(VerifySignature) VerifySignature(TBSCERTIFICATE *pCert, TBSCERTIFICATE *pIssuer)
{
    unsigned char buf[0x100];
    unsigned int len = 0x100;
    unsigned int n;
    unsigned int i;
    unsigned char *p;
    unsigned char odd;
    unsigned int oid;

    if (NotSameX509Name(&pCert->issuer, &pIssuer->name) != 0 || (n = pIssuer->pubKeyLen) == 0 || (odd = pIssuer->pubKey[255] & 1) == 0) return 1;
    {
    *(X509_SIG256 *)buf = *(X509_SIG256 *)pCert->signature;
    RSA2048Encrypt(pIssuer->signature - n, n, pIssuer->pubExp, buf + 0x100 - n, n);
    i = 2;
    while (buf[i] != 0xFF) i++;
    while (buf[i] == 0xFF) i++;
    p = buf + i;
    if (*p != 0) __assert(mediusX509SourceFile, 0x5C3, D_19AC88);
    oid = GetOID(p + 7, buf[i + 6]);
    if (oid == 0) __assert(mediusX509SourceFile, 0x5C5, D_19ACA0);
    switch (pCert->hashAlgorithm) {
    case 1:
        if (oid != 0x48) __assert(mediusX509SourceFile, 0x5CC, D_19ACB8);
        len = 0x10;
        break;
    case 2:
        if (oid != 0x49) __assert(mediusX509SourceFile, 0x5D0, D_19ACD0);
        len = 0x10;
        break;
    case 3:
        if (oid != 0x4A) __assert(mediusX509SourceFile, 0x5D4, D_19ACE8);
        len = 0x10;
        break;
    case 4:
        if (oid != 0x4B) __assert(mediusX509SourceFile, 0x5D8, D_19AD00);
        len = 0x14;
        break;
    }
    return memcmp(pCert->digest + 0x14 - len, buf + 0x100 - len, len) == 0 ? 0 : -1;
    }
}

unsigned int MEDIUS_X509_SECTION(GetCertificatePubKeyLen) GetCertificatePubKeyLen(TBSCERTIFICATE *pCert)
{
    return pCert->pubKeyLen;
}

unsigned int MEDIUS_X509_SECTION(EncryptByCertificate) EncryptByCertificate(TBSCERTIFICATE *pCert, unsigned char *pData, unsigned int nDataSize)
{
    if (nDataSize != pCert->pubKeyLen) {
        __assert(mediusX509SourceFile, 0x611, mediusX509AssertPubKeyLen);
        if (nDataSize != pCert->pubKeyLen) {
            return 0;
        }
    }
    RSA2048Encrypt(pCert->signature - pCert->pubKeyLen, pCert->pubKeyLen, pCert->pubExp, pData, nDataSize);
    return nDataSize;
}

unsigned int MEDIUS_X509_SECTION(AuthenticateCertificate) AuthenticateCertificate(TBSCERTIFICATE *pCert)
{
    DATETIME now;
    unsigned int days;
    unsigned int status;
    unsigned int result;
    TBSCERTIFICATE *pIssuer;
    unsigned int mask;

    if (!pCert) {
        return 0x200;
    }
    status = pCert->status;
    if (status & 4) {
        return status;
    }
    if (pCert->receiveTime) {
        days = pCert->receiveTime / 86400;
        now.b = 2440587 + days;
        now.a = pCert->receiveTime - days * 86400 + 43200;
        if (now.a > 86399) {
            now.b = 2440588 + days;
            now.a -= 86400;
        }
        if (now.b >= pCert->expireTime.b) {
            if (now.b > pCert->expireTime.b || now.a >= pCert->expireTime.a) {
                pCert->status = status | 0x100;
            }
        }
    }
    if (!pCert->pRootCert) {
        if (!NotSameX509Name(&pCert->name, &pCert->issuer)) {
            pCert->status |= 0x40;
            pIssuer = pCert;
        } else {
            pCert->status &= ~0x40;
            pIssuer = FindCertificate(&pCert->issuer);
        }
        pCert->pRootCert = pIssuer;
        if (pIssuer && !VerifySignature(pCert, pIssuer)) {
            unsigned int st = pCert->status;
            if (st & 0x40) {
                unsigned int m = st & ~0x18;
                pCert->status = m | 4;
                if ((m | 4) & 0x80) {
                    pCert->status = m | 0x14;
                }
            } else {
                pCert->status = st | 0x18;
            }
        } else {
            pCert->status = (pCert->status & ~0x18) | 0xC;
        }
    }
    {
    unsigned int s2 = pCert->status;
    mask = s2 & 0x18;
    if (mask != 0x18) {
        return s2;
    }
    if (s2 & 0x40) {
        return s2;
    }
    }
    result = AuthenticateCertificate(pCert->pRootCert);
    if ((result & 0x18) != mask) {
        pCert->status = (pCert->status & ~0x18) | (result & 0x118) | 4;
    }
    return pCert->status;
}
