#include "common.h"
#include "../../../../rt_util/rt_ip.h"

#define MEDIUS_COMMPLAT_SECTION(name) __attribute__((section(".medius_commplat_" #name)))

// Retained assembly and compiled functions keep their original retail slots.
#if !defined(M2CTX) && !defined(PERMUTER) && !defined(ALLOW_NONMATCHING)
#undef INCLUDE_ASM
#define INCLUDE_ASM(FOLDER, NAME) \
    __asm__(".section .medius_commplat_" #NAME ",\"ax\",@progbits\n" \
            ".set noat\n.set noreorder\n" \
            ".include \"" FOLDER "/" #NAME ".s\"\n" \
            ".set reorder\n.set at\n.text\n")
#endif

typedef enum { RT_RESULT_OK = 0, RT_NOT_INITIALIZED = 5, RT_COMM_ERROR = 50000, RT_COMM_CHANNEL_CLOSED = 50006 } RT_RESULT;
typedef enum { NetErrorNone = 0 } NetErrorCode;
typedef int RT_BOOL;
typedef unsigned int RT_IP;
typedef int RT_COMM_INTERFACE_ID;

typedef struct { // 0x8
    /* 0x00 */ unsigned int Addr[2];
} RT_LINKADDRESS;

typedef struct { // 0x10
    /* 0x00 */ int reserved;
    /* 0x04 */ unsigned char data[12];
} sceInetAddress;

// Sony libinet connection information returned by control code 1.
typedef struct { // 0x4c
    /* 0x00 */ int cid;
    /* 0x04 */ int proto;
    /* 0x08 */ int recv_queue_length;
    /* 0x0c */ int send_queue_length;
    /* 0x10 */ sceInetAddress local_adr;
    /* 0x20 */ int local_port;
    /* 0x24 */ sceInetAddress remote_adr;
    /* 0x34 */ int remote_port;
    /* 0x38 */ int state;
    /* 0x3c */ int reserved[4];
} sceInetInfo;

// Non-zero once rt_comm_platform has started the libnet interface.
typedef struct { unsigned int Secs; unsigned int USecs; } RT_TIME_STAMP;
extern int mediusCommPlatformInitialized;
// Local IP from the libnet stack (debug-info name).
extern RT_IP gLocalIP;
// Broadcast IP of the local network.
extern RT_IP mediusCommBroadcastIP;
// libnet SIF client passed to the sceBInet calls.
extern char mediusCommInetClient[];

extern void *memset(void *, int, unsigned int);
extern void rt_comm_platform_resolve_interface(void);
extern int sceBInetUpdate(void *);
extern int sceBInetDisplayLibnetbState(void *);
extern unsigned int mediusCommInetBuffer[];
extern int mediusCommPlatformInterfaceId;
extern int sceBLibnetTerminate(void *, unsigned int *);
extern int sceLibnetUnregisterHandler(void *, unsigned int *);
extern int sceLibnetTerminate(void *);
extern int sceBInetClose(void *, unsigned int *, int, int);
extern int sceBInetSend(void *cd, unsigned int *buf, int cid_b, void *ptr, int count, int *pflags, int ms);
extern int sceBInetVSend(void *cd, unsigned int *buf, int cid_b, void *p_vector, int *pflags, int ms);
extern int sceBInetSendTo(void *cd, unsigned int *buf, int cid_b, void *ptr, int count, int *pflags, sceInetAddress *paddr, int port, int ms);
extern int sceBInetVSendTo(void *cd, unsigned int *buf, int cid_b, void *p_vector, int *pflags, sceInetAddress *paddr, int port, int ms);
extern int sceBInetSendEcho(void *cd, unsigned int *buf, int cid_b, unsigned short seq, sceInetAddress *paddr);
extern int sceBInetRecv(void *cd, unsigned int *buf, int cid_b, void *ptr, int count, int *pflags, int ms);
extern int sceBInetRecvFrom(void *cd, unsigned int *buf, int cid_b, void *ptr, int count, int *pflags, sceInetAddress *paddr, int *pport, int ms);
extern int sceBInetRecvEcho(void *cd, unsigned int *buf, int cid_b, unsigned short *pseq, sceInetAddress *paddr);
extern int sceBInetGetAvailBytesToRead(int cid_b, int *pflags);
extern int sceBInetControl(void *cd, unsigned int *buf, int cid_b, int code, void *ptr, int len);
extern int sceBInetIsOpened(int cid_b, int *pbOpened);
extern int sceLibnetWaitGetAddress(void *cd, unsigned int *net_buf, int *if_id, int n, void *addr, unsigned int flags);
extern int sceInetName2Address(void *cd, unsigned int *net_buf, int flags, sceInetAddress *paddr, const char *name, int ms, int nretry);
extern int sceInetInterfaceControl(void *cd, unsigned int *net_buf, int if_id, int code, void *ptr, int len);
extern int mediusCommPlatformInterfaceList[];
int rt_time_start(RT_TIME_STAMP *pStart);
int rt_time_elapsed(RT_TIME_STAMP *pStart, unsigned int *pMsecs);
void rt_time_delay(int msecs);
void sceSifMInitRpc(int mode);
int sceLibnetInitialize(void *cd, int a, int b, int c);
int sceLibnetRegisterHandler(void *cd, unsigned int *buf);
int sceBLibnetInitialize(void *cd, unsigned int *buf);
int sceInetGetNameServers(void *cd, unsigned int *buf, sceInetAddress *addrs, int n);
int sceInetGetInterfaceList(void *cd, unsigned int *buf, int *list, int n);
RT_IP Address2RTIP(sceInetAddress *pAddr);
RT_RESULT rt_comm_platform_wait_for_interface_startup(void);
RT_RESULT rt_comm_platform_get_local_ip_from_stack(RT_IP *pIP);
RT_RESULT rt_comm_platform_get_broadcast_ip_from_stack(RT_IP *pIP);

NetErrorCode MEDIUS_COMMPLAT_SECTION(NetUseCommInet) NetUseCommInet(void)
{
    rt_comm_platform_resolve_interface();
    return NetErrorNone;
}

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/rt_comm/src/ps2/scei/rt_comm_platform", rt_comm_platform_resolve_interface);

void MEDIUS_COMMPLAT_SECTION(RTIP2Address) RTIP2Address(sceInetAddress *pAddr, RT_IP ip)
{
    memset(pAddr, 0, sizeof(sceInetAddress));
    pAddr->reserved = 0;
    pAddr->data[0] = ip >> 24;
    pAddr->data[1] = ip >> 16;
    pAddr->data[2] = ip >> 8;
    pAddr->data[3] = ip;
}

RT_IP MEDIUS_COMMPLAT_SECTION(Address2RTIP) Address2RTIP(sceInetAddress *pAddr)
{
    return (((pAddr->data[0] << 8) + pAddr->data[1] << 8) + pAddr->data[2] << 8) + pAddr->data[3];
}

void MEDIUS_COMMPLAT_SECTION(rt_comm_platform_linkaddress_setnull) rt_comm_platform_linkaddress_setnull(RT_LINKADDRESS *pAddr)
{
    memset(pAddr, 0, sizeof(RT_LINKADDRESS));
}

RT_BOOL MEDIUS_COMMPLAT_SECTION(rt_comm_platform_linkaddress_isnull) rt_comm_platform_linkaddress_isnull(RT_LINKADDRESS LinkAddr)
{
    return LinkAddr.Addr[0] == 0;
}

RT_BOOL MEDIUS_COMMPLAT_SECTION(rt_comm_platform_linkaddress_isequal) rt_comm_platform_linkaddress_isequal(RT_LINKADDRESS LinkAddr1, RT_LINKADDRESS LinkAddr2)
{
    return LinkAddr1.Addr[0] == LinkAddr2.Addr[0];
}

char *MEDIUS_COMMPLAT_SECTION(rt_comm_platform_linkaddress_tostr) rt_comm_platform_linkaddress_tostr(char *pszStr, RT_LINKADDRESS LinkAddr)
{
    rt_ip_ip2string(pszStr, LinkAddr.Addr[0]);
    return pszStr;
}

RT_RESULT MEDIUS_COMMPLAT_SECTION(rt_comm_platform_linkaddress_toext) rt_comm_platform_linkaddress_toext(unsigned char *pExt, RT_LINKADDRESS LinkAddr)
{
    rt_ip_ip2string((char *)pExt, LinkAddr.Addr[0]);
    return RT_RESULT_OK;
}

RT_RESULT MEDIUS_COMMPLAT_SECTION(rt_comm_platform_linkaddress_toint) rt_comm_platform_linkaddress_toint(RT_LINKADDRESS *pLinkAddr, unsigned char *pExt)
{
    pLinkAddr->Addr[0] = rt_ip_string2ip((char *)pExt);
    return RT_RESULT_OK;
}

RT_RESULT MEDIUS_COMMPLAT_SECTION(rt_comm_platform_startup) rt_comm_platform_startup(void)
{
    RT_RESULT result;

    if (mediusCommPlatformInitialized) {
        return 50001;
    }
    sceSifMInitRpc(0);
    sceLibnetInitialize(mediusCommInetClient, 0x800, 0x2000, 0x20);
    if (sceLibnetRegisterHandler(mediusCommInetClient, mediusCommInetBuffer) < 0) {
        return RT_COMM_ERROR;
    }
    if (sceBLibnetInitialize(mediusCommInetClient, mediusCommInetBuffer)) {
        return RT_COMM_ERROR;
    }
    result = rt_comm_platform_wait_for_interface_startup();
    if (result) {
        return result;
    }
    if (mediusCommPlatformInterfaceId < 0) {
        return RT_COMM_ERROR;
    }
    result = rt_comm_platform_get_local_ip_from_stack(&gLocalIP);
    if (result) {
        return result;
    }
    result = rt_comm_platform_get_broadcast_ip_from_stack(&mediusCommBroadcastIP);
    if (result) {
        return result;
    }
    mediusCommPlatformInitialized = 1;
    return RT_RESULT_OK;
}

void MEDIUS_COMMPLAT_SECTION(rt_comm_platform_shutdown) rt_comm_platform_shutdown(void)
{
    sceBLibnetTerminate(mediusCommInetClient, mediusCommInetBuffer);
    if (sceLibnetUnregisterHandler(mediusCommInetClient, mediusCommInetBuffer) >= 0) {
        sceLibnetTerminate(mediusCommInetClient);
        mediusCommPlatformInterfaceId = -1;
        mediusCommPlatformInitialized = 0;
    }
}

RT_RESULT MEDIUS_COMMPLAT_SECTION(rt_comm_platform_update) rt_comm_platform_update(void)
{
    sceBInetUpdate(mediusCommInetClient);
    return RT_RESULT_OK;
}

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/rt_comm/src/ps2/scei/rt_comm_platform", rt_comm_platform_create);

int MEDIUS_COMMPLAT_SECTION(rt_comm_platform_destroy) rt_comm_platform_destroy(RT_COMM_INTERFACE_ID IID)
{
    if (mediusCommPlatformInitialized != 0 && IID >= 0) {
        sceBInetClose(mediusCommInetClient, mediusCommInetBuffer, IID, 500);
    }
}

RT_RESULT MEDIUS_COMMPLAT_SECTION(rt_comm_platform_send) rt_comm_platform_send(RT_COMM_INTERFACE_ID IID, void *pData, int nBytes, int *pnBytesSent)
{
    int flags = 0;
    int nSent;

    if (!mediusCommPlatformInitialized) return RT_NOT_INITIALIZED;
    if (IID < 0) return 2;
    nSent = sceBInetSend(mediusCommInetClient, mediusCommInetBuffer, IID, pData, nBytes, &flags, 0);
    if (nSent < 0) return RT_COMM_ERROR;
    *pnBytesSent = nSent;
    return RT_RESULT_OK;
}

RT_RESULT MEDIUS_COMMPLAT_SECTION(rt_comm_platform_send_to) rt_comm_platform_send_to(RT_COMM_INTERFACE_ID IID, RT_LINKADDRESS DestAddr, int DestPort, void *pData, int nBytes, int *pnBytesSent)
{
    sceInetAddress Address;
    int flags = 0;
    int nSent;
    RT_IP ip = DestAddr.Addr[0];

    if (!mediusCommPlatformInitialized) return RT_NOT_INITIALIZED;
    if (IID < 0) return 2;
    if (!ip) return 2;
    if (DestPort & 0xFFFF0000) return 2;
    *pnBytesSent = 0;
    RTIP2Address(&Address, ip);
    nSent = sceBInetSendTo(mediusCommInetClient, mediusCommInetBuffer, IID, pData, nBytes, &flags, &Address, DestPort, 0);
    if (nSent < 0) return RT_COMM_ERROR;
    *pnBytesSent = nSent;
    return RT_RESULT_OK;
}

RT_RESULT MEDIUS_COMMPLAT_SECTION(rt_comm_platform_vsend) rt_comm_platform_vsend(RT_COMM_INTERFACE_ID IID, void *pVector, int *pnBytesSent)
{
    int flags = 0;
    int nSent;

    if (!mediusCommPlatformInitialized) return RT_NOT_INITIALIZED;
    if (IID < 0) return 2;
    *pnBytesSent = 0;
    nSent = sceBInetVSend(mediusCommInetClient, mediusCommInetBuffer, IID, pVector, &flags, 0);
    if (nSent < 0) return RT_COMM_ERROR;
    *pnBytesSent = nSent;
    return RT_RESULT_OK;
}

RT_RESULT MEDIUS_COMMPLAT_SECTION(rt_comm_platform_vsend_to) rt_comm_platform_vsend_to(RT_COMM_INTERFACE_ID IID, RT_LINKADDRESS DestAddr, int DestPort, void *pVector, int *pnBytesSent)
{
    sceInetAddress Address;
    int flags = 0;
    int nSent;
    RT_IP ip = DestAddr.Addr[0];

    if (!mediusCommPlatformInitialized) return RT_NOT_INITIALIZED;
    if (IID < 0) return 2;
    if (!ip) return 2;
    if (DestPort & 0xFFFF0000) return 2;
    *pnBytesSent = 0;
    RTIP2Address(&Address, ip);
    nSent = sceBInetVSendTo(mediusCommInetClient, mediusCommInetBuffer, IID, pVector, &flags, &Address, DestPort, 0);
    if (nSent < 0) return RT_COMM_ERROR;
    *pnBytesSent += nSent;
    return RT_RESULT_OK;
}

RT_RESULT MEDIUS_COMMPLAT_SECTION(rt_comm_platform_send_echo) rt_comm_platform_send_echo(RT_COMM_INTERFACE_ID IID, RT_BOOL *pbSentEcho, RT_LINKADDRESS TargetIP, unsigned int SeqNum)
{
    sceInetAddress Address;
    int nSent;
    RT_IP ip = TargetIP.Addr[0];

    *pbSentEcho = 0;
    if (mediusCommPlatformInitialized != 1) return RT_NOT_INITIALIZED;
    if (IID < 0) return 2;
    if (!ip) return 2;
    RTIP2Address(&Address, ip);
    nSent = sceBInetSendEcho(mediusCommInetClient, mediusCommInetBuffer, IID, SeqNum, &Address);
    if (nSent < 0) return RT_COMM_ERROR;
    if (nSent > 0) *pbSentEcho = 1;
    return RT_RESULT_OK;
}

RT_RESULT MEDIUS_COMMPLAT_SECTION(rt_comm_platform_receive) rt_comm_platform_receive(RT_COMM_INTERFACE_ID IID, void *pBuffer, unsigned int nBufferSize, int *pnBytesRead)
{
    int flags = 0;
    int nRead;

    if (!mediusCommPlatformInitialized) return RT_NOT_INITIALIZED;
    if (IID < 0) return 2;
    if (nBufferSize > 0x1000) nBufferSize = 0x1000;
    nRead = sceBInetRecv(mediusCommInetClient, mediusCommInetBuffer, IID, pBuffer, nBufferSize, &flags, 2);
    if (nRead < 0) {
        if (flags & 4) return RT_COMM_CHANNEL_CLOSED;
        return RT_COMM_ERROR;
    }
    if (flags & 4) {
        *pnBytesRead = nRead & 0xFFFF;
        return RT_COMM_CHANNEL_CLOSED;
    }
    *pnBytesRead = nRead;
    return RT_RESULT_OK;
}

RT_RESULT MEDIUS_COMMPLAT_SECTION(rt_comm_platform_receive_from) rt_comm_platform_receive_from(RT_COMM_INTERFACE_ID IID, RT_LINKADDRESS *pSourceAddr, int *pSourcePort, void *pBuffer, unsigned int nBufferSize, int *pnBytesRead)
{
    sceInetAddress Address;
    int flags = 0;
    int Port;
    int nRead;

    if (!mediusCommPlatformInitialized) return RT_NOT_INITIALIZED;
    if (IID < 0) return 2;
    *pnBytesRead = 0;
    if (nBufferSize > 0x1000) nBufferSize = 0x1000;
    nRead = sceBInetRecvFrom(mediusCommInetClient, mediusCommInetBuffer, IID, pBuffer, nBufferSize, &flags, &Address, &Port, 2);
    if (nRead < 0) {
        if (nRead != -500) return RT_COMM_ERROR;
        nRead = 0;
    }
    if (nRead > 0) {
        *pSourcePort = Port;
        pSourceAddr->Addr[0] = Address2RTIP(&Address);
    }
    *pnBytesRead = nRead;
    return RT_RESULT_OK;
}

RT_RESULT MEDIUS_COMMPLAT_SECTION(rt_comm_platform_receive_echo) rt_comm_platform_receive_echo(RT_COMM_INTERFACE_ID IID, RT_BOOL *pbReceived, RT_LINKADDRESS *pSourceIP, unsigned int *pSeqNum)
{
    sceInetAddress Address;
    unsigned short SeqNum;
    int nRead;

    *pbReceived = 0;
    if (!mediusCommPlatformInitialized) return RT_NOT_INITIALIZED;
    if (IID < 0) return 2;
    nRead = sceBInetRecvEcho(mediusCommInetClient, mediusCommInetBuffer, IID, &SeqNum, &Address);
    if (nRead < 0) {
        if (nRead != -500) return RT_COMM_ERROR;
        nRead = 0;
    }
    if (nRead > 0) {
        *pbReceived = 1;
        *pSeqNum = SeqNum;
        pSourceIP->Addr[0] = Address2RTIP(&Address);
    }
    return RT_RESULT_OK;
}

RT_RESULT MEDIUS_COMMPLAT_SECTION(rt_comm_platform_get_avail_bytes_to_read) rt_comm_platform_get_avail_bytes_to_read(RT_COMM_INTERFACE_ID IID, int *pnBytes)
{
    int flags = 0;
    int nBytes;

    if (!mediusCommPlatformInitialized) return RT_NOT_INITIALIZED;
    if (IID < 0) return 2;
    *pnBytes = 0;
    nBytes = sceBInetGetAvailBytesToRead(IID, &flags);
    if (nBytes < 0) {
        if (nBytes >= -510 && nBytes <= -508) return RT_COMM_CHANNEL_CLOSED;
        return RT_COMM_ERROR;
    }
    if (flags & 4) return RT_COMM_CHANNEL_CLOSED;
    *pnBytes = nBytes;
    return RT_RESULT_OK;
}

RT_RESULT MEDIUS_COMMPLAT_SECTION(rt_comm_platform_get_local_ip) rt_comm_platform_get_local_ip(RT_LINKADDRESS *pLinkAddr)
{
    if (!mediusCommPlatformInitialized) return RT_NOT_INITIALIZED;
    pLinkAddr->Addr[0] = gLocalIP;
    return RT_RESULT_OK;
}

RT_RESULT MEDIUS_COMMPLAT_SECTION(rt_comm_platform_get_broadcast_ip) rt_comm_platform_get_broadcast_ip(RT_LINKADDRESS *pLinkAddr)
{
    if (!mediusCommPlatformInitialized) return RT_NOT_INITIALIZED;
    pLinkAddr->Addr[0] = mediusCommBroadcastIP;
    return RT_RESULT_OK;
}

RT_RESULT MEDIUS_COMMPLAT_SECTION(rt_comm_platform_get_host_by_name) rt_comm_platform_get_host_by_name(const char *pszName, RT_LINKADDRESS *pLinkAddr)
{
    sceInetAddress Address;

    if (!mediusCommPlatformInitialized) return RT_NOT_INITIALIZED;
    if (!pszName) return 2;
    if (sceInetName2Address(mediusCommInetClient, mediusCommInetBuffer, 0, &Address, pszName, 0, 0) < 0) return RT_COMM_ERROR;
    pLinkAddr->Addr[0] = Address2RTIP(&Address);
    return RT_RESULT_OK;
}

RT_RESULT MEDIUS_COMMPLAT_SECTION(rt_comm_platform_get_remote_ip) rt_comm_platform_get_remote_ip(RT_COMM_INTERFACE_ID IID, RT_LINKADDRESS *pLinkAddr)
{
    sceInetInfo Info;

    if (!mediusCommPlatformInitialized) return RT_NOT_INITIALIZED;
    if (IID < 0) return 2;
    if (sceBInetControl(mediusCommInetClient, mediusCommInetBuffer, IID, 1, &Info, sizeof(Info)) != 1) return RT_COMM_ERROR;
    pLinkAddr->Addr[0] = Address2RTIP(&Info.remote_adr);
    return RT_RESULT_OK;
}

RT_RESULT MEDIUS_COMMPLAT_SECTION(rt_comm_platform_display_state) rt_comm_platform_display_state(void)
{
    if (!mediusCommPlatformInitialized) return RT_NOT_INITIALIZED;
    if (sceBInetDisplayLibnetbState(mediusCommInetClient) != 0) return RT_COMM_ERROR;
    return RT_RESULT_OK;
}

RT_RESULT MEDIUS_COMMPLAT_SECTION(rt_comm_platform_is_connected) rt_comm_platform_is_connected(RT_COMM_INTERFACE_ID IID, RT_BOOL *pbConnected)
{
    int bOpened = 0;

    if (!mediusCommPlatformInitialized) return RT_NOT_INITIALIZED;
    if (IID < 0) return 2;
    if (!pbConnected) return 2;
    *pbConnected = 0;
    if (sceBInetIsOpened(IID, &bOpened)) return RT_COMM_ERROR;
    if (bOpened) *pbConnected = 1;
    return RT_RESULT_OK;
}

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/rt_comm/src/ps2/scei/rt_comm_platform", rt_comm_platform_wait_for_interface_startup);

RT_RESULT MEDIUS_COMMPLAT_SECTION(rt_comm_platform_get_local_ip_from_stack) rt_comm_platform_get_local_ip_from_stack(RT_IP *pIP)
{
    sceInetAddress Address;
    int IfId;

    memset(&Address, 0, sizeof(Address));
    if (sceLibnetWaitGetAddress(mediusCommInetClient, mediusCommInetBuffer, &IfId, 1, &Address, 2) < 0) return RT_COMM_ERROR;
    *pIP = Address2RTIP(&Address);
    return RT_RESULT_OK;
}

RT_RESULT MEDIUS_COMMPLAT_SECTION(rt_comm_platform_get_broadcast_ip_from_stack) rt_comm_platform_get_broadcast_ip_from_stack(RT_IP *pIP)
{
    sceInetAddress Address;

    if (mediusCommPlatformInterfaceId < 0) return RT_COMM_ERROR;
    memset(&Address, 0, sizeof(Address));
    if (sceInetInterfaceControl(mediusCommInetClient, mediusCommInetBuffer, mediusCommPlatformInterfaceId, 11, &Address, sizeof(Address)) != 0) return RT_COMM_ERROR;
    *pIP = Address2RTIP(&Address);
    return RT_RESULT_OK;
}

RT_RESULT MEDIUS_COMMPLAT_SECTION(rt_comm_platform_get_dns_servers) rt_comm_platform_get_dns_servers(RT_LINKADDRESS *pDnsServers, int nMax, int *pnReturned)
{
    sceInetAddress addrs[3];
    int nServers;
    int i;

    if (mediusCommPlatformInterfaceId < 0) {
        return RT_COMM_ERROR;
    }
    if (!pDnsServers) {
        return 2;
    }
    if (!pnReturned) {
        return 2;
    }
    memset(addrs, 0, sizeof(addrs));
    memset(pDnsServers, 0, nMax * sizeof(RT_LINKADDRESS));
    *pnReturned = 0;
    nServers = sceInetGetNameServers(mediusCommInetClient, mediusCommInetBuffer, addrs, 3);
    if (nServers < 0) {
        return RT_COMM_ERROR;
    }
    for (i = 0; i < nMax; i++) {
        if (i >= nServers) {
            break;
        }
        pDnsServers[i].Addr[0] = Address2RTIP(&addrs[i]);
        (*pnReturned)++;
    }
    return RT_RESULT_OK;
}
