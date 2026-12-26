#include "common.h"

#define MEDIUS_UDP_SECTION(name) __attribute__((section(".medius_udp_" #name)))

// Retained assembly and compiled functions keep their original retail slots.
#if !defined(M2CTX) && !defined(PERMUTER) && !defined(ALLOW_NONMATCHING)
#undef INCLUDE_ASM
#define INCLUDE_ASM(FOLDER, NAME) \
    __asm__(".section .medius_udp_" #NAME ",\"ax\",@progbits\n" \
            ".set noat\n.set noreorder\n" \
            ".include \"" FOLDER "/" #NAME ".s\"\n" \
            ".set reorder\n.set at\n.text\n")
#endif

typedef unsigned int RT_U4BYTE;
typedef unsigned short RT_U2BYTE;
typedef unsigned char RT_U1BYTE;
typedef int RT_RESULT;

typedef struct {
    RT_U4BYTE Addr[2];
} RT_LINKADDRESS;

typedef struct RT_LIST_NODE { // 0x8
    /* 0x00 */ unsigned int nDataSize;
    /* 0x04 */ struct RT_LIST_NODE *next;
} RT_LIST_NODE;
typedef struct {
    RT_U4BYTE nBufSize;
    RT_U4BYTE nBufUsed;
    void *pBuf;
    RT_LIST_NODE *pHead;
} RT_LIST_BUF;

typedef struct { // 0x402
    /* 0x000 */ RT_U2BYTE Count;
    /* 0x002 */ RT_U2BYTE Acks[512];
} RT_UDP_ACK_LIST;

typedef struct RT_UDP_ICONNECTION { // 0x90
    /* 0x00 */ RT_U4BYTE State;
    /* 0x04 */ RT_U4BYTE m4;
    /* 0x08 */ RT_LINKADDRESS DestAddress;
    /* 0x10 */ RT_U4BYTE DestPort;
    /* 0x14 */ RT_LIST_BUF SendBuf;
    /* 0x24 */ RT_LIST_BUF RecvBuf;
    /* 0x34 */ RT_U4BYTE ConnectTime[2];
    /* 0x3c */ RT_U4BYTE LastSendTime[2];
    /* 0x44 */ RT_U4BYTE InactivityTimeout;
    /* 0x48 */ RT_U4BYTE RttVar;
    /* 0x4c */ RT_U4BYTE LatencyC;
    /* 0x50 */ RT_U4BYTE LatencyA;
    /* 0x54 */ RT_U4BYTE LatencyB;
    /* 0x58 */ RT_U4BYTE Rto;
    /* 0x5c */ RT_U2BYTE VirtualPort;
    /* 0x5e */ RT_U2BYTE ConnectionId;
    /* 0x60 */ RT_U4BYTE m60;
    /* 0x64 */ RT_U2BYTE SendSeq;
    /* 0x66 */ RT_U2BYTE RecvSeqA;
    /* 0x68 */ RT_U2BYTE RecvSeqB;
    /* 0x6a */ char pad6a[0x6C - 0x6A];
    /* 0x6c */ RT_U4BYTE nCriticalPending;

    /* 0x70 */ RT_U4BYTE nPeerID;
    /* 0x74 */ RT_U4BYTE nKeyIndex;
    /* 0x78 */ char pad78[0x7C - 0x78];
    /* 0x7c */ RT_U4BYTE m7C;
    /* 0x80 */ RT_U4BYTE m80;
    /* 0x84 */ RT_UDP_ACK_LIST *pAckList;
    /* 0x88 */ void *UserData;
    /* 0x8c */ struct RT_UDP_ICONNECTION *next;
} RT_UDP_ICONNECTION;

typedef void (*RT_UDP_RESOLVE_CB)(void *piChannel, RT_U4BYTE b, RT_LINKADDRESS addr, RT_U4BYTE port, void *pUserData);

typedef struct { // 0xb8
    /* 0x00 */ void *iChannel;
    /* 0x04 */ RT_U4BYTE Security;
    /* 0x08 */ RT_UDP_ICONNECTION *iConnection;
    /* 0x0c */ RT_UDP_ICONNECTION *pConnList;
    /* 0x10 */ void *igd;
    /* 0x14 */ char BufferPool[0x2C - 0x14];
    /* 0x2c */ RT_LIST_BUF UnconnectedRecvBuf;
    /* 0x3c */ RT_LIST_BUF BroadcastSendBuf;
    /* 0x4c */ RT_U4BYTE LastBroadcastTime[2];
    /* 0x54 */ RT_U4BYTE BroadcastLatencyCriticalPending;
    /* 0x58 */ RT_U1BYTE *pScratchBuf;
    /* 0x5c */ RT_U1BYTE *pRecvBuf;
    /* 0x60 */ RT_U4BYTE nConnections;
    /* 0x64 */ RT_U4BYTE nSendBufSize;
    /* 0x68 */ RT_U4BYTE nRecvBufSize;
    /* 0x6c */ RT_U4BYTE nMaxMsgSize;
    /* 0x70 */ RT_U4BYTE AggregationInterval;
    /* 0x74 */ RT_U4BYTE MemoryCeiling;
    /* 0x78 */ RT_U4BYTE ChannelId;
    /* 0x7c */ RT_U2BYTE SendSeq;
    /* 0x7e */ RT_U2BYTE pad7e;
    /* 0x80 */ RT_U4BYTE bListening;
    /* 0x84 */ RT_U4BYTE bResolving;
    /* 0x88 */ RT_U4BYTE pad88;
    /* 0x8c */ RT_LINKADDRESS BroadcastIP;
    /* 0x94 */ RT_LINKADDRESS LocalIP;
    /* 0x9c */ RT_U4BYTE BindPort;
    /* 0xa0 */ RT_U4BYTE Field2C;
    /* 0xa4 */ RT_U4BYTE Field30;
    /* 0xa8 */ RT_U4BYTE Field34;
    /* 0xac */ RT_U4BYTE Field38;
    /* 0xb0 */ RT_UDP_RESOLVE_CB pResolveCallback;
    /* 0xb4 */ void *pResolveUserData;
} RT_UDP_ICHANNEL;

typedef struct {
    RT_U2BYTE Flags;
    RT_U2BYTE Count;
} RT_UDP_HEADER;

typedef struct {
    RT_U1BYTE b[2];
} RT_UDP_SEQ;

typedef struct {
    RT_U2BYTE FlagsAndPayloadSize;
    RT_UDP_SEQ Seq;
} RT_UDP_SUB_HEADER;

typedef struct {
    RT_U4BYTE a;
    RT_U4BYTE b;
    RT_U4BYTE c;
} RT_UDP_LATENCY_INFO;

RT_U4BYTE randomMT(void);
RT_U2BYTE rt_udp_get_sequence_id(RT_UDP_SUB_HEADER *pSubHeader);
RT_RESULT rt_udp_buffer_ack(RT_UDP_ICHANNEL *piChannel, RT_UDP_ICONNECTION *pConnection, RT_U2BYTE seq);
void rt_list_buf_clear(RT_LIST_BUF *pBuf);
RT_RESULT rt_list_buf_resize_buffer(RT_LIST_BUF *pBuf, RT_U4BYTE size);

typedef struct {
    RT_U2BYTE v;
    RT_U2BYTE pad;
} RT_U2_BOX;
typedef struct { // 0x8
    void *pData;
    unsigned int nSize;
} RT_DATA_INFO;
typedef struct { // 0x48
    RT_DATA_INFO aData[8];
    unsigned int nTotalSize;
    int nLength;
} RT_DATA_VECTOR;
typedef struct { // 0x10
    RT_U1BYTE nSent;
    RT_U4BYTE SendTime[2];
    RT_U2BYTE ProtocolFlags;
} RT_UDP_SEND_HEADER;
typedef struct { // 0xc
    RT_LINKADDRESS IPAddress;
    RT_U4BYTE Port;
} RT_UDP_RECV_HEADER;
typedef struct {
    RT_U1BYTE b[4];
} RT_UDP_SEED;
typedef struct {
    RT_U2BYTE nPayload;
    RT_U2BYTE nFlags;
    RT_U2BYTE nHeader;
} RT_UDP_PACKET_INFO;
typedef struct { // 0x14
    /* 0x00 */ RT_LINKADDRESS Address;
    /* 0x08 */ RT_U4BYTE Port;
    /* 0x0c */ RT_UDP_RESOLVE_CB pCallback;
    /* 0x10 */ void *pUserData;
} RT_UDP_RESOLVE_PARAMS;
typedef struct { // 0x10
    /* 0x0 */ enum { RT_COMM_TYPE_0, RT_COMM_TYPE_1 } Type;
    /* 0x4 */ int MaxPacketSize;
    /* 0x8 */ int c;
    /* 0xc */ int d;
} RT_COMM_PARAMS;
typedef struct {
    RT_U2BYTE nFlags;
    RT_U2BYTE nHeader;
} RT_UDP_FLAGS_INFO;
typedef struct { // 0x28
    /* 0x00 */ RT_LINKADDRESS Address;
    /* 0x08 */ RT_U4BYTE Port;
    /* 0x0c */ RT_U4BYTE nPeerID;
    /* 0x10 */ RT_U2BYTE VirtualPort;
    /* 0x12 */ char pad12[0x14 - 0x12];
    /* 0x14 */ RT_U4BYTE SendBufSize;
    /* 0x18 */ RT_U4BYTE RecvBufSize;
    /* 0x1c */ RT_U4BYTE m1C;
    /* 0x20 */ RT_U4BYTE m20;
    /* 0x24 */ void *UserData;
} RT_UDP_CONNECT_PARAMS;
typedef struct {
    char pad0[0x14];
    int (*fn14)(int a, int b);
    char pad18[0x2C - 0x18];
    void (*fn2C)(int a, RT_U4BYTE keyIndex, void *pKey);
    int (*fn30)(int a, RT_U4BYTE keyIndex, void *pOut);
    char pad34[0x3C - 0x34];
    int (*fn3C)(int a, RT_U4BYTE keyIndex, void *pData, RT_U4BYTE nSize);
    char pad40[0x50 - 0x40];
    int (*fn50)(int a, RT_U4BYTE keyIndex);
    void (*fn54)(void *pKey);
    char pad58[0x5C - 0x58];
    int (*fn5C)(int a);
    int (*fn60)(int a);
} RT_CRYPT_INTERFACE;
typedef struct {
    RT_U4BYTE a;
    RT_U1BYTE b;
    RT_U1BYTE c;
    RT_U2BYTE VirtualPort;
    RT_U2BYTE ChannelId;
    RT_U1BYTE Key[0x40];
} RT_UDP_VERSION_MSG;
typedef struct { // 0x94
    /* 0x00 */ void *get_version_string;
    /* 0x04 */ void *create;
    /* 0x08 */ void *destroy;
    /* 0x0c */ void *set_buffer_size;
    /* 0x10 */ void *set_aggregation_interval;
    /* 0x14 */ void *get_buffer_size;
    /* 0x18 */ void *get_aggregation_interval;
    /* 0x1c */ void *get_virtual_port;
    /* 0x20 */ void *get_buffer_stats;
    /* 0x24 */ void *resolve_address;
    /* 0x28 */ void *get_resolved_address;
    /* 0x2c */ void *get_local_address;
    /* 0x30 */ void *get_address;
    /* 0x34 */ void *disable_nat_service_heartbeat;
    /* 0x38 */ void *connect;
    /* 0x3c */ void *disconnect;
    /* 0x40 */ void *set_peer_id;
    /* 0x44 */ void *send;
    /* 0x48 */ void *send_list;
    /* 0x4c */ void *send_unconnected;
    /* 0x50 */ void *broadcast;
    /* 0x54 */ void *listen;
    /* 0x58 */ void *pad58;
    /* 0x5c */ void *deny;
    /* 0x60 */ void *pre_accept;
    /* 0x64 */ void *event_process;
    /* 0x68 */ void *event_check;
    /* 0x6c */ void *mgr_create;
    /* 0x70 */ void *mgr_destroy;
    /* 0x74 */ void *mgr_get_channel_ref;
    /* 0x78 */ void *mgr_release_channel_ref;
    /* 0x7c */ void *mgr_find_channel_ref;
    /* 0x80 */ void *get_pool_used;
    /* 0x84 */ int m84;
    /* 0x88 */ int m88;
    /* 0x8c */ int m8C;
    /* 0x90 */ int m90;
} RT_UDP_INTERFACE;
extern int mediusUdpUnexpectedPortEnabled;
extern char mediusUdpVersionString[];
extern RT_U4BYTE mediusUdpInactivityTimeout;

typedef struct {
    void *comm;
    char pad4[0x10 - 0x4];
    void *upnp;
    char pad14[0x58 - 0x14];
    void *m58;
    void *m5c;
} RT_UDP3_SHARED;
extern int rt_udp_send_version_exchange(void *a, int *conn);
extern int rt_comm_destroy(void *c);
extern int rt_memory_free(void *p);
extern int rt_upnp_destroy(void *p);
extern int rt_comm_shutdown(void);
extern int rt_comm_send_to(void *c, RT_LINKADDRESS addr, int port, void *buf, int len, int *out);
extern void *memset(void *, int, unsigned int);
extern void *memcpy(void *, const void *, unsigned int);
extern int memcmp(const void *, const void *, unsigned int);
extern int rt_upnp_get_external_address(void *u);
extern RT_RESULT rt_comm_receive_from(void *CID, RT_LINKADDRESS *pSourceAddr, int *pSourcePort, void *pBuffer, RT_U4BYTE nBufferSize, RT_U4BYTE *pnBytesRead);
extern RT_U4BYTE rt_comm_linkaddress_isequal(RT_LINKADDRESS LinkAddr1, RT_LINKADDRESS LinkAddr2);
void *rt_list_buf_get_tail(RT_LIST_BUF *pBuf);
RT_RESULT rt_list_buf_insert(RT_LIST_BUF *pBuf, void *pNode, RT_DATA_VECTOR *pVector);
void rt_udp_setup_packet_sub_header(RT_UDP_ICHANNEL *piChannel, RT_UDP_ICONNECTION *pConnection, RT_U2BYTE Flags, RT_U4BYTE nPayload, RT_UDP_SUB_HEADER *pSubHeader);
RT_RESULT rt_udp_buffer_data_for_send(RT_UDP_ICHANNEL *piChannel, RT_LIST_BUF *pListBuf, RT_DATA_VECTOR *pVector, RT_U2BYTE Flags, RT_U4BYTE Seed);
extern RT_CRYPT_INTERFACE *gCryptInterfacePtr;
void rt_list_buf_destroy(RT_LIST_BUF *pBuf);
void rt_list_buf_destroy_pool(void *pPool);
int rt_udp_destroy_shared_channel_data(RT_UDP3_SHARED *p);
int rt_udp_accept(void *a, int *conn);
RT_RESULT rt_udp_connect(RT_UDP_ICHANNEL *piChannel, RT_UDP_CONNECT_PARAMS *pParams, RT_UDP_ICONNECTION **ppConnection);
RT_RESULT rt_udp_send_messages(RT_UDP_ICHANNEL *piChannel, RT_UDP_ICONNECTION *pConnection);
RT_RESULT rt_udp_send_broadcasts(RT_UDP_ICHANNEL *piChannel);
RT_RESULT rt_udp_receive_messages(RT_UDP_ICHANNEL *piChannel);
RT_RESULT rt_time_elapsed(RT_U4BYTE *start, RT_U4BYTE *pElapsed);
void rt_time_start(RT_U4BYTE *t);
void rt_time_get_time_stamp(RT_U4BYTE *t);
void rt_comm_update(void);
RT_U4BYTE rt_comm_linkaddress_isnull(RT_LINKADDRESS LinkAddr);
short rt_list_buf_get_pool_used(void *p);
char *rt_udp_get_version_string(void);
extern RT_RESULT rt_udp_create();
RT_RESULT rt_udp_set_buffer_size(RT_UDP_ICHANNEL *piChannel, RT_UDP_ICONNECTION *pConnection, RT_U4BYTE which, RT_U4BYTE size);
RT_RESULT rt_udp_set_aggregation_interval(RT_UDP_ICHANNEL *piChannel, RT_U4BYTE interval);
RT_RESULT rt_udp_get_buffer_size(RT_UDP_ICHANNEL *piChannel, RT_UDP_ICONNECTION *pConnection, RT_U4BYTE which, RT_U4BYTE *pSize);
RT_RESULT rt_udp_get_aggregation_interval(RT_UDP_ICHANNEL *piChannel, RT_U4BYTE *pInterval);
RT_RESULT rt_udp_get_virtual_port(RT_UDP_ICONNECTION *pConnection, RT_U2BYTE *pPort);
RT_RESULT rt_udp_get_buffer_stats(RT_UDP_ICHANNEL *piChannel, RT_UDP_ICONNECTION *pConnection, RT_U4BYTE which, RT_U4BYTE *pSize, RT_U4BYTE *pUsed, RT_U4BYTE *pPercent);
RT_RESULT rt_udp_resolve_address(RT_UDP_ICHANNEL *piChannel, RT_UDP_RESOLVE_PARAMS *pParams);
int rt_udp_get_resolved_address(RT_UDP3_SHARED *ch, void *a, void *b);
RT_RESULT rt_udp_get_local_address(RT_UDP_ICHANNEL *piChannel, RT_LINKADDRESS *pIP, RT_U4BYTE *pPort);
RT_RESULT rt_udp_get_address(RT_UDP_ICHANNEL *piChannel, RT_UDP_ICONNECTION *pConnection, RT_LINKADDRESS *pIP, RT_U4BYTE *pPort);
RT_RESULT rt_udp_disable_nat_service_heartbeat(RT_UDP_ICHANNEL *piChannel);
void rt_udp_set_peer_id(RT_UDP_ICONNECTION *pConnection, RT_U4BYTE nPeerID);

static __inline__ void UDP_HEADER_SIZE(unsigned short *size, const unsigned short *type) {
    if (*type & 0x6000) {
        *size = 4;
    } else {
        *size = 2;
    }
}

static __inline__ void UDP_NODE_DATA_OFFSET(RT_LIST_NODE *node, unsigned char **data) {
    if (node->nDataSize == 0) {
        *data = 0;
    } else {
        *data = (unsigned char *)(node + 1) + sizeof(RT_UDP_SEND_HEADER);
    }
}

#define UDP_NODE_INFO(node) ((node) ? (RT_UDP_SEND_HEADER *)((node) + 1) : 0)
RT_RESULT rt_udp_send(RT_UDP_ICHANNEL *piChannel, RT_UDP_ICONNECTION *pConnection, RT_U2BYTE Flags, RT_DATA_VECTOR *pVector);

extern RT_RESULT rt_udp_send_list(RT_UDP_ICHANNEL *piChannel, RT_UDP_ICONNECTION **ppConns, int nConns, RT_U2BYTE Flags, RT_DATA_VECTOR *pVector);
RT_RESULT rt_udp_send_unconnected(RT_UDP_ICHANNEL *piChannel, RT_LINKADDRESS Address, RT_U4BYTE Port, RT_DATA_VECTOR *pVector);
RT_RESULT rt_udp_broadcast(RT_UDP_ICHANNEL *piChannel, RT_U2BYTE Flags, RT_DATA_VECTOR *pVector);
RT_RESULT rt_udp_append_data_to_packet(RT_UDP_ICHANNEL *piChannel, RT_LIST_BUF *pListBuf, RT_U2BYTE Flags, RT_LIST_NODE *pNode, RT_DATA_VECTOR *pVector);
RT_RESULT rt_udp_listen(RT_UDP_ICHANNEL *piChannel, RT_U4BYTE bListen);
RT_RESULT rt_udp_deny(RT_UDP_ICHANNEL *piChannel, RT_UDP_ICONNECTION *pConnection);
RT_RESULT rt_udp_pre_accept(RT_UDP_ICHANNEL *piChannel, RT_UDP_CONNECT_PARAMS *pParams, RT_UDP_ICONNECTION **ppConnection);
RT_RESULT rt_udp_event_check(RT_UDP_ICHANNEL *piChannel);
extern void rt_udp_mgr_create();
extern void rt_udp_mgr_destroy();
extern void rt_udp_mgr_get_channel_ref();
extern void rt_udp_mgr_release_channel_ref();
extern int rt_udp_mgr_find_channel_ref();
extern char mediusCommInetBuffer[];
extern RT_UDP_INTERFACE *gUDPInterfacePtr;
extern int rt_msg_get_u2byte(RT_U1BYTE *buffer, RT_U2BYTE *value);
extern RT_RESULT rt_udp_calculate_rto(RT_UDP_ICONNECTION *pConnection, RT_U4BYTE *pSendTime);
RT_RESULT rt_upnp_create(void **pigd, void *iChannel, RT_U4BYTE port);
RT_RESULT rt_upnp_set_memory_ceiling(void *igd, RT_U4BYTE ceiling);
RT_RESULT rt_upnp_uber_resolve(void *igd, RT_LINKADDRESS addr, RT_U4BYTE port, void *cb, void *pUserData);
void rt_udp_uber_resolve_cb(RT_U4BYTE a, RT_U4BYTE b, RT_U4BYTE c, RT_LINKADDRESS addr, RT_U4BYTE port, RT_UDP_ICHANNEL *piChannel);
RT_RESULT rt_udp_is_duplicate_packet(RT_UDP_ICONNECTION *pConnection, RT_UDP_SUB_HEADER *pSubHeader, int *pbDuplicate);
RT_RESULT rt_udp_send_ack(RT_UDP_ICHANNEL *piChannel, RT_UDP_ICONNECTION *pConnection, RT_UDP_SUB_HEADER *pSubHeader);
RT_RESULT rt_udp_send_reset(RT_UDP_ICHANNEL *piChannel, RT_UDP_ICONNECTION *pConnection);
RT_RESULT rt_comm_startup(void);
void rt_comm_linkaddress_setnull(RT_LINKADDRESS *pAddr);
RT_RESULT rt_memory_allocate_init_zero(void *ppMem, unsigned long size);
RT_RESULT rt_comm_create(void **pCID, RT_LINKADDRESS addr, RT_U4BYTE port, RT_COMM_PARAMS *pParams);
RT_RESULT rt_comm_get_local_port(void *CID, RT_U4BYTE *pPort);
RT_RESULT rt_comm_get_local_ip(RT_LINKADDRESS *pIP);
RT_RESULT rt_comm_get_broadcast_ip(RT_LINKADDRESS *pIP);
RT_RESULT rt_udp_process_message(RT_UDP_ICHANNEL *piChannel, RT_LINKADDRESS SourceAddr, int SourcePort, RT_U4BYTE nBytes);

int rt_list_buf_remove(RT_LIST_BUF *pListBuf, RT_LIST_NODE *pListNode);
int rt_list_buf_append_data(RT_LIST_BUF *pListBuf, RT_LIST_NODE **ppListNode, RT_DATA_VECTOR *pVector, unsigned int offset);
RT_RESULT rt_udp_set_packet_seed(RT_LIST_NODE *pNode, RT_U4BYTE Seed);
void rt_udp_resolve_interface(void);
void rt_udp_destroy(RT_UDP_ICHANNEL *piChannel);
void rt_udp_disconnect(RT_UDP_ICHANNEL *piChannel, RT_UDP_ICONNECTION *pConnection);
RT_RESULT rt_udp_event_process(RT_UDP_ICHANNEL *piChannel);
RT_RESULT rt_udp_get_pool_used(RT_UDP_ICHANNEL *p);
#define PACKET_SUB_HEADER(pNode) ((RT_UDP_SUB_HEADER *)((RT_UDP_SEND_HEADER *)((pNode) ? (RT_U1BYTE *)((pNode) + 1) : 0) + 1))

void MEDIUS_UDP_SECTION(rt_udp_enable_unexpected_port) rt_udp_enable_unexpected_port(int b_setting)
{
    mediusUdpUnexpectedPortEnabled = b_setting;
}

RT_U2BYTE MEDIUS_UDP_SECTION(rt_udp_get_sequence_id) rt_udp_get_sequence_id(RT_UDP_SUB_HEADER *pSubHeader)
{
    RT_U2BYTE SeqId;

    ((RT_U1BYTE *)&SeqId)[0] = pSubHeader->Seq.b[0];
    ((RT_U1BYTE *)&SeqId)[1] = pSubHeader->Seq.b[1];
    return SeqId;
}

RT_RESULT MEDIUS_UDP_SECTION(rt_udp_ack_list_flush) rt_udp_ack_list_flush(RT_UDP_ICHANNEL *piChannel, RT_UDP_ICONNECTION *pConnection)
{
    RT_U1BYTE Packet[0x410];
    int nBytesSent;
    RT_RESULT result;

    if (!pConnection->pAckList) {
        return 3;
    }
    *(RT_U2BYTE *)Packet = 0x4000;
    memcpy(Packet + 2, pConnection->pAckList, pConnection->pAckList->Count * 2 + 2);
    result = rt_comm_send_to(piChannel->iChannel, pConnection->DestAddress, pConnection->DestPort, Packet,
                             pConnection->pAckList->Count * 2 + 4, &nBytesSent);
    pConnection->pAckList->Count = 0;
    return result;
}

RT_RESULT MEDIUS_UDP_SECTION(rt_udp_buffer_ack) rt_udp_buffer_ack(RT_UDP_ICHANNEL *piChannel, RT_UDP_ICONNECTION *pConnection, RT_U2BYTE seq)
{
    unsigned int i;

    if (!pConnection->pAckList) return 3;
    for (i = 0; i < pConnection->pAckList->Count; i++) {
        if (pConnection->pAckList->Acks[i] == seq) return 0;
    }
    if (pConnection->pAckList->Count < 0x200) {
        pConnection->pAckList->Acks[pConnection->pAckList->Count] = seq;
        pConnection->pAckList->Count++;
    } else {
        return rt_udp_ack_list_flush(piChannel, pConnection);
    }
    return 0;
}

RT_UDP_SUB_HEADER *MEDIUS_UDP_SECTION(rt_udp_get_first_sub_header) rt_udp_get_first_sub_header(RT_UDP_HEADER *pHeader)
{
    RT_U2_BOX count;
    RT_U4BYTE offset;
    if (pHeader->Flags & 0x4000) {
        count.v = pHeader->Count;
        offset = sizeof(RT_UDP_HEADER) + count.v * sizeof(RT_U2BYTE);
        return (RT_UDP_SUB_HEADER *)((char *)pHeader + offset);
    }
    return (RT_UDP_SUB_HEADER *)((char *)pHeader + 2);
}

int MEDIUS_UDP_SECTION(FUN_01ebd750) FUN_01ebd750(void)
{
    return 2;
}

RT_U4BYTE MEDIUS_UDP_SECTION(randomNonZero) randomNonZero(RT_U4BYTE n)
{
    RT_U4BYTE r;
    do {
        r = randomMT() % n;
    } while (r == 0);
    return r;
}

RT_RESULT MEDIUS_UDP_SECTION(NetUseUDP) NetUseUDP(void)
{
    rt_udp_resolve_interface();
    return 0;
}

void MEDIUS_UDP_SECTION(rt_udp_resolve_interface) rt_udp_resolve_interface(void)
{
    RT_UDP_INTERFACE *p = (RT_UDP_INTERFACE *)(mediusCommInetBuffer + 0x4100);

    p->get_version_string = rt_udp_get_version_string;
    p->create = rt_udp_create;
    p->destroy = rt_udp_destroy;
    p->set_buffer_size = rt_udp_set_buffer_size;
    p->set_aggregation_interval = rt_udp_set_aggregation_interval;
    p->get_buffer_size = rt_udp_get_buffer_size;
    p->get_aggregation_interval = rt_udp_get_aggregation_interval;
    p->get_virtual_port = rt_udp_get_virtual_port;
    p->get_buffer_stats = rt_udp_get_buffer_stats;
    p->resolve_address = rt_udp_resolve_address;
    p->get_resolved_address = rt_udp_get_resolved_address;
    p->get_local_address = rt_udp_get_local_address;
    p->get_address = rt_udp_get_address;
    p->disable_nat_service_heartbeat = rt_udp_disable_nat_service_heartbeat;
    p->connect = rt_udp_connect;
    p->disconnect = rt_udp_disconnect;
    p->set_peer_id = rt_udp_set_peer_id;
    p->send = rt_udp_send;
    p->send_list = rt_udp_send_list;
    p->send_unconnected = rt_udp_send_unconnected;
    p->broadcast = rt_udp_broadcast;
    p->listen = rt_udp_listen;
    p->deny = rt_udp_deny;
    p->pre_accept = rt_udp_pre_accept;
    p->event_process = rt_udp_event_process;
    p->event_check = rt_udp_event_check;
    p->mgr_create = rt_udp_mgr_create;
    p->mgr_destroy = rt_udp_mgr_destroy;
    p->mgr_get_channel_ref = rt_udp_mgr_get_channel_ref;
    p->mgr_release_channel_ref = rt_udp_mgr_release_channel_ref;
    p->mgr_find_channel_ref = rt_udp_mgr_find_channel_ref;
    p->get_pool_used = rt_udp_get_pool_used;
    p->m84 = 0xE4A;
    p->m88 = 0;
    gUDPInterfacePtr = p;
    p->m8C = 0x10000;
    p->m90 = 0;
}

char *MEDIUS_UDP_SECTION(rt_udp_get_version_string) rt_udp_get_version_string(void)
{
    return mediusUdpVersionString;
}

typedef struct {
    RT_U4BYTE BindPort;
    RT_U4BYTE nConnections;
    RT_U4BYTE nMaxMsgSize;
    RT_U4BYTE nSendBufSize;
    RT_U4BYTE nRecvBufSize;
    RT_U4BYTE AggregationInterval;
    RT_U4BYTE MemoryCeiling;
    RT_U4BYTE nPoolSize;
    RT_U4BYTE bBroadcast;
    RT_U4BYTE Field24;
    void *pKeyPair;
    int (*Field2C)();
    int (*Field30)();
    int (*Field34)();
    int (*Field38)();
} RT_UDP_CREATE_PARAMS;
int rt_list_buf_create_pool(void *pBufPool, unsigned int nPoolSize, unsigned int nBlockSize);
int rt_list_buf_create(RT_LIST_BUF *pListBuf, void *pBufPool, unsigned int nSize);
void KM_Initialize(unsigned int nFlag, void *pKeyPair);

RT_RESULT MEDIUS_UDP_SECTION(rt_udp_create) rt_udp_create(RT_UDP_ICHANNEL **ppChannel, RT_UDP_CREATE_PARAMS *pParams)
{
    RT_UDP_ICHANNEL *pChannel = 0;
    RT_RESULT ret;
    int r;

    if (ppChannel == 0) return 2;
    *ppChannel = 0;
    if (pParams->Field2C == 0) return 2;
    if (pParams->Field30 == 0) return 2;
    if (pParams->Field34 == 0) return 2;
    if (0) {
nomem:
        ret = 100;
        goto fail;
    }
    while (rt_memory_allocate_init_zero(&pChannel, 0xB8), pChannel != 0) {
        pChannel->nConnections = pParams->nConnections;
        *(void **)&pChannel->Field2C = pParams->Field2C;
        pChannel->nSendBufSize = pParams->nSendBufSize;
        *(void **)&pChannel->Field30 = pParams->Field30;
        pChannel->nRecvBufSize = pParams->nRecvBufSize;
        *(void **)&pChannel->Field34 = pParams->Field34;
        *(void **)&pChannel->Field38 = pParams->Field38;
        pChannel->nMaxMsgSize = pParams->nMaxMsgSize;
        pChannel->AggregationInterval = pParams->AggregationInterval;
        pChannel->MemoryCeiling = pParams->MemoryCeiling;
        pChannel->BindPort = pParams->BindPort;
        pChannel->pad88 = pParams->Field24;
        if (pChannel->nConnections == 0) pChannel->nConnections = 1;
        if (pChannel->nSendBufSize == 0) pChannel->nSendBufSize = 0x1000;
        if (pChannel->nRecvBufSize == 0) pChannel->nRecvBufSize = 0x1000;
        if (pChannel->nMaxMsgSize == 0) pChannel->nMaxMsgSize = 0x5A8;
        if (pChannel->AggregationInterval == 0) pChannel->AggregationInterval = 0x1E;
        pChannel->ChannelId = randomNonZero(0x3FF);
        pChannel->SendSeq = randomNonZero(0xFFFF);
        rt_memory_allocate_init_zero(&pChannel->iConnection, pChannel->nConnections * sizeof(RT_UDP_ICONNECTION));
        if (pChannel->iConnection == 0) goto nomem;
        r = rt_list_buf_create_pool(&pChannel->BufferPool, pParams->nPoolSize, 0x40);
        if (r != 0) { ret = r; goto fail; }
        r = rt_list_buf_create(&pChannel->UnconnectedRecvBuf, &pChannel->BufferPool, pChannel->nRecvBufSize);
        if (r != 0) { ret = r; goto fail; }
        if (pParams->bBroadcast != 0) {
            r = rt_list_buf_create(&pChannel->BroadcastSendBuf, &pChannel->BufferPool, pChannel->nSendBufSize);
            if (r != 0) { ret = r; goto fail; }
        }
        ret = rt_udp_create_shared_channel_data(pChannel);
        if (ret != 0) goto fail;
        if (gCryptInterfacePtr != 0) {
            KM_Initialize(-1, pParams->pKeyPair);
            gCryptInterfacePtr->fn14(-1, 0);
        } else {
            KM_Initialize(-1, 0);
        }
        pChannel->Security = FUN_01ebd750();
        *ppChannel = pChannel;
        rt_time_get_time_stamp(pChannel->LastBroadcastTime);
        return ret;
    }
    ret = 100;
fail:
    rt_udp_destroy(pChannel);
    return ret;
}

void MEDIUS_UDP_SECTION(rt_udp_destroy) rt_udp_destroy(RT_UDP_ICHANNEL *piChannel)
{
    RT_UDP_ICHANNEL *pChannel = piChannel;
    RT_UDP_ICONNECTION *pConnection;
    RT_U4BYTE i = 0;

    if (pChannel == 0) return;
    if (pChannel->iChannel != 0) {
        rt_udp_destroy_shared_channel_data(pChannel);
    }
    if (gCryptInterfacePtr != 0) {
        gCryptInterfacePtr->fn5C(-1);
        gCryptInterfacePtr->fn60(-1);
    }
    if (pChannel->iConnection != 0) {
        pConnection = pChannel->iConnection;
        for (i = 0; i < pChannel->nConnections; i++, pConnection++) {
            if (pConnection->State != 0) {
                rt_list_buf_destroy(&pConnection->SendBuf);
                rt_list_buf_destroy(&pConnection->RecvBuf);
                rt_memory_free(&pConnection->pAckList);
                if (gCryptInterfacePtr != 0) {
                    gCryptInterfacePtr->fn50(-1, pConnection->nKeyIndex);
                }
                memset(pConnection, 0, sizeof(RT_UDP_ICONNECTION));
            }
        }
        rt_memory_free(&pChannel->iConnection);
    }
    if (pChannel->BroadcastSendBuf.pBuf != 0) {
        rt_list_buf_destroy(&pChannel->BroadcastSendBuf);
    }
    rt_list_buf_destroy(&pChannel->UnconnectedRecvBuf);
    rt_list_buf_destroy_pool(&pChannel->BufferPool);
    rt_memory_free(&pChannel);
}

RT_RESULT MEDIUS_UDP_SECTION(rt_udp_set_buffer_size) rt_udp_set_buffer_size(RT_UDP_ICHANNEL *piChannel, RT_UDP_ICONNECTION *pConnection, RT_U4BYTE which, RT_U4BYTE size)
{
    if (piChannel == 0) {
        return 0xD2F2;
    }
    if (pConnection == 0) {
        return 0xD2F3;
    }
    if (pConnection->State == 0) {
        return 0xD2F3;
    }
    if (size == 0) {
        return 2;
    }
    if (which == 0) {
        return rt_list_buf_resize_buffer(&pConnection->SendBuf, size);
    }
    if (which == 1) {
        return rt_list_buf_resize_buffer(&pConnection->RecvBuf, size);
    }
    return 2;
}

RT_RESULT MEDIUS_UDP_SECTION(rt_udp_set_aggregation_interval) rt_udp_set_aggregation_interval(RT_UDP_ICHANNEL *piChannel, RT_U4BYTE interval)
{
    RT_RESULT result = 0xD2F2;
    if (piChannel != 0) {
        piChannel->AggregationInterval = interval;
        result = 0;
    }
    return result;
}

RT_RESULT MEDIUS_UDP_SECTION(rt_udp_get_buffer_size) rt_udp_get_buffer_size(RT_UDP_ICHANNEL *piChannel, RT_UDP_ICONNECTION *pConnection, RT_U4BYTE which, RT_U4BYTE *pSize)
{
    *pSize = 0;
    if (piChannel == 0) {
        return 0xD2F2;
    }
    if (pConnection == 0) {
        return 0xD2F3;
    }
    if (pConnection->State != 0xD) {
        return 0xD2F3;
    }
    if (which == 0) {
        *pSize = pConnection->SendBuf.nBufSize;
        return 0;
    }
    if (which == 1) {
        *pSize = pConnection->RecvBuf.nBufSize;
        return 0;
    }
    return 2;
}

RT_RESULT MEDIUS_UDP_SECTION(rt_udp_get_aggregation_interval) rt_udp_get_aggregation_interval(RT_UDP_ICHANNEL *piChannel, RT_U4BYTE *pInterval)
{
    *pInterval = 0;
    if (piChannel == 0) {
        return 0xD2F2;
    }
    *pInterval = piChannel->AggregationInterval;
    return 0;
}

RT_RESULT MEDIUS_UDP_SECTION(rt_udp_get_virtual_port) rt_udp_get_virtual_port(RT_UDP_ICONNECTION *pConnection, RT_U2BYTE *pPort)
{
    *pPort = 0;
    if (pConnection == 0) {
        return 0xD2F3;
    }
    *pPort = pConnection->VirtualPort;
    return 0;
}

RT_RESULT MEDIUS_UDP_SECTION(rt_udp_get_buffer_stats) rt_udp_get_buffer_stats(RT_UDP_ICHANNEL *piChannel, RT_UDP_ICONNECTION *pConnection, RT_U4BYTE which, RT_U4BYTE *pSize, RT_U4BYTE *pUsed, RT_U4BYTE *pPercent)
{
    if (piChannel == 0) return 0xD2F2;
    if (pConnection == 0) return 0xD2F3;
    if (pConnection->State != 13) return 0xD2F3;
    if (which == 0) {
        if (pSize) *pSize = pConnection->SendBuf.nBufSize;
        if (pUsed) *pUsed = pConnection->SendBuf.nBufUsed;
        if (pPercent) {
            *pPercent = pConnection->SendBuf.nBufUsed * 100 / pConnection->SendBuf.nBufSize;
            if (*pPercent > 100) *pPercent = 100;
        }
        return 0;
    } else if (which == 1) {
        if (pSize) *pSize = pConnection->RecvBuf.nBufSize;
        if (pUsed) *pUsed = pConnection->RecvBuf.nBufUsed;
        if (pPercent) {
            *pPercent = pConnection->RecvBuf.nBufUsed * 100 / pConnection->RecvBuf.nBufSize;
            if (*pPercent > 100) *pPercent = 100;
        }
        return 0;
    }
    return 2;
}

RT_RESULT MEDIUS_UDP_SECTION(rt_udp_resolve_address) rt_udp_resolve_address(RT_UDP_ICHANNEL *piChannel, RT_UDP_RESOLVE_PARAMS *pParams)
{
    RT_RESULT result;

    if (piChannel == 0) return 0xD2F2;
    if (pParams->pCallback == 0) return 2;
    if (piChannel->bResolving) return 0xD2F4;
    piChannel->pResolveCallback = pParams->pCallback;
    piChannel->pResolveUserData = pParams->pUserData;
    if (piChannel->igd == 0) {
        result = rt_upnp_create(&piChannel->igd, piChannel->iChannel, piChannel->BindPort);
        if (result) return result;
        result = rt_upnp_set_memory_ceiling(piChannel->igd, piChannel->MemoryCeiling);
        if (result) return result;
    }
    result = rt_upnp_uber_resolve(piChannel->igd, pParams->Address, pParams->Port, rt_udp_uber_resolve_cb, piChannel);
    if (result) return result;
    piChannel->bResolving = 1;
    return 0;
}

int MEDIUS_UDP_SECTION(rt_udp_get_resolved_address) rt_udp_get_resolved_address(RT_UDP3_SHARED *ch, void *a, void *b)
{
    int r;
    if (ch == 0)
        return 0xD2F2;
    if (ch->upnp) {
        r = rt_upnp_get_external_address(ch->upnp);
        if (r == 0)
            return r;
        return rt_udp_get_local_address(ch, a, b);
    }
    return rt_udp_get_local_address(ch, a, b);
}

RT_RESULT MEDIUS_UDP_SECTION(rt_udp_get_local_address) rt_udp_get_local_address(RT_UDP_ICHANNEL *piChannel, RT_LINKADDRESS *pIP, RT_U4BYTE *pPort)
{
    if (piChannel == 0) {
        return 0xD2F2;
    }
    *pIP = piChannel->LocalIP;
    *pPort = piChannel->BindPort;
    return 0;
}

RT_RESULT MEDIUS_UDP_SECTION(rt_udp_get_address) rt_udp_get_address(RT_UDP_ICHANNEL *piChannel, RT_UDP_ICONNECTION *pConnection, RT_LINKADDRESS *pIP, RT_U4BYTE *pPort)
{
    RT_LIST_NODE *pNode = 0;
    RT_UDP_RECV_HEADER *pHeader;

    if (piChannel == 0) {
        return 0xD2F2;
    }
    if (pConnection != 0) {
        *pIP = pConnection->DestAddress;
        *pPort = pConnection->DestPort;
    } else {
        if (&piChannel->UnconnectedRecvBuf != 0) {
            pNode = piChannel->UnconnectedRecvBuf.pHead;
        }
        if (pNode == 0) {
            return 3;
        }
        pHeader = (RT_UDP_RECV_HEADER *)(pNode + 1);
        *pIP = pHeader->IPAddress;
        *pPort = pHeader->Port;
    }
    return 0;
}

RT_RESULT MEDIUS_UDP_SECTION(rt_udp_disable_nat_service_heartbeat) rt_udp_disable_nat_service_heartbeat(RT_UDP_ICHANNEL *piChannel)
{
    RT_RESULT result = 0xD2F2;
    if (piChannel != 0) {
        rt_upnp_disable_natservice_heartbeat(piChannel->igd);
        result = 0;
    }
    return result;
}

typedef struct { unsigned long long v __attribute__((packed)); } RT_UNALIGNED_U8;
typedef enum { UDP_SEC_NONE, UDP_SEC_ON } UDP_SEC_E;
RT_UDP_ICONNECTION *rt_udp_find_free_connection(RT_UDP_ICHANNEL *piChannel);
void rt_udp_add_conn_to_list(RT_UDP_ICHANNEL *piChannel, RT_UDP_ICONNECTION *pConnection);

RT_RESULT MEDIUS_UDP_SECTION(rt_udp_connect) rt_udp_connect(RT_UDP_ICHANNEL *piChannel, RT_UDP_CONNECT_PARAMS *pParams, RT_UDP_ICONNECTION **ppConnection)
{
    RT_LINKADDRESS Address;
    RT_U1BYTE Key[0x40];
    RT_U4BYTE Port;
    RT_UDP_ICONNECTION *pConnection;
    RT_UDP_ACK_LIST *pAck;
    RT_RESULT result;
    void *pPool;

    if (ppConnection == 0) return 2;
    *ppConnection = 0;
    if (piChannel == 0) return 0xD2F2;
    if (pParams->m1C == 0) return 2;
    if (pParams->m20 == 0) return 2;
    rt_comm_linkaddress_setnull(&Address);
    Port = 0;
    rt_udp_get_resolved_address((RT_UDP3_SHARED *)piChannel, &Address, &Port);
    if (pParams->Port == Port) {
        if (rt_comm_linkaddress_isequal(Address, pParams->Address)) return 0xD305;
    }
    rt_comm_linkaddress_setnull(&Address);
    Port = 0;
    rt_udp_get_local_address(piChannel, &Address, &Port);
    if (pParams->Port == Port) {
        if (rt_comm_linkaddress_isequal(Address, pParams->Address)) return 0xD305;
    }
    pConnection = rt_udp_find_free_connection(piChannel);
    if (pConnection == 0) return 0xD2F7;
    *ppConnection = pConnection;
    if (pParams->SendBufSize == 0) pParams->SendBufSize = piChannel->nSendBufSize;
    if (pParams->RecvBufSize == 0) pParams->RecvBufSize = piChannel->nRecvBufSize;
    pPool = piChannel->BufferPool;
    if (rt_list_buf_create(&pConnection->SendBuf, pPool, pParams->SendBufSize)) goto fail;
    if (rt_list_buf_create(&pConnection->RecvBuf, pPool, pParams->RecvBufSize)) goto fail;
    result = rt_memory_allocate_init_zero(&pConnection->pAckList, 0x402);
    pAck = pConnection->pAckList;
    if (pAck == 0) goto fail;
    if (result) goto fail;
    pAck->Count = 0;
    pConnection->State = 10;
    pConnection->SendSeq = randomNonZero(0xFFFF);
    pConnection->ConnectionId = randomNonZero(0x3FF);
    {
    register void *ct __asm__("$4"); // fake match: register pinning
    register void *ud __asm__("$5"); // fake match: register pinning
    register int m20 __asm__("$3"); // fake match: register pinning
    register RT_U2BYTE vp __asm__("$6"); // fake match: register pinning
    register void *mm __asm__("$2"); // fake match: register pinning
    register unsigned long long da __asm__("$7"); // fake match: register pinning
    pConnection->DestPort = pParams->Port;
    ct = pConnection->ConnectTime;
    ud = pParams->UserData;
    m20 = pParams->m20;
    vp = pParams->VirtualPort;
    __asm__(""); // fake match: scheduling
    mm = (void *)pParams->m1C;
    pConnection->m7C = m20;
    __asm__(""); // fake match: scheduling
    pConnection->UserData = ud;
    pConnection->VirtualPort = vp;
    __asm__(""); // fake match: scheduling
    da = ((RT_UNALIGNED_U8 *)&pParams->Address)->v;
    ((RT_UNALIGNED_U8 *)&pConnection->DestAddress)->v = da;
    __asm__(""); // fake match: scheduling
    *(void **)&pConnection->m80 = mm;
    ((int (*)(RT_U4BYTE *))rt_time_start)(ct);
    }
    ((int (*)(RT_U4BYTE *))rt_time_start)(pConnection->LastSendTime);
    pConnection->Rto = 500;
    pConnection->LatencyB = 0xFFFE;
    pConnection->LatencyC = 0;
    pConnection->LatencyA = 0;
    pConnection->nPeerID = pParams->nPeerID;
    if (*(UDP_SEC_E *)&piChannel->Security == UDP_SEC_ON) {
        gCryptInterfacePtr->fn54(Key);
        gCryptInterfacePtr->fn2C(-1, pConnection->nKeyIndex, Key);
    }
    if (rt_udp_send_version_exchange(piChannel, (int *)pConnection) != 0) {
fail:
        pConnection->State = 7;
        return 0xD2F7;
    }
    rt_udp_add_conn_to_list(piChannel, pConnection);
    return 0;
}

void MEDIUS_UDP_SECTION(rt_udp_disconnect) rt_udp_disconnect(RT_UDP_ICHANNEL *piChannel, RT_UDP_ICONNECTION *pConnection)
{
    RT_UDP_SUB_HEADER SubHeader;
    RT_DATA_VECTOR Vector;
    RT_UDP_FLAGS_INFO Info;

    if (piChannel == 0) return;
    if (pConnection == 0) return;
    pConnection->m7C = 0;
    pConnection->m80 = 0;
    pConnection->UserData = 0;
    pConnection->m60 = 0;
    if (pConnection->State == 13 || pConnection->State == 4) {
        if (pConnection->State == 13) {
            pConnection->State = 6;
        } else {
            pConnection->State = 5;
        }
        rt_udp_setup_packet_sub_header(piChannel, pConnection, 0x4000, 0, &SubHeader);
        ((RT_U1BYTE *)&Info.nFlags)[0] = ((RT_U1BYTE *)&SubHeader)[0];
        ((RT_U1BYTE *)&Info.nFlags)[1] = ((RT_U1BYTE *)&SubHeader)[1];
        Info.nFlags &= 0xF800;
        if (Info.nFlags & 0x6000) {
            Info.nHeader = 4;
        } else {
            Info.nHeader = 2;
        }
        Vector.nLength = 0;
        Vector.nTotalSize = 0;
        Vector.aData[Vector.nLength].pData = &SubHeader;
        Vector.aData[Vector.nLength].nSize = Info.nHeader;
        Vector.nTotalSize += Info.nHeader;
        Vector.nLength++;
        if (rt_udp_buffer_data_for_send(piChannel, &pConnection->SendBuf, &Vector, 0x2000, 0) != 0) {
            pConnection->SendSeq--;
        }
    } else if (pConnection->State != 0) {
        pConnection->State = 5;
    }
}

void MEDIUS_UDP_SECTION(rt_udp_set_peer_id) rt_udp_set_peer_id(RT_UDP_ICONNECTION *pConnection, RT_U4BYTE nPeerID)
{
    if (pConnection != 0) {
        pConnection->nPeerID = nPeerID;
    }
}

int MEDIUS_UDP_SECTION(rt_udp_send) rt_udp_send(RT_UDP_ICHANNEL *piChannel, RT_UDP_ICONNECTION *pConnection, RT_U2BYTE Flags, RT_DATA_VECTOR *pVector)
{
    unsigned char hdr[16];
    unsigned short type;
    unsigned short size;
    unsigned int pending;
    RT_LIST_NODE *node;
    unsigned short rel;
    RT_LIST_NODE *found = 0;
    int r;

    if (!piChannel) {
        return 0xD2F2;
    }
    if (!pConnection) {
        return 0xD2F3;
    }
    if (pConnection->State != 0xD) {
        return 0xD2F3;
    }
    if (!pVector) {
        return 2;
    }
    if (pVector->nTotalSize == 0 || piChannel->nMaxMsgSize < pVector->nTotalSize) {
        return 2;
    }
    if (piChannel->Security != 1) {
        Flags &= 0x7FFF;
    }
    node = 0;
    if (&pConnection->SendBuf) {
        node = pConnection->SendBuf.pHead;
    }
    if (node) {
        rel = Flags & 0x2000;
        do {
            RT_UDP_SEND_HEADER *info;
            unsigned char *data;
            unsigned int len;
            unsigned int type;

            info = node->nDataSize != 0 ? UDP_NODE_INFO(node) : 0;
            if (info) {
                UDP_NODE_DATA_OFFSET(node, &data);
                if (data) {
                    type = *(unsigned short *)data & 0xF800;
                    len = *(unsigned short *)data & 0x7FF;
                    rt_udp_get_packet_seed(node, &pending);
                    if (info->nSent == 0 && (info->ProtocolFlags & 0x8000) && pending == 0 && !(type & 0x1000)) {
                        if (found && rel && (type & 0x2000)) {
                            found = 0;
                        }
                        if (!((type ^ Flags) & 0xF000) && !found && !(piChannel->nMaxMsgSize < len + pVector->nTotalSize)) {
                            found = node;
                        }
                    }
                }
            }
            node = node->next;
        } while (node);
    }
    if (found) {
        r = rt_udp_append_data_to_packet(piChannel, &pConnection->SendBuf, Flags, found, pVector);
        if (r) {
            return r;
        }
    } else {
        rt_udp_setup_packet_sub_header(piChannel, pConnection, Flags, pVector->nTotalSize, (RT_UDP_SUB_HEADER *)hdr);
        ((unsigned char *)&type)[0] = hdr[0];
        ((unsigned char *)&type)[1] = hdr[1];
        type &= 0xF800;
        UDP_HEADER_SIZE(&size, &type);
        if (pVector->nLength < 8) {
            pVector->aData[pVector->nLength].pData = hdr;
            pVector->aData[pVector->nLength].nSize = size;
            pVector->nTotalSize += size;
            pVector->nLength++;
        }
        r = rt_udp_buffer_data_for_send(piChannel, &pConnection->SendBuf, pVector, 0x8000, 0);
        pVector->nLength--;
        pVector->nTotalSize -= pVector->aData[pVector->nLength].nSize;
        if (r && (Flags & 0x4000)) {
            pConnection->SendSeq--;
            return r;
        }
    }
    if (Flags & 0x1000) {
        pConnection->nCriticalPending++;
    }
    return 0;
}

RT_RESULT MEDIUS_UDP_SECTION(rt_udp_send_list) rt_udp_send_list(RT_UDP_ICHANNEL *piChannel, RT_UDP_ICONNECTION **ppConns, int nConns, RT_U2BYTE Flags, RT_DATA_VECTOR *pVector)
{
    RT_DATA_VECTOR Vector;
    RT_UDP_SUB_HEADER SubHeader;
    RT_U2BYTE nFlags, nHeader;
    RT_U4BYTE Seed = 0;
    RT_U4BYTE bSeq;
    RT_U4BYTE bCount;
    int j;
    int off;
    RT_RESULT result;
    RT_U2BYTE *pFlg = &nFlags;
    RT_U2BYTE *pHdr = &nHeader;

    if (piChannel == 0) return 0xD2F2;
    if (ppConns == 0) return 2;
    if (nConns == 0) return 2;
    if (pVector == 0 || pVector->nTotalSize == 0 || piChannel->nMaxMsgSize < pVector->nTotalSize) return 2;
    if (piChannel->Security != 1) Flags &= 0x7FFF;
    if (Flags & 0x8000) {
        off = 0;
        for (j = pVector->nLength - 1; j >= 0; j--) {
            memcpy(piChannel->pScratchBuf + off, pVector->aData[j].pData, pVector->aData[j].nSize);
            off += pVector->aData[j].nSize;
        }
        Seed = (*(int (**)(int, int, void *, RT_U4BYTE))((char *)gCryptInterfacePtr + 0x3C))(-1, 0xFFFE, piChannel->pScratchBuf, pVector->nTotalSize);
        Vector.nLength = 0;
        Vector.nTotalSize = 0;
        Vector.aData[Vector.nLength].pData = piChannel->pScratchBuf;
        Vector.aData[Vector.nLength].nSize = pVector->nTotalSize;
        Vector.nTotalSize += pVector->nTotalSize;
        Vector.nLength++;
    } else {
        Vector = *pVector;
    }
    for (j = 0; j < nConns; j++) {
        if (ppConns[j] == 0) continue;
        if (ppConns[j]->State == 13) {
            rt_udp_setup_packet_sub_header(piChannel, ppConns[j], Flags, Vector.nTotalSize, &SubHeader);
            ((RT_U1BYTE *)&nFlags)[0] = ((RT_U1BYTE *)&SubHeader)[0];
            ((RT_U1BYTE *)&nFlags)[1] = ((RT_U1BYTE *)&SubHeader)[1];
            nFlags &= 0xF800;
            if (nFlags & 0x6000) {
                nHeader = 4;
            } else {
                nHeader = 2;
            }
            if (Vector.nLength < 8) {
                Vector.aData[Vector.nLength].pData = &SubHeader;
                Vector.aData[Vector.nLength].nSize = nHeader;
                Vector.nTotalSize += nHeader;
                Vector.nLength++;
            }
            result = rt_udp_buffer_data_for_send(piChannel, &ppConns[j]->SendBuf, &Vector, 0x8000, Seed);
            Vector.nLength--;
            Vector.nTotalSize -= Vector.aData[Vector.nLength].nSize;
            if (result != 0 && (RT_U2BYTE)(Flags & 0x4000)) {
                ppConns[j]->SendSeq--;
                return result;
            }
            if ((RT_U2BYTE)(Flags & 0x1000)) (*(RT_U4BYTE *)((char *)ppConns[j] + 0x6C))++;
        }
    }
    return 0;
}

RT_RESULT MEDIUS_UDP_SECTION(rt_udp_send_unconnected) rt_udp_send_unconnected(RT_UDP_ICHANNEL *piChannel, RT_LINKADDRESS Address, RT_U4BYTE Port, RT_DATA_VECTOR *pVector)
{
    RT_UDP_SUB_HEADER *pSubHeader;
    RT_U2BYTE nFlags;
    RT_U2BYTE nHeader;
    RT_U1BYTE *pDest;
    int nBytesSent;
    int i;

    nBytesSent = 0;
    if (piChannel == 0) return 0xD2F2;
    if (rt_comm_linkaddress_isnull(Address)) return 2;
    if (Port == 0) return 2;
    if (pVector == 0 || pVector->nTotalSize == 0 || pVector->nTotalSize > piChannel->nMaxMsgSize) return 2;
    *(RT_U2BYTE *)piChannel->pScratchBuf = 0x81C3;
    pSubHeader = (RT_UDP_SUB_HEADER *)(piChannel->pScratchBuf + 2);
    pSubHeader->FlagsAndPayloadSize = pVector->nTotalSize & 0x7FF;
    ((RT_U1BYTE *)&nFlags)[0] = ((RT_U1BYTE *)pSubHeader)[0];
    ((RT_U1BYTE *)&nFlags)[1] = ((RT_U1BYTE *)pSubHeader)[1];
    nFlags &= 0xF800;
    if (nFlags & 0x6000) {
        *(RT_U2BYTE *)&nHeader = 4;
    } else {
        *(RT_U2BYTE *)&nHeader = 2;
    }
    *(RT_U2BYTE *)&pSubHeader->Seq = 0;
    pDest = piChannel->pScratchBuf + nHeader + 2;
    for (i = pVector->nLength - 1; i >= 0; i--) {
        if (pVector->aData[i].pData != 0 && pVector->aData[i].nSize != 0) {
            memcpy(pDest, pVector->aData[i].pData, pVector->aData[i].nSize);
            pDest += pVector->aData[i].nSize;
        }
    }
    return rt_comm_send_to(piChannel->iChannel, Address, Port, piChannel->pScratchBuf, nHeader + pVector->nTotalSize + 2, &nBytesSent);
}

typedef struct {
    RT_U2BYTE nPayload;
    RT_U2BYTE nFlags;
    RT_U2BYTE nHeader;
    RT_U2BYTE nNewHeader;
} RT_UDP_BCAST_INFO;

RT_RESULT MEDIUS_UDP_SECTION(rt_udp_broadcast) rt_udp_broadcast(RT_UDP_ICHANNEL *piChannel, RT_U2BYTE Flags, RT_DATA_VECTOR *pVector)
{
    RT_UDP_BCAST_INFO Info;
    RT_UDP_SUB_HEADER SubHeader;
    RT_U2BYTE nSubFlags;
    RT_LIST_BUF *pListBuf;
    RT_LIST_NODE *pNode;
    RT_UDP_SUB_HEADER *pSubHeader;
    RT_RESULT result;
    int n;

    Info.nNewHeader = 0;
    if (piChannel == 0) return 0xD2F2;
    if (pVector == 0 || pVector->nTotalSize == 0 || piChannel->nMaxMsgSize < pVector->nTotalSize) return 2;
    if (Flags & 0x4000) return 2;
    Flags &= 0x7FFF;
    if (piChannel->BroadcastSendBuf.pBuf == 0) return 0;
    if (Flags & 0x1000)
        piChannel->BroadcastLatencyCriticalPending = 1;
    pListBuf = &piChannel->BroadcastSendBuf;
    pNode = rt_list_buf_get_tail(pListBuf);
    if (pNode) {
        pSubHeader = PACKET_SUB_HEADER(pNode);
        ((RT_U1BYTE *)&Info.nPayload)[0] = ((RT_U1BYTE *)pSubHeader)[0];
        ((RT_U1BYTE *)&Info.nPayload)[1] = ((RT_U1BYTE *)pSubHeader)[1];
        Info.nPayload &= 0x7FF;
        ((RT_U1BYTE *)&Info.nFlags)[0] = ((RT_U1BYTE *)pSubHeader)[0];
        ((RT_U1BYTE *)&Info.nFlags)[1] = ((RT_U1BYTE *)pSubHeader)[1];
        Info.nFlags &= 0xF800;
        if (Info.nFlags & 0x6000) {
            *(RT_U2BYTE *)&Info.nHeader = 4;
        } else {
            *(RT_U2BYTE *)&Info.nHeader = 2;
        }
        Info.nNewHeader = (Flags & 0x6000) ? 4 : 2;
        if (pNode->nDataSize != 0 && Info.nHeader < pNode->nDataSize && Info.nHeader >= Info.nNewHeader
            && piChannel->nMaxMsgSize >= Info.nPayload + pVector->nTotalSize + Info.nHeader) {
            result = rt_udp_append_data_to_packet(piChannel, pListBuf, Flags, pNode, pVector);
            if (result) return result;
            do { } while (0);
        }
        goto out;
    }
    rt_udp_setup_packet_sub_header(piChannel, 0, Flags, pVector->nTotalSize, &SubHeader);
    ((RT_U1BYTE *)&nSubFlags)[0] = ((RT_U1BYTE *)&SubHeader)[0];
    ((RT_U1BYTE *)&nSubFlags)[1] = ((RT_U1BYTE *)&SubHeader)[1];
    nSubFlags &= 0xF800;
    if (nSubFlags & 0x6000) {
        *(RT_U2BYTE *)&Info.nHeader = 4;
    } else {
        *(RT_U2BYTE *)&Info.nHeader = 2;
    }
    n = pVector->nLength;
    if (n < 8) {
        pVector->aData[n].nSize = Info.nHeader;
        pVector->aData[n].pData = &SubHeader;
        pVector->nTotalSize += Info.nHeader;
        pVector->nLength++;
    }
    result = rt_udp_buffer_data_for_send(piChannel, pListBuf, pVector, Flags, 0);
    if (result) return result;
    pVector->nLength--;
    pVector->nTotalSize -= pVector->aData[pVector->nLength].nSize;
out:
    return 0;
}

RT_RESULT MEDIUS_UDP_SECTION(rt_udp_listen) rt_udp_listen(RT_UDP_ICHANNEL *piChannel, RT_U4BYTE bListen)
{
    RT_RESULT result = 2;
    if (piChannel != 0) {
        piChannel->bListening = bListen;
        result = 0;
    }
    return result;
}

int MEDIUS_UDP_SECTION(rt_udp_accept) rt_udp_accept(void *a, int *conn)
{
    if (a == 0)
        return 2;
    if (conn == 0)
        return 0xD2F3;
    if (*conn != 8)
        return 0xD2F4;
    *conn = 9;
    if (rt_udp_send_version_exchange(a, conn) != 0) {
        *conn = 7;
        return 0xD2F7;
    }
    return 0;
}

RT_RESULT MEDIUS_UDP_SECTION(rt_udp_deny) rt_udp_deny(RT_UDP_ICHANNEL *piChannel, RT_UDP_ICONNECTION *pConnection)
{
    if (piChannel == 0) {
        return 2;
    }
    if (pConnection == 0) {
        return 0xD2F3;
    }
    if (pConnection->State != 8) {
        return 0xD2F4;
    }
    pConnection->State = 5;
    rt_udp_send_reset(piChannel, pConnection);
    return 0;
}

RT_RESULT MEDIUS_UDP_SECTION(rt_udp_pre_accept) rt_udp_pre_accept(RT_UDP_ICHANNEL *piChannel, RT_UDP_CONNECT_PARAMS *pParams, RT_UDP_ICONNECTION **ppConnection)
{
    RT_UDP_ICONNECTION *pConnection;
    RT_U4BYTE i;
    RT_RESULT result;

    *ppConnection = 0;
    if (piChannel == 0) return 0xD2F2;
    pConnection = piChannel->iConnection;
    for (i = 0; i < piChannel->nConnections; i++, pConnection++) {
        if (pConnection->State == 8
            && rt_comm_linkaddress_isequal(pConnection->DestAddress, pParams->Address)
            && pConnection->DestPort == pParams->Port
            && pConnection->VirtualPort == pParams->VirtualPort) {
            RT_U4BYTE nPeerID = pParams->nPeerID;
            RT_U4BYTE a = pParams->m1C;
            RT_U4BYTE b = pParams->m20;
            RT_U4BYTE ud = *(RT_U4BYTE *)&pParams->UserData;
            *ppConnection = pConnection;
            pConnection->nPeerID = nPeerID;
            pConnection->m80 = a;
            pConnection->m7C = b;
            *(RT_U4BYTE *)&pConnection->UserData = ud;
            return rt_udp_accept(piChannel, (int *)pConnection);
        }
    }
    result = rt_udp_connect(piChannel, pParams, ppConnection);
    if (result == 0) {
        (*ppConnection)->ConnectionId = 0;
    }
    return result;
}

RT_RESULT MEDIUS_UDP_SECTION(rt_udp_event_process) rt_udp_event_process(RT_UDP_ICHANNEL *piChannel)
{
    RT_UDP_ICONNECTION *pConnection;
    RT_U2BYTE Packet[3];
    RT_U4BYTE nElapsed;
    int nBytesSent;
    RT_RESULT result;

    nBytesSent = 0;
    if (piChannel == 0) return 0xD2F2;
    pConnection = piChannel->pConnList;
    while (pConnection != 0) {
        if (pConnection->State != 0) {
            result = rt_udp_send_messages(piChannel, pConnection);
            if (result != 0) return result;
        }
        if (pConnection->State == 13) {
            rt_time_elapsed(pConnection->LastSendTime, &nElapsed);
            if (nElapsed > 2000) {
                memset(Packet, 0, 6);
                Packet[0] |= pConnection->ConnectionId & 0x3FF;
                rt_comm_send_to(piChannel->iChannel, pConnection->DestAddress, pConnection->DestPort, Packet, 6, &nBytesSent);
                rt_time_get_time_stamp(pConnection->LastSendTime);
            }
        }
        pConnection = pConnection->next;
    }
    if (piChannel->BroadcastSendBuf.pBuf != 0) {
        rt_time_elapsed(piChannel->LastBroadcastTime, &nElapsed);
        if (nElapsed >= piChannel->AggregationInterval || piChannel->BroadcastLatencyCriticalPending != 0) {
            result = rt_udp_send_broadcasts(piChannel);
            if (result != 0) return result;
            rt_time_start(piChannel->LastBroadcastTime);
            piChannel->BroadcastLatencyCriticalPending = 0;
        }
    }
    rt_comm_update();
    return rt_udp_receive_messages(piChannel);
}

RT_RESULT rt_upnp_update(void *igd);
void rt_udp_del_conn_from_list(RT_UDP_ICHANNEL *piChannel, RT_UDP_ICONNECTION *pConnection);
typedef void (*RT_UDP_RECV_CB)(RT_UDP_ICHANNEL *piChannel, RT_UDP_ICONNECTION *pConnection, RT_U1BYTE *pData, RT_U2BYTE nLength, RT_U4BYTE nPeerID, RT_U4BYTE Seed, void *pUserData);
typedef void (*RT_UDP_EVENT_CB)(RT_UDP_ICHANNEL *piChannel, RT_UDP_ICONNECTION *pConnection, int Event, RT_U4BYTE a, void *pUserData);
typedef void (*RT_UDP_UNCONN_CB)(RT_UDP_ICHANNEL *piChannel, RT_LINKADDRESS Address, RT_U4BYTE Port, RT_U1BYTE *pData, RT_U2BYTE nLength, RT_U4BYTE pUserData);

RT_RESULT MEDIUS_UDP_SECTION(rt_udp_event_check) rt_udp_event_check(RT_UDP_ICHANNEL *piChannel)
{
    RT_U2BYTE Packet[3];
    RT_U2BYTE nFlags;
    RT_U2BYTE nHeader;
    RT_U2BYTE nPayload = 0;
    RT_U2BYTE nFlags2;
    RT_U2BYTE nHeader2;
    RT_U2BYTE nPayload2;
    RT_U4BYTE nElapsed;
    int nBytesSent;
    RT_U4BYTE Seed;
    RT_UDP_ICONNECTION *pConnection;
    RT_UDP_ICONNECTION *pFree = 0;
    RT_LIST_NODE *pNode;
    RT_LIST_NODE *pNext;
    RT_LIST_NODE *pRemove;
    RT_UDP_SUB_HEADER *pSubHeader;
    RT_UDP_RECV_HEADER *pRecvHeader;
    RT_U1BYTE *pData;
    int bNotify;
    int Event = -1;
    int bOk;
    RT_RESULT result;

    Seed = 0;
    nBytesSent = 0;
    if (piChannel == 0) return 0xD2F2;
    if (piChannel->igd != 0) rt_upnp_update(piChannel->igd);
    if (piChannel->bResolving != 0) return 0;
    if (piChannel->BroadcastSendBuf.pBuf != 0) {
        rt_time_elapsed(piChannel->LastBroadcastTime, &nElapsed);
        if (nElapsed >= piChannel->AggregationInterval || piChannel->BroadcastLatencyCriticalPending != 0) {
            result = rt_udp_send_broadcasts(piChannel);
            if (result != 0) return result;
            rt_time_start(piChannel->LastBroadcastTime);
            piChannel->BroadcastLatencyCriticalPending = 0;
        }
    }
    rt_comm_update();
    result = rt_udp_receive_messages(piChannel);
    if (result != 0) return result;
    pConnection = piChannel->pConnList;
    while (pConnection != 0) {
        if (pConnection->State != 0) {
            result = rt_udp_send_messages(piChannel, pConnection);
            if (result != 0) return result;
        }
        bNotify = 0;
        switch (pConnection->State) {
        case 0:
        case 1:
        case 11:
            break;
        case 2:
            bNotify = 1;
            Event = 3;
            break;
        case 3:
            rt_list_buf_clear(&pConnection->SendBuf);
            bNotify = 1;
            Event = 2;
            break;
        case 4:
            bNotify = 1;
            Event = 4;
            break;
        case 5:
            rt_time_elapsed(pConnection->ConnectTime, &nElapsed);
            if (nElapsed != 0) {
                rt_list_buf_destroy(&pConnection->SendBuf);
                rt_list_buf_destroy(&pConnection->RecvBuf);
                rt_memory_free(&pConnection->pAckList);
                if (gCryptInterfacePtr != 0) {
                    gCryptInterfacePtr->fn50(-1, pConnection->nKeyIndex);
                }
                pFree = pConnection;
            }
            break;
        case 6:
            rt_time_elapsed(pConnection->ConnectTime, &nElapsed);
            if (nElapsed > 2000) pConnection->State = 5;
            break;
        case 7:
            pConnection->State = 5;
            bNotify = 1;
            Event = 5;
            break;
        case 8:
            bNotify = 1;
            Event = 0;
            break;
        case 9:
        case 10:
            rt_time_elapsed(pConnection->ConnectTime, &nElapsed);
            if (nElapsed > 30000) pConnection->State = 3;
            break;
        case 12:
            pConnection->State = 13;
            bNotify = 1;
            Event = 1;
            break;
        case 13:
            rt_time_elapsed(pConnection->LastSendTime, &nElapsed);
            if (nElapsed > 2000) {
                memset(Packet, 0, 6);
                Packet[0] |= pConnection->ConnectionId & 0x3FF;
                rt_comm_send_to(piChannel->iChannel, pConnection->DestAddress, pConnection->DestPort, Packet, 6, &nBytesSent);
                rt_time_get_time_stamp(pConnection->LastSendTime);
            }
            rt_time_elapsed(pConnection->ConnectTime, &nElapsed);
            if (pConnection->InactivityTimeout < nElapsed) {
                pConnection->State = 3;
                break;
            }
            pNode = (&pConnection->RecvBuf) ? pConnection->RecvBuf.pHead : 0;
            if (pNode) do {
                pRemove = 0;
                if (pNode->nDataSize != 0) {
                    nPayload = 0;
                    pSubHeader = (RT_UDP_SUB_HEADER *)(pNode ? (RT_U1BYTE *)(pNode + 1) : 0);
                    bOk = 0;
                    if (pSubHeader->FlagsAndPayloadSize & 0x4000) {
                        if (rt_udp_get_sequence_id(pSubHeader) == pConnection->RecvSeqB + 1) {
                            bOk = 1;
                            pConnection->RecvSeqB = rt_udp_get_sequence_id(pSubHeader);
                            if (pConnection->RecvSeqB == 0xFFFF) pConnection->RecvSeqB = 0;
                        }
                    } else {
                        bOk = 1;
                    }
                    if (bOk) {
                        ((RT_U1BYTE *)&nFlags)[0] = ((RT_U1BYTE *)pSubHeader)[0];
                        ((RT_U1BYTE *)&nFlags)[1] = ((RT_U1BYTE *)pSubHeader)[1];
                        nFlags &= 0xF800;
                        if (nFlags & 0x6000) {
                            *(RT_U2BYTE *)&nHeader = 4;
                        } else {
                            *(RT_U2BYTE *)&nHeader = 2;
                        }
                        ((RT_U1BYTE *)&nPayload)[0] = ((RT_U1BYTE *)pSubHeader)[0];
                        ((RT_U1BYTE *)&nPayload)[1] = ((RT_U1BYTE *)pSubHeader)[1];
                        nPayload &= 0x7FF;
                        pData = (RT_U1BYTE *)pSubHeader + nHeader;
                        __builtin_memcpy(&Seed, pData + nPayload, 4);
                        if (pConnection->m7C != 0) {
                            ((RT_UDP_RECV_CB)pConnection->m7C)(piChannel, pConnection, pData, nPayload, pConnection->nPeerID, Seed, pConnection->UserData);
                        }
                        pRemove = pNode;
                    }
                }
                pNode = pNode->next;
                if (pRemove) rt_list_buf_remove(&pConnection->RecvBuf, pRemove);
            } while (pNode);
            break;
        }
        if (bNotify) {
            if (pConnection->m80 != 0) {
                ((RT_UDP_EVENT_CB)pConnection->m80)(piChannel, pConnection, Event, pConnection->m4, pConnection->UserData);
            } else {
                pConnection->State = 5;
            }
        }
        pConnection = pConnection->next;
        if (pFree) {
            rt_udp_del_conn_from_list(piChannel, pFree);
            memset(pFree, 0, 0x90);
        }
    }
    pNode = (&piChannel->UnconnectedRecvBuf) ? piChannel->UnconnectedRecvBuf.pHead : 0;
    if (pNode) do {
        pRemove = 0;
        if (pNode && pNode->nDataSize != 0) {
            nPayload2 = 0;
            pRecvHeader = (RT_UDP_RECV_HEADER *)(pNode + 1);
            pSubHeader = (RT_UDP_SUB_HEADER *)(pRecvHeader + 1);
            ((RT_U1BYTE *)&nFlags2)[0] = ((RT_U1BYTE *)pSubHeader)[0];
            ((RT_U1BYTE *)&nFlags2)[1] = ((RT_U1BYTE *)pSubHeader)[1];
            nFlags2 &= 0xF800;
            if (nFlags2 & 0x6000) {
                *(RT_U2BYTE *)&nHeader2 = 4;
            } else {
                *(RT_U2BYTE *)&nHeader2 = 2;
            }
            ((RT_U1BYTE *)&nPayload2)[0] = ((RT_U1BYTE *)pSubHeader)[0];
            ((RT_U1BYTE *)&nPayload2)[1] = ((RT_U1BYTE *)pSubHeader)[1];
            nPayload2 &= 0x7FF;
            pRemove = pNode;
            ((RT_UDP_UNCONN_CB)piChannel->Field2C)(piChannel, pRecvHeader->IPAddress, pRecvHeader->Port, (RT_U1BYTE *)pSubHeader + nHeader2, nPayload2, piChannel->Field38);
        }
        pNext = pNode ? pNode->next : 0;
        pNode = pNext;
        if (pRemove) rt_list_buf_remove(&piChannel->UnconnectedRecvBuf, pRemove);
    } while (pNext);
    return 0;
}

void MEDIUS_UDP_SECTION(rt_udp_add_conn_to_list) rt_udp_add_conn_to_list(RT_UDP_ICHANNEL *piChannel, RT_UDP_ICONNECTION *pConnection)
{
    pConnection->next = piChannel->pConnList;
    piChannel->pConnList = pConnection;
}

void MEDIUS_UDP_SECTION(rt_udp_del_conn_from_list) rt_udp_del_conn_from_list(RT_UDP_ICHANNEL *piChannel, RT_UDP_ICONNECTION *pConnection)
{
    RT_UDP_ICONNECTION *pCurrent;

    if (piChannel->pConnList == pConnection) {
        piChannel->pConnList = pConnection->next;
    } else {
        pCurrent = piChannel->pConnList;
        while (pCurrent) {
            if (pConnection == pCurrent->next) {
                pCurrent->next = pConnection->next;
                break;
            }
            pCurrent = pCurrent->next;
        }
    }
}

RT_UDP_ICONNECTION *MEDIUS_UDP_SECTION(rt_udp_find_free_connection) rt_udp_find_free_connection(RT_UDP_ICHANNEL *piChannel)
{
    RT_U4BYTE i;
    RT_UDP_ICONNECTION *pConnection = piChannel->iConnection;

    for (i = 0; i < piChannel->nConnections; i++, pConnection++) {
        if (pConnection->State == 0) {
            memset(pConnection, 0, sizeof(RT_UDP_ICONNECTION));
            pConnection->nKeyIndex = i;
            pConnection->InactivityTimeout = mediusUdpInactivityTimeout;
            return pConnection;
        }
    }
    return 0;
}

void MEDIUS_UDP_SECTION(rt_udp_setup_packet_sub_header) rt_udp_setup_packet_sub_header(RT_UDP_ICHANNEL *piChannel, RT_UDP_ICONNECTION *pConnection, RT_U2BYTE Flags, RT_U4BYTE nPayload, RT_UDP_SUB_HEADER *pSubHeader)
{
    memset(pSubHeader, 0, sizeof(RT_UDP_SUB_HEADER));
    pSubHeader->FlagsAndPayloadSize = (Flags & 0xF800) | (nPayload & 0x7FF);
    if (Flags & 0x4000) {
        if (pConnection) {
            *(RT_U2BYTE *)&pSubHeader->Seq = pConnection->SendSeq;
            pConnection->SendSeq++;
            if (pConnection->SendSeq == 0) pConnection->SendSeq++;
        }
    } else if (Flags & 0x2000) {
        *(RT_U2BYTE *)&pSubHeader->Seq = piChannel->SendSeq;
        piChannel->SendSeq++;
        if (piChannel->SendSeq == 0) piChannel->SendSeq++;
    } else {
        *(RT_U2BYTE *)&pSubHeader->Seq = 0;
    }
}

RT_RESULT MEDIUS_UDP_SECTION(rt_udp_buffer_data_for_send) rt_udp_buffer_data_for_send(RT_UDP_ICHANNEL *piChannel, RT_LIST_BUF *pListBuf, RT_DATA_VECTOR *pVector, RT_U2BYTE Flags, RT_U4BYTE Seed)
{
    RT_UDP_SEND_HEADER Header;
    RT_DATA_VECTOR Vector;
    int i;
    RT_RESULT result;

    memset(&Header, 0, sizeof(RT_UDP_SEND_HEADER));
    Header.ProtocolFlags = Flags;
    if (pVector->nLength < 8) {
        pVector->aData[pVector->nLength].pData = &Header;
        pVector->aData[pVector->nLength].nSize = sizeof(RT_UDP_SEND_HEADER);
        pVector->nTotalSize += sizeof(RT_UDP_SEND_HEADER);
        pVector->nLength++;
    }
    Vector.nLength = 0;
    Vector.nTotalSize = 0;
    Vector.aData[Vector.nLength].pData = &Seed;
    Vector.aData[Vector.nLength].nSize = 4;
    Vector.nTotalSize += 4;
    Vector.nLength++;
    for (i = 0; i < pVector->nLength; i++) {
        if (Vector.nLength < 8) {
            Vector.aData[Vector.nLength].pData = pVector->aData[i].pData;
            Vector.aData[Vector.nLength].nSize = pVector->aData[i].nSize;
            Vector.nTotalSize += pVector->aData[i].nSize;
            Vector.nLength++;
        }
    }
    pVector->nLength--;
    pVector->nTotalSize -= pVector->aData[pVector->nLength].nSize;
    result = rt_list_buf_insert(pListBuf, rt_list_buf_get_tail(pListBuf), &Vector);
    return result == 0 ? 0 : 3;
}

RT_RESULT MEDIUS_UDP_SECTION(rt_udp_append_data_to_packet) rt_udp_append_data_to_packet(RT_UDP_ICHANNEL *piChannel, RT_LIST_BUF *pListBuf, RT_U2BYTE Flags, RT_LIST_NODE *pNode, RT_DATA_VECTOR *pVector)
{
    RT_RESULT result;
    RT_U2BYTE nPayload = PACKET_SUB_HEADER(pNode)->FlagsAndPayloadSize & 0x7FF;
    RT_UDP_SUB_HEADER *pSubHeader;

    result = rt_list_buf_append_data(pListBuf, &pNode, pVector, (pNode ? pNode->nDataSize : 0) - 4);
    if (result != 0) {
        return result;
    }
    pSubHeader = PACKET_SUB_HEADER(pNode);
    pSubHeader->FlagsAndPayloadSize = (pSubHeader->FlagsAndPayloadSize & 0xF800) | ((nPayload + pVector->nTotalSize) & 0x7FF) | (Flags & 0xF800);
    rt_udp_set_packet_seed(pNode, 0);
    return 0;
}

RT_RESULT MEDIUS_UDP_SECTION(rt_udp_get_packet_seed) rt_udp_get_packet_seed(RT_LIST_NODE *pNode, RT_U4BYTE *pSeed)
{
    RT_UDP_SUB_HEADER *pSubHeader = PACKET_SUB_HEADER(pNode);
    RT_UDP_PACKET_INFO Info;

    ((RT_U1BYTE *)&Info.nPayload)[0] = ((RT_U1BYTE *)pSubHeader)[0];
    ((RT_U1BYTE *)&Info.nPayload)[1] = ((RT_U1BYTE *)pSubHeader)[1];
    Info.nPayload &= 0x7FF;
    ((RT_U1BYTE *)&Info.nFlags)[0] = ((RT_U1BYTE *)pSubHeader)[0];
    ((RT_U1BYTE *)&Info.nFlags)[1] = ((RT_U1BYTE *)pSubHeader)[1];
    Info.nFlags &= 0xF800;
    if (Info.nFlags & 0x6000) {
        Info.nHeader = 4;
    } else {
        Info.nHeader = 2;
    }
    if (pNode && Info.nHeader + Info.nPayload < pNode->nDataSize) {
        *(RT_UDP_SEED *)pSeed = *(RT_UDP_SEED *)((RT_U1BYTE *)pNode + pNode->nDataSize + 4);
        return 0;
    }
    *pSeed = 0;
    return 0;
}

RT_RESULT MEDIUS_UDP_SECTION(rt_udp_set_packet_seed) rt_udp_set_packet_seed(RT_LIST_NODE *pNode, RT_U4BYTE Seed)
{
    RT_UDP_SUB_HEADER *pSubHeader = PACKET_SUB_HEADER(pNode);
    RT_U2BYTE nPayload;
    RT_U2BYTE nFlags;
    RT_U2BYTE nHeader;

    ((RT_U1BYTE *)&nPayload)[0] = ((RT_U1BYTE *)pSubHeader)[0];
    ((RT_U1BYTE *)&nPayload)[1] = ((RT_U1BYTE *)pSubHeader)[1];
    nPayload &= 0x7FF;
    ((RT_U1BYTE *)&nFlags)[0] = ((RT_U1BYTE *)pSubHeader)[0];
    ((RT_U1BYTE *)&nFlags)[1] = ((RT_U1BYTE *)pSubHeader)[1];
    nFlags &= 0xF800;
    if (nFlags & 0x6000) {
        *(RT_U2BYTE *)&nHeader = 4;
    } else {
        *(RT_U2BYTE *)&nHeader = 2;
    }
    if (pNode && nHeader + nPayload < pNode->nDataSize) {
        *(RT_UDP_SEED *)((RT_U1BYTE *)pNode + pNode->nDataSize + 4) = *(RT_UDP_SEED *)&Seed;
    }
    return 0;
}

typedef struct {
    RT_U2BYTE Flags;
} RT_UDP_PACKET_HEADER;
RT_RESULT rt_comm_vsend_to(void *CID, RT_LINKADDRESS addr, RT_U4BYTE port, RT_DATA_VECTOR *pVector, RT_U4BYTE *pnBytesSent);
RT_RESULT rt_udp_get_packet_seed(RT_LIST_NODE *pNode, RT_U4BYTE *pSeed);
void rt_udp_remove_non_delivery_critical_packets(RT_LIST_BUF *pListBuf, RT_DATA_VECTOR *pVector);

RT_RESULT MEDIUS_UDP_SECTION(rt_udp_send_messages) rt_udp_send_messages(RT_UDP_ICHANNEL *piChannel, RT_UDP_ICONNECTION *pConnection)
{
    RT_DATA_VECTOR Vector;
    RT_DATA_VECTOR NonCritical;
    RT_U2BYTE nFlags;
    RT_U2BYTE nHeader;
    RT_U2BYTE nPayload = 0;
    RT_U2BYTE nSubFlags;
    RT_U2BYTE nSubHeader;
    RT_U4BYTE nElapsed;
    RT_UDP_PACKET_HEADER Header;
    RT_U4BYTE nResendElapsed;
    RT_U4BYTE Seed = 0;
    RT_U4BYTE nBytesSent = 0;
    RT_LIST_NODE *pNode;
    RT_UDP_SEND_HEADER *pSendHeader;
    RT_UDP_SUB_HEADER *pSubHeader;
    RT_UDP_ACK_LIST *pAckList;
    RT_U1BYTE *pData;
    RT_U4BYTE nSize;
    int bResend;
    RT_RESULT result;

    Header.Flags = pConnection->ConnectionId & 0x3FF;
    NonCritical.nLength = 0;
    NonCritical.nTotalSize = 0;
    rt_time_elapsed(pConnection->LastSendTime, &nElapsed);
    if (nElapsed <= piChannel->AggregationInterval && pConnection->nCriticalPending == 0) return 0;
    pAckList = pConnection->pAckList;
    if (pAckList == 0) return 3;
    pNode = (&pConnection->SendBuf) ? pConnection->SendBuf.pHead : 0;
    if (pAckList->Count != 0) Header.Flags |= 0x4000;
    Vector.nLength = 0;
    Vector.nTotalSize = 0;
    Vector.aData[Vector.nLength].pData = &Header;
    Vector.aData[Vector.nLength].nSize = 2;
    Vector.nTotalSize += 2;
    Vector.nLength++;
    if (pAckList->Count != 0 && Vector.nLength < 8) {
        Vector.aData[Vector.nLength].pData = pAckList;
        Vector.aData[Vector.nLength].nSize = pAckList->Count * 2 + 2;
        Vector.nTotalSize += pAckList->Count * 2 + 2;
        Vector.nLength++;
    }
    while (pNode) {
        pSendHeader = pNode->nDataSize ? (RT_UDP_SEND_HEADER *)(pNode ? (RT_U1BYTE *)(pNode + 1) : 0) : 0;
        if (pSendHeader) {
            bResend = 0;
            if (pSendHeader->nSent != 0) {
                rt_time_elapsed(pSendHeader->SendTime, &nResendElapsed);
                bResend = 1;
                if (pConnection->Rto * pSendHeader->nSent >= nResendElapsed) goto next;
            }
            Header.Flags |= pSendHeader->ProtocolFlags;
            pSubHeader = PACKET_SUB_HEADER(pNode);
            ((RT_U1BYTE *)&nFlags)[0] = ((RT_U1BYTE *)pSubHeader)[0];
            ((RT_U1BYTE *)&nFlags)[1] = ((RT_U1BYTE *)pSubHeader)[1];
            nFlags &= 0xF800;
            if (nFlags & 0x6000) {
                register RT_U2BYTE h __asm__("$2") = 4; // fake match: register pinning
                *(RT_U2BYTE *)&nHeader = h;
            } else {
                *(RT_U2BYTE *)&nHeader = 2;
            }
            pData = (RT_U1BYTE *)pSubHeader + nHeader;
            ((RT_U1BYTE *)&nPayload)[0] = ((RT_U1BYTE *)pSubHeader)[0];
            ((RT_U1BYTE *)&nPayload)[1] = ((RT_U1BYTE *)pSubHeader)[1];
            nPayload &= 0x7FF;
            ((RT_U1BYTE *)&nSubFlags)[0] = ((RT_U1BYTE *)pSubHeader)[0];
            ((RT_U1BYTE *)&nSubFlags)[1] = ((RT_U1BYTE *)pSubHeader)[1];
            nSubFlags &= 0xF800;
            if (nSubFlags & 0x6000) {
                *(RT_U2BYTE *)&nSubHeader = 4;
            } else {
                *(RT_U2BYTE *)&nSubHeader = 2;
            }
            rt_udp_get_packet_seed(pNode, &Seed);
            if (pSubHeader->FlagsAndPayloadSize & 0x8000) {
                if (Seed == 0 && piChannel->Security == 1) {
                    if (pSendHeader->ProtocolFlags & 0x800) {
                        Seed = gCryptInterfacePtr->fn3C(-1, 0xFFFD, pData + 10, nPayload - 10);
                    } else if (nPayload != 0) {
                        Seed = gCryptInterfacePtr->fn3C(-1, pConnection->nKeyIndex, pData, nPayload);
                    }
                    if (Seed != 0) rt_udp_set_packet_seed(pNode, Seed);
                }
            }
            nSize = nSubHeader + nPayload;
            if (Seed != 0) nSize += 4;
            if (Vector.nLength < 8 && (pSendHeader->ProtocolFlags & 0x8000) && Vector.nTotalSize + nSize < 0x5A8) {
                Vector.aData[Vector.nLength].pData = pSubHeader;
                Vector.aData[Vector.nLength].nSize = nSize;
                Vector.nTotalSize += nSize;
                Vector.nLength++;
            } else {
                result = rt_comm_vsend_to(piChannel->iChannel, pConnection->DestAddress, pConnection->DestPort, &Vector, &nBytesSent);
                if (result != 0) goto fail;
                if (nBytesSent == 0) return 0;
                pConnection->pAckList->Count = 0;
                rt_udp_remove_non_delivery_critical_packets(&pConnection->SendBuf, &NonCritical);
                Header.Flags = pConnection->ConnectionId & 0x3FF;
                Vector.nLength = 0;
                Vector.nTotalSize = 0;
                Header.Flags |= pSendHeader->ProtocolFlags;
                Vector.aData[Vector.nLength].pData = &Header;
                Vector.aData[Vector.nLength].nSize = 2;
                Vector.nTotalSize += 2;
                Vector.nLength++;
                if (Vector.nLength < 8) {
                    Vector.aData[Vector.nLength].pData = pSubHeader;
                    Vector.aData[Vector.nLength].nSize = nSize;
                    Vector.nTotalSize += nSize;
                    Vector.nLength++;
                }
            }
            if (pSubHeader->FlagsAndPayloadSize & 0x4000) {
                rt_time_start(pSendHeader->SendTime);
                if (pSendHeader->nSent == 0) {
                    pSendHeader->nSent = 2;
                } else {
                    pSendHeader->nSent++;
                }
            } else if (NonCritical.nLength < 8) {
                register int one __asm__("$5") = 1; // fake match: register pinning
                NonCritical.aData[NonCritical.nLength].pData = pNode;
                NonCritical.aData[NonCritical.nLength].nSize = one;
                NonCritical.nTotalSize++;
                NonCritical.nLength++;
            }
            if (!bResend && (pSubHeader->FlagsAndPayloadSize & 0x1000)) {
                pConnection->nCriticalPending--;
            }
            rt_time_get_time_stamp(pConnection->LastSendTime);
        }
    next:
        pNode = pNode->next;
    }
    if (Vector.nLength > 1) {
        result = rt_comm_vsend_to(piChannel->iChannel, pConnection->DestAddress, pConnection->DestPort, &Vector, &nBytesSent);
        if (result != 0) {
        fail:
            if (result == 0xCF2B || result == 0xCF2C) return 0;
            return result;
        }
        if (nBytesSent == 0) return 0;
        rt_udp_remove_non_delivery_critical_packets(&pConnection->SendBuf, &NonCritical);
        pConnection->pAckList->Count = 0;
    }
    return 0;
}

void MEDIUS_UDP_SECTION(rt_udp_remove_non_delivery_critical_packets) rt_udp_remove_non_delivery_critical_packets(RT_LIST_BUF *pListBuf, RT_DATA_VECTOR *pVector)
{
    int i;

    for (i = 0; i < pVector->nLength; i++) {
        if (pVector->aData[i].pData) {
            rt_list_buf_remove(pListBuf, pVector->aData[i].pData);
            pVector->aData[i].pData = 0;
        }
    }
    pVector->nLength = 0;
    pVector->nTotalSize = 0;
}


RT_RESULT MEDIUS_UDP_SECTION(rt_udp_send_broadcasts) rt_udp_send_broadcasts(RT_UDP_ICHANNEL *piChannel)
{
    RT_U4BYTE nSent = 0;
    RT_LIST_NODE *pNode;
    RT_LIST_NODE *pNext;
    RT_LIST_NODE *pRemove;
    RT_U2BYTE *pHeader;
    RT_U2BYTE nLength;
    int hdr;

    pNode = (&piChannel->BroadcastSendBuf) ? piChannel->BroadcastSendBuf.pHead : 0;
    if (pNode) do {
        pRemove = 0;
        if (pNode->nDataSize != 0) {
            pHeader = (RT_U2BYTE *)((pNode ? (RT_U1BYTE *)(pNode + 1) : 0) + 14);
            hdr = (*(RT_U2BYTE *)&piChannel->ChannelId & 0x3FF) | (short)0x8000;
            *pHeader = hdr;
            nLength = pNode->nDataSize - 18;
            if (rt_comm_send_to(piChannel->iChannel, piChannel->BroadcastIP, piChannel->BindPort, pHeader, nLength, &nSent) != 0) break;
            pRemove = pNode;
            if (nLength != nSent) break;
        }
        pNext = pNode->next;
        if (pRemove) rt_list_buf_remove(&piChannel->BroadcastSendBuf, pRemove);
        pNode = pNext;
    } while (pNext);
    return 0;
}

RT_RESULT MEDIUS_UDP_SECTION(rt_udp_receive_messages) rt_udp_receive_messages(RT_UDP_ICHANNEL *piChannel)
{
    RT_LINKADDRESS SourceAddr;
    int SourcePort;
    RT_U4BYTE nBytesRead = 0;

    do {
        nBytesRead = 0;
        if (rt_comm_receive_from(piChannel->iChannel, &SourceAddr, &SourcePort, piChannel->pRecvBuf, 0x5AA, &nBytesRead) == 0) {
            if (nBytesRead == 0)
                break;
            if (nBytesRead >= 2) {
                if (!rt_comm_linkaddress_isequal(SourceAddr, piChannel->LocalIP) || SourcePort != piChannel->BindPort)
                    rt_udp_process_message(piChannel, SourceAddr, SourcePort, nBytesRead);
            }
        }
    } while (nBytesRead);
    return 0;
}

RT_UDP_ICONNECTION *rt_udp_find_connection(RT_UDP_ICHANNEL *ch, RT_UDP_SUB_HEADER *hdr, RT_LINKADDRESS addr, RT_U4BYTE port);
RT_RESULT rt_udp_process_acknowlege(RT_UDP_ICONNECTION *pConnection, RT_U1BYTE *pData, RT_U4BYTE nBytes, RT_U2BYTE *pnProcessed);
RT_RESULT rt_udp_process_reset(RT_UDP_ICONNECTION *pConnection);
RT_RESULT rt_udp_process_disconnect(RT_UDP_ICHANNEL *piChannel, RT_UDP_SUB_HEADER *pSubHeader, RT_UDP_ICONNECTION *pConnection);
RT_RESULT rt_udp_process_unconnected_data(RT_UDP_ICHANNEL *piChannel, RT_UDP_SUB_HEADER *pSubHeader, RT_LINKADDRESS SourceAddr, RT_U4BYTE SourcePort);
RT_RESULT rt_udp_process_heartbeat(RT_UDP_ICHANNEL *piChannel, void *pData, RT_UDP_ICONNECTION *pConnection);
RT_RESULT rt_udp_process_data(RT_UDP_ICHANNEL *piChannel, RT_UDP_SUB_HEADER *pSubHeader, RT_UDP_ICONNECTION *pConnection, RT_U4BYTE Seed);
RT_RESULT rt_udp_process_version_exchange(RT_UDP_ICHANNEL *piChannel, RT_UDP_ICONNECTION *pConnection, RT_UDP_HEADER *pHeader, RT_UDP_SUB_HEADER *pSubHeader, RT_U4BYTE port);
RT_RESULT FUN_01ec0fa8(RT_UDP_ICHANNEL *piChannel, RT_UDP_ICONNECTION **ppConnection, RT_UDP_HEADER *pHeader, RT_LINKADDRESS Address, RT_U4BYTE Port);

RT_RESULT MEDIUS_UDP_SECTION(rt_udp_process_message) rt_udp_process_message(RT_UDP_ICHANNEL *piChannel, RT_LINKADDRESS SourceAddr, int SourcePort, RT_U4BYTE nBytes)
{
    RT_U2BYTE nAckBytes;
    RT_U2BYTE nPayload;
    RT_U2BYTE nFlags;
    RT_U2BYTE nFlags1;
    RT_U2BYTE nHeader1;
    RT_U2BYTE nFlags2;
    RT_U2BYTE nHeader2;
    RT_UDP_ICONNECTION *pConnection;
    RT_U4BYTE Seed;
    RT_U4BYTE bVersion;
    RT_U4BYTE bSameChannel;
    RT_UDP_HEADER *pHeader;
    RT_U1BYTE *pSub;
    RT_U1BYTE *pSubHeader;
    RT_U1BYTE *pData;
    RT_U1BYTE *pCrypt;
    RT_U4BYTE nOffset;
    RT_U4BYTE bSeed;
    RT_RESULT result = 0;
    RT_RESULT r;
    int bProcess = 0;

    pConnection = 0;
    bVersion = 0;
    bSameChannel = 0;
    if (rt_comm_linkaddress_isnull(SourceAddr)) return 2;
    if (SourcePort == 0) return 2;
    pHeader = (RT_UDP_HEADER *)piChannel->pRecvBuf;
    nOffset = 2;
    pConnection = rt_udp_find_connection(piChannel, (RT_UDP_SUB_HEADER *)pHeader, SourceAddr, SourcePort);
    if (pConnection) {
        if (pHeader->Flags & 0x4000) {
            nAckBytes = 0;
            r = rt_udp_process_acknowlege(pConnection, (RT_U1BYTE *)pHeader + 2, nBytes - 2, &nAckBytes);
            if (r) return r;
            nOffset = nAckBytes + 2;
        }
        if ((pHeader->Flags & 0x3FF) == pConnection->m60) {
            bSameChannel = 1;
        } else {
            rt_time_get_time_stamp(pConnection->ConnectTime);
        }
    }
    if (nBytes == nOffset) return 0;
    if (nBytes - nOffset < 2) return 0xD2F5;
    pSub = pSubHeader = (RT_U1BYTE *)pHeader + nOffset;
    ((RT_U1BYTE *)&nPayload)[0] = pSubHeader[0];
    ((RT_U1BYTE *)&nPayload)[1] = pSubHeader[1];
    nPayload &= 0x7FF;
    if (pConnection) {
        if (pHeader->Flags & 0x1000) {
            r = rt_udp_process_reset(pConnection);
            if (r) return r;
        }
        if (pHeader->Flags & 0x2000) {
            r = rt_udp_process_disconnect(piChannel, (RT_UDP_SUB_HEADER *)pSubHeader, pConnection);
            if (r) return r;
        }
    }
    if (pHeader->Flags & 0x8000) {
        if (pConnection == 0) {
            if (pHeader->Flags & 0x800) {
                r = FUN_01ec0fa8(piChannel, &pConnection, pHeader, SourceAddr, SourcePort);
                if (r) return r;
                if (pConnection) {
                    bVersion = 1;
                    bProcess = 1;
                }
            } else if ((pHeader->Flags & 0x3FF) == 0x1C3) {
                r = rt_udp_process_unconnected_data(piChannel, (RT_UDP_SUB_HEADER *)pSubHeader, SourceAddr, SourcePort);
                if (r) return r;
            }
        } else {
            ((RT_U1BYTE *)&nFlags)[0] = pSubHeader[0];
            ((RT_U1BYTE *)&nFlags)[1] = pSubHeader[1];
            nFlags &= 0xF800;
            if (pHeader->Flags & 0x800) {
                bVersion = 1;
                bProcess = 1;
            } else if (nPayload == 0) {
                r = rt_udp_process_heartbeat(piChannel, pHeader, pConnection);
                if (r) return r;
            } else {
                bProcess = 1;
            }
        }
    }
    if (!bProcess) return 0;
    if (nOffset < nBytes) {
        __asm__(".p2align 3"); // fake match: scheduling
next:
        {
            ((RT_U1BYTE *)&nFlags1)[0] = pSub[0];
            ((RT_U1BYTE *)&nFlags1)[1] = pSub[1];
            nFlags1 &= 0xF800;
            if (nFlags1 & 0x6000) {
                *(RT_U2BYTE *)&nHeader1 = 4;
            } else {
                *(RT_U2BYTE *)&nHeader1 = 2;
            }
            pCrypt = pData = pSub + nHeader1;
            ((RT_U1BYTE *)&nPayload)[0] = pSub[0];
            ((RT_U1BYTE *)&nPayload)[1] = pSub[1];
            nPayload &= 0x7FF;
            ((RT_U1BYTE *)&nFlags)[0] = pSub[0];
            ((RT_U1BYTE *)&nFlags)[1] = pSub[1];
            nFlags &= 0xF800;
            ((RT_U1BYTE *)&nFlags2)[0] = pSub[0];
            ((RT_U1BYTE *)&nFlags2)[1] = pSub[1];
            nFlags2 &= 0xF800;
            if (nFlags2 & 0x6000) {
                *(RT_U2BYTE *)&nHeader2 = 4;
            } else {
                *(RT_U2BYTE *)&nHeader2 = 2;
            }
            nOffset += nHeader2 + nPayload;
            if (nFlags & 0x8000) {
                nOffset += 4;
                __builtin_memcpy(&Seed, pData + nPayload, 4);
                bSeed = 1;
            } else {
                Seed = 0;
                bSeed = 0;
            }
            if (nBytes < nOffset) {
                result = 0xD2F5;
                goto done;
            }
            if (bSeed) {
                if (bVersion) {
                    pCrypt = pData + 10;
                    nPayload -= 10;
                }
                result = 0xD2F5;
                if ((*(int (**)(int, RT_U4BYTE, RT_U4BYTE, void *, RT_U4BYTE))((char *)gCryptInterfacePtr + 0x40))(-1, pConnection->nKeyIndex, Seed, pCrypt, nPayload)) goto done;
            }
            if (!bVersion) {
                result = rt_udp_process_data(piChannel, (RT_UDP_SUB_HEADER *)pSub, pConnection, bSameChannel);
            } else {
                result = rt_udp_process_version_exchange(piChannel, pConnection, pHeader, (RT_UDP_SUB_HEADER *)pSub, SourcePort);
            }
            if (result) goto done;
            pSub = (RT_U1BYTE *)pHeader + nOffset;
            if (nOffset < nBytes) goto next;
        }
    }
done:
    return result;
}

typedef int (*RT_CRYPT_FN3)(int a, RT_U4BYTE keyIndex, void *pKey);

RT_RESULT MEDIUS_UDP_SECTION(rt_udp_process_version_exchange) rt_udp_process_version_exchange(RT_UDP_ICHANNEL *piChannel, RT_UDP_ICONNECTION *pConnection, RT_UDP_HEADER *pHeader, RT_UDP_SUB_HEADER *pSubHeader, RT_U4BYTE port)
{
    RT_UDP_VERSION_MSG Msg;
    struct { RT_U2BYTE nFlags; RT_U2BYTE nHeader; RT_U2BYTE nPayload; } Info;
    RT_LIST_NODE *pNode;
    RT_RESULT r;
    RT_U1BYTE *pSrc;
    RT_RESULT r2;
    RT_RESULT r3;
    RT_RESULT r4;

    if ((pHeader->Flags & 0x3FF) == 0) return 0;
    ((RT_U1BYTE *)&Info.nFlags)[0] = ((RT_U1BYTE *)pSubHeader)[0];
    ((RT_U1BYTE *)&Info.nFlags)[1] = ((RT_U1BYTE *)pSubHeader)[1];
    Info.nFlags &= 0xF800;
    if (Info.nFlags & 0x6000) {
        Info.nHeader = 4;
    } else {
        Info.nHeader = 2;
    }
    ((RT_U1BYTE *)&Info.nPayload)[0] = ((RT_U1BYTE *)pSubHeader)[0];
    ((RT_U1BYTE *)&Info.nPayload)[1] = ((RT_U1BYTE *)pSubHeader)[1];
    pSrc = (RT_U1BYTE *)pSubHeader + Info.nHeader;
    Info.nPayload &= 0x7FF;
    if (Info.nPayload >= 0x4B) return 0xD2F5;
    memcpy(&Msg, pSrc, Info.nPayload);
    if (pConnection->ConnectionId == 0 && (pConnection->State - 9) < 2) {
        pConnection->RecvSeqB = rt_udp_get_sequence_id(pSubHeader);
        pConnection->m60 = Msg.ChannelId;
        pConnection->ConnectionId = pHeader->Flags & 0x3FF;
        if (&pConnection->SendBuf != 0) pNode = pConnection->SendBuf.pHead;
        else pNode = 0;
        if (pNode == 0) {
            pConnection->State = 7;
            rt_udp_send_reset(piChannel, pConnection);
            return 0xD2F7;
        }
    }
    if (pConnection->State == 8) return 0;
    if (pConnection->ConnectionId == 0 || pConnection->RecvSeqB == 0) {
        pConnection->RecvSeqB = rt_udp_get_sequence_id(pSubHeader);
        pConnection->m60 = Msg.ChannelId;
        pConnection->ConnectionId = pHeader->Flags & 0x3FF;
        if (port != pConnection->DestPort) {
            if (mediusUdpUnexpectedPortEnabled) pConnection->DestPort = port;
        }
    }
    switch (pConnection->State) {
    case 9:
    case 10:
        if (Msg.b >= 3 || Msg.c != 0) {
            pConnection->State = 1;
            rt_udp_send_reset(piChannel, pConnection);
            return 0xD307;
        }
    case 12:
    case 13:
        if (pConnection->RecvSeqB == 0) {
            pConnection->RecvSeqB = rt_udp_get_sequence_id(pSubHeader);
            pConnection->m60 = Msg.ChannelId;
        }
        if (piChannel->Security != 1) {
            if (Info.nPayload == 0x4A) goto out;
            do { } while (0);
        } else {
            if (Info.nPayload == 0xA) goto out;
        }
        break;
    default:
        pConnection->State = 2;
        rt_udp_send_reset(piChannel, pConnection);
        return 0;
    }
    if (Info.nPayload == 0x4A) {
        r = (*(RT_CRYPT_FN3 *)((char *)gCryptInterfacePtr + 0x34))(-1, pConnection->nKeyIndex, Msg.Key);
        if (r == 0) {
            pConnection->RecvSeqB = rt_udp_get_sequence_id(pSubHeader);
            r2 = rt_udp_send_ack(piChannel, pConnection, pSubHeader);
            if (r2 == 0) goto out;
            return r2;
        }
        if (r <= 0) goto out;
        (*(RT_CRYPT_FN3 *)((char *)gCryptInterfacePtr + 0x2C))(-1, pConnection->nKeyIndex, Msg.Key);
        pConnection->RecvSeqB = rt_udp_get_sequence_id(pSubHeader);
        r3 = rt_udp_send_version_exchange(piChannel, (int *)pConnection);
        if (r3 == 0) goto out;
        return r3;
    }
    r4 = rt_udp_send_ack(piChannel, pConnection, pSubHeader);
    if (r4 != 0) return r4;
out:
    return 0;
}

int MEDIUS_UDP_SECTION(rt_udp_send_version_exchange) rt_udp_send_version_exchange(void *a, int *conn)
{
    RT_UDP_ICHANNEL *piChannel = a;
    RT_UDP_ICONNECTION *pConnection = (RT_UDP_ICONNECTION *)conn;
    RT_UDP_SUB_HEADER SubHeader;
    RT_DATA_VECTOR Vector;
    RT_UDP_VERSION_MSG Msg;
    RT_U2BYTE nFlags;
    RT_U2BYTE nHeader;

    RT_LIST_NODE *pNode;
    RT_U2BYTE Flags;
    RT_U4BYTE nSize;
    int result;


    while ((pNode = ((&pConnection->SendBuf) ? (&pConnection->SendBuf)->pHead : 0)) && pNode->nDataSize != 0) {
        if (((RT_UDP_SEND_HEADER *)((RT_U1BYTE *)pNode + 8))->ProtocolFlags & 0x800) {
            rt_list_buf_clear(&pConnection->SendBuf);
            pConnection->SendSeq--;
            goto out;
        }
        return 0;
    }
out:
    Msg.a = 0x020A0013;
    Msg.b = 2;
    Msg.c = 0;
    Msg.VirtualPort = pConnection->VirtualPort;
    Msg.ChannelId = piChannel->ChannelId;
    if (piChannel->Security == 1) {
        gCryptInterfacePtr->fn30(-1, pConnection->nKeyIndex, Msg.Key);
        nSize = 0x4A;
        Flags = 0xC000;
    } else {
        nSize = 0xA;
        Flags = 0x4000;
    }
    rt_udp_setup_packet_sub_header(piChannel, pConnection, Flags, nSize, &SubHeader);
    ((RT_U1BYTE *)&nFlags)[0] = ((RT_U1BYTE *)&SubHeader)[0];
    ((RT_U1BYTE *)&nFlags)[1] = ((RT_U1BYTE *)&SubHeader)[1];
    nFlags &= 0xF800;
    if (nFlags & 0x6000) {
        *(RT_U2BYTE *)&nHeader = 4;
    } else {
        *(RT_U2BYTE *)&nHeader = 2;
    }
    Vector.nLength = 0;
    Vector.nTotalSize = 0;
    Vector.aData[Vector.nLength].pData = &Msg;
    Vector.aData[Vector.nLength].nSize = nSize;
    Vector.nTotalSize += nSize;
    Vector.nLength++;
    if (Vector.nLength < 8) {
        Vector.aData[Vector.nLength].pData = &SubHeader;
        Vector.aData[Vector.nLength].nSize = nHeader;
        Vector.nTotalSize += nHeader;
        Vector.nLength++;
    }
    result = rt_udp_buffer_data_for_send(piChannel, &pConnection->SendBuf, &Vector, 0x8800, 0);
    if (result != 0) {
        pConnection->SendSeq--;
    }
    return result;
}

typedef struct {
    char pad0[0x2C];
    void (*fn2C)(int a, RT_U4BYTE keyIndex, void *pKey);
    char pad30[0x54 - 0x30];
    void (*fn54)(void *pKey);
} BCRYPT_IFACE;
RT_RESULT MEDIUS_UDP_SECTION(FUN_01ec0fa8) FUN_01ec0fa8(RT_UDP_ICHANNEL *piChannel, RT_UDP_ICONNECTION **ppConnection, RT_UDP_HEADER *pHeader, RT_LINKADDRESS Address, RT_U4BYTE Port)
{
    RT_UDP_VERSION_MSG Msg;
    struct { RT_U2BYTE nFlags; RT_U2BYTE nHeader; RT_U2BYTE nPayload; } Info;
    RT_U1BYTE Key[0x40];
    RT_U4BYTE Ref[1];
    RT_UDP_SUB_HEADER *pSubHeader;
    RT_UDP_ICONNECTION *pConnection;
    RT_U1BYTE *pSrc;
    RT_RESULT result;
    RT_RESULT r;

    if ((pHeader->Flags & 0x3FF) == 0) return 0;
    pSubHeader = rt_udp_get_first_sub_header(pHeader);
    ((RT_U1BYTE *)&Info.nFlags)[0] = ((RT_U1BYTE *)pSubHeader)[0];
    ((RT_U1BYTE *)&Info.nFlags)[1] = ((RT_U1BYTE *)pSubHeader)[1];
    Info.nFlags &= 0xF800;
    if (Info.nFlags & 0x6000) {
        Info.nHeader = 4;
    } else {
        Info.nHeader = 2;
    }
    ((RT_U1BYTE *)&Info.nPayload)[0] = ((RT_U1BYTE *)pSubHeader)[0];
    ((RT_U1BYTE *)&Info.nPayload)[1] = ((RT_U1BYTE *)pSubHeader)[1];
    pSrc = (RT_U1BYTE *)pSubHeader + Info.nHeader;
    Info.nPayload &= 0x7FF;
    if (Info.nPayload >= 0x4B) return 0xD2F5;
    if (0) {
fail:
        pConnection->State = 7;
        rt_udp_send_reset(piChannel, pConnection);
        result = 0xD2F7;
        goto check;
    }
    while (memcpy(&Msg, pSrc, Info.nPayload), (pConnection = rt_udp_find_free_connection(piChannel)) != 0) {
        *ppConnection = pConnection;
        pConnection->SendSeq = randomNonZero(0xFFFF);
        pConnection->RecvSeqA = 0;
        pConnection->RecvSeqB = rt_udp_get_sequence_id(pSubHeader);
        pConnection->DestPort = Port;
        pConnection->ConnectionId = pHeader->Flags & 0x3FF;
        pConnection->m60 = Msg.ChannelId;
        pConnection->VirtualPort = Msg.VirtualPort;
        pConnection->DestAddress = Address;
        ((int (*)(RT_U4BYTE *))rt_time_start)(pConnection->ConnectTime);
        ((int (*)(RT_U4BYTE *))rt_time_start)(pConnection->LastSendTime);
        pConnection->Rto = 500;
        pConnection->LatencyB = 0xFFFE;
        pConnection->LatencyC = 0;
        pConnection->LatencyA = 0;
        if (rt_list_buf_create(&pConnection->SendBuf, piChannel->BufferPool, piChannel->nSendBufSize)) goto fail;
        if (rt_list_buf_create(&pConnection->RecvBuf, piChannel->BufferPool, piChannel->nRecvBufSize)) goto fail;
        result = rt_memory_allocate_init_zero(&pConnection->pAckList, 0x402);
        if (pConnection->pAckList == 0 || result != 0) {
            pConnection->State = 7;
            return 0xD2F7;
        }
        if (piChannel->Security == 1) {
            (*((BCRYPT_IFACE *)gCryptInterfacePtr)->fn54)(Key);
            (*((BCRYPT_IFACE *)gCryptInterfacePtr)->fn2C)(-1, pConnection->nKeyIndex, Key);
        }
        rt_udp_add_conn_to_list(piChannel, pConnection);
        goto check;
    }
    result = 0xD2F7;
check:
    if (result) return result;
    switch (pConnection->State) {
    case 0:
        Ref[0] = 0;
        if (piChannel->pad88) {
            r = rt_udp_mgr_find_channel_ref(Msg.VirtualPort, Ref);
            if (r) return r;
        }
        if (Ref[0]) {
            pConnection->m80 = ((RT_U4BYTE *)Ref[0])[1];
            pConnection->m7C = ((RT_U4BYTE *)Ref[0])[2];
            pConnection->UserData = ((void **)Ref[0])[3];
        } else {
            pConnection->m80 = (RT_U4BYTE)*(void **)&piChannel->Field30;
            pConnection->m7C = (RT_U4BYTE)*(void **)&piChannel->Field34;
            pConnection->UserData = *(void **)&piChannel->Field38;
        }
        if (!piChannel->bListening) {
            pConnection->State = 8;
        } else {
            pConnection->State = 10;
            result = rt_udp_send_version_exchange(piChannel, (int *)pConnection);
            if (result) {
                pConnection->State = 2;
                rt_udp_send_reset(piChannel, pConnection);
                return result;
            }
        }
        break;
    case 1:
        pConnection->State = 2;
        result = rt_udp_send_reset(piChannel, pConnection);
        break;
    case 2:
        pConnection->State = 2;
        result = rt_udp_send_reset(piChannel, pConnection);
        break;
    case 3:
        pConnection->State = 2;
        result = rt_udp_send_reset(piChannel, pConnection);
        break;
    case 4:
        pConnection->State = 2;
        result = rt_udp_send_reset(piChannel, pConnection);
        break;
    case 5:
        pConnection->State = 2;
        result = rt_udp_send_reset(piChannel, pConnection);
        break;
    case 6:
        pConnection->State = 2;
        result = rt_udp_send_reset(piChannel, pConnection);
        break;
    case 7:
        pConnection->State = 2;
        result = rt_udp_send_reset(piChannel, pConnection);
        break;
    case 8:
        pConnection->State = 2;
        result = rt_udp_send_reset(piChannel, pConnection);
        break;
    case 9:
        pConnection->State = 2;
        result = rt_udp_send_reset(piChannel, pConnection);
        break;
    case 10:
        pConnection->State = 2;
        result = rt_udp_send_reset(piChannel, pConnection);
        break;
    case 11:
        pConnection->State = 2;
        result = rt_udp_send_reset(piChannel, pConnection);
        break;
    case 12:
        pConnection->State = 2;
        result = rt_udp_send_reset(piChannel, pConnection);
        break;
    case 13:
        pConnection->State = 2;
        result = rt_udp_send_reset(piChannel, pConnection);
        break;
    default:
        pConnection->State = 2;
        result = rt_udp_send_reset(piChannel, pConnection);
        break;
    }
    return result;
}

RT_RESULT MEDIUS_UDP_SECTION(rt_udp_process_disconnect) rt_udp_process_disconnect(RT_UDP_ICHANNEL *piChannel, RT_UDP_SUB_HEADER *pSubHeader, RT_UDP_ICONNECTION *pConnection)
{
    int bDuplicate = 0;

    if (pConnection == 0) return 0xD2F3;
    rt_udp_is_duplicate_packet(pConnection, pSubHeader, &bDuplicate);
    if (bDuplicate == 0) {
        if (pConnection->State == 13) {
            pConnection->State = 4;
            return rt_udp_send_ack(piChannel, pConnection, pSubHeader);
        }
        if (pConnection->State == 5 || pConnection->State == 6) {
            return rt_udp_send_ack(piChannel, pConnection, pSubHeader);
        }
        pConnection->State = 2;
        return rt_udp_send_reset(piChannel, pConnection);
    }
    return rt_udp_send_ack(piChannel, pConnection, pSubHeader);
}

RT_RESULT MEDIUS_UDP_SECTION(rt_udp_process_reset) rt_udp_process_reset(RT_UDP_ICONNECTION *pConnection)
{
    if (pConnection == 0) {
        return 0xD2F3;
    }
    if (pConnection->State != 5) {
        pConnection->State = 2;
        rt_list_buf_clear(&pConnection->SendBuf);
        rt_list_buf_clear(&pConnection->RecvBuf);
    }
    return 0;
}

RT_RESULT MEDIUS_UDP_SECTION(rt_udp_process_heartbeat) rt_udp_process_heartbeat(RT_UDP_ICHANNEL *piChannel, void *pData, RT_UDP_ICONNECTION *pConnection)
{
    RT_RESULT result = 0;
    RT_U2BYTE Empty;

    if (!pConnection) {
        return 0xD2F3;
    }
    Empty = 0;
    if (memcmp(&Empty, pData, 2) != 0 || pConnection->State != 0xD) {
        result = 0xD2F4;
        if (pConnection->State != 0xD) {
            result = 0xD2F5;
        }
    }
    return result;
}

RT_RESULT MEDIUS_UDP_SECTION(rt_udp_process_acknowlege) rt_udp_process_acknowlege(RT_UDP_ICONNECTION *pConnection, RT_U1BYTE *pData, RT_U4BYTE nBytes, RT_U2BYTE *pnProcessed)
{
    RT_U2BYTE count;
    RT_U2BYTE seq;
    RT_U4BYTE i;
    RT_U4BYTE size;
    RT_RESULT result = 0;
    RT_LIST_NODE *pNode;
    RT_UDP_SEND_HEADER *pSend;
    RT_UDP_SUB_HEADER *pSub;
    if (pConnection == 0) return 0xD2F3;
    rt_msg_get_u2byte(pData, &count);
    pData += 2;
    size = count * 2 + 2;
    *pnProcessed = size;
    if (nBytes < (RT_U2BYTE)size) return 0xD2F5;
    for (i = 0; i < count; i++) {
        rt_msg_get_u2byte(pData, &seq);
        pData += 2;
        pNode = 0;
        if (&pConnection->SendBuf != 0)
            pNode = pConnection->SendBuf.pHead;
        while (pNode) {
            if (pNode->nDataSize != 0) {
                pSub = PACKET_SUB_HEADER(pNode);
                pSend = (RT_UDP_SEND_HEADER *)(pNode ? (RT_U1BYTE *)(pNode + 1) : 0);
                if (pSub != 0 && rt_udp_get_sequence_id(pSub) == seq) {
                    RT_RESULT r;
                    if (pSend->nSent == 2)
                        result = rt_udp_calculate_rto(pConnection, pSend->SendTime);
                    r = rt_list_buf_remove(&pConnection->SendBuf, pNode);
                    if (r) result = r;
                    if ((*(RT_U4BYTE *)&pSend->ProtocolFlags & 0x8800) == 0x8800 && (unsigned)(pConnection->State - 9) < 2)
                        pConnection->State = 0xC;
                    else if (pSend->ProtocolFlags & 0x2000)
                        pConnection->State = 5;
                    pNode = 0;
                    continue;
                }
            }
            pNode = pNode->next;
        }
    }
    return result;
}

int rt_list_buf_set_new_head(RT_LIST_BUF *pListBuf, RT_DATA_VECTOR *pVector);

RT_RESULT MEDIUS_UDP_SECTION(rt_udp_process_data) rt_udp_process_data(RT_UDP_ICHANNEL *piChannel, RT_UDP_SUB_HEADER *pSubHeader, RT_UDP_ICONNECTION *pConnection, RT_U4BYTE Seed)
{
    RT_DATA_VECTOR Vector;
    RT_U2BYTE nPayload;
    RT_U2BYTE nFlags;
    RT_U2BYTE nHeader;
    RT_U2BYTE Flags;
    RT_U2BYTE Flags2;
    int bDuplicate = 0;
    RT_RESULT result;
    RT_LIST_NODE *pNode;
    RT_LIST_NODE *pFound = 0;
    RT_UDP_SUB_HEADER *pSub;
    RT_U2BYTE seq;
    RT_U2BYTE seq2;
    int bInserted = 0;
    RT_RESULT r;

    ((RT_U1BYTE *)&nPayload)[0] = ((RT_U1BYTE *)pSubHeader)[0];
    ((RT_U1BYTE *)&nPayload)[1] = ((RT_U1BYTE *)pSubHeader)[1];
    ((RT_U1BYTE *)&nFlags)[0] = ((RT_U1BYTE *)pSubHeader)[0];
    ((RT_U1BYTE *)&nFlags)[1] = ((RT_U1BYTE *)pSubHeader)[1];
    nFlags &= 0xF800;
    nPayload &= 0x7FF;
    if (nFlags & 0x6000) {
        *(RT_U2BYTE *)&nHeader = 4;
    } else {
        *(RT_U2BYTE *)&nHeader = 2;
    }
    Vector.nLength = 0;
    Vector.nTotalSize = 0;
    Vector.aData[Vector.nLength].pData = &Seed;
    Vector.aData[Vector.nLength].nSize = 4;
    Vector.nTotalSize += 4;
    Vector.nLength++;
    if (Vector.nLength < 8) {
        Vector.aData[Vector.nLength].pData = pSubHeader;
        Vector.aData[Vector.nLength].nSize = nHeader + nPayload;
        Vector.nTotalSize += nHeader + nPayload;
        Vector.nLength++;
    }
    result = rt_udp_is_duplicate_packet(pConnection, pSubHeader, &bDuplicate);
    ((RT_U1BYTE *)&Flags)[0] = ((RT_U1BYTE *)pSubHeader)[0];
    ((RT_U1BYTE *)&Flags)[1] = ((RT_U1BYTE *)pSubHeader)[1];
    Flags &= 0xF800;
    if (bDuplicate == 0) {
        if (Flags & 0x4000) {
            pNode = 0;
            seq = rt_udp_get_sequence_id(pSubHeader);
            if (&pConnection->RecvBuf != 0) pNode = pConnection->RecvBuf.pHead;
            while (pNode) {
                if (pNode->nDataSize != 0) {
                    pSub = (RT_UDP_SUB_HEADER *)(pNode ? (RT_U1BYTE *)(pNode + 1) : 0);
                    ((RT_U1BYTE *)&Flags2)[0] = ((RT_U1BYTE *)pSub)[0];
                    ((RT_U1BYTE *)&Flags2)[1] = ((RT_U1BYTE *)pSub)[1];
                    Flags2 &= 0xF800;
                    seq2 = rt_udp_get_sequence_id(pSub);
                    if (Flags2 & 0x4000) {
                        if ((short)(seq2 - seq) > 0) {
                            if (pFound != 0) {
                                if (pConnection->RecvBuf.nBufSize - pConnection->RecvBuf.nBufUsed < 0x5AB) goto ret;
                                r = rt_list_buf_insert(&pConnection->RecvBuf, pFound, &Vector);
                                if (r == 0) goto found;
                                return r;
                            } else {
                                if (seq != pConnection->RecvSeqB + 1) {
                                    if (pConnection->RecvBuf.nBufSize - pConnection->RecvBuf.nBufUsed < 0x5AB) goto ret;
                                }
                                r = rt_list_buf_set_new_head(&pConnection->RecvBuf, &Vector);
                                if (r != 0) return r;
                            found:
                                bInserted = 1;
                                break;
                            }
                        } else {
                            pFound = pNode;
                        }
                    }
                }
                pNode = pNode->next;
            }
            if (!bInserted) {
                if (pConnection->RecvBuf.nBufSize - pConnection->RecvBuf.nBufUsed < 0x5AB) goto ret;
                r = rt_list_buf_insert(&pConnection->RecvBuf, rt_list_buf_get_tail(&pConnection->RecvBuf), &Vector);
                if (r != 0) return r;
            }
            result = rt_udp_send_ack(piChannel, pConnection, pSubHeader);
        } else {
            if (pConnection->RecvBuf.nBufSize - pConnection->RecvBuf.nBufUsed < 0x5AB) goto ret;
            if (Flags & 0x2000) {
                pConnection->RecvSeqA = rt_udp_get_sequence_id(pSubHeader);
                if (pConnection->RecvSeqA == 0xFFFF) pConnection->RecvSeqA = 0;
            }
            r = rt_list_buf_insert(&pConnection->RecvBuf, rt_list_buf_get_tail(&pConnection->RecvBuf), &Vector);
            if (r != 0) return r;
        }
    } else {
        if (Flags & 0x4000) {
            result = rt_udp_send_ack(piChannel, pConnection, pSubHeader);
        }
    }
ret:
    return result;
}

RT_RESULT MEDIUS_UDP_SECTION(rt_udp_process_unconnected_data) rt_udp_process_unconnected_data(RT_UDP_ICHANNEL *piChannel, RT_UDP_SUB_HEADER *pSubHeader, RT_LINKADDRESS SourceAddr, RT_U4BYTE SourcePort)
{
    RT_UDP_RECV_HEADER RecvHeader;
    RT_DATA_VECTOR Vector;
    RT_UDP_PACKET_INFO Info;

    RecvHeader.IPAddress = SourceAddr;
    RecvHeader.Port = SourcePort;
    ((RT_U1BYTE *)&Info.nPayload)[0] = ((RT_U1BYTE *)pSubHeader)[0];
    ((RT_U1BYTE *)&Info.nPayload)[1] = ((RT_U1BYTE *)pSubHeader)[1];
    Info.nPayload &= 0x7FF;
    ((RT_U1BYTE *)&Info.nFlags)[0] = ((RT_U1BYTE *)pSubHeader)[0];
    ((RT_U1BYTE *)&Info.nFlags)[1] = ((RT_U1BYTE *)pSubHeader)[1];
    Info.nFlags &= 0xF800;
    if (Info.nFlags & 0x6000) {
        Info.nHeader = 4;
    } else {
        Info.nHeader = 2;
    }
    Vector.nLength = 0;
    Vector.nTotalSize = 0;
    Vector.aData[Vector.nLength].pData = pSubHeader;
    Vector.aData[Vector.nLength].nSize = Info.nHeader + Info.nPayload;
    Vector.nTotalSize += Info.nHeader + Info.nPayload;
    Vector.nLength++;
    if (Vector.nLength < 8) {
        Vector.aData[Vector.nLength].pData = &RecvHeader;
        Vector.aData[Vector.nLength].nSize = sizeof(RT_UDP_RECV_HEADER);
        Vector.nTotalSize += sizeof(RT_UDP_RECV_HEADER);
        Vector.nLength++;
    }
    rt_list_buf_insert(&piChannel->UnconnectedRecvBuf, rt_list_buf_get_tail(&piChannel->UnconnectedRecvBuf), &Vector);
}

RT_UDP_ICONNECTION *MEDIUS_UDP_SECTION(rt_udp_find_connection) rt_udp_find_connection(RT_UDP_ICHANNEL *ch, RT_UDP_SUB_HEADER *hdr, RT_LINKADDRESS addr, RT_U4BYTE port)
{
    RT_UDP_ICONNECTION *found = 0;
    RT_UDP_ICONNECTION *c;
    int bFound;
    RT_UDP_ICONNECTION *best;
    RT_U2BYTE flags;
    RT_U2BYTE hi;
    RT_U4BYTE id;
    RT_U4BYTE cid;

    if (ch == 0) return 0;
    flags = hdr->FlagsAndPayloadSize;
    hi = flags & 0xFC00;
    if ((flags & 0x3FF) == 0) {
        bFound = 0;
        best = 0;
        for (c = ch->pConnList; c; c = c->next) {
            if (c->State == 10 && rt_comm_linkaddress_isequal(addr, c->DestAddress) && c->ConnectionId != 0) {
                if (port == c->DestPort)
                    bFound = 1;
                else
                    best = c;
            }
        }
        if (bFound) return 0;
        if (best) {
            if (mediusUdpUnexpectedPortEnabled)
                best->DestPort = port;
        }
        return 0;
    }
    for (c = ch->pConnList; c; c = c->next) {
        if (c->State == 0) continue;
        if (!rt_comm_linkaddress_isequal(addr, c->DestAddress)) continue;
        if (port != c->DestPort) continue;
        id = hdr->FlagsAndPayloadSize & 0x3FF;
        cid = c->ConnectionId;
        if (id == cid) return c;
        if (id == c->m60) return c;
        if ((unsigned)(c->State - 9) < 2 && (RT_U2BYTE)(hi & 0x800)) {
            if (id == 0 || cid == 0) found = c;
        }
    }
    if (found) return found;
    c = ch->pConnList;
    while (c) {
        if (c->State == 0) { c = c->next; continue; }
        if (!rt_comm_linkaddress_isequal(addr, c->DestAddress)) { c = c->next; continue; }
        id = hdr->FlagsAndPayloadSize & 0x3FF;
        cid = c->ConnectionId;
        if (id == cid) return c;
        if (id == c->m60) return c;
        if ((unsigned)(c->State - 9) < 2 && (RT_U2BYTE)(hi & 0x800)) {
            if (id == 0 || cid == 0) found = c;
        }
        c = c->next;
    }
    return found;
}

RT_RESULT MEDIUS_UDP_SECTION(rt_udp_send_reset) rt_udp_send_reset(RT_UDP_ICHANNEL *piChannel, RT_UDP_ICONNECTION *pConnection)
{
    unsigned short buf[8];
    int out = 0;
    memset(buf, 0, 6);
    buf[0] = (pConnection->ConnectionId & 0x3FF) | 0x1000;
    rt_comm_send_to(piChannel->iChannel, pConnection->DestAddress, pConnection->DestPort, buf, 6, &out);
    return 0;
}

RT_RESULT MEDIUS_UDP_SECTION(rt_udp_send_ack) rt_udp_send_ack(RT_UDP_ICHANNEL *piChannel, RT_UDP_ICONNECTION *pConnection, RT_UDP_SUB_HEADER *pSubHeader)
{
    return rt_udp_buffer_ack(piChannel, pConnection, rt_udp_get_sequence_id(pSubHeader));
}

RT_RESULT MEDIUS_UDP_SECTION(rt_udp_is_duplicate_packet) rt_udp_is_duplicate_packet(RT_UDP_ICONNECTION *pConnection, RT_UDP_SUB_HEADER *pSubHeader, int *pbDuplicate)
{
    RT_U2BYTE nFlags;
    RT_U2BYTE nFlags2;
    RT_U4BYTE seq;
    RT_U4BYTE cur;
    RT_LIST_NODE *pNode;
    RT_UDP_SUB_HEADER *pSub2;
    *pbDuplicate = 0;
    if (pConnection == 0) return 2;
    ((RT_U1BYTE *)&nFlags)[0] = ((RT_U1BYTE *)pSubHeader)[0];
    ((RT_U1BYTE *)&nFlags)[1] = ((RT_U1BYTE *)pSubHeader)[1];
    nFlags &= 0xF800;
    if (pConnection->State != 0) {
        if (nFlags & 0x4000) {
            seq = rt_udp_get_sequence_id(pSubHeader);
            cur = pConnection->RecvSeqB;
            if (cur >= 0x7FFF) {
                if ((int)(cur - 0x7FFF) < (int)seq && !(cur < seq)) {
                    *pbDuplicate = 1;
                    return 0;
                }
            } else {
                if (!(cur < seq) || (int)(*(volatile RT_U2BYTE *)&pConnection->RecvSeqB + 0x7FFF) < (int)seq) {
                    *pbDuplicate = 1;
                    return 0;
                }
            }
            pNode = 0;
            if (&pConnection->RecvBuf != 0)
                pNode = pConnection->RecvBuf.pHead;
            for (; pNode; pNode = pNode->next) {
                if (pNode->nDataSize != 0) {
                    pSub2 = (RT_UDP_SUB_HEADER *)(pNode + 1);
                    ((RT_U1BYTE *)&nFlags2)[0] = ((RT_U1BYTE *)pSub2)[0];
                    ((RT_U1BYTE *)&nFlags2)[1] = ((RT_U1BYTE *)pSub2)[1];
                    nFlags2 &= 0xF800;
                    if ((nFlags & 0x4000) && (nFlags2 & 0x4000)) {
                        if (seq == rt_udp_get_sequence_id(pSub2)) {
                            *pbDuplicate = 1;
                            break;
                        }
                    }
                }
            }
        } else if (nFlags & 0x2000) {
            if ((short)(pConnection->RecvSeqA - rt_udp_get_sequence_id(pSubHeader)) >= 0) {
                *pbDuplicate = 1;
                if (pConnection->RecvSeqA < 0x7FFF) {
                    if ((short)rt_udp_get_sequence_id(pSubHeader) < 0) {
                        pConnection->RecvSeqA = rt_udp_get_sequence_id(pSubHeader);
                        *pbDuplicate = 0;
                    }
                }
            }
        }
    }
    return 0;
}

extern RT_RESULT rt_time_elapsed_usecs(RT_U4BYTE *start, RT_U4BYTE *pElapsed);

RT_RESULT MEDIUS_UDP_SECTION(rt_udp_calculate_rto) rt_udp_calculate_rto(RT_UDP_ICONNECTION *pConnection, RT_U4BYTE *pSendTime)
{
    RT_U4BYTE rtt;
    RT_U4BYTE srtt;
    RT_U4BYTE rttvar;
    RT_U4BYTE extra;

    if (pConnection == 0) return 2;
    rt_time_elapsed_usecs(pSendTime, &rtt);
    srtt = pConnection->LatencyC;
    rttvar = pConnection->RttVar;
    if (rtt < pConnection->LatencyB) pConnection->LatencyB = rtt / 1000;
    if (pConnection->LatencyA < rtt) pConnection->LatencyA = rtt / 1000;
    if (srtt == 0) {
        srtt = rtt;
        rttvar = srtt >> 1;
    } else {
        rttvar = ((rttvar * 3) >> 2) + __builtin_abs((int)(srtt - rtt)) / 4;
        srtt = ((srtt * 7) >> 3) + (rtt >> 3);
    }
    extra = (rttvar * 4 < 16) ? 16 : rttvar * 4;
    pConnection->Rto = (srtt + extra) / 1000;
    pConnection->LatencyC = srtt;
    pConnection->RttVar = rttvar;
    return 0;
}

RT_RESULT MEDIUS_UDP_SECTION(rt_udp_create_shared_channel_data) rt_udp_create_shared_channel_data(RT_UDP_ICHANNEL *piChannel)
{
    RT_COMM_PARAMS params;
    RT_LINKADDRESS addr;
    RT_RESULT result;

    result = rt_comm_startup();
    if (result) return result;
    rt_comm_linkaddress_setnull(&addr);
    rt_memory_allocate_init_zero(&piChannel->pScratchBuf, 0x5AA);
    if (piChannel->pScratchBuf == 0) return 100;
    rt_memory_allocate_init_zero(&piChannel->pRecvBuf, 0x5AA);
    if (piChannel->pRecvBuf == 0) return 100;
    memset(&params, 0, sizeof(params));
    params.MaxPacketSize = 0x5AA;
    params.Type = 1;
    result = rt_comm_create(&piChannel->iChannel, addr, piChannel->BindPort, &params);
    if (result) return result;
    result = rt_comm_get_local_port(piChannel->iChannel, &piChannel->BindPort);
    if (result) return result;
    result = rt_comm_get_local_ip(&piChannel->LocalIP);
    if (result) return result;
    return rt_comm_get_broadcast_ip(&piChannel->BroadcastIP);
}

int MEDIUS_UDP_SECTION(rt_udp_destroy_shared_channel_data) rt_udp_destroy_shared_channel_data(RT_UDP3_SHARED *p)
{
    void *u;
    rt_comm_destroy(p->comm);
    rt_memory_free(&p->m58);
    rt_memory_free(&p->m5c);
    u = p->upnp;
    if (u) {
        rt_upnp_destroy(u);
        p->upnp = 0;
    }
    rt_comm_shutdown();
    return 0;
}

void MEDIUS_UDP_SECTION(rt_udp_uber_resolve_cb) rt_udp_uber_resolve_cb(RT_U4BYTE a, RT_U4BYTE b, RT_U4BYTE c, RT_LINKADDRESS addr, RT_U4BYTE port, RT_UDP_ICHANNEL *piChannel)
{
    if (piChannel != 0) {
        piChannel->bResolving = 0;
        piChannel->pResolveCallback(piChannel, b, addr, port, piChannel->pResolveUserData);
    }
}

RT_RESULT MEDIUS_UDP_SECTION(rt_udp_get_inactivity_timeout) rt_udp_get_inactivity_timeout(RT_U4BYTE *pnmsecs)
{
    *pnmsecs = mediusUdpInactivityTimeout;
    return 0;
}

RT_RESULT MEDIUS_UDP_SECTION(rt_udp_set_connection_inactivity_timeout) rt_udp_set_connection_inactivity_timeout(RT_UDP_ICONNECTION *pConnection, RT_U4BYTE msecs)
{
    RT_RESULT result = 2;
    if (msecs != 0) {
        pConnection->InactivityTimeout = msecs;
        result = 0;
    }
    return result;
}

RT_RESULT MEDIUS_UDP_SECTION(rt_udp_get_latency_info) rt_udp_get_latency_info(RT_UDP_ICONNECTION *pConnection, RT_UDP_LATENCY_INFO *pInfo)
{
    if (pConnection == 0) {
        return 0xD2F3;
    }
    if (pConnection->State != 0xD) {
        return 0xD2F3;
    }
    if (pInfo == 0) {
        return 2;
    }
    pInfo->a = pConnection->LatencyA;
    pInfo->b = pConnection->LatencyB;
    pInfo->c = pConnection->LatencyC;
    return 0;
}

RT_RESULT MEDIUS_UDP_SECTION(rt_udp_get_pool_used) rt_udp_get_pool_used(RT_UDP_ICHANNEL *p)
{
    if (p == 0) return 2;
    return rt_list_buf_get_pool_used(&p->BufferPool);
}
