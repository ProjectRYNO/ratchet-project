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

extern int sprintf(char *, const char *, ...);
// "%d.%02d.%04d", shared with OnReceivedLANFindRequest/OnReceivedLANFindReply
extern char D_195CF8[];

typedef struct { int b[2]; } __attribute__((packed)) Blk8;
typedef struct { int b[0x12]; } __attribute__((packed)) Blk48;
typedef struct { int b[8]; } __attribute__((packed)) Blk20;

typedef struct {
    /* 0x00 */ unsigned int SoftwareID;
    char pad4[0x3C];
    /* 0x40 */ void *f40;
    /* 0x44 */ void *f44;
    /* 0x48 */ Blk48 b48;
    /* 0x90 */ Blk20 b90;
} DmeGlobals;

typedef int RT_4BYTE;
typedef unsigned int RT_U4BYTE;
typedef struct { RT_U4BYTE Addr[2]; } RT_LINKADDRESS;
typedef enum {
    EnumNetPlatformID_Unknown,
    EnumNetPlatformID_PS2,
    EnumNetPlatformID_PSP,
    ExtraEnumNetPlatformID = 0xFFFFFF
} EnumNetPlatformID;
typedef enum {
    NetLanguageNone,
    NetLanguageUSEnglish,
    NetLanguageUKEnglish,
    NetLanguageJapanese,
    NetLanguageKorean,
    NetLanguageItalian,
    NetLanguageSpanish,
    NetLanguageGerman,
    NetLanguageFrench,
    NetLanguageDutch,
    NetLanguagePortuguese,
    NetLanguageChinese,
    NetLanguageTaiwanese,
    NetLanguageFinnish,
    NetLanguageNorwegian,
    ExtraNetLanguageType = 0xFFFFFF
} NetLanguageType;
typedef enum {
    NetCharacterEncodingNone,
    NetCharacterEncodingISO8859_1,
    NetCharacterEncodingUTF_8,
    ExtraNetCharacterEncodingType = 0xFFFFFF
} NetCharacterEncodingType;
typedef enum {
    NetAddressNone,
    NetAddressTypeExternal,
    NetAddressTypeInternal,
    NetAddressTypeNATService,
    NetAddressTypeBinaryExternal,
    NetAddressTypeBinaryInternal,
    NetAddressTypeBinaryExternalVport,
    NetAddressTypeBinaryInternalVport,
    NetAddressTypeBinaryNATServices,
    ExtraNetAddressType = -1
} NetAddressType;
typedef enum {
    NetSessionTypeGame,
    NetSessionTypePeer,
    NetSessionTypeIntegratedServer,
    ExtraNetSessionType = 0xFFFFFF
} NetSessionType;
typedef struct {
    /* 0x00 */ unsigned int nVersion;
    /* 0x04 */ char szVersion[16];
} NetDmeVersion;
typedef struct {
    /* 0x00 */ NetAddressType AddressType;
    /* 0x04 */ char Address[16];
    /* 0x14 */ unsigned int Port;
} NetAddress;
typedef struct {
    /* 0x00 */ NetCharacterEncodingType CharacterEncodingType;
    /* 0x04 */ NetLanguageType LanguageType;
} NetLocalizationParams;
typedef struct {
    /* 0x00 */ NetDmeVersion DmeVersion;
    /* 0x14 */ EnumNetPlatformID NetPlatformID;
    /* 0x18 */ int ApplicationID;
    /* 0x1C */ NetAddress PeerAddress;
    /* 0x34 */ NetLocalizationParams Localization;
    /* 0x3C */ unsigned char ApplicationName[72];
    /* 0x84 */ unsigned char UserName[32];
} NetLANPeerDesc;
typedef struct {
    /* 0x00 */ int nSize;
    /* 0x04 */ void *pData;
} NetData;
typedef struct {
    /* 0x00 */ short int nNumClients;
    /* 0x02 */ short int nMaxNumClients;
    /* 0x04 */ NetSessionType SessionType;
    /* 0x08 */ NetLANPeerDesc PeerDesc;
    /* 0xAC */ NetData Details;
    /* 0xB4 */ void *pUserData;
} NetLANFindCallbackDataArgs;
typedef struct {
    /* 0x00 */ NetLanguageType Language;
    /* 0x04 */ unsigned char szNameUTF8[72];
} xNetApplicationName;
typedef struct {
    /* 0x00 */ NetAddressType AddressType;
    /* 0x04 */ RT_LINKADDRESS Address;
    /* 0x0C */ int Port;
} xNetAddress;
typedef struct {
    /* 0x00 */ NetCharacterEncodingType CharacterEncodingType;
    /* 0x04 */ NetLanguageType LanguageType;
} xNetLocalizationParams;
typedef struct {
    /* 0x00 */ EnumNetPlatformID NetPlatformID;
    /* 0x04 */ RT_4BYTE ApplicationID;
    /* 0x08 */ RT_4BYTE nNumClients;
    /* 0x0C */ RT_4BYTE nMaxNumClients;
    /* 0x10 */ RT_U4BYTE nDmeVersion;
    /* 0x14 */ xNetApplicationName ApplicationName;
    /* 0x60 */ xNetAddress netAddress;
    /* 0x70 */ RT_U4BYTE nLANFindVersion;
    /* 0x74 */ xNetLocalizationParams Localization;
    /* 0x7C */ unsigned char UserName[32];
    /* 0x9C */ NetSessionType SessionType;
} TypeOC_LANFINDReply;


typedef struct {
    /* 0x00 */ unsigned int Magic;
    /* 0x04 */ char Version[16];
    /* 0x14 */ void *f14;
    /* 0x18 */ unsigned int SoftwareID;
    /* 0x1C */ NetAddress Addr;
    /* 0x34 */ int f34;
    /* 0x38 */ int f38;
    /* 0x3C */ Blk48 b3C;
    char pad84[0];
    /* 0x84 */ Blk20 b84;
} PeerDesc;

extern DmeGlobals *gDmeGlobals;
extern int NetIGetMyNetAddress(NetAddress *, void *);

extern void *memset(void *, int, unsigned int);
extern void *memcpy(void *, const void *, unsigned int);
typedef struct {
    int f0;
    int f4;
    void (*cb)(void *);
    int arg;
} LFFindCfg;
typedef struct {
    char pad0[4];
    int f4;
    char pad8[0x1C - 8];
    int f1C;
    int f20;
    char pad24[0xAC - 0x24];
    int count;
    void *data;
    int fB4;
} LFFindReq;
typedef struct { unsigned short len; char data[2]; } LFPacket;
extern LFFindCfg D_167F08;
extern int rt_msg_get_u2byte(void *, unsigned short *);
extern int OnReceivedLANFindReply(NetLANFindCallbackDataArgs *, TypeOC_LANFINDReply *);


int MEDIUS_GAMEFIND_SECTION(LANFindGetMyPeerDesc) LANFindGetMyPeerDesc(PeerDesc *pDesc, void *pConn)
{
    int r;
    memset(pDesc, 0, 0xA4);
    pDesc->Magic = 0x20A0068;
    sprintf(pDesc->Version, D_195CF8, 2, 10, 0x68);
    pDesc->f14 = (void *)1;
    pDesc->SoftwareID = gDmeGlobals->SoftwareID;
    r = NetIGetMyNetAddress(&pDesc->Addr, pConn);
    if (r != 0) return r;
    {
        pDesc->f34 = gDmeGlobals->f40;
        pDesc->f38 = gDmeGlobals->f44;
        *(Blk8 *)&pDesc->f34 = *(Blk8 *)&gDmeGlobals->f40;
        pDesc->b3C = gDmeGlobals->b48;
        pDesc->b84 = gDmeGlobals->b90;
    }
    return 0;
}

extern int D_167F18;
extern int D_167F24_a __asm__("D_167F24");
extern int OnReceivedLANFindRequest();
int SendLANFindResultsOnExchange(NetLANFindRequest *pRequest, NetLANFindReply *pReply, int x);
extern void *NetGetConnInfo(int);
extern int NetIsPeerToPeerHost(void *, int *);

int MEDIUS_GAMEFIND_SECTION(LANFindPacketHandler) LANFindPacketHandler(int a0, int a1, int a2, LFPacket *pkt)
{
    char buf[0x130];
    LFFindReq req;
    char reply[0xC];
    struct { unsigned short type, size; char pad[12]; unsigned char rep[0x94]; } m;
    int flag;
    unsigned char *p;
    int i;

    if (D_167F18 != 1) return pkt->len;
    if (*(int *)((char *)gDmeGlobals + 0x3C) != 2) return pkt->len;
    memset(&req, 0, 0xB8);
    memset(reply, 0, 0xC);
    p = (unsigned char *)pkt + 2;
    while (p - (unsigned char *)pkt < pkt->len) {
        rt_msg_get_u2byte(p, &m.type);
        p += 2;
        rt_msg_get_u2byte(p, &m.size);
        p += 2;
        switch (m.type) {
        case 0x8001:
            memset(m.rep, 0, 0x94);
            i = 0x94;
            if (m.size < 0x94) i = m.size;
            memcpy(m.rep, p, i);
            p += i;
            if ((unsigned int)i < m.size) p += *(volatile unsigned short *)&m.size - i;
            OnReceivedLANFindRequest(&req, m.rep);
            break;
        case 0x8002:
            memcpy(buf, p, m.size);
            req.data = buf;
            p += m.size;
            req.count = m.size;
            break;
        default:
            p += m.size;
            break;
        }
    }
    if (D_167F24_a && req.f4 == 2) {
        if (SendLANFindResultsOnExchange((NetLANFindRequest *)&req, (NetLANFindReply *)reply, 0)) return pkt->len;
    } else if (D_167F24_a == 0 && req.f4 == 0) {
        flag = 0;
        i = 0;
        do {
            void *conn = NetGetConnInfo(i++);
            if (conn) {
                if (NetIsPeerToPeerHost(conn, &flag)) return pkt->len;
                if (flag && SendLANFindResultsOnExchange((NetLANFindRequest *)&req, (NetLANFindReply *)reply, (int)conn)) return pkt->len;
            }
        } while (i < 4);
    } else if (req.f4 == 1) {
        if (SendLANFindResultsOnExchange((NetLANFindRequest *)&req, (NetLANFindReply *)reply, 0)) return pkt->len;
    }
    return pkt->len;
}

int MEDIUS_GAMEFIND_SECTION(LANFindResultsPacketHandler) LANFindResultsPacketHandler(int a0, int a1, int a2, LFPacket *pkt)
{
    char buf[0x130];
    LFFindReq req;
    struct { unsigned short type, size; char pad[12]; unsigned char rep[0xA0]; } m;
    unsigned char *p;
    int n;

    memset(&req, 0, 0xB8);
    if (D_167F08.cb) {
        p = (unsigned char *)pkt + 2;
        while (p - (unsigned char *)pkt < pkt->len) {
            rt_msg_get_u2byte(p, &m.type);
            p += 2;
            rt_msg_get_u2byte(p, &m.size);
            p += 2;
            switch (m.type) {
            case 0x8001:
                memset(m.rep, 0, 0xA0);
                n = (m.size < 0xA0) ? m.size : 0xA0;
                memcpy(m.rep, p, n);
                p += n;
                if (n < m.size) p += m.size - n;
                OnReceivedLANFindReply((NetLANFindCallbackDataArgs *)&req, (TypeOC_LANFINDReply *)m.rep);
                break;
            case 0x8002:
                memcpy(buf, p, m.size);
//P{
                req.data = buf;
                p += m.size;
                req.count = m.size;
//P}
                break;
            default:
                p += m.size;
                break;
            }
        }
        if ((D_167F08.f0 & 1) && req.f20 != gDmeGlobals->SoftwareID) return pkt->len;
        if ((D_167F08.f0 & 2) && req.f1C != 1) return pkt->len;
        if (D_167F08.f4 != req.f4) return pkt->len;
        req.fB4 = D_167F08.arg;
        D_167F08.cb(&req);
    }
    return pkt->len;
}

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

typedef struct { unsigned int Addr[2]; } __attribute__((packed)) LFLinkAddr;
typedef struct { void *p; int len; } NetSendEntry;
typedef struct { NetSendEntry e[8]; int total; int count; } NetSendList;
typedef struct {
    char pad0[0x18];
    /* 0x18 */ LFLinkAddr CurrentUDPSource;
    /* 0x20 */ unsigned int CurrentUDPSourcePort;
} LFDmeGlobals;
typedef struct {
    int Length;
    void *pData;
} LANFindReplyIn;
extern int InitLANFindReply();
extern int rt_msg_set_u2byte(void *pDst, unsigned short Value);
extern int NetISendTo(LFLinkAddr Addr, unsigned int Port, int a, int b, NetSendList *pList);

#define ADD(PTR, LEN)     if (list.count < 8) {         list.e[list.count].p = (PTR);         list.e[list.count].len = (LEN);         list.total += (LEN);         list.count++;     }

int MEDIUS_GAMEFIND_SECTION(SendLANFindReply) SendLANFindReply(void *pReply, int a1, int a2)
{
    LANFindReplyIn *pIn = pReply;
    char reply[0xA0];
    NetSendList list;
    unsigned short hdr;
    unsigned short *pa;
    unsigned short *pb;

    a2 = 0;
    a1 = 0;
    InitLANFindReply(reply);
    list.count = 0;
    list.total = 0;
    if (pIn->Length > 0) {
        if (pIn->Length >= 0x12D) return 0x1F;
        {
        register unsigned short *pa __asm__("$17"); // fake match: register pinning
        { register unsigned short *t __asm__("$4"); // fake match: register pinning
          t = (unsigned short *)&a1; pa = t; rt_msg_set_u2byte(t, 0x8002); }
        rt_msg_set_u2byte(pa + 1, pIn->Length);
        ADD(pIn->pData, pIn->Length)
        ADD(pa, 4)
        }
    }
    { register unsigned short *t __asm__("$4"); // fake match: register pinning
      t = (unsigned short *)&a2; pb = t; rt_msg_set_u2byte(t, 0x8001); }
    rt_msg_set_u2byte(pb + 1, 0xA0);
    ADD(reply, 0xA0)
    ADD(pb, 4)
    hdr = list.total + 2;
    ADD(&hdr, 2)
    return NetISendTo(((LFDmeGlobals *)gDmeGlobals)->CurrentUDPSource, ((LFDmeGlobals *)gDmeGlobals)->CurrentUDPSourcePort, 0, 0x1A, &list);
}

typedef enum { LFE0, LFE1 } LFE;
typedef struct {
    /* 0x00 */ int w0;
    /* 0x04 */ char pad4[0x10];
    /* 0x14 */ void *w14;
    /* 0x18 */ int w18;
    /* 0x1C */ void *w1C;
    /* 0x20 */ Blk8 b20;
    /* 0x28 */ char pad28[8];
    /* 0x30 */ int w30;
    /* 0x34 */ void *w34;
    /* 0x38 */ LFE w38;
    /* 0x3C */ Blk48 b3C;
    /* 0x84 */ Blk20 b84;
} LFPeerDesc;
typedef struct {
    /* 0x00 */ int w0;
    /* 0x04 */ int w4;
    /* 0x08 */ int w8;
    /* 0x0C */ int wC;
    /* 0x10 */ int w10;
    /* 0x14 */ int w14;
    /* 0x18 */ Blk48 b18;
    /* 0x60 */ void *w60;
    /* 0x64 */ Blk8 b64;
    /* 0x6C */ int w6C;
    /* 0x70 */ int w70;
    /* 0x74 */ void *w74;
    /* 0x78 */ LFE w78;
    /* 0x7C */ Blk20 b7C;
    /* 0x9C */ int w9C;
} LFReplyBuf;
typedef struct { char pad[0x400]; Blk8 *pAddr; } LFExtra;
typedef struct { char pad[0x460]; int MaxClients; } LFConn;
extern LFExtra *D_167F24;
extern int D_167F28;
extern int NetIGetValidClientCount(int *, LFConn *);
int MEDIUS_GAMEFIND_SECTION(InitLANFindReply) InitLANFindReply(LFReplyBuf *out, int mode, LFConn *pConn)
{
    LFPeerDesc desc;
    int r;
    memset(out, 0, 0xA0);
    r = LANFindGetMyPeerDesc((PeerDesc *)&desc, pConn);
    if (r) return r;
    out->w70 = 1;
    out->w10 = desc.w0;
    out->w0 = desc.w14;
    out->w4 = desc.w18;
    out->w74 = desc.w34;
    out->w78 = desc.w38;
    out->w14 = desc.w38;
    out->b18 = desc.b3C;
    out->b7C = desc.b84;
    out->w9C = mode;
    if (mode == 2 && D_167F24) {
        out->w60 = (void *)4;
        out->b64 = *D_167F24->pAddr;
        out->w6C = D_167F28;
    } else {
        out->w60 = desc.w1C;
        out->w6C = desc.w30;
        __builtin_memcpy(&out->b64, &desc.b20, 8);
        if (out->w9C != 1) {
            NetIGetValidClientCount(&out->w8, pConn);
            out->wC = pConn->MaxClients;
        }
    }
    return 0;
}

typedef struct { int b[4]; } __attribute__((packed)) LFBlk10;
typedef struct { int b[0x12]; } __attribute__((packed)) LFBlk48;
typedef struct { int b[8]; } __attribute__((packed)) LFBlk20;
typedef struct {
    int w0, w4, w8, wC, w10;
    LFBlk10 b14;
    int w24_pad[0];
} LFSrcHead;
typedef struct {
    /* 0x00 */ int f0;
    /* 0x04 */ int f4;
    /* 0x08 */ int f8;
    /* 0x0C */ unsigned int fC;
    /* 0x10 */ int f10;
    /* 0x14 */ LFBlk10 b14;
    /* 0x24 */ int f24;
    /* 0x28 */ LFBlk48 b28;
    /* 0x70 */ LFBlk20 b70;
    /* 0x90 */ int f90;
} LFRequestIn;
typedef struct {
    /* 0x00 */ int f0;
    /* 0x04 */ int f4;
    /* 0x08 */ int f8;
    /* 0x0C */ char ver[0x10];
    /* 0x1C */ int f1C;
    /* 0x20 */ int f20;
    /* 0x24 */ int f24;
    /* 0x28 */ LFBlk10 b28;
    /* 0x38 */ void *f38;
    /* 0x3C */ void *f3C;
    /* 0x40 */ int f40;
    /* 0x44 */ LFBlk48 b44;
    /* 0x8C */ LFBlk20 b8C;
} LFRequestOut;
int MEDIUS_GAMEFIND_SECTION(OnReceivedLANFindRequest) OnReceivedLANFindRequest(LFRequestOut *out, LFRequestIn *in)
{
    int a = in->f0;
    int b = in->f4;
    int c;
    out->f20 = a;
    out->f1C = b;
    if (in->f8 != 0) {
        out->f8 = in->fC;
        sprintf(out->ver, D_195CF8, in->fC >> 24, ((unsigned char *)in)[0xE], in->fC & 0xFFFF);
        out->f24 = in->f10;
        out->f38 = *(void **)((char *)in + 0x1C);
        __builtin_memcpy(&out->b28, &in->b14, 16);
        out->f3C = *(void **)((char *)in + 0x20);
        out->f40 = in->f24;
        out->b44 = in->b28;
        out->b8C = in->b70;
        out->f4 = in->f90;
    }
    return 0;
}


int MEDIUS_GAMEFIND_SECTION(OnReceivedLANFindReply) OnReceivedLANFindReply(NetLANFindCallbackDataArgs *pOutParams, TypeOC_LANFINDReply *pReply) {
    pOutParams->PeerDesc.DmeVersion.nVersion = pReply->nDmeVersion;
    sprintf(pOutParams->PeerDesc.DmeVersion.szVersion, D_195CF8, pReply->nDmeVersion >> 24, ((unsigned char *)&pReply->nDmeVersion)[2], pReply->nDmeVersion & 0xFFFF);
    pOutParams->PeerDesc.NetPlatformID = pReply->NetPlatformID;
    pOutParams->PeerDesc.ApplicationID = pReply->ApplicationID;
    pOutParams->nNumClients = pReply->nNumClients;
    pOutParams->nMaxNumClients = pReply->nMaxNumClients;
    pOutParams->PeerDesc.Localization.LanguageType = pReply->ApplicationName.Language;
    __builtin_memcpy(pOutParams->PeerDesc.ApplicationName, pReply->ApplicationName.szNameUTF8, sizeof(pOutParams->PeerDesc.ApplicationName));
    // Retail stores the address type and port, copies the whole address block,
    // then reapplies the binary address type, link address, and port fields.
    pOutParams->PeerDesc.PeerAddress.AddressType = pReply->netAddress.AddressType;
    pOutParams->PeerDesc.PeerAddress.Port = pReply->netAddress.Port;
    __builtin_memcpy(pOutParams->PeerDesc.PeerAddress.Address, &pReply->netAddress.Address, sizeof(pOutParams->PeerDesc.PeerAddress.Address));
    pOutParams->PeerDesc.PeerAddress.AddressType = pReply->netAddress.AddressType;
    if (pReply->netAddress.AddressType == NetAddressTypeInternal) {
        pOutParams->PeerDesc.PeerAddress.AddressType = NetAddressTypeBinaryInternal;
    }
    __builtin_memcpy(pOutParams->PeerDesc.PeerAddress.Address, &pReply->netAddress.Address, sizeof(pReply->netAddress.Address));
    pOutParams->PeerDesc.PeerAddress.Port = pReply->netAddress.Port;
    if (pReply->nLANFindVersion != 0) {
        pOutParams->PeerDesc.Localization.CharacterEncodingType = pReply->Localization.CharacterEncodingType;
        pOutParams->PeerDesc.Localization.LanguageType = pReply->Localization.LanguageType;
        __builtin_memcpy(pOutParams->PeerDesc.UserName, pReply->UserName, sizeof(pOutParams->PeerDesc.UserName));
        pOutParams->SessionType = pReply->SessionType;
    }
    return 0;
}
