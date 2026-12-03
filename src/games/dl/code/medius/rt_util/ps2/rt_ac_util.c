#include "common.h"

#define MEDIUS_ACUTIL_SECTION(name) __attribute__((section(".medius_acutil_" #name)))

// Retained assembly and compiled functions keep their original retail slots.
#if !defined(M2CTX) && !defined(PERMUTER) && !defined(ALLOW_NONMATCHING)
#undef INCLUDE_ASM
#define INCLUDE_ASM(FOLDER, NAME) \
    __asm__(".section .medius_acutil_" #NAME ",\"ax\",@progbits\n" \
            ".set noat\n.set noreorder\n" \
            ".include \"" FOLDER "/" #NAME ".s\"\n" \
            ".set reorder\n.set at\n.text\n")
#endif

typedef struct {
    /* 0x0 */ void *pAlloc;
    /* 0x4 */ void *pUse;
} RT_MEMORY_ALIGNED;

typedef struct {
    /* 0x00 */ int status;
    /* 0x04 */ int pad04;
    /* 0x08 */ int pad08;
    /* 0x0C */ int f0C;
    /* 0x10 */ int pad10;
    /* 0x14 */ int pad14;
    /* 0x18 */ int f18;
    /* 0x1C */ int pad1C[5];
} IopThreadStatus; // 0x30

extern int ReferThreadStatus(int tid, IopThreadStatus *status);
extern int AddIntcHandler(int cause, int (*handler)(int), int next);
extern int RemoveIntcHandler(int cause, int id);
extern int rt_memory_align_free(void *memory);
extern int rt_memory_align_alloc_init_zero(RT_MEMORY_ALIGNED *memory, unsigned int size, unsigned short alignment);
extern void *memset(void *, int, unsigned int);
extern void FlushCache(int);
extern int sceSifGetOtherData(void *rd, void *src, void *dest, int size, int mode);
int rt_ac_get_total_interrupt_handlers(int *pCount);
int rt_ac_get_active_thread_count(int *pCount);
int rt_ac_get_remenant_thread_count(int *pCount);
int rt_ac_iop_memory_request(unsigned int iopAddr, unsigned int size, RT_MEMORY_ALIGNED *mem);
int rt_ac_free_iop_data(void *p);
int rt_ac_iop_relocatable_tweak(unsigned int *p, unsigned int size);
int my_intc_handler(int cause);
int get_n_intc(int cause, int id, int *pCount);

int MEDIUS_ACUTIL_SECTION(rt_ac_get_total_interrupt_handlers) rt_ac_get_total_interrupt_handlers(int *pCount)
{
    int r = 2;
    if (pCount) {
        get_n_intc(0, AddIntcHandler(0, my_intc_handler, -1), pCount);
        get_n_intc(1, AddIntcHandler(1, my_intc_handler, -1), pCount);
        get_n_intc(2, AddIntcHandler(2, my_intc_handler, -1), pCount);
        get_n_intc(3, AddIntcHandler(3, my_intc_handler, -1), pCount);
        get_n_intc(4, AddIntcHandler(4, my_intc_handler, -1), pCount);
        get_n_intc(5, AddIntcHandler(5, my_intc_handler, -1), pCount);
        get_n_intc(6, AddIntcHandler(6, my_intc_handler, -1), pCount);
        get_n_intc(7, AddIntcHandler(7, my_intc_handler, -1), pCount);
        get_n_intc(8, AddIntcHandler(8, my_intc_handler, -1), pCount);
        get_n_intc(9, AddIntcHandler(9, my_intc_handler, -1), pCount);
        get_n_intc(10, AddIntcHandler(10, my_intc_handler, -1), pCount);
        r = 0;
    }
    return r;
}

int MEDIUS_ACUTIL_SECTION(rt_ac_get_active_thread_count) rt_ac_get_active_thread_count(int *pCount)
{
    IopThreadStatus st;
    int r = 2;
    int n = 0;
    int i;
    if (pCount) {
        *pCount = 0;
        for (i = 0; i < 0x100;) {
            int tid = i++;
            if (ReferThreadStatus(tid, &st) != -1) {
                if (st.status) n++;
            }
        }
        *pCount = n;
        r = 0;
    }
    return r;
}

int MEDIUS_ACUTIL_SECTION(rt_ac_get_remenant_thread_count) rt_ac_get_remenant_thread_count(int *pCount)
{
    IopThreadStatus st;
    int r = 2;
    int n = 0;
    int i;
    if (pCount) {
        *pCount = 0;
        for (i = 0; i < 0x100;) {
            int tid = i++;
            if (ReferThreadStatus(tid, &st) != -1) {
                if (st.status == 0 && (st.f18 != 0 || st.f0C != 0)) n++;
            }
        }
        *pCount = n;
        r = 0;
    }
    return r;
}

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/rt_util/ps2/rt_ac_util", rt_ac_get_thread_info);

int MEDIUS_ACUTIL_SECTION(rt_ac_iop_memory_request) rt_ac_iop_memory_request(unsigned int iopAddr, unsigned int size, RT_MEMORY_ALIGNED *mem)
{
    char rd[0x1C];
    if (!mem) return 2;
    if (rt_memory_align_alloc_init_zero(mem, size, 0x40) != 0) return 100;
    if (!mem->pUse) return 100;
    memset(rd, 0, 0x1C);
    FlushCache(0);
    sceSifGetOtherData(rd, (void *)iopAddr, mem->pUse, size, 0);
    FlushCache(0);
    return 0;
}

int MEDIUS_ACUTIL_SECTION(rt_ac_free_iop_data) rt_ac_free_iop_data(void *p)
{
    rt_memory_align_free(p);
    return 0;
}

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/rt_util/ps2/rt_ac_util", rt_ac_iop_query);

int MEDIUS_ACUTIL_SECTION(rt_ac_iop_relocatable_tweak) rt_ac_iop_relocatable_tweak(unsigned int *p, unsigned int size)
{
    unsigned int *end = (unsigned int *)((char *)p + size);
    unsigned int w;
    unsigned int mask;
    while (p < end) {
        w = *p;
        switch (w >> 26) {
        case 0:
        case 2:
        case 3:
            mask = 0xFC000000;
            break;
        case 1:
        case 4:
        case 5:
        case 6:
        case 7:
        case 16:
        case 17:
        case 18:
        case 19:
            goto next;
        default:
            mask = 0xFFFF0000;
            break;
        }
        *p = w & mask;
next:
        p++;
    }
    return 0;
}

int MEDIUS_ACUTIL_SECTION(my_intc_handler) my_intc_handler(int cause)
{
    return 0;
}

int MEDIUS_ACUTIL_SECTION(get_n_intc) get_n_intc(int cause, int id, int *pCount)
{
    int n;
    if (id >= 0) {
        n = RemoveIntcHandler(cause, id);
        if (n > 0) {
            *pCount += n;
        }
    }
    return 0;
}
