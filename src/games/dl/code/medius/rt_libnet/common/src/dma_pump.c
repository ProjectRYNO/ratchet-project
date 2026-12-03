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

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/rt_libnet/common/src/dma_pump", dma_pump_startup);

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

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/rt_libnet/common/src/dma_pump", dma_pump_request_block);

int MEDIUS_DMAPUMP_SECTION(dma_pump_send_block) dma_pump_send_block(void)
{
    return 0;
}

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/rt_libnet/common/src/dma_pump", dma_pump_update);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/rt_libnet/common/src/dma_pump", dma_pump_get_block);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/rt_libnet/common/src/dma_pump", dma_pump_release_block);
