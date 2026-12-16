#include "common.h"
#include "../../rt_util/rt_memory.h"
#include "sequence.h"

#define MEDIUS_VSEQUENCE_SECTION(name) __attribute__((section(".medius_vsequence_" #name)))

// Retained assembly and compiled functions keep their original retail slots.
#if !defined(M2CTX) && !defined(PERMUTER) && !defined(ALLOW_NONMATCHING)
#undef INCLUDE_ASM
#define INCLUDE_ASM(FOLDER, NAME) \
    __asm__(".section .medius_vsequence_" #NAME ",\"ax\",@progbits\n" \
            ".set noat\n.set noreorder\n" \
            ".include \"" FOLDER "/" #NAME ".s\"\n" \
            ".set reorder\n.set at\n.text\n")
#endif

CVSequence *MEDIUS_VSEQUENCE_SECTION(CreateVSequence) CreateVSequence(void)
{
    CVSequence *pSequence = 0;
    unsigned int i;

    rt_memory_allocate_init_zero((void **)&pSequence, sizeof(CVSequence));
    if (pSequence) {
        pSequence->m_iNext = 0;
        pSequence->m_iLast = 0;
        pSequence->m_nBlockCount = 0;
        for (i = 0; i < SEQ_BLOCKS; i++) {
            pSequence->m_Blocks[i].nSequence = 0;
            pSequence->m_Blocks[i].nSize = 0;
        }
    }
    return pSequence;
}

void MEDIUS_VSEQUENCE_SECTION(DestroyVSequence) DestroyVSequence(CVSequence *pSequence)
{
    if (pSequence) rt_memory_free((void **)&pSequence);
}

void MEDIUS_VSEQUENCE_SECTION(AddVSequence) AddVSequence(CVSequence *pSequence, unsigned int nSequence, void *pBuffer, int cbSize)
{
    unsigned int index = nSequence & (SEQ_BLOCKS - 1);
    register int seq __asm__("$7") = nSequence & 0x1FFFFFFF; // fake match: register pinning
    VSEQBLOCK *pBlock;

    if (pSequence) {
        pBlock = &pSequence->m_Blocks[index];
        if (pBlock->nSize) {
            register unsigned int n __asm__("$3") = pBlock->nSequence; // fake match: register pinning
            register unsigned int x __asm__("$2") = ((n & (SEQ_BLOCKS - 1)) - seq) & 0x1FFFFFFF; // fake match: register pinning
            register unsigned int d __asm__("$3") = x - 1; // fake match: register pinning
            if (d <= 0xFFFFFFD) return;
            pBlock->nSize = 0;
            pSequence->m_nBlockCount--;
        }
        if (nSequence & 0x40000000) {
            register int m __asm__("$2") = pSequence->m_iLast & 0x1FFFFFFF; // fake match: register pinning
            register int y __asm__("$3") = seq - m; // fake match: register pinning
            register int t __asm__("$2") = y & 0x40; // fake match: register pinning
            if (t)
                pSequence->m_iLast = nSequence;
        }
        pBlock->nSequence = nSequence;
        if (cbSize == 0) return;
        if ((unsigned int)cbSize >= 505) return;
        memcpy(pBlock->data, pBuffer, cbSize);
        pBlock->nSize = cbSize;
        pSequence->m_nBlockCount++;
    }
}

unsigned int GetVDataBytes(CVSequence *pSequence);

unsigned int GetVDataBytes(CVSequence *pSequence);
void *memcpy(void *, const void *, unsigned int);

unsigned int MEDIUS_VSEQUENCE_SECTION(GetVDataBytes) GetVDataBytes(CVSequence *pSequence)
{
    unsigned int flags = 0;
    unsigned int total = 0;
    unsigned int iNext, seq, start, i, j, nSeq, tmp;

    if (!pSequence) return 0;
    iNext = pSequence->m_iNext;
    seq = iNext & 0x1FFFFFFF;
    start = iNext & (SEQ_BLOCKS - 1);
    if (!pSequence->m_nBlockCount) return 0;
    if (!pSequence->m_Blocks[start].nSize || !(pSequence->m_Blocks[start].nSequence & 0x20000000)) {
        i = start;
        for (;;) {
            i = (i + 1) & (SEQ_BLOCKS - 1);
            if (i == start) break;
            if (pSequence->m_Blocks[i].nSize && (pSequence->m_Blocks[i].nSequence & 0x20000000)) break;
        }
        nSeq = pSequence->m_Blocks[i].nSequence;
        tmp = nSeq & 0x1FFFFFFF;
        if (iNext < tmp) {
            pSequence->m_iNext = tmp;
            seq = tmp;
            start = nSeq & (SEQ_BLOCKS - 1);
        } else {
            return 0;
        }
    }
    i = start;
    for (j = 0; j < SEQ_BLOCKS; j++) {
        VSEQBLOCK *pBlock = &pSequence->m_Blocks[i];
        if (pBlock->nSequence & 0x20000000) {
            flags = pBlock->nSequence;
            total = pBlock->nSize;
            seq = flags & 0x1FFFFFFF;
            seq++;
        } else if (total == 0 || pBlock->nSize == 0 || seq != (pBlock->nSequence & 0x1FFFFFFF)) {
            total = 0;
        } else {
            total += pBlock->nSize;
            if (pBlock->nSequence & 0x40000000) break;
            seq++;
        }
        i = (i + 1) & (SEQ_BLOCKS - 1);
    }
    if (j == SEQ_BLOCKS) total = 0;
    if (total) pSequence->m_iNext = flags;
    return total;
}

int MEDIUS_VSEQUENCE_SECTION(GetVSequenceData) GetVSequenceData(CVSequence *pSequence, unsigned char *pBuffer, unsigned int cbBuffer)
{
    unsigned int total;
    unsigned int iNext, seq, start, i, j;
    VSEQBLOCK *pBlock;

    total = GetVDataBytes(pSequence);
    if (total == 0) return 0;
    if (cbBuffer < total) return -1;
    iNext = pSequence->m_iNext;
    seq = iNext & 0x1FFFFFFF;
    start = iNext & (SEQ_BLOCKS - 1);
    total = 0;
    if (!pSequence->m_nBlockCount) return 0;
    i = start;
    for (j = 0; j < SEQ_BLOCKS; j++) {
        pBlock = &pSequence->m_Blocks[i];
        if (pBlock->nSequence & 0x20000000) {
            memcpy(pBuffer + total, pBlock->data, pBlock->nSize);
            total += pBlock->nSize;
            pBlock->nSize = 0;
            seq = pBlock->nSequence & 0x1FFFFFFF;
            pSequence->m_nBlockCount--;
            seq++;
        } else if (total == 0 || pBlock->nSize == 0 || seq != (pBlock->nSequence & 0x1FFFFFFF)) {
            total = 0;
        } else {
            memcpy(pBuffer + total, pBlock->data, pBlock->nSize);
            total += pBlock->nSize;
            pBlock->nSize = 0;
            pSequence->m_nBlockCount--;
            if (pBlock->nSequence & 0x40000000) break;
            seq++;
        }
        i = (i + 1) & (SEQ_BLOCKS - 1);
    }
    if (j == SEQ_BLOCKS) total = 0;
    if (total) pSequence->m_iNext = seq + 1;
    return total;
}
