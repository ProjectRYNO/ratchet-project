#include "common.h"

#define MEDIUS_DMAPUMP_SECTION(name) __attribute__((section(".medius_dmapump_" #name)))

// Retained assembly and compiled functions keep their original retail slots.
#if !defined(M2CTX) && !defined(PERMUTER) && !defined(ALLOW_NONMATCHING)
#undef INCLUDE_ASM
#define INCLUDE_ASM(FOLDER, NAME) \
    __asm__(".section .medius_dmapump_" #NAME ",\"ax\",@progbits\n" \
            ".set noat\n.set noreorder\n" \
            ".include \"" FOLDER "/" #NAME ".s\"\n" \
            ".set reorder\n.set at\n.text\n")
#endif

typedef struct { void *pAlloc; void *pUse; } RT_MEMORY_ALIGNED;
typedef struct DMA_CTRL DMA_CTRL;
typedef struct { int size; char *buf; char *end; DMA_CTRL *ctrl; } DMA_PROC_INFO;
typedef struct DMA_PUMP {
    int sema;
    int count;
    int dma_id[5];
    char *rd;
    char *wr;
    DMA_PROC_INFO local;
    DMA_PROC_INFO remote;
    RT_MEMORY_ALIGNED aligned;
} DMA_PUMP;
int DeleteSema(int);
int libnetb_mem_free(void **pp);
int libnetb_mem_align_free(RT_MEMORY_ALIGNED *p);
int dma_pump_get_local_proc_info(DMA_PUMP *pump, DMA_PROC_INFO *info);
int dma_pump_set_remote_proc_info(DMA_PUMP *pump, DMA_PROC_INFO *info);
int dma_pump_shutdown(DMA_PUMP *pump);
int dma_pump_send_block(void);

struct DMA_CTRL { int rd_off; int pad[3]; int wr_off; };
typedef struct { int size; int ctrl; } DMA_PUMP_PARAM;
typedef struct { int count; int max_count; int init_count; int wait_threads; unsigned int attr; unsigned int option; } EE_SEMA;
void *memset(void *, int, unsigned int);
int CreateSema(EE_SEMA *);
int libnetb_mem_alloc(void **pp, int size);
int libnetb_mem_align_alloc(RT_MEMORY_ALIGNED *p, unsigned int size, unsigned short align);
int MEDIUS_DMAPUMP_SECTION(dma_pump_startup) dma_pump_startup(DMA_PUMP_PARAM *p, DMA_PUMP **out)
{
    DMA_PUMP *pump = 0;
    EE_SEMA sema;
    DMA_CTRL *ctrl;
    int size;
    if (libnetb_mem_alloc((void **)&pump, 0x4C) != 0) return -1;
    memset(pump, 0, 0x4C);
    if (libnetb_mem_align_alloc(&pump->aligned, p->size, 0x40) != 0) {
        libnetb_mem_free((void **)&pump);
        return -1;
    }
    memset(pump->aligned.pUse, 0, p->size);
    size = p->size;
    ctrl = (DMA_CTRL *)(p->ctrl | 0x20000000);
    pump->local.size = size;
    pump->local.buf = (char *)((unsigned int)pump->aligned.pUse | 0x20000000);
    pump->local.end = (char *)(((unsigned int)pump->aligned.pUse | 0x20000000) + p->size);
    pump->local.ctrl = ctrl;
    pump->local.ctrl->rd_off = 0;
    pump->local.ctrl->wr_off = 0;
    pump->rd = pump->local.buf;
    pump->wr = pump->local.buf;
    memset(&sema, 0, sizeof(sema));
    sema.init_count = 1;
    sema.max_count = 1;
    pump->sema = CreateSema(&sema);
    *out = pump;
    return 0;
}

int MEDIUS_DMAPUMP_SECTION(dma_pump_get_local_proc_info) dma_pump_get_local_proc_info(DMA_PUMP *pump, DMA_PROC_INFO *info)
{
    *info = pump->local;
    return 0;
}

int MEDIUS_DMAPUMP_SECTION(dma_pump_set_remote_proc_info) dma_pump_set_remote_proc_info(DMA_PUMP *pump, DMA_PROC_INFO *info)
{
    pump->remote = *info;
    return 0;
}

int MEDIUS_DMAPUMP_SECTION(dma_pump_shutdown) dma_pump_shutdown(DMA_PUMP *pump)
{
    DMA_PUMP *p = pump;
    DeleteSema(p->sema);
    libnetb_mem_align_free(&p->aligned);
    libnetb_mem_free((void **)&p);
    return 0;
}

int MEDIUS_DMAPUMP_SECTION(dma_pump_request_block) dma_pump_request_block(DMA_PUMP *pump, int size, char **ppData, int *pSize1, char **ppData2, int *pSize2)
{
    unsigned int nblk, total, avail1, avail2;
    char *wr, *rdpos, *hdr;
    unsigned int chunk, rest;
    nblk = (((unsigned int)size + 8) >> 6) + ((((unsigned int)size + 8) & 0x3f) != 0);
    total = nblk << 6;
    wr = pump->wr;
    rdpos = pump->local.buf + pump->local.ctrl->rd_off;
    if (rdpos < wr) {
        avail1 = pump->local.end - wr;
        avail2 = rdpos - pump->local.buf;
    } else if (rdpos > wr) {
        avail1 = rdpos - wr;
        avail2 = 0;
    } else {
        avail2 = rdpos - pump->local.buf;
        avail1 = pump->local.end - rdpos;
    }
    if (avail2) avail2 -= 0x40;
    else avail1 -= 0x40;
    if (avail1 + avail2 < total) return -1;
    hdr = *(char * volatile *)&pump->wr;
    memset(hdr, 0, 8);
    ((int *)hdr)[0] = size;
    ((int *)hdr)[1] = nblk;
    *ppData = hdr + 8;
    *ppData2 = 0;
    chunk = total < avail1 ? total : avail1;
    *pSize1 = chunk - 8;
    pump->wr += chunk;
    *pSize2 = 0;
    if (pump->wr >= pump->local.end) {
        rest = total < avail1 ? 0 : total - avail1;
        pump->wr = pump->local.buf;
        *pSize2 = rest;
        if (rest) {
            *ppData2 = pump->local.buf;
            pump->wr += rest;
        }
    }
    pump->count++;
    return 0;
}

int MEDIUS_DMAPUMP_SECTION(dma_pump_send_block) dma_pump_send_block(void)
{
    return 0;
}

typedef struct { void *data; void *addr; unsigned int size; unsigned int mode; } SIF_DMA;
int sceSifSetDma(SIF_DMA *, int);
typedef struct { unsigned int data; unsigned int addr; unsigned int size; unsigned int mode; } sceSifDmaData;
int sceSifDmaStat(int);
int MEDIUS_DMAPUMP_SECTION(dma_pump_update) dma_pump_update(DMA_PUMP *pump)
{
    sceSifDmaData dma[3];
    int i;
    int slot = -1;
    int n = 0;
    int old;
    char *rd, *wr;

    for (i = 0; i < 5; i++) {
        if (pump->dma_id[i]) {
            if (sceSifDmaStat(pump->dma_id[i]) >= 0) continue;
            pump->dma_id[i] = 0;
        }
        slot = i;
    }
    if (slot == -1) return 0;
    if (pump->count) {
        memset(dma, 0, sizeof(dma));
        wr = pump->wr;
        rd = pump->rd;
        if (rd < wr) {
            dma[n].data = (unsigned int)(rd);
            dma[n].size = wr - rd;
            dma[n].addr = (unsigned int)(pump->remote.buf + (rd - pump->local.buf));
        } else if (wr < rd) {
            dma[n].data = (unsigned int)(rd);
            dma[n].size = pump->local.end - rd;
            dma[n].addr = (unsigned int)(pump->remote.buf + (rd - pump->local.buf));
            n++;
            dma[n].data = (unsigned int)(pump->local.buf);
            dma[n].size = wr - pump->local.buf;
            dma[n].addr = (unsigned int)(pump->remote.buf);
        } else {
            dma[n].data = (unsigned int)(pump->local.buf);
            dma[n].size = pump->local.size;
            dma[n].addr = (unsigned int)(pump->remote.buf);
        }
        n++;
        old = pump->local.ctrl->wr_off;
        pump->local.ctrl->wr_off = wr - pump->local.buf;
        dma[n].data = (unsigned int)(&pump->local.ctrl->wr_off);
        dma[n].size = 0x10;
        dma[n].addr = (unsigned int)(&pump->remote.ctrl->wr_off);
        pump->dma_id[slot] = sceSifSetDma((SIF_DMA *)dma, n + 1);
        if (pump->dma_id[slot]) {
            pump->count = 0;
            pump->rd = pump->wr;
        } else {
            pump->local.ctrl->wr_off = old;
        }
    }
    return 0;
}

int MEDIUS_DMAPUMP_SECTION(dma_pump_get_block) dma_pump_get_block(DMA_PUMP *pump, char **pdata, int *len1, char **ptr2, int *len2)
{
    char *rd, *blkend;
    int blk, left, tail;
    DMA_CTRL *ctrl;
    *pdata = 0;
    *len1 = 0;
    *ptr2 = 0;
    ctrl = pump->local.ctrl;
    *len2 = 0;
    rd = pump->rd;
    if (rd == pump->local.buf + ctrl->wr_off) return 0;
    *pdata = rd + 8;
    blk = ((int *)rd)[1] << 6;
    blkend = rd + blk;
    tail = blk - (pump->local.end - rd);
    if (pump->local.end < blkend) {
        left = pump->local.end - *pdata;
        *len1 = left;
        *ptr2 = pump->local.buf;
        *len2 = ((int *)rd)[0] - left;
        pump->rd = pump->local.buf + tail;
    } else {
        pump->rd += blk;
        *len1 = ((int *)rd)[0];
        if (pump->local.end == blkend) pump->rd = pump->local.buf;
    }
    pump->count++;
    return 0;
}

int MEDIUS_DMAPUMP_SECTION(dma_pump_release_block) dma_pump_release_block(DMA_PUMP *pump)
{
    SIF_DMA dma;
    unsigned int size;

    if (--pump->count == 0) {
        size = sizeof(dma);
        pump->local.ctrl->rd_off = pump->rd - pump->local.buf;
        memset(&dma, 0, size);
        dma.data = pump->local.ctrl;
        dma.size = size;
        dma.addr = pump->remote.ctrl;
        sceSifSetDma(&dma, 1);
    }
    return 0;
}
