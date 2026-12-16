#include "common.h"
#include "MediusRequests.h"
#include "../../MediusClientLibrary/src/MediusRequests.h"

#define MEDIUS_CLIENT_SECTION(name) __attribute__((section(".medius_client_" #name)))

// Retained assembly and compiled functions keep their original retail slots.
#if !defined(M2CTX) && !defined(PERMUTER) && !defined(ALLOW_NONMATCHING)
#undef INCLUDE_ASM
#define INCLUDE_ASM(FOLDER, NAME) \
    __asm__(".section .medius_client_" #NAME ",\"ax\",@progbits\n" \
            ".set noat\n.set noreorder\n" \
            ".include \"" FOLDER "/" #NAME ".s\"\n" \
            ".set reorder\n.set at\n.text\n")
#endif

typedef enum {
    NetAddressTypeNone = 0,
    NetAddressTypeExternal = 1,
    NetAddressTypeInternal = 2,
    ExtraNetAddressType = -1
} NetAddressType;
typedef struct { // 0x66
    /* 0x00 */ char MessageID[21];
    /* 0x15 */ char SessionKey[17];
    /* 0x26 */ char AccountName[0x20];
    /* 0x46 */ char Password[0x20];
} MediusAccountLoginRequest;
typedef struct { // 0xc4
    /* 0x00 */ char MessageID[21];
    /* 0x15 */ char SessionKey[17];
    /* 0x26 */ char Name[0x2A];
    /* 0x50 */ int AddressType;
    /* 0x54 */ char pad54[0x70];
} MediusJoinGameRequest;
typedef void (*MediusTypeJoinGameCallback)(void);
typedef struct {
    int pad0;
    int pad4;
    int ConnectionHandle;
    int pad;
} NetConnectOutParams;
typedef struct {
    int ConnectionHandle;
    int Result;
} MediusConnectOutParams;
extern short GlobalLobbyFilterFlag;
// 1 when accounts are handled through MediusBilling; MediusAccountDelete is then not available.
extern int mediusBillingEnabled;
// Copy of the last logout request, resent by MediusAccountLogoutInternal.
extern MediusAccountLogoutRequest mediusBillingLogoutRequest;
extern int printf(const char *, ...);


typedef struct { // 0x18
    /* 0x00 */ NetAddressType AddressType;
    /* 0x04 */ char Address[16];
    /* 0x14 */ unsigned int Port;
} NetAddress;
typedef struct { // 0x20
    /* 0x00 */ int bDefaultSet;
    /* 0x04 */ void (*pfCallback)(void *pData);
    /* 0x08 */ NetAddress NatAddress;
} MediusResolveInParams;

typedef struct { // 0x30
    /* 0x00 */ NetAddress aAddressList[2];
} NetAddressList;

typedef struct { // 0x14
    /* 0x00 */ int ConnectionHandle;
    /* 0x04 */ int ConnectStatus;
    /* 0x08 */ int FailureReason;
    /* 0x0c */ int ErrorCode;
    /* 0x10 */ void *pUserData;
} NetTypeConnectCallbackData;

typedef void (*MediusTypeConnectCallback)(void);
typedef struct { // 0x9c
    /* 0x00 */ int Type;
    /* 0x04 */ NetAddressList AddressList;
    /* 0x34 */ int WorldID;
    /* 0x38 */ char ServerKey[0x40];
    /* 0x78 */ char aSessionKey[17];
    /* 0x89 */ char aAccessKey[17];
} NetConnectionInfo;
typedef struct { // 0x164
    /* 0x000 */ int bDefaultSet;
    /* 0x004 */ int MaxClients;
    /* 0x008 */ NetConnectionInfo ConnectionInfo;
    /* 0x0a4 */ MediusTypeConnectCallback ConnectCallback;
    /* 0x0a8 */ char pada8[0xc];
    /* 0x0b4 */ int fb4;
    /* 0x0b8 */ int padb8;
    /* 0x0bc */ int fbc;
    /* 0x0c0 */ char padc0[0x14];
    /* 0x0d4 */ char StreamMediaParams[0x70];
    /* 0x144 */ char pad144[0x10];
    /* 0x154 */ int f154;
    /* 0x158 */ int f158;
    /* 0x15c */ char pad15c[8];
} NetConnectInParams;
typedef void (*MediusTypeClientConnectCallback)(int hConnection, void *pUserData);
typedef struct { // 0x10
    /* 0x0 */ void *ConnectionHandle;
    /* 0x4 */ int DisconnectReason;
    /* 0x8 */ void *pfDisconnectCallback;
    /* 0xc */ void *pUserData;
} NetDisconnectParams;
typedef struct {
    /* 0x00 */ MediusFilterMaskInfo Info;
    /* 0x18 */ int bFilterSent;
} MediusFilterMaskState;
extern MediusFilterMaskState MyFilterMaskInfo;
typedef struct { // 0x11c
    /* 0x000 */ NetConnectionInfo ConnectionInfo;
    /* 0x09c */ char StreamMediaParams[0x70];
    /* 0x10c */ int SendBufferSize;
    /* 0x110 */ int f110;
    /* 0x114 */ int f114;
    /* 0x118 */ int f118;
} MediusConnectInParams;
typedef struct { // 0x2c
    /* 0x00 */ char MessageID[21];
    /* 0x15 */ char SessionKey[17];
    /* 0x28 */ int PolicyType;
} MediusGetPolicyRequest;
typedef void (*MediusTypeGetPolicyCallback)(void);
typedef struct MediusGenericChatFwdMessage MediusGenericChatFwdMessage;
typedef struct MediusBinaryFwdMessage MediusBinaryFwdMessage;
typedef struct MediusAddToBuddyListFwdConfirmationRequest MediusAddToBuddyListFwdConfirmationRequest;
typedef struct MediusErrorMessage MediusErrorMessage;
typedef struct MediusReassignGameMediusWorldID MediusReassignGameMediusWorldID;
typedef void (*MediusTypeGenericChatFwdMessageCallback)(MediusGenericChatFwdMessage *ThisPacket, void *pUserData);
typedef void (*MediusTypeBinaryFwdMessageCallback)(MediusBinaryFwdMessage *ThisPacket, void *pUserData);
typedef void (*MediusTypeAddToBuddyListFwdConfirmationRequestCallback)(MediusAddToBuddyListFwdConfirmationRequest *ThisPacket, void *pUserData);
typedef void (*MediusTypeErrorMessageCallback)(MediusErrorMessage *ThisPacket, void *pUserData);
typedef void (*MediusTypeReassignGameMediusWorldIDCallback)(MediusReassignGameMediusWorldID *ThisPacket, void *pUserData);
typedef struct { // 0x2c
    /* 0x00 */ MediusTypeGenericChatFwdMessageCallback GenericChatFwdCallback;
    /* 0x04 */ void *GenericChatFwdUserData;
    /* 0x08 */ MediusTypeBinaryFwdMessageCallback BinaryFwdCallback;
    /* 0x0c */ void *BinaryFwdUserData;
    /* 0x10 */ MediusTypeAddToBuddyListFwdConfirmationRequestCallback BuddyConfirmationCallback;
    /* 0x14 */ void *BuddyConfirmationUserData;
    /* 0x18 */ MediusTypeErrorMessageCallback ErrorMessageCallback;
    /* 0x1c */ void *ErrorMessageUserData;
    /* 0x20 */ MediusTypeReassignGameMediusWorldIDCallback ReassignGameWorldIDCallback;
    /* 0x24 */ void *ReassignGameWorldIDUserData;
    /* 0x28 */ int bBillingEnabled;
} MediusInitializeParams;
typedef void (*MediusCallback)(void *ThisPacket, void *UserArgument);
// gMediusFunctionPointers as the prototype types it (dlglobals); with void * elements the
// stores alias gUserArguments and MediusInitializeBare keeps them in order.
typedef struct { // 0x1f8
    /* 0x000 */ MediusCallback Callback[126];
} MEDIUS_FUNCTION_POINTER;

extern void *memcpy(void *, const void *, unsigned int);

// NAT service address set by MediusSetNatServiceAddress.
extern NetAddress mediusNatServiceAddress;
// Client address list set by MediusSetClientAddrList.
extern NetAddressList mediusClientAddrList;
// Current Medius processing state.
extern int mediusProcessingState;
// Request type of the queued request.
extern int mediusQueuedRequestType;
// Client connect callback.
extern MediusTypeConnectCallback mediusClientConnectCallback;
// User argument for the client connect callback.
extern void *mediusClientConnectCallbackArg;

// Queued MediusJoinGame request (0xC4 bytes).
extern char mediusQueuedJoinGameRequest[0xC4];
// Queued MediusCreateGameOnSelf request (0xEC bytes).
extern char mediusQueuedCreateGameOnSelfRequest[0xEC];

extern char CurrentSessionKey[];
extern int LastDMENetError;
extern void *memset(void *, int, unsigned int);
extern int NetGetLocalTime(unsigned int *LocalTime);
extern int NetUpdate(void);
extern int MediusBillingUpdate(void);
extern void MediusDListCleanUp(void);
extern unsigned int strlen(const char *);
extern char *strncpy(char *, const char *, unsigned int);
extern char *strcpy(char *, const char *);
extern int strcmp(const char *, const char *);
extern int NetDisconnect(NetDisconnectParams *pParams);
extern void NetSetDefaultConnectParams(NetConnectInParams *pParams);
MediusTypeConnectCallback MediusGetClientConnectCallback(void);
void *MediusGetClientConnectCallbackArg(void);
void MediusDListCleanUpSubscriptions(void);
void MediusDisconnectCB(NetTypeConnectCallbackData *pData);
MediusErrorCode MediusAccountLogoutInternal(MediusAccountLogoutRequest *req);
void MUISDisconnectCB(NetTypeConnectCallbackData *pData);
extern char G_MCL_UsagePolicyMessageID[];
extern char G_MCL_PrivacyPolicyMessageID[];
extern int mediusBillingLoginValue;
extern MediusTypeClientConnectCallback D_169D44;
extern int D_169D4C;
extern int D_169D58;
extern MediusAccountLoginRequest mediusBillingLoginRequest;
extern int sprintf(char *, const char *, ...);
extern int iCreateAndAllocateMessageID(char *, int, int, char *);
extern void MediusBillingClientVersion(char *buf, int size);
extern void MediusBillingServerVersion(char *buf, int size);
extern int NetConnect(NetConnectInParams *pInParams, NetConnectOutParams *pOutParams);
extern int NetSetDefaultResolveAddrParams(void *pParams);
extern int NetResolveAddr(void *pConnInfo, void *pParams);
void MediusSetClientConnectCallback(MediusTypeConnectCallback pfMediusConnectCallback, void *pUserData);
void MediusClearClientConnectCallback(void);
void MediusLocalConnectCallback(NetTypeConnectCallbackData *pData);
void MediusGetNatServiceAddress(NetAddress *pNatServiceAddress);
int MediusSetQueuedRequest(int eMediusRequestType, void *pRequest);
void MediusResolveAddrCallback(void *pData);
MediusErrorCode MediusAccountLoginInternal(void *req);
void BillingLoginCallback(void *pUnused, int *pStatus);
void vLocalSetLobbyWorldFilter(void);
int MediusCreateMessageID(char *SessionKey, int MessageType, void *pRequest);
MediusErrorCode MediusSetLobbyWorldFilter(MediusSetLobbyWorldFilterRequest *req, MediusTypeSetLobbyWorldFilterCallback callback, void *pUserData);
void MediusSetProcessingState(int state);
int RegisterPackets(void);
int MediusDListInit(void);
int MediusCheckRequestQueue(void);
extern int MediusBillingIsLoaded(void);
extern int MediusBillingAccountLogout(void *callback, void *pUserData);
extern int MediusBillingAccountLogin(void *pParams, void *pfCallback, void *pUserData);

typedef struct { // 0x1B0
    /* 0x000 */ int LoginValue;
    /* 0x004 */ int pad4;
    /* 0x008 */ char AccountName[0x100];
    /* 0x108 */ char Password[0x40];
    /* 0x148 */ char Extra[0x68];
} MediusBillingLoginParams;

typedef struct {
    /* 0x00 */ int Status;
    /* 0x04 */ int Error;
    /* 0x08 */ NetAddressList List;
} MediusResolveAddrData;

typedef struct { // 0xc
    /* 0x0 */ void *ConnectionHandle;
    /* 0x4 */ int DisconnectReason;
    /* 0x8 */ MediusTypeConnectCallback MyDisconnectCallback;
} MediusDisconnectParams;
int NetSendMessage(int SendFlags, int hConnection, int TargetMask, int MessageClass, int MessageType, int MessageLength, void *MessageData);

int MEDIUS_CLIENT_SECTION(FUN_01ed5528) FUN_01ed5528(void)
{
    return ghMyConnection;
}

int MEDIUS_CLIENT_SECTION(FUN_01ed5538) FUN_01ed5538(void)
{
    return GlobalInitFlag;
}

void MEDIUS_CLIENT_SECTION(MediusSetNatServiceAddress) MediusSetNatServiceAddress(NetAddress *pNatServiceAddress)
{
    memcpy(&mediusNatServiceAddress, pNatServiceAddress, sizeof(NetAddress));
}

void MEDIUS_CLIENT_SECTION(MediusGetNatServiceAddress) MediusGetNatServiceAddress(NetAddress *pNatServiceAddress)
{
    memcpy(pNatServiceAddress, &mediusNatServiceAddress, sizeof(NetAddress));
}

void MEDIUS_CLIENT_SECTION(MediusSetProcessingState) MediusSetProcessingState(int state)
{
    mediusProcessingState = state;
}

int MEDIUS_CLIENT_SECTION(MediusGetProcessingState) MediusGetProcessingState(void)
{
    return mediusProcessingState;
}

void MEDIUS_CLIENT_SECTION(MediusSetClientAddrList) MediusSetClientAddrList(NetAddressList stAddressList)
{
    memcpy(&mediusClientAddrList, &stAddressList, sizeof(NetAddressList));
}

void MEDIUS_CLIENT_SECTION(MediusGetClientAddrList) MediusGetClientAddrList(NetAddressList *pAddressList)
{
    memcpy(pAddressList, &mediusClientAddrList, sizeof(NetAddressList));
}

void MEDIUS_CLIENT_SECTION(MediusResolveAddrCallback) MediusResolveAddrCallback(void *pd)
{
    MediusResolveAddrData *pData = pd;
    if (pData->Error != 0) {
        MediusSetProcessingState(2);
        return;
    }
    if (pData->Status == 0) {
        MediusSetProcessingState(2);
        return;
    }
    MediusSetClientAddrList(pData->List);
    MediusSetProcessingState(1);
    mediusProcessingState = mediusProcessingState;
}

int MEDIUS_CLIENT_SECTION(MediusSetQueuedRequest) MediusSetQueuedRequest(int eMediusRequestType, void *pRequest)
{
    mediusQueuedRequestType = eMediusRequestType;
    switch (eMediusRequestType) {
    case 0x2D:
        return (int)memcpy(mediusQueuedJoinGameRequest, pRequest, 0xC4);
    case 0x12:
        memcpy(mediusQueuedCreateGameOnSelfRequest, pRequest, 0xEC);
        break;
    }
}

void MEDIUS_CLIENT_SECTION(MediusGetQueuedRequestType) MediusGetQueuedRequestType(int *peMediusRequestType)
{
    *peMediusRequestType = mediusQueuedRequestType;
}

int MEDIUS_CLIENT_SECTION(MediusGetQueuedRequest) MediusGetQueuedRequest(void *pRequest)
{
    switch (mediusQueuedRequestType) {
    case 0x2D:
        return (int)memcpy(pRequest, mediusQueuedJoinGameRequest, 0xC4);
    case 0x12:
        memcpy(pRequest, mediusQueuedCreateGameOnSelfRequest, 0xEC);
        break;
    }
}

int MEDIUS_CLIENT_SECTION(MediusCheckRequestQueue) MediusCheckRequestQueue(void)
{
    char joinReq[0xC4];
    char createReq[0xEC];
    int type;
    int err;

    err = 0;
    if (MediusGetProcessingState() == 2) {
        MediusSetProcessingState(0);
        return -10;
    }
    if (MediusGetProcessingState() == 1) {
        MediusSetProcessingState(0);
        MediusGetQueuedRequestType(&type);
        switch (type) {
        case 0x2D:
            MediusGetQueuedRequest(joinReq);
            MediusGetClientAddrList((NetAddressList *)(joinReq + 0x94));
            err = MediusSendMessage(1, 0xF3, 0xC4, joinReq);
            break;
        case 0x12:
            MediusGetQueuedRequest(createReq);
            MediusGetClientAddrList((NetAddressList *)(createReq + 0xBC));
            err = MediusSendMessage(1, 0x1F, 0xEC, createReq);
            break;
        }
    }
    return err ? -10 : 0;
}

void MEDIUS_CLIENT_SECTION(BillingLoginCallback) BillingLoginCallback(void *pUnused, int *pStatus)
{
    char version[0x40];
    char req[0xC4];
    int err;
    int ok;

    err = -995;
    printf("IDF... BillingLoginCallback\n");
    MediusBillingClientVersion(version, 0x40);
    printf("IDF...%s\n", version);
    MediusBillingServerVersion(version, 0x40);
    printf("IDF...%s\n", version);
    printf("IDF...Billing Token Status %d.\n", *pStatus);
    switch (*pStatus) {
    case 0:
        printf("MBILL...FAILURE.\n");
        ok = 0;
        break;
    case 1:
        printf("MBILL...REJECTED.\n");
        ok = 0;
        break;
    case 2:
        printf("MBILL...POSTED.\n");
        ok = 1;
        break;
    case 3:
        printf("MBILL...BUMPED.\n");
        ok = 1;
        break;
    case 4:
        err = -997;
        printf("MBILL...INUSE.\n");
        ok = 0;
        break;
    case 5:
        err = -954;
        printf("MBILL...INVALID TITLE.\n");
        ok = 0;
        break;
    case 6:
        err = -998;
        printf("MBILL...INVALID_ACCOUNT.\n");
        ok = 0;
        break;
    case 7:
        err = -978;
        printf("MBILL...INVALID PASSWORD.\n");
        ok = 0;
        break;
    case 8:
        printf("MBILL...INVALID PURCAHSE.\n");
        ok = 0;
        break;
    case 9:
        printf("MBILL...INVALID PRODUCT.\n");
        ok = 0;
        break;
    case 10:
        printf("MBILL...TOKEN TIMEOUT.\n");
        ok = 0;
        break;
    default:
        printf("MBILL...default.\n");
        ok = 0;
        break;
    }
    if (ok == 0 || MediusAccountLoginInternal(&mediusBillingLoginRequest) != 0) {
        memset(req, 0, 0xC4);
        *(int *)(req + 0x18) = err;
        if (gMediusFunctionPointers[4] != 0) {
            ((MediusCallback)gMediusFunctionPointers[4])(req, gUserArguments[4]);
        }
    }
}

void MEDIUS_CLIENT_SECTION(BillingLogoutCallback) BillingLogoutCallback(void)
{
    char buf[0x1C];

    printf("IDF... BillingLogoutCallback\n");
    if (MediusAccountLogoutInternal(&mediusBillingLogoutRequest) != 0) {
        memset(buf, 0, 0x1C);
        *(int *)(buf + 0x18) = 0;
        if (gMediusFunctionPointers[5] != 0) {
            ((MediusCallback)gMediusFunctionPointers[5])(buf, gUserArguments[5]);
        }
    }
}

void MEDIUS_CLIENT_SECTION(MediusLocalConnectCallback) MediusLocalConnectCallback(NetTypeConnectCallbackData *pData)
{
    void *pUserData;

    if (pData->ConnectStatus == 1) {
        ghMyConnection = pData->ConnectionHandle;
        if (GlobalLobbyFilterFlag == 1) {
            vLocalSetLobbyWorldFilter();
        }
    } else {
        ghMyConnection = pData->ConnectionHandle;
    }
    if (MediusGetClientConnectCallback() != 0) {
        pUserData = MediusGetClientConnectCallbackArg();
        ((MediusTypeClientConnectCallback)MediusGetClientConnectCallback())(ghMyConnection, pUserData);
    }
}

void MEDIUS_CLIENT_SECTION(MediusSetClientConnectCallback) MediusSetClientConnectCallback(MediusTypeConnectCallback pfMediusConnectCallback, void *pUserData)
{
    mediusClientConnectCallback = pfMediusConnectCallback;
    mediusClientConnectCallbackArg = pUserData;
}

MediusTypeConnectCallback MEDIUS_CLIENT_SECTION(MediusGetClientConnectCallback) MediusGetClientConnectCallback(void)
{
    return mediusClientConnectCallback;
}

void *MEDIUS_CLIENT_SECTION(MediusGetClientConnectCallbackArg) MediusGetClientConnectCallbackArg(void)
{
    return mediusClientConnectCallbackArg;
}

void MEDIUS_CLIENT_SECTION(MediusClearClientConnectCallback) MediusClearClientConnectCallback(void)
{
    mediusClientConnectCallback = 0;
    mediusClientConnectCallbackArg = 0;
}

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/MediusClientLibrary/src/MediusClient", func_01ED5B70);

int MEDIUS_CLIENT_SECTION(MediusInitializeBare) MediusInitializeBare(MediusInitializeParams *pParams, int *pResult)
{
    int result;

    if (GlobalInitFlag == 1) {
        *pResult = -1;
        return -19;
    }
    mediusBillingEnabled = pParams->bBillingEnabled;
    mediusBillingLoginValue = 0;
    MediusSetProcessingState(0);
    ((MEDIUS_FUNCTION_POINTER *)gMediusFunctionPointers)->Callback[26] = (MediusCallback)pParams->GenericChatFwdCallback;
    gUserArguments[26] = pParams->GenericChatFwdUserData;
    ((MEDIUS_FUNCTION_POINTER *)gMediusFunctionPointers)->Callback[69] = (MediusCallback)pParams->BinaryFwdCallback;
    gUserArguments[69] = pParams->BinaryFwdUserData;
    ((MEDIUS_FUNCTION_POINTER *)gMediusFunctionPointers)->Callback[30] = (MediusCallback)pParams->BuddyConfirmationCallback;
    gUserArguments[30] = pParams->BuddyConfirmationUserData;
    ((MEDIUS_FUNCTION_POINTER *)gMediusFunctionPointers)->Callback[0] = (MediusCallback)pParams->ErrorMessageCallback;
    gUserArguments[0] = pParams->ErrorMessageUserData;
    ((MEDIUS_FUNCTION_POINTER *)gMediusFunctionPointers)->Callback[49] = (MediusCallback)pParams->ReassignGameWorldIDCallback;
    gUserArguments[49] = pParams->ReassignGameWorldIDUserData;
    result = RegisterPackets();
    if (MediusDListInit() != 0 || result != 0) {
        *pResult = -1;
        return -1;
    }
    GlobalInitFlag = 1;
    *pResult = 0;
    G_MCL_UsagePolicyMessageID[0] = 0;
    G_MCL_PrivacyPolicyMessageID[0] = 0;
    return 0;
}

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/MediusClientLibrary/src/MediusClient", func_01ED5CA8);

MediusErrorCode MEDIUS_CLIENT_SECTION(MediusGetServerTime) MediusGetServerTime(MediusGetServerTimeRequest *MyGetServerTimeRequest, MediusTypeGetServerTimeCallback MyGetServerTimeCallback,void *pUserData)
{
    if (GlobalInitFlag != 1) return MediusErrorNotInitialized;
    if (!(ghMyConnection != 0)) return MediusErrorNotConnected;
    gMediusFunctionPointers[122] = MyGetServerTimeCallback;
    gUserArguments[122] = pUserData;
    if (MediusSendMessage(4, 0x2a, 0x15, MyGetServerTimeRequest) != 0) return MediusErrorSendingMessage;
    return MediusErrorNone;
}

int MEDIUS_CLIENT_SECTION(MediusGetMySessionKey) MediusGetMySessionKey(char *SessionKey)
{
    if (CurrentSessionKey[0] == 0) {
        return -11;
    }
    strncpy(SessionKey, CurrentSessionKey, 0x11);
    return 0;
}

int MEDIUS_CLIENT_SECTION(MediusCloseBare) MediusCloseBare(void)
{
    memset(CurrentSessionKey, 0, 0x11);
    if (GlobalInitFlag != 1) return MediusErrorNotInitialized;
    MediusDListCleanUp();
    GlobalInitFlag = 0;
    ghMyConnection = 0;
    GlobalLobbyFilterFlag = 0;
    return 0;
}

int MEDIUS_CLIENT_SECTION(MediusSendMessage) MediusSendMessage(int MessageClass, int MessageType, int MessageLength, void *MessageData)
{
    return NetSendMessage(0x40, ghMyConnection, 0xFFFF, MessageClass, MessageType, MessageLength, MessageData);
}

int MEDIUS_CLIENT_SECTION(MediusConnect) MediusConnect(MediusConnectInParams *pParams, MediusConnectOutParams *pOut, void *pUserData)
{
    NetConnectInParams params;
    NetConnectOutParams out;
    int err;

    if (pParams->f110 == 0) {
        return 0x17;
    }
    if (GlobalInitFlag != 1) {
        pOut->ConnectionHandle = 0;
        pOut->Result = -15;
        return -15;
    }
    if (ghMyConnection != 0) {
        pOut->ConnectionHandle = 0;
        pOut->Result = -17;
        return -17;
    }
    NetSetDefaultConnectParams(&params);
    memcpy(&params.ConnectionInfo, pParams, 0x9C);
    params.MaxClients = pParams->SendBufferSize;
    if (pParams->f110 != 0) {
        MediusSetClientConnectCallback((MediusTypeConnectCallback)pParams->f110, pUserData);
        params.ConnectCallback = (MediusTypeConnectCallback)MediusLocalConnectCallback;
    } else {
        MediusSetClientConnectCallback(0, 0);
    }
    params.fb4 = pParams->f114;
    params.fbc = pParams->f118;
    memcpy(params.StreamMediaParams, pParams->StreamMediaParams, 0x70);
    params.f158 = 0;
    params.f154 = 0;
    err = NetConnect(&params, &out);
    if (err != 0) {
        LastDMENetError = err;
        pOut->ConnectionHandle = out.ConnectionHandle;
        pOut->Result = -2;
        MediusClearClientConnectCallback();
        return -2;
    }
    pOut->Result = 0;
    pOut->ConnectionHandle = out.ConnectionHandle;
    return err;
}

int MEDIUS_CLIENT_SECTION(MediusSetDefaultDisconnectParams) MediusSetDefaultDisconnectParams(MediusDisconnectParams *pParams)
{
    if (!pParams) return MediusErrorInvalidParameter;
    memset(pParams, 0, sizeof(MediusDisconnectParams));
    pParams->ConnectionHandle = ghMyConnection;
    pParams->DisconnectReason = 1;
    return 0;
}

void MEDIUS_CLIENT_SECTION(MediusDisconnectCB) MediusDisconnectCB(NetTypeConnectCallbackData *pData)
{
    D_169D4C = 1;
    if (D_169D44 != 0) {
        D_169D44(pData->ConnectionHandle, pData->pUserData);
    }
    D_169D44 = 0;
}

void MEDIUS_CLIENT_SECTION(MUISDisconnectCB) MUISDisconnectCB(NetTypeConnectCallbackData *pData)
{
    *(int *)pData->pUserData = 1;
}

MediusErrorCode MEDIUS_CLIENT_SECTION(MediusDisconnect) MediusDisconnect(MediusDisconnectParams *pParams, void *pUserData)
{
    NetDisconnectParams p;
    int r;
    if (pParams == 0) return MediusErrorInvalidParameter;
    if (pParams->ConnectionHandle == 0) return MediusErrorInvalidParameter;
    if (pParams->MyDisconnectCallback == 0) return MediusErrorInvalidParameter;
    if (GlobalInitFlag != 1) return MediusErrorNotInitialized;
    if (!(ghMyConnection != 0)) return MediusErrorNotConnected;
    D_169D44 = (MediusTypeClientConnectCallback)pParams->MyDisconnectCallback;
    p.pfDisconnectCallback = MediusDisconnectCB;
    p.DisconnectReason = pParams->DisconnectReason;
    p.ConnectionHandle = pParams->ConnectionHandle;
    p.pUserData = pUserData;
    MediusDListCleanUpSubscriptions();
    D_169D4C = 0;
    r = NetDisconnect(&p);
    ghMyConnection = 0;
    return r == 0 ? MediusErrorNone : (MediusErrorCode)-3;
}

int MEDIUS_CLIENT_SECTION(MediusUpdate) MediusUpdate(void)
{
    unsigned int LocalTime = 0;
    int result;

    NetGetLocalTime(&LocalTime);
    if (GlobalInitFlag != 1) return MediusErrorNotInitialized;
    result = MediusCheckRequestQueue();
    if (result) return result;
    if (mediusBillingEnabled == 1) MediusBillingUpdate();
    result = NetUpdate();
    if (result) {
        LastDMENetError = result;
        return MediusErrorGeneral;
    }
    return 0;
}

extern unsigned int G_MCL_uiRequestInfoType;
extern unsigned int G_MCL_uiCurInfoType;
extern int D_169D2C;
int MEDIUS_CLIENT_SECTION(MediusUpdateUniverseInformation) MediusUpdateUniverseInformation(void)
{
    NetDisconnectParams params;
    unsigned int LocalTime = 0;
    int bDone;
    int result;

    NetGetLocalTime(&LocalTime);
    if (GlobalInitFlag != 1) return MediusErrorNotInitialized;
    result = MediusCheckRequestQueue();
    if (result) return result;
    result = NetUpdate();
    if (D_169D2C == 1 && G_MCL_uiRequestInfoType == G_MCL_uiCurInfoType) {
        D_169D2C = 0;
        G_MCL_uiRequestInfoType = 0;
        G_MCL_uiCurInfoType = 0;
        params.ConnectionHandle = ghMyConnection;
        params.DisconnectReason = 1;
        params.pfDisconnectCallback = MUISDisconnectCB;
        params.pUserData = &bDone;
        bDone = 0;
        NetDisconnect(&params);
        ghMyConnection = 0;
        return result ? -3 : 0;
    }
    if (!result) return 0;
    LastDMENetError = result;
    return MediusErrorGeneral;
}

int MEDIUS_CLIENT_SECTION(MediusUpdateBare) MediusUpdateBare(void)
{
    unsigned int LocalTime = 0;

    NetGetLocalTime(&LocalTime);
    if (GlobalInitFlag != 1) return MediusErrorNotInitialized;
    MediusCheckRequestQueue();
}

MediusErrorCode MEDIUS_CLIENT_SECTION(MediusUpdateClientState) MediusUpdateClientState(MediusUpdateUserState *req)
{
    if (GlobalInitFlag != 1) return MediusErrorNotInitialized;
    if (!(ghMyConnection != 0)) return MediusErrorNotConnected;
    req->SessionKey[0x10] = 0;
    if (MediusSendMessage(1, 0x49, 0x18, req) != 0) return MediusErrorSendingMessage;
    return MediusErrorNone;
}

typedef struct { // 0x1C
    /* 0x00 */ char MessageID[21];
    /* 0x18 */ int ConnectionClass;
} MediusSessionBeginRequest;
typedef struct { // 0x28
    /* 0x00 */ MediusSessionBeginRequest SessionBeginRequest;
    /* 0x1C */ int ClientVersionMajor;
    /* 0x20 */ int ClientVersionMinor;
    /* 0x24 */ int ClientVersionBuild;
} MediusExtendedSessionBeginRequest;
typedef void (*MediusTypeSessionBeginCallback)(void);

MediusErrorCode MEDIUS_CLIENT_SECTION(MediusSessionBegin) MediusSessionBegin(MediusSessionBeginRequest *req, MediusTypeSessionBeginCallback callback, void *pUserData)
{
    MediusExtendedSessionBeginRequest ext;

    if (GlobalInitFlag != 1) return MediusErrorNotInitialized;
    if (!(ghMyConnection != 0)) return MediusErrorNotConnected;
    req->MessageID[0x14] = 0;
    ((int *)gMediusFunctionPointers)[1] = (int)callback;
    ((int *)gUserArguments)[1] = (int)pUserData;
    ext.SessionBeginRequest = *req;
    ext.ClientVersionMajor = 2;
    ext.ClientVersionMinor = 10;
    ext.ClientVersionBuild = 7;
    if (MediusSendMessage(4, 0x27, 0x28, &ext) != 0) return MediusErrorSendingMessage;
    return MediusErrorNone;
}

MediusErrorCode MEDIUS_CLIENT_SECTION(MediusSessionEnd) MediusSessionEnd(MediusSessionEndRequest *req, MediusTypeSessionEndCallback callback, void *pUserData)
{
    if (GlobalInitFlag != 1) return MediusErrorNotInitialized;
    if (!(ghMyConnection != 0)) return MediusErrorNotConnected;
    if (req == 0 || req->SessionKey[0] == 0) return MediusErrorInvalidParameter;
        req->SessionKey[0x10] = 0;
        req->MessageID[0x14] = 0;
        gMediusFunctionPointers[2] = callback;
        gUserArguments[2] = pUserData;
    if (MediusSendMessage(1, 5, 0x26, req) != 0) return MediusErrorSendingMessage;
    return MediusErrorNone;
}

MediusErrorCode MEDIUS_CLIENT_SECTION(MediusDnasSignature) MediusDnasSignature(MediusDnasSignaturePost *MyDnasSignaturePost)
{
    MyDnasSignaturePost->MessageID[0x14] = 0;
    MyDnasSignaturePost->SessionKey[0x10] = 0;
    if (GlobalInitFlag != 1) return MediusErrorNotInitialized;
    if (!(ghMyConnection != 0)) return MediusErrorNotConnected;
    if (MediusSendMessage(4, 10, 0x50, MyDnasSignaturePost) != 0) return MediusErrorSendingMessage;
    return MediusErrorNone;
}

MediusErrorCode MEDIUS_CLIENT_SECTION(MediusAccountLogin) MediusAccountLogin(MediusAccountLoginRequest *req, MediusCallback callback, void *pUserData)
{
    MediusBillingLoginParams params;
    int ret;

    req->MessageID[0x14] = 0;
    req->SessionKey[0x10] = 0;
    req->AccountName[0x1F] = 0;
    req->Password[0x1F] = 0;
    if (GlobalInitFlag != 1) return MediusErrorNotInitialized;
    if (mediusBillingEnabled == 1 && MediusBillingIsLoaded() != 0) {
        printf("IDF... MediusAccountLogin...MediusBilling not loaded\n");
        return MediusErrorNotInitialized;
    }
    if (!(ghMyConnection != 0)) return MediusErrorNotConnected;
    gMediusFunctionPointers[4] = callback;
    gUserArguments[4] = pUserData;
    if (mediusBillingEnabled == 1) {
        params.LoginValue = mediusBillingLoginValue;
        sprintf(params.Extra, "%04d", 0);
        strncpy(params.AccountName, req->AccountName, 0x100);
        strncpy(params.Password, req->Password, 0x40);
        printf("IDF... MediusAccountLogin\n");
        printf("IDF... Account: %s, Password: *****\n", params.AccountName);
        mediusBillingLoginRequest = *req;
        ret = MediusBillingAccountLogin(&params, BillingLoginCallback, 0);
        if (ret != 0) return MediusErrorSendingMessage;
        return MediusErrorNone;
    } else {
        ret = MediusSendMessage(1, 7, 0x66, req);
        return ret != 0 ? MediusErrorSendingMessage : MediusErrorNone;
    }
}

MediusErrorCode MEDIUS_CLIENT_SECTION(MediusAccountLoginInternal) MediusAccountLoginInternal(void *req)
{
    printf("IDF... MediusAccountLoginInternal\n");
    if (GlobalInitFlag != 1) return MediusErrorNotInitialized;
    if (!(ghMyConnection != 0)) return MediusErrorNotConnected;
    if (MediusSendMessage(1, 7, 0x66, &mediusBillingLoginRequest) != 0) return MediusErrorSendingMessage;
    return MediusErrorNone;
}

MediusErrorCode MEDIUS_CLIENT_SECTION(MediusAccountLogout) MediusAccountLogout(MediusAccountLogoutRequest *req, MediusCallback callback, void *pUserData)
{
    req->MessageID[0x14] = 0;
    req->SessionKey[0x10] = 0;
    if (GlobalInitFlag != 1) return MediusErrorNotInitialized;
    printf("IDF... MediusAccountLogout\n");
    if (mediusBillingEnabled == 1 && MediusBillingIsLoaded() != 0) {
        printf("IDF... MediusAccountLogout...MediusBilling not loaded\n");
        return MediusErrorNotInitialized;
    }
    if (!(ghMyConnection != 0)) return MediusErrorNotConnected;
    gMediusFunctionPointers[5] = callback;
    gUserArguments[5] = pUserData;
    printf("IDF... MediusAccountLogout\n");
    if (mediusBillingEnabled == 1) {
        mediusBillingLogoutRequest = *req;
        if (MediusBillingAccountLogout(BillingLogoutCallback, 0)) return -3;
        return MediusSendMessage(1, 0x15, 0x26, req) != 0 ? MediusErrorSendingMessage : MediusErrorNone;
    }
    return MediusSendMessage(1, 0x15, 0x26, req) != 0 ? MediusErrorSendingMessage : MediusErrorNone;
}

MediusErrorCode MEDIUS_CLIENT_SECTION(MediusAccountLogoutInternal) MediusAccountLogoutInternal(MediusAccountLogoutRequest *req)
{
    printf("IDF... MediusAccountLogoutInternal\n");
    if (GlobalInitFlag != 1) return MediusErrorNotInitialized;
    if (!(ghMyConnection != 0)) return MediusErrorNotConnected;
    if (MediusSendMessage(1, 0x15, 0x26, &mediusBillingLogoutRequest) != 0) return MediusErrorSendingMessage;
    return MediusErrorNone;
}

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/MediusClientLibrary/src/MediusClient", func_01ED6908);

MediusErrorCode MEDIUS_CLIENT_SECTION(MediusAccountRegistration) MediusAccountRegistration(MediusAccountRegistrationRequest *MyAccountRegistrationRequest, MediusTypeAccountRegistrationCallback MyAccountRegistrationCallback,void *pUserData)
{
    MyAccountRegistrationRequest->MessageID[0x14] = 0;
    MyAccountRegistrationRequest->SessionKey[0x10] = 0;
    MyAccountRegistrationRequest->AccountName[0x1f] = 0;
    MyAccountRegistrationRequest->Password[0x1f] = 0;
    if (GlobalInitFlag != 1) return MediusErrorNotInitialized;
    if (!(ghMyConnection != 0)) return MediusErrorNotConnected;
    gMediusFunctionPointers[6] = MyAccountRegistrationCallback;
    gUserArguments[6] = pUserData;
    if (MediusSendMessage(1, 9, 0x6c, MyAccountRegistrationRequest) != 0) return MediusErrorSendingMessage;
    return MediusErrorNone;
}

MediusErrorCode MEDIUS_CLIENT_SECTION(MediusAccountUpdateStats) MediusAccountUpdateStats(MediusAccountUpdateStatsRequest *MyAccountUpdateStatsRequest, MediusTypeAccountUpdateStatsCallback MyAccountUpdateStatsCallback,void *pUserData)
{
    MyAccountUpdateStatsRequest->MessageID[0x14] = 0;
    MyAccountUpdateStatsRequest->SessionKey[0x10] = 0;
    if (GlobalInitFlag != 1) return MediusErrorNotInitialized;
    if (!(ghMyConnection != 0)) return MediusErrorNotConnected;
    gMediusFunctionPointers[9] = MyAccountUpdateStatsCallback;
    gUserArguments[9] = pUserData;
    if (MediusSendMessage(1, 0x11, 0x126, MyAccountUpdateStatsRequest) != 0) return MediusErrorSendingMessage;
    return MediusErrorNone;
}

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/MediusClientLibrary/src/MediusClient", func_01ED6A18);

MediusErrorCode MEDIUS_CLIENT_SECTION(MediusAccountDelete) MediusAccountDelete(MediusAccountDeleteRequest *req, MediusTypeAccountDeleteCallback callback, void *pUserData)
{
    if (GlobalInitFlag != 1) return MediusErrorNotInitialized;
    if (!(ghMyConnection != 0)) return MediusErrorNotConnected;
    if (mediusBillingEnabled == 1) return MediusErrorFeatureNotEnabled;
    gMediusFunctionPointers[11] = callback;
    gUserArguments[11] = pUserData;
    if (MediusSendMessage(1, 0x13, 0x46, req) != 0) return MediusErrorSendingMessage;
    return MediusErrorNone;
}

MediusErrorCode MEDIUS_CLIENT_SECTION(MediusAnonymousLogin) MediusAnonymousLogin(MediusAnonymousLoginRequest *MyAnonymousLoginRequest, MediusTypeAnonymousLoginCallback MyAnonymousLoginCallback,void *pUserData)
{
    MyAnonymousLoginRequest->MessageID[0x14] = 0;
    MyAnonymousLoginRequest->SessionKey[0x10] = 0;
    MyAnonymousLoginRequest->SessionDisplayName[0x1f] = 0;
    if (GlobalInitFlag != 1) return MediusErrorNotInitialized;
    if (!(ghMyConnection != 0)) return MediusErrorNotConnected;
    gMediusFunctionPointers[12] = MyAnonymousLoginCallback;
    gUserArguments[12] = pUserData;
    if (MediusSendMessage(1, 0x19, 0x146, MyAnonymousLoginRequest) != 0) return MediusErrorSendingMessage;
    return MediusErrorNone;
}

MediusErrorCode MEDIUS_CLIENT_SECTION(MediusCreateGame) MediusCreateGame(MediusCreateGameRequest *MyCreateGameRequest, MediusTypeCreateGameCallback MyCreateGameCallback,void *pUserData)
{
    MyCreateGameRequest->MessageID[0x14] = 0;
    MyCreateGameRequest->SessionKey[0x10] = 0;
    MyCreateGameRequest->GameName[0x3f] = 0;
    MyCreateGameRequest->GamePassword[0x1f] = 0;
    MyCreateGameRequest->SpectatorPassword[0x1f] = 0;
    if (GlobalInitFlag != 1) return MediusErrorNotInitialized;
    if (!(ghMyConnection != 0)) return MediusErrorNotConnected;
    gMediusFunctionPointers[15] = MyCreateGameCallback;
    gUserArguments[15] = pUserData;
    if (MediusSendMessage(4, 0x2f, 0xe8, MyCreateGameRequest) != 0) return MediusErrorSendingMessage;
    return MediusErrorNone;
}

MediusErrorCode MEDIUS_CLIENT_SECTION(MediusTextFilter) MediusTextFilter(MediusTextFilterRequest *MyTextFilterRequest, MediusTypeTextFilterCallback MyTextFilterCallback,void *pUserData)
{
    MyTextFilterRequest->MessageID[0x14] = 0;
    MyTextFilterRequest->SessionKey[0x10] = 0;
    MyTextFilterRequest->Text[0x3f] = 0;
    if (GlobalInitFlag != 1) return MediusErrorNotInitialized;
    if (!(ghMyConnection != 0)) return MediusErrorNotConnected;
    gMediusFunctionPointers[48] = MyTextFilterCallback;
    gUserArguments[48] = pUserData;
    if (MediusSendMessage(1, 0x98, 0x6c, MyTextFilterRequest) != 0) return MediusErrorSendingMessage;
    return MediusErrorNone;
}

MediusErrorCode MEDIUS_CLIENT_SECTION(MediusCreateChannel) MediusCreateChannel(MediusCreateChannelRequest *MyCreateChannelRequest, MediusTypeCreateChannelCallback MyCreateChannelCallback,void *pUserData)
{
    MyCreateChannelRequest->MessageID[0x14] = 0;
    MyCreateChannelRequest->SessionKey[0x10] = 0;
    MyCreateChannelRequest->LobbyName[0x3f] = 0;
    MyCreateChannelRequest->LobbyPassword[0x1f] = 0;
    if (GlobalInitFlag != 1) return MediusErrorNotInitialized;
    if (!(ghMyConnection != 0)) return MediusErrorNotConnected;
    gMediusFunctionPointers[16] = MyCreateChannelCallback;
    gUserArguments[16] = pUserData;
    if (MediusSendMessage(4, 0x14, 0xa4, MyCreateChannelRequest) != 0) return MediusErrorSendingMessage;
    return MediusErrorNone;
}

MediusErrorCode MEDIUS_CLIENT_SECTION(MediusJoinGame) MediusJoinGame(MediusJoinGameRequest *req, MediusTypeJoinGameCallback callback, void *pUserData)
{
    MediusResolveInParams params;
    char out[0x10];
    int err;

    req->MessageID[0x14] = 0;
    req->SessionKey[0x10] = 0;
    req->Name[0x29] = 0;
    if (GlobalInitFlag != 1) return MediusErrorNotInitialized;
    if (!(ghMyConnection != 0)) return MediusErrorNotConnected;
    gMediusFunctionPointers[17] = callback;
    gUserArguments[17] = pUserData;
    if (req->AddressType == 2) {
        if (NetSetDefaultResolveAddrParams(&params) != 0) return -2;
        MediusGetNatServiceAddress(&params.NatAddress);
        params.pfCallback = MediusResolveAddrCallback;
        MediusSetProcessingState(3);
        MediusSetQueuedRequest(0x2D, req);
        err = NetResolveAddr(&params, out);
        if (err != 0) {
            MediusSetProcessingState(0);
            return -2;
        }
        return err;
    }
    if (MediusSendMessage(1, 0xF3, 0xC4, req) != 0) return MediusErrorSendingMessage;
    return MediusErrorNone;
}

MediusErrorCode MEDIUS_CLIENT_SECTION(MediusJoinChannel) MediusJoinChannel(MediusJoinChannelRequest *MyJoinChannelRequest, MediusTypeJoinChannelCallback MyJoinChannelCallback,void *pUserData)
{
    MyJoinChannelRequest->MessageID[0x14] = 0;
    MyJoinChannelRequest->SessionKey[0x10] = 0;
    MyJoinChannelRequest->LobbyChannelPassword[0x1f] = 0;
    if (GlobalInitFlag != 1) return MediusErrorNotInitialized;
    if (!(ghMyConnection != 0)) return MediusErrorNotConnected;
    gMediusFunctionPointers[18] = MyJoinChannelCallback;
    gUserArguments[18] = pUserData;
    if (MediusSendMessage(1, 0x25, 0x4c, MyJoinChannelRequest) != 0) return MediusErrorSendingMessage;
    return MediusErrorNone;
}

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/MediusClientLibrary/src/MediusClient", func_01ED6E30);

MediusErrorCode MEDIUS_CLIENT_SECTION(MediusGetGamePlayers) MediusGetGamePlayers(MediusGameWorldPlayerListRequest *MyGameWorldPlayerListRequest, MediusTypeGameWorldPlayerListCallback MyGameWorldPlayerListCallback,void *pUserData)
{
    MyGameWorldPlayerListRequest->MessageID[0x14] = 0;
    MyGameWorldPlayerListRequest->SessionKey[0x10] = 0;
    if (GlobalInitFlag != 1) return MediusErrorNotInitialized;
    if (!(ghMyConnection != 0)) return MediusErrorNotConnected;
    gMediusFunctionPointers[14] = MyGameWorldPlayerListCallback;
    gUserArguments[14] = pUserData;
    if (MediusSendMessage(1, 0x2f, 0x2c, MyGameWorldPlayerListRequest) != 0) return MediusErrorSendingMessage;
    return MediusErrorNone;
}

MediusErrorCode MEDIUS_CLIENT_SECTION(MediusGetPlayerInfo) MediusGetPlayerInfo(MediusPlayerInfoRequest *MyPlayerInfoRequest, MediusTypePlayerInfoCallback MyPlayerInfoCallback,void *pUserData)
{
    MyPlayerInfoRequest->MessageID[0x14] = 0;
    MyPlayerInfoRequest->SessionKey[0x10] = 0;
    if (GlobalInitFlag != 1) return MediusErrorNotInitialized;
    if (!(ghMyConnection != 0)) return MediusErrorNotConnected;
    gMediusFunctionPointers[21] = MyPlayerInfoCallback;
    gUserArguments[21] = pUserData;
    if (MediusSendMessage(1, 0x31, 0x2c, MyPlayerInfoRequest) != 0) return MediusErrorSendingMessage;
    return MediusErrorNone;
}

MediusErrorCode MEDIUS_CLIENT_SECTION(MediusGetGameInfo) MediusGetGameInfo(MediusGameInfoRequest *MyGameInfoRequest, MediusTypeGameInfoCallback MyGameInfoCallback,void *pUserData)
{
    MyGameInfoRequest->MessageID[0x14] = 0;
    MyGameInfoRequest->SessionKey[0x10] = 0;
    if (GlobalInitFlag != 1) return MediusErrorNotInitialized;
    if (!(ghMyConnection != 0)) return MediusErrorNotConnected;
    gMediusFunctionPointers[22] = MyGameInfoCallback;
    gUserArguments[22] = pUserData;
    if (MediusSendMessage(4, 0x35, 0x2c, MyGameInfoRequest) != 0) return MediusErrorSendingMessage;
    return MediusErrorNone;
}

MediusErrorCode MEDIUS_CLIENT_SECTION(MediusGetChannelInfo) MediusGetChannelInfo(MediusChannelInfoRequest *MyChannelInfoRequest, MediusTypeChannelInfoCallback MyChannelInfoCallback,void *pUserData)
{
    MyChannelInfoRequest->MessageID[0x14] = 0;
    MyChannelInfoRequest->SessionKey[0x10] = 0;
    if (GlobalInitFlag != 1) return MediusErrorNotInitialized;
    if (!(ghMyConnection != 0)) return MediusErrorNotConnected;
    gMediusFunctionPointers[23] = MyChannelInfoCallback;
    gUserArguments[23] = pUserData;
    if (MediusSendMessage(1, 0x35, 0x2c, MyChannelInfoRequest) != 0) return MediusErrorSendingMessage;
    return MediusErrorNone;
}

MediusErrorCode MEDIUS_CLIENT_SECTION(MediusFindPlayer) MediusFindPlayer(MediusFindPlayerRequest *MyFindPlayerRequest, MediusTypeFindPlayerCallback MyFindPlayerCallback,void *pUserData)
{
    MyFindPlayerRequest->MessageID[0x14] = 0;
    MyFindPlayerRequest->SessionKey[0x10] = 0;
    MyFindPlayerRequest->Name[0x1f] = 0;
    if (GlobalInitFlag != 1) return MediusErrorNotInitialized;
    if (!(ghMyConnection != 0)) return MediusErrorNotConnected;
    gMediusFunctionPointers[25] = MyFindPlayerCallback;
    gUserArguments[25] = pUserData;
    if (MediusSendMessage(1, 0x39, 0x50, MyFindPlayerRequest) != 0) return MediusErrorSendingMessage;
    return MediusErrorNone;
}

MediusErrorCode MEDIUS_CLIENT_SECTION(MediusSendGenericChatMessage) MediusSendGenericChatMessage(MediusGenericChatMessage *MySendGenericChatMessage)
{
    MySendGenericChatMessage->MessageID[0x14] = 0;
    MySendGenericChatMessage->SessionKey[0x10] = 0;
    MySendGenericChatMessage->Message[0x3f] = 0;
    if (GlobalInitFlag != 1) return MediusErrorNotInitialized;
    if (!(ghMyConnection != 0)) return MediusErrorNotConnected;
    if (MediusSendMessage(4, 0x23, 0x70, MySendGenericChatMessage) != 0) return MediusErrorSendingMessage;
    return MediusErrorNone;
}

MediusErrorCode MEDIUS_CLIENT_SECTION(MediusSendBinaryMessage) MediusSendBinaryMessage(MediusBinaryMessage *MySendBinaryMessage)
{
    MySendBinaryMessage->MessageID[0x14] = 0;
    MySendBinaryMessage->SessionKey[0x10] = 0;
    if (GlobalInitFlag != 1) return MediusErrorNotInitialized;
    if (!(ghMyConnection != 0)) return MediusErrorNotConnected;
    if (MediusSendMessage(4, 0x16, 0x1c0, MySendBinaryMessage) != 0) return MediusErrorSendingMessage;
    return MediusErrorNone;
}

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/MediusClientLibrary/src/MediusClient", func_01ED7190);

MediusErrorCode MEDIUS_CLIENT_SECTION(MediusAddToBuddyList) MediusAddToBuddyList(MediusAddToBuddyListRequest *MyAddToBuddyListRequest, MediusTypeAddToBuddyListCallback MyAddToBuddyListCallback,void *pUserData)
{
    MyAddToBuddyListRequest->MessageID[0x14] = 0;
    MyAddToBuddyListRequest->SessionKey[0x10] = 0;
    if (GlobalInitFlag != 1) return MediusErrorNotInitialized;
    if (!(ghMyConnection != 0)) return MediusErrorNotConnected;
    gMediusFunctionPointers[28] = MyAddToBuddyListCallback;
    gUserArguments[28] = pUserData;
    if (MediusSendMessage(1, 0x3f, 0x2c, MyAddToBuddyListRequest) != 0) return MediusErrorSendingMessage;
    return MediusErrorNone;
}

MediusErrorCode MEDIUS_CLIENT_SECTION(MediusRemoveFromBuddyList) MediusRemoveFromBuddyList(MediusRemoveFromBuddyListRequest *MyRemoveFromBuddyListRequest, MediusTypeRemoveFromBuddyListCallback MyRemoveFromBuddyListCallback,void *pUserData)
{
    MyRemoveFromBuddyListRequest->MessageID[0x14] = 0;
    MyRemoveFromBuddyListRequest->SessionKey[0x10] = 0;
    if (GlobalInitFlag != 1) return MediusErrorNotInitialized;
    if (!(ghMyConnection != 0)) return MediusErrorNotConnected;
    gMediusFunctionPointers[29] = MyRemoveFromBuddyListCallback;
    gUserArguments[29] = pUserData;
    if (MediusSendMessage(1, 0x41, 0x2c, MyRemoveFromBuddyListRequest) != 0) return MediusErrorSendingMessage;
    return MediusErrorNone;
}

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/MediusClientLibrary/src/MediusClient", func_01ED7298);

MediusErrorCode MEDIUS_CLIENT_SECTION(MediusGetIgnoreList) MediusGetIgnoreList(MediusGetIgnoreListRequest *MyGetIgnoreListRequest, MediusTypeGetIgnoreListCallback MyGetIgnoreListCallback,void *pUserData)
{
    MyGetIgnoreListRequest->MessageID[0x14] = 0;
    MyGetIgnoreListRequest->SessionKey[0x10] = 0;
    if (GlobalInitFlag != 1) return MediusErrorNotInitialized;
    if (!(ghMyConnection != 0)) return MediusErrorNotConnected;
    gMediusFunctionPointers[32] = MyGetIgnoreListCallback;
    gUserArguments[32] = pUserData;
    if (MediusSendMessage(1, 0xc0, 0x26, MyGetIgnoreListRequest) != 0) return MediusErrorSendingMessage;
    return MediusErrorNone;
}

MediusErrorCode MEDIUS_CLIENT_SECTION(MediusAddToIgnoreList) MediusAddToIgnoreList(MediusAddToIgnoreListRequest *MyAddToIgnoreListRequest, MediusTypeAddToIgnoreListCallback MyAddToIgnoreListCallback,void *pUserData)
{
    MyAddToIgnoreListRequest->MessageID[0x14] = 0;
    MyAddToIgnoreListRequest->SessionKey[0x10] = 0;
    if (GlobalInitFlag != 1) return MediusErrorNotInitialized;
    if (!(ghMyConnection != 0)) return MediusErrorNotConnected;
    gMediusFunctionPointers[33] = MyAddToIgnoreListCallback;
    gUserArguments[33] = pUserData;
    if (MediusSendMessage(1, 0xc2, 0x2c, MyAddToIgnoreListRequest) != 0) return MediusErrorSendingMessage;
    return MediusErrorNone;
}

MediusErrorCode MEDIUS_CLIENT_SECTION(MediusRemoveFromIgnoreList) MediusRemoveFromIgnoreList(MediusRemoveFromIgnoreListRequest *MyRemoveFromIgnoreListRequest, MediusTypeRemoveFromIgnoreListCallback MyRemoveFromIgnoreListCallback,void *pUserData)
{
    MyRemoveFromIgnoreListRequest->MessageID[0x14] = 0;
    MyRemoveFromIgnoreListRequest->SessionKey[0x10] = 0;
    if (GlobalInitFlag != 1) return MediusErrorNotInitialized;
    if (!(ghMyConnection != 0)) return MediusErrorNotConnected;
    gMediusFunctionPointers[34] = MyRemoveFromIgnoreListCallback;
    gUserArguments[34] = pUserData;
    if (MediusSendMessage(1, 0xc4, 0x2c, MyRemoveFromIgnoreListRequest) != 0) return MediusErrorSendingMessage;
    return MediusErrorNone;
}

MediusErrorCode MEDIUS_CLIENT_SECTION(MediusGetPolicy) MediusGetPolicy(MediusGetPolicyRequest *req, MediusTypeGetPolicyCallback callback, void *pUserData)
{
    req->MessageID[0x14] = 0;
    req->SessionKey[0x10] = 0;
    if (GlobalInitFlag != 1) return MediusErrorNotInitialized;
    if (!(ghMyConnection != 0)) return MediusErrorNotConnected;
    if (req->MessageID[0] == 0) return MediusErrorInvalidParameter;
    switch (req->PolicyType) {
    case 0:
        if (strcmp(req->MessageID, G_MCL_PrivacyPolicyMessageID) == 0) return MediusErrorInvalidParameter;
        strcpy(G_MCL_UsagePolicyMessageID, req->MessageID);
        gMediusFunctionPointers[35] = callback;
        gUserArguments[35] = pUserData;
        break;
    case 1:
        if (strcmp(req->MessageID, G_MCL_UsagePolicyMessageID) == 0) return MediusErrorInvalidParameter;
        strcpy(G_MCL_PrivacyPolicyMessageID, req->MessageID);
        gMediusFunctionPointers[36] = callback;
        gUserArguments[36] = pUserData;
        break;
    default:
        return MediusErrorInvalidParameter;
    }
    if (MediusSendMessage(1, 0x47, 0x2C, req) != 0) return MediusErrorSendingMessage;
    return MediusErrorNone;
}

MediusErrorCode MEDIUS_CLIENT_SECTION(MediusSendPlayerReport) MediusSendPlayerReport(MediusPlayerReport *PlayerReport)
{
    PlayerReport->SessionKey[0x10] = 0;
    if (GlobalInitFlag != 1) return MediusErrorNotInitialized;
    if (!(ghMyConnection != 0)) return MediusErrorNotConnected;
    if (MediusSendMessage(1, 1, 0x118, PlayerReport->SessionKey) != 0) return MediusErrorSendingMessage;
    return MediusErrorNone;
}

MediusErrorCode MEDIUS_CLIENT_SECTION(MediusSendWorldReport) MediusSendWorldReport(MediusWorldReport *WorldReport)
{
    WorldReport->GameName[0x3f] = 0;
    if (GlobalInitFlag != 1) return MediusErrorNotInitialized;
    if (!(ghMyConnection != 0)) return MediusErrorNotConnected;
    if (MediusSendMessage(4, 0x30, 0x180, WorldReport) != 0) return MediusErrorSendingMessage;
    return MediusErrorNone;
}

MediusErrorCode MEDIUS_CLIENT_SECTION(MediusSendEndGameReport) MediusSendEndGameReport(MediusEndGameReport *EndGameReport)
{
    EndGameReport->SessionKey[0x10] = 0;
    EndGameReport->WinningTeam[0x3f] = 0;
    EndGameReport->WinningPlayer[0x1f] = 0;
    if (GlobalInitFlag != 1) return MediusErrorNotInitialized;
    if (!(ghMyConnection != 0)) return MediusErrorNotConnected;
    if (MediusSendMessage(1, 2, 0x7c, EndGameReport->SessionKey) != 0) return MediusErrorSendingMessage;
    return MediusErrorNone;
}

MediusErrorCode MEDIUS_CLIENT_SECTION(MediusGetAnnouncements) MediusGetAnnouncements(MediusGetAnnouncementsRequest *MyGetAnnouncementsRequest, MediusTypeGetAnnouncementsCallback MyGetAnnouncementsCallback,void *pUserData)
{
    MyGetAnnouncementsRequest->MessageID[0x14] = 0;
    MyGetAnnouncementsRequest->SessionKey[0x10] = 0;
    if (GlobalInitFlag != 1) return MediusErrorNotInitialized;
    if (!(ghMyConnection != 0)) return MediusErrorNotConnected;
    gMediusFunctionPointers[37] = MyGetAnnouncementsCallback;
    gUserArguments[37] = pUserData;
    if (MediusSendMessage(1, 0x4b, 0x2c, MyGetAnnouncementsRequest) != 0) return MediusErrorSendingMessage;
    return MediusErrorNone;
}

MediusErrorCode MEDIUS_CLIENT_SECTION(MediusGetAllAnnouncements) MediusGetAllAnnouncements(MediusGetAllAnnouncementsRequest *MyGetAllAnnouncementsRequest, MediusTypeGetAnnouncementsCallback MyGetAnnouncementsCallback,void *pUserData)
{
    MyGetAllAnnouncementsRequest->MessageID[0x14] = 0;
    MyGetAllAnnouncementsRequest->SessionKey[0x10] = 0;
    if (GlobalInitFlag != 1) return MediusErrorNotInitialized;
    if (!(ghMyConnection != 0)) return MediusErrorNotConnected;
    gMediusFunctionPointers[37] = MyGetAnnouncementsCallback;
    gUserArguments[37] = pUserData;
    if (MediusSendMessage(1, 0x4c, 0x2c, MyGetAllAnnouncementsRequest) != 0) return MediusErrorSendingMessage;
    return MediusErrorNone;
}

MediusErrorCode MEDIUS_CLIENT_SECTION(MediusSetGameListFilter) MediusSetGameListFilter(MediusSetGameListFilterRequest *MySetGameListFilterRequest, MediusTypeSetGameListFilterCallback MySetGameListFilterCallback,void *pUserData)
{
    MySetGameListFilterRequest->MessageID[0x14] = 0;
    if (GlobalInitFlag != 1) return MediusErrorNotInitialized;
    if (!(ghMyConnection != 0)) return MediusErrorNotConnected;
    gMediusFunctionPointers[38] = MySetGameListFilterCallback;
    gUserArguments[38] = pUserData;
    if (MediusSendMessage(4, 0x33, 0x28, MySetGameListFilterRequest) != 0) return MediusErrorSendingMessage;
    return MediusErrorNone;
}

MediusErrorCode MEDIUS_CLIENT_SECTION(MediusClearGameListFilter) MediusClearGameListFilter(MediusClearGameListFilterRequest *MyClearGameListFilterRequest, MediusTypeClearGameListFilterCallback MyClearGameListFilterCallback,void *pUserData)
{
    MyClearGameListFilterRequest->MessageID[0x14] = 0;
    if (GlobalInitFlag != 1) return MediusErrorNotInitialized;
    if (!(ghMyConnection != 0)) return MediusErrorNotConnected;
    gMediusFunctionPointers[39] = MyClearGameListFilterCallback;
    gUserArguments[39] = pUserData;
    if (MediusSendMessage(4, 0x31, 0x1c, MyClearGameListFilterRequest) != 0) return MediusErrorSendingMessage;
    return MediusErrorNone;
}

MediusErrorCode MEDIUS_CLIENT_SECTION(MediusGetGameListFilter) MediusGetGameListFilter(MediusGetGameListFilterRequest *MyGetGameListFilterRequest, MediusTypeGetGameListFilterCallback MyGetGameListFilterCallback,void *pUserData)
{
    MyGetGameListFilterRequest->MessageID[0x14] = 0;
    MyGetGameListFilterRequest->SessionKey[0x10] = 0;
    if (GlobalInitFlag != 1) return MediusErrorNotInitialized;
    if (!(ghMyConnection != 0)) return MediusErrorNotConnected;
    gMediusFunctionPointers[40] = MyGetGameListFilterCallback;
    gUserArguments[40] = pUserData;
    if (MediusSendMessage(1, 0x52, 0x26, MyGetGameListFilterRequest) != 0) return MediusErrorSendingMessage;
    return MediusErrorNone;
}

int MEDIUS_CLIENT_SECTION(MediusCreateMessageID) MediusCreateMessageID(char *SessionKey, int MessageType, void *pRequest)
{
    ((char *)SessionKey)[0x10] = 0;
    ((char *)pRequest)[0x14] = 0;
    iCreateAndAllocateMessageID(SessionKey, D_169D58, MessageType, pRequest);
    if (D_169D58 >= 999) {
        D_169D58 = 0;
    } else {
        D_169D58++;
    }
    return 0;
}

MediusErrorCode MEDIUS_CLIENT_SECTION(MediusGetMyIP) MediusGetMyIP(MediusGetMyIPRequest *MyGetMyIPRequest,MediusTypeGetMyIPCallback MyGetMyIPCallback, void *pUserData)
{
    MyGetMyIPRequest->MessageID[0x14] = 0;
    MyGetMyIPRequest->SessionKey[0x10] = 0;
    if (GlobalInitFlag != 1) return MediusErrorNotInitialized;
    if (!(ghMyConnection != 0)) return MediusErrorNotConnected;
    gMediusFunctionPointers[42] = MyGetMyIPCallback;
    gUserArguments[42] = pUserData;
    if (MediusSendMessage(1, 0x1b, 0x26, MyGetMyIPRequest) != 0) return MediusErrorSendingMessage;
    return MediusErrorNone;
}

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/MediusClientLibrary/src/MediusClient", func_01ED79C8);

MediusErrorCode MEDIUS_CLIENT_SECTION(MediusAccountGetID) MediusAccountGetID(MediusAccountGetIDRequest *MyAccountGetIDRequest, MediusTypeAccountGetIDCallback MyAccountGetIDCallback,void *pUserData)
{
    MyAccountGetIDRequest->MessageID[0x14] = 0;
    MyAccountGetIDRequest->SessionKey[0x10] = 0;
    if (GlobalInitFlag != 1) return MediusErrorNotInitialized;
    if (!(ghMyConnection != 0)) return MediusErrorNotConnected;
    gMediusFunctionPointers[3] = MyAccountGetIDCallback;
    gUserArguments[3] = pUserData;
    if (MediusSendMessage(1, 0x17, 0x46, MyAccountGetIDRequest) != 0) return MediusErrorSendingMessage;
    return MediusErrorNone;
}

MediusErrorCode MEDIUS_CLIENT_SECTION(MediusGetLocations) MediusGetLocations(MediusGetLocationsRequest *MyGetLocationsRequest, MediusTypeGetLocationsCallback MyGetLocationsCallback,void *pUserData)
{
    MyGetLocationsRequest->MessageID[0x14] = 0;
    MyGetLocationsRequest->SessionKey[0x10] = 0;
    if (GlobalInitFlag != 1) return MediusErrorNotInitialized;
    if (!(ghMyConnection != 0)) return MediusErrorNotConnected;
    gMediusFunctionPointers[45] = MyGetLocationsCallback;
    gUserArguments[45] = pUserData;
    if (MediusSendMessage(1, 0x8c, 0x26, MyGetLocationsRequest) != 0) return MediusErrorSendingMessage;
    return MediusErrorNone;
}

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/MediusClientLibrary/src/MediusClient", func_01ED7AD8);

MediusErrorCode MEDIUS_CLIENT_SECTION(MediusGenericChatSetFilter) MediusGenericChatSetFilter(MediusGenericChatSetFilterRequest *MyGenericChatSetFilterRequest, MediusTypeGenericChatSetFilterCallback MyGenericChatSetFilterCallback,void *pUserData)
{
    MyGenericChatSetFilterRequest->MessageID[0x14] = 0;
    MyGenericChatSetFilterRequest->SessionKey[0x10] = 0;
    if (GlobalInitFlag != 1) return MediusErrorNotInitialized;
    if (!(ghMyConnection != 0)) return MediusErrorNotConnected;
    gMediusFunctionPointers[71] = MyGenericChatSetFilterCallback;
    gUserArguments[71] = pUserData;
    if (MediusSendMessage(4, 0x25, 0x36, MyGenericChatSetFilterRequest) != 0) return MediusErrorSendingMessage;
    return MediusErrorNone;
}

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/MediusClientLibrary/src/MediusClient", func_01ED7B70);

void MEDIUS_CLIENT_SECTION(MediusSetDefaultConnectInParams) MediusSetDefaultConnectInParams(MediusConnectInParams *pParams, char *pSessionKey, char *pServerIP, int ServerPort, int WorldID)
{
    NetConnectInParams params;

    memset(pParams, 0, sizeof(MediusConnectInParams));
    NetSetDefaultConnectParams(&params);
    memcpy(pParams->StreamMediaParams, params.StreamMediaParams, sizeof(params.StreamMediaParams));
    pParams->ConnectionInfo.WorldID = WorldID;
    pParams->ConnectionInfo.Type = 1;
    if (pSessionKey) {
        strncpy(pParams->ConnectionInfo.aSessionKey, pSessionKey, strlen(pSessionKey) + 1);
    } else {
        pParams->ConnectionInfo.aSessionKey[0] = 0;
    }
    pParams->SendBufferSize = 0x100;
    memset(pParams->ConnectionInfo.ServerKey, 0, sizeof(pParams->ConnectionInfo.ServerKey));
    pParams->ConnectionInfo.aAccessKey[0] = 0;
    pParams->ConnectionInfo.AddressList.aAddressList[0].AddressType = NetAddressTypeExternal;
    strncpy(pParams->ConnectionInfo.AddressList.aAddressList[0].Address, pServerIP, strlen(pServerIP) + 1);
    pParams->ConnectionInfo.AddressList.aAddressList[0].Port = ServerPort;
    pParams->ConnectionInfo.AddressList.aAddressList[1].AddressType = NetAddressTypeNone;
    pParams->ConnectionInfo.AddressList.aAddressList[1].Address[0] = 0;
    pParams->ConnectionInfo.AddressList.aAddressList[1].Port = 0;
    pParams->f110 = 0;
    pParams->f114 = 0;
    pParams->f118 = 0;
}

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/MediusClientLibrary/src/MediusClient", func_01ED7C88);

MediusErrorCode MEDIUS_CLIENT_SECTION(MediusSetLocalizationParams) MediusSetLocalizationParams(MediusSetLocalizationParamsRequest *MySetLocalizationParams, MediusTypeSetLocalizationParamsCallback MySetLocalizationParamsCallback,void *pUserData)
{
    MySetLocalizationParams->MessageID[0x14] = 0;
    MySetLocalizationParams->SessionKey[0x10] = 0;
    if (GlobalInitFlag != 1) return MediusErrorNotInitialized;
    if (!(ghMyConnection != 0)) return MediusErrorNotConnected;
    gMediusFunctionPointers[54] = MySetLocalizationParamsCallback;
    gUserArguments[54] = pUserData;
    if (MediusSendMessage(1, 0xa3, 0x30, MySetLocalizationParams) != 0) return MediusErrorSendingMessage;
    return MediusErrorNone;
}

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/MediusClientLibrary/src/MediusClient", func_01ED7D28);

typedef struct { // 0x24
    /* 0x00 */ char MessageID[21];
    /* 0x18 */ unsigned int InfoType;
    /* 0x1C */ int CharacterEncoding;
    /* 0x20 */ int Language;
} MediusGetUniverseInformationRequest;
typedef void (*MediusTypeUniverseNewsCallback)(void);
typedef void (*MediusTypeUniverseVariableInfoCallback)(void);
extern unsigned int G_MCL_uiRequestInfoType;
extern unsigned int G_MCL_uiCurInfoType;
extern int D_169D2C;

MediusErrorCode MEDIUS_CLIENT_SECTION(MediusGetUniverseInformation) MediusGetUniverseInformation(MediusGetUniverseInformationRequest *req, MediusTypeUniverseNewsCallback newsCallback, MediusTypeUniverseVariableInfoCallback infoCallback, void *newsArg, void *infoArg)
{
    unsigned int infoType;

    req->MessageID[0x14] = 0;
    if (GlobalInitFlag != 1) return MediusErrorNotInitialized;
    if (!(ghMyConnection != 0)) return MediusErrorNotConnected;
    infoType = req->InfoType;
    if (infoType & 1) {
        G_MCL_uiRequestInfoType = 0x78;
        if (infoType & 2) {
            G_MCL_uiRequestInfoType = 0x7A;
        }
        if (infoType & 0x200) {
            G_MCL_uiRequestInfoType |= 0x200;
        }
        req->InfoType = G_MCL_uiRequestInfoType;
    } else {
        G_MCL_uiRequestInfoType = infoType;
    }
    G_MCL_uiCurInfoType = 0;
    D_169D2C = 1;
    ((MEDIUS_FUNCTION_POINTER *)gMediusFunctionPointers)->Callback[56] = (MediusCallback)newsCallback;
    gUserArguments[57] = gUserArguments[56] = infoArg;
    ((MEDIUS_FUNCTION_POINTER *)gMediusFunctionPointers)->Callback[57] = (MediusCallback)infoCallback;
    if (MediusSendMessage(1, 200, 0x24, req) != 0) return MediusErrorSendingMessage;
    return MediusErrorNone;
}

MediusErrorCode MEDIUS_CLIENT_SECTION(MediusGetBuddyList_ExtraInfo) MediusGetBuddyList_ExtraInfo(MediusGetBuddyList_ExtraInfoRequest *MyGetBuddyListRequest, MediusTypeGetBuddyList_ExtraInfoCallback MyGetBuddyListCallback,void *pUserData)
{
    MyGetBuddyListRequest->MessageID[0x14] = 0;
    if (GlobalInitFlag != 1) return MediusErrorNotInitialized;
    if (!(ghMyConnection != 0)) return MediusErrorNotConnected;
    gMediusFunctionPointers[58] = MyGetBuddyListCallback;
    gUserArguments[58] = pUserData;
    if (MediusSendMessage(1, 0xd6, 0x15, MyGetBuddyListRequest) != 0) return MediusErrorSendingMessage;
    return MediusErrorNone;
}

MediusErrorCode MEDIUS_CLIENT_SECTION(MediusGetTotalRankings) MediusGetTotalRankings(MediusGetTotalRankingsRequest *MyGetTotalRankingsRequest, MediusTypeGetTotalRankingsCallback MyGetTotalRankingsCallback,void *pUserData)
{
    MyGetTotalRankingsRequest->MessageID[0x14] = 0;
    if (GlobalInitFlag != 1) return MediusErrorNotInitialized;
    if (!(ghMyConnection != 0)) return MediusErrorNotConnected;
    gMediusFunctionPointers[59] = MyGetTotalRankingsCallback;
    gUserArguments[59] = pUserData;
    if (MediusSendMessage(1, 0xd8, 0x1c, MyGetTotalRankingsRequest) != 0) return MediusErrorSendingMessage;
    return MediusErrorNone;
}

MediusErrorCode MEDIUS_CLIENT_SECTION(MediusGetLobbyPlayerNames_ExtraInfo) MediusGetLobbyPlayerNames_ExtraInfo(MediusGetLobbyPlayerNames_ExtraInfoRequest *MyGetLobbyPlayerNamesRequest, MediusTypeGetLobbyPlayerNames_ExtraInfoCallback MyGetLobbyPlayerNames_ExtraInfoCallback, void *pUserData)
{
    MyGetLobbyPlayerNamesRequest->MessageID[0x14] = 0;
    if (GlobalInitFlag != 1) return MediusErrorNotInitialized;
    if (!(ghMyConnection != 0)) return MediusErrorNotConnected;
    gMediusFunctionPointers[60] = MyGetLobbyPlayerNames_ExtraInfoCallback;
    gUserArguments[60] = pUserData;
    if (MediusSendMessage(1, 0xdc, 0x1c, MyGetLobbyPlayerNamesRequest) != 0) return MediusErrorSendingMessage;
    return MediusErrorNone;
}

MediusErrorCode MEDIUS_CLIENT_SECTION(MediusGetGames_ExtraInfo) MediusGetGames_ExtraInfo(MediusGameList_ExtraInfoRequest *GameList_ExtraInfoRequest, MediusTypeGameList_ExtraInfoCallback GameList_ExtraInfoCallback,void *pUserData)
{
    GameList_ExtraInfoRequest->MessageID[0x14] = 0;
    if (GlobalInitFlag != 1) return MediusErrorNotInitialized;
    if (!(ghMyConnection != 0)) return MediusErrorNotConnected;
    gMediusFunctionPointers[61] = GameList_ExtraInfoCallback;
    gUserArguments[61] = pUserData;
    if (MediusSendMessage(4, 0x37, 0x1a, GameList_ExtraInfoRequest) != 0) return MediusErrorSendingMessage;
    return MediusErrorNone;
}

MediusErrorCode MEDIUS_CLIENT_SECTION(MediusGetChannels_ExtraInfo) MediusGetChannels_ExtraInfo(MediusChannelList_ExtraInfoRequest *MyChannelList_ExtraInfoRequest, MediusTypeChannelList_ExtraInfoCallback MyChannelList_ExtraInfoCallback,void *pUserData)
{
    MyChannelList_ExtraInfoRequest->MessageID[0x14] = 0;
    if (GlobalInitFlag != 1) return MediusErrorNotInitialized;
    if (!(ghMyConnection != 0)) return MediusErrorNotConnected;
    gMediusFunctionPointers[62] = MyChannelList_ExtraInfoCallback;
    gUserArguments[62] = pUserData;
    if (MediusSendMessage(4, 0x1f, 0x1a, MyChannelList_ExtraInfoRequest) != 0) return MediusErrorSendingMessage;
    return MediusErrorNone;
}

MediusErrorCode MEDIUS_CLIENT_SECTION(MediusLadderList_ExtraInfo) MediusLadderList_ExtraInfo(MediusLadderList_ExtraInfoRequest *req, MediusTypeLadderList_ExtraInfoCallback callback, void *pUserData)
{
    req->MessageID[0x14] = 0;
    if (GlobalInitFlag != 1) return MediusErrorNotInitialized;
    if (!(ghMyConnection != 0)) return MediusErrorNotConnected;
    gMediusFunctionPointers[63] = callback;
    gUserArguments[63] = pUserData;
    if ((unsigned int)req->LadderStatIndex > 99) {
        req->LadderStatIndex = 0;
    }
    if (MediusSendMessage(4, 15, 0x28, req) != 0) return MediusErrorSendingMessage;
    return MediusErrorNone;
}

MediusErrorCode MEDIUS_CLIENT_SECTION(MediusLadderPosition_ExtraInfo) MediusLadderPosition_ExtraInfo(MediusLadderPosition_ExtraInfoRequest *req, MediusTypeLadderPosition_ExtraInfoCallback callback, void *pUserData)
{
    req->MessageID[0x14] = 0;
    if (GlobalInitFlag != 1) return MediusErrorNotInitialized;
    if (!(ghMyConnection != 0)) return MediusErrorNotConnected;
    gMediusFunctionPointers[64] = callback;
    gUserArguments[64] = pUserData;
    if ((unsigned int)req->LadderStatIndex > 99) {
        req->LadderStatIndex = 0;
    }
    if (MediusSendMessage(1, 0xF1, 0x24, req) != 0) return MediusErrorSendingMessage;
    return MediusErrorNone;
}

MediusErrorCode MEDIUS_CLIENT_SECTION(MediusUpdateLadderStatsWide) MediusUpdateLadderStatsWide(MediusUpdateLadderStatsWideRequest *MyUpdateLadderStatsRequest, MediusTypeUpdateLadderStatsCallback MyUpdateLadderStatsCallback,void *pUserData)
{
    MyUpdateLadderStatsRequest->MessageID[0x14] = 0;
    if (GlobalInitFlag != 1) return MediusErrorNotInitialized;
    if (!(ghMyConnection != 0)) return MediusErrorNotConnected;
    gMediusFunctionPointers[65] = MyUpdateLadderStatsCallback;
    gUserArguments[65] = pUserData;
    if (MediusSendMessage(4, 0xb, 0x1ac, MyUpdateLadderStatsRequest) != 0) return MediusErrorSendingMessage;
    return MediusErrorNone;
}

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/MediusClientLibrary/src/MediusClient", func_01ED81F0);

MediusErrorCode MEDIUS_CLIENT_SECTION(MediusGetLadderStatsWide) MediusGetLadderStatsWide(MediusGetLadderStatsWideRequest *MyGetLadderStatsRequest, MediusTypeGetLadderStatsWideCallback MyGetLadderStatsCallback,void *pUserData)
{
    MyGetLadderStatsRequest->MessageID[0x14] = 0;
    if (GlobalInitFlag != 1) return MediusErrorNotInitialized;
    if (!(ghMyConnection != 0)) return MediusErrorNotConnected;
    gMediusFunctionPointers[66] = MyGetLadderStatsCallback;
    gUserArguments[66] = pUserData;
    if (MediusSendMessage(4, 0xd, 0x20, MyGetLadderStatsRequest) != 0) return MediusErrorSendingMessage;
    return MediusErrorNone;
}

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/MediusClientLibrary/src/MediusClient", func_01ED8270);

MediusErrorCode MEDIUS_CLIENT_SECTION(MediusSetLobbyWorldFilter) MediusSetLobbyWorldFilter(MediusSetLobbyWorldFilterRequest *req, MediusTypeSetLobbyWorldFilterCallback callback, void *pUserData)
{
    int level;
    int type;

    req->MessageID[0x14] = 0;
    if (GlobalInitFlag != 1) return MediusErrorNotInitialized;
    if (!(ghMyConnection != 0)) return MediusErrorNotConnected;
    GlobalLobbyFilterFlag = 0;
    gMediusFunctionPointers[68] = callback;
    level = req->FilterMaskLevel;
    type = req->LobbyFilterType;
    MyFilterMaskInfo.Info.FilterMaskLevel = level;
    MyFilterMaskInfo.Info.LobbyFilterType = type;
    gUserArguments[68] = pUserData;
    MyFilterMaskInfo.Info.FilterMask1 = req->FilterMask1;
    MyFilterMaskInfo.Info.FilterMask2 = req->FilterMask2;
    MyFilterMaskInfo.Info.FilterMask3 = req->FilterMask3;
    MyFilterMaskInfo.Info.FilterMask4 = req->FilterMask4;
    if (MediusSendMessage(4, 0x12, 0x30, req) != 0) return MediusErrorSendingMessage;
    return MediusErrorNone;
}

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/MediusClientLibrary/src/MediusClient", func_01ED8330);

void MEDIUS_CLIENT_SECTION(vLocalSetLobbyWorldFilter) vLocalSetLobbyWorldFilter(void)
{
    MediusSetLobbyWorldFilterRequest req;

    if (MyFilterMaskInfo.Info.FilterMaskLevel != 0) {
        memset(&req, 0, sizeof(req));
        MediusCreateMessageID(CurrentSessionKey, 0x8E, &req);
        req.FilterMaskLevel = MyFilterMaskInfo.Info.FilterMaskLevel;
        req.FilterMask1 = MyFilterMaskInfo.Info.FilterMask1;
        req.FilterMask2 = MyFilterMaskInfo.Info.FilterMask2;
        req.FilterMask3 = MyFilterMaskInfo.Info.FilterMask3;
        req.FilterMask4 = MyFilterMaskInfo.Info.FilterMask4;
        req.LobbyFilterType = MyFilterMaskInfo.Info.LobbyFilterType;
        MyFilterMaskInfo.bFilterSent = 1;
        MediusSetLobbyWorldFilter(&req, gMediusFunctionPointers[68], gUserArguments[68]);
    }
}

MediusErrorCode MEDIUS_CLIENT_SECTION(MediusToken) MediusToken(MediusTokenRequest *MyTokenRequest,MediusTypeTokenCallback MyTokenCallback, void *pUserData)
{
    MyTokenRequest->MessageID[0x14] = 0;
    if (GlobalInitFlag != 1) return MediusErrorNotInitialized;
    if (!(ghMyConnection != 0)) return MediusErrorNotConnected;
    gMediusFunctionPointers[121] = MyTokenCallback;
    gUserArguments[121] = pUserData;
    if (MediusSendMessage(4, 0x28, 0x34, MyTokenRequest) != 0) return MediusErrorSendingMessage;
    return MediusErrorNone;
}

MediusErrorCode MEDIUS_CLIENT_SECTION(MediusSetAutoChatHistory) MediusSetAutoChatHistory(MediusSetAutoChatHistoryRequest *MySetAutoChatHistoryRequest, MediusTypeSetAutoChatHistoryCallback MySetAutoChatHistoryCallback,void *pUserData)
{
    MySetAutoChatHistoryRequest->MessageID[0x14] = 0;
    if (GlobalInitFlag != 1) return MediusErrorNotInitialized;
    if (!(ghMyConnection != 0)) return MediusErrorNotConnected;
    gMediusFunctionPointers[123] = MySetAutoChatHistoryCallback;
    gUserArguments[123] = pUserData;
    if (MediusSendMessage(4, 0x2d, 0x1c, MySetAutoChatHistoryRequest) != 0) return MediusErrorSendingMessage;
    return MediusErrorNone;
}
