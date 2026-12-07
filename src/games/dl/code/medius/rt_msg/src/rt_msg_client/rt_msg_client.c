#include "common.h"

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

int FUN_01ec5a10(char *c, char *q, unsigned int type, unsigned char *data, unsigned int len);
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

int FUN_01ec49f0(void);
int FUN_01ec4ab8(char *c, char *q);
int FUN_01ec54f8(void *a, void *b);
int FUN_01ec5888(char *c, char *q);
int FUN_01ec6f70(int a, char *buf, unsigned int len, unsigned int timeout);
int FUN_01ec7140(char *q);
void FUN_01ec72e0(unsigned int size);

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
    char pad00[0x2C];
    int (*fn2C)(int a, int b, void *c);
    char pad30[0x3C - 0x30];
    int (*fn3C)(int a, int b, int c, int d);
    char pad40[0x48 - 0x40];
    int (*fn48)(int id, int x, void *a, void *b, void *c);
    char pad4C[0x5C - 0x4C];
    void (*fn5C)(int a);
    char pad60[0x78 - 0x60];
    void (*fn78)(void *a, void *b);
} RT_MSGC_CRYPT_IF;

extern RT_MSGC_CRYPT_IF *gCryptInterfacePtr;
extern unsigned int D_169544;
extern char **D_169548;
extern int D_169554;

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
int FUN_01ec4318(int a, int b);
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

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/rt_msg/src/rt_msg_client/rt_msg_client", FUN_01ec3288);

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

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/rt_msg/src/rt_msg_client/rt_msg_client", FUN_01ec34d8);

int MEDIUS_MSGC_SECTION(FUN_01ec36a8) FUN_01ec36a8(int a, int b)
{
    int ret = FUN_01ec3460();
    if (ret != 0) return ret;
    {
        int r = FUN_01ec4318(a, b);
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

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/rt_msg/src/rt_msg_client/rt_msg_client", FUN_01ec38d0);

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

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/rt_msg/src/rt_msg_client/rt_msg_client", FUN_01ec3f58);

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

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/rt_msg/src/rt_msg_client/rt_msg_client", FUN_01ec4290);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/rt_msg/src/rt_msg_client/rt_msg_client", FUN_01ec4318);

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

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/rt_msg/src/rt_msg_client/rt_msg_client", FUN_01ec47a8);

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

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/rt_msg/src/rt_msg_client/rt_msg_client", FUN_01ec49f0);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/rt_msg/src/rt_msg_client/rt_msg_client", FUN_01ec4ab8);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/rt_msg/src/rt_msg_client/rt_msg_client", FUN_01ec4d48);

void MEDIUS_MSGC_SECTION(FUN_01ec4df0) FUN_01ec4df0(char *p)
{
    if (p != 0) {
        rt_circ_buf_destroy(p + 0x54);
        rt_circ_buf_destroy(p + 0x6C);
        rt_memory_free(&p);
    }
}

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/rt_msg/src/rt_msg_client/rt_msg_client", FUN_01ec4e30);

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

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/rt_msg/src/rt_msg_client/rt_msg_client", FUN_01ec54f8);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/rt_msg/src/rt_msg_client/rt_msg_client", FUN_01ec5618);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/rt_msg/src/rt_msg_client/rt_msg_client", FUN_01ec57d8);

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

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/rt_msg/src/rt_msg_client/rt_msg_client", FUN_01ec5a10);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/rt_msg/src/rt_msg_client/rt_msg_client", FUN_01ec5d90);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/rt_msg/src/rt_msg_client/rt_msg_client", FUN_01ec6008);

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

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/rt_msg/src/rt_msg_client/rt_msg_client", FUN_01ec61f0);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/rt_msg/src/rt_msg_client/rt_msg_client", FUN_01ec63c0);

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

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/rt_msg/src/rt_msg_client/rt_msg_client", FUN_01ec6770);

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

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/rt_msg/src/rt_msg_client/rt_msg_client", FUN_01ec7140);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/rt_msg/src/rt_msg_client/rt_msg_client", FUN_01ec72e0);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/rt_msg/src/rt_msg_client/rt_msg_client", FUN_01ec7368);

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

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/rt_msg/src/rt_msg_client/rt_msg_client", FUN_01ec77c0);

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

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/rt_msg/src/rt_msg_client/rt_msg_client", FUN_01ec7920);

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

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/rt_msg/src/rt_msg_client/rt_msg_client", FUN_01ec7e20);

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

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/rt_msg/src/rt_msg_client/rt_msg_client", FUN_01ec8290);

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

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/rt_msg/src/rt_msg_client/rt_msg_client", FUN_01ec85b8);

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

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/rt_msg/src/rt_msg_client/rt_msg_client", FUN_01ec8930);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/rt_msg/src/rt_msg_client/rt_msg_client", FUN_01ec8aa8);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/rt_msg/src/rt_msg_client/rt_msg_client", FUN_01ec8ba8);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/rt_msg/src/rt_msg_client/rt_msg_client", func_01EC8E00);
