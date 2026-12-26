#include "common.h"
#include "medius_asm.h"

#define MEDIUS_MSGC_SECTION(name) __attribute__((section(".medius_msgc_" #name)))

// Retained assembly and compiled functions keep their original retail slots.
#if !defined(M2CTX) && !defined(PERMUTER) && !defined(ALLOW_NONMATCHING)
#undef INCLUDE_ASM
#define INCLUDE_ASM(FOLDER, NAME) \
    __asm__(".section .medius_msgc_" #NAME ",\"ax\",@progbits\n" \
            ".set noat\n.set noreorder\n" \
            ".include \"" FOLDER "/" #NAME ".s\"\n" \
            ".set reorder\n.set at\n.text\n")
#endif

extern int rt_mutex_unlock(void *mutex, int *count);

// Message-client mutex at 0x001B69C0 (rtTimebaseQueryTimer + 0x4408).
extern int mediusMsgClientMutex[];

int FUN_01ec7878(unsigned int a);


typedef struct {
    int Addr[2];
} RT_LINKADDRESS;

extern char mediusUdpMgr[];
extern unsigned int GetSoftwareID(void);
extern int rt_comm_linkaddress_toext(void *pExt, RT_LINKADDRESS addr);
extern int rt_circ_buf_get_used_nowrap(void *buffer, unsigned int *used);
extern int rt_circ_buf_is_wrapped(void *buffer, int *wrapped);
extern int rt_circ_buf_normalize_with_buf(void *buffer, int force, unsigned char *scratch);
extern int rt_circ_buf_get_start_used_ptr(void *buffer, unsigned char **pointer);
extern int rt_circ_buf_free(void *buffer, unsigned int size);

int FUN_01ec5a10(char *c, char *q, int type, unsigned char *data, unsigned int len);
int FUN_01ec78c8(unsigned int a);


typedef struct {
    unsigned short ver;
    unsigned short pad;
} RT_MSGC_VER_ENTRY;

extern RT_MSGC_VER_ENTRY RT_MSG_PROTOCOL_COMPATIBLE_VERSIONS[];
extern RT_MSGC_VER_ENTRY RT_MSG_PROTOCOL_ENCRYPT_COMPATIBLE_VERSIONS[];
extern int D_169538;
extern unsigned char *D_16954C;
extern int D_197970[];

extern int rt_memory_allocate_init_zero(void *p, unsigned long size);
extern int rt_circ_buf_get_used(void *buffer, unsigned int *used);
extern int rt_circ_buf_copy(unsigned char *destination, void *buffer, unsigned int size);
extern void rt_comm_destroy(int cid);
extern int rt_comm_update(void);
extern int rt_comm_linkaddress_toint(void *dst, void *src);

int FUN_01ec49f0();
int FUN_01ec4ab8(char *c, char *q);
int FUN_01ec54f8(void *a, void *b);
int FUN_01ec5888(char *c, char *q);
int FUN_01ec6f70(int a, char *buf, unsigned int len, unsigned int timeout);
int FUN_01ec7140(char *q);
int FUN_01ec72e0(unsigned int size);

typedef struct {
    int f00;
    char pad04[0x10];
    int f14;
    int pad18;
    int f1C;
    int f20;
    int f24;
    int f28;
    char pad2C[8];
    char f34;
    char f35;
    char pad36[0x22];
} RT_MSGC_S58;

typedef struct {
    unsigned char type;
    unsigned short len;
} RT_MSGC_HDR;

typedef struct {
    int a, b, c, d;
    unsigned short len;
    void *data;
} RT_MSGC_REQ;

typedef struct {
    char pad00[0x14];
    int (*fn14)(int id, int x);
    int (*fn18)(int id, int x, int y);
    char pad1C[0x24 - 0x1C];
    int (*fn24)(int a, int b, unsigned char *c);
    char pad28[0x2C - 0x28];
    int (*fn2C)(int a, int b, void *c);
    char pad30[0x3C - 0x30];
    int (*fn3C)(int a, int b, int c, int d);
    int (*fn40)(int a, unsigned int b, unsigned int c, unsigned char *d, unsigned int e);
    char pad44[0x48 - 0x44];
    int (*fn48)(int id, int x, void *a, void *b, void *c);
    char pad4C[0x50 - 0x4C];
    void (*fn50)(int a, int b);
    char pad54[0x58 - 0x54];
    void (*fn58)(int a, int b);
    void (*fn5C)(int a);
    void (*fn60)(int a);
    char pad64[0x78 - 0x64];
    void (*fn78)(void *a, void *b);
} RT_MSGC_CRYPT_IF;

extern RT_MSGC_CRYPT_IF *gCryptInterfacePtr;
extern unsigned int D_169544;
extern char **D_169548;
extern int D_169554;
extern int D_169540;
extern unsigned int D_169550;

typedef struct {
    unsigned int RunningTotal;
    float AvgRate;
    float MaxAvgRate;
} RT_MSGC_METRIC;

typedef struct {
    unsigned int StartSecs;
    unsigned int StartUSecs;
    RT_MSGC_METRIC Sends;
    RT_MSGC_METRIC SendBytes;
    RT_MSGC_METRIC Recvs;
    RT_MSGC_METRIC RecvBytes;
} RT_MSGC_METRIC_DATA;

extern int rt_comm_startup(void);
extern int rt_comm_shutdown(void);
extern int rt_comm_get_metrics(RT_MSGC_METRIC_DATA *pMetrics);
extern int rt_comm_get_local_ip(void *pLinkAddr);
extern int rt_mutex_create(void *mutex);
extern int rt_mutex_destroy(void *mutex);
extern void KM_Initialize(unsigned int nFlag, void *pRsaKeyPair);
extern int rt_comm_is_connected(int cid, int *connected);
extern int rt_comm_get_interface_data(int a, int b);
extern int rt_circ_buf_get_avail_nowrap(void *buffer, unsigned int *avail);
extern void rt_timebase_start(void);
extern int rt_msg_get_ubyte(unsigned char *buffer, unsigned char *value);
int FUN_01ec4898(char *c, int flag);
int FUN_01ec7018(char *q);
int FUN_01ec7368();
int FUN_01ec87e8(char *self);

extern void *memset(void *dst, int c, unsigned int n);
extern void *memcpy(void *dst, const void *src, unsigned int n);
extern int rt_mutex_lock(void *mutex, int *count);
extern unsigned int KM_GetLocalPublicKey(unsigned int nFlag, void *pPublicKey);
extern int rt_comm_get_broadcast_ip(void *pLinkAddr);
extern int rt_comm_get_host_by_name(char *pName, void *pLinkAddr);
extern int rt_comm_display_state(void);
extern int rt_circ_buf_destroy(void *buffer);
extern int rt_memory_free(void *pointer);
extern int rt_msg_set_ubyte(unsigned char *buffer, unsigned char value);
extern int rt_msg_set_u2byte(unsigned char *buffer, unsigned short value);
extern int rt_msg_set_u4byte(unsigned char *buffer, unsigned int value);
extern int rt_msg_get_u2byte(unsigned char *buffer, unsigned short *value);
extern int rt_msg_get_u4byte(unsigned char *buffer, unsigned int *value);
extern int rt_time_start(void *pStartTimeStamp);
extern int rt_time_elapsed(void *pStartTimeStamp, unsigned int *pMSecs);
extern int rt_timebase_get_localtime(unsigned int *time);
extern int rt_timebase_update_globaltime(unsigned int roundTrip, unsigned int serverTime);

void FUN_01ec3288(void);
int FUN_01ec3460(void);
int FUN_01ec4318(int *handle, void *req);
int FUN_01ec4630(int a, int b);
int FUN_01ec47a8(int a, int b);
void FUN_01ec4df0(char *p);
void FUN_01ec5070(int a, int b);
int FUN_01ec5150(char *p);
int FUN_01ec51f8(unsigned int idx);
char *FUN_01ec5248(unsigned int i);
char *FUN_01ec5280(int a);
int FUN_01ec52b8(int a);
int FUN_01ec5328(int *s);
int FUN_01ec5618(int a, int b, int c, void *d, int e, int f);
int FUN_01ec77c0(int a, char *b, unsigned int c, unsigned int *sent);
int FUN_01ec7920(int a, int b, int c, int d);

extern void *gMsgClientInterfacePtr;
int FUN_01ec36a8(int a, int b);
int func_01EC34B8(void);
int *func_01EC34C8(void);
int FUN_01ec34d8(void *keys);
int FUN_01ec3580(void);
int FUN_01ec3700(int a, int b);
int FUN_01ec3758(void);
int FUN_01ec37d0(int a, int b);
int FUN_01ec3828(int b);
int FUN_01ec38d0(int a, int dst, int flags, void *data, unsigned int len, int x);
int FUN_01ec39f0(int a, unsigned int lo, unsigned int hi, void *data, int flags, void *data2, unsigned int len2, int x);
int FUN_01ec3ba8(int a, unsigned int *out1, unsigned int *out2, unsigned int *out3, unsigned int *out4);
int FUN_01ec3d50(void *a);
int FUN_01ec3d98(void *a);
int FUN_01ec3de0(char *name, void *addr);
int FUN_01ec3e48(int a, int *out);
int FUN_01ec3f58(int a, int flag);
int FUN_01ec3ff8(int a, RT_MSGC_METRIC_DATA *out);
int FUN_01ec40c8(int a, int b);
int FUN_01ec4150(int a, unsigned int b);
void FUN_01ec41e8(RT_MSGC_S58 *s);
int FUN_01ec4250(void);
int FUN_01ec4290(int a, int b);
int FUN_01ec7a98(int a, unsigned int b);
int FUN_01ec7cd0(int a);
int FUN_01ec7b30(int a, unsigned int b, int c);
int FUN_01ec7bd0(int a, unsigned int lo, unsigned int hi, void *data, int flag);
int FUN_01ec81a8(int h, RT_MSGC_REQ *req);
int FUN_01ec83f8(int a, int b, int c);
int FUN_01ec84a8(int h, unsigned int lo, unsigned char n, void *data, int kind);

/* Interface table stored right after the client mutex (retail: mediusMsgClientMutex + 0x18). */
typedef struct { void *f[30]; } RT_MSGC_IFTBL;
#define MSGC_IF_TBL ((RT_MSGC_IFTBL *)((char *)mediusMsgClientMutex + 0x18))
void MEDIUS_MSGC_SECTION(FUN_01ec3288) FUN_01ec3288(void)
{
    MSGC_IF_TBL->f[0] = FUN_01ec36a8;
    MSGC_IF_TBL->f[1] = func_01EC34B8;
    MSGC_IF_TBL->f[2] = func_01EC34C8;
    MSGC_IF_TBL->f[3] = FUN_01ec34d8;
    MSGC_IF_TBL->f[4] = FUN_01ec3580;
    MSGC_IF_TBL->f[5] = FUN_01ec3700;
    MSGC_IF_TBL->f[6] = FUN_01ec3758;
    MSGC_IF_TBL->f[7] = FUN_01ec37d0;
    MSGC_IF_TBL->f[8] = FUN_01ec3828;
    MSGC_IF_TBL->f[9] = FUN_01ec38d0;
    MSGC_IF_TBL->f[10] = FUN_01ec39f0;
    MSGC_IF_TBL->f[11] = FUN_01ec3ba8;
    MSGC_IF_TBL->f[12] = FUN_01ec3d50;
    MSGC_IF_TBL->f[13] = FUN_01ec3d98;
    MSGC_IF_TBL->f[14] = FUN_01ec3de0;
    MSGC_IF_TBL->f[15] = FUN_01ec3e48;
    MSGC_IF_TBL->f[16] = FUN_01ec3f58;
    MSGC_IF_TBL->f[17] = FUN_01ec3ff8;
    MSGC_IF_TBL->f[18] = FUN_01ec40c8;
    MSGC_IF_TBL->f[19] = FUN_01ec4150;
    MSGC_IF_TBL->f[20] = FUN_01ec41e8;
    MSGC_IF_TBL->f[21] = FUN_01ec4250;
    MSGC_IF_TBL->f[22] = FUN_01ec4290;
    MSGC_IF_TBL->f[23] = FUN_01ec7a98;
    MSGC_IF_TBL->f[24] = FUN_01ec7cd0;
    MSGC_IF_TBL->f[25] = FUN_01ec7b30;
    MSGC_IF_TBL->f[26] = FUN_01ec7bd0;
    MSGC_IF_TBL->f[27] = FUN_01ec81a8;
    MSGC_IF_TBL->f[28] = FUN_01ec83f8;
    MSGC_IF_TBL->f[29] = FUN_01ec84a8;
    gMsgClientInterfacePtr = MSGC_IF_TBL;
}

int MEDIUS_MSGC_SECTION(FUN_01ec3408) FUN_01ec3408(void)
{
    FUN_01ec3288();
    FUN_01ec3288();
    return 0;
}

int MEDIUS_MSGC_SECTION(FUN_01ec3430) FUN_01ec3430(void)
{
    int ret = 1;
    if (KM_GetLocalPublicKey(0, 0) != 0) ret = 2;
    return ret;
}

int MEDIUS_MSGC_SECTION(FUN_01ec3460) FUN_01ec3460(void)
{
    int ret = 5;
    if (D_169554 != 0) ret = rt_mutex_lock(mediusMsgClientMutex, 0);
    return ret;
}

int MEDIUS_MSGC_SECTION(rt_msg_mutex_unlock) rt_msg_mutex_unlock(void)
{
    return rt_mutex_unlock(mediusMsgClientMutex, 0);
}

int MEDIUS_MSGC_SECTION(func_01EC34B8) func_01EC34B8(void)
{
    return D_169538;
}

int *MEDIUS_MSGC_SECTION(func_01EC34C8) func_01EC34C8(void)
{
    return D_197970;
}

int MEDIUS_MSGC_SECTION(FUN_01ec34d8) FUN_01ec34d8(void *keys)
{
    if (D_169540 == 0) {
        {
            int r = rt_comm_startup();
            if (r != 0) return r;
        }
        {
            int r = rt_mutex_create(mediusMsgClientMutex);
            if (r != 0) return r;
        }
        D_169554 = 1;
        D_169548 = 0;
        D_169544 = 0;
        if (gCryptInterfacePtr != 0) KM_Initialize(0, keys);
        else KM_Initialize(0, 0);
    }
    D_169540++;
    return 0;
}

int MEDIUS_MSGC_SECTION(FUN_01ec3580) FUN_01ec3580(void)
{
    unsigned int i = 0;
    {
        int r = FUN_01ec3460();
        if (r != 0) return r;
    }
    if (D_169540 == 1) {
        for (; i < D_169544; i++) FUN_01ec5070(i, 6);
        rt_comm_shutdown();
        if (D_169548 != 0) rt_memory_free(&D_169548);
        D_169548 = 0;
        D_169544 = 0;
        if (D_16954C != 0) {
            rt_memory_free(&D_16954C);
            D_169550 = 0;
        }
        if (gCryptInterfacePtr != 0)
            gCryptInterfacePtr->fn60(0);
    }
    D_169540--;
    rt_msg_mutex_unlock();
    if (D_169540 == 0) {
        D_169554 = 0;
        {
            int r = rt_mutex_destroy(mediusMsgClientMutex);
            if (r != 0) return r;
        }
    }
    return 0;
}

int MEDIUS_MSGC_SECTION(FUN_01ec36a8) FUN_01ec36a8(int a, int b)
{
    int ret = FUN_01ec3460();
    if (ret != 0) return ret;
    {
        int r = FUN_01ec4318((int *)a, (void *)b);
        rt_msg_mutex_unlock();
        return r;
    }
}

int MEDIUS_MSGC_SECTION(FUN_01ec3700) FUN_01ec3700(int a, int b)
{
    int ret = FUN_01ec3460();
    if (ret != 0) return ret;
    FUN_01ec5070(a, b);
    rt_msg_mutex_unlock();
    return 0;
}

int MEDIUS_MSGC_SECTION(FUN_01ec3758) FUN_01ec3758(void)
{
    int ret = FUN_01ec3460();
    if (ret != 0) return ret;
    unsigned int i;
    for (i = 0; i < D_169544; i++) FUN_01ec5070(i, 0);
    rt_msg_mutex_unlock();
    return 0;
}

int MEDIUS_MSGC_SECTION(FUN_01ec37d0) FUN_01ec37d0(int a, int b)
{
    int ret = FUN_01ec3460();
    if (ret != 0) return ret;
    int r = FUN_01ec47a8(a, b);
    rt_msg_mutex_unlock();
    return r;
}

int MEDIUS_MSGC_SECTION(FUN_01ec3828) FUN_01ec3828(int b)
{
    int r = 0;
    unsigned int i;
    int ret = FUN_01ec3460();
    if (ret != 0) return ret;
    for (i = 0; i < D_169544 && r == 0; i++) {
        if (FUN_01ec51f8(i) != 0) r = FUN_01ec47a8(i, b);
    }
    rt_msg_mutex_unlock();
    return r;
}

int MEDIUS_MSGC_SECTION(FUN_01ec38d0) FUN_01ec38d0(int a, int dst, int flags, void *data, unsigned int len, int x)
{
    int ret = FUN_01ec3460();
    if (ret != 0) return ret;
    int r;
    if (data == 0 || len > 0x200) {
        r = 2;
    } else {
        char *p = FUN_01ec5280(a);
        r = 2;
        if (p != 0) {
            r = 0xCB2D;
            if (*(int *)(p + 8) == 8) {
                int ch = *(int *)(p + 0x9C);
                char *alt = *(char **)(p + 0x98);
                int type;
                if (*(int *)(p + 4) == 1) {
                    if (alt != 0 && *(int *)(alt + 4) != 0 && (flags & 0x50) == 0) ch = (int)alt;
                }
                if (dst == 0xFFFE) type = 2;
                else {
                    type = 0xB;
                    if (dst != 0xFFFF) type = 3;
                }
                if (x != 0 && (unsigned int)(type - 2) < 2) type += 0x30;
                r = FUN_01ec5618(ch, type, dst, data, len, flags);
            }
        }
    }
    rt_msg_mutex_unlock();
    return r;
}

int MEDIUS_MSGC_SECTION(FUN_01ec39f0) FUN_01ec39f0(int a, unsigned int lo, unsigned int hi, void *data, int flags, void *data2, unsigned int len2, int x)
{
    int ret = FUN_01ec3460();
    if (ret != 0) return ret;
    int r;
    if (data == 0 || data2 == 0 || len2 > 0x200 || hi < lo) {
        r = 2;
    } else {
        unsigned int n = (((hi - lo) >> 3) + 1) & 0xFF;
        char *p = FUN_01ec5280(a);
        r = 2;
        if (p != 0) {
            r = 0xCB2D;
            if (*(int *)(p + 8) == 8) {
                unsigned char buf[0x290];
                int type;
                int ch;
                unsigned char *q;
                int len;
                char *alt;
                ch = *(int *)(p + 0x9C);
                q = buf;
                alt = *(char **)(p + 0x98);
                if (*(int *)(p + 4) == 1) {
                    if (alt != 0 && *(int *)(alt + 4) != 0 && (flags & 0x50) == 0) ch = (int)alt;
                }
                type = 4;
                { unsigned int c = n | 0x80; if (lo == 0) c = n; *q++ = c; }
                len = 1;
                if (lo != 0) {
                    rt_msg_set_u2byte(q, lo);
                    q += 2;
                    len = 3;
                }
                memcpy(q, data, n);
                q += n;
                len += n;
                memcpy(q, data2, len2);
                len += len2;
                if (x != 0) type = 0x34;
                r = FUN_01ec5618(ch, type, 0xFFFF, buf, len, flags);
            }
        }
    }
    rt_msg_mutex_unlock();
    return r;
}

int MEDIUS_MSGC_SECTION(FUN_01ec3ba8) FUN_01ec3ba8(int a, unsigned int *out1, unsigned int *out2, unsigned int *out3, unsigned int *out4)
{
    int r = 0;
    int ret = FUN_01ec3460();
    if (ret != 0) return ret;
    {
        unsigned int tot1 = 0;
        unsigned int used1 = 0;
        unsigned int used2 = 0;
        unsigned int tot2 = 0;
        unsigned int i;
        char *p = FUN_01ec5280(a);
        if (p == 0) {
            r = 2;
        } else {
            char **pp;
            for (i = 0, pp = (char **)(p + 0x94); i < 2; i++) {
                char *c = *pp++;
                if (c != 0) {
                    unsigned int u0, u1;
                    u0 = 0;
                    u1 = 0;
                    rt_circ_buf_get_used(c + 0x6C, &u0);
                    used1 += u0;
                    tot1 += *(int *)(c + 0x4C);
                    rt_circ_buf_get_used(c + 0x54, &u1);
                    tot2 += *(int *)(c + 0x50);
                    used2 += u1;
                }
            }
            *out1 = used1;
            *out2 = used2;
            if (tot1 != 0) {
                *out3 = used1 * 100 / tot1;
                if (*out3 > 100) *out3 = 100;
            } else {
                r = 0xCB20;
                *out3 = 0;
            }
            if (tot2 != 0) {
                *out4 = used2 * 100 / tot2;
                if (*out4 > 100) *out4 = 100;
            } else {
                *out4 = 0;
                r = 0xCB20;
            }
        }
    }
    rt_msg_mutex_unlock();
    return r;
}

int MEDIUS_MSGC_SECTION(FUN_01ec3d50) FUN_01ec3d50(void *a)
{
    int ret = FUN_01ec3460();
    if (ret != 0) return ret;
    int r = rt_comm_get_local_ip(a);
    rt_msg_mutex_unlock();
    return r;
}

int MEDIUS_MSGC_SECTION(FUN_01ec3d98) FUN_01ec3d98(void *a)
{
    int ret = FUN_01ec3460();
    if (ret != 0) return ret;
    int r = rt_comm_get_broadcast_ip(a);
    rt_msg_mutex_unlock();
    return r;
}

int MEDIUS_MSGC_SECTION(FUN_01ec3de0) FUN_01ec3de0(char *name, void *addr)
{
    int ret = FUN_01ec3460();
    if (ret != 0) return ret;
    int r = 2;
    if (name != 0) r = rt_comm_get_host_by_name(name, addr);
    rt_msg_mutex_unlock();
    return r;
}

int MEDIUS_MSGC_SECTION(FUN_01ec3e48) FUN_01ec3e48(int a, int *out)
{
    int rc = FUN_01ec3460();
    if (rc != 0) return rc;
    {
        int ret = 2;
        char *p = FUN_01ec5280(a);
        if (p != 0) {
            ret = 0xCB2D;
            if (*(int *)(p + 8) == 8) {
                out[0] = *(int *)(p + 0x80);
                out[1] = *(int *)(p + 0x84);
                ret = 0;
            }
        }
        rt_msg_mutex_unlock();
        return ret;
    }
}

int MEDIUS_MSGC_SECTION(FUN_01ec3ec8) FUN_01ec3ec8(int a, unsigned char b)
{
    unsigned char buf[8];
    int ret = FUN_01ec3460();
    if (ret != 0) return ret;
    int r = 2;
    if ((b & 0xF0) == 0) {
        char *p = FUN_01ec5280(a);
        if (p != 0) {
            int q = *(int *)(p + 0x9C);
            p[0x6C] = b;
            buf[0] = b;
            r = FUN_01ec5618(q, 0xD, 0xFFFF, buf, 1, 0x40);
        }
    }
    rt_msg_mutex_unlock();
    return r;
}

int MEDIUS_MSGC_SECTION(FUN_01ec3f58) FUN_01ec3f58(int a, int flag)
{
    int ret = FUN_01ec3460();
    if (ret != 0) return ret;
    int r = 2;
    char *p = FUN_01ec5280(a);
    if (p != 0) {
        unsigned char b = p[0x6C];
        if (flag != 0) {
            if ((b & 1) == 0) b |= 3;
        } else {
            if (b & 1) b &= 0xFC;
        }
        r = FUN_01ec3ec8(a, b);
    }
    rt_msg_mutex_unlock();
    return r;
}

int MEDIUS_MSGC_SECTION(FUN_01ec3ff8) FUN_01ec3ff8(int a, RT_MSGC_METRIC_DATA *out)
{
    RT_MSGC_METRIC_DATA m;
    int ret = FUN_01ec3460();
    if (ret != 0) return ret;
    int r;
    if (a == 0) {
        rt_comm_get_metrics(&m);
        r = 0;
        out->StartSecs = m.StartSecs;
        out->StartUSecs = m.StartUSecs;
        out->Sends.RunningTotal = m.Sends.RunningTotal;
        out->Sends.AvgRate = m.Sends.AvgRate;
        out->Sends.MaxAvgRate = m.Sends.MaxAvgRate;
        out->SendBytes.RunningTotal = m.SendBytes.RunningTotal;
        out->SendBytes.AvgRate = m.SendBytes.AvgRate;
        out->SendBytes.MaxAvgRate = m.SendBytes.MaxAvgRate;
        out->Recvs.RunningTotal = m.Recvs.RunningTotal;
        out->Recvs.AvgRate = m.Recvs.AvgRate;
        out->Recvs.MaxAvgRate = m.Recvs.MaxAvgRate;
        out->RecvBytes.RunningTotal = m.RecvBytes.RunningTotal;
        out->RecvBytes.AvgRate = m.RecvBytes.AvgRate;
        out->RecvBytes.MaxAvgRate = m.RecvBytes.MaxAvgRate;
    } else r = 4;
    rt_msg_mutex_unlock();
    return r;
}

int MEDIUS_MSGC_SECTION(FUN_01ec40c8) FUN_01ec40c8(int a, int b)
{
    int ret = FUN_01ec3460();
    if (ret != 0) return ret;
    int r = 2;
    char *p = FUN_01ec5280(a);
    if (p != 0) {
        int **q = (int **)(p + 0x94);
        unsigned int i;
        for (i = 0; i < 2; i++) {
            if (q[i] != 0) q[i][0x10] = b;
        }
        r = 0;
    }
    rt_msg_mutex_unlock();
    return r;
}

int MEDIUS_MSGC_SECTION(FUN_01ec4150) FUN_01ec4150(int a, unsigned int b)
{
    int rc = FUN_01ec3460();
    if (rc != 0) return rc;
    {
        char buf[8];
        int ret = 2;
        char *p = FUN_01ec5280(a);
        if (p != 0) {
            rt_msg_set_u2byte((unsigned char *)buf, b & 0xFFFF);
            ret = FUN_01ec5618(*(int *)(p + 0x9C), 0xE, 0xFFFF, buf, 2, 0x40);
        }
        rt_msg_mutex_unlock();
        return ret;
    }
}

void MEDIUS_MSGC_SECTION(FUN_01ec41e8) FUN_01ec41e8(RT_MSGC_S58 *s)
{
    memset(s, 0, 0x58);
    s->f00 = 0;
    s->f14 = 0x275B;
    s->f1C = 0x3A98;
    s->f20 = 0x1E;
    s->f28 = 0x8000;
    s->f24 = 0x8000;
    s->f34 = 0xE;
    s->f35 = 1;
}

int MEDIUS_MSGC_SECTION(FUN_01ec4250) FUN_01ec4250(void)
{
    int ret = FUN_01ec3460();
    if (ret == 0) { ret = rt_comm_display_state(); rt_msg_mutex_unlock(); }
    return ret;
}

int MEDIUS_MSGC_SECTION(FUN_01ec4290) FUN_01ec4290(int a, int b)
{
    int rc = FUN_01ec3460();
    if (rc != 0) return rc;
    {
        int ret;
        char *q;
        char *p = FUN_01ec5280(a);
        if (p == 0 || b == 0) { ret = 2; goto out; }
        q = *(char **)(p + 0x9C);
        if (q != 0) goto call;
        ret = 2;
    out:
        rt_msg_mutex_unlock();
        return ret;
    call:
        ret = rt_comm_get_interface_data(*(int *)(q + 0x1C), b);
        goto out;
    }
}

typedef struct {
    int a, b, c, d;
} RT_MSGC_OPTS;

typedef enum { RT_MSGC_TYPE0, RT_MSGC_TYPE1 } RT_MSGC_TYPE;

typedef struct {
    RT_MSGC_TYPE type;          /* 0x00 */
    RT_LINKADDRESS addr;        /* 0x04 */
    int port;                   /* 0x0C */
    int f10;
    int port2;                  /* 0x14 */
    int f18;
    int f1C;
    int f20;
    int f24;
    int f28;
    void *data;                 /* 0x2C */
    unsigned int len;           /* 0x30 */
    int f34;
    int f38, f3C, f40, f44, f48, f4C, f50, f54;
} RT_MSGC_CREQ;

typedef struct {
    int id;                     /* 0x00 */
    unsigned int mode;          /* 0x04 */
    int state;                  /* 0x08 */
    RT_MSGC_CREQ req;           /* 0x0C */
    char pad64[0x80 - 0x64];
    RT_LINKADDRESS addr;        /* 0x80 */
    char pad88[0x94 - 0x88];
    char *ch[2];                /* 0x94 */
    char *cur;                  /* 0x9C */
    void *fA0, *fA4, *fA8, *fAC, *fB0, *fB4, *fB8, *fBC;
} RT_MSGC_CONN;

extern void rt_comm_linkaddress_setnull(RT_LINKADDRESS *a);
extern int rt_comm_create(void *pCID, RT_LINKADDRESS addr, int port, RT_MSGC_OPTS *opt);
extern int rt_circ_buf_clear(void *b);
int FUN_01ec4e30(int *id, unsigned int a, unsigned int b, unsigned int c);
int *FUN_01ec4d48(int a, unsigned int b, unsigned int c);
int FUN_01ec7d38(int a, int b);
extern int rt_timebase_is_query_ready(int *ready);

int MEDIUS_MSGC_SECTION(FUN_01ec4318) FUN_01ec4318(int *handle, void *req_)
{
    RT_MSGC_CREQ *req = req_;
    RT_MSGC_OPTS opt;
    RT_LINKADDRESS addr;
    int id;
    unsigned int *pc = &D_169544;
    int r;
    RT_MSGC_CONN *c;
    char *ch;
    char **pp;
    unsigned int i;

    id = 0;
    if (req->port == 0) return 2;
    if (req->f3C == 0) return 2;
    if (req->type >= 2) return 2;
    rt_comm_linkaddress_setnull(&addr);
    *handle = *pc + 1;
    r = FUN_01ec4e30(&id, req->type, req->f24, req->f28);
    if (r != 0) return r;
    *handle = id;
    if (gCryptInterfacePtr != 0) {
        gCryptInterfacePtr->fn5C(id & 0x7FFFFFFF);
        gCryptInterfacePtr->fn14(id & 0x7FFFFFFF, 0);
        gCryptInterfacePtr->fn18(id & 0x7FFFFFFF, 0xFFFF, req->f18);
    }
    c = (RT_MSGC_CONN *)FUN_01ec5248(id);
    c->state = 0;
    memcpy(&c->req, req, 0x58);
    if (req->data != 0 && req->len != 0) {
        r = rt_memory_allocate_init_zero(&c->req.data, req->len);
        if (r != 0) return r;
        memcpy(c->req.data, req->data, req->len);
        c->req.len = req->len;
    } else {
        c->req.data = 0;
        c->req.len = 0;
    }
    rt_comm_linkaddress_setnull(&c->addr);
    c->fA4 = (void *)req->f3C;
    c->fA8 = (void *)req->f44;
    c->fAC = (void *)req->f40;
    c->fB8 = (void *)req->f50;
    c->fB0 = (void *)req->f48;
    c->fB4 = (void *)req->f4C;
    c->fA0 = (void *)req->f38;
    c->fBC = (void *)req->f54;
    i = 0;
    pp = c->ch;
    do {
        ch = *pp++;
        if (ch != 0) {
            *(int *)(ch + 0x90) = 0;
            *(int *)(ch + 0x94) = 0;
            rt_time_start(ch + 0x20);
            rt_time_start(ch + 0x28);
            *(int *)(ch + 0x30) = req->f1C;
            *(int *)(ch + 0x3C) = 0;
            rt_time_start(ch + 0x34);
            *(int *)(ch + 0x40) = req->f20;
            *(int *)(ch + 0x44) = 0;
            rt_circ_buf_clear(ch + 0x54);
            rt_circ_buf_clear(ch + 0x6C);
        }
        i++;
    } while (i < 2);
    c->state = 2;
    if (c->mode == 1) {
        ch = c->ch[1];
        if (ch == 0) return 3;
        __builtin_memset(&opt, 0, sizeof(opt));
        opt.a = 1;
        opt.b = 0x248;
        r = rt_comm_create(ch + 0x1C, addr, req->port2, &opt);
        if (r != 0) return r;
        *(int *)(ch + 4) = 0;
    }
    if (c->mode < 2) {
        ch = c->ch[0];
        if (ch == 0) return 3;
        *(int *)(ch + 0x10) = req->addr.Addr[0];
        *(int *)(ch + 0x14) = req->addr.Addr[1];
        *(int *)(ch + 0x18) = req->port;
        __builtin_memset(&opt, 0, sizeof(opt));
        opt.a = 0;
        opt.c = 1;
        r = rt_comm_create(ch + 0x1C, req->addr, req->port, &opt);
        if (r != 0) return r;
        *(int *)(ch + 4) = 1;
        c->cur = ch;
    }
    {
        char *cur = (char *)c->cur;
        if (cur == 0) return 3;
        if (c->id != *(int *)(cur + 8)) return 0xCB20;
    }
    return FUN_01ec49f0(c);
}

int MEDIUS_MSGC_SECTION(FUN_01ec4630) FUN_01ec4630(int a, int b)
{
    unsigned char byte;
    unsigned int used;
    int ch;
    char *p = FUN_01ec5248(a);
    if (p != 0 && *(int *)(p + 8) != 1) {
        ch = *(int *)(p + 0x9C);
        if (ch != 0) {
            int state = 9;
            if (*(int *)(p + 8) == 8) {
                char *buf = (char *)ch + 0x6C;
                used = 0;
                rt_circ_buf_get_used(buf, &used);
                if (used != 0) {
                    FUN_01ec72e0(used);
                    if (rt_circ_buf_copy(D_16954C, buf, used) == 0) {
                        FUN_01ec6f70(ch, (char *)D_16954C, used, 10000);
                        if (rt_circ_buf_get_used(buf, &used) == 0 && used != 0) {
                            FUN_01ec72e0(used);
                            if (rt_circ_buf_copy(D_16954C, buf, used) == 0) {
                                FUN_01ec6f70(ch, (char *)D_16954C, used, 10000);
                            }
                        }
                    }
                }
            }
            byte = b;
            *(int *)(p + 8) = state;
            FUN_01ec7920(ch, (int)&byte, 1, 0x20);
        }
        {
            unsigned int i = 0;
            char **pp;
            *(int *)(p + 8) = 10;
            pp = (char **)(p + 0x94);
            do {
                ch = (int)*pp++;
                if (ch != 0) rt_comm_destroy(*(int *)(ch + 0x1C));
                i++;
            } while (i < 2);
            *(int *)(p + 8) = 1;
        }
    }
}

int MEDIUS_MSGC_SECTION(FUN_01ec47a8) FUN_01ec47a8(int a, int b)
{
    int r;
    char *p = FUN_01ec5280(a);
    if (p == 0) return 2;
    r = FUN_01ec4898(p, b);
    if (r != 0 && b != 0) {
        int st = *(int *)(p + 8);
        if (st == 2 || st == 4 || st == 3 || st == 5 || st == 6 || st == 7 || st == 9 || st == 10 || st == 12) {
            int (*fn)(int, int, int, int, int) = *(void **)(p + 0xA4);
            if (fn != 0) {
                int id = *(int *)p;
                fn(*(int *)(p + 0xA0), 0, 0, 0, 1);
                if (FUN_01ec51f8(id) == 0) return 0xCB23;
            }
            *(int *)(p + 8) = 0xB;
        }
    }
    return r;
}

int MEDIUS_MSGC_SECTION(FUN_01ec4898) FUN_01ec4898(char *c, int flag)
{
    unsigned int i;
    char **pp;
    char *q;
    int r;
    unsigned int state = *(unsigned int *)(c + 8);
    if (state == 2) {
        r = FUN_01ec49f0();
        if (r != 0) return r;
        if (*(unsigned int *)(c + 8) == state) return 0;
    }
    i = 0;
    pp = (char **)(c + 0x94);
    do {
        q = *pp++;
        if (q != 0 && *(int *)(q + 4) != 0) {
            r = FUN_01ec4ab8(c, q);
            if (r != 0) return r;
        }
        i++;
    } while (i < 2);
    rt_comm_update();
    i = 0;
    do {
        q = ((char **)(c + 0x94))[i];
        if (q != 0 && *(int *)(q + 4) != 0) {
            r = FUN_01ec7140(q);
            if (r != 0) return r;
            if (flag != 0) {
                r = FUN_01ec5888(c, q);
                if (r != 0) return r;
            }
        }
        i++;
    } while (i < 2);
    if (*(int *)(c + 8) == 8) {
        char *ch = *(char **)(c + 0x9C);
        if (*(int *)(ch + 0x30) != 0) {
            unsigned int t = 0;
            rt_time_elapsed(ch + 0x28, &t);
            if (t >= 0x7531) return 0xCB2E;
        }
    }
    return 0;
}

int MEDIUS_MSGC_SECTION(FUN_01ec49f0) FUN_01ec49f0(char *self)
{
    int connected = 0;
    {
        int r = rt_comm_is_connected(*(int *)(*(char **)(self + 0x9C) + 0x1C), &connected);
        if (r != 0) return r;
    }
    if (connected != 0) {
        char **q = (char **)(self + 0x94);
        unsigned int i;
        for (i = 0; i < 2; i++) {
            char *e = q[i];
            if (e != 0) {
                rt_time_start(e + 0x20);
                rt_time_start(e + 0x28);
                rt_time_start(e + 0x34);
            }
        }
        if (*(int *)(self + 8) == 2) {
            FUN_01ec87e8(self);
            *(int *)(self + 8) = 0xC;
        }
    }
    return 0;
}

int MEDIUS_MSGC_SECTION(FUN_01ec4ab8) FUN_01ec4ab8(char *c, char *q)
{
    unsigned char ping;
    unsigned char buf[8];
    int ready;
    unsigned int elapsed;
    unsigned int used;
    int flush = 0;
    int reset = 0;
    int type;
    int len;

    ping = 0xA5;
    used = 0;
    elapsed = 0;
    if (*(RT_MSGC_TYPE *)(c + 8) == 8) {
        if ((c[0x6D] & 4) && *(int *)q == 0) {
            ready = 0;
            rt_timebase_is_query_ready(&ready);
            if (ready != 0) FUN_01ec7d38((int)c, (int)q);
        }
        if (*(unsigned int *)(q + 0x30) != 0) {
            char *ts = q + 0x34;
            rt_time_elapsed(ts, &elapsed);
            if (*(unsigned int *)(q + 0x30) < elapsed) {
                { int r = FUN_01ec5618((int)q, 5, 0xFFFF, &ping, 1, 0x40); if (r != 0) return r; }
                rt_time_start(ts);
                (*(int *)(q + 0x3C))++;
            }
        }
    } else if (*(int *)(c + 8) == 6 && *(int *)q == 1) {
        rt_time_elapsed(c + 0x8C, &elapsed);
        if (elapsed > 200) {
            { int r = FUN_01ec54f8(c, q); if (r != 0) return r; }
        }
    }
    if (*(int *)(q + 0x44) != 0 && *(int *)(q + 0x48) != 0xFFFF) {
        char *p;
        if (*(int *)(q + 0x48) == 0xFFFE) {
            type = 0xF;
            p = 0;
            len = 0;
        } else {
            type = 0x10;
            rt_msg_set_u2byte(buf, *(int *)(q + 0x48));
            p = (char *)buf;
            len = 2;
        }
        { int r = FUN_01ec5618((int)q, type, 0xFFFF, p, len, 0x40); if (r != 0) return r; }
    }
    rt_time_elapsed(q + 0x20, &elapsed);
    if (*(unsigned int *)(q + 0x40) < elapsed || *(unsigned int *)(q + 0x40) == 0 ||
        *(int *)(q + 0x44) != 0 || *(int *)(c + 8) != 8) {
        flush = 1;
        if (FUN_01ec7368(q) == 0xCB2C) reset = 1;
        else *(int *)(q + 0x44) = 0;
    }
    {
    char *cb = q + 0x6C;
    rt_circ_buf_get_used(cb, &used);
    if (used != 0) {
        if (flush) {
            { int r = FUN_01ec7018(q); if (r != 0) return r; }
            { int r = rt_circ_buf_normalize_with_buf(cb, 0, 0); if (r != 0) return r; }
        }
        if (reset) {
            if (FUN_01ec7368(q) != 0xCB2C) *(int *)(q + 0x44) = 0;
        }
    }
    }
    return 0;
}

extern int rt_circ_buf_create(void *buffer, unsigned int size, unsigned char *scratch);

int *MEDIUS_MSGC_SECTION(FUN_01ec4d48) FUN_01ec4d48(int a, unsigned int b, unsigned int c)
{
    char *p = 0;
    for (;;) {
        rt_memory_allocate_init_zero(&p, 0x2E0);
        if (p == 0) break;
        *(int *)(p + 8) = a;
        if (rt_circ_buf_create(p + 0x6C, b, 0) != 0) break;
        *(unsigned int *)(p + 0x4C) = b;
        if (rt_circ_buf_create(p + 0x54, c, 0) != 0) break;
        *(unsigned int *)(p + 0x50) = c;
        return (int *)p;
    }
    FUN_01ec4df0(p);
    return 0;
}

void MEDIUS_MSGC_SECTION(FUN_01ec4df0) FUN_01ec4df0(char *p)
{
    if (p != 0) {
        rt_circ_buf_destroy(p + 0x54);
        rt_circ_buf_destroy(p + 0x6C);
        rt_memory_free(&p);
    }
}

int MEDIUS_MSGC_SECTION(FUN_01ec4e30) FUN_01ec4e30(int *out, unsigned int mode, unsigned int sa, unsigned int sb)
{
    int ret = 2;
    unsigned int i = 0;
    char *tbl = 0;
    char *cl;
    unsigned int ok = mode < 2;
    if (!ok) goto end;
    if (sa == 0 || sb == 0) goto end;
    {
        unsigned int *pc = &D_169544;
        if (*pc != 0) {
            for (i = 0; i < *pc; i++) {
                if (D_169548[i] == 0) break;
            }
        } else i = 0;
    }
    if (i == D_169544) {
        unsigned int n = i + 10;
        tbl = 0;
        int r = rt_memory_allocate_init_zero(&tbl, n * 4);
        if (r != 0) { ret = r; goto end; }
        if (D_169548 != 0) {
            memcpy(tbl, D_169548, D_169544 * 4);
            rt_memory_free(&D_169548);
        }
        D_169544 = n;
        D_169548 = (char **)tbl;
    }
    {
    int r = rt_memory_allocate_init_zero(&cl, 0xC0);
    if (r != 0) { ret = r; goto end; }
    }
    D_169548[i] = cl;
    {
        char *c = cl;
        *(int *)c = i;
        *(unsigned int *)(c + 4) = mode;
        *(int *)(c + 0x7C) = FUN_01ec3430();
    }
    *(RT_MSGC_TYPE *)(cl + 8) = 0;
    if (mode == 1) { sa >>= 1; sb >>= 1; }
    if (sa < 0x248) sa = 0x248;
    if (sb < 0x248) sb = 0x248;
    if (ok) {
        int *c0 = FUN_01ec4d48(i, sa, sb);
        if (c0 == 0) { ret = 0x64; goto end; }
        *(RT_MSGC_TYPE *)&c0[0] = 0;
        *(int **)(cl + 0x94) = c0;
        c0[3] = *(int *)(cl + 0x7C);
    }
    if (mode == 1) {
        int *c1 = FUN_01ec4d48(i, sa, sb);
        if (c1 == 0) { ret = 0x64; goto end; }
        *(RT_MSGC_TYPE *)&c1[0] = mode;
        *(int **)(cl + 0x98) = c1;
        c1[3] = *(int *)(cl + 0x7C);
    }
    {
    int r = FUN_01ec72e0(sa);
    if (r != 0) { ret = r; goto end; }
    r = FUN_01ec72e0(sb);
    if (r != 0) { ret = r; goto end; }
    }
    *out = i;
    ret = 0;
    *(RT_MSGC_TYPE *)(cl + 8) = 1;
end:
    return ret;
}

void MEDIUS_MSGC_SECTION(FUN_01ec5070) FUN_01ec5070(int a, int b)
{
    char *p = FUN_01ec5248(a);
    if (p != 0) {
        unsigned int i;
        char **pp;
        if (FUN_01ec51f8(a) != 0) FUN_01ec4630(a, b);
        i = 0;
        pp = (char **)(p + 0x94);
        do {
            FUN_01ec4df0(*pp);
            i++;
            pp++;
        } while (i < 2);
        if (*(int *)(p + 0x38) != 0) rt_memory_free(p + 0x38);
        if (*(int *)(D_169548 + a) != 0) rt_memory_free(D_169548 + a);
        if (gCryptInterfacePtr != 0) gCryptInterfacePtr->fn5C(a & 0x7FFFFFFF);
    }
}

int MEDIUS_MSGC_SECTION(FUN_01ec5150) FUN_01ec5150(char *p)
{
    unsigned int i;
    char **pp;
    if (p == 0) return 0;
    if (*(unsigned int *)(p + 8) < 2) return 0;
    if (FUN_01ec52b8(*(int *)(p + 0x9C)) == 0) return 0;
    i = 0;
    pp = (char **)(p + 0x94);
    do {
        char *q = *pp++;
        if (q != 0) {
            if (*(int *)p != *(int *)(q + 8)) return 0;
            if (FUN_01ec52b8((int)q) == 0) return 0;
        }
        i++;
    } while (i < 2);
    return 1;
}

int MEDIUS_MSGC_SECTION(FUN_01ec51f8) FUN_01ec51f8(unsigned int idx)
{
    if (D_169548 != 0 && idx < D_169544)
        return FUN_01ec5150(D_169548[idx]);
    return 0;
}

char *MEDIUS_MSGC_SECTION(FUN_01ec5248) FUN_01ec5248(unsigned int i)
{
    char *ret = 0;
    if (D_169548 != 0 && i < D_169544) ret = D_169548[i];
    return ret;
}

char *MEDIUS_MSGC_SECTION(FUN_01ec5280) FUN_01ec5280(int a)
{
    char *p = FUN_01ec5248(a);
    if (FUN_01ec5150(p) == 0) p = 0;
    return p;
}

int MEDIUS_MSGC_SECTION(FUN_01ec52b8) FUN_01ec52b8(int a)
{
    if (a == 0) return 0;
    if (a == -0x54) return 0;
    return a != -0x6C;
}

int MEDIUS_MSGC_SECTION(FUN_01ec52e0) FUN_01ec52e0(int a)
{
    char key[0x40];
    KM_GetLocalPublicKey(0, key);
    return FUN_01ec5618(a, 0x12, 0xFFFF, key, 0x40, 0xC0);
}

int MEDIUS_MSGC_SECTION(FUN_01ec5328) FUN_01ec5328(int *s)
{
    unsigned char key[0x40];
    unsigned char sig[0x40];
    unsigned char out[0x40];
    unsigned char *buf = 0;
    unsigned char *p;
    unsigned int total;
    unsigned char *data;
    int dlen;
    int ret;
    int res;
    int status = 0;
    unsigned char *kp;
    data = (unsigned char *)s[0x38 / 4];
    dlen = s[0x3C / 4];
    if ((unsigned int)s[1] >= 2) return 2;
    {
        total = (unsigned int)FUN_01ec54e0((char *)dlen);
        ret = rt_memory_allocate_init_zero(&buf, total);
        if (ret != 0) return ret;
        {
            p = buf;
            rt_msg_set_u4byte(p, s[7]);
            p += 4;
            rt_msg_set_u4byte(p, GetSoftwareID());
            p += 4;
            if (FUN_01ec78c8(s[0]) != 0) {
                if (gCryptInterfacePtr != 0) gCryptInterfacePtr->fn78(key, sig);
                kp = sig;
                res = gCryptInterfacePtr->fn48(s[0] & 0x7FFFFFFF, 0xFFFF, key, kp, out);
                if (res != 0) status = 0xCB30;
                memcpy(p, out, 0x40);
            } else {
                memset(p, 0, 0x40);
            }
            p += 0x40;
            if (data != 0 && dlen != 0) memcpy(p, data, dlen);
            if (status == 0) {
                status = FUN_01ec5618(s[0x9C / 4], s[1] != 0 ? 0x15 : 0, 0xFFFF, buf, total, 0xC0);
            }
            if (buf != 0) rt_memory_free(&buf);
            return status;
        }
    }
}

char *MEDIUS_MSGC_SECTION(FUN_01ec54e0) FUN_01ec54e0(char *a)
{
    return a + 0x48;
}

int MEDIUS_MSGC_SECTION(rt_msg_client_calc_connect_aux_udp_msg_size) rt_msg_client_calc_connect_aux_udp_msg_size(void)
{
    return 0x20;
}

int MEDIUS_MSGC_SECTION(FUN_01ec54f8) FUN_01ec54f8(void *pa, void *pb)
{
    char *a = pa;
    char *b = pb;
    unsigned char *p = (unsigned char *)mediusUdpMgr + 0x108;
    unsigned char *msg;
    int ret;
    if (*(int *)a != *(int *)(b + 8)) return 2;
    if (rt_msg_client_calc_connect_aux_udp_msg_size() != 0x20) return 0xCB20;
    memset(msg = p, 0, 0x20);
    rt_msg_set_u4byte(p, *(int *)(a + 0x1C));
    p += 4;
    rt_msg_set_u4byte(p, GetSoftwareID());
    p += 4;
    rt_comm_linkaddress_toext(p, *(RT_LINKADDRESS *)(a + 0x10));
    p += 0x10;
    rt_msg_set_u2byte(p, *(unsigned short *)(a + 0x18));
    p += 2;
    rt_msg_set_u2byte(p, *(unsigned short *)(a + 0x64));
    p += 2;
    rt_msg_set_u4byte(p, *(unsigned short *)(a + 0x68));
    ret = FUN_01ec5618((int)b, 0x16, 0xFFFF, msg, 0x20, 0xC0);
    if (ret != 0) return ret;
    rt_time_start(a + 0x8C);
    return 0;
}

int MEDIUS_MSGC_SECTION(FUN_01ec5618) FUN_01ec5618(int a, int b, int c, void *d, int e, int f)
{
    char *p;
    int ack;
    int merge;
    int *st;
    if (d == 0 && e != 0) return 2;
    if ((unsigned int)e > 0x200) return 2;
    p = (char *)(a + 0x84);
    ack = (f >> 7) & 1;
    if (*(int *)(p + 0x10) == 0) goto m1;
    if (((unsigned int)(b - 2) < 2 || b == 0x32 || b == 0x33) && *(int *)p == b &&
        *(int *)(p + 4) == c && (unsigned int)(*(int *)(p + 0xC) + e) < 0x201) merge = 1;
    else merge = 0;
test:
    if (merge == 0) {
        int r = FUN_01ec7368((char *)a);
        if (r != 0) return r;
    }
    *(int *)(p + 8) = f;
    *(int *)p = b;
    *(int *)(p + 4) = c;
    memcpy(p + 0x14 + *(int *)(p + 0xC), d, e);
    *(int *)(p + 0xC) += e;
    *(int *)(p + 0x10) += 1;
    if (!((unsigned int)(b - 2) < 2 || b == 0x32 || b == 0x33)) FUN_01ec7368((char *)a);
    if (ack != 0) {
        st = (int *)a;
        if (st[0x44 / 4] == 0) goto setc;
        if (st[0x48 / 4] == 0xFFFF) st[0x48 / 4] = c;
        else if (st[0x48 / 4] != c && c != 0xFFFF) st[0x48 / 4] = 0xFFFE;
    set44:
        st[0x44 / 4] = 1;
    }
    return 0;
setc:
    st[0x48 / 4] = c;
    goto set44;
m1:
    merge = 1;
    goto test;
}

int MEDIUS_MSGC_SECTION(FUN_01ec57d8) FUN_01ec57d8(char *p, unsigned int n)
{
    unsigned int avail = 0;
    char *q = p + 0x6C;
    rt_circ_buf_get_avail_nowrap(q, &avail);
    if (avail < n) {
        { int r = FUN_01ec7018(p); if (r != 0) return r; }
        { int r = rt_circ_buf_normalize_with_buf(q, 1, D_16954C); if (r != 0) return r; }
        rt_circ_buf_get_avail_nowrap(q, &avail);
        if (avail < n) return 0xCB2C;
    }
    return 0;
}

int MEDIUS_MSGC_SECTION(FUN_01ec5888) FUN_01ec5888(char *c, char *q)
{
    RT_MSGC_HDR h;
    unsigned int used = 0;
    unsigned char *ptr = 0;
    int wrapped;
    int ret;
    char *buf;
    unsigned int state;
    unsigned int n;
    if (*(int *)c != *(int *)(q + 8)) return 2;
    {
        buf = q + 0x54;
        rt_circ_buf_is_wrapped(buf, &wrapped);
        if (wrapped != 0) {
            ret = rt_circ_buf_normalize_with_buf(buf, 1, D_16954C);
            if (ret != 0) return ret;
        }
        rt_circ_buf_get_used_nowrap(buf, &used);
        if (used >= 3) {
            state = *(unsigned int *)(c + 8);
            do {
                ret = rt_circ_buf_get_start_used_ptr(buf, &ptr);
                if (ret != 0) return ret;
                h.type = *ptr;
                rt_msg_get_u2byte(ptr + 1, &h.len);
                n = h.len + 3;
                if (h.len != 0 && (h.type & 0xFFFFFF80)) n = h.len + 7;
                if (used < n) break;
                ptr += 3;
                ret = FUN_01ec5a10(c, q, h.type, ptr, h.len);
                if (ret != 0) return ret;
                ret = rt_circ_buf_free(buf, n);
                if (ret != 0) return ret;
                rt_circ_buf_get_used_nowrap(buf, &used);
                if (used < 3) break;
            } while (state == *(unsigned int *)(c + 8));
        }
    }
    return 0;
}

extern int D_16955C;
typedef int (*RT_MSGC_HANDLER)(char *c, int type, unsigned char *data, unsigned int len);
int FUN_01ec6150(char *s, int x, char *p, unsigned int len);
int FUN_01ec5d90();
int FUN_01ec61f0();
int FUN_01ec64c8(char *s, int a, unsigned char *p, int len);
int FUN_01ec6650(char *self, int unused, char *addr, unsigned int len);
int FUN_01ec6008();
int FUN_01ec6588(int *s, int cmd, char *p, int len);
int FUN_01ec6728(char *a, int b, unsigned char *c, int d);
int FUN_01ec6770();
int FUN_01ec6f00(int a, int b, char *p, unsigned len);
int FUN_01ec6498(int a, int b, int c, int d);
int FUN_01ec8290();
int FUN_01ec8930();
int FUN_01ec7e20();
int FUN_01ec8aa8();
int FUN_01ec8ba8();
int FUN_01ec7dc0(int a, int b, char *p);
int FUN_01ec85b8();
int FUN_01ec63c0();

int MEDIUS_MSGC_SECTION(FUN_01ec5a10) FUN_01ec5a10(char *c, char *q, int type, unsigned char *data, unsigned int len)
{
    unsigned int key = 0;
    int enc = (type >> 7) & 1;
    RT_MSGC_HANDLER fn;
    int ret = 0;

    type &= 0x7F;

    if (*(int *)c != *(int *)(q + 8)) return 2;
    if (enc && len != 0) {
        int r;
        rt_msg_get_u4byte(data, &key);
        data += 4;
        if (*(int *)(q + 0xC) != 1) return 0xCB30;
        if (key == 0) return 0xCB31;
        if (type == 3 || type == 0x33 || type == 0x1B) {
            unsigned int port = 0;
            rt_msg_get_u2byte(data, (unsigned short *)&port);
            port = 0xFFFF;
            if (D_16955C != 0 || *(int *)(c + 4) != 1 || (type != 3 && type != 0x33))
                r = gCryptInterfacePtr->fn40(*(int *)c & 0x7FFFFFFF, port, key, data + 2, len - 2);
            else
                r = 0;
        } else {
            if (D_16955C != 0 || *(int *)(c + 4) != 1 || (type != 2 && type != 4 && type != 0x32 && type != 0x34))
                r = gCryptInterfacePtr->fn40(*(int *)c & 0x7FFFFFFF, 0xFFFF, key, data, len);
            else
                r = 0;
        }
        if (r != 0) return 0xC544;
    }
    fn = 0;
    switch (type) {
    case 26:
        fn = (RT_MSGC_HANDLER)FUN_01ec6150;
        break;
    case 44:
        break;
    case 5:
        (*(int *)(q + 0x3C))--;
        break;
    case 6:
    case 7:
        fn = (RT_MSGC_HANDLER)FUN_01ec5d90;
        break;
    case 8:
    case 9:
        fn = (RT_MSGC_HANDLER)FUN_01ec61f0;
        break;
    case 17:
        fn = (RT_MSGC_HANDLER)FUN_01ec64c8;
        break;
    case 20:
        gCryptInterfacePtr->fn24(*(int *)c & 0x7FFFFFFF, *(int *)c, data);
        break;
    case 24:
        fn = (RT_MSGC_HANDLER)FUN_01ec6650;
        break;
    case 25:
        if (*(int *)(c + 8) == 6) fn = (RT_MSGC_HANDLER)FUN_01ec6008;
        break;
    case 19:
    case 27:
        fn = (RT_MSGC_HANDLER)FUN_01ec6588;
        break;
    case 28:
        fn = (RT_MSGC_HANDLER)FUN_01ec6728;
        break;
    case 29:
        ret = FUN_01ec6770(q, type, data, len);
        break;
    case 30:
        fn = (RT_MSGC_HANDLER)FUN_01ec6f00;
        break;
    case 31:
        ret = FUN_01ec6498((int)q, type, (int)data, len);
        break;
    case 34:
        fn = (RT_MSGC_HANDLER)FUN_01ec8290;
        break;
    case 37:
        fn = (RT_MSGC_HANDLER)FUN_01ec8930;
        break;
    case 38:
        fn = (RT_MSGC_HANDLER)FUN_01ec7e20;
        break;
    case 40:
        fn = (RT_MSGC_HANDLER)FUN_01ec8aa8;
        break;
    case 42:
        fn = (RT_MSGC_HANDLER)FUN_01ec8ba8;
        break;
    case 46:
        fn = (RT_MSGC_HANDLER)FUN_01ec7dc0;
        break;
    case 48:
        fn = (RT_MSGC_HANDLER)FUN_01ec85b8;
        break;
    default:
        ret = 4;
        break;

    case 2:
    case 3:
    case 4:
    case 10:
    case 50:
    case 51:
    case 52:
        if (*(int *)(c + 8) == 8) fn = (RT_MSGC_HANDLER)FUN_01ec63c0;
        break;
    }
    if (fn != 0) ret = fn(c, type, data, len);
    return ret;
}

int MEDIUS_MSGC_SECTION(FUN_01ec5d90) FUN_01ec5d90(char *self, int cmd, unsigned char *p, unsigned int len)
{
    unsigned short x;
    unsigned short v;
    unsigned char msg[2];
    unsigned int w;
    int k;
    int mode = 0;
    int id;

    if (cmd == 7) {
        int r;
        unsigned char b0, b1;
        unsigned int lim1 = 1;
        unsigned int lim3 = 3;
        if (!(lim1 < len)) return 0xCB20;
        rt_msg_get_u2byte(p, &v);
        p += 2;
        msg[0] = self[0x40];
        msg[1] = self[0x41];
        self[0x6C] = msg[0];
        *(int *)(self + 0x64) = v;
        self[0x6D] = msg[1];
        if (msg[1] & 4) rt_timebase_start();
        r = FUN_01ec5618(*(int *)(self + 0x9C), 0x21, 0xFFFF, msg, 2, 0xC0);
        if (r != 0) return r;
        if (!(lim3 < len)) return 0xCB20;
        rt_msg_get_u4byte(p, &w);
        p += 4;
        *(int *)(self + 0x68) = w;
        k = 6;
    } else if (cmd == 6) {
        if (len == 0) return 0xCB20;
        unsigned int t = p[0];
        k = 1;
        p++;
        switch (t) {
        case 0: mode = 2; break;
        case 1: mode = 4; break;
        case 2: mode = 5; break;
        case 3: mode = 6; break;
        case 4: mode = 7; break;
        case 5: mode = 8; break;
        case 6: mode = 9; break;
        default: return 0xCB20;
        }
    } else {
        return 0xCB20;
    }
    if (!(k + 1 < len)) return 0xCB20;
    rt_msg_get_u2byte(p, &x);
    p += 2;
    if (len < k + 0x12) return 0xCB20;
    rt_comm_linkaddress_toint(self + 0x80, p);
    if (cmd == 7) {
        *(int *)(self + 0x78) = x;
        if (*(unsigned char *)(self + 0x6C) == 0) {
            *(int *)(self + 0x64) = 0;
            *(int *)(self + 0x78) = 1;
        }
        if (gCryptInterfacePtr != 0)
            gCryptInterfacePtr->fn58(*(int *)self & 0x7FFFFFFF, *(int *)(self + 0x64));
        if (*(int *)(self + 4) == 0) {
            *(int *)(self + 8) = cmd;
        } else if (*(int *)(self + 4) == 1) {
            *(int *)(self + 8) = 5;
        } else {
            return 4;
        }
        return 0;
    } else {
        int (*cb)(int, int, int, int, int);
        *(int *)(self + 8) = 0xB;
        cb = *(void **)(self + 0xA4);
        if (cb != 0) {
            id = *(int *)self;
            cb(*(int *)(self + 0xA0), 0, 0, x, mode);
            if (FUN_01ec51f8(id) == 0) return 0xCB23;
        }
        return 0xCB24;
    }
}

int MEDIUS_MSGC_SECTION(FUN_01ec6008) FUN_01ec6008(char *a, int b, unsigned char *p, unsigned int len)
{
    unsigned short s;
    unsigned int w;
    unsigned int lim3 = 3;
    unsigned int lim19 = 0x19;
    if (*(int *)(a + 8) != 6) return 0xCB20;
    if (*(int *)(a + 4) != 1) return 0xCB20;
    if (len == 0) return 0xCB20;
    if (!(*(unsigned int *)(a + 4) < len)) return 0xCB20;
    rt_msg_get_u2byte(p, &s);
    p += 2;
    if (s != *(int *)(a + 0x64)) return 0xCB20;
    if (!(lim3 < len)) return 0xCB20;
    rt_msg_get_u4byte(p, &w);
    p += 4;
    if (w != *(unsigned int *)(a + 0x68)) return 0xCB20;
    {
    unsigned int seven = 7;
    if (!(seven < len)) return 0xCB20;
    rt_msg_get_u2byte(p, &s);
    p += 2;
    if (len < 0x18) return 0xCB20;
    rt_comm_linkaddress_toint(a + 0x80, p);
    p += 0x10;
    if (!(lim19 < len)) return 0xCB20;
    rt_msg_get_u2byte(p, &s);
    *(int *)(a + 0x88) = s;
    {
        int r = FUN_01ec5618(*(int *)(a + 0x9C), 0x17, 0xFFFF, 0, 0, 0xC0);
        if (r != 0) return r;
    }
    *(int *)(a + 8) = seven;
    }
    return 0;
}

int MEDIUS_MSGC_SECTION(FUN_01ec6150) FUN_01ec6150(char *s, int x, char *p, unsigned int len)
{
    int ret = 0xCB20;
    unsigned int one = 1;
    if (one < len) {
        unsigned short v;
        int (*fn)(int, int, int, int, int);
        int id;
        rt_msg_get_u2byte((unsigned char *)p, &v);
        *(int *)(s + 0x78) = v;
        if (*(unsigned char *)(s + 0x6C) == 0) *(int *)(s + 0x78) = one;
        *(int *)(s + 8) = 8;
        fn = *(void **)(s + 0xA4);
        if (fn == 0) goto zero;
        id = *(int *)s;
        fn(*(int *)(s + 0xA0), 1, *(int *)(s + 0x64), *(int *)(s + 0x78), 0);
        if (FUN_01ec51f8(id) == 0) {
            ret = 0xCB23;
            goto end;
        }
zero:
        ret = 0;
    }
end:
    return ret;
}

int MEDIUS_MSGC_SECTION(FUN_01ec61f0) FUN_01ec61f0(char *self, int cmd, char *p, unsigned int len)
{
    int enc = 0;
    unsigned int one = 1;
    if (cmd == 8) {
        enc = 1;
    } else if (cmd != 9) {
        return 2;
    }
    if (one < len) {
        char addr[16];
        char key[0x40];
        unsigned short tmp;
        unsigned int junk;
        int v;
        char *q = p + 2;
        int id;

        rt_msg_get_u2byte((unsigned char *)p, &tmp);
        v = tmp;
        rt_msg_get_u4byte((unsigned char *)q, &junk);
        q = p + 6;
        if (enc != 0) {
            unsigned int n = len - 6; if (n != 0x50) return 0xCB20;
        } else {
            unsigned int n = len - 6; if (n != 0x10) return 0xCB20;
        }
        rt_comm_linkaddress_toint(addr, q);
        q += 0x10;
        if (enc) {
            char *k;
            k = key;
            memcpy(k, q, 0x40);
            if (gCryptInterfacePtr != 0)
                gCryptInterfacePtr->fn18(*(int *)self & 0x7FFFFFFF, v, (int)k);
        } else {
            if (gCryptInterfacePtr != 0)
                gCryptInterfacePtr->fn50(*(int *)self & 0x7FFFFFFF, v);
            {
                int (*cb)(int, int, int, int, int, int, int, int, int) = *(void **)(self + 0xB8);
                if (cb != 0) {
                    id = *(int *)self;
                    cb(*(int *)(self + 0xA0), v, 0, 0, 0, 0, 0, 0, 0xF);
                    if (FUN_01ec51f8(id) == 0) return 0xCB23;
                }
            }
        }
        {
            int (*cb)(int, int, long long, int) = *(void **)(self + 0xAC);
            if (cb != 0) {
                long long a = *(long long *)addr;
                id = *(int *)self;
                cb(*(int *)(self + 0xA0), v, a, enc);
                if (FUN_01ec51f8(id) == 0) return 0xCB23;
            }
        }
        return 0;
    }
    return 0xCB20;
}

int MEDIUS_MSGC_SECTION(FUN_01ec63c0) FUN_01ec63c0(char *s, int type, char *p, unsigned int len)
{
    int ret;
    unsigned int off = 0;
    char *d = p;
    if ((unsigned int)(type - 2) < 3 || type == 0x32 || type == 0x33 || type == 0x34 || type == 0xA) {
        int x = 0xFFFF;
        int (*fn)(int, int, char *, unsigned int);
        if (type != 0xA) {
            unsigned short v;
            unsigned int one = 1;
            ret = 0xCB20;
            if (one >= len) goto end;
            rt_msg_get_u2byte((unsigned char *)p, &v);
            x = v;
            d = p + 2;
            off = 2;
        }
        fn = *(void **)(s + 0xA8);
        if (fn == 0) goto zero;
        {
            int id = *(int *)s;
            fn(*(int *)(s + 0xA0), x, d, len - off);
            if (FUN_01ec51f8(id) == 0) {
                ret = 0xCB23;
                goto end;
            }
        }
zero:
        ret = 0;
    } else {
        ret = 2;
    }
end:
    return ret;
}

int MEDIUS_MSGC_SECTION(FUN_01ec6498) FUN_01ec6498(int a, int b, int c, int d)
{
    FUN_01ec7920(a, c, d, b);
    return 0;
}

int MEDIUS_MSGC_SECTION(FUN_01ec64c8) FUN_01ec64c8(char *s, int a, unsigned char *p, int len)
{
    int ret = 0xCB20;
    if (len != 0) {
        int k;
        int (*fn)(int, int);
        switch (p[0]) {
        case 0: k = 0; break;
        case 1: k = 1; break;
        case 2: k = 2; break;
        case 3: k = 3; break;
        case 5: k = 5; break;
        case 6: k = 6; break;
        case 7: k = 7; break;
        default: ret = 0xCB20; goto end;
        }
        fn = *(void **)(s + 0xB0);
        if (fn == 0) goto zero;
        {
            int id = *(int *)s;
            fn(*(int *)(s + 0xA0), k);
            if (FUN_01ec51f8(id) == 0) {
                ret = 0xCB23;
                goto end;
            }
        }
zero:
        ret = 0;
    }
end:
    return ret;
}

int MEDIUS_MSGC_SECTION(FUN_01ec6588) FUN_01ec6588(int *s, int cmd, char *p, int len)
{
    unsigned short v;
    unsigned int x = 0xFFFF;
    int ret;
    if (cmd == 0x1B) {
        rt_msg_get_u2byte((unsigned char *)p, &v);
        x = v;
        p += 2;
        len -= 2;
    }
    if (len != 0x40) return 2;
    gCryptInterfacePtr->fn2C(s[0] & 0x7FFFFFFF, x, p);
    if (s[2] == 3) {
        ret = FUN_01ec5328(s);
        if (ret != 0) return ret;
        s[2] = 4;
    }
    return 0;
}

int MEDIUS_MSGC_SECTION(FUN_01ec6650) FUN_01ec6650(char *self, int unused, char *addr, unsigned int len)
{
    unsigned short port;
    int mode = *(int *)(self + 4);
    char *q;
    int r;
    if (mode != 1) return 0xCB20;
    q = *(char **)(self + 0x98);
    if (q == 0) return 3;
    if (len < 0x10) return 0xCB20;
    rt_comm_linkaddress_toint(q + 0x10, addr);
    {
        unsigned int lim = 0x11;
        unsigned char *src = (unsigned char *)(addr + 0x10);
        if (len <= lim) return 0xCB20;
        rt_msg_get_u2byte(src, &port);
    }
    *(unsigned int *)(q + 0x18) = port;
    if (port == 0) return 0xCB20;
    *(int *)(q + 4) = mode;
    r = FUN_01ec54f8(self, q);
    if (r != 0) return r;
    *(int *)(self + 8) = 6;
    return 0;
}

int MEDIUS_MSGC_SECTION(FUN_01ec6728) FUN_01ec6728(char *a, int b, unsigned char *c, int d)
{
    int (*fn)(int, int, int, int, int, int, unsigned char *) = *(void **)(a + 0xB4);
    if (fn != 0) {
        fn(*(int *)(a + 0xA0), c[0], c[1], c[2], c[3], d - 4, c += 4);
    }
    return 0;
}


typedef unsigned char RT_U1BYTE;
typedef unsigned short RT_U2BYTE;
typedef unsigned int RT_U4BYTE;
typedef char RT_1BYTE;
typedef int RT_4BYTE;
typedef unsigned char RT_BOOLEAN;
typedef unsigned int RT_BOOL;
typedef unsigned int RT_MSG_CLIENT_ID_CONNECTION;
typedef unsigned int RT_MSG_CLIENT_ID_CLIENT;
typedef unsigned int RT_MSG_CLIENT_TRANSPORT_FLAGS;
typedef unsigned int RT_MSG_CLIENT_QOS_FLAGS;
typedef unsigned int RT_MSG_CLIENT_PORT;
typedef unsigned int RT_MSG_CLIENT_ID_WORLD;
typedef void *RT_COMM_CHANNEL_ID;

typedef void (*RT_MSG_CLIENT_CONNECT_CALLBACK)();
typedef void (*RT_MSG_CLIENT_MSG_CALLBACK)();
typedef void (*RT_MSG_CLIENT_CLIENT_EVENT_CALLBACK)();
typedef void (*RT_MSG_CLIENT_FDISCONNECT_CALLBACK)();
typedef void (*RT_MSG_CLIENT_SYSTEM_MESSAGE_CALLBACK)();
typedef void (*RT_MSG_CLIENT_TOKEN_EVENT_CALLBACK)();
typedef void (*RT_MSG_CLIENT_METRICS_EVENT_CALLBACK)();

typedef struct { // 0x8
    /* 0x0 */ RT_U4BYTE Secs;
    /* 0x4 */ RT_U4BYTE USecs;
} RT_TIME_STAMP;

typedef struct { // 0x18
    /* 0x00 */ RT_U4BYTE nStartPos;
    /* 0x04 */ RT_U4BYTE nEndPos;
    /* 0x08 */ RT_U4BYTE nSize;
    /* 0x0c */ RT_U4BYTE nUsed;
    /* 0x10 */ RT_U1BYTE *pBuf;
    /* 0x14 */ RT_U1BYTE *pScratchBuf;
} RT_CIRC_BUF;

typedef struct { // 0x8
    /* 0x0 */ void *pAlloc;
    /* 0x4 */ void *pUse;
} RT_MEMORY_ALIGNED;

typedef enum {
    RT_MSG_CLIENT_CONNECT_TCP = 0,
    RT_MSG_CLIENT_DISCONNECT = 1,
    RT_MSG_CLIENT_APP_BROADCAST = 2,
    RT_MSG_CLIENT_APP_SINGLE = 3,
    RT_MSG_CLIENT_APP_LIST = 4,
    RT_MSG_CLIENT_ECHO = 5,
    RT_MSG_SERVER_CONNECT_REJECT = 6,
    RT_MSG_SERVER_CONNECT_ACCEPT_TCP = 7,
    RT_MSG_SERVER_CONNECT_NOTIFY = 8,
    RT_MSG_SERVER_DISCONNECT_NOTIFY = 9,
    RT_MSG_SERVER_APP = 10,
    RT_MSG_CLIENT_APP_TOSERVER = 11,
    RT_MSG_UDP_APP = 12,
    RT_MSG_CLIENT_SET_RECV_FLAG = 13,
    RT_MSG_CLIENT_SET_AGG_TIME = 14,
    RT_MSG_CLIENT_FLUSH_ALL = 15,
    RT_MSG_CLIENT_FLUSH_SINGLE = 16,
    RT_MSG_SERVER_FORCED_DISCONNECT = 17,
    RT_MSG_CLIENT_CRYPTKEY_PUBLIC = 18,
    RT_MSG_SERVER_CRYPTKEY_PEER = 19,
    RT_MSG_SERVER_CRYPTKEY_GAME = 20,
    RT_MSG_CLIENT_CONNECT_TCP_AUX_UDP = 21,
    RT_MSG_CLIENT_CONNECT_AUX_UDP = 22,
    RT_MSG_CLIENT_CONNECT_READY_AUX_UDP = 23,
    RT_MSG_SERVER_INFO_AUX_UDP = 24,
    RT_MSG_SERVER_CONNECT_ACCEPT_AUX_UDP = 25,
    RT_MSG_SERVER_CONNECT_COMPLETE = 26,
    RT_MSG_CLIENT_CRYPTKEY_PEER = 27,
    RT_MSG_SERVER_SYSTEM_MESSAGE = 28,
    RT_MSG_SERVER_CHEAT_QUERY = 29,
    RT_MSG_SERVER_MEMORY_POKE = 30,
    RT_MSG_SERVER_ECHO = 31,
    RT_MSG_CLIENT_DISCONNECT_WITH_REASON = 32,
    RT_MSG_CLIENT_CONNECT_READY_TCP = 33,
    RT_MSG_SERVER_CONNECT_REQUIRE = 34,
    RT_MSG_CLIENT_CONNECT_READY_REQUIRE = 35,
    RT_MSG_CLIENT_HELLO = 36,
    RT_MSG_SERVER_HELLO = 37,
    RT_MSG_SERVER_STARTUP_INFO_NOTIFY = 38,
    RT_MSG_CLIENT_PEER_QUERY = 39,
    RT_MSG_SERVER_PEER_QUERY_NOTIFY = 40,
    RT_MSG_CLIENT_PEER_QUERY_LIST = 41,
    RT_MSG_SERVER_PEER_QUERY_LIST_NOTIFY = 42,
    RT_MSG_CLIENT_WALLCLOCK_QUERY = 43,
    RT_MSG_SERVER_WALLCLOCK_QUERY_NOTIFY = 44,
    RT_MSG_CLIENT_TIMEBASE_QUERY = 45,
    RT_MSG_SERVER_TIMEBASE_QUERY_NOTIFY = 46,
    RT_MSG_CLIENT_TOKEN_MESSAGE = 47,
    RT_MSG_SERVER_TOKEN_MESSAGE = 48,
    RT_MSG_CLIENT_SYSTEM_MESSAGE = 49,
    RT_MSG_CLIENT_APP_BROADCAST_QOS = 50,
    RT_MSG_CLIENT_APP_SINGLE_QOS = 51,
    RT_MSG_CLIENT_APP_LIST_QOS = 52,
    RT_MSG_CLIENT_MAX_MSGLEN = 53,
    RT_MSG_SERVER_MAX_MSGLEN = 54
} RT_MSG_TYPE;

typedef enum {
    RT_MSG_CHEAT_QUERY_RAW_MEMORY = 0,
    RT_MSG_CHEAT_QUERY_SHA1_HASH = 1,
    RT_MSG_CHEAT_QUERY_MD5_HASH = 2,
    RT_MSG_CHEAT_QUERY_ACTIVE_THREAD_CNT = 3,
    RT_MSG_CHEAT_QUERY_REMENANT_THREAD_CNT = 4,
    RT_MSG_CHEAT_QUERY_SALTY_SHA1_HASH = 5,
    RT_MSG_CHEAT_QUERY_SALTY_MD5_HASH = 6,
    RT_MSG_CHEAT_QUERY_4BYTE_POKE_ADDRESS = 8,
    RT_MSG_CHEAT_QUERY_NO_OP_FUNC_ADDRESS = 9,
    RT_MSG_CHEAT_QUERY_INTERRUPT_CNT = 10,
    RT_MSG_CHEAT_QUERY_THREAD_INFO = 11,
    RT_MSG_CHEAT_QUERY_STRING_EXIST = 12,
    RT_MSG_CHEAT_QUERY_IOP_RAW_MEMORY = 13,
    RT_MSG_CHEAT_QUERY_IOP_SHA1_HASH = 14,
    RT_MSG_CHEAT_QUERY_IOP_MD5_HASH = 15,
    RT_MSG_CHEAT_QUERY_IOP_SALTY_SHA1_HASH = 16,
    RT_MSG_CHEAT_QUERY_IOP_SALTY_MD5_HASH = 17,
    RT_MSG_CHEAT_QUERY_IOP_MOD_RAW = 18,
    RT_MSG_CHEAT_QUERY_IOP_MOD_SHA1 = 19,
    RT_MSG_CHEAT_QUERY_IOP_MOD_MD5 = 20,
    RT_MSG_CHEAT_QUERY_IOP_MOD_SALTY_SHA1 = 21,
    RT_MSG_CHEAT_QUERY_IOP_MOD_SALTY_MD5 = 22,
    RT_MSG_CHEAT_QUERY_IOP_MOD_CNT = 23,
    RT_MSG_CHEAT_QUERY_IOP_MOD_TEXT_ADDR = 24,
    RT_MSG_CHEAT_QUERY_IOP_MOD_TEXT_SIZE = 25,
    RT_MSG_CHEAT_QUERY_IOP_THREAD_CNT = 26,
    RT_MSG_CHEAT_QUERY_IOP_MEM_FREE = 27,
    RT_MSG_CHEAT_QUERY_IOP_MEM_USED = 28
} RT_MSG_SERVER_CHEAT_QUERY_TYPE;

typedef enum {
    RT_MSG_CLIENT_CHANNEL_TYPE_TCP = 0,
    RT_MSG_CLIENT_CHANNEL_TYPE_UDP = 1,
    MAX_RT_MSG_CLIENT_CHANNEL_TYPE = 2
} RT_MSG_CLIENT_CHANNEL_TYPE;

typedef enum {
    MODE_UNKNOWN = 0,
    MODE_SECURED = 1,
    MODE_UNSECURED = 2
} SECURITY_MODE;

typedef enum {
    RT_MSG_CLIENT_CONNECT_TYPE_TCP = 0,
    RT_MSG_CLIENT_CONNECT_TYPE_TCP_AUX_UDP = 1,
    MAX_RT_MSG_CLIENT_CONNECT_TYPE = 2
} RT_MSG_CLIENT_CONNECT_TYPE;

typedef enum {
    RT_MSG_CLIENT_STATE_UNSTABLE = 0,
    RT_MSG_CLIENT_STATE_AVAIL = 1,
    RT_MSG_CLIENT_STATE_WAIT_COMM_CONNECT = 2,
    RT_MSG_CLIENT_STATE_WAIT_CRYPTOKEY = 3,
    RT_MSG_CLIENT_STATE_WAIT_ACCEPT_TCP = 4,
    RT_MSG_CLIENT_STATE_WAIT_AUX_UDP_INFO = 5,
    RT_MSG_CLIENT_STATE_WAIT_AUX_UDP_CONNECT = 6,
    RT_MSG_CLIENT_STATE_WAIT_CONNECT_COMPLETE = 7,
    RT_MSG_CLIENT_STATE_READY = 8,
    RT_MSG_CLIENT_STATE_WAIT_MSG_DISCONNECT = 9,
    RT_MSG_CLIENT_STATE_WAIT_COMM_DISCONNECT = 10,
    RT_MSG_CLIENT_STATE_MSG_CONNECT_FAILED = 11,
    RT_MSG_CLIENT_STATE_WAIT_HELLO = 12,
    MAX_RT_MSG_CLIENT_STATE = 13
} RT_MSG_CLIENT_STATE;

typedef struct { // 0x25c
    /* 0x000 */ RT_MSG_TYPE MsgType;
    /* 0x004 */ RT_MSG_CLIENT_ID_CLIENT TargetID;
    /* 0x008 */ RT_MSG_CLIENT_QOS_FLAGS QoSFlags;
    /* 0x00c */ RT_U4BYTE nMsgLen;
    /* 0x010 */ RT_U4BYTE nAggregated;
    /* 0x014 */ RT_U1BYTE agrBuffer[584];
} RT_MSG_CLIENT_LAST_MSG;

typedef struct { // 0x2e0
    /* 0x000 */ RT_MSG_CLIENT_CHANNEL_TYPE Type;
    /* 0x004 */ RT_BOOL bActive;
    /* 0x008 */ RT_MSG_CLIENT_ID_CONNECTION ConnectionID;
    /* 0x00c */ SECURITY_MODE eSecurityMode;
    /* 0x010 */ RT_LINKADDRESS ServerIP;
    /* 0x018 */ RT_MSG_CLIENT_PORT ServerPort;
    /* 0x01c */ RT_COMM_CHANNEL_ID CommID;
    /* 0x020 */ RT_TIME_STAMP TimeOfLastSend;
    /* 0x028 */ RT_TIME_STAMP TimeOfLastRecv;
    /* 0x030 */ RT_U4BYTE HeartbeatRateMSecs;
    /* 0x034 */ RT_TIME_STAMP TimeOfLastHeartbeatSend;
    /* 0x03c */ RT_4BYTE nEchoesPending;
    /* 0x040 */ RT_U4BYTE SendAggregationTime;
    /* 0x044 */ RT_BOOL bLatencyCriticalMsgInBuf;
    /* 0x048 */ RT_MSG_CLIENT_ID_CLIENT LatencyCriticalClientID;
    /* 0x04c */ RT_U4BYTE SendBufSize;
    /* 0x050 */ RT_U4BYTE RecvBufSize;
    /* 0x054 */ RT_CIRC_BUF CircBufRecv;
    /* 0x06c */ RT_CIRC_BUF CircBufSend;
    /* 0x084 */ RT_MSG_CLIENT_LAST_MSG LastMsgInBuf;
} RT_MSG_CLIENT_CHANNEL_INFO;

typedef struct { // 0x40
    RT_U1BYTE bytes[0x40];
} RSA_KEY;

typedef struct { // 0x58
    /* 0x00 */ RT_MSG_CLIENT_CONNECT_TYPE Type;
    /* 0x04 */ RT_LINKADDRESS IP;
    /* 0x0c */ RT_MSG_CLIENT_PORT Port;
    /* 0x10 */ RT_MSG_CLIENT_ID_WORLD WorldID;
    /* 0x14 */ RT_MSG_CLIENT_PORT UDPPort;
    /* 0x18 */ RSA_KEY *pServerKey;
    /* 0x1c */ RT_U4BYTE HeartbeatRateMSecs;
    /* 0x20 */ RT_U4BYTE ClientSendAggregationTime;
    /* 0x24 */ RT_U4BYTE SendBufSize;
    /* 0x28 */ RT_U4BYTE RecvBufSize;
    /* 0x2c */ RT_U1BYTE *pConnectData;
    /* 0x30 */ RT_U4BYTE nConnectDataSize;
    /* 0x34 */ RT_U1BYTE RecvFlag;
    /* 0x35 */ RT_U1BYTE StartOpt;
    /* 0x38 */ void *nUserCallbackData;
    /* 0x3c */ RT_MSG_CLIENT_CONNECT_CALLBACK pfConnectCallback;
    /* 0x40 */ RT_MSG_CLIENT_CLIENT_EVENT_CALLBACK pfClientEventCallbackFunction;
    /* 0x44 */ RT_MSG_CLIENT_MSG_CALLBACK pfMsgCallbackFunction;
    /* 0x48 */ RT_MSG_CLIENT_FDISCONNECT_CALLBACK pfFDisconnectCallbackFunction;
    /* 0x4c */ RT_MSG_CLIENT_SYSTEM_MESSAGE_CALLBACK pfSystemMessageCallbackFunction;
    /* 0x50 */ RT_MSG_CLIENT_TOKEN_EVENT_CALLBACK pfTokenEventCallbackFunction;
    /* 0x54 */ RT_MSG_CLIENT_METRICS_EVENT_CALLBACK pfMetricsEventCallbackFunction;
} RT_MSG_CLIENT_CONNECTION_OPTIONS;

typedef struct { // 0xc0
    /* 0x00 */ RT_MSG_CLIENT_ID_CONNECTION ConnectionID;
    /* 0x04 */ RT_MSG_CLIENT_CONNECT_TYPE Type;
    /* 0x08 */ RT_MSG_CLIENT_STATE CurState;
    /* 0x0c */ RT_MSG_CLIENT_CONNECTION_OPTIONS Options;
    /* 0x64 */ RT_MSG_CLIENT_ID_CLIENT ClientID;
    /* 0x68 */ RT_U4BYTE OrdinalID;
    /* 0x6c */ RT_U1BYTE RecvFlag;
    /* 0x6d */ RT_U1BYTE StartOpt;
    /* 0x70 */ RT_U4BYTE ServerAcceptedProtocolVersion;
    /* 0x74 */ RT_U4BYTE ServerAccetedEncryptVersion;
    /* 0x78 */ RT_U4BYTE ClientCountAtConnect;
    /* 0x7c */ SECURITY_MODE eSecurityMode;
    /* 0x80 */ RT_LINKADDRESS IP;
    /* 0x88 */ RT_MSG_CLIENT_PORT Port;
    /* 0x8c */ RT_TIME_STAMP TimeOfLastAuxUDPConnectSend;
    /* 0x94 */ RT_MSG_CLIENT_CHANNEL_INFO *apChannels[2];
    /* 0x9c */ RT_MSG_CLIENT_CHANNEL_INFO *pPrimaryChannel;
    /* 0xa0 */ void *nUserCallbackData;
    /* 0xa4 */ RT_MSG_CLIENT_CONNECT_CALLBACK pfConnectCallbackFunction;
    /* 0xa8 */ RT_MSG_CLIENT_MSG_CALLBACK pfMsgCallbackFunction;
    /* 0xac */ RT_MSG_CLIENT_CLIENT_EVENT_CALLBACK pfClientEventCallbackFunction;
    /* 0xb0 */ RT_MSG_CLIENT_FDISCONNECT_CALLBACK pfFDisconnectCallbackFunction;
    /* 0xb4 */ RT_MSG_CLIENT_SYSTEM_MESSAGE_CALLBACK pfSystemMessageCallbackFunction;
    /* 0xb8 */ RT_MSG_CLIENT_TOKEN_EVENT_CALLBACK pfTokenEventCallbackFunction;
    /* 0xbc */ RT_MSG_CLIENT_METRICS_EVENT_CALLBACK pfMetricsEventCallbackFunction;
} RT_MSG_CLIENT_CONNECTION_INFO;

typedef RT_U4BYTE (*KM_ENCRYPT_PTR)(RT_U4BYTE ConnectionID, RT_U4BYTE ClientID, RT_U1BYTE *pBuf, RT_U4BYTE nBytes);
typedef void (*KM_SHA1_PTR)(RT_U4BYTE nAddress, RT_U4BYTE nBytes, RT_U1BYTE *pDigest, int nDigestBytes);
typedef void (*KM_MD5_PTR)(RT_U4BYTE nAddress, RT_U4BYTE nBytes, RT_U1BYTE *pDigest);
typedef void (*KM_SALTED_SHA1_PTR)(RT_U1BYTE *pKey, RT_U4BYTE nKeyBytes, RT_U4BYTE nAddress, RT_U4BYTE nBytes, RT_U1BYTE *pDigest, int nDigestBytes);
typedef void (*KM_SALTED_MD5_PTR)(RT_U1BYTE *pKey, RT_U4BYTE nKeyBytes, RT_U4BYTE nAddress, RT_U4BYTE nBytes, RT_U1BYTE *pDigest);

typedef struct { // 0x7c
    /* 0x00 */ void *GetKeyMaster;
    /* 0x04 */ void *GetKeyChain;
    /* 0x08 */ void *KM_Encrypt2;
    /* 0x0c */ void *KM_Decrypt2;
    /* 0x10 */ void *KM_GetVersionStringPtr;
    /* 0x14 */ void *KM_Create;
    /* 0x18 */ void *KM_SetPublicKey;
    /* 0x1c */ void *KM_GetPublicKey;
    /* 0x20 */ void *KM_SetLocalKeyPair;
    /* 0x24 */ void *KM_SetGameSessionKey;
    /* 0x28 */ void *KM_GetGameSessionKey;
    /* 0x2c */ void *KM_AddSymmetricKey;
    /* 0x30 */ void *KM_GetSymmetricKey;
    /* 0x34 */ void *KM_CompareSymmetricKey;
    /* 0x38 */ void *KM_DeleteSymmetricKey;
    /* 0x3c */ KM_ENCRYPT_PTR KM_Encrypt;
    /* 0x40 */ void *KM_Decrypt;
    /* 0x44 */ void *KM_CopyKeys;
    /* 0x48 */ void *KM_DigiSign;
    /* 0x4c */ void *KM_DigiVerify;
    /* 0x50 */ void *KM_DeleteKeys;
    /* 0x54 */ void *KM_CreateRandomRCKey;
    /* 0x58 */ void *KM_SetLocalClientID;
    /* 0x5c */ void *KM_Destroy;
    /* 0x60 */ void *KM_Cleanup;
    /* 0x64 */ KM_SHA1_PTR KM_SHA1;
    /* 0x68 */ KM_MD5_PTR KM_MD5;
    /* 0x6c */ KM_SALTED_SHA1_PTR KM_Salted_SHA1;
    /* 0x70 */ KM_SALTED_MD5_PTR KM_Salted_MD5;
    /* 0x74 */ void *KM_RSAAdjust;
    /* 0x78 */ void *GetSoftwareKeyPair;
} CRYPT_INTERFACE;

// Matching alias: earlier functions pin gCryptInterfacePtr to RT_MSGC_CRYPT_IF's slot names.
extern CRYPT_INTERFACE *gRecoveredCryptInterface __asm__("gCryptInterfacePtr");
extern int D_169558;
extern void func_01EC8E00(void);
extern int rt_ac_get_total_interrupt_handlers(RT_U4BYTE *n_interrupt_handlers);
extern int rt_ac_get_active_thread_count(RT_U4BYTE *active_threads);
extern int rt_ac_get_remenant_thread_count(RT_U4BYTE *remenant_threads);
extern int rt_ac_get_thread_info(RT_U4BYTE thread_id, RT_U1BYTE *buf, RT_U4BYTE buf_size, RT_U4BYTE *buf_used);
extern int rt_ac_iop_memory_request(RT_U4BYTE addr, RT_U4BYTE size, RT_MEMORY_ALIGNED *pIOPData);
extern int rt_ac_free_iop_data(RT_MEMORY_ALIGNED *pIOPData);
extern int rt_ac_iop_query(RT_1BYTE *pQueryType, RT_1BYTE *pQueryArg, RT_U4BYTE *pQueryResponse);
extern int rt_ac_iop_relocatable_tweak(RT_1BYTE *pBuf, RT_U4BYTE nBytes);

static inline RT_U4BYTE MSG_REPLY_SIZE(RT_U4BYTE size)
{
    RT_U4BYTE count = 499;

    if (size < 499) {
        count = size;
    }
    return count;
}

int MEDIUS_MSGC_SECTION(FUN_01ec6770) FUN_01ec6770(RT_MSG_CLIENT_CHANNEL_INFO *pChannel, RT_MSG_TYPE MsgType, RT_U1BYTE *pMsgData, RT_U4BYTE MsgDataLen)
{
    RT_U1BYTE msg[512];
    RT_MEMORY_ALIGNED align;
    RT_U4BYTE sequence;
    RT_U4BYTE start_address;
    RT_U4BYTE n_bytes;
    RT_U4BYTE count;
    RT_U4BYTE bytes;
    RT_U1BYTE *out;
    RT_U1BYTE *p_msg;
    RT_U4BYTE n_send_bytes;
    RT_U4BYTE offset;
    RT_BOOLEAN b_zero_jumps;
    RT_U4BYTE query;
    RT_U4BYTE i;
    RT_U4BYTE j;
    RT_U4BYTE match_address;

    (void)MsgType;
    b_zero_jumps = 0;
    if (MsgDataLen < 13) {
        return 0;
    }
    query = *pMsgData++;
    MsgDataLen -= 13;
    rt_msg_get_u4byte(pMsgData, &sequence);
    pMsgData += 4;
    rt_msg_get_u4byte(pMsgData, &start_address);
    pMsgData += 4;
    rt_msg_get_u4byte(pMsgData, &n_bytes);
    pMsgData += 4;
    /* Wire layout: 3-byte alignment prefix, 1-byte query type, sequence u4,
       start address u4, then reply payload. */
    p_msg = msg + 3;
    out = msg + 12;
    *(RT_U4BYTE *)out = 16;
    n_send_bytes = 9;
    offset = 0;
    *(RT_U4BYTE *)(p_msg + 1) = sequence;
    p_msg[0] = (RT_U1BYTE)query;
    *(RT_U4BYTE *)(p_msg + 5) = start_address;
    count = 0;
    switch (query) {
    case RT_MSG_CHEAT_QUERY_RAW_MEMORY:
        n_bytes = MSG_REPLY_SIZE(n_bytes);
        *(RT_U4BYTE *)out = n_bytes;
        out += 4;
        memcpy(out, (void *)start_address, n_bytes);
        n_send_bytes += 4 + n_bytes;
        break;
    case RT_MSG_CHEAT_QUERY_SHA1_HASH:
        out += 4;
        gRecoveredCryptInterface->KM_SHA1(start_address, n_bytes, out, 16);
        n_send_bytes += 20;
        break;
    case RT_MSG_CHEAT_QUERY_MD5_HASH:
        out += 4;
        gRecoveredCryptInterface->KM_MD5(start_address, n_bytes, out);
        n_send_bytes += 20;
        break;
    case RT_MSG_CHEAT_QUERY_ACTIVE_THREAD_CNT:
        rt_ac_get_active_thread_count(&count);
        *(RT_U4BYTE *)out = count;
        n_send_bytes += 4;
        break;
    case RT_MSG_CHEAT_QUERY_REMENANT_THREAD_CNT:
        rt_ac_get_remenant_thread_count(&count);
        *(RT_U4BYTE *)out = count;
        n_send_bytes += 4;
        break;
    case RT_MSG_CHEAT_QUERY_SALTY_SHA1_HASH:
        out += 4;
        gRecoveredCryptInterface->KM_Salted_SHA1(pMsgData, MsgDataLen, start_address, n_bytes, out, 16);
        n_send_bytes += 20;
        break;
    case RT_MSG_CHEAT_QUERY_SALTY_MD5_HASH:
        out += 4;
        gRecoveredCryptInterface->KM_Salted_MD5(pMsgData, MsgDataLen, start_address, n_bytes, out);
        n_send_bytes += 20;
        break;
    case 7:
    default:
        *(RT_U4BYTE *)out = 0;
        n_send_bytes += 4;
        break;
    case RT_MSG_CHEAT_QUERY_4BYTE_POKE_ADDRESS:
        *(RT_U4BYTE *)out = 4;
        out += 4;
        *(RT_U4BYTE *)out = (RT_U4BYTE)&D_169558;
        n_send_bytes += 8;
        break;
    case RT_MSG_CHEAT_QUERY_NO_OP_FUNC_ADDRESS:
        *(RT_U4BYTE *)out = 4;
        out += 4;
        *(RT_U4BYTE *)out = (RT_U4BYTE)func_01EC8E00;
        n_send_bytes += 8;
        break;
    case RT_MSG_CHEAT_QUERY_INTERRUPT_CNT:
        rt_ac_get_total_interrupt_handlers(&count);
        *(RT_U4BYTE *)out = count;
        n_send_bytes += 4;
        break;
    case RT_MSG_CHEAT_QUERY_THREAD_INFO:
        rt_ac_get_thread_info(start_address, out + 4, 499, &count);
        *(RT_U4BYTE *)out = count;
        n_send_bytes += 4 + count;
        break;
    case RT_MSG_CHEAT_QUERY_STRING_EXIST:
        *(RT_U4BYTE *)out = 4;
        out += 4;
        match_address = 0;
        for (i = 0, j = 0; i < n_bytes && j < MsgDataLen; i++, j++) {
            RT_U4BYTE place = start_address + i;

            if (*(RT_U1BYTE *)place != pMsgData[j]) {
                j = 0;
                match_address = 0;
            } else if (match_address == 0) {
                match_address = place;
            }
        }
        *(RT_U4BYTE *)out = match_address;
        n_send_bytes += 8;
        break;
    case RT_MSG_CHEAT_QUERY_IOP_RAW_MEMORY:
    copy_iop:
        n_bytes = MSG_REPLY_SIZE(n_bytes);
        rt_msg_set_u4byte(out, n_bytes);
        out += 4;
        rt_ac_iop_memory_request(start_address, n_bytes, &align);
        bytes = (RT_U4BYTE)(unsigned int)align.pUse;
        if (bytes != 0) {
            if (b_zero_jumps) {
                rt_ac_iop_relocatable_tweak((RT_1BYTE *)bytes, n_bytes);
                bytes = (RT_U4BYTE)(unsigned int)align.pUse;
            }
            memcpy(out, (void *)bytes, n_bytes);
            rt_ac_free_iop_data(&align);
        } else {
            memset(out, 0, n_bytes);
        }
        n_send_bytes += 4 + n_bytes;
        break;
    case RT_MSG_CHEAT_QUERY_IOP_SHA1_HASH:
    sha1_iop:
        rt_msg_set_u4byte(out, 16);
        out += 4;
        rt_ac_iop_memory_request(start_address, n_bytes, &align);
        if (align.pUse != 0) {
            if (b_zero_jumps) {
                rt_ac_iop_relocatable_tweak((RT_1BYTE *)align.pUse, n_bytes);
            }
            gRecoveredCryptInterface->KM_SHA1((RT_U4BYTE)(unsigned int)align.pUse, n_bytes, out, 16);
            rt_ac_free_iop_data(&align);
        } else {
            memset(out, 0, 16);
        }
        n_send_bytes += 20;
        break;
    case RT_MSG_CHEAT_QUERY_IOP_MD5_HASH:
    md5_iop:
        rt_msg_set_u4byte(out, 16);
        out += 4;
        rt_ac_iop_memory_request(start_address, n_bytes, &align);
        if (align.pUse != 0) {
            if (b_zero_jumps) {
                rt_ac_iop_relocatable_tweak((RT_1BYTE *)align.pUse, n_bytes);
            }
            gRecoveredCryptInterface->KM_MD5((RT_U4BYTE)(unsigned int)align.pUse, n_bytes, out);
            rt_ac_free_iop_data(&align);
        } else {
            memset(out, 0, 16);
        }
        n_send_bytes += 20;
        break;
    case RT_MSG_CHEAT_QUERY_IOP_SALTY_SHA1_HASH:
    salted_sha1_iop:
        rt_msg_set_u4byte(out, 16);
        out += 4;
        n_send_bytes += 4;
        rt_ac_iop_memory_request(start_address, n_bytes, &align);
        if (align.pUse != 0) {
            if (b_zero_jumps) {
                rt_ac_iop_relocatable_tweak((RT_1BYTE *)align.pUse, n_bytes);
            }
            gRecoveredCryptInterface->KM_Salted_SHA1(pMsgData + offset, MsgDataLen - offset, (RT_U4BYTE)(unsigned int)align.pUse, n_bytes, out, 16);
            rt_ac_free_iop_data(&align);
        } else {
            memset(out, 0, 16);
        }
        n_send_bytes += 16;
        break;
    case RT_MSG_CHEAT_QUERY_IOP_SALTY_MD5_HASH:
    salted_md5_iop:
        rt_msg_set_u4byte(out, 16);
        out += 4;
        n_send_bytes += 4;
        rt_ac_iop_memory_request(start_address, n_bytes, &align);
        if (align.pUse != 0) {
            if (b_zero_jumps) {
                rt_ac_iop_relocatable_tweak((RT_1BYTE *)align.pUse, n_bytes);
            }
            gRecoveredCryptInterface->KM_Salted_MD5(pMsgData + offset, MsgDataLen - offset, (RT_U4BYTE)(unsigned int)align.pUse, n_bytes, out);
            rt_ac_free_iop_data(&align);
        } else {
            memset(out, 0, 16);
        }
        n_send_bytes += 16;
        break;
    case RT_MSG_CHEAT_QUERY_IOP_MOD_RAW:
        rt_ac_iop_query("4", pMsgData, &start_address);
        b_zero_jumps = 1;
        rt_ac_iop_query("5", pMsgData, &n_bytes);
        goto copy_iop;
    case RT_MSG_CHEAT_QUERY_IOP_MOD_SHA1:
        rt_ac_iop_query("4", pMsgData, &start_address);
        b_zero_jumps = 1;
        rt_ac_iop_query("5", pMsgData, &n_bytes);
        goto sha1_iop;
    case RT_MSG_CHEAT_QUERY_IOP_MOD_MD5:
        rt_ac_iop_query("4", pMsgData, &start_address);
        b_zero_jumps = 1;
        rt_ac_iop_query("5", pMsgData, &n_bytes);
        goto md5_iop;
    case RT_MSG_CHEAT_QUERY_IOP_MOD_SALTY_SHA1:
        rt_ac_iop_query("4", pMsgData, &start_address);
        rt_ac_iop_query("5", pMsgData, &n_bytes);
        while (pMsgData[offset] != 0) {
            offset++;
            if (offset >= MsgDataLen) {
                memset(out, 0, 16);
                n_send_bytes += 16;
                break;
            }
        }
        offset++;
        b_zero_jumps = 1;
        goto salted_sha1_iop;
    case RT_MSG_CHEAT_QUERY_IOP_MOD_SALTY_MD5:
        rt_ac_iop_query("4", pMsgData, &start_address);
        rt_ac_iop_query("5", pMsgData, &n_bytes);
        while (pMsgData[offset] != 0) {
            offset++;
            if (offset >= MsgDataLen) {
                memset(out, 0, 16);
                n_send_bytes += 16;
                break;
            }
        }
        offset++;
        b_zero_jumps = 1;
        goto salted_md5_iop;
    case RT_MSG_CHEAT_QUERY_IOP_MOD_CNT:
        rt_ac_iop_query("3", 0, &count);
        rt_msg_set_u4byte(out, count);
        n_send_bytes += 4;
        break;
    case RT_MSG_CHEAT_QUERY_IOP_MOD_TEXT_ADDR:
        rt_ac_iop_query("4", pMsgData, &count);
        rt_msg_set_u4byte(out, count);
        n_send_bytes += 4;
        break;
    case RT_MSG_CHEAT_QUERY_IOP_MOD_TEXT_SIZE:
        rt_ac_iop_query("5", pMsgData, &count);
        rt_msg_set_u4byte(out, count);
        n_send_bytes += 4;
        break;
    case RT_MSG_CHEAT_QUERY_IOP_THREAD_CNT:
        rt_ac_iop_query("2", 0, &count);
        rt_msg_set_u4byte(out, count);
        n_send_bytes += 4;
        break;
    case RT_MSG_CHEAT_QUERY_IOP_MEM_FREE:
        rt_ac_iop_query("0", 0, &count);
        rt_msg_set_u4byte(out, count);
        n_send_bytes += 4;
        break;
    case RT_MSG_CHEAT_QUERY_IOP_MEM_USED:
        rt_ac_iop_query("1", 0, &count);
        rt_msg_set_u4byte(out, count);
        n_send_bytes += 4;
        break;
    }
    FUN_01ec5618((int)pChannel, 29, 0xFFFF, p_msg, n_send_bytes, 0);
    return 0;
}

int MEDIUS_MSGC_SECTION(FUN_01ec6f00) FUN_01ec6f00(int a, int b, char *p, unsigned len)
{
    unsigned int x;
    unsigned int y;
    if (len >= 9) {
        rt_msg_get_u4byte((unsigned char *)p, &x);
        rt_msg_get_u4byte((unsigned char *)p + 4, &y);
        if (y == len - 8) memcpy((void *)x, p + 8, y);
    }
    return 0;
}

int MEDIUS_MSGC_SECTION(FUN_01ec6f70) FUN_01ec6f70(int a, char *buf, unsigned int len, unsigned int timeout)
{
    unsigned int ts[2];
    unsigned int elapsed = 0;
    unsigned int sent = 0;
    int ret;
    rt_time_start(ts);
    do {
        ret = FUN_01ec77c0(a, buf, len, &sent);
        if (ret != 0) return ret;
        len -= sent;
        buf += sent;
        rt_time_elapsed(ts, &elapsed);
        if (timeout < elapsed) return 0xCB25;
    } while (len != 0);
    return 0;
}

int MEDIUS_MSGC_SECTION(FUN_01ec7018) FUN_01ec7018(char *q)
{
    unsigned char *ptr = 0;
    unsigned int used = 0;
    unsigned int sent = 0;
    int wrapped;
    int ret;
    char *buf = q + 0x6C;
    rt_circ_buf_get_used_nowrap(buf, &used);
    if (used != 0) {
        int state = *(int *)q;
        if (state == 1) {
            wrapped = state;
            rt_circ_buf_is_wrapped(buf, &wrapped);
            if (wrapped != 0) {
                ret = rt_circ_buf_normalize_with_buf(buf, 1, D_16954C);
                if (ret != 0) return ret;
                rt_circ_buf_get_used_nowrap(buf, &used);
            }
        }
        do {
            ret = rt_circ_buf_get_start_used_ptr(buf, &ptr);
            if (ret != 0) return ret;
            sent = 0;
            ret = FUN_01ec77c0((int)q, (char *)ptr, used, &sent);
            if (ret != 0) return ret;
            if (sent != 0) rt_time_start(q + 0x20);
            ret = rt_circ_buf_free(buf, sent);
            if (ret != 0) return ret;
            rt_circ_buf_get_used_nowrap(buf, &used);
            if (used == 0) break;
        } while (sent != 0);
    }
    return 0;
}

extern int rt_circ_buf_get_avail_nowrap(void *buffer, unsigned int *avail);
extern int rt_circ_buf_get_start_avail_ptr(void *buffer, unsigned char **pointer);
extern int rt_circ_buf_use(void *buffer, unsigned int size);
extern int rt_comm_receive(int cid, void *buf, unsigned int size, unsigned int *read);
extern int rt_comm_receive_from(int cid, RT_LINKADDRESS *src, int *port, void *buf, unsigned int size, unsigned int *read);
extern unsigned int rt_comm_linkaddress_isequal(RT_LINKADDRESS a, RT_LINKADDRESS b);

int MEDIUS_MSGC_SECTION(FUN_01ec7140) FUN_01ec7140(char *q)
{
    unsigned char *ptr = 0;
    unsigned int avail = 0;
    unsigned int recvd = 0;
    RT_LINKADDRESS addr;
    int port;
    int ret;
    int again;
    int mode;
    char *buf = q + 0x54;
    ret = rt_circ_buf_normalize_with_buf(buf, 0, 0);
    if (ret != 0) return ret;
    rt_circ_buf_get_avail_nowrap(buf, &avail);
    if (avail == 0) goto zero;
    do {
        recvd = 0;
        again = 0;
        ret = rt_circ_buf_get_start_avail_ptr(buf, &ptr);
        if (ret != 0) return ret;
        mode = *(int *)q;
        if (mode == 0) {
            unsigned int n = 0x1000;
            if (avail < 0x1001) n = avail;
            ret = rt_comm_receive(*(int *)(q + 0x1C), ptr, n, &recvd);
            if (ret != 0) return ret;
            if (recvd == n) again = 1;
        } else if (mode == 1) {
            if (avail >= 0x248) {
                ret = rt_comm_receive_from(*(int *)(q + 0x1C), &addr, &port, ptr, 0x248, &recvd);
                if (ret != 0) return ret;
                if (recvd == 0) goto next;
                if (port != *(int *)(q + 0x18) || !rt_comm_linkaddress_isequal(addr, *(RT_LINKADDRESS *)(q + 0x10))) recvd = 0;
                again = 1;
            }
        } else {
            return 4;
        }
        if (recvd != 0) {
            rt_time_start(q + 0x28);
            ret = rt_circ_buf_use(buf, recvd);
            if (ret != 0) return ret;
        }
next:
        rt_circ_buf_get_avail_nowrap(buf, &avail);
        if (avail == 0) goto zero;
    } while (again);
zero:
    return 0;
}

int MEDIUS_MSGC_SECTION(FUN_01ec72e0) FUN_01ec72e0(unsigned int n)
{
    if (n == 0) return 2;
    if (D_169550 < n) {
        if (D_16954C != 0) rt_memory_free(&D_16954C);
        {
            int r = rt_memory_allocate_init_zero(&D_16954C, n);
            if (r != 0) return r;
        }
        D_169550 = n;
    }
    return 0;
}




int MEDIUS_MSGC_SECTION(FUN_01ec7368) FUN_01ec7368(RT_MSG_CLIENT_CHANNEL_INFO *pChannel) {
    RT_U1BYTE *pAvailBuf = 0;
    RT_U1BYTE list_size = 0;
    RT_MSG_CLIENT_CONNECTION_INFO *pConnection;
    RT_CIRC_BUF *pCircBuf;
    RT_MSG_CLIENT_LAST_MSG *pLastMsg;
    RT_U1BYTE *pCurBuf;
    RT_U4BYTE nMsgLen;
    RT_MSG_TYPE msgType;
    RT_U4BYTE nKeyID;
    RT_BOOL bSecured;
    RT_U4BYTE nBytesUsed;
    RT_U1BYTE *pData;
    int ret;
    RT_TIME_STAMP *pTimeOfLastSend;

    pConnection = (RT_MSG_CLIENT_CONNECTION_INFO *)FUN_01ec5280(pChannel->ConnectionID);
    pCircBuf = &pChannel->CircBufSend;
    ret = 3;
    if (pCircBuf != 0) {
        pLastMsg = &pChannel->LastMsgInBuf;
        if (pLastMsg != 0) {
            msgType = pLastMsg->MsgType & 0x7F;
            nMsgLen = pLastMsg->nMsgLen;
            pTimeOfLastSend = &pChannel->TimeOfLastSend;
            if (pTimeOfLastSend != 0) {
                ret = 0;
                if (pLastMsg->nAggregated != 0) {
                    ret = 2;
                    if (nMsgLen + 0x48 < 0x249) {
                        int err = FUN_01ec57d8((char *)pChannel, nMsgLen + 0x48);

                        if (err != 0) {
                            ret = err;
                        } else {
                            nKeyID = FUN_01ec7878(pChannel->ConnectionID);
                            bSecured = nKeyID != 0;
                            if (bSecured && pChannel->eSecurityMode != MODE_SECURED) {
                                ret = 0xCB31;
                            } else {
                                int err = rt_circ_buf_get_start_avail_ptr(pCircBuf, &pAvailBuf);

                                if (err != 0) {
                                    ret = err;
                                } else {
    pCurBuf = pAvailBuf;
    nBytesUsed = 0;
    if (bSecured && nMsgLen != 0) {
        pCurBuf += 7;
    } else {
        pCurBuf += 3;
    }
    if (msgType == RT_MSG_CLIENT_APP_SINGLE || msgType == RT_MSG_CLIENT_APP_SINGLE_QOS || msgType == RT_MSG_CLIENT_CRYPTKEY_PEER) {
        if (msgType == RT_MSG_CLIENT_APP_SINGLE_QOS) {
            nBytesUsed++;
            rt_msg_set_ubyte(pCurBuf++, (RT_U1BYTE)pLastMsg->QoSFlags);
        }
        rt_msg_set_u2byte(pCurBuf, (RT_U2BYTE)pLastMsg->TargetID);
        pCurBuf += 2;
        nBytesUsed += 2;
    }
    if (msgType == RT_MSG_CLIENT_APP_LIST || msgType == RT_MSG_CLIENT_APP_LIST_QOS) {
        if (pConnection->ServerAcceptedProtocolVersion >= 0x6E) {
            if (msgType == RT_MSG_CLIENT_APP_LIST_QOS) {
                nBytesUsed++;
                rt_msg_set_ubyte(pCurBuf++, (RT_U1BYTE)pLastMsg->QoSFlags);
            }
            pData = pLastMsg->agrBuffer;
            rt_msg_get_ubyte(pData, &list_size);
            if (list_size & 0x80) {
                list_size = (list_size & 0x7F) + 3;
            } else {
                list_size++;
            }
            memcpy(pCurBuf, pData, list_size);
            nBytesUsed += list_size;
            pCurBuf += list_size;
        }
    }
    if (list_size < nMsgLen) {
        nMsgLen -= list_size;
        memcpy(pCurBuf, pLastMsg->agrBuffer + list_size, nMsgLen);
        if (bSecured) {
            if ((nKeyID & 0xE0000000) == 0xE0000000) {
                RT_U4BYTE padded = nMsgLen + 0x3F;

                padded -= padded % 0x40;

                if (nMsgLen < padded) {
                    {
                        RT_U4BYTE extra = padded - nMsgLen;

                        memset(pCurBuf + nMsgLen, 0, extra);
                    }
                    nMsgLen = padded;
                }
            }
            if (!(D_16955C == 0 && pConnection->Type == RT_MSG_CLIENT_CONNECT_TYPE_TCP_AUX_UDP &&
                  (msgType == RT_MSG_CLIENT_APP_BROADCAST || msgType == RT_MSG_CLIENT_APP_SINGLE || msgType == RT_MSG_CLIENT_APP_LIST || msgType == RT_MSG_CLIENT_APP_BROADCAST_QOS || msgType == RT_MSG_CLIENT_APP_SINGLE_QOS || msgType == RT_MSG_CLIENT_APP_LIST_QOS))) {
                nKeyID = gRecoveredCryptInterface->KM_Encrypt(pChannel->ConnectionID & 0x7FFFFFFF, 0xFFFF, pCurBuf, nMsgLen);
            }
        }
        pCurBuf += nMsgLen;
        nBytesUsed += nMsgLen;
    }
    {
        int plain, marked, head;

        // Matching helper for retail's predicated type-byte select (movz/xori).
        __asm__ volatile("" : "=r"(plain) : "0"(msgType));
        marked = msgType | 0x80;
        if (bSecured) {
            head = marked;
            ret = 0;
        } else {
            head = plain;
        }
        *pAvailBuf = head;
    }
    rt_msg_set_u2byte(pAvailBuf + 1, (RT_U2BYTE)nBytesUsed);
    if (bSecured && nMsgLen != 0) {
        rt_msg_set_u4byte(pAvailBuf + 3, nKeyID);
    }
                                    int err = rt_circ_buf_use(pCircBuf, pCurBuf - pAvailBuf);

                                    if (err != 0) {
                                        ret = err;
                                    } else {
                                        ret = 2;
                                        if ((RT_U4BYTE)(pCurBuf - pAvailBuf) < 0x249) {
                                            ret = 0;
                                            pLastMsg->nMsgLen = 0;
                                            pLastMsg->nAggregated = 0;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    return ret;
}

unsigned int MEDIUS_MSGC_SECTION(FUN_01ec76f8) FUN_01ec76f8(unsigned char *buf, unsigned int max, unsigned int limit)
{
    RT_MSGC_HDR h;
    unsigned int total = 0;
    if (limit >= max) {
        total = max;
    } else {
        unsigned char *end = buf + max;
        while (buf < end) {
            unsigned int n;
            h.type = *buf;
            rt_msg_get_u2byte(buf + 1, &h.len);
            n = h.len + 3;
            if (h.len != 0 && (h.type & 0x80)) n = h.len + 7;
            if (limit < total + n) break;
            buf += n;
            total += n;
        }
    }
    return total;
}

extern int rt_comm_send(int cid, void *buf, unsigned int n, unsigned int *sent);
extern int rt_comm_send_to(int cid, RT_LINKADDRESS a, int port, void *buf, unsigned int n, unsigned int *sent);
int MEDIUS_MSGC_SECTION(FUN_01ec77c0) FUN_01ec77c0(int a, char *buf, unsigned int len, unsigned int *sent)
{
    char *ctx = (char *)a;
    unsigned int n = len;
    *sent = 0;
    if (*(int *)ctx == 0) {
        if (len > 0x1000) n = 0x1000;
        {
            int r = rt_comm_send(*(int *)(ctx + 0x1C), buf, n, sent);
            if (r != 0) return r;
        }
    } else if (__builtin_expect(*(int *)ctx == 1, 1)) {
        n = FUN_01ec76f8((unsigned char *)buf, len, 0x248);
        if (n == 0) goto zero;
        {
            int r = rt_comm_send_to(*(int *)(ctx + 0x1C), *(RT_LINKADDRESS *)(ctx + 0x10), *(int *)(ctx + 0x18), buf, n, sent);
            if (r != 0) return r;
        }
    } else {
        return 4;
    }
zero:
    return 0;
}

int MEDIUS_MSGC_SECTION(FUN_01ec7878) FUN_01ec7878(unsigned int a)
{
    if (gCryptInterfacePtr != 0) return gCryptInterfacePtr->fn3C(a & 0x7FFFFFFF, 0xFFFF, 0, 0);
    return 0;
}

int MEDIUS_MSGC_SECTION(FUN_01ec78c8) FUN_01ec78c8(unsigned int a)
{
    return FUN_01ec7878(a) != 0;
}

int MEDIUS_MSGC_SECTION(FUN_01ec78e8) FUN_01ec78e8(unsigned int a, unsigned char b, unsigned char c)
{
    int ret = 0;
    if (a < 2 && b != 0) {
        if (b >= 2 || c >= 9) ret = 1;
    }
    return ret;
}

int MEDIUS_MSGC_SECTION(FUN_01ec7920) FUN_01ec7920(int a, int b, int c, int d)
{
    unsigned char msg[0x48];
    unsigned char *p;
    unsigned int size;
    unsigned int key;
    int crypt;
    memset(msg, 0, 0x48);
    p = msg;
    key = FUN_01ec7878(*(int *)(a + 8));
    crypt = key != 0;
    if (c == 0) crypt = 0;
    if (crypt && *(int *)(a + 0xC) != 1) return 0xCB31;
    size = 3;
    d &= 0x7F;
    if (crypt) d |= 0x80;
    rt_msg_set_ubyte(p, d);
    rt_msg_set_u2byte(p + 1, c);
    p += 3;
    if (crypt) {
        p += 4;
        size = 7;
    }
    if (c != 0) memcpy(p, (void *)b, c);
    if (crypt) {
        if ((key & 0xE0000000) == 0xE0000000) {
            unsigned int n = c + 0x3F;
            n -= n & 0x3F;
            if (c < n) {
                { unsigned int k = n - c; memset(p + c, 0, k); }
                c = n;
            }
        }
        key = gCryptInterfacePtr->fn3C(*(int *)(a + 8) & 0x7FFFFFFF, 0xFFFF, (int)p, c);
        rt_msg_set_u4byte(p - 4, key);
    }
    size += c;
    return FUN_01ec6f70(a, (char *)msg, size, 10000);
}

int MEDIUS_MSGC_SECTION(FUN_01ec7a98) FUN_01ec7a98(int a, unsigned int b)
{
    unsigned char buf[8];
    int ret = FUN_01ec3460();
    if (ret != 0) return ret;
    int r = 2;
    char *p = FUN_01ec5280(a);
    if (p != 0) {
        rt_msg_set_u2byte(buf, b);
        r = FUN_01ec5618(*(int *)(p + 0x9C), 0x35, 0xFFFF, buf, 2, 0);
    }
    rt_msg_mutex_unlock();
    return r;
}

int MEDIUS_MSGC_SECTION(FUN_01ec7b30) FUN_01ec7b30(int a, unsigned int b, int c)
{
    unsigned char buf[8];
    int ret = FUN_01ec3460();
    if (ret != 0) return ret;
    int r = 2;
    char *p = FUN_01ec5280(a);
    if (p != 0) {
        buf[0] = c;
        rt_msg_set_u2byte(buf + 1, b);
        r = FUN_01ec5618(*(int *)(p + 0x9C), 0x27, 0xFFFF, buf, 3, 0);
    }
    rt_msg_mutex_unlock();
    return r;
}

int MEDIUS_MSGC_SECTION(FUN_01ec7bd0) FUN_01ec7bd0(int a, unsigned int lo, unsigned int hi, void *data, int flag)
{
    unsigned char buf[0x90];
    int ret = FUN_01ec3460();
    if (ret != 0) return ret;
    int r = 2;
    char *p = FUN_01ec5280(a);
    if (p != 0) {
        unsigned char n = ((hi - lo) >> 3) + 1;
        unsigned char *dst = buf + 2;
        int len = 2;
        buf[0] = flag;
        buf[1] = n | (lo ? 0x80 : 0);
        if (lo != 0) {
            rt_msg_set_u2byte(dst, lo);
            len = 4;
            dst = buf + 4;
        }
        memcpy(dst, data, n);
        len += n;
        r = FUN_01ec5618(*(int *)(p + 0x9C), 0x29, 0xFFFF, buf, len, 0);
    }
    rt_msg_mutex_unlock();
    return r;
}

int MEDIUS_MSGC_SECTION(FUN_01ec7cd0) FUN_01ec7cd0(int a)
{
    int rc = FUN_01ec3460();
    if (rc != 0) return rc;
    {
        int ret = 2;
        char *p = FUN_01ec5280(a);
        if (p != 0) ret = FUN_01ec7920(*(int *)(p + 0x9C), 0, 0, 0x2B);
        rt_msg_mutex_unlock();
        return ret;
    }
}

int MEDIUS_MSGC_SECTION(FUN_01ec7d38) FUN_01ec7d38(int a, int b)
{
    unsigned char buf[16];
    unsigned int t[4];
    int ret = FUN_01ec3460();
    if (ret != 0) return ret;
    int r = 2;
    if (a != 0) {
        rt_timebase_get_localtime(t);
        rt_msg_set_u4byte(buf, t[0]);
        r = FUN_01ec7920(b, (int)buf, 4, 0x2D);
    }
    rt_msg_mutex_unlock();
    return r;
}

int MEDIUS_MSGC_SECTION(FUN_01ec7dc0) FUN_01ec7dc0(int a, int b, char *p)
{
    unsigned int t0, t1, t2;
    int diff;
    char *q = p + 4;
    rt_msg_get_u4byte((unsigned char *)p, &t0);
    rt_timebase_get_localtime(&t1);
    diff = t1 - t0;
    rt_msg_get_u4byte((unsigned char *)q, &t2);
    rt_timebase_update_globaltime(diff, t2);
    return 0;
}

extern int rt_timebase_reset_globaltime(unsigned int t);

typedef int (*RT_MSGC_CB)(int a, int b, int c, unsigned char *d, unsigned int n,
                          unsigned int lo, unsigned short *arr, unsigned int cnt, int type);

int MEDIUS_MSGC_SECTION(FUN_01ec7e20) FUN_01ec7e20(char *c, int b, unsigned char *p)
{
    unsigned short hdr[4];
    unsigned char bits[0x80];
    unsigned short cnt;
    unsigned int k;
    unsigned char data[0x80];
    unsigned short arr[0x3F8];
    unsigned char tmp;
    unsigned int t;
    unsigned int v;
    unsigned int n;
    int have;
    unsigned char flags;
    int ext;
    unsigned int i, j;
    unsigned char mask;

    hdr[0] = 0;
    have = 0;
    n = 0;
    flags = *p++;
    ext = 0;
    if (flags & 2) {
        rt_msg_get_ubyte(p++, &tmp);
        rt_msg_get_ubyte(p++, &tmp);
        rt_msg_get_ubyte(p++, &tmp);
        rt_msg_get_ubyte(p++, &tmp);
        rt_msg_get_ubyte(p++, &tmp);
        rt_msg_get_ubyte(p++, &tmp);
        rt_msg_get_ubyte(p++, &tmp);
    }
    if (flags & 4) {
        rt_msg_get_u4byte(p, &t);
        p += 4;
        rt_timebase_reset_globaltime(t);
    }
    if (flags & 8) {
        n = *p++;
        have = 1;
        if (n & 0x80) ext = 1;
        n &= 0x7F;
        if (n == 0) return 2;
        hdr[0] = 0;
        if (ext) {
            rt_msg_get_u2byte(p, &hdr[0]);
            p += 2;
        }
        memcpy(bits, p, n);
        p += n;
        for (i = 0; i < n; i++) {
            for (j = 0; j < 8; j++) {
                mask = 1 << j;
                if (bits[i] & mask) {
                    rt_msg_get_u4byte(p, &v);
                    p += 4;
                }
            }
        }
    }
    if (flags & 0x10) {
        if (!have) {
            have = 1;
            n = *p++;
            if (n & 0x80) ext = have;
            n &= 0x7F;
            if (n == 0) return 2;
            hdr[0] = 0;
            if (ext) {
                rt_msg_get_u2byte(p, &hdr[0]);
                p += 2;
            }
            memcpy(bits, p, n);
            p += n;
        }
        for (i = 0; i < n; i++) {
            for (j = 0; j < 8; j++) {
                mask = 1 << j;
                if (bits[i] & mask) {
                    rt_msg_get_u2byte(p, &hdr[1]);
                    p += 2;
                    rt_msg_get_u2byte(p, &hdr[2]);
                    p += 2;
                    rt_msg_get_u2byte(p, &hdr[3]);
                    p += 2;
                }
            }
        }
    }
    ext = 0;
    if (flags & 0x20) {
        n = *p++;
        if (n & 0x80) {
            ext = 1;
            n &= 0x7F;
        }
        if (n == 0) return 2;
        hdr[0] = 0;
        if (ext) {
            rt_msg_get_u2byte(p, &hdr[0]);
            p += 2;
        }
        memcpy(data, p, n);
        p += n;
        rt_msg_get_u2byte(p, &cnt);
        p += 2;
        memcpy(arr, p, cnt * 2);
        k = cnt;
        if (*(RT_MSGC_CB *)(c + 0xB8) != 0) {
            int id = *(int *)c;
            (*(RT_MSGC_CB *)(c + 0xB8))(*(int *)(c + 0xA0), 0, 0, data, n, hdr[0], arr, k, 0xB);
            if (FUN_01ec51f8(id) == 0) return 0xCB23;
        }
    }
    return 0;
}

int MEDIUS_MSGC_SECTION(FUN_01ec81a8) FUN_01ec81a8(int h, RT_MSGC_REQ *req)
{
    unsigned char buf[0x250];
    unsigned char *p;
    int ret = FUN_01ec3460();
    if (ret != 0) return ret;
    int r = 2;
    char *c = FUN_01ec5280(h);
    if (c != 0) {
        p = buf;
        rt_msg_set_ubyte(p++, req->a);
        rt_msg_set_ubyte(p++, req->b);
        rt_msg_set_ubyte(p++, req->c);
        rt_msg_set_ubyte(p++, req->d);
        rt_msg_set_u2byte(p, req->len);
        p += 2;
        memcpy(p, req->data, req->len);
        r = FUN_01ec5618(*(int *)(c + 0x9C), 0x31, 0xFFFF, buf, req->len + 6, 0x40);
    }
    rt_msg_mutex_unlock();
    return r;
}

extern char *D_16953C;
extern unsigned int strlen(const char *s);
extern int rt_msg_get_ubyte(unsigned char *buffer, unsigned char *value);

int MEDIUS_MSGC_SECTION(FUN_01ec8290) FUN_01ec8290(char *self, int unused, unsigned char *p)
{
    unsigned char flags;
    unsigned char buf[0x250];
    unsigned short len;
    unsigned char *w = buf;
    int n;
    int id;
    int (*cb)(int, int, int, int, int);

    rt_msg_get_ubyte(p, &flags);
    p++;
    if (flags & 2) {
        rt_msg_get_u2byte(p, &len);
        p += 2;
        if (len >= 0x249) goto bad;
    }
    if (!(flags & 4)) goto ok;
    rt_msg_get_u2byte(p, &len);
    if (len < 0x249) goto ok;
bad:
    cb = *(void **)(self + 0xA4);
    if (cb != 0) {
        id = *(int *)self;
        cb(*(int *)(self + 0xA0), 0, 0, 0, 3);
        if (FUN_01ec51f8(id) == 0) return 0xCB23;
    }
    FUN_01ec3700(*(int *)(self + 0x64), 7);
    *(int *)(self + 8) = 0xB;
    return 0xCB32;
ok:
    { unsigned char m = 0xF9; *w = flags & m; }
    w++;
    n = 1;
    if ((unsigned char)(flags & 1)) {
        unsigned int l;
        char *s = D_16953C;
        l = strlen(s);
        *w = l;
        w++;
        memcpy(w, D_16953C, l);
        n = l + 2;
    }
    return FUN_01ec5618(*(int *)(self + 0x9C), 0x23, 0xFFFF, buf, n, 0xC0);
}

int MEDIUS_MSGC_SECTION(FUN_01ec83f8) FUN_01ec83f8(int a, int b, int c)
{
    unsigned char buf[8];
    int ret = FUN_01ec3460();
    if (ret != 0) return ret;
    int r = 2;
    char *p = FUN_01ec5280(a);
    if (p != 0) {
        buf[0] = c;
        if ((unsigned int)(c - 1) >= 3) return 0xCB20;
        rt_msg_set_u2byte(buf + 1, b & 0xFFFF);
        r = FUN_01ec5618(*(int *)(p + 0x9C), 0x2F, 0xFFFF, buf, 3, 0);
    }
    rt_msg_mutex_unlock();
    return r;
}

int MEDIUS_MSGC_SECTION(FUN_01ec84a8) FUN_01ec84a8(int h, unsigned int lo, unsigned char n, void *data, int kind)
{
    unsigned char buf[0x290];
    int ret = FUN_01ec3460();
    if (ret != 0) return ret;
    if ((unsigned int)(kind - 4) >= 3) return 0xCB20;
    int r = 2;
    char *p = FUN_01ec5280(h);
    if (p != 0) {
        r = 0xCB2D;
        if (*(int *)(p + 8) == 8) {
            unsigned char *dst = buf + 2;
            int len = 2;
            buf[0] = kind;
            buf[1] = n | (lo ? 0x80 : 0);
            if (lo != 0) {
                rt_msg_set_u2byte(dst, lo);
                len = 4;
                dst = buf + 4;
            }
            memcpy(dst, data, n);
            len += n;
            r = FUN_01ec5618(*(int *)(p + 0x9C), 0x2F, 0xFFFF, buf, len, 0);
        }
    }
    rt_msg_mutex_unlock();
    return r;
}

int MEDIUS_MSGC_SECTION(FUN_01ec85b8) FUN_01ec85b8(char *self, int cmd, char *p, unsigned int len)
{
    unsigned short tmp;
    unsigned char type0;
    unsigned char n = 0;
    unsigned char buf20[0x80];
    unsigned char bufA0[0x7F0];
    unsigned short hi = 0;
    unsigned int type;
    int x = 0xFFFF;
    int flag = 0;
    int lo = 0;
    int used = 0;
    unsigned char *q = (unsigned char *)p;
    int (*cb)(int, int, int, unsigned char *, int, int, unsigned char *, int, int);
    int id;
    unsigned int lim = 1;

    if (cmd != 0x30) return 2;
    if (len <= lim) return 0xCB20;
    rt_msg_get_ubyte(q++, &type0);
    type = type0;
    if (type - 7 < 3) {
        rt_msg_get_u2byte(q, &tmp);
        q = (unsigned char *)p + 3;
        lo = tmp;
        if (type == 7) {
            rt_msg_get_u2byte(q, &tmp);
            x = tmp;
        }
        if (type == 8) x = *(int *)(self + 0x64);
    } else if (type - 0xB < 3) {
        rt_msg_get_ubyte(q, &n);
        q = (unsigned char *)p + 2;
        used = 2;
        if (n & 0x80) {
            rt_msg_get_u2byte(q, &hi);
            q = (unsigned char *)p + 4;
            n &= 0x7F;
            used = 4;
        }
        memcpy(buf20, q, n);
        q += n;
        used += n;
        switch (type) {
        case 0xB:
            rt_msg_get_u2byte(q, &tmp);
            used += 2;
            q += 2;
            if (used < len) {
                flag = tmp;
                memcpy(bufA0, q, flag << 1);
            } else {
                flag = 1;
                *(unsigned short *)bufA0 = tmp;
            }
            break;
        case 0xC:
            flag = 1;
            *(unsigned short *)bufA0 = *(unsigned short *)(self + 0x64);
            break;
        case 0xD:
            flag = 1;
            *(short *)bufA0 = -1;
            break;
        }
    } else {
        return 4;
    }
    cb = *(void **)(self + 0xB8);
    if (cb != 0) {
        id = *(int *)self;
        cb(*(int *)(self + 0xA0), x, lo, buf20, n, hi, bufA0, flag, type);
        if (FUN_01ec51f8(id) == 0) return 0xCB23;
    }
    return 0;
}

int MEDIUS_MSGC_SECTION(FUN_01ec87e8) FUN_01ec87e8(char *self)
{
    unsigned char *buf = 0;
    int encrypt = FUN_01ec78c8(*(unsigned int *)self);
    int ret = rt_memory_allocate_init_zero(&buf, 0xD);
    if (ret != 0) return ret;
    {
        unsigned char *h = buf;
        unsigned char *p;
        unsigned int i = 0;
        RT_MSGC_VER_ENTRY *v;
        int res;
        rt_msg_set_ubyte(h, 0x24);
        rt_msg_set_u2byte(h + 1, 0xA);
        h += 3;
        rt_msg_set_u2byte(h, 2);
        p = h + 2;
        v = RT_MSG_PROTOCOL_COMPATIBLE_VERSIONS;
        do {
            rt_msg_set_u2byte(p, v->ver);
            i++;
            p += 2;
            v++;
        } while (i < 2);
        rt_msg_set_u2byte(p, 1);
        {
        unsigned char *q = p + 2;
        RT_MSGC_VER_ENTRY *w;
        if (encrypt != 0) {
            w = RT_MSG_PROTOCOL_ENCRYPT_COMPATIBLE_VERSIONS;
            i = 0;
            do {
                rt_msg_set_u2byte(q, w->ver);
                i++;
                q += 2;
                w++;
            } while (i == 0);
        } else {
            rt_msg_set_u2byte(q, 0);
        }
        }
        res = FUN_01ec6f70(*(int *)(self + 0x9C), (char *)buf, 0xD, 0x2710);
        if (buf != 0) rt_memory_free(&buf);
        return res;
    }
}

extern char D_197B38[];
extern void FUN_0011d6c8(char *msg);
typedef int (*VERCHK)(unsigned int a, unsigned int b, unsigned int c, int d);

int MEDIUS_MSGC_SECTION(FUN_01ec8930) FUN_01ec8930(char *s, int unused, char *p, unsigned int len)
{
    unsigned short flag;
    unsigned short raw;
    unsigned short ver;
    unsigned char major;
    unsigned char minor;
    unsigned char bad;
    unsigned char *q;
    unsigned int lim = 2;
    int ret;
    rt_msg_get_u2byte((unsigned char *)p, &raw);
    q = (unsigned char *)p + 2;
    ver = raw;
    major = ver / 100;
    minor = ver % 100;
    bad = ((VERCHK)FUN_01ec78e8)(*(unsigned int *)(s + 4), major, minor, 0);
    if (bad == 0) {
        int (*fn)(int, int, int, int, int);
        *(int *)(s + 8) = 0xB;
        fn = *(void **)(s + 0xA4);
        if (fn == 0) goto zero;
        {
            int id = *(int *)s;
            fn(*(int *)(s + 0xA0), 0, 0, 0, 3);
            if (FUN_01ec51f8(id) == 0) {
                ret = 0xCB23;
                goto end;
            }
        }
        goto zero;
    }
    *(int *)(s + 0x70) = major * 100 + minor;
    if (len > lim) {
        rt_msg_get_u2byte(q, &flag);
        *(int *)(s + 0x74) = flag;
    }
    if (FUN_01ec78c8(*(unsigned int *)s) != 0) {
        if (*(int *)(s + 0x74) == 1) {
            ret = FUN_01ec52e0(*(int *)(s + 0x9C));
            if (ret != 0) goto end;
            *(int *)(s + 8) = 3;
        } else {
            FUN_0011d6c8(D_197B38);
            ret = 0xCB33;
            goto end;
        }
    } else {
        ret = FUN_01ec5328((int *)s);
        if (ret != 0) goto end;
        *(int *)(s + 8) = 4;
    }
zero:
    ret = 0;
end:
    return ret;
}

extern int printf(const char *fmt, ...);

int MEDIUS_MSGC_SECTION(FUN_01ec8aa8) FUN_01ec8aa8(int c, int b, unsigned char *p)
{
    unsigned short v[4];
    unsigned int w;
    int args[3];
    unsigned char *q = p + 1;
    int type = *p;
    rt_msg_get_u2byte(q, &v[0]);
    q = p + 3;
    switch (type) {
    case 0:
        rt_msg_get_u4byte(q, &w);
        break;
    case 1: {
        int (*cb)(int, int, int *, int);
        rt_msg_get_u2byte(q, &v[1]);
        q = p + 5;
        rt_msg_get_u2byte(q, &v[2]);
        q = p + 7;
        rt_msg_get_u2byte(q, &v[3]);
        cb = *(void **)(c + 0xBC);
        if (cb != 0) {
            int id; void *x; int a;
            a = v[0];
            x = *(void **)((char *)c + 0xA0);
            args[0] = v[1];
            args[1] = v[2];
            id = *(int *)c;
            args[2] = v[3];
            cb((int)x, a, args, 1);
            if (FUN_01ec51f8(id) == 0) return 0xCB23;
        }
        break;
    }
    default:
        printf("rt_msg_client_process_peer_query_notify: unknown message! %d\n", type);
        return 2;
    }
    return 0;
}


int MEDIUS_MSGC_SECTION(FUN_01ec8ba8) FUN_01ec8ba8(char *self, int unused, unsigned char *p)
{
    unsigned short base;
    unsigned char n;
    unsigned char bits[0x80];
    unsigned int A[0x3F8];
    unsigned short B[0x3F8];
    unsigned short C[0x3F8];
    unsigned short D[0x3F8];
    int rec[3];
    int kind;
    unsigned int j;
    int ci;
    unsigned int bit;
    unsigned char mask;
    int id;
    int (*cb)(int, int, int *, int);

    base = 0;
    memset(bits, 0, 0x7F);
    memset(A, 0, 0xFE0);
    memset(B, 0, 0x7F0);
    memset(C, 0, 0x7F0);
    memset(D, 0, 0x7F0);
    kind = *p++;
    rt_msg_get_ubyte(p, &n);
    p++;
    if (n & 0x80) {
        rt_msg_get_u2byte(p, &base);
        p += 2;
        n &= 0x7F;
    }
    memcpy(bits, p, n);
    ci = 0;
    p += n;
    j = 0;
    if (n != 0) {
        do {
            for (bit = 0; bit < 8; bit++) {
                mask = 1 << bit;
                if (mask & bits[j]) {
                    unsigned int idx = (unsigned short)(base + (j * 8 + bit));
                    if (kind == 0) {
                        rt_msg_get_u4byte(p, &A[ci]);
                        p += 4;
                    }
                    if (__builtin_expect(kind == 1, 0)) {
                        rt_msg_get_u2byte(p, &B[ci]);
                        p += 2;
                        rt_msg_get_u2byte(p, &C[ci]);
                        p += 2;
                        rt_msg_get_u2byte(p, &D[ci]);
                        p += 2;
                        cb = *(void **)(self + 0xBC);
                        if (cb != 0) {
                            rec[0] = B[ci];
                            rec[1] = C[ci];
                            rec[2] = D[ci];
                            id = *(int *)self;
                            cb(*(int *)(self + 0xA0), idx, rec, 1);
                            if (FUN_01ec51f8(id) == 0) return 0xCB23;
                        }
                    }
                    ci++;
                }
            }
            j++;
        } while (j < n);
    }
    return 0;
}

void MEDIUS_MSGC_SECTION(func_01EC8E00) func_01EC8E00(void)
{
    __asm__ volatile(
        ".set noreorder\n.set noat\n"
        "\taddiu $14, $0, 0xF\n"
        "\taddiu $14, $14, -0x1\n"
        ".L01EC8E08:\n"
        "\tnop\n"
        "\tnop\n"
        "\tnop\n"
        "\tnop\n"
        "\tnop\n"
        "\tbgez $14, .L01EC8E08\n"
        "\taddiu $14, $14, -0x1\n"
        "\tbeqz $15, .L01EC8E4C\n"
        "\taddiu $14, $0, 0x10\n"
        "\taddiu $14, $14, 0x1\n"
        ".L01EC8E30:\n"
        "\tslti $15, $14, 0x10\n"
        "\tnop\n"
        "\tnop\n"
        "\tnop\n"
        "\tnop\n"
        "\tbnel $15, $0, .L01EC8E30\n"
        "\taddiu $14, $14, 0x1\n"
        ".L01EC8E4C:\n"
        "\tjr $31\n"
        "\tnop\n"
        ".set at\n.set reorder\n" MEDIUS_ASM_TAIL(func_01EC8E00) : : : "memory");
}
