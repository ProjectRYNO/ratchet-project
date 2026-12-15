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
extern void *rt_comm_platform_resolve_interface(void);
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

void rt_comm_platform_create(void);
void rt_comm_platform_linkaddress_setnull(RT_LINKADDRESS *pAddr);
RT_BOOL rt_comm_platform_linkaddress_isnull(RT_LINKADDRESS LinkAddr);
RT_BOOL rt_comm_platform_linkaddress_isequal(RT_LINKADDRESS LinkAddr1, RT_LINKADDRESS LinkAddr2);
char *rt_comm_platform_linkaddress_tostr(char *pszStr, RT_LINKADDRESS LinkAddr);
RT_RESULT rt_comm_platform_linkaddress_toext(unsigned char *pExt, RT_LINKADDRESS LinkAddr);
RT_RESULT rt_comm_platform_linkaddress_toint(RT_LINKADDRESS *pLinkAddr, unsigned char *pExt);
RT_RESULT rt_comm_platform_startup(void);
void rt_comm_platform_shutdown(void);
RT_RESULT rt_comm_platform_update(void);
int rt_comm_platform_destroy(RT_COMM_INTERFACE_ID IID);
RT_RESULT rt_comm_platform_send(RT_COMM_INTERFACE_ID IID, void *pData, int nBytes, int *pnBytesSent);
RT_RESULT rt_comm_platform_send_to(RT_COMM_INTERFACE_ID IID, RT_LINKADDRESS DestAddr, int DestPort, void *pData, int nBytes, int *pnBytesSent);
RT_RESULT rt_comm_platform_vsend(RT_COMM_INTERFACE_ID IID, void *pVector, int *pnBytesSent);
RT_RESULT rt_comm_platform_vsend_to(RT_COMM_INTERFACE_ID IID, RT_LINKADDRESS DestAddr, int DestPort, void *pVector, int *pnBytesSent);
RT_RESULT rt_comm_platform_send_echo(RT_COMM_INTERFACE_ID IID, RT_BOOL *pbSentEcho, RT_LINKADDRESS TargetIP, unsigned int SeqNum);
RT_RESULT rt_comm_platform_receive(RT_COMM_INTERFACE_ID IID, void *pBuffer, unsigned int nBufferSize, int *pnBytesRead);
RT_RESULT rt_comm_platform_receive_from(RT_COMM_INTERFACE_ID IID, RT_LINKADDRESS *pSourceAddr, int *pSourcePort, void *pBuffer, unsigned int nBufferSize, int *pnBytesRead);
RT_RESULT rt_comm_platform_receive_echo(RT_COMM_INTERFACE_ID IID, RT_BOOL *pbReceived, RT_LINKADDRESS *pSourceIP, unsigned int *pSeqNum);
RT_RESULT rt_comm_platform_get_avail_bytes_to_read(RT_COMM_INTERFACE_ID IID, int *pnBytes);
RT_RESULT rt_comm_platform_get_local_ip(RT_LINKADDRESS *pLinkAddr);
RT_RESULT rt_comm_platform_get_broadcast_ip(RT_LINKADDRESS *pLinkAddr);
RT_RESULT rt_comm_platform_get_host_by_name(const char *pszName, RT_LINKADDRESS *pLinkAddr);
RT_RESULT rt_comm_platform_get_remote_ip(RT_COMM_INTERFACE_ID IID, RT_LINKADDRESS *pLinkAddr);
RT_RESULT rt_comm_platform_display_state(void);
RT_RESULT rt_comm_platform_is_connected(RT_COMM_INTERFACE_ID IID, RT_BOOL *pbConnected);
RT_RESULT rt_comm_platform_get_local_ip_from_stack(RT_IP *pIP);
RT_RESULT rt_comm_platform_get_broadcast_ip_from_stack(RT_IP *pIP);
RT_RESULT rt_comm_platform_get_dns_servers(RT_LINKADDRESS *pDnsServers, int nMax, int *pnReturned);
typedef struct { void *f[27]; } BCOMM_IFACE;
extern BCOMM_IFACE *gCommPlatformInterfacePtr;
void *MEDIUS_COMMPLAT_SECTION(rt_comm_platform_resolve_interface) rt_comm_platform_resolve_interface(void)
{
    BCOMM_IFACE *p = (BCOMM_IFACE *)((char *)mediusCommInetBuffer + 0x4000);
    p->f[0] = rt_comm_platform_startup;
    p->f[1] = rt_comm_platform_shutdown;
    p->f[2] = rt_comm_platform_create;
    p->f[3] = rt_comm_platform_destroy;
    p->f[4] = rt_comm_platform_send;
    p->f[5] = rt_comm_platform_send_to;
    p->f[6] = rt_comm_platform_vsend;
    p->f[7] = rt_comm_platform_vsend_to;
    p->f[8] = rt_comm_platform_send_echo;
    p->f[9] = rt_comm_platform_receive;
    p->f[10] = rt_comm_platform_receive_from;
    p->f[11] = rt_comm_platform_receive_echo;
    p->f[13] = rt_comm_platform_get_local_ip;
    p->f[14] = rt_comm_platform_get_broadcast_ip;
    p->f[15] = rt_comm_platform_get_host_by_name;
    p->f[12] = rt_comm_platform_get_avail_bytes_to_read;
    p->f[16] = rt_comm_platform_get_remote_ip;
    p->f[17] = rt_comm_platform_display_state;
    p->f[18] = rt_comm_platform_is_connected;
    p->f[19] = rt_comm_platform_update;
    p->f[20] = rt_comm_platform_linkaddress_setnull;
    p->f[21] = rt_comm_platform_linkaddress_isnull;
    p->f[22] = rt_comm_platform_linkaddress_isequal;
    p->f[23] = rt_comm_platform_linkaddress_tostr;
    p->f[24] = rt_comm_platform_linkaddress_toext;
    p->f[25] = rt_comm_platform_linkaddress_toint;
    p->f[26] = rt_comm_platform_get_dns_servers;
    gCommPlatformInterfacePtr = p;
    return p;
}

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

typedef enum { RT_COMM_TYPE_0 } RT_COMM_TYPE;
typedef struct { RT_COMM_TYPE type; int f4; int f8; int fC; } RT_COMM_CREATE_CFG;
typedef struct { // 0x50
    /* 0x00 */ long sync;
    /* 0x08 */ int r8;
    /* 0x0c */ int type;
    /* 0x10 */ int lport;
    /* 0x14 */ sceInetAddress addr;
    /* 0x24 */ int rport;
    /* 0x28 */ int reserved[10];
} RT_BCREATE_PARAMS;

extern unsigned int D_16950C;
unsigned int randomMT(void);
int sceBInetCreate(void *cd, unsigned int *buf, int *pcid, RT_BCREATE_PARAMS *pc);
int sceBInetOpen(void *cd, unsigned int *buf, int cid, int ms);

RT_RESULT rt_comm_platform_create_(RT_COMM_INTERFACE_ID *pIID, RT_LINKADDRESS LinkAddr, int *pPort, RT_COMM_CREATE_CFG *pCfg, RT_BOOL *pbOut) __asm__("rt_comm_platform_create");
RT_RESULT MEDIUS_COMMPLAT_SECTION(rt_comm_platform_create) rt_comm_platform_create_(RT_COMM_INTERFACE_ID *pIID, RT_LINKADDRESS LinkAddr, int *pPort, RT_COMM_CREATE_CFG *pCfg, RT_BOOL *pbOut)
{
    RT_BCREATE_PARAMS params;
    sceInetInfo info;
    int cid;
    int opt;
    int ms = 10000;
    int port = -1;
    int type;
    int i;
    RT_IP ip;

    *pIID = 0;
    cid = 0;
    ip = LinkAddr.Addr[0];
    if (!mediusCommPlatformInitialized) return RT_NOT_INITIALIZED;
    *pbOut = 0;
    memset(&params, 0, sizeof(params));
    params.r8 = pCfg->fC;
    type = pCfg->type;
    if (type == 0) {
        if (!ip) return 2;
        if (!*pPort) return 2;
        { unsigned int *ps = &D_16950C; *ps = randomMT(); params.lport = *ps % 0xEC77 + 5000; }
        params.type = 1;
        params.rport = *pPort;
        RTIP2Address(&params.addr, ip);
        ms = (pCfg->f8 == 1) ? 0 : 10000;
    } else if (type == 1) {
        if (pCfg->f4 <= 0) return 2;
        if (*pPort) port = *pPort;
        params.rport = 0;
        params.lport = port;
        params.sync = pCfg->f4;
        __asm__ volatile("" :: "r"(ms)); // fake match: scheduling
        params.type = 0;
    } else if (type == 3) {
        params.lport = 1;
        params.type = type;
        params.rport = 0;
        RTIP2Address(&params.addr, ip);
    } else if (type == 2) {
        params.type = type;
        params.lport = *pPort;
        ms = 0;
        params.rport = 0;
        RTIP2Address(&params.addr, ip);
    } else {
        return 4;
    }
    if (sceBInetCreate(mediusCommInetClient, mediusCommInetBuffer, &cid, &params) != 0) {
        if (pCfg->type == 0) {
        i = 0;
        do {
            D_16950C = randomMT();
            i++;
            params.lport = D_16950C % 0xEC77 + 5000;
            if (sceBInetCreate(mediusCommInetClient, mediusCommInetBuffer, &cid, &params) == 0) goto created;
        } while (i < 5);
        return RT_COMM_ERROR;
        }
        return RT_COMM_ERROR;
    }
created:
    port = sceBInetOpen(mediusCommInetClient, mediusCommInetBuffer, cid, ms);
    if (port != 0) {
        if (port != -500 || pCfg->type != 2) {
            sceBInetClose(mediusCommInetClient, mediusCommInetBuffer, cid, 500);
            return RT_COMM_ERROR;
        }
    }
    if (pCfg->type == 0 || pCfg->type == 2) {
        opt = 1;
        if (sceBInetControl(mediusCommInetClient, mediusCommInetBuffer, cid, 3, &opt, 4) != 0) return RT_COMM_ERROR;
    }
    if (pCfg->type == 1 && *pPort == 0) {
        memset(&info, 0, sizeof(info));
        if (sceBInetControl(mediusCommInetClient, mediusCommInetBuffer, cid, 1, &info, sizeof(info)) < 0) return RT_COMM_ERROR;
        *pPort = info.local_port;
    }
    if (pCfg->type == 0 && pCfg->f8 == 1) *pbOut = 0; else *pbOut = 1;
    *pIID = cid;
    return RT_RESULT_OK;
}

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

RT_RESULT MEDIUS_COMMPLAT_SECTION(rt_comm_platform_wait_for_interface_startup) rt_comm_platform_wait_for_interface_startup(void)
{
    RT_TIME_STAMP start;
    unsigned int elapsed = 0;
    int flags;
    int nIfaces;
    int found = 0;
    int i;
    int id;
    RT_RESULT ret;

    nIfaces = sceInetGetInterfaceList(mediusCommInetClient, mediusCommInetBuffer, mediusCommPlatformInterfaceList, 0x20);
    ret = RT_COMM_ERROR;
    if (nIfaces > 0) {
        rt_time_start(&start);
again:
        for (i = 0; i < nIfaces; i++) {
            id = mediusCommPlatformInterfaceList[i];
            if (sceInetInterfaceControl(mediusCommInetClient, mediusCommInetBuffer, id, 8, &flags, 4)) {
                ret = RT_COMM_ERROR;
                goto out;
            }
            if ((flags & 3) == 3) goto got;
        }
check:
        if (found) goto ok;
        rt_time_elapsed(&start, &elapsed);
        if (elapsed > 0x17318) { ret = RT_COMM_ERROR; goto out; }
        goto delay;
got:
        found = 1;
        mediusCommPlatformInterfaceId = id;
        goto check;
delay:
        rt_time_delay(2);
        goto again;
    }
    goto out;
ok:
    ret = RT_RESULT_OK;
out:
    return ret;
}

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
