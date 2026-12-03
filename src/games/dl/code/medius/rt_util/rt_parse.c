#include "common.h"
#include "rt_time.h"

#define MEDIUS_PARSE_SECTION(name) __attribute__((section(".medius_parse_" #name)))

// Retained assembly and compiled functions keep their original retail slots.
#if !defined(M2CTX) && !defined(PERMUTER) && !defined(ALLOW_NONMATCHING)
#undef INCLUDE_ASM
#define INCLUDE_ASM(FOLDER, NAME) \
    __asm__(".section .medius_parse_" #NAME ",\"ax\",@progbits\n" \
            ".set noat\n.set noreorder\n" \
            ".include \"" FOLDER "/" #NAME ".s\"\n" \
            ".set reorder\n.set at\n.text\n")
#endif

// Header in front of every fragment of a split message.
typedef struct { // 0x14
    /* 0x00 */ unsigned char MsgClass;
    /* 0x01 */ unsigned char MsgType;
    /* 0x02 */ unsigned short Len;
    /* 0x04 */ unsigned short Count;
    /* 0x06 */ unsigned short pad6;
    /* 0x08 */ unsigned char Id;
    /* 0x09 */ unsigned char pad9[3];
    /* 0x0C */ unsigned int TotalSize;
    /* 0x10 */ unsigned int Offset;
} RT_PARSE_FRAG_HDR;

// Fragments arrive unaligned; the handler copies the header out through this wrapper.
typedef struct {
    RT_PARSE_FRAG_HDR h;
} __attribute__((packed)) RT_PARSE_FRAG_PK;

// One reassembly slot. Arg0-Arg2 are the handler's first three arguments, passed on to the
// message callback once every fragment has arrived.
typedef struct { // 0x34
    /* 0x00 */ int inUse;
    /* 0x04 */ unsigned int Count;
    /* 0x08 */ unsigned int Id;
    /* 0x0C */ unsigned int TotalSize;
    /* 0x10 */ unsigned int Received;
    /* 0x14 */ unsigned int nReceived;
    /* 0x18 */ unsigned int Arg0;
    /* 0x1C */ unsigned int Arg1;
    /* 0x20 */ unsigned int Arg2;
    /* 0x24 */ RT_TIME_STAMP Time;
    /* 0x2C */ unsigned char MsgClass;
    /* 0x2D */ unsigned char MsgType;
    /* 0x30 */ void *pBuffer;
} RT_PARSE_FRAG_MSG;

#define RT_PARSE_FRAG_SLOTS 256

extern int rt_memory_free(void **pointer);
extern int rt_parse_timeout_frag_msg(void);
extern void *memset(void *pointer, int value, unsigned int size);
extern void *memcpy(void *destination, const void *source, unsigned int size);
extern int rt_memory_allocate_init_zero(void **pointer, unsigned long size);
extern int rt_parse_get_callback(unsigned int MessageClass, unsigned int MessageType, int (**ppCallback)());
RT_PARSE_FRAG_MSG *rt_parse_find_frag_msg(unsigned int a0, unsigned int a1, unsigned int a2, RT_PARSE_FRAG_HDR *pHdr);
int rt_parse_fragment_handler(unsigned int a0, unsigned int a1, unsigned int a2, unsigned char *pMsg);

extern unsigned char rtParseInitialized;
extern unsigned char *rtParseMessageBuffer;
// Parser callbacks, indexed [MessageClass * rtParseMaxTypes + MessageType].
extern int (**rtParseParsers)();
// Registered message types per class (debug-info name).
extern unsigned int *gaTypeCount;
// Received-message counters, same indexing as rtParseParsers.
extern void *rtParseMessageCounts;
// 256 fragment-reassembly slots of 0x34 bytes.
extern RT_PARSE_FRAG_MSG *rtParseFragments;
extern unsigned int rtParseMaxTypes;
extern unsigned int rtParseMaxClasses;

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/rt_util/rt_parse", rt_parse_initialize);

int MEDIUS_PARSE_SECTION(rt_parse_shutdown) rt_parse_shutdown(void)
{
    unsigned int i;

    if (rtParseFragments) {
        for (i = 0; i < RT_PARSE_FRAG_SLOTS; i++) {
            if (rtParseFragments[i].pBuffer) rt_memory_free(&rtParseFragments[i].pBuffer);
        }
        rt_memory_free((void **)&rtParseFragments);
    }
    if (gaTypeCount) rt_memory_free((void **)&gaTypeCount);
    if (rtParseParsers) rt_memory_free((void **)&rtParseParsers);
    if (rtParseMessageBuffer) rt_memory_free((void **)&rtParseMessageBuffer);
    if (rtParseMessageCounts) rt_memory_free(&rtParseMessageCounts);
    rtParseInitialized = 0;
    return 0;
}

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/rt_util/rt_parse", rt_parse_register);

int MEDIUS_PARSE_SECTION(rt_parse_reg_parser) rt_parse_reg_parser(unsigned int MessageType, unsigned int MessageClass, int (*pCallback)())
{
    if (rtParseInitialized != 1) return 5;
    if (!rtParseParsers) return 5;
    if (!gaTypeCount) return 5;
    if (MessageType >= 256) return 2;
    if (MessageClass >= rtParseMaxClasses) return 2;
    if (gaTypeCount[MessageClass] > rtParseMaxTypes) return 1003;
    if (MessageType >= gaTypeCount[MessageClass]) {
        gaTypeCount[MessageClass] = MessageType;
        gaTypeCount[MessageClass]++;
    }
    if (rtParseParsers[MessageClass * rtParseMaxTypes + MessageType]) return 1002;
    rtParseParsers[MessageClass * rtParseMaxTypes + MessageType] = pCallback;
    return 0;
}

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/rt_util/rt_parse", rt_parse_execute);

int MEDIUS_PARSE_SECTION(rt_parse_get_callback) rt_parse_get_callback(unsigned int MessageClass, unsigned int MessageType, int (**ppCallback)())
{
    if (!ppCallback) return 2;
    *ppCallback = 0;
    if (rtParseInitialized != 1) return 5;
    if (!rtParseParsers) return 5;
    if (!gaTypeCount) return 5;
    if (MessageClass >= rtParseMaxClasses) return 2;
    if (MessageType >= rtParseMaxTypes) return 2;
    *ppCallback = rtParseParsers[MessageClass * rtParseMaxTypes + MessageType];
    if (*ppCallback) return 0;
    return 2;
}

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/rt_util/rt_parse", rt_parse_fragment_message);

int MEDIUS_PARSE_SECTION(rt_parse_timeout_frag_msg) rt_parse_timeout_frag_msg(void)
{
    unsigned int i;
    unsigned int elapsed;
    if (!rtParseFragments) return 0;
    for (i = 0; i < 256; i++) {
        if (rtParseFragments[i].inUse) {
            rt_time_elapsed(&rtParseFragments[i].Time, &elapsed);
            if (elapsed >= 30001) {
                rt_memory_free(&rtParseFragments[i].pBuffer);
                rtParseFragments[i].inUse = 0;
            }
        }
    }
    return 0;
}

int MEDIUS_PARSE_SECTION(rt_parse_update) rt_parse_update(void)
{
    return rt_parse_timeout_frag_msg();
}

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/rt_util/rt_parse", rt_parse_find_frag_msg);

int MEDIUS_PARSE_SECTION(rt_parse_fragment_handler) rt_parse_fragment_handler(unsigned int a0, unsigned int a1, unsigned int a2, unsigned char *pMsg)
{
    RT_PARSE_FRAG_HDR hdr;
    RT_PARSE_FRAG_MSG *pFrag;
    int (*pCallback)() = 0;

    if (!pMsg) return 2;
    hdr = ((RT_PARSE_FRAG_PK *)pMsg)->h;
    pFrag = rt_parse_find_frag_msg(a0, a1, a2, &hdr);
    if (pFrag) {
        memcpy((unsigned char *)pFrag->pBuffer + hdr.Offset, pMsg + sizeof(RT_PARSE_FRAG_HDR), hdr.Len);
        pFrag->Received += hdr.Len;
        pFrag->nReceived++;
        rt_time_start(&pFrag->Time);
        if (pFrag->nReceived == pFrag->Count) {
            rt_parse_get_callback(pFrag->MsgClass, pFrag->MsgType, &pCallback);
            if (pCallback) pCallback(pFrag->Arg0, pFrag->Arg1, pFrag->Arg2, pFrag->pBuffer);
            rt_memory_free(&pFrag->pBuffer);
            pFrag->inUse = 0;
        }
    }
    return hdr.Len + sizeof(RT_PARSE_FRAG_HDR);
}
