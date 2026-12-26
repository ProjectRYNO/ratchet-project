#include "common.h"

#define MEDIUS_LIBNETB_SECTION(name) __attribute__((section(".medius_libnetb_" #name)))

// Retained assembly and compiled functions keep their original retail slots.
#if !defined(M2CTX) && !defined(PERMUTER) && !defined(ALLOW_NONMATCHING)
#undef INCLUDE_ASM
#define INCLUDE_ASM(FOLDER, NAME) \
    __asm__(".section .medius_libnetb_" #NAME ",\"ax\",@progbits\n" \
            ".set noat\n.set noreorder\n" \
            ".include \"" FOLDER "/" #NAME ".s\"\n" \
            ".set reorder\n.set at\n.text\n")
#endif

typedef int RT_4BYTE;
typedef unsigned int RT_U4BYTE;
typedef void *CID_B;

typedef struct { void *pData; RT_U4BYTE nSize; } RT_DATA_INFO;
typedef struct { RT_DATA_INFO aData[8]; RT_U4BYTE nTotalSize; RT_4BYTE nLength; } RT_DATA_VECTOR;

typedef struct { RT_4BYTE msg_type; RT_4BYTE cid_ee; RT_4BYTE result; } CID_STATE_UPDATE;
typedef struct { RT_4BYTE msg_type; RT_4BYTE cid_ee; RT_4BYTE count; } CID_SYNC;
typedef struct {
    RT_4BYTE msg_type; RT_4BYTE cid_ee; RT_4BYTE code; RT_4BYTE data_len; RT_4BYTE ret;
    void *p0; void *p1; RT_4BYTE s0; RT_4BYTE s1;
} CID_CONTROL;
typedef struct CID_DATA {
    RT_4BYTE msg_type; RT_4BYTE cid_ee; RT_4BYTE count; RT_4BYTE addr_count; RT_4BYTE result; RT_4BYTE flags;
    void *p0; void *p1; RT_4BYTE s0; RT_4BYTE s1; RT_4BYTE n_recvd; struct CID_DATA *next;
} CID_DATA;
typedef struct CID {
    RT_4BYTE msg_type; RT_4BYTE last_flags; RT_4BYTE result; RT_4BYTE b_opened; RT_4BYTE cid_ee; RT_4BYTE cid_iop;
    RT_4BYTE type; RT_4BYTE local_port; RT_4BYTE remote_port; RT_4BYTE remote_ip; RT_4BYTE b_sync_recv;
    RT_4BYTE b_sync_outstanding; RT_4BYTE sync_count; void *p_sync_buf; CID_DATA *msg_head; struct CID *next;
} CID;

// head of the libnetb socket (CID) linked list
extern CID *mediusLibnetbCidList;
extern void *mediusLibnetbRecvPump;
extern void *mediusLibnetbSendPump;
// last node of the libnetb socket (CID) linked list
extern CID *mediusLibnetbCidTail;
int libnetb_mem_free(void **pp_block);
int dma_pump_request_block(void *pump, int size, unsigned char **p0, int *n0, unsigned char **p1, int *n1);
int dma_pump_send_block(void *pump, unsigned char *p0, unsigned char *p1);
int dma_pump_release_block(void *pump, void *p0, int p1);
void *memcpy(void *, const void *, unsigned int);
int sceBInetUpdate(void *cd);
int DelayThread(unsigned int usec);
int CallRpc(void *cd, int fno, void *buf, int ssize, int rsize);
int dma_pump_shutdown(void *pump);

void *memset(void *, int, unsigned int);
int init_vblock_trans(void *msg, int size, RT_DATA_VECTOR *vec);
int dma_pump_update(void *pump);
int dma_pump_get_block(void *pump, unsigned char **p0, int *n0, unsigned char **p1, int *n1);
int process_create_block(CID *p_cid);
int process_open_response(CID_STATE_UPDATE *p_up);
int process_data_block(CID_DATA *msg);
int process_control_block(CID_CONTROL *p_ctrl);
int process_sync_block(CID_SYNC *p_sync);
typedef struct { int size; char *buf; char *end; void *ctrl; } LNB_PROC_INFO;
typedef struct { int size; char *buf; } LNB_PUMP_PARAM;
extern char D_001AF2C0[];
extern char D_001AF2C0_b[] __asm__("D_001AF2C0");
extern char *D_167EE0;
extern int D_167EE4;
int dma_pump_startup(LNB_PUMP_PARAM *param, void **pump);
int dma_pump_get_local_proc_info(void *pump, LNB_PROC_INFO *info);
int dma_pump_set_remote_proc_info(void *pump, LNB_PROC_INFO *info);
int strlen(const char *);
char *strcpy(char *, const char *);
int strcmp(const char *, const char *);
int printf(const char *, ...);
extern int D_167EE8;
int libnetb_mem_alloc(void **pp, int size);
typedef struct { int r0, r4; int sync; int type; int lport; int r14; int ip; int r1c, r20; int rport; } BCREATE_PARAMS;
typedef struct { unsigned char b[4]; } BIP4;
typedef struct { char c[2]; } BPORT;
typedef struct { unsigned char pad[4]; BIP4 ip; unsigned char pad2[8]; } BSOCKADDR;
typedef struct { unsigned char pad[0x30]; BIP4 ip; BPORT port; } BINET_ADDR_BLOCK;

int MEDIUS_LIBNETB_SECTION(sceBInetCreate) sceBInetCreate(void *cd, unsigned int *buf, CID_B *pcid, BCREATE_PARAMS *pc)
{
    RT_DATA_VECTOR vec;
    CID *cid = 0;
    int ret;
    *pcid = 0;
    while ((vec.nLength = 0, vec.nTotalSize = 0, libnetb_mem_alloc((void **)&cid, 0x40)) == 0) {
        memset(cid, 0, 0x40);
        cid->msg_type = 0;
        cid->cid_ee = D_167EE8++;
        cid->cid_iop = -1;
        cid->type = pc->type;
        cid->local_port = pc->lport;
        cid->remote_port = pc->rport;
        cid->b_sync_recv = pc->sync;
        if (cid->b_sync_recv) {
            if (libnetb_mem_alloc(&cid->p_sync_buf, 0x2000) != 0) {
                ret = -0x21F;
                goto done;
            }
            memset(cid->p_sync_buf, 0, 0x2000);
        }
        *(CID **)&cid->remote_ip = (CID *)pc->ip;
        ret = init_vblock_trans(cid, 0x40, &vec);
        *pcid = cid;
        if (mediusLibnetbCidTail) {
            mediusLibnetbCidTail->next = cid;
            mediusLibnetbCidTail = cid;
        } else {
            mediusLibnetbCidList = cid;
            mediusLibnetbCidTail = cid;
        }
        goto done;
    }
    ret = -0x21F;
done:
    if (ret != 0) {
        if (cid) {
            if (cid->p_sync_buf) libnetb_mem_free(&cid->p_sync_buf);
            libnetb_mem_free((void **)&cid);
            *pcid = 0;
        }
    }
    return ret;
}

int MEDIUS_LIBNETB_SECTION(sceBInetOpen) sceBInetOpen(void *cd, unsigned int *buf, CID_B cid_b, int ms)
{
    CID_STATE_UPDATE msg;
    RT_DATA_VECTOR vec;
    vec.nLength = 0;
    vec.nTotalSize = 0;
    memset(&msg, 0, sizeof(msg));
    msg.msg_type = 2;
    msg.cid_ee = ((CID *)cid_b)->cid_ee;
    return init_vblock_trans(&msg, sizeof(msg), &vec);
}

int MEDIUS_LIBNETB_SECTION(sceBInetClose) sceBInetClose(void *cd, unsigned int *buf, CID_B cid_b)
{
    CID_STATE_UPDATE msg;
    RT_DATA_VECTOR vec;
    CID *cid = (CID *)cid_b;
    CID *p, *cur;
    int ret;

    vec.nLength = 0;
    vec.nTotalSize = 0;
    p = mediusLibnetbCidList;
    memset(&msg, 0, sizeof(msg));
    msg.msg_type = 4;
    msg.cid_ee = cid->cid_ee;
    ret = init_vblock_trans(&msg, sizeof(msg), &vec);
    while (cid->msg_head) {
        dma_pump_release_block(mediusLibnetbRecvPump, cid->msg_head->p0, (int)cid->msg_head->p1);
        cid->msg_head = cid->msg_head->next;
    }
    if (p->cid_ee == cid->cid_ee) {
        mediusLibnetbCidList = p->next;
        if (!p->next)
            mediusLibnetbCidTail = 0;
    } else {
        while (p) {
            cur = p->next;
            if (!cur) break;
            if (cur->cid_ee == cid->cid_ee) {
                p->next = cur->next;
                if (mediusLibnetbCidTail == cur)
                    mediusLibnetbCidTail = p;
                break;
            }
            p = cur;
        }
    }
    if (cid->p_sync_buf) libnetb_mem_free((void **)&cid->p_sync_buf);
    libnetb_mem_free((void **)&cid);
    return ret;
}

int MEDIUS_LIBNETB_SECTION(sceBInetRecv) sceBInetRecv(void *cd, unsigned int *buf, CID_B cid_b, void *ptr, int count, int *pflags, int ms)
{
    CID_SYNC msg;
    RT_DATA_VECTOR vec;
    CID *cid = (CID *)cid_b;
    CID_DATA *d;
    int ret = 0;
    char *src;
    int len;
    char *src2;
    int len2;
    int n;
    int flags;

    while (count > 0) {
        if (cid->b_sync_recv)
            d = (CID_DATA *)cid->p_sync_buf;
        else
            d = cid->msg_head;
        if (!d)
            break;
        if (!d->p0 && !d->s0)
            break;
        src2 = 0;
        src = 0;
        len2 = 0;
        len = 0;
        if (d->n_recvd + 0x30 < d->s0) {
            src = (char *)d->p0 + d->n_recvd + 0x30;
            len = d->s0 - d->n_recvd - 0x30;
            src2 = d->p1;
            len2 = d->s1;
        } else if (d->s1 > 0) {
            int k = d->n_recvd - d->s0;
            src = (char *)d->p1 + k + 0x30;
            len = d->s1 - k - 0x30;
            len2 = 0;
        }
        if (src && len > 0) {
            n = len < count ? len : count;
            memcpy(ptr, src, n);
            count -= n;
            ret += n;
            ptr = (char *)ptr + n;
            d->n_recvd += n;
            if (src2 && len2 > 0 && count > 0) {
                n = len2 < count ? len2 : count;
                memcpy(ptr, src2, n);
                count -= n;
                ret += n;
                ptr = (char *)ptr + n;
                d->n_recvd += n;
            }
        }
        cid->last_flags = d->flags;
        if (d->s0 + d->s1 > d->n_recvd + 0x30)
            continue;
        if (cid->b_sync_recv) {
            memset(cid->p_sync_buf, 0, 0x30);
        } else {
            dma_pump_release_block(mediusLibnetbRecvPump, d->p0, (int)d->p1);
            cid->msg_head = cid->msg_head->next;
        }
    }
    flags = cid->last_flags;
    if ((flags & 4) && ret == 0)
        *pflags = flags;
    else
        *pflags = flags & ~4;
    if (cid->b_sync_recv) {
        d = (CID_DATA *)cid->p_sync_buf;
        if (!cid->b_sync_outstanding) {
            if (!d->p0 && !d->s0) {
                msg.msg_type = 14;
                msg.cid_ee = cid->cid_ee;
                msg.count = count;
                vec.nLength = 0;
                vec.nTotalSize = 0;
                if (!init_vblock_trans(&msg, 0xC, &vec))
                    cid->b_sync_outstanding = 1;
            }
        }
    }
    return ret;
}

int MEDIUS_LIBNETB_SECTION(sceBInetRecvFrom) sceBInetRecvFrom(void *cd, unsigned int *buf, CID_B cid_b, void *ptr, int count, int *pflags, BSOCKADDR *addr, BPORT *port, int ms)
{
    CID_SYNC msg;
    RT_DATA_VECTOR vec;
    CID *cid = (CID *)cid_b;
    CID_DATA *d;
    int ret = 0;
    int n = 0;

    *pflags = 0;
    *(int *)port = 0;
    memset(addr, 0, sizeof(BSOCKADDR));
    if (cid->b_sync_recv)
        d = (CID_DATA *)cid->p_sync_buf;
    else
        d = cid->msg_head;
    if (d && count > 0) {
        memset(addr, 0, sizeof(BSOCKADDR));
        __builtin_memcpy(&addr->ip, &((BINET_ADDR_BLOCK *)d->p0)->ip, 4);
        __builtin_memcpy(port, &((BINET_ADDR_BLOCK *)d->p0)->port, 2);
        n = d->s0 - 0x36;
        if (count < n)
            n = count;
        memcpy(ptr, (char *)d->p0 + 0x36, n);
        ptr = (char *)ptr + n;
        count -= n;
        ret = n;
        if (d->p1 && d->s1 > 0 && count > 0) {
            n = d->s1;
            if (count < n)
                n = count;
            memcpy(ptr, d->p1, n);
            ret += n;
        }
        if (cid->b_sync_recv) {
            memset(cid->p_sync_buf, 0, 0x30);
        } else {
            dma_pump_release_block(mediusLibnetbRecvPump, d->p0, (int)d->p1);
            cid->msg_head = cid->msg_head->next;
        }
    }
    if (cid->b_sync_recv) {
        d = (CID_DATA *)cid->p_sync_buf;
        if (!cid->b_sync_outstanding) {
            if (!d->p0 && !d->s0) {
                msg.msg_type = 15;
                msg.cid_ee = cid->cid_ee;
                msg.count = count;
                vec.nLength = 0;
                vec.nTotalSize = 0;
                ret = init_vblock_trans(&msg, 0xC, &vec);
                if (!ret)
                    cid->b_sync_outstanding = 1;
            }
        }
    }
    return ret;
}

int MEDIUS_LIBNETB_SECTION(sceBInetRecvEcho) sceBInetRecvEcho(void *cd, unsigned int *buf, CID_B cid_b, BPORT *port, BSOCKADDR *addr)
{
    CID_STATE_UPDATE msg;
    RT_DATA_VECTOR vec;
    CID *cid = (CID *)cid_b;
    CID_DATA *d;
    int ret = 0;

    memset(addr, 0, sizeof(BSOCKADDR));
    if (cid->b_sync_recv)
        d = (CID_DATA *)cid->p_sync_buf;
    else
        d = cid->msg_head;
    if (d) {
        __builtin_memcpy(&addr->ip, &((BINET_ADDR_BLOCK *)d->p0)->ip, 4);
        __builtin_memcpy(port, &((BINET_ADDR_BLOCK *)d->p0)->port, 2);
        if (cid->b_sync_recv) {
            memset(cid->p_sync_buf, 0, 0x30);
        } else {
            dma_pump_release_block(mediusLibnetbRecvPump, d->p0, (int)d->p1);
            cid->msg_head = cid->msg_head->next;
        }
    }
    if (cid->b_sync_recv) {
        d = (CID_DATA *)cid->p_sync_buf;
        if (!cid->b_sync_outstanding) {
            if (!d->p0 && !d->s0) {
                msg.msg_type = 0x10;
                msg.cid_ee = cid->cid_ee;
                vec.nLength = 0;
                vec.nTotalSize = 0;
                ret = init_vblock_trans(&msg, 0xC, &vec);
                if (!ret)
                    cid->b_sync_outstanding = 1;
            }
        }
    }
    return ret;
}

int MEDIUS_LIBNETB_SECTION(sceBInetSend) sceBInetSend(void *cd, unsigned int *buf, CID_B cid_b, void *ptr, int count, int *pflags, int ms)
{
    CID_DATA msg;
    RT_DATA_VECTOR vec;
    *pflags = 0;
    vec.nLength = 0;
    vec.nTotalSize = 0;
    vec.aData[vec.nLength].pData = ptr;
    vec.aData[vec.nLength].nSize = count;
    vec.nTotalSize += count;
    vec.nLength++;
    memset(&msg, 0, sizeof(msg));
    msg.msg_type = 9;
    msg.cid_ee = ((CID *)cid_b)->cid_ee;
    msg.count = count;
    msg.flags = *pflags;
    if (init_vblock_trans(&msg, sizeof(msg), &vec) != 0)
        count = 0;
    return count;
}



int MEDIUS_LIBNETB_SECTION(sceBInetSendTo) sceBInetSendTo(void *cd, void *buf, CID_B socket, const void *data, unsigned int size, int *status, BSOCKADDR *address, unsigned int port, int unused) {
    CID *ctx = socket;
    CID_DATA req;
    unsigned char message[0x36];
    RT_DATA_VECTOR list;
    unsigned short port_value;
    unsigned char *p = message;

    *status = 0;
    list.nLength = 0;
    list.nTotalSize = 0;
    list.aData[list.nLength].pData = (void *)data;
    list.aData[list.nLength].nSize = size;
    list.nTotalSize += size;
    list.nLength++;
    memset(&req, 0, sizeof(req));
    req.msg_type = 10;
    req.cid_ee = ctx->cid_ee;
    req.count = size;
    req.addr_count = 1;
    __builtin_memcpy(p, &req, sizeof(req));
    p += sizeof(req);
    __builtin_memcpy(p, address->ip.b, 4);
    p += 4;
    port_value = port;
    __builtin_memcpy(p, &port_value, 2);
    if (init_vblock_trans(message, 0x36, &list)) {
        return 0;
    }
    return size;
}


int MEDIUS_LIBNETB_SECTION(sceBInetVSend) sceBInetVSend(void *cd, unsigned int *buf, CID_B cid_b, RT_DATA_VECTOR *p_vector, int *pflags, int ms)
{
    CID_DATA msg;
    RT_U4BYTE n;
    *pflags = 0;
    memset(&msg, 0, sizeof(msg));
    msg.msg_type = 9;
    msg.cid_ee = ((CID *)cid_b)->cid_ee;
    msg.count = p_vector->nTotalSize;
    msg.flags = *pflags;
    return init_vblock_trans(&msg, sizeof(msg), p_vector) ? 0 : p_vector->nTotalSize;
}

typedef struct { CID_DATA data; BIP4 ip; BPORT port; } CID_DATA_TO;
int MEDIUS_LIBNETB_SECTION(sceBInetVSendTo) sceBInetVSendTo(void *cd, unsigned int *buf, CID_B cid_b, RT_DATA_VECTOR *p_vector, int *pflags, BSOCKADDR *addr, int port)
{
    CID_DATA tmp;
    CID_DATA_TO msg;
    short p;
    CID_DATA_TO *m = &msg;
    register int n __asm__("$5"); // fake match: register pinning
    register int ten __asm__("$2"); // fake match: register pinning
    register int sz __asm__("$5"); // fake match: register pinning
    register int one __asm__("$6"); // fake match: register pinning
    *pflags = 0;
    memset(&tmp, 0, sizeof(tmp));
    tmp.cid_ee = ((CID *)cid_b)->cid_ee;
    n = p_vector->nTotalSize;
    ten = 10;
    one = 1;
    tmp.count = n;
    sz = 0x36;
    __asm__(""); // fake match: scheduling
    tmp.addr_count = one;
    tmp.msg_type = ten;
    m->data = tmp;
    __builtin_memcpy(&m->ip, &addr->ip, 4);
    p = port;
    m->port = *(BPORT *)&p;
    {
    int r = init_vblock_trans(m, sz, p_vector);
    __asm__("" :: "r"(m)); // fake match: register pinning
    return r ? 0 : p_vector->nTotalSize;
    }
}

int MEDIUS_LIBNETB_SECTION(sceBInetSendEcho) sceBInetSendEcho(void *cd, unsigned int *buf, CID_B cid_b, unsigned short seq, BSOCKADDR *paddr)
{
    CID_DATA tmp;
    CID_DATA_TO msg;
    RT_DATA_VECTOR vec;
    short p = 0;
    CID_DATA_TO *m = &msg;
    register int one __asm__("$4"); // fake match: register pinning
    vec.nLength = 0;
    vec.nTotalSize = 0;
    memset(&tmp, 0, sizeof(tmp));
    tmp.msg_type = 12;
    tmp.cid_ee = ((CID *)cid_b)->cid_ee;
    tmp.count = 0;
    one = 1;
    tmp.addr_count = one;
    m->data = tmp;
    __builtin_memcpy(&m->ip, &paddr->ip, 4);
    p = seq;
    m->port = *(BPORT *)&p;
    return init_vblock_trans(m, 0x36, &vec) == 0;
}

int MEDIUS_LIBNETB_SECTION(sceBInetControl) sceBInetControl(void *cd, unsigned int *buf, CID_B cid_b, int code, void *ptr, int len)
{
    CID_CONTROL msg;
    RT_DATA_VECTOR vec;
    memset(&msg, 0, sizeof(msg));
    msg.msg_type = 13;
    msg.cid_ee = ((CID *)cid_b)->cid_ee;
    msg.code = code;
    msg.data_len = len;
    vec.nLength = 0;
    vec.nTotalSize = 0;
    vec.aData[vec.nLength].pData = ptr;
    vec.aData[vec.nLength].nSize = len;
    vec.nTotalSize += len;
    vec.nLength++;
    return init_vblock_trans(&msg, sizeof(msg), &vec);
}

int MEDIUS_LIBNETB_SECTION(sceBInetGetAvailBytesToRead) sceBInetGetAvailBytesToRead(CID_B cid_b, int *pflags)
{
    CID *cid = (CID *)cid_b;
    CID_DATA *d;
    int n = 0;
    *pflags = 0;
    if (cid->msg_head) {
        d = (CID_DATA *)cid->msg_head->p0;
        n = d->count;
        if (n == 0)
            *pflags = d->flags;
    }
    return n;
}

int MEDIUS_LIBNETB_SECTION(sceBInetDisplayLibnetbState) sceBInetDisplayLibnetbState(void)
{
    return 0;
}

int MEDIUS_LIBNETB_SECTION(sceBInetIsOpened) sceBInetIsOpened(CID_B cid_b, int *pbOpened)
{
    CID *cid = (CID *)cid_b;
    *pbOpened = cid->b_opened;
    return cid->result;
}

int MEDIUS_LIBNETB_SECTION(sceBInetUpdate) sceBInetUpdate(void *cd)
{
    unsigned char *p0;
    int n0;
    unsigned char *p1;
    int n1;
    int ret;
    CID_DATA *d;
    CID_CONTROL *c;
    p0 = 0;
    p1 = 0;
    n0 = 0;
    n1 = 0;
    dma_pump_update(mediusLibnetbSendPump);
    while (1) {
        ret = dma_pump_get_block(mediusLibnetbRecvPump, &p0, &n0, &p1, &n1);
        if (!p0 || n0 <= 0)
            return ret;
        switch ((unsigned int)((CID *)p0)->msg_type) {
        case 1:
            process_create_block((CID *)p0);
            dma_pump_release_block(mediusLibnetbRecvPump, p0, (int)p1);
            break;
        case 3:
            process_open_response((CID_STATE_UPDATE *)p0);
            dma_pump_release_block(mediusLibnetbRecvPump, p0, (int)p1);
            break;
        case 14:
        case 15:
        case 16:
            process_sync_block((CID_SYNC *)p0);
            dma_pump_release_block(mediusLibnetbRecvPump, p0, (int)p1);
            break;
        case 6:
        case 7:
        case 8:
            d = (CID_DATA *)p0;
            d->p0 = d;
            d->p1 = p1;
            d->s0 = n0;
            d->s1 = n1;
            process_data_block((CID_DATA *)p0);
            continue;
        case 13:
            c = (CID_CONTROL *)p0;
            c->p0 = c;
            c->p1 = p1;
            c->s0 = n0;
            c->s1 = n1;
            process_control_block((CID_CONTROL *)p0);
            dma_pump_release_block(mediusLibnetbRecvPump, p0, (int)p1);
            break;
        case 0: case 2: case 4: case 5: case 9: case 10: case 11: case 12:
        default:
            dma_pump_release_block(mediusLibnetbRecvPump, p0, (int)p1);
            break;
        }
    }
}

int MEDIUS_LIBNETB_SECTION(sceBLibnetInitialize) sceBLibnetInitialize(void *cd, unsigned int *buf)
{
    LNB_PROC_INFO info;
    LNB_PUMP_PARAM param;
    int size;
    unsigned int *p;
    LNB_PROC_INFO *recv_info;
    LNB_PROC_INFO *send_info;
    memset(D_001AF2C0 + 0x200, 0, 0x20);
    memset(D_001AF2C0_b + 0x240, 0, 0x20);
    D_167EE4 = 0;
    p = buf;
    size = strlen(D_167EE0) + 0x24;
    param.size = 0x2000;
    param.buf = D_001AF2C0 + 0x200;
    if (dma_pump_startup(&param, &mediusLibnetbRecvPump) != 0)
        return -0x21F;
    param.size = 0x2000;
    param.buf = D_001AF2C0_b + 0x240;
    if (dma_pump_startup(&param, &mediusLibnetbSendPump) != 0)
        return -0x21F;
    p++;
    if (dma_pump_get_local_proc_info(mediusLibnetbRecvPump, &info) != 0)
        return -0x21C;
    recv_info = (LNB_PROC_INFO *)p;
    p = buf + 5;
    *recv_info = info;
    if (dma_pump_get_local_proc_info(mediusLibnetbSendPump, &info) != 0)
        return -0x21C;
    send_info = (LNB_PROC_INFO *)p;
    p = buf + 9;
    *send_info = info;
    strcpy((char *)p, D_167EE0);
    if (CallRpc(cd, 0x37, buf, size, size) < 0)
        return -0x21E;
    if (dma_pump_set_remote_proc_info(mediusLibnetbRecvPump, recv_info) != 0)
        return -0x21C;
    if (dma_pump_set_remote_proc_info(mediusLibnetbSendPump, send_info) != 0)
        return -0x21C;
    printf("EE Version: %s\n", D_167EE0);
    printf("IOP Version: %s\n", (char *)p);
    if (strlen((char *)p) != strlen(D_167EE0))
        return -0x21C;
    if (strcmp((char *)p, D_167EE0) != 0)
        return -0x21C;
    D_167EE4 = 1;
    return 0;
}

int MEDIUS_LIBNETB_SECTION(sceBLibnetTerminate) sceBLibnetTerminate(void *cd, unsigned int *buf)
{
    int i;
    for (i = 999; i != -1; i--) {
        sceBInetUpdate(cd);
        DelayThread(100);
    }
    if (CallRpc(cd, 0x38, buf, 0, 4) < 0) return -0x21E;
    for (i = 999; i != -1; i--) {
        sceBInetUpdate(cd);
        DelayThread(100);
    }
    if (dma_pump_shutdown(mediusLibnetbRecvPump) != 0) return -0x21C;
    if (dma_pump_shutdown(mediusLibnetbSendPump) != 0) return -0x21C;
    mediusLibnetbSendPump = 0;
    mediusLibnetbRecvPump = 0;
    return 0;
}

int MEDIUS_LIBNETB_SECTION(init_vblock_trans) init_vblock_trans(void *msg, int size, RT_DATA_VECTOR *vec)
{
    unsigned char *p0;
    int n0;
    unsigned char *p1;
    int n1;
    unsigned char *cur;
    int cnt;
    unsigned char *src;
    int n;
    int chunk;
    int i;

    if (dma_pump_request_block(mediusLibnetbSendPump, size + vec->nTotalSize, &p0, &n0, &p1, &n1))
        return -0x222;
    src = (unsigned char *)msg;
    n = size;
    cur = p0;
    cnt = n0;
    if (src && n > 0) {
        chunk = n < cnt ? n : cnt;
        if (chunk) {
            memcpy(cur, src, chunk);
            cur += chunk;
            src += chunk;
            n -= chunk;
            cnt -= chunk;
        }
        if (!cnt) {
            cur = p1;
            cnt = n1;
        }
        if (n) {
            memcpy(cur, src, n);
            cur += n;
            cnt -= n;
        }
    }
    for (i = 0; i < vec->nLength; ) {
        src = (unsigned char *)vec->aData[i].pData;
        n = vec->aData[i].nSize;
        i++;
        if (src && n > 0) {
            chunk = n < cnt ? n : cnt;
            if (chunk) {
                memcpy(cur, src, chunk);
                cur += chunk;
                src += chunk;
                n -= chunk;
                cnt -= chunk;
            }
            if (!cnt) {
                cur = p1;
                cnt = n1;
            }
            if (n) {
                memcpy(cur, src, n);
                cur += n;
                cnt -= n;
            }
        }
    }
    dma_pump_send_block(mediusLibnetbSendPump, p0, p1);
    return 0;
}

int MEDIUS_LIBNETB_SECTION(process_create_block) process_create_block(CID *p_cid)
{
    CID *p = mediusLibnetbCidList;
    while (p) {
        if (p->cid_ee == p_cid->cid_ee) {
            p->cid_iop = p_cid->cid_iop;
            p->result = p_cid->result;
            p = 0;
        } else {
            p = p->next;
        }
    }
    return 0;
}

int MEDIUS_LIBNETB_SECTION(process_open_response) process_open_response(CID_STATE_UPDATE *p_up)
{
    CID *p = mediusLibnetbCidList;
    while (p) {
        if (p->cid_ee == p_up->cid_ee) {
            int r = p_up->result;
            p->result = r;
            if (r == 0)
                p->b_opened = 1;
            p = 0;
        } else {
            p = p->next;
        }
    }
    return 0;
}

int MEDIUS_LIBNETB_SECTION(process_data_block) process_data_block(CID_DATA *msg)
{
    CID *cid = mediusLibnetbCidList;
    CID_DATA *d;
    CID_DATA *t;
    CID_DATA *head;
    CID_DATA *n;
    char *dst;
    int handled = 0;

    msg->next = 0;
    while (cid) {
        if (cid->cid_ee == msg->cid_ee) {
            if (cid->b_sync_recv) {
                cid->b_sync_outstanding = 0;
                d = (CID_DATA *)cid->p_sync_buf;
                memcpy(d, msg->p0, msg->s0);
                d->s0 = msg->s0;
                d->p0 = cid->p_sync_buf;
                dst = (char *)d + d->s0;
                if (msg->p1) {
                    if (msg->s1 > 0) {
                        memcpy(dst, msg->p1, msg->s1);
                        d->s0 += msg->s1;
                    }
                }
                d->p1 = 0;
                d->s1 = 0;
                d->next = 0;
            } else {
                head = cid->msg_head;
                if (!head) {
                    cid->msg_head = msg;
                } else {
                    d = head;
                    t = d->next;
                    if (!t) {
                        d->next = msg;
                    } else {
                        do {
                            d = t;
                            if (!d) {
                                handled = 1;
                                goto next;
                            }
                            n = d->next;
                            t = n;
                        } while (n);
                        d->next = msg;
                    }
                }
                handled = 1;
            }
next:
            cid = 0;
        } else {
            cid = cid->next;
        }
    }
    if (!handled)
        dma_pump_release_block(mediusLibnetbRecvPump, msg->p0, (int)msg->p1);
    return 0;
}

int MEDIUS_LIBNETB_SECTION(process_control_block) process_control_block(CID_CONTROL *p_ctrl)
{
    CID *p = mediusLibnetbCidList;
    while (p) {
        if (p->cid_ee == p_ctrl->cid_ee) {
            int total = p_ctrl->data_len;
            int n = p_ctrl->s0 - 0x24;
            char *buf = __builtin_alloca(total);
            char *dst;
            int len;
            memcpy(buf, (char *)p_ctrl->p0 + 0x24, n);
            total -= n; do { } while (0);
            dst = buf + n;
            if (p_ctrl->p1) {
                len = p_ctrl->s1;
                if (total >= len) memcpy(dst, p_ctrl->p1, len);
            }
            p = 0;
        } else {
            p = p->next;
        }
    }
    return 0;
}

int MEDIUS_LIBNETB_SECTION(process_sync_block) process_sync_block(CID_SYNC *p_sync)
{
    CID *p = mediusLibnetbCidList;
    while (p) {
        if (p->cid_ee == p_sync->cid_ee) {
            p->b_sync_outstanding = 0;
            p = 0;
        } else {
            p = p->next;
        }
    }
    return 0;
}
