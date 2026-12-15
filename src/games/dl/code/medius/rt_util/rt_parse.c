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
int rt_parse_reg_parser(unsigned int MessageType, unsigned int MessageClass, int (*pCallback)());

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
extern unsigned int rtParseMaxMessageSize;
extern int (*rtParsePreExecuteCallback)();
extern unsigned char rtParseFragmentId;

int MEDIUS_PARSE_SECTION(rt_parse_initialize) rt_parse_initialize(unsigned int MaxMessageSize, unsigned int MaxTypes, unsigned int MaxClasses, int (*pPreExecuteCallback)())
{
    int ret;
    unsigned long size;

    if (rtParseInitialized) return 1000;
    if (MaxTypes > 256) return 2;
    if (MaxClasses > 256) return 2;
    rtParseMaxTypes = MaxTypes;
    rtParseMaxClasses = MaxClasses;
    rtParseMaxMessageSize = MaxMessageSize;
    rtParsePreExecuteCallback = pPreExecuteCallback;
    ret = rt_memory_allocate_init_zero((void **)&gaTypeCount, MaxClasses * 4);
    if (ret) return ret;
    size = MaxClasses * MaxTypes * 4;
    ret = rt_memory_allocate_init_zero((void **)&rtParseParsers, size);
    if (ret) return ret;
    ret = rt_memory_allocate_init_zero((void **)&rtParseMessageBuffer, (unsigned long)MaxMessageSize * 3);
    if (ret) return ret;
    ret = rt_memory_allocate_init_zero(&rtParseMessageCounts, size);
    if (ret) return ret;
    rtParseInitialized = 1;
    ret = rt_parse_reg_parser(2, 0, rt_parse_fragment_handler);
    if (ret) return ret;
    rtParseFragmentId = 0;
    return 0;
}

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

int MEDIUS_PARSE_SECTION(rt_parse_register) rt_parse_register(unsigned int *pMessageType, unsigned int MessageClass, int (*pCallback)())
{
    unsigned int nType = 0;
    if (rtParseInitialized != 1) return 5;
    if (!rtParseParsers) return 5;
    if (!gaTypeCount) return 5;
    if (!pMessageType) return 2;
    if (MessageClass >= rtParseMaxClasses) return 2;
    if (gaTypeCount[MessageClass] > rtParseMaxTypes) return 1003;
    nType = gaTypeCount[MessageClass]++;
    rtParseParsers[MessageClass * rtParseMaxTypes + nType] = pCallback;
    *pMessageType = nType;
    return 0;
}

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

int MEDIUS_PARSE_SECTION(rt_parse_execute) rt_parse_execute(unsigned int a0, unsigned int a1, unsigned int a2, unsigned char *pMsg, unsigned int Length, int (*pPostCallback)())
{
    unsigned int arg0;
    unsigned int arg1;
    unsigned int arg2;
    unsigned int offset;
    unsigned int MessageClass;
    unsigned int MessageType;
    int (*pCallback)();
    int ret;

    if (rtParseInitialized != 1) return 5;
    if (!rtParseParsers) return 5;
    if (!gaTypeCount) return 5;
    if (!rtParseMessageBuffer) return 5;
    if (!rtParseMessageCounts) return 5;
    if (!pMsg) return 2;
    if (Length < 2) return 2;
    arg0 = a0;
    arg1 = a1;
    arg2 = a2;
    offset = 0;
    while (offset < Length) {
        MessageClass = pMsg[offset];
        MessageType = pMsg[offset + 1];
        offset += 2;
        if (MessageClass >= rtParseMaxClasses || MessageType >= rtParseMaxTypes) return 1001;
        if (rt_parse_get_callback(MessageClass, MessageType, &pCallback)) return 1001;
        if (!pCallback) return 1001;
        ((unsigned int *)rtParseMessageCounts)[MessageClass * rtParseMaxTypes + MessageType]++;
        memcpy(rtParseMessageBuffer, pMsg + offset, Length - offset);
        if (rtParsePreExecuteCallback) rtParsePreExecuteCallback(MessageClass, MessageType, arg0, arg1, arg2, rtParseMessageBuffer);
        ret = pCallback(arg0, arg1, arg2, rtParseMessageBuffer);
        if (ret < 0) return 1001;
        offset += ret;
        if (offset > Length) return 1001;
        if (pPostCallback) pPostCallback(&arg0, &arg1, &arg2);
    }
    return 0;
}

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

typedef struct { // 0x8
    void *pData;
    unsigned int nSize;
} RT_DATA_INFO;
typedef struct { // 0x48
    RT_DATA_INFO aData[8];
    unsigned int nTotalSize;
    int nLength;
} RT_DATA_VECTOR;

int MEDIUS_PARSE_SECTION(rt_parse_fragment_message) rt_parse_fragment_message(unsigned int MessageClass, unsigned int MessageType, unsigned char *pData, unsigned int Length,
                              int (*pSend)(RT_DATA_VECTOR *pVector, void *pUserData), void *pUserData)
{
    RT_PARSE_FRAG_HDR Header;
    RT_DATA_VECTOR Vector;
    unsigned char MsgId[2];
    unsigned int nChunk;
    unsigned int n1;
    int result;

    if (MessageClass >= rtParseMaxClasses) return 2;
    if (MessageType >= rtParseMaxTypes) return 2;
    if (!pData) return 2;
    if (!Length) return 2;
    if (!pSend) return 2;
    if (Length > rtParseMaxMessageSize) {
        nChunk = rtParseMaxMessageSize - 0x16;
        n1 = nChunk - 1;
        MsgId[0] = 0;
        MsgId[1] = 2;
        Header.Count = (Length + n1) / nChunk;
        Header.MsgClass = MessageClass;
        Header.MsgType = MessageType;
        Header.Id = rtParseFragmentId++;
        Header.TotalSize = Length;
        Header.Offset = 0;
        Header.pad6 = 0;
        for (Header.pad6 = 0; Header.pad6 < Header.Count; Header.pad6++) {
            Header.Len = Length - Header.Offset;
            if (Header.Len > rtParseMaxMessageSize - 0x16) Header.Len = rtParseMaxMessageSize - 0x16;
            Vector.nLength = 0;
            Vector.nTotalSize = 0;
            Vector.aData[Vector.nLength].pData = pData + Header.Offset;
            Vector.aData[Vector.nLength].nSize = Header.Len;
            Vector.nTotalSize += Header.Len;
            Vector.nLength++;
            if (Vector.nLength < 8) {
                Vector.aData[Vector.nLength].pData = &Header;
                Vector.aData[Vector.nLength].nSize = sizeof(RT_PARSE_FRAG_HDR);
                Vector.nTotalSize += sizeof(RT_PARSE_FRAG_HDR);
                Vector.nLength++;
            }
            if (Vector.nLength < 8) {
                Vector.aData[Vector.nLength].pData = MsgId;
                Vector.aData[Vector.nLength].nSize = 2;
                Vector.nTotalSize += 2;
                Vector.nLength++;
            }
            result = pSend(&Vector, pUserData);
            if (result) return result;
            Header.Offset += Header.Len;
        }
    } else {
        Vector.nLength = 0;
        Vector.nTotalSize = 0;
        MsgId[0] = MessageClass;
        MsgId[1] = MessageType;
        Vector.aData[Vector.nLength].pData = pData;
        Vector.aData[Vector.nLength].nSize = Length;
        Vector.nTotalSize += Length;
        Vector.nLength++;
        if (Vector.nLength < 8) {
            Vector.aData[Vector.nLength].pData = MsgId;
            Vector.aData[Vector.nLength].nSize = 2;
            Vector.nTotalSize += 2;
            Vector.nLength++;
        }
        result = pSend(&Vector, pUserData);
        if (result) return result;
    }
    return 0;
}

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

RT_PARSE_FRAG_MSG *MEDIUS_PARSE_SECTION(rt_parse_find_frag_msg) rt_parse_find_frag_msg(unsigned int a0, unsigned int a1, unsigned int a2, RT_PARSE_FRAG_HDR *pHdr)
{
    RT_PARSE_FRAG_MSG *pFrag = 0;
    RT_PARSE_FRAG_MSG *p;
    int freeSlot = -1;
    unsigned int i;

    if (!rtParseFragments) {
        if (rt_memory_allocate_init_zero((void **)&rtParseFragments, RT_PARSE_FRAG_SLOTS * sizeof(RT_PARSE_FRAG_MSG)) || !rtParseFragments) return 0;
    }
    for (i = 0; i < RT_PARSE_FRAG_SLOTS; i++) {
        p = &rtParseFragments[i];
        if (p->inUse) {
            if (p->Arg0 == a0 && p->Arg1 == a1 && p->Arg2 == a2 && p->Id == pHdr->Id && p->Count == pHdr->Count && p->TotalSize == pHdr->TotalSize) {
                if (p->MsgClass == pHdr->MsgClass) {
                    if (p->MsgType == pHdr->MsgType) {
                        pFrag = p;
                        break;
                    }
                }
            }
        } else {
            freeSlot = freeSlot == -1 ? i : freeSlot;
        }
    }
    if (pFrag) return pFrag;
    if (freeSlot != -1) {
        pFrag = &rtParseFragments[freeSlot];
        memset(pFrag, 0, sizeof(RT_PARSE_FRAG_MSG));
        pFrag->inUse = 1;
        pFrag->Arg0 = a0;
        pFrag->Arg1 = a1;
        pFrag->Arg2 = a2;
        pFrag->MsgClass = pHdr->MsgClass;
        pFrag->MsgType = pHdr->MsgType;
        pFrag->Count = pHdr->Count;
        pFrag->Id = pHdr->Id;
        pFrag->TotalSize = pHdr->TotalSize;
        rt_memory_allocate_init_zero(&pFrag->pBuffer, pFrag->TotalSize);
        if (!pFrag->pBuffer) {
            rt_memory_free(&pFrag->pBuffer);
            pFrag->inUse = 0;
            pFrag = 0;
        }
    }
    return pFrag;
}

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
