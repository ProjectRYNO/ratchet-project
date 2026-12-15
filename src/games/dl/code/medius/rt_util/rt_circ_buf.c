#include "common.h"
#include "rt_circ_buf.h"
#include "rt_memory.h"

#define MEDIUS_CIRC_SECTION(name) __attribute__((section(".medius_circ_" #name)))
#define RT_INVALID_PARAM 2

// Retained assembly and compiled functions keep their original retail slots.
#if !defined(M2CTX) && !defined(PERMUTER) && !defined(ALLOW_NONMATCHING)
#undef INCLUDE_ASM
#define INCLUDE_ASM(FOLDER, NAME) \
    __asm__(".section .medius_circ_" #NAME ",\"ax\",@progbits\n" \
            ".set noat\n.set noreorder\n" \
            ".include \"" FOLDER "/" #NAME ".s\"\n" \
            ".set reorder\n.set at\n.text\n")
#endif

extern void *memset(void *pointer, int value, unsigned int size);
extern void *memcpy(void *destination, const void *source, unsigned int size);

int MEDIUS_CIRC_SECTION(rt_circ_buf_create) rt_circ_buf_create(RT_CIRC_BUF *buffer, unsigned int size, unsigned char *scratch)
{
    int result;

    if (!buffer) return RT_INVALID_PARAM;
    if (!size) return RT_INVALID_PARAM;
    memset(buffer, 0, sizeof(RT_CIRC_BUF));
    result = rt_memory_allocate_init_zero((void **)&buffer->pBuf, size);
    if (result) return RT_MEMORY_ALLOC_ERROR;
    if (!buffer->pBuf) return RT_MEMORY_ALLOC_ERROR;
    buffer->pScratchBuf = scratch;
    buffer->nSize = size;
    buffer->nEndPos = 0;
    buffer->nUsed = 0;
    buffer->nStartPos = 0;
    return result;
}

int MEDIUS_CIRC_SECTION(rt_circ_buf_destroy) rt_circ_buf_destroy(RT_CIRC_BUF *buffer)
{
    if (!buffer) return RT_INVALID_PARAM;
    if (buffer->pBuf) rt_memory_free((void **)&buffer->pBuf);
    buffer->nStartPos = 0;
    buffer->nEndPos = 0;
    buffer->nSize = 0;
    buffer->nUsed = 0;
    return 0;
}

int MEDIUS_CIRC_SECTION(rt_circ_buf_clear) rt_circ_buf_clear(RT_CIRC_BUF *buffer)
{
    if (!buffer) return RT_INVALID_PARAM;
    buffer->nStartPos = 0;
    buffer->nEndPos = 0;
    buffer->nUsed = 0;
    return 0;
}

int MEDIUS_CIRC_SECTION(rt_circ_buf_free) rt_circ_buf_free(RT_CIRC_BUF *buffer, unsigned int size)
{
    unsigned int used = 0;
    int result;

    if (!buffer) return RT_INVALID_PARAM;
    if (size) {
        result = rt_circ_buf_get_used(buffer, &used);
        if (result != 0) return result;
        if (used >= size) {
            if (size < buffer->nSize - buffer->nStartPos) {
                buffer->nStartPos = buffer->nStartPos + size;
            } else {
                buffer->nStartPos = size - (buffer->nSize - buffer->nStartPos);
            }
            buffer->nUsed -= size;
            do { } while (0);
            result = rt_circ_buf_normalize(buffer, 0);
            if (result != 0) return result;
        } else {
            return RT_CIRC_BUF_ERROR;
        }
    }
    return 0;
}

int MEDIUS_CIRC_SECTION(rt_circ_buf_use) rt_circ_buf_use(RT_CIRC_BUF *buffer, unsigned int size)
{
    unsigned int avail = 0;
    int result;

    if (!buffer) return RT_INVALID_PARAM;
    if (size) {
        result = rt_circ_buf_get_avail(buffer, &avail);
        if (result != 0) return result;
        if (avail >= size) {
            if (size < buffer->nSize - buffer->nEndPos) {
                buffer->nEndPos = buffer->nEndPos + size;
            } else {
                buffer->nEndPos = size - (buffer->nSize - buffer->nEndPos);
            }
            buffer->nUsed += size;
            do { } while (0);
            result = rt_circ_buf_normalize(buffer, 0);
            if (result != 0) return result;
        } else {
            return RT_CIRC_BUF_ERROR;
        }
    }
    return 0;
}

int MEDIUS_CIRC_SECTION(rt_circ_buf_store) rt_circ_buf_store(RT_CIRC_BUF *buffer, unsigned char *source, unsigned int size)
{
    int result;
    unsigned int avail = 0;
    unsigned int tail;

    if (!buffer) return RT_INVALID_PARAM;
    if (!source) return RT_INVALID_PARAM;
    if (!size) return RT_INVALID_PARAM;
    result = rt_circ_buf_get_avail(buffer, &avail);
    if (result != 0) return result;
    if (avail >= size) {
        tail = buffer->nSize - buffer->nEndPos;
        if (tail >= size) {
            memcpy(buffer->pBuf + buffer->nEndPos, source, size);
            buffer->nUsed += size;
            buffer->nEndPos += size;
            if (buffer->nEndPos == buffer->nSize) buffer->nEndPos = 0;
        } else {
            memcpy(buffer->pBuf + buffer->nEndPos, source, tail);
            size -= tail;
            buffer->nUsed += tail;
            memcpy(buffer->pBuf, source + tail, size);
            buffer->nUsed += size;
            buffer->nEndPos = size;
        }
        return 0;
    }
    return RT_CIRC_BUF_ERROR;
}

int MEDIUS_CIRC_SECTION(rt_circ_buf_copy) rt_circ_buf_copy(unsigned char *dest, RT_CIRC_BUF *buffer, unsigned int size)
{
    int result;
    unsigned int used = 0;
    unsigned int nowrap = 0;

    if (!dest) return RT_INVALID_PARAM;
    if (!buffer) return RT_INVALID_PARAM;
    if (!size) return RT_INVALID_PARAM;
    result = rt_circ_buf_get_used(buffer, &used);
    if (result != 0) return result;
    if (used >= size) {
        result = rt_circ_buf_get_used_nowrap(buffer, &nowrap);
        if (result != 0) return result;
        if (nowrap >= size) {
            memcpy(dest, buffer->pBuf + buffer->nStartPos, size);
        } else {
            memcpy(dest, buffer->pBuf + buffer->nStartPos, nowrap);
            memcpy(dest + nowrap, buffer->pBuf, size - nowrap);
        }
        return 0;
    }
    return RT_CIRC_BUF_ERROR;
}

int MEDIUS_CIRC_SECTION(rt_circ_buf_normalize) rt_circ_buf_normalize(RT_CIRC_BUF *buffer, int force)
{
    if (!buffer) return RT_INVALID_PARAM;
    if (force && !buffer->pScratchBuf) return RT_CIRC_BUF_NO_SCRATCH_BUF;
    return rt_circ_buf_normalize_with_buf(buffer, force, buffer->pScratchBuf);
}

int MEDIUS_CIRC_SECTION(rt_circ_buf_normalize_with_buf) rt_circ_buf_normalize_with_buf(RT_CIRC_BUF *buffer, int force, unsigned char *scratch)
{
    unsigned int used = 0;
    int result = 0;

    if (!buffer) return RT_INVALID_PARAM;
    if (force && !scratch) return RT_INVALID_PARAM;
    if (buffer->nStartPos) {
        result = rt_circ_buf_get_used(buffer, &used);
        if (result) return result;
        if (!used) {
            buffer->nStartPos = 0;
            buffer->nEndPos = 0;
        } else if (force == 1) {
            result = rt_circ_buf_copy(scratch, buffer, used);
            if (result) return result;
            result = rt_circ_buf_clear(buffer);
            if (result) return result;
            result = rt_circ_buf_store(buffer, scratch, used);
            if (result) return result;
        }
    }
    return 0;
}

int MEDIUS_CIRC_SECTION(rt_circ_buf_get_used) rt_circ_buf_get_used(RT_CIRC_BUF *buffer, unsigned int *used)
{
    if (!buffer) return RT_INVALID_PARAM;
    if (!used) return RT_INVALID_PARAM;
    *used = buffer->nUsed;
    return 0;
}

int MEDIUS_CIRC_SECTION(rt_circ_buf_get_used_nowrap) rt_circ_buf_get_used_nowrap(RT_CIRC_BUF *buffer, unsigned int *used)
{
    if (!buffer) return RT_INVALID_PARAM;
    if (!used) return RT_INVALID_PARAM;
    if (buffer->nUsed) {
        if (buffer->nStartPos < buffer->nEndPos)
            *used = buffer->nEndPos - buffer->nStartPos;
        else
            *used = buffer->nSize - buffer->nStartPos;
    } else {
        *used = 0;
    }
    return 0;
}

int MEDIUS_CIRC_SECTION(rt_circ_buf_get_avail) rt_circ_buf_get_avail(RT_CIRC_BUF *buffer, unsigned int *avail)
{
    if (!buffer) return RT_INVALID_PARAM;
    if (!avail) return RT_INVALID_PARAM;
    *avail = buffer->nSize - buffer->nUsed;
    return 0;
}

int MEDIUS_CIRC_SECTION(rt_circ_buf_get_avail_nowrap) rt_circ_buf_get_avail_nowrap(RT_CIRC_BUF *buffer, unsigned int *avail)
{
    if (!buffer) return RT_INVALID_PARAM;
    if (!avail) return RT_INVALID_PARAM;
    if (buffer->nUsed == buffer->nSize) {
        *avail = 0;
    } else if (buffer->nEndPos >= buffer->nStartPos) {
        *avail = buffer->nSize - buffer->nEndPos;
    } else {
        *avail = buffer->nStartPos - buffer->nEndPos;
    }
    return 0;
}

int MEDIUS_CIRC_SECTION(rt_circ_buf_get_start_used_ptr) rt_circ_buf_get_start_used_ptr(RT_CIRC_BUF *buffer, unsigned char **pointer)
{
    int result;
    unsigned int used = 0;

    if (!buffer) return RT_INVALID_PARAM;
    if (!pointer) return RT_INVALID_PARAM;
    result = rt_circ_buf_get_used(buffer, &used);
    if (result) return result;
    if (used) {
        *pointer = &buffer->pBuf[buffer->nStartPos];
    } else {
        return RT_CIRC_BUF_ERROR;
    }
    return 0;
}

int MEDIUS_CIRC_SECTION(rt_circ_buf_get_start_avail_ptr) rt_circ_buf_get_start_avail_ptr(RT_CIRC_BUF *buffer, unsigned char **pointer)
{
    int result;
    unsigned int avail = 0;

    if (!buffer) return RT_INVALID_PARAM;
    if (!pointer) return RT_INVALID_PARAM;
    result = rt_circ_buf_get_avail(buffer, &avail);
    if (result) return result;
    if (avail) {
        *pointer = &buffer->pBuf[buffer->nEndPos];
    } else {
        return RT_CIRC_BUF_ERROR;
    }
    return 0;
}

int MEDIUS_CIRC_SECTION(rt_circ_buf_is_wrapped) rt_circ_buf_is_wrapped(RT_CIRC_BUF *buffer, int *wrapped)
{
    int r = 2;
    int one = (buffer != 0);
    if (buffer && wrapped) {
        if (buffer->nStartPos < buffer->nEndPos || buffer->nUsed == 0 || buffer->nStartPos == 0) *wrapped = 0; else *wrapped = one;
        r = 0;
    }
    return r;
}

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/rt_util/rt_circ_buf", func_01EA73F8);
