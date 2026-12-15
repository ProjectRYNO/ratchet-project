#include "common.h"

#define MEDIUS_COMM_SECTION(name) __attribute__((section(".medius_comm_" #name)))

// Retained assembly and compiled functions keep their original retail slots.
#if !defined(M2CTX) && !defined(PERMUTER) && !defined(ALLOW_NONMATCHING)
#undef INCLUDE_ASM
#define INCLUDE_ASM(FOLDER, NAME) \
    __asm__(".section .medius_comm_" #NAME ",\"ax\",@progbits\n" \
            ".set noat\n.set noreorder\n" \
            ".include \"" FOLDER "/" #NAME ".s\"\n" \
            ".set reorder\n.set at\n.text\n")
#endif

typedef unsigned int RT_U4BYTE;
typedef unsigned short RT_U2BYTE;
typedef unsigned char RT_U1BYTE;
typedef int RT_4BYTE;
typedef RT_U4BYTE RT_BOOL;
typedef int RT_RESULT;
typedef float RT_4BYTE_FP;

#define RT_INVALID_PARAM 2
#define RT_NOT_INITIALIZED 5
#define RT_COMM_INVALID_CHANNEL_TYPE 50005
#define RT_COMM_LOOKUP_TIMEOUT 50008
#define RT_COMM_LOOKUP_ERROR 50009
#define RT_COMM_LOOKUP_PACKET_ERROR 50010
#define RT_COMM_LOOKUP_SERVER_ERROR 50011
#define RT_COMM_LOOKUP_NAME_ERROR 50012
#define RT_COMM_CHANNEL_TCP_CONNECT 0
#define MAX_RT_COMM_CHANNEL_TYPE 4

typedef struct {
    /* 0x0 */ RT_U4BYTE Addr[2];
} RT_LINKADDRESS;

typedef struct {
    /* 0x0 */ int Type;
    /* 0x4 */ RT_4BYTE MaxMsgLen;
    /* 0x8 */ RT_BOOL bNonBlockingConnect;
} RT_COMM_CHANNEL_INFO;

typedef struct {
    /* 0x0 */ RT_COMM_CHANNEL_INFO Info;
    /* 0xc */ RT_BOOL bSyncronousReceive;
} RT_COMM_CHANNEL_OPTIONS;

typedef struct {
    /* 0x00 */ RT_BOOL bValid;
    /* 0x04 */ RT_BOOL bInUse;
    /* 0x08 */ int InterfaceID;
    /* 0x0c */ RT_COMM_CHANNEL_OPTIONS Options;
    /* 0x1c */ int Port;
    /* 0x20 */ RT_BOOL bConnected;
} RT_COMM_CHANNEL_DATA;

typedef RT_COMM_CHANNEL_DATA *RT_COMM_CHANNEL_ID;

typedef struct { // 0x6c
    /* 0x00 */ RT_RESULT (*Startup)(void);
    /* 0x04 */ void (*Shutdown)(void);
    /* 0x08 */ RT_RESULT (*Create)(int *, RT_LINKADDRESS, int *, RT_COMM_CHANNEL_OPTIONS *, RT_BOOL *);
    /* 0x0c */ void (*Destroy)(int);
    /* 0x10 */ RT_RESULT (*Send)(int, void *, RT_U4BYTE, RT_U4BYTE *);
    /* 0x14 */ RT_RESULT (*SendTo)(int, RT_LINKADDRESS, int, void *, RT_U4BYTE, RT_U4BYTE *);
    /* 0x18 */ RT_RESULT (*VSend)();
    /* 0x1c */ RT_RESULT (*VSendTo)(int, RT_LINKADDRESS, int, void *, RT_U4BYTE *);
    /* 0x20 */ RT_RESULT (*SendEcho)(int, RT_BOOL *, RT_LINKADDRESS, RT_U4BYTE);
    /* 0x24 */ RT_RESULT (*Receive)(int, void *, RT_U4BYTE, RT_U4BYTE *);
    /* 0x28 */ RT_RESULT (*ReceiveFrom)(int, RT_LINKADDRESS *, int *, void *, RT_U4BYTE, RT_U4BYTE *);
    /* 0x2c */ RT_RESULT (*ReceiveEcho)(int, RT_BOOL *, RT_LINKADDRESS *, RT_U4BYTE *);
    /* 0x30 */ RT_RESULT (*GetAvailBytesToRead)();
    /* 0x34 */ RT_RESULT (*GetLocalIP)(RT_LINKADDRESS *);
    /* 0x38 */ RT_RESULT (*GetBroadcastIP)(RT_LINKADDRESS *);
    /* 0x3c */ RT_RESULT (*GetHostByName)();
    /* 0x40 */ void *pad40;
    /* 0x44 */ RT_RESULT (*DisplayState)();
    /* 0x48 */ RT_RESULT (*IsConnected)(int, RT_BOOL *);
    /* 0x4c */ RT_RESULT (*Update)(void);
    /* 0x50 */ void (*LinkAddressSetNull)(RT_LINKADDRESS *);
    /* 0x54 */ RT_BOOL (*LinkAddressIsNull)(RT_LINKADDRESS);
    /* 0x58 */ RT_BOOL (*LinkAddressIsEqual)(RT_LINKADDRESS, RT_LINKADDRESS);
    /* 0x5c */ char *(*LinkAddressToStr)(char *, RT_LINKADDRESS);
    /* 0x60 */ RT_RESULT (*LinkAddressToExt)(void *, RT_LINKADDRESS);
    /* 0x64 */ RT_RESULT (*LinkAddressToInt)();
    /* 0x68 */ RT_RESULT (*GetDnsServers)();
} RT_COMM_PLATFORM_INTERFACE;

typedef struct { // 0x8
    /* 0x0 */ RT_U4BYTE Secs;
    /* 0x4 */ RT_U4BYTE USecs;
} RT_TIME_STAMP;

typedef struct { // 0xc
    /* 0x0 */ RT_U4BYTE RunningTotal;
    /* 0x4 */ RT_4BYTE_FP AvgRate;
    /* 0x8 */ RT_4BYTE_FP MaxAvgRate;
} RT_COMM_METRIC;

typedef struct { // 0x38
    /* 0x00 */ RT_TIME_STAMP StartTime;
    /* 0x08 */ RT_COMM_METRIC Sends;
    /* 0x14 */ RT_COMM_METRIC SendBytes;
    /* 0x20 */ RT_COMM_METRIC Recvs;
    /* 0x2c */ RT_COMM_METRIC RecvBytes;
} RT_COMM_METRIC_DATA;

typedef void (*RT_COMM_LOOKUP_CB)();

typedef struct { // 0x224
    /* 0x000 */ RT_COMM_CHANNEL_ID cid;
    /* 0x004 */ RT_TIME_STAMP ts;
    /* 0x00c */ RT_LINKADDRESS serverIP;
    /* 0x014 */ RT_U1BYTE query_pkt[512];
    /* 0x214 */ RT_U4BYTE query_pkt_len;
    /* 0x218 */ RT_U2BYTE query_id;
    /* 0x21c */ RT_U4BYTE nsends;
    /* 0x220 */ RT_COMM_LOOKUP_CB pfLookupCB;
} RT_COMM_LOOKUP_DATA;

typedef struct { // 0x88
    /* 0x00 */ RT_LINKADDRESS IPAddrs[16];
    /* 0x80 */ RT_U4BYTE nAddrs;
    /* 0x84 */ RT_RESULT ErrorCode;
} RT_COMM_LOOKUP_RESPONSE;

typedef struct { // 0x10c
    /* 0x000 */ char szHostName[256];
    /* 0x100 */ RT_LINKADDRESS NSServerIP;
    /* 0x108 */ RT_COMM_LOOKUP_CB pfCommLookupCB;
} RT_COMM_LOOKUP_PARAMS;

typedef void (*RT_COMM_ECHO_CALLBACK)(RT_LINKADDRESS SourceIP, RT_U4BYTE SeqNum);

typedef struct { // 0xc
    /* 0x0 */ RT_BOOL bInitialized;
    /* 0x4 */ RT_COMM_CHANNEL_ID CommID;
    /* 0x8 */ RT_COMM_ECHO_CALLBACK pfEchoCallbackFunction;
} RT_COMM_CLIENT_ECHO_INFO;

extern RT_COMM_PLATFORM_INTERFACE *gCommPlatformInterfacePtr;
// rt_comm global metrics block copied out by rt_comm_get_metrics (0x001B2148).
extern RT_COMM_METRIC_DATA mediusCommMetrics;
// Copy of the metrics start time taken by rt_comm_metric_init (0x001B2180).
extern RT_TIME_STAMP mediusCommMetricsResetTime;
// Pending non-blocking DNS lookup (0x001B2188).
extern RT_COMM_LOOKUP_DATA mediusCommLookupData;
// Response passed to the lookup callback when a query times out (0x001B1E38).
extern RT_COMM_LOOKUP_RESPONSE mediusCommLookupTimeoutResponse;
// DNS response receive buffer (0x001B1EC0).
extern RT_U1BYTE mediusCommLookupRecvBuffer[512];
// Response passed to the lookup callback when an answer arrives (0x001B20C0).
extern RT_COMM_LOOKUP_RESPONSE mediusCommLookupResponse;
// Next DNS query ID (0x00167F90).
extern RT_U2BYTE mediusCommLookupQueryId;
// Echo channel state (0x001B23B0).
extern RT_COMM_CLIENT_ECHO_INFO mediusCommEchoInfo;
// rt_comm_startup reference count (0x00167F8C).
extern int mediusCommStartupCount;
RT_RESULT rt_comm_generate_lookup_query(RT_COMM_LOOKUP_DATA *pLookup, RT_COMM_LOOKUP_PARAMS *pParams);
RT_RESULT rt_comm_create(RT_COMM_CHANNEL_ID *pCID, RT_LINKADDRESS LocalAddr, int Port, RT_COMM_CHANNEL_OPTIONS *pOptions);
RT_RESULT rt_comm_send_to(RT_COMM_CHANNEL_ID CID, RT_LINKADDRESS DestAddr, int DestPort, void *pData, RT_U4BYTE nBytes, RT_U4BYTE *pnBytesSent);
int rt_isdigit(int c);

void *memset(void *, int, unsigned int);
void *memcpy(void *, const void *, unsigned int);
RT_RESULT rt_memory_free(void *ppMemory);
RT_RESULT rt_memory_allocate_init_zero(void *ppMemory, unsigned int size);
RT_RESULT rt_time_start(RT_TIME_STAMP *pStart);
RT_RESULT rt_time_elapsed_msecs(RT_TIME_STAMP *pStart, RT_U4BYTE *pMsecs);
RT_BOOL rt_comm_is_valid_channel(RT_COMM_CHANNEL_ID CID);
void rt_comm_release_channel_id(RT_COMM_CHANNEL_ID CID);
void rt_comm_metric_init(void);
int rt_msg_set_ubyte(unsigned char *buffer, unsigned char value);
int rt_msg_get_ubyte(unsigned char *buffer, unsigned char *value);
int rt_msg_set_u2byte_be(unsigned char *buffer, unsigned short value);
int rt_msg_get_u2byte_be(unsigned char *buffer, unsigned short *value);
RT_RESULT rt_comm_process_response_header(RT_COMM_LOOKUP_DATA *pLookup, RT_U1BYTE *pMsg, RT_U4BYTE nMsgLen, RT_U4BYTE *pOffset, RT_U4BYTE *pnAnswers);
RT_RESULT rt_comm_process_rr(RT_COMM_LOOKUP_DATA *pLookup, RT_U1BYTE *pMsg, RT_U4BYTE nMsgLen, RT_U4BYTE *pOffset, RT_LINKADDRESS *pAddr, RT_U4BYTE *pnAddrs);
RT_RESULT rt_comm_receive_from(RT_COMM_CHANNEL_ID CID, RT_LINKADDRESS *pSourceAddr, int *pSourcePort, void *pBuffer, RT_U4BYTE nBufferSize, RT_U4BYTE *pnBytesRead);
RT_RESULT rt_comm_skip_query_section(RT_COMM_LOOKUP_DATA *pLookup, RT_U1BYTE *pMsg, RT_U4BYTE nMsgLen, RT_U4BYTE *pOffset);
void rt_comm_metric_add_data(RT_U4BYTE nSendBytes, RT_U4BYTE nRecvBytes, RT_U4BYTE nOverhead);
void rt_comm_set_default_options(RT_COMM_CHANNEL_OPTIONS *pOptions);
RT_COMM_CHANNEL_ID rt_comm_get_new_channel_id(void);
RT_RESULT rt_comm_is_connected(RT_COMM_CHANNEL_ID CID, RT_BOOL *pbConnected);
RT_RESULT rt_time_elapsed(RT_TIME_STAMP *pStart, RT_U4BYTE *pMsecs);
void rt_comm_metric_update(void);
void rt_comm_destroy(RT_COMM_CHANNEL_ID CID);
RT_RESULT rt_comm_send_echo(RT_COMM_CHANNEL_ID CID, RT_BOOL *pbSentEcho, RT_LINKADDRESS TargetIP, RT_U4BYTE SeqNum);
RT_RESULT rt_comm_receive_echo(RT_COMM_CHANNEL_ID CID, RT_BOOL *pbReceived, RT_LINKADDRESS *pSourceIP, RT_U4BYTE *pSeqNum);
RT_RESULT rt_comm_resend_lookup_query(RT_COMM_LOOKUP_DATA *pLookup);
RT_RESULT rt_comm_check_for_query_response(RT_COMM_LOOKUP_DATA *pLookup);
RT_RESULT rt_comm_echo_update(void);
RT_RESULT rt_comm_echo_shutdown(void);
void rt_comm_metric_update_single(RT_COMM_METRIC *pMetric, RT_U4BYTE nMsecs);


RT_RESULT MEDIUS_COMM_SECTION(rt_comm_startup) rt_comm_startup(void)
{
    RT_RESULT result;

    if (!gCommPlatformInterfacePtr) {
        return RT_NOT_INITIALIZED;
    }
    if (mediusCommStartupCount == 0) {
        result = gCommPlatformInterfacePtr->Startup();
        if (result) {
            return result;
        }
        rt_comm_metric_init();
        memset(&mediusCommLookupData, 0, sizeof(mediusCommLookupData));
        memset(&mediusCommEchoInfo, 0, sizeof(mediusCommEchoInfo));
    }
    mediusCommStartupCount++;
    return 0;
}

void MEDIUS_COMM_SECTION(rt_comm_shutdown) rt_comm_shutdown(void)
{
    if (mediusCommStartupCount > 0) {
        rt_comm_echo_shutdown();
        mediusCommStartupCount--;
        if (mediusCommStartupCount == 0) {
            gCommPlatformInterfacePtr->Shutdown();
            rt_comm_metric_init();
            memset(&mediusCommLookupData, 0, sizeof(mediusCommLookupData));
            memset(&mediusCommEchoInfo, 0, sizeof(mediusCommEchoInfo));
        }
    }
}

RT_RESULT MEDIUS_COMM_SECTION(rt_comm_update) rt_comm_update(void)
{
    RT_RESULT result;

    if (mediusCommStartupCount) {
        result = rt_comm_resend_lookup_query(&mediusCommLookupData);
        if (result) {
            return result;
        }
        result = gCommPlatformInterfacePtr->Update();
        if (result) {
            return result;
        }
        result = rt_comm_check_for_query_response(&mediusCommLookupData);
        if (result) {
            return result;
        }
        if (mediusCommEchoInfo.bInitialized) {
            result = rt_comm_echo_update();
            if (result) {
                return result;
            }
        }
    }
    return 0;
}

void MEDIUS_COMM_SECTION(rt_comm_set_default_options) rt_comm_set_default_options(RT_COMM_CHANNEL_OPTIONS *pOptions)
{
    memset(pOptions, 0, 0x10);
    pOptions->Info.Type = 0;
}

RT_RESULT MEDIUS_COMM_SECTION(rt_comm_create) rt_comm_create(RT_COMM_CHANNEL_ID *pCID, RT_LINKADDRESS LocalAddr, int Port, RT_COMM_CHANNEL_OPTIONS *pOptions)
{
    RT_COMM_CHANNEL_ID CID;
    RT_RESULT result;

    *pCID = 0;
    CID = rt_comm_get_new_channel_id();
    if (!CID) {
        return 3;
    }
    if (pOptions) {
        CID->Options = *pOptions;
    } else {
        rt_comm_set_default_options(&CID->Options);
    }
    CID->Port = Port;
    result = gCommPlatformInterfacePtr->Create(&CID->InterfaceID, LocalAddr, &CID->Port, &CID->Options, &CID->bConnected);
    if (result) {
        rt_comm_release_channel_id(CID);
        return result;
    }
    *pCID = CID;
    CID->bInUse = 1;
    return 0;
}

void MEDIUS_COMM_SECTION(rt_comm_destroy) rt_comm_destroy(RT_COMM_CHANNEL_ID CID)
{
    if (rt_comm_is_valid_channel(CID)) {
        gCommPlatformInterfacePtr->Destroy(CID->InterfaceID);
        CID->bInUse = 0;
        CID->bValid = 0;
        rt_comm_release_channel_id(CID);
    }
}

RT_RESULT MEDIUS_COMM_SECTION(rt_comm_send) rt_comm_send(RT_COMM_CHANNEL_ID CID, void *pData, RT_U4BYTE nBytes, RT_U4BYTE *pnBytesSent)
{
    RT_RESULT result;
    RT_BOOL bConnected;

    *pnBytesSent = 0;
    if (!rt_comm_is_valid_channel(CID)) {
        return RT_INVALID_PARAM;
    }
    if (CID->Options.Info.Type != 0 && CID->Options.Info.Type != 2) {
        return RT_COMM_INVALID_CHANNEL_TYPE;
    }
    if (!CID->bConnected && CID->Options.Info.Type == 0) {
        bConnected = 0;
        result = rt_comm_is_connected(CID, &bConnected);
        if (result) {
            return result;
        }
        if (!bConnected) {
            *pnBytesSent = 0;
            return 0;
        }
        CID->bConnected = 1;
    }
    result = gCommPlatformInterfacePtr->Send(CID->InterfaceID, pData, nBytes, pnBytesSent);
    if (result) {
        return result;
    }
    rt_comm_metric_add_data(*pnBytesSent, 0, 40);
    return 0;
}

RT_RESULT MEDIUS_COMM_SECTION(rt_comm_send_to) rt_comm_send_to(RT_COMM_CHANNEL_ID CID, RT_LINKADDRESS DestAddr, int DestPort, void *pData, RT_U4BYTE nBytes, RT_U4BYTE *pnBytesSent)
{
    RT_RESULT result;

    if (gCommPlatformInterfacePtr->LinkAddressIsNull(DestAddr)) {
        return RT_INVALID_PARAM;
    }
    *pnBytesSent = 0;
    if (!pData) {
        return RT_INVALID_PARAM;
    }
    if (!rt_comm_is_valid_channel(CID)) {
        return RT_INVALID_PARAM;
    }
    if (CID->Options.Info.Type != 1) {
        return RT_COMM_INVALID_CHANNEL_TYPE;
    }
    result = gCommPlatformInterfacePtr->SendTo(CID->InterfaceID, DestAddr, DestPort, pData, nBytes, pnBytesSent);
    if (result) {
        return result;
    }
    rt_comm_metric_add_data(*pnBytesSent, 0, 28);
    return 0;
}

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/rt_comm/src/rt_comm", func_01EA7918);

RT_RESULT MEDIUS_COMM_SECTION(rt_comm_vsend_to) rt_comm_vsend_to(RT_COMM_CHANNEL_ID CID, RT_LINKADDRESS DestAddr, int DestPort, void *pVector, RT_U4BYTE *pnBytesSent)
{
    RT_RESULT result;

    if (gCommPlatformInterfacePtr->LinkAddressIsNull(DestAddr)) {
        return RT_INVALID_PARAM;
    }
    *pnBytesSent = 0;
    if (!pVector) {
        return RT_INVALID_PARAM;
    }
    if (!rt_comm_is_valid_channel(CID)) {
        return RT_INVALID_PARAM;
    }
    if (CID->Options.Info.Type != 1) {
        return RT_COMM_INVALID_CHANNEL_TYPE;
    }
    result = gCommPlatformInterfacePtr->VSendTo(CID->InterfaceID, DestAddr, DestPort, pVector, pnBytesSent);
    if (result) {
        return result;
    }
    rt_comm_metric_add_data(*pnBytesSent, 0, 28);
    return 0;
}

RT_RESULT MEDIUS_COMM_SECTION(rt_comm_send_echo) rt_comm_send_echo(RT_COMM_CHANNEL_ID CID, RT_BOOL *pbSentEcho, RT_LINKADDRESS TargetIP, RT_U4BYTE SeqNum)
{
    RT_RESULT result;

    if (!pbSentEcho) {
        return RT_INVALID_PARAM;
    }
    *pbSentEcho = 0;
    if (gCommPlatformInterfacePtr->LinkAddressIsNull(TargetIP) || !rt_comm_is_valid_channel(CID)) {
        return RT_INVALID_PARAM;
    }
    if (CID->Options.Info.Type != 3) {
        return RT_COMM_INVALID_CHANNEL_TYPE;
    }
    result = gCommPlatformInterfacePtr->SendEcho(CID->InterfaceID, pbSentEcho, TargetIP, SeqNum);
    if (result) {
        return result;
    }
    rt_comm_metric_add_data(28, 0, 0);
    return 0;
}

RT_RESULT MEDIUS_COMM_SECTION(rt_comm_receive) rt_comm_receive(RT_COMM_CHANNEL_ID CID, void *pBuffer, RT_U4BYTE nBufferSize, RT_U4BYTE *pnBytesRead)
{
    RT_RESULT result;
    RT_BOOL bConnected;

    *pnBytesRead = 0;
    if (!pBuffer) {
        return RT_INVALID_PARAM;
    }
    if (!rt_comm_is_valid_channel(CID)) {
        return RT_INVALID_PARAM;
    }
    if (CID->Options.Info.Type != 0 && CID->Options.Info.Type != 2) {
        return RT_COMM_INVALID_CHANNEL_TYPE;
    }
    if (!CID->bConnected && CID->Options.Info.Type == 0) {
        bConnected = 0;
        result = rt_comm_is_connected(CID, &bConnected);
        if (result) {
            return result;
        }
        if (!bConnected) {
            *pnBytesRead = 0;
            return 0;
        }
        CID->bConnected = 1;
    }
    result = gCommPlatformInterfacePtr->Receive(CID->InterfaceID, pBuffer, nBufferSize, pnBytesRead);
    if (result) {
        return result;
    }
    rt_comm_metric_add_data(0, *pnBytesRead, 40);
    return 0;
}

RT_RESULT MEDIUS_COMM_SECTION(rt_comm_receive_from) rt_comm_receive_from(RT_COMM_CHANNEL_ID CID, RT_LINKADDRESS *pSourceAddr, int *pSourcePort, void *pBuffer, RT_U4BYTE nBufferSize, RT_U4BYTE *pnBytesRead)
{
    RT_RESULT result;

    if (!pnBytesRead) {
        return RT_INVALID_PARAM;
    }
    *pnBytesRead = 0;
    if (!pBuffer) {
        return RT_INVALID_PARAM;
    }
    if (!rt_comm_is_valid_channel(CID)) {
        return RT_INVALID_PARAM;
    }
    if (CID->Options.Info.Type != 1) {
        return RT_COMM_INVALID_CHANNEL_TYPE;
    }
    result = gCommPlatformInterfacePtr->ReceiveFrom(CID->InterfaceID, pSourceAddr, pSourcePort, pBuffer, nBufferSize, pnBytesRead);
    if (result) {
        return result;
    }
    rt_comm_metric_add_data(0, *pnBytesRead, 28);
    return 0;
}

RT_RESULT MEDIUS_COMM_SECTION(rt_comm_receive_echo) rt_comm_receive_echo(RT_COMM_CHANNEL_ID CID, RT_BOOL *pbReceived, RT_LINKADDRESS *pSourceIP, RT_U4BYTE *pSeqNum)
{
    RT_RESULT result;

    *pbReceived = 0;
    if (!rt_comm_is_valid_channel(CID)) {
        return RT_INVALID_PARAM;
    }
    if (CID->Options.Info.Type != 3) {
        return RT_COMM_INVALID_CHANNEL_TYPE;
    }
    result = gCommPlatformInterfacePtr->ReceiveEcho(CID->InterfaceID, pbReceived, pSourceIP, pSeqNum);
    if (result) {
        return result;
    }
    if (*pbReceived) {
        rt_comm_metric_add_data(0, 28, 0);
    }
    return 0;
}

RT_RESULT MEDIUS_COMM_SECTION(rt_comm_get_local_ip) rt_comm_get_local_ip(RT_LINKADDRESS *pLinkAddr)
{
    return gCommPlatformInterfacePtr->GetLocalIP(pLinkAddr);
}

RT_RESULT MEDIUS_COMM_SECTION(rt_comm_get_broadcast_ip) rt_comm_get_broadcast_ip(RT_LINKADDRESS *pLinkAddr)
{
    return gCommPlatformInterfacePtr->GetBroadcastIP(pLinkAddr);
}

RT_RESULT MEDIUS_COMM_SECTION(rt_comm_get_host_by_name) rt_comm_get_host_by_name(char *pName, RT_LINKADDRESS *pLinkAddr)
{
    return gCommPlatformInterfacePtr->GetHostByName(pName, pLinkAddr);
}

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/rt_comm/src/rt_comm", func_01EA7DC0);

RT_RESULT MEDIUS_COMM_SECTION(rt_comm_display_state) rt_comm_display_state(void)
{
    return gCommPlatformInterfacePtr->DisplayState();
}

void MEDIUS_COMM_SECTION(rt_comm_get_metrics) rt_comm_get_metrics(RT_COMM_METRIC_DATA *pMetrics)
{
    rt_comm_metric_update();
    memcpy(pMetrics, &mediusCommMetrics, 0x38);
}

RT_RESULT MEDIUS_COMM_SECTION(rt_comm_get_interface_data) rt_comm_get_interface_data(RT_COMM_CHANNEL_ID CID, void **ppData)
{
    *ppData = 0;
    if (!rt_comm_is_valid_channel(CID)) {
        return RT_INVALID_PARAM;
    }
    *ppData = &CID->InterfaceID;
    return 0;
}

RT_RESULT MEDIUS_COMM_SECTION(rt_comm_get_local_port) rt_comm_get_local_port(RT_COMM_CHANNEL_ID CID, int *pPort)
{
    *pPort = 0;
    if (!rt_comm_is_valid_channel(CID)) {
        return RT_INVALID_PARAM;
    }
    *pPort = CID->Port;
    return 0;
}

RT_RESULT MEDIUS_COMM_SECTION(rt_comm_is_connected) rt_comm_is_connected(RT_COMM_CHANNEL_ID CID, RT_BOOL *pbConnected)
{
    RT_RESULT result;

    if (!rt_comm_is_valid_channel(CID)) {
        return RT_INVALID_PARAM;
    }
    if (CID->Options.Info.Type != RT_COMM_CHANNEL_TCP_CONNECT) {
        return RT_COMM_INVALID_CHANNEL_TYPE;
    }
    if (!CID->bConnected) {
        result = gCommPlatformInterfacePtr->IsConnected(CID->InterfaceID, &CID->bConnected);
        if (result) {
            return result;
        }
    }
    *pbConnected = CID->bConnected;
    return 0;
}

RT_RESULT MEDIUS_COMM_SECTION(rt_comm_get_host_by_name_nb) rt_comm_get_host_by_name_nb(RT_COMM_LOOKUP_PARAMS *pParams)
{
    RT_COMM_CHANNEL_OPTIONS options;
    RT_LINKADDRESS localAddr;
    RT_U4BYTE nSent;
    RT_RESULT result;
    RT_COMM_LOOKUP_DATA *pLookup;

    nSent = 0;
    if (!pParams) {
        return RT_INVALID_PARAM;
    }
    if (!pParams->pfCommLookupCB) {
        return RT_INVALID_PARAM;
    }
    if (!pParams->szHostName[0]) {
        return RT_INVALID_PARAM;
    }
    if (gCommPlatformInterfacePtr->LinkAddressIsNull(pParams->NSServerIP)) {
        return RT_INVALID_PARAM;
    }
    pLookup = &mediusCommLookupData;
    if (pLookup->pfLookupCB) {
        result = RT_COMM_LOOKUP_TIMEOUT - 1;
        goto ret;
    }
    pLookup->pfLookupCB = pParams->pfCommLookupCB;
    if (rt_isdigit(pParams->szHostName[0]) || gCommPlatformInterfacePtr->LinkAddressIsNull(pParams->NSServerIP)) {
        memset(pLookup, 0, sizeof(*pLookup));
        return RT_INVALID_PARAM;
    }
    pLookup->serverIP = pParams->NSServerIP;
    memset(&options, 0, 0x10);
    options.Info.Type = 1;
    options.Info.MaxMsgLen = 0x200;
    gCommPlatformInterfacePtr->LinkAddressSetNull(&localAddr);
    result = rt_comm_create(&pLookup->cid, localAddr, 0, &options);
    if (result) {
        memset(pLookup, 0, sizeof(*pLookup));
        return result;
    }
    rt_comm_generate_lookup_query(pLookup, pParams);
    result = rt_comm_send_to(pLookup->cid, pLookup->serverIP, 0x35, pLookup->query_pkt, pLookup->query_pkt_len, &nSent);
    if (result) {
        rt_comm_destroy(pLookup->cid);
        memset(pLookup, 0, sizeof(*pLookup));
        return result;
    }
    rt_time_start(&pLookup->ts);
    pLookup->nsends = 0;
    return 0;
ret:
    return result;
}

RT_RESULT MEDIUS_COMM_SECTION(rt_comm_generate_lookup_query) rt_comm_generate_lookup_query(RT_COMM_LOOKUP_DATA *pLookup, RT_COMM_LOOKUP_PARAMS *pParams)
{
    RT_U1BYTE *pPacket = pLookup->query_pkt;
    char *pName = pParams->szHostName;
    RT_U4BYTE nOffset = 13;
    RT_U4BYTE nLabelPos = 12;
    RT_U4BYTE nLabelLen = 0;
    RT_U2BYTE i;

    pLookup->query_id = mediusCommLookupQueryId++;
    rt_msg_set_u2byte_be(pPacket, pLookup->query_id);
    rt_msg_set_u2byte_be(pPacket + 2, 0x100);
    rt_msg_set_u2byte_be(pPacket + 4, 1);
    rt_msg_set_u2byte_be(pPacket + 6, 0);
    rt_msg_set_u2byte_be(pPacket + 8, 0);
    rt_msg_set_u2byte_be(pPacket + 10, 0);
    i = 1;
    do {
        if (*pName == '.') {
            rt_msg_set_ubyte(pPacket + nLabelPos, nLabelLen);
            nLabelPos = nOffset;
            nLabelLen = 0;
            nOffset++;
        } else if (*pName == 0) {
            rt_msg_set_ubyte(pPacket + nLabelPos, nLabelLen);
            rt_msg_set_ubyte(pPacket + nOffset, 0);
            nOffset++;
            break;
        } else {
            rt_msg_set_ubyte(pPacket + nOffset, *pName);
            nLabelLen++;
            nOffset++;
        }
        i++;
        pName++;
    } while (i < 256);
    rt_msg_set_u2byte_be(pPacket + nOffset, 1);
    nOffset += 2;
    rt_msg_set_u2byte_be(pPacket + nOffset, 1);
    nOffset += 2;
    pLookup->query_pkt_len = nOffset;
    return 0;
}

RT_RESULT MEDIUS_COMM_SECTION(rt_comm_resend_lookup_query) rt_comm_resend_lookup_query(RT_COMM_LOOKUP_DATA *pLookup)
{
    RT_U4BYTE nElapsed;
    RT_U4BYTE nBytesSent = 0;

    if (pLookup->pfLookupCB) {
        rt_time_elapsed(&pLookup->ts, &nElapsed);
        if (nElapsed > 500) {
            rt_comm_send_to(pLookup->cid, pLookup->serverIP, 53, pLookup->query_pkt, pLookup->query_pkt_len, &nBytesSent);
            rt_time_start(&pLookup->ts);
            pLookup->nsends++;
        }
        if (pLookup->nsends == 60) {
            memset(&mediusCommLookupTimeoutResponse, 0, sizeof(mediusCommLookupTimeoutResponse));
            mediusCommLookupTimeoutResponse.ErrorCode = RT_COMM_LOOKUP_TIMEOUT;
            pLookup->pfLookupCB(&mediusCommLookupTimeoutResponse);
            rt_comm_destroy(pLookup->cid);
            memset(pLookup, 0, sizeof(*pLookup));
        }
    }
    return 0;
}

RT_RESULT MEDIUS_COMM_SECTION(rt_comm_check_for_query_response) rt_comm_check_for_query_response(RT_COMM_LOOKUP_DATA *pLookup)
{
    RT_LINKADDRESS SourceAddr;
    int SourcePort;
    RT_U4BYTE nBytesRead = 0;
    RT_U4BYTE nOffset = 0;
    RT_U4BYTE nAnswers = 0;
    RT_U4BYTE i;
    RT_RESULT result;

    if (pLookup->pfLookupCB) {
        gCommPlatformInterfacePtr->LinkAddressSetNull(&SourceAddr);
        SourcePort = 0;
        rt_comm_receive_from(pLookup->cid, &SourceAddr, &SourcePort, mediusCommLookupRecvBuffer, 512, &nBytesRead);
        if (nBytesRead) {
            memset(&mediusCommLookupResponse, 0, sizeof(mediusCommLookupResponse));
            if (!gCommPlatformInterfacePtr->LinkAddressIsEqual(SourceAddr, pLookup->serverIP)) {
                return 0;
            }
            if (SourcePort != 53) {
                return 0;
            }
            if (nBytesRead < 12) {
                return 0;
            }
            result = rt_comm_process_response_header(pLookup, mediusCommLookupRecvBuffer, nBytesRead, &nOffset, &nAnswers);
            if (result) {
                mediusCommLookupResponse.ErrorCode = result;
                pLookup->pfLookupCB(&mediusCommLookupResponse);
                rt_comm_destroy(pLookup->cid);
                memset(pLookup, 0, sizeof(*pLookup));
                return 0;
            }
            for (i = 0; i < nAnswers; i++) {
                result = rt_comm_process_rr(pLookup, mediusCommLookupRecvBuffer, nBytesRead, &nOffset,
                                            &mediusCommLookupResponse.IPAddrs[mediusCommLookupResponse.nAddrs],
                                            &mediusCommLookupResponse.nAddrs);
                if (result) {
                    mediusCommLookupResponse.ErrorCode = result;
                    pLookup->pfLookupCB(&mediusCommLookupResponse);
                    rt_comm_destroy(pLookup->cid);
                    memset(pLookup, 0, sizeof(*pLookup));
                    return 0;
                }
            }
            mediusCommLookupResponse.ErrorCode = result;
            pLookup->pfLookupCB(&mediusCommLookupResponse);
            rt_comm_destroy(pLookup->cid);
            memset(pLookup, 0, sizeof(*pLookup));
        }
    }
    return 0;
}

RT_RESULT MEDIUS_COMM_SECTION(rt_comm_process_response_header) rt_comm_process_response_header(RT_COMM_LOOKUP_DATA *pLookup, RT_U1BYTE *pMsg, RT_U4BYTE nMsgLen, RT_U4BYTE *pOffset, RT_U4BYTE *pnAnswers)
{
    RT_U2BYTE nValue = 0;
    RT_U2BYTE nAnswers = 0;
    RT_U2BYTE nRcode;
    RT_U4BYTE i;
    RT_RESULT result;

    rt_msg_get_u2byte_be(pMsg + *pOffset, &nValue);
    *pOffset += 2;
    if (nValue != pLookup->query_id) {
        return RT_COMM_LOOKUP_ERROR;
    }
    rt_msg_get_u2byte_be(pMsg + *pOffset, &nValue);
    *pOffset += 2;
    nRcode = nValue & 0xF;
    if (nRcode) {
        if (nRcode == 3) {
            return RT_COMM_LOOKUP_NAME_ERROR;
        }
        return RT_COMM_LOOKUP_SERVER_ERROR;
    }
    if (!(nValue & 0x8000)) {
        return RT_COMM_LOOKUP_SERVER_ERROR;
    }
    rt_msg_get_u2byte_be(pMsg + *pOffset, &nValue);
    *pOffset += 2;
    rt_msg_get_u2byte_be(pMsg + *pOffset, &nAnswers);
    *pOffset += 2;
    *pnAnswers = nAnswers;
    *pOffset += 4;
    if (*pOffset > nMsgLen) {
        return RT_COMM_LOOKUP_ERROR;
    }
    for (i = 0; i < nValue; i++) {
        result = rt_comm_skip_query_section(pLookup, pMsg, nMsgLen, pOffset);
        if (result) {
            return result;
        }
    }
    if (*pOffset > nMsgLen) {
        return RT_COMM_LOOKUP_ERROR;
    }
    return 0;
}

RT_RESULT MEDIUS_COMM_SECTION(rt_comm_skip_query_section) rt_comm_skip_query_section(RT_COMM_LOOKUP_DATA *pLookup, RT_U1BYTE *pMsg, RT_U4BYTE nMsgLen, RT_U4BYTE *pOffset)
{
    RT_U1BYTE nLabelLen = 0;
    do {
        rt_msg_get_ubyte(pMsg + *pOffset, &nLabelLen);
        if (!nLabelLen) {
            goto done;
        }
        *pOffset += nLabelLen + 1;
    } while (*pOffset <= nMsgLen);
    return RT_COMM_LOOKUP_PACKET_ERROR;
done:
    { RT_U4BYTE o = *pOffset + 5; RT_RESULT r; do { } while (0); r = RT_COMM_LOOKUP_PACKET_ERROR; if (o <= nMsgLen) r = 0; do { } while (0); *pOffset = o; return r; }
}

RT_RESULT MEDIUS_COMM_SECTION(rt_comm_process_rr) rt_comm_process_rr(RT_COMM_LOOKUP_DATA *pLookup, RT_U1BYTE *pMsg, RT_U4BYTE nMsgLen, RT_U4BYTE *pOffset, RT_LINKADDRESS *pAddr, RT_U4BYTE *pnAddrs)
{
    RT_U1BYTE nLabelLen;
    RT_U2BYTE nType;
    RT_U2BYTE nClass;
    RT_U2BYTE nDataLen;

    nType = 0;
    nClass = 0;
    nDataLen = 0;
    nLabelLen = 0;

    if (*pnAddrs >= 16) {
        return 0;
    }
    while (1) {
        rt_msg_get_ubyte(pMsg + *pOffset, &nLabelLen);
        *pOffset += 1;
        if (nLabelLen & 0xC0) {
            *pOffset += 1;
            break;
        }
        if (!nLabelLen) {
            break;
        }
        *pOffset += nLabelLen;
    }
    if (*pOffset > nMsgLen) {
        return RT_COMM_LOOKUP_PACKET_ERROR;
    }
    rt_msg_get_u2byte_be(pMsg + *pOffset, &nType);
    *pOffset += 2;
    rt_msg_get_u2byte_be(pMsg + *pOffset, &nClass);
    *pOffset += 6;
    rt_msg_get_u2byte_be(pMsg + *pOffset, &nDataLen);
    *pOffset += 2;
    if (nType == 1 && nClass == 1 && nDataLen == 4) {
        *pAddr = *(RT_LINKADDRESS *)(pMsg + *pOffset);
        (*pnAddrs)++;
    }
    *pOffset += nDataLen;
    if (*pOffset > nMsgLen) {
        return RT_COMM_LOOKUP_PACKET_ERROR;
    }
    return 0;
}

int MEDIUS_COMM_SECTION(rt_isdigit) rt_isdigit(int c)
{
    if (c < 0x3a) {
        if (c >= 0x30) {
            return 1;
        }
    }
    return 0;
}

RT_COMM_CHANNEL_ID MEDIUS_COMM_SECTION(rt_comm_get_new_channel_id) rt_comm_get_new_channel_id(void)
{
    RT_COMM_CHANNEL_ID pChannel = 0;
    rt_memory_allocate_init_zero(&pChannel, 0x24);
    if (pChannel == 0) {
        return 0;
    }
    pChannel->bValid = 1;
    return pChannel;
}

void MEDIUS_COMM_SECTION(rt_comm_release_channel_id) rt_comm_release_channel_id(RT_COMM_CHANNEL_ID CID)
{
    rt_memory_free(&CID);
}

RT_BOOL MEDIUS_COMM_SECTION(rt_comm_is_valid_channel) rt_comm_is_valid_channel(RT_COMM_CHANNEL_ID CID)
{
    if (CID && CID->bValid && CID->bInUse && (RT_U4BYTE)CID->Options.Info.Type < MAX_RT_COMM_CHANNEL_TYPE) {
        return 1;
    }
    return 0;
}

void MEDIUS_COMM_SECTION(rt_comm_metric_init) rt_comm_metric_init(void)
{
    mediusCommMetrics.Sends.RunningTotal = 0;
    mediusCommMetrics.Sends.AvgRate = 0;
    mediusCommMetrics.Sends.MaxAvgRate = 0;
    mediusCommMetrics.SendBytes.RunningTotal = 0;
    mediusCommMetrics.SendBytes.AvgRate = 0;
    mediusCommMetrics.SendBytes.MaxAvgRate = 0;
    mediusCommMetrics.Recvs.RunningTotal = 0;
    mediusCommMetrics.Recvs.AvgRate = 0;
    mediusCommMetrics.Recvs.MaxAvgRate = 0;
    mediusCommMetrics.RecvBytes.RunningTotal = 0;
    mediusCommMetrics.RecvBytes.AvgRate = 0;
    mediusCommMetrics.RecvBytes.MaxAvgRate = 0;
    rt_time_start(&mediusCommMetrics.StartTime);
    mediusCommMetricsResetTime = mediusCommMetrics.StartTime;
}

void MEDIUS_COMM_SECTION(rt_comm_metric_add_data) rt_comm_metric_add_data(RT_U4BYTE nSendBytes, RT_U4BYTE nRecvBytes, RT_U4BYTE nOverhead)
{
    if (nSendBytes) {
        mediusCommMetrics.Sends.RunningTotal++;
        mediusCommMetrics.SendBytes.RunningTotal += nSendBytes + nOverhead;
    }
    if (nRecvBytes) {
        mediusCommMetrics.Recvs.RunningTotal++;
        mediusCommMetrics.RecvBytes.RunningTotal += nRecvBytes + nOverhead;
    }
    rt_comm_metric_update();
}

void MEDIUS_COMM_SECTION(rt_comm_metric_update) rt_comm_metric_update(void)
{
    RT_U4BYTE msecs;

    rt_time_elapsed_msecs(&mediusCommMetrics.StartTime, &msecs);
    if (msecs > 1000) {
        rt_comm_metric_update_single(&mediusCommMetrics.Sends, msecs);
        rt_comm_metric_update_single(&mediusCommMetrics.SendBytes, msecs);
        rt_comm_metric_update_single(&mediusCommMetrics.Recvs, msecs);
        rt_comm_metric_update_single(&mediusCommMetrics.RecvBytes, msecs);
        rt_time_start(&mediusCommMetrics.StartTime);
    }
}

void MEDIUS_COMM_SECTION(rt_comm_metric_update_single) rt_comm_metric_update_single(RT_COMM_METRIC *pMetric, RT_U4BYTE nMsecs)
{
    if (nMsecs) {
        pMetric->AvgRate = (RT_4BYTE_FP)pMetric->RunningTotal / ((RT_4BYTE_FP)nMsecs / 1000.0f);
    } else {
        pMetric->AvgRate = 0;
    }
    if (pMetric->AvgRate > pMetric->MaxAvgRate) {
        pMetric->MaxAvgRate = pMetric->AvgRate;
    }
    pMetric->RunningTotal = 0;
}

void MEDIUS_COMM_SECTION(rt_comm_linkaddress_setnull) rt_comm_linkaddress_setnull(RT_LINKADDRESS *pAddr)
{
    gCommPlatformInterfacePtr->LinkAddressSetNull(pAddr);
}

RT_BOOL MEDIUS_COMM_SECTION(rt_comm_linkaddress_isnull) rt_comm_linkaddress_isnull(RT_LINKADDRESS LinkAddr)
{
    return gCommPlatformInterfacePtr->LinkAddressIsNull(LinkAddr);
}

RT_BOOL MEDIUS_COMM_SECTION(rt_comm_linkaddress_isequal) rt_comm_linkaddress_isequal(RT_LINKADDRESS LinkAddr1, RT_LINKADDRESS LinkAddr2)
{
    return gCommPlatformInterfacePtr->LinkAddressIsEqual(LinkAddr1, LinkAddr2);
}

char * MEDIUS_COMM_SECTION(rt_comm_linkaddress_tostr) rt_comm_linkaddress_tostr(char *pszStr, RT_LINKADDRESS LinkAddr)
{
    return gCommPlatformInterfacePtr->LinkAddressToStr(pszStr, LinkAddr);
}

RT_RESULT MEDIUS_COMM_SECTION(rt_comm_linkaddress_toext) rt_comm_linkaddress_toext(void *pExt, RT_LINKADDRESS LinkAddr)
{
    return gCommPlatformInterfacePtr->LinkAddressToExt(pExt, LinkAddr);
}

RT_RESULT MEDIUS_COMM_SECTION(rt_comm_linkaddress_toint) rt_comm_linkaddress_toint(void *pExt, RT_LINKADDRESS *pAddr)
{
    return gCommPlatformInterfacePtr->LinkAddressToInt(pExt, pAddr);
}

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/rt_comm/src/rt_comm", func_01EA8C90);

RT_RESULT MEDIUS_COMM_SECTION(rt_comm_echo_send) rt_comm_echo_send(RT_BOOL *pbSentEcho, RT_LINKADDRESS TargetIP, RT_U4BYTE SeqNum)
{
    *pbSentEcho = 0;
    if (mediusCommEchoInfo.bInitialized) {
        return rt_comm_send_echo(mediusCommEchoInfo.CommID, pbSentEcho, TargetIP, SeqNum);
    }
    return RT_NOT_INITIALIZED;
}

RT_RESULT MEDIUS_COMM_SECTION(rt_comm_echo_update) rt_comm_echo_update(void)
{
    RT_LINKADDRESS SourceIP;
    RT_U4BYTE SeqNum = 0;
    RT_BOOL bReceived = 0;
    RT_RESULT result;

    if (!mediusCommEchoInfo.bInitialized) {
        return RT_NOT_INITIALIZED;
    }
    do {
        result = rt_comm_receive_echo(mediusCommEchoInfo.CommID, &bReceived, &SourceIP, &SeqNum);
        if (result) {
            return result;
        }
        if (bReceived) {
            if (mediusCommEchoInfo.pfEchoCallbackFunction) {
                mediusCommEchoInfo.pfEchoCallbackFunction(SourceIP, SeqNum);
            }
        }
    } while (bReceived);
    return 0;
}

RT_RESULT MEDIUS_COMM_SECTION(rt_comm_echo_shutdown) rt_comm_echo_shutdown(void)
{
    if (mediusCommEchoInfo.bInitialized) {
        rt_comm_destroy(mediusCommEchoInfo.CommID);
        mediusCommEchoInfo.bInitialized = 0;
        return 0;
    }
    return RT_NOT_INITIALIZED;
}

RT_RESULT MEDIUS_COMM_SECTION(rt_comm_get_dns_servers) rt_comm_get_dns_servers(void *pServers, int count)
{
    return gCommPlatformInterfacePtr->GetDnsServers(pServers, count);
}
