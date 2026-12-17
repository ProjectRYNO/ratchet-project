#include "common.h"

#define MEDIUS_UPNP_SECTION(name) __attribute__((section(".medius_upnp_" #name)))

// Retained assembly and compiled functions keep their original retail slots.
#if !defined(M2CTX) && !defined(PERMUTER) && !defined(ALLOW_NONMATCHING)
#undef INCLUDE_ASM
#define INCLUDE_ASM(FOLDER, NAME) \
    __asm__(".section .medius_upnp_" #NAME ",\"ax\",@progbits\n" \
            ".set noat\n.set noreorder\n" \
            ".include \"" FOLDER "/" #NAME ".s\"\n" \
            ".set reorder\n.set at\n.text\n")
#endif

typedef unsigned int RT_U4BYTE;
typedef unsigned char RT_U1BYTE;
typedef int RT_RESULT;
typedef int RT_COMM_CHANNEL_ID;

#define RT_INVALID_PARAM 2
#define RT_UPNP_BUSY 55002

typedef struct {
    /* 0x0 */ RT_U4BYTE Addr[2];
} RT_LINKADDRESS;

typedef struct { // 0x8
    /* 0x0 */ RT_U4BYTE Secs;
    /* 0x4 */ RT_U4BYTE USecs;
} RT_TIME_STAMP;

typedef struct RT_UPNP RT_UPNP;
typedef void (*RT_UPNP_RESOLVE_CB)(RT_UPNP *pUpnp, RT_RESULT Result, RT_LINKADDRESS ExtAddr, int ExtPort);
typedef void (*RT_UPNP_UBER_RESOLVE_CB)(RT_UPNP *pUpnp, RT_RESULT Result, int Reserved, RT_LINKADDRESS ExtAddr, int ExtPort, void *pUserData);

struct RT_UPNP { // 0x4C
    /* 0x00 */ RT_COMM_CHANNEL_ID CID;
    /* 0x04 */ RT_LINKADDRESS LocalAddr;
    /* 0x0C */ RT_LINKADDRESS ExternalAddr;
    /* 0x14 */ int Param;
    /* 0x18 */ int ExternalPort;
    /* 0x1C */ RT_LINKADDRESS ServerAddr;
    /* 0x24 */ int ServerPort;
    /* 0x28 */ int Reserved28;
    /* 0x2C */ RT_TIME_STAMP SendTime;
    /* 0x34 */ int nResolveAttempts;
    /* 0x38 */ int bHeartbeat;
    /* 0x3C */ int State;
    /* 0x40 */ RT_UPNP_RESOLVE_CB pfResolveCallback;
    /* 0x44 */ RT_UPNP_UBER_RESOLVE_CB pfUberCallback;
    /* 0x48 */ void *pUberUserData;
};

extern RT_RESULT rt_memory_allocate_init_zero(void *ppMemory, RT_U4BYTE size);
extern RT_RESULT rt_memory_free(void *ppMemory);
extern RT_RESULT rt_comm_get_local_ip(RT_LINKADDRESS *pLinkAddr);
extern RT_RESULT rt_comm_send_to(RT_COMM_CHANNEL_ID CID, RT_LINKADDRESS DestAddr, int DestPort, void *pData, RT_U4BYTE nBytes, RT_U4BYTE *pnBytesSent);
extern RT_RESULT rt_time_elapsed(RT_TIME_STAMP *pStart, RT_U4BYTE *pMsecs);
extern RT_RESULT rt_time_get_time_stamp(RT_TIME_STAMP *pStamp);
extern void *memset(void *, int, unsigned int);
RT_RESULT process_heartbeat_timeslice(RT_UPNP *pUpnp);
RT_RESULT process_nat_resolution_timeslice(RT_UPNP *pUpnp);
RT_RESULT rt_upnp_resolve_external_address(RT_UPNP *pUpnp, RT_LINKADDRESS ServerAddr, int ServerPort, RT_UPNP_RESOLVE_CB pfCallback);
void upnp_iresolve_cb(RT_UPNP *pUpnp, RT_RESULT Result, RT_LINKADDRESS ExtAddr, int ExtPort);

RT_RESULT MEDIUS_UPNP_SECTION(rt_upnp_create) rt_upnp_create(RT_UPNP **ppUpnp, RT_COMM_CHANNEL_ID CID, int Param)
{
    RT_UPNP *pUpnp = 0;
    RT_RESULT result;
    if (ppUpnp == 0) {
        return RT_INVALID_PARAM;
    }
    *ppUpnp = 0;
    if (CID == 0) {
        return RT_INVALID_PARAM;
    }
    if (rt_memory_allocate_init_zero(&pUpnp, sizeof(RT_UPNP)) != 0) {
        return 100;
    }
    result = rt_comm_get_local_ip(&pUpnp->LocalAddr);
    if (result != 0) {
        rt_memory_free(&pUpnp);
        return result;
    }
    pUpnp->Param = Param;
    pUpnp->CID = CID;
    *ppUpnp = pUpnp;
    return 0;
}

RT_RESULT MEDIUS_UPNP_SECTION(rt_upnp_destroy) rt_upnp_destroy(RT_UPNP *pUpnp)
{
    RT_UPNP *pMem = 0;
    if (pUpnp == 0) {
        return RT_INVALID_PARAM;
    }
    pMem = pUpnp;
    rt_memory_free(&pMem);
    return 0;
}

RT_RESULT MEDIUS_UPNP_SECTION(rt_upnp_resolve_external_address) rt_upnp_resolve_external_address(RT_UPNP *pUpnp, RT_LINKADDRESS ServerAddr, int ServerPort, RT_UPNP_RESOLVE_CB pfCallback)
{
    RT_U1BYTE msg[4];
    RT_U4BYTE nSent = 0;
    RT_RESULT result;
    if (pUpnp == 0) {
        return RT_INVALID_PARAM;
    }
    if (pUpnp->State != 0) {
        return RT_UPNP_BUSY;
    }
    if (ServerAddr.Addr[0] == 0) {
        return RT_INVALID_PARAM;
    }
    if (pfCallback == 0) {
        return RT_INVALID_PARAM;
    }
    memset(&pUpnp->ServerAddr, 0, 0x20);
    pUpnp->Reserved28 = 0;
    pUpnp->ServerAddr = ServerAddr;
    pUpnp->ServerPort = ServerPort;
    pUpnp->pfResolveCallback = pfCallback;
    msg[2] = 0xE4;
    result = rt_comm_send_to(pUpnp->CID, pUpnp->ServerAddr, ServerPort, msg, 4, &nSent);
    if (result != 0) {
        return result;
    }
    if (nSent != 4) {
        return 0;
    }
    rt_time_get_time_stamp(&pUpnp->SendTime);
    pUpnp->nResolveAttempts++;
    pUpnp->State = 1;
    return 0;
}

RT_RESULT MEDIUS_UPNP_SECTION(rt_upnp_get_external_address) rt_upnp_get_external_address(RT_UPNP *pUpnp, RT_LINKADDRESS *pAddr, int *pPort)
{
    if (pUpnp == 0) {
        return RT_INVALID_PARAM;
    }
    if (pUpnp->State != 0) {
        return RT_UPNP_BUSY;
    }
    if (pAddr == 0) {
        return RT_INVALID_PARAM;
    }
    if (pPort == 0) {
        return RT_INVALID_PARAM;
    }
    *pAddr = pUpnp->ExternalAddr;
    *pPort = pUpnp->ExternalPort;
    return 0;
}

RT_RESULT MEDIUS_UPNP_SECTION(rt_upnp_disable_natservice_heartbeat) rt_upnp_disable_natservice_heartbeat(RT_UPNP *pUpnp)
{
    if (pUpnp == 0) {
        return RT_INVALID_PARAM;
    }
    if (pUpnp->State != 0) {
        return RT_UPNP_BUSY;
    }
    pUpnp->bHeartbeat = 1;
    return 0;
}

RT_RESULT MEDIUS_UPNP_SECTION(rt_upnp_uber_resolve) rt_upnp_uber_resolve(RT_UPNP *pUpnp, RT_LINKADDRESS ServerAddr, int ServerPort, RT_UPNP_UBER_RESOLVE_CB pfCallback, void *pUserData)
{
    if (pUpnp == 0) {
        return RT_INVALID_PARAM;
    }
    if (pUpnp->State != 0) {
        return RT_UPNP_BUSY;
    }
    pUpnp->pfUberCallback = pfCallback;
    pUpnp->pUberUserData = pUserData;
    return rt_upnp_resolve_external_address(pUpnp, ServerAddr, ServerPort, upnp_iresolve_cb);
}

RT_RESULT MEDIUS_UPNP_SECTION(rt_upnp_update) rt_upnp_update(RT_UPNP *pUpnp)
{
    RT_RESULT result = 0;
    if (pUpnp == 0) {
        return RT_INVALID_PARAM;
    }
    switch (pUpnp->State) {
    case 0:
        result = process_heartbeat_timeslice(pUpnp);
        break;
    case 1:
        result = process_nat_resolution_timeslice(pUpnp);
        break;
    }
    return result;
}

// Returns long: retail clears v0 with daddu.
long MEDIUS_UPNP_SECTION(rt_upnp_set_memory_ceiling) rt_upnp_set_memory_ceiling(void *igd, RT_U4BYTE ceiling)
{
    return 0;
}

void MEDIUS_UPNP_SECTION(upnp_iresolve_cb) upnp_iresolve_cb(RT_UPNP *pUpnp, RT_RESULT Result, RT_LINKADDRESS ExtAddr, int ExtPort)
{
    pUpnp->pfUberCallback(pUpnp, Result, 0, ExtAddr, ExtPort, pUpnp->pUberUserData);
}

RT_RESULT MEDIUS_UPNP_SECTION(process_heartbeat_timeslice) process_heartbeat_timeslice(RT_UPNP *pUpnp)
{
    RT_U1BYTE msg[4];
    RT_U4BYTE elapsed;
    RT_U4BYTE nSent = 0;
    if (pUpnp->bHeartbeat != 0) {
        rt_time_elapsed(&pUpnp->SendTime, &elapsed);
        if (elapsed > 5000) {
            msg[3] = 0xD4;
            rt_comm_send_to(pUpnp->CID, pUpnp->ServerAddr, pUpnp->ServerPort, msg, 4, &nSent);
            rt_time_get_time_stamp(&pUpnp->SendTime);
        }
    }
    return 0;
}

extern RT_RESULT rt_comm_receive_from(RT_COMM_CHANNEL_ID CID, RT_LINKADDRESS *pSrc, int *pPort, void *pBuf, RT_U4BYTE nSize, RT_U4BYTE *pnRead);
typedef struct { RT_U4BYTE ip; unsigned short port; } UPNP_NAT_REPLY;
RT_RESULT MEDIUS_UPNP_SECTION(process_nat_resolution_timeslice) process_nat_resolution_timeslice(RT_UPNP *pUpnp)
{
    UPNP_NAT_REPLY reply;
    RT_LINKADDRESS src;
    struct { unsigned short h; unsigned char pad[2]; } port;
    RT_U1BYTE msg[4];
    RT_U4BYTE nRead;
    unsigned short t;
    int srcPort;
    RT_U4BYTE nSent;
    RT_U4BYTE elapsed;
    RT_RESULT result = 0;
    RT_RESULT r;
    register int cid __asm__("$4"); // fake match: register pinning
    register int k __asm__("$5"); // fake match: register pinning
    register RT_UPNP *pu __asm__("$4"); // fake match: register pinning
    nRead = 0;
    ((union{unsigned char b[2];unsigned short h;} *)&port)->h = 0;

    if (rt_comm_receive_from(pUpnp->CID, &src, &srcPort, &reply, 6, &nRead) == 0 && nRead == 6) {
        if (pUpnp->ServerAddr.Addr[0] == src.Addr[0] && srcPort == pUpnp->ServerPort) {
            pUpnp->ExternalAddr.Addr[0] = reply.ip;
            port.h = (reply.port >> 8) | (reply.port << 8);
            pUpnp->bHeartbeat = 1;
            pUpnp->Reserved28 = 0;
            pUpnp->ExternalPort = port.h;
            rt_time_get_time_stamp(&pUpnp->SendTime);
            pUpnp->State = 0;
            pUpnp->pfResolveCallback(pUpnp, pUpnp->Reserved28, pUpnp->ExternalAddr, pUpnp->ExternalPort);
        } else {
            result = 0xD6DF;
        }
    }
    if (pUpnp->State != 0) {
        rt_time_elapsed(&pUpnp->SendTime, &elapsed);
        if (elapsed > 800) {
            pu = pUpnp;
            if ((RT_U4BYTE)pUpnp->nResolveAttempts < 5) {
                msg[2] = 0xE4;
                nSent = 0;
                cid = pUpnp->CID;
                __asm__("" : "+r"(cid)); // fake match: scheduling
                r = rt_comm_send_to(cid, pUpnp->ServerAddr, pUpnp->ServerPort, msg, 4, &nSent);
                pu = pUpnp;
                if (r == 0 && nSent == 4) {
                    rt_time_get_time_stamp(&pUpnp->SendTime);
                    pUpnp->nResolveAttempts++;
                } else {
                    pUpnp->Reserved28 = r;
                    pUpnp->State = 0;
                    pUpnp->pfResolveCallback(pu, pUpnp->Reserved28, pu->ExternalAddr, pu->ExternalPort);
                }
            } else {
                pUpnp->Reserved28 = 0xD6D9;
                __asm__(""); // fake match: scheduling
                k = 0xD6D9;
                __asm__(""); // fake match: scheduling
                pUpnp->State = 0;
                pUpnp->pfResolveCallback(pu, k, pu->ExternalAddr, pu->ExternalPort);
            }
        }
    }
    return result;
}
