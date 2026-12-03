#include "common.h"
#include "../../rt_util/rt_memory.h"
#include "sequence.h"

extern void *memcpy(void *destination, const void *source, unsigned int size);

#define MEDIUS_SEQUENCE_SECTION(name) __attribute__((section(".medius_sequence_" #name)))

// Retained assembly and compiled functions keep their original retail slots.
#if !defined(M2CTX) && !defined(PERMUTER) && !defined(ALLOW_NONMATCHING)
#undef INCLUDE_ASM
#define INCLUDE_ASM(FOLDER, NAME) \
    __asm__(".section .medius_sequence_" #NAME ",\"ax\",@progbits\n" \
            ".set noat\n.set noreorder\n" \
            ".include \"" FOLDER "/" #NAME ".s\"\n" \
            ".set reorder\n.set at\n.text\n")
#endif

CSequence *MEDIUS_SEQUENCE_SECTION(CreateSequence) CreateSequence(void)
{
    CSequence *pSequence = 0;
    unsigned int i;

    rt_memory_allocate_init_zero((void **)&pSequence, sizeof(CSequence));
    if (pSequence) {
        pSequence->m_eMedia = ExtraNetStreamMediaAudioType;
        pSequence->m_eThreshold = THRESHOLD_LOW;
        pSequence->m_iNext = 0;
        pSequence->m_nBlockCount = 0;
        for (i = 0; i < SEQ_BLOCKS; i++) {
            pSequence->m_Blocks[i].nSequence = 0;
            pSequence->m_Blocks[i].nSize = 0;
        }
    }
    return pSequence;
}

void MEDIUS_SEQUENCE_SECTION(DestroySequence) DestroySequence(CSequence *pSequence)
{
    if (pSequence) rt_memory_free((void **)&pSequence);
}

void MEDIUS_SEQUENCE_SECTION(InitSequence) InitSequence(CSequence *pSequence)
{
    unsigned int i;

    pSequence->m_eThreshold = THRESHOLD_LOW;
    pSequence->m_eMedia = ExtraNetStreamMediaAudioType;
    pSequence->m_iNext = 0;
    pSequence->m_nBlockCount = 0;
    for (i = 0; i < SEQ_BLOCKS; i++) {
        pSequence->m_Blocks[i].nSequence = 0;
        pSequence->m_Blocks[i].nSize = 0;
    }
}

void MEDIUS_SEQUENCE_SECTION(AddSequence) AddSequence(CSequence *pSequence, NetStreamMediaAudioType eMedia, unsigned int nSequence, unsigned char *pBuffer, unsigned int cbSize)
{
    unsigned int index = nSequence & (SEQ_BLOCKS - 1);

    if (cbSize > 248 || !pSequence || !cbSize) return;
    pSequence->m_eMedia = eMedia;
    if (pSequence->m_nBlockCount == 0 && pSequence->m_iNext < nSequence)
        pSequence->m_iNext = nSequence;
    if ((int)(nSequence - pSequence->m_iNext) < 0) {
        if ((int)(pSequence->m_iNext - nSequence) < SEQ_BLOCKS) return;
        pSequence->m_iNext = nSequence;
    } else if ((int)(nSequence - pSequence->m_iNext) >= SEQ_BLOCKS) {
        InitSequence(pSequence);
        pSequence->m_eMedia = eMedia;
        pSequence->m_iNext = nSequence;
    }
    while ((int)(nSequence - pSequence->m_iNext) >= SEQ_BLOCKS) {
        if (pSequence->m_Blocks[pSequence->m_iNext & (SEQ_BLOCKS - 1)].nSize) {
            pSequence->m_Blocks[pSequence->m_iNext & (SEQ_BLOCKS - 1)].nSize = 0;
            pSequence->m_eThreshold = THRESHOLD_HIGH;
            pSequence->m_nBlockCount--;
        }
        pSequence->m_iNext++;
    }
    if (pSequence->m_Blocks[index].nSize) {
        pSequence->m_Blocks[index].nSize = 0;
        pSequence->m_nBlockCount--;
    }
    pSequence->m_Blocks[index].nSequence = nSequence;
    if (cbSize) {
        memcpy((char *)(index * sizeof(SEQBLOCK) + 24) + (unsigned int)pSequence, pBuffer, cbSize);
        pSequence->m_Blocks[index].nSize = cbSize;
        pSequence->m_nBlockCount++;
    }
    if (pSequence->m_eThreshold == THRESHOLD_LOW && pSequence->m_nBlockCount > 4)
        pSequence->m_eThreshold = THRESHOLD_NORMAL;
    if (pSequence->m_nBlockCount > 47) pSequence->m_eThreshold = THRESHOLD_HIGH;
}

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/StreamMedia/src/sequence", GetSequenceData);
