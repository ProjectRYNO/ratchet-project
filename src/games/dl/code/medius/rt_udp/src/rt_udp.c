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
    /* 0x04 */ char pad4[0x8 - 0x4];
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
    /* 0x6a */ char pad6a[0x70 - 0x6A];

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
    char pad18[0x30 - 0x18];
    int (*fn30)(int a, RT_U4BYTE keyIndex, void *pOut);
    char pad34[0x50 - 0x34];
    int (*fn50)(int a, RT_U4BYTE keyIndex);
    char pad54[0x5C - 0x54];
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
extern void rt_udp_send();
extern RT_RESULT rt_udp_send_list(RT_UDP_ICHANNEL *piChannel, RT_UDP_ICONNECTION **ppConns, int nConns, RT_U2BYTE Flags, RT_DATA_VECTOR *pVector);
extern void rt_udp_send_unconnected();
extern void rt_udp_broadcast();
RT_RESULT rt_udp_listen(RT_UDP_ICHANNEL *piChannel, RT_U4BYTE bListen);
RT_RESULT rt_udp_deny(RT_UDP_ICHANNEL *piChannel, RT_UDP_ICONNECTION *pConnection);
extern void rt_udp_pre_accept();
extern void rt_udp_event_check();
extern void rt_udp_mgr_create();
extern void rt_udp_mgr_destroy();
extern void rt_udp_mgr_get_channel_ref();
extern void rt_udp_mgr_release_channel_ref();
extern void rt_udp_mgr_find_channel_ref();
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

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/rt_udp/src/rt_udp", rt_udp_buffer_ack);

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

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/rt_udp/src/rt_udp", rt_udp_create);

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

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/rt_udp/src/rt_udp", rt_udp_connect);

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

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/rt_udp/src/rt_udp", rt_udp_send);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/rt_udp/src/rt_udp", rt_udp_send_list);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/rt_udp/src/rt_udp", rt_udp_send_unconnected);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/rt_udp/src/rt_udp", rt_udp_broadcast);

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

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/rt_udp/src/rt_udp", rt_udp_pre_accept);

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

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/rt_udp/src/rt_udp", rt_udp_event_check);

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

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/rt_udp/src/rt_udp", rt_udp_send_messages);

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

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/rt_udp/src/rt_udp", rt_udp_send_broadcasts);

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

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/rt_udp/src/rt_udp", rt_udp_process_message);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/rt_udp/src/rt_udp", rt_udp_process_version_exchange);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/rt_udp/src/rt_udp", rt_udp_send_version_exchange);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/rt_udp/src/rt_udp", FUN_01ec0fa8);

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

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/rt_udp/src/rt_udp", rt_udp_process_data);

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

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/rt_udp/src/rt_udp", rt_udp_find_connection);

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

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/rt_udp/src/rt_udp", rt_udp_calculate_rto);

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
