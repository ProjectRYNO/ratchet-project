#include "common.h"
#include "../../../rt_util/rt_memory.h"

#define MEDIUS_LNPLAT_SECTION(name) __attribute__((section(".medius_lnplat_" #name)))

// Retained assembly and compiled functions keep their original retail slots.
#if !defined(M2CTX) && !defined(PERMUTER) && !defined(ALLOW_NONMATCHING)
#undef INCLUDE_ASM
#define INCLUDE_ASM(FOLDER, NAME) \
    __asm__(".section .medius_lnplat_" #NAME ",\"ax\",@progbits\n" \
            ".set noat\n.set noreorder\n" \
            ".include \"" FOLDER "/" #NAME ".s\"\n" \
            ".set reorder\n.set at\n.text\n")
#endif

typedef int RT_4BYTE;
typedef RT_MEMORY_ALIGNED LIBNETB_MEM_ALIGNED;

RT_4BYTE MEDIUS_LNPLAT_SECTION(libnetb_mem_alloc) libnetb_mem_alloc(void **pp_block, int size)
{
    return rt_memory_allocate(pp_block, size) == 0 ? 0 : -1;
}

RT_4BYTE MEDIUS_LNPLAT_SECTION(libnetb_mem_free) libnetb_mem_free(void **pp_block)
{
    RT_4BYTE result = -1;

    if (rt_memory_free(pp_block) == 0) result = 0;
    return result;
}

RT_4BYTE MEDIUS_LNPLAT_SECTION(libnetb_mem_align_alloc) libnetb_mem_align_alloc(RT_MEMORY_ALIGNED *p_aligned, unsigned int size, unsigned short alignment)
{
    return rt_memory_align_alloc(p_aligned, size, alignment) == 0 ? 0 : -1;
}

RT_4BYTE MEDIUS_LNPLAT_SECTION(libnetb_mem_align_free) libnetb_mem_align_free(LIBNETB_MEM_ALIGNED *p_aligned)
{
    RT_4BYTE result = -1;

    if (rt_memory_align_free(p_aligned) == 0) result = 0;
    return result;
}
