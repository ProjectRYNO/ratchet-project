#include "common.h"
#include "../../rt_util/rt_pack.h"

#define MEDIUS_DLIST_SECTION(name) __attribute__((section(".medius_dlist_" #name)))

// Retained assembly and compiled functions keep their original retail slots.
#if !defined(M2CTX) && !defined(PERMUTER) && !defined(ALLOW_NONMATCHING)
#undef INCLUDE_ASM
#define INCLUDE_ASM(FOLDER, NAME) \
    __asm__(".section .medius_dlist_" #NAME ",\"ax\",@progbits\n" \
            ".set noat\n.set noreorder\n" \
            ".include \"" FOLDER "/" #NAME ".s\"\n" \
            ".set reorder\n.set at\n.text\n")
#endif

typedef int MediusErrorCode;
typedef int MediusBool;
typedef int MediusCallbackStatus;
typedef unsigned int MediusTransactionId;
typedef void (*MediusDListActionCallback)();
typedef struct MediusDType_ MediusDType;

typedef struct {
    /* 0x00 */ MediusCallbackStatus error;
    /* 0x04 */ int exceptExtent;
    /* 0x08 */ unsigned int retryTimeout;
} MediusExceptionEvent;

typedef struct {
    /* 0x00 */ RT_PACK_BUFFER buffer;
    /* 0x14 */ RT_PACK_BUFFER save;
    /* 0x28 */ unsigned char version;
    /* 0x2c */ unsigned int length;
    /* 0x30 */ unsigned char transactionState;
    /* 0x34 */ MediusTransactionId transactionId;
    /* 0x38 */ unsigned int clientContextId;
    /* 0x3c */ MediusCallbackStatus status;
    /* 0x40 */ MediusExceptionEvent exceptionEvent;
} MediusMessage;

typedef struct {
    /* 0x00 */ MediusErrorCode (*constructIn)(MediusMessage *, void *);
    /* 0x04 */ MediusErrorCode (*constructOut)(MediusMessage *, unsigned int);
    /* 0x08 */ void *pad8;
    /* 0x0C */ MediusErrorCode (*send)(MediusMessage *, void *);
    /* 0x10 */ void *pad10[3];
    /* 0x1C */ unsigned int (*getObjectSize)(unsigned int);
} MediusMessageInterface;

typedef struct {
    /* 0x00 */ MediusDListActionCallback pUserCallback;
    /* 0x04 */ void *pUserData;
    /* 0x08 */ MediusDType *pUserType;
    /* 0x0c */ unsigned int fieldMask;
    /* 0x10 */ int serviceLevel;
} MediusDInterestCallback;

typedef struct {
    /* 0x00 */ int listId;
    /* 0x04 */ int pendingRequestId;
    /* 0x08 */ MediusTransactionId pendingTransactionId;
    /* 0x0c */ unsigned int instanceId;
    /* 0x10 */ unsigned int relationId;
    /* 0x14 */ int filterId;
    /* 0x18 */ MediusDListActionCallback pUserCallback;
    /* 0x1c */ void *pUserData;
    /* 0x20 */ MediusDType *pRowType;
    /* 0x24 */ unsigned int serviceLevel : 4;
    /* 0x28 */ MediusDInterestCallback *pInterestCallback;
    /* 0x2c */ void *pList;
} MediusDListSubscription;

// MediusDList interest id per list id (0x001B7908).
extern int mediusDListInterestIds[2];
// MediusDList subscription table, 32 entries of 0x30 (0x001B7930).
extern MediusDListSubscription mediusDListSubscriptions[32];
extern MediusMessageInterface MediusMessage_I;

void *memset(void *, int, unsigned int);
int rt_parse_reg_parser(int, int, void *);
int ParseMsg_(MediusMessage *pMsg);
void DestroyPlayerListMetaType(void);
void MediusDListCleanUpSubscriptions(void);
void ErrorEvent_(MediusDListSubscription *pSubscription, MediusMessage *pMsg, MediusCallbackStatus error, int extent, unsigned int retryTimeout);
int CallbackDListResponseHandler_(int connectionIndex, int worldId, int sourceClientIndex, void *pMsgData);
typedef void MediusDMetaType;
// MediusDList per-list player list meta types (0x001B7910).
extern MediusDMetaType *mediusDListMetaTypes[2];
// MediusDList player interest callback record (0x001B7918).
extern MediusDInterestCallback mediusDListPlayerInterestCallback;
MediusDMetaType *GetMediusDPlayerListMetaType(void);
MediusErrorCode RegisterCallbacks_(void);
MediusErrorCode SendDRequest_(MediusDListSubscription *pSubscription, int requestId, MediusTransactionId *pTransactionId);
MediusErrorCode SendSubscription_(MediusDListSubscription *pSubscription, MediusTransactionId *pTransactionId);
void FreeSubscription_(MediusDListSubscription *pSubscription);
typedef struct {
    /* 0x00 */ unsigned int (*getMask)(MediusDType *);
    /* 0x04 */ void *pad4[2];
    /* 0x0C */ MediusDMetaType *(*getMetaType)(MediusDType *);
} MediusDTypeInterface;
extern MediusDTypeInterface MediusDType_I;
MediusBool SuscriptionIsValid_(MediusDListSubscription *pSubscription);

unsigned int MEDIUS_DLIST_SECTION(GetNextInstanceId_) GetNextInstanceId_(void)
{
    int i;
    for (i = 0; i < 32; i++) {
        if (mediusDListSubscriptions[i].pUserCallback == 0) {
            return i;
        }
    }
    return 32;
}

MediusBool MEDIUS_DLIST_SECTION(SuscriptionIsValid_) SuscriptionIsValid_(MediusDListSubscription *pSubscription)
{
    if (pSubscription == 0) {
        return 0;
    }
    if (pSubscription < mediusDListSubscriptions && pSubscription > &mediusDListSubscriptions[32]) {
        return 0;
    }
    if (pSubscription->pUserCallback == 0) {
        return 0;
    }
    return (unsigned int)pSubscription->listId < 2;
}

void MEDIUS_DLIST_SECTION(MediusDListCleanUpSubscriptions) MediusDListCleanUpSubscriptions(void)
{
    MediusExceptionEvent event;
    MediusDListSubscription *pSubscription;
    int i;
    event.error = -937;
    event.exceptExtent = 200;
    event.retryTimeout = 0;
    pSubscription = mediusDListSubscriptions;
    for (i = 31; i >= 0; i--) {
        if (pSubscription->pUserCallback != 0) {
            pSubscription->pUserCallback(1, event.error, pSubscription->pendingTransactionId, &event, 0, 0, 0, pSubscription->pUserData);
            memset(pSubscription, 0, 0x30);
        }
        pSubscription++;
    }
}

MediusErrorCode MEDIUS_DLIST_SECTION(RegisterCallbacks_) RegisterCallbacks_(void)
{
    MediusErrorCode result = -1;
    if (rt_parse_reg_parser(0x22, 4, CallbackDListResponseHandler_) == 0) {
        result = 0;
    }
    return result;
}

MediusErrorCode MEDIUS_DLIST_SECTION(MediusDListInit) MediusDListInit(void)
{
    memset(mediusDListInterestIds, 0, 8);
    mediusDListInterestIds[0] = 0;
    mediusDListInterestIds[1] = 0;
    memset(mediusDListMetaTypes, 0, 8);
    mediusDListMetaTypes[0] = GetMediusDPlayerListMetaType();
    mediusDListMetaTypes[1] = GetMediusDPlayerListMetaType();
    memset(&mediusDListPlayerInterestCallback, 0, 0x14);
    return RegisterCallbacks_();
}

void MEDIUS_DLIST_SECTION(MediusDListCleanUp) MediusDListCleanUp(void)
{
    DestroyPlayerListMetaType();
    MediusDListCleanUpSubscriptions();
}

int MEDIUS_DLIST_SECTION(MediusGetInterestId) MediusGetInterestId(unsigned int id)
{
    int result = 1;
    if (id < 2) {
        result = mediusDListInterestIds[id];
    }
    return result;
}

typedef struct { // 0x18
    /* 0x00 */ int worldId;
    /* 0x04 */ int sourceClientIndex;
    /* 0x08 */ int msgClass;
    /* 0x0C */ int msgType;
    /* 0x10 */ MediusTransactionId transactionId;
    /* 0x14 */ unsigned int clientContextId;
} MediusMessageDest;

typedef struct { // 0x14
    /* 0x00 */ unsigned int fieldMask;
    /* 0x04 */ unsigned int instanceId;
    /* 0x08 */ unsigned int relationId;
    /* 0x0C */ int filterId;
    /* 0x10 */ unsigned short listId;
    /* 0x12 */ char level;
} MediusDListSubscribe;

typedef struct { // 0x10
    /* 0x00 */ unsigned int fieldMask;
    /* 0x04 */ unsigned short listId;
    /* 0x08 */ unsigned int instanceId;
    /* 0x0C */ char request;
} MediusDListRequest;

typedef struct { // 0x18
    /* 0x00 */ MediusCallbackStatus error;
    /* 0x04 */ unsigned int fieldMask;
    /* 0x08 */ unsigned int timeStamp;
    /* 0x0C */ unsigned int assocMask;
    /* 0x10 */ unsigned int subscriptionMask;
    /* 0x14 */ unsigned char action;
    /* 0x15 */ unsigned char numRows;
} MediusDListUpdate;

MediusMessageDest MediusMessageDestCreate(int worldId, int sourceClientIndex, int msgClass, int msgType, MediusTransactionId transactionId, unsigned int clientContextId);
MediusErrorCode MediusDListSubscribePack(int mode, MediusMessage *msg, MediusDListSubscribe *subscription);
MediusErrorCode MediusDListRequestPack(int mode, MediusMessage *msg, MediusDListRequest *pRequest);
MediusErrorCode MediusDListUpdatePack(int mode, MediusMessage *msg, MediusDListUpdate *update);
int UpdateDList_(MediusDListUpdate *pUpdate, MediusMessage *pMsg, MediusDListSubscription *pSubscription, char *pRowData);

typedef struct MediusDArgList_ MediusDArgList;
typedef struct { // 0x38
    /* 0x00 */ MediusErrorCode (*construct)(MediusDArgList *pArgList, RT_PACK_BUFFER *pMsg, MediusDMetaType *pMetaType, unsigned int fieldMask);
    /* 0x04 */ void *destruct;
    /* 0x08 */ unsigned short (*getTopFieldId)(MediusDArgList *pArgList);
    /* 0x0C */ void *getTopTypeId;
    /* 0x10 */ void *popField;
    /* 0x14 */ MediusErrorCode (*popFieldData)(MediusDArgList *pArgList, void *pFieldData, unsigned int size);
    /* 0x18 */ void *pushField;
    /* 0x1C */ void *pushRowData;
    /* 0x20 */ void *popRowData;
    /* 0x24 */ void (*rewindMask)(MediusDArgList *pArgList);
    /* 0x28 */ MediusErrorCode (*flush)(MediusDArgList *pArgList);
    /* 0x2C */ void *getNumArguments;
    /* 0x30 */ unsigned int (*getObjectSize)(void);
} MediusDArgListInterface;
extern const MediusDArgListInterface MediusDArgList_I;
typedef struct { // MediusDType function table at 0x001994A8 (MediusDType_I is its +0x28 slot)
    /* 0x00 */ void *slot00[13];
    /* 0x34 */ MediusDMetaType *(*getMetaType)(MediusDType *pType);
} MediusDTypeTable;
extern const MediusDTypeTable D_1994A8;

MediusErrorCode MEDIUS_DLIST_SECTION(SendSubscription_) SendSubscription_(MediusDListSubscription *pSubscription, MediusTransactionId *pTransactionId)
{
    MediusDListSubscribe sub;
    MediusMessageDest dest;
    MediusMessage *m;
    MediusErrorCode result;
    unsigned int (*gos)(unsigned int);
    dest = MediusMessageDestCreate(0, 0, 4, 0x20, -1, 1 << pSubscription->instanceId);
    gos = MediusMessage_I.getObjectSize;
    m = __builtin_alloca(gos(0x14));
    MediusMessage_I.constructOut(m, gos(0x14));
    sub.listId = pSubscription->listId;
    sub.level = pSubscription->serviceLevel;
    sub.filterId = pSubscription->filterId;
    sub.fieldMask = MediusDType_I.getMask(pSubscription->pRowType);
    sub.relationId = pSubscription->relationId;
    sub.instanceId = pSubscription->instanceId;
    if (sub.fieldMask == 0) return -0x15;
    result = MediusDListSubscribePack(1, m, &sub);
    if (result != 0) return result;
    result = MediusMessage_I.send(m, &dest);
    if (result != 0) return result;
    if (pTransactionId != 0) {
        *pTransactionId = m->transactionId;
        pSubscription->pendingTransactionId = m->transactionId;
    }
    return result;
}

MediusErrorCode MEDIUS_DLIST_SECTION(subscribe) subscribe(MediusDListSubscription **ppSubscription, MediusTransactionId *pTransactionId, unsigned int listId, unsigned int relationId, void *pFilter, MediusDType *pRowType, unsigned int level, MediusDListActionCallback pUserCallback, void *pUserData)
{
    unsigned int instanceId = GetNextInstanceId_();
    MediusDListSubscription *pSubscription;
    MediusErrorCode result;
    if (pUserCallback == 0) return -0x15;
    if (ppSubscription == 0) return -0x15;
    if (pRowType == 0) return -0x15;
    if (pFilter != 0) return -0x15;
    if (level >= 5) return -0x15;
    if (listId >= 2) return -0x15;
    if (instanceId >= 32) return -0x17;
    if (MediusDType_I.getMetaType(pRowType) != mediusDListMetaTypes[listId]) return -0x15;
    pSubscription = &mediusDListSubscriptions[instanceId];
    pSubscription->instanceId = instanceId;
    pSubscription->pUserCallback = pUserCallback;
    pSubscription->pUserData = pUserData;
    pSubscription->pRowType = pRowType;
    pSubscription->serviceLevel = level;
    pSubscription->listId = listId;
    pSubscription->relationId = relationId;
    pSubscription->filterId = 0;
    pSubscription->pInterestCallback = 0;
    result = SendSubscription_(pSubscription, pTransactionId);
    if (result != 0) {
        memset(pSubscription, 0, 0x30);
        return result;
    }
    *ppSubscription = pSubscription;
    pSubscription->pendingRequestId = 1;
    return result;
}

unsigned int MEDIUS_DLIST_SECTION(NextSubscriptionId_) NextSubscriptionId_(unsigned int subscriptionMask, unsigned int lastInstanceId)
{
    int i;
    for (i = lastInstanceId; i < 32; i++) {
        if (mediusDListSubscriptions[i].pUserCallback != 0 && (subscriptionMask & (1 << i))) {
            return i;
        }
    }
    return 32;
}

MediusErrorCode MEDIUS_DLIST_SECTION(SendDRequest_) SendDRequest_(MediusDListSubscription *pSubscription, int requestId, MediusTransactionId *pTransactionId)
{
    MediusDListRequest req;
    MediusMessageDest dest;
    MediusMessage *m;
    MediusErrorCode result;
    unsigned int (*gos)(unsigned int);
    dest = MediusMessageDestCreate(0, 0, 4, 0x21, -1, 1 << pSubscription->instanceId);
    gos = MediusMessage_I.getObjectSize;
    m = __builtin_alloca(gos(0x10));
    MediusMessage_I.constructOut(m, gos(0x10));
    req.request = requestId;
    req.listId = pSubscription->listId;
    req.instanceId = pSubscription->instanceId;
    req.fieldMask = MediusDType_I.getMask(pSubscription->pRowType);
    if (req.fieldMask == 0) return -0x15;
    result = MediusDListRequestPack(1, m, &req);
    if (result != 0) return result;
    result = MediusMessage_I.send(m, &dest);
    if (result != 0) return result;
    if (pTransactionId != 0) {
        *pTransactionId = m->transactionId;
        pSubscription->pendingTransactionId = m->transactionId;
    }
    return result;
}

MediusErrorCode MEDIUS_DLIST_SECTION(unsubscribe) unsubscribe(MediusDListSubscription *pSubscription, MediusTransactionId *pTransactionId)
{
    MediusErrorCode result;
    if (!SuscriptionIsValid_(pSubscription)) {
        return -21;
    }
    result = SendDRequest_(pSubscription, 2, pTransactionId);
    if (result == 0) {
        pSubscription->pendingRequestId = 2;
    }
    return result;
}

MediusErrorCode MEDIUS_DLIST_SECTION(refresh) refresh(MediusDListSubscription *pSubscription, MediusTransactionId *pTransactionId)
{
    MediusErrorCode result;
    if (!SuscriptionIsValid_(pSubscription)) {
        return -21;
    }
    result = SendDRequest_(pSubscription, 3, pTransactionId);
    if (result == 0) {
        pSubscription->pendingRequestId = 1;
    }
    return result;
}

MediusErrorCode MEDIUS_DLIST_SECTION(setLevel) setLevel(MediusDListSubscription *pSubscription, int level, MediusTransactionId *pTransactionId)
{
    MediusErrorCode result;
    if (!SuscriptionIsValid_(pSubscription)) {
        return -21;
    }
    if (pSubscription->serviceLevel == level) {
        return 0;
    }
    pSubscription->serviceLevel = level;
    if ((unsigned int)level < 3) {
        pSubscription->pList = 0;
    }
    result = SendSubscription_(pSubscription, pTransactionId);
    if (result == 0) {
        pSubscription->pendingRequestId = 1;
    }
    return result;
}

MediusErrorCode MEDIUS_DLIST_SECTION(setInterestCB) setInterestCB(MediusDInterestCallback **ppInterestCallback, int interestId, MediusDType *pType, int level, MediusDListActionCallback pAssocCallback, void *pAssocData)
{
    MediusErrorCode result = -21;
    if (interestId == 0 && pAssocCallback != 0 && pType != 0 && ppInterestCallback != 0) {
        mediusDListPlayerInterestCallback.pUserCallback = pAssocCallback;
        mediusDListPlayerInterestCallback.pUserData = pAssocData;
        mediusDListPlayerInterestCallback.pUserType = pType;
        mediusDListPlayerInterestCallback.serviceLevel = level;
        mediusDListPlayerInterestCallback.fieldMask = MediusDType_I.getMask(pType);
        *ppInterestCallback = &mediusDListPlayerInterestCallback;
        result = 0;
    }
    return result;
}

MediusErrorCode MEDIUS_DLIST_SECTION(associateInterestCB) associateInterestCB(MediusDInterestCallback *pInterestCallback, MediusDListSubscription *pSubscription)
{
    if (!SuscriptionIsValid_(pSubscription)) {
        return -21;
    }
    if (pInterestCallback == 0) {
        return -21;
    }
    pSubscription->pInterestCallback = pInterestCallback;
    return 0;
}

void MEDIUS_DLIST_SECTION(ErrorEvent_) ErrorEvent_(MediusDListSubscription *pSubscription, MediusMessage *pMsg, MediusCallbackStatus error, int extent, unsigned int retryTimeout)
{
    pMsg->exceptionEvent.exceptExtent = extent;
    pMsg->exceptionEvent.retryTimeout = retryTimeout;
    pMsg->exceptionEvent.error = error;
    pSubscription->pUserCallback(1, error, pMsg->transactionId, &pMsg->exceptionEvent, 0, 0, 0, pSubscription->pUserData);
}

int MEDIUS_DLIST_SECTION(print___dupe2) print___dupe2(void)
{
    return -0x14;
}

void MEDIUS_DLIST_SECTION(Fault_) Fault_(MediusDListSubscription *pSubscription, MediusMessage *pMsg)
{
    ErrorEvent_(pSubscription, pMsg, -966, 300, 0);
}

MediusBool MEDIUS_DLIST_SECTION(ActionValid_) ActionValid_(unsigned int action, unsigned int level)
{
    switch (action) {
    case 3:
    case 6:
        break;
    case 4:
    case 5:
        if (level < 2) {
            goto fail;
        }
        break;
    default:
        goto fail;
    }
    return 1;
fail:
    return 0;
}

MediusBool MEDIUS_DLIST_SECTION(ActionValidI_) ActionValidI_(unsigned int action, unsigned int level)
{
    switch (action) {
    case 3:
        break;
    case 4:
    case 5:
    case 6:
        if (level < 2) {
            goto fail;
        }
        break;
    default:
        goto fail;
    }
    return 1;
fail:
    return 0;
}

int MEDIUS_DLIST_SECTION(UpdateDList_) UpdateDList_(MediusDListUpdate *pUpdate, MediusMessage *pMsg, MediusDListSubscription *pSubscription, char *pRowData)
{
    RT_PACK_BUFFER save;
    RT_PACK_BUFFER next;
    unsigned int rowId;
    MediusDArgList *pArgList;
    MediusDInterestCallback *pInterest;
    int numRows;
    unsigned short i;
    int interestId;
    unsigned int action;
    MediusErrorCode result;

    pArgList = __builtin_alloca(MediusDArgList_I.getObjectSize());
    if (pUpdate == 0) return -0x15;
    if (pMsg->buffer.begin == 0) return -0x15;
    numRows = pUpdate->numRows;
    result = MediusDArgList_I.construct(pArgList, &pMsg->buffer, D_1994A8.getMetaType(pSubscription->pRowType), pUpdate->fieldMask);
    if (result != 0) return result;
    if (numRows == 0) {
        action = pUpdate->action;
        if (ActionValid_(action, pSubscription->serviceLevel)) {
            pSubscription->pUserCallback(action, pUpdate->error, pMsg->transactionId, 0, 0, 0, 0, pSubscription->pUserData);
        }
        return 0;
    }
    for (i = 0; i < (unsigned short)numRows; i++) {
        MediusDArgList_I.rewindMask(pArgList);
        save = pMsg->buffer;
        if (MediusDArgList_I.getTopFieldId(pArgList) != 0) return -0x15;
        if (D_1994A8.getMetaType(pSubscription->pRowType) == (MediusDMetaType *)pSubscription->pRowType) return -0x15;
        result = MediusDArgList_I.popFieldData(pArgList, &rowId, 4);
        if (result != 0) return result;
        MediusDArgList_I.rewindMask(pArgList);
        pMsg->buffer = save;
        MediusDArgList_I.flush(pArgList);
        next = pMsg->buffer;
        MediusDArgList_I.rewindMask(pArgList);
        pMsg->buffer = save;
        action = pUpdate->action;
        if (ActionValid_(action, pSubscription->serviceLevel)) {
            pSubscription->pUserCallback(action, pUpdate->error, pMsg->transactionId, 0, (unsigned short)(numRows - i - 1), rowId, pArgList, pSubscription->pUserData);
        }
        interestId = MediusGetInterestId(pSubscription->listId);
        if (((int *)pRowData)[interestId] == 0) {
            pInterest = &(&mediusDListPlayerInterestCallback)[interestId];
            if (pInterest != 0 && pInterest->pUserCallback != 0
                && (pInterest->fieldMask & pUpdate->fieldMask) == pInterest->fieldMask
                && ActionValidI_(pUpdate->action, pInterest->serviceLevel)) {
                MediusDArgList_I.rewindMask(pArgList);
                pMsg->buffer = save;
                pInterest->pUserCallback(pUpdate->action, pUpdate->error, pMsg->transactionId, 0, (unsigned short)(numRows - i - 1), rowId, pArgList, pSubscription->pUserData);
                ((int *)pRowData)[interestId] = 1;
            }
        }
        pMsg->buffer = next;
    }
    return 0;
}

void MEDIUS_DLIST_SECTION(FreeSubscription_) FreeSubscription_(MediusDListSubscription *pSubscription)
{
    memset(pSubscription, 0, 0x30);
}

void MEDIUS_DLIST_SECTION(ServiceTransaction_) ServiceTransaction_(MediusMessage *pMsg, MediusDListSubscription *pSubscription)
{
    if (pMsg->transactionId != 0 && pMsg->transactionId == pSubscription->pendingTransactionId) {
        if (pSubscription->pendingRequestId == 2) {
            FreeSubscription_(pSubscription);
            pSubscription->pendingRequestId = 0;
        } else {
            pSubscription->pendingRequestId = 0;
        }
        pSubscription->pendingTransactionId = 0;
    }
}

int MEDIUS_DLIST_SECTION(ParseMsg_) ParseMsg_(MediusMessage *pMsg)
{
    MediusDListUpdate update;
    RT_PACK_BUFFER save;
    char rowData[0x80];
    MediusDListSubscription *pSubscription;
    unsigned int mask;
    unsigned int id;
    int result;
    int action;
    int status;

    switch (pMsg->transactionState) {
    case 0:
    case 3:
        memset(rowData, 0, 0x80);
        result = MediusDListUpdatePack(2, pMsg, &update);
        if (result != 0) return result;
        if (!(update.assocMask & 3)) return -0x15;
        mask = update.subscriptionMask;
        if (mask == 0) return -0x15;
        for (id = NextSubscriptionId_(mask, 0); id != 32; id = NextSubscriptionId_(mask, id + 1)) {
            pSubscription = &mediusDListSubscriptions[id];
            save = pMsg->buffer;
            result = UpdateDList_(&update, pMsg, pSubscription, rowData);
            pMsg->buffer = save;
            ServiceTransaction_(pMsg, pSubscription);
            if (result != 0) {
                Fault_(pSubscription, pMsg);
                return result;
            }
        }
        break;
    case 2:
    case 4:
        mask = pMsg->clientContextId;
        if (pMsg->transactionState == 4) {
            action = 1;
            status = pMsg->exceptionEvent.error;
        } else {
            status = pMsg->status;
            action = 2;
        }
        for (id = NextSubscriptionId_(mask, 0); id != 32; id = NextSubscriptionId_(mask, id + 1)) {
            pSubscription = &mediusDListSubscriptions[id];
            pSubscription->pUserCallback(action, status, pMsg->transactionId, pMsg->transactionState == 4 ? &pMsg->exceptionEvent : 0, 0, 0, 0, pSubscription->pUserData);
            ServiceTransaction_(pMsg, pSubscription);
            if ((unsigned int)pMsg->exceptionEvent.exceptExtent >= 200) FreeSubscription_(pSubscription);
        }
        break;
    case 1:
    default:
        if (pMsg->transactionState != 1) return -0x15;
        break;
    }
    return 0;
}

int MEDIUS_DLIST_SECTION(CallbackDListResponseHandler_) CallbackDListResponseHandler_(int connectionIndex, int worldId, int sourceClientIndex, void *pMsgData)
{
    MediusMessage msg;
    if (MediusMessage_I.constructIn(&msg, pMsgData) != 0) {
        return -1;
    }
    ParseMsg_(&msg);
    return msg.length;
}
