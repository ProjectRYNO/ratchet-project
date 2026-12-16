#include "common.h"
#include "../../rt_util/rt_pack.h"

#define MEDIUS_MMSG_SECTION(name) __attribute__((section(".medius_mmsg_" #name)))

// Retained assembly and compiled functions keep their original retail slots.
#if !defined(M2CTX) && !defined(PERMUTER) && !defined(ALLOW_NONMATCHING)
#undef INCLUDE_ASM
#define INCLUDE_ASM(FOLDER, NAME) \
    __asm__(".section .medius_mmsg_" #NAME ",\"ax\",@progbits\n" \
            ".set noat\n.set noreorder\n" \
            ".include \"" FOLDER "/" #NAME ".s\"\n" \
            ".set reorder\n.set at\n.text\n")
#endif

typedef unsigned int MediusTransactionId;

typedef struct { // 0x18
    /* 0x00 */ int worldId;
    /* 0x04 */ int sourceClientIndex;
    /* 0x08 */ int msgClass;
    /* 0x0C */ int msgType;
    /* 0x10 */ MediusTransactionId transactionId;
    /* 0x14 */ unsigned int clientContextId;
} MediusMessageDest;

typedef struct { // 0xC
    /* 0x00 */ int status;
    /* 0x04 */ int exceptExtent;
    /* 0x08 */ unsigned int retryTimeout;
} MediusExceptionEvent;

typedef struct MediusMessage_ { // 0x4C
    /* 0x00 */ RT_PACK_BUFFER buffer;
    /* 0x14 */ RT_PACK_BUFFER save;
    /* 0x28 */ unsigned char version;
    /* 0x2C */ unsigned int length;
    /* 0x30 */ unsigned char transactionState;
    /* 0x34 */ MediusTransactionId transactionId;
    /* 0x38 */ unsigned int clientContextId;
    /* 0x3C */ int status;
    /* 0x40 */ MediusExceptionEvent exceptionEvent;
} MediusMessage;

typedef struct { // 0x20
    /* 0x00 */ int (*constructIn)(MediusMessage *, void *);
    /* 0x04 */ int (*constructOut)(MediusMessage *, unsigned int);
    /* 0x08 */ char pad8[0x14];
    /* 0x1C */ unsigned int (*getObjectSize)(unsigned int);
} MediusMessageInterface;

extern MediusMessageInterface MediusMessage_I;
// Last transaction id handed out by _getTransactionId (0x0016A078).
extern unsigned int mediusMessageLastTransactionId;

void *memset(void *, int, unsigned int);
int send(MediusMessage *msg, MediusMessageDest *dest);
unsigned int _getTransactionId(unsigned int id);
int _packMessage(int mode, RT_PACK_BUFFER *pBuffer, MediusMessage *pMsg);
int _packTransaction(int mode, RT_PACK_BUFFER *pBuffer, MediusMessage *pMsg);

MediusMessageDest MEDIUS_MMSG_SECTION(MediusMessageDestCreate) MediusMessageDestCreate(int worldId, int sourceClientIndex, int msgClass, int msgType, MediusTransactionId transactionId, unsigned int clientContextId)
{
    MediusMessageDest dest;
    dest.worldId = worldId;
    dest.sourceClientIndex = sourceClientIndex;
    dest.msgClass = msgClass;
    dest.msgType = msgType;
    dest.transactionId = transactionId;
    dest.clientContextId = clientContextId;
    return dest;
}

unsigned int MEDIUS_MMSG_SECTION(_getTransactionId) _getTransactionId(unsigned int id)
{
    if (id < 0xFFFFFFFF) return id;
    if (mediusMessageLastTransactionId == 0xFFFFFFFF) mediusMessageLastTransactionId = 0;
    return ++mediusMessageLastTransactionId;
}

int MEDIUS_MMSG_SECTION(_packTransaction) _packTransaction(int mode, RT_PACK_BUFFER *pBuffer, MediusMessage *pMsg)
{
    unsigned char *pState = &pMsg->transactionState;
    if (!rt_pack_1byte(mode, pBuffer, (char *)pState)) return -0xA;
    if (*pState) {
        if (!rt_pack_anything(mode, pBuffer, &pMsg->transactionId, 4)) return -0x15;
        if (!rt_pack_anything(mode, pBuffer, &pMsg->clientContextId, 4)) return -0x15;
        if (*pState >= 2) {
            if (!rt_pack_anything(mode, pBuffer, &pMsg->status, 4)) return -0x15;
        }
        if (pMsg->transactionState == 4) {
            if (!rt_pack_anything(mode, pBuffer, &pMsg->exceptionEvent.exceptExtent, 4)
                || !rt_pack_anything(mode, pBuffer, &pMsg->exceptionEvent.status, 4)
                || !rt_pack_anything(mode, pBuffer, &pMsg->exceptionEvent.retryTimeout, 4)) return -0x15;
        }
    }
    if (mode == RT_UNPACK) {
        pBuffer->end = pBuffer->cursor + pMsg->length;
    }
    return 0;
}

int MEDIUS_MMSG_SECTION(_packMessage) _packMessage(int mode, RT_PACK_BUFFER *pBuffer, MediusMessage *pMsg)
{
    if (pBuffer == 0) return -0x15;
    if (pMsg == 0) return -0x15;
    if (!rt_pack_anything(mode, pBuffer, &pMsg->length, 4) || !rt_pack_1byte(mode, pBuffer, (char *)&pMsg->version)) return -0xA;
    return _packTransaction(mode, pBuffer, pMsg);
}

int MEDIUS_MMSG_SECTION(constructIn) constructIn(MediusMessage *msg, void *data)
{
    if (msg == 0) return -0x15;
    if (data == 0) return -0x15;
    memset(msg, 0, 0x4C);
    rt_init_pack_buffer(&msg->buffer, data, (char *)data + 0x4C);
    msg->save = msg->buffer;
    return _packMessage(2, &msg->buffer, msg);
}

int MEDIUS_MMSG_SECTION(constructOut) constructOut(MediusMessage *msg, unsigned int size)
{
    unsigned int rest = size - 0x4C;
    char *p;
    if (msg == 0) return -0x15;
    if (size < 0x4C) return -0x15;
    memset(msg, 0, 0x4C);
    p = (char *)msg + 0x4C;
    rt_init_pack_buffer(&msg->buffer, p, p + rest);
    msg->buffer.cursor += 0x4C;
    msg->save = msg->buffer;
    msg->version = 1;
    return 0;
}

int MediusSendMessage(int msgClass, int msgType, unsigned int length, void *data);
void *memmove(void *, const void *, unsigned int);

int MEDIUS_MMSG_SECTION(send) send(MediusMessage *msg, MediusMessageDest *dest)
{
    RT_PACK_BUFFER buf;
    int r;
    unsigned int hdr, body;
    char *p;
    if (msg == 0) return -0x15;
    if (dest == 0) return -0x15;
    buf = msg->buffer;
    buf.cursor = buf.begin;
    r = _packMessage(1, &buf, msg);
    if (r) return r;
    hdr = buf.cursor - buf.begin;
    body = msg->buffer.cursor - msg->save.cursor;
    buf.cursor = buf.begin;
    msg->length = body + hdr + (msg->buffer.bitOffset > 0);
    if (!rt_pack_anything(1, &buf, &msg->length, 4)) return -0xA;
    if (body) {
        p = msg->save.cursor - hdr;
        memmove(p, buf.begin, hdr);
    } else {
        p = msg->buffer.begin;
    }
    return MediusSendMessage(dest->msgClass, dest->msgType, msg->length, p) ? -5 : 0;
}

int MEDIUS_MMSG_SECTION(sendResponse) sendResponse(MediusMessage *msg, MediusMessageDest *req)
{
    if (msg == 0) return -0x15;
    if (req == 0) return -0x15;
    msg->transactionId = req->transactionId;
    msg->clientContextId = req->clientContextId;
    msg->transactionState = 3;
    return send(msg, req);
}

int MEDIUS_MMSG_SECTION(sendRequest) sendRequest(MediusMessage *msg, MediusMessageDest *req)
{
    if (msg == 0) return -0x15;
    if (req == 0) return -0x15;
    msg->transactionId = _getTransactionId(-1);
    msg->clientContextId = req->clientContextId;
    msg->transactionState = 1;
    return send(msg, req);
}

int MEDIUS_MMSG_SECTION(sendResult) sendResult(MediusMessageDest *dest, int status)
{
    MediusMessage *m;
    unsigned int (*gos)(unsigned int);
    if (dest == 0) return -0x15;
    if (status < 0) return -0x15;
    gos = MediusMessage_I.getObjectSize;
    m = __builtin_alloca(gos(0));
    MediusMessage_I.constructOut(m, gos(0));
    m->transactionId = dest->transactionId;
    m->clientContextId = dest->clientContextId;
    m->status = status;
    m->transactionState = 2;
    return send(m, dest);
}

int MEDIUS_MMSG_SECTION(sendException) sendException(MediusMessageDest *dest, int status, int extent, unsigned int retry)
{
    MediusMessage *m;
    unsigned int (*gos)(unsigned int);
    if (dest == 0) return -0x15;
    if (status >= 0) return -0x15;
    gos = MediusMessage_I.getObjectSize;
    m = __builtin_alloca(gos(0));
    MediusMessage_I.constructOut(m, gos(0));
    m->transactionId = dest->transactionId;
    m->clientContextId = dest->clientContextId;
    m->status = status;
    m->exceptionEvent.exceptExtent = extent;
    m->exceptionEvent.status = status;
    m->exceptionEvent.retryTimeout = retry;
    m->transactionState = 4;
    return send(m, dest);
}

unsigned int MEDIUS_MMSG_SECTION(getObjectSize___dupe3) getObjectSize___dupe3(unsigned int size)
{
    return size + 0x98;
}
