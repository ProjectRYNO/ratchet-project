#include "common.h"

#define MEDIUS_P2P_SECTION(name) __attribute__((section(".medius_p2p_" #name)))

// Retained assembly and compiled functions keep their original retail slots.
#if !defined(M2CTX) && !defined(PERMUTER) && !defined(ALLOW_NONMATCHING)
#undef INCLUDE_ASM
#define INCLUDE_ASM(FOLDER, NAME) \
    __asm__(".section .medius_p2p_" #NAME ",\"ax\",@progbits\n" \
            ".set noat\n.set noreorder\n" \
            ".include \"" FOLDER "/" #NAME ".s\"\n" \
            ".set reorder\n.set at\n.text\n")
#endif

typedef unsigned int RT_U4BYTE;
typedef unsigned short RT_U2BYTE;
typedef unsigned char RT_U1BYTE;
typedef int RT_RESULT;
typedef unsigned short RT_PEER_INDEX;
typedef unsigned short RT_UDP_PORT;
typedef void (*RT_UDP_EVENT_CALLBACK)();
typedef void (*RT_UDP_DATA_CALLBACK)();

typedef struct {
    RT_U4BYTE Addr[2];
} RT_LINKADDRESS;

typedef struct { // 0x50
    /* 0x00 */ int state;
    /* 0x04 */ void *pConnection;
    /* 0x08 */ void *pAltConnection;
    /* 0x0c */ int bConn;
    /* 0x10 */ int bAltConn;
    /* 0x14 */ RT_U4BYTE BroadcastIndex;
    /* 0x18 */ RT_U4BYTE bSendBroadcasts;
    /* 0x1c */ int bConnectComplete;
    /* 0x20 */ int bCoordinateDone;
    /* 0x24 */ unsigned short s24;
    /* 0x26 */ char pad26[2];
    /* 0x28 */ RT_LINKADDRESS Address;
    /* 0x30 */ RT_U4BYTE Port;
    /* 0x34 */ unsigned short connId;
    /* 0x36 */ char a36[8];
    /* 0x3e */ unsigned short sendSeq[4];
    /* 0x46 */ char pad46[2];
    /* 0x48 */ RT_U4BYTE bIgnore;
    /* 0x4c */ void *pMask;
} RT_P2P_PEER;

typedef struct { // 0xc
    /* 0x00 */ void *pConnection;
    /* 0x04 */ RT_U4BYTE StartTime[2];
} RT_P2P_BACKLOG_ENTRY;

typedef struct { // 0x18
    /* 0x00 */ RT_P2P_PEER **pPeers;
    /* 0x04 */ RT_P2P_PEER *pNeighbors[3];
    /* 0x10 */ RT_U4BYTE nPeers;
    /* 0x14 */ RT_U4BYTE Type;
} RT_OVERLAY_INFO;

typedef struct {
    RT_U1BYTE pad0[2];
    RT_U1BYTE Index;
    RT_U1BYTE pad3;
} RT_BROADCAST_MSG;

typedef void (*RT_P2P_CB)(RT_PEER_INDEX peerIndex, RT_U4BYTE index, void *pUserData);

typedef void (*RT_P2P_CB_A)(void *pUserData);
typedef void (*RT_P2P_CB_B)(RT_PEER_INDEX peerIndex, void *pUserData);
typedef void (*RT_P2P_CB_C)(RT_PEER_INDEX peerIndex, RT_U4BYTE a, RT_U4BYTE b, void *pUserData);
typedef void (*RT_P2P_CB_D)(RT_PEER_INDEX peerIndex, RT_U1BYTE *pData, RT_U4BYTE size, void *pUserData);
typedef void (*RT_P2P_CB_E)(void *pUserData, RT_PEER_INDEX peerIndex);
typedef void (*RT_P2P_CB4)(RT_PEER_INDEX peerIndex, RT_U4BYTE a, RT_U4BYTE error, void *pUserData);
typedef struct { // 0x21c
    /* 0x000 */ void *channel;
    /* 0x004 */ RT_P2P_BACKLOG_ENTRY Backlog[32];
    /* 0x184 */ RT_P2P_PEER *PeerInfo;
    /* 0x188 */ RT_OVERLAY_INFO *OverlayInfo;
    /* 0x18c */ RT_U1BYTE nCurrentOverlay;
    /* 0x18d */ char pad18d[0x190 - 0x18D];
    /* 0x190 */ RT_P2P_PEER **pPeerList;
    /* 0x194 */ void **pSendList;
    /* 0x198 */ void *grid;
    /* 0x19c */ RT_PEER_INDEX MaxPeers;
    /* 0x19e */ RT_U2BYTE nConnected;
    /* 0x1a0 */ RT_U2BYTE nPendingCoordinate;
    /* 0x1a2 */ RT_PEER_INDEX HostPeerIndex;
    /* 0x1a4 */ RT_PEER_INDEX MyPeerIndex;
    /* 0x1a6 */ char pad1a6[0x1A8 - 0x1A6];
    /* 0x1a8 */ RT_U4BYTE nLocalBroadcastTests;
    /* 0x1ac */ RT_U4BYTE LocalBroadcastTime[2];
    /* 0x1b4 */ char pad1b4[0x1B8 - 0x1B4];
    /* 0x1b8 */ RT_U4BYTE bReceiveBroadcasts;
    /* 0x1bc */ RT_U4BYTE bLocalBroadcastTest;
    /* 0x1c0 */ RT_U4BYTE bTimebase;
    /* 0x1c4 */ RT_U4BYTE bCoordinated;
    /* 0x1c8 */ RT_U4BYTE m1C8;
    /* 0x1cc */ RT_U2BYTE nVirtualPort;
    /* 0x1ce */ char pad1ce[0x1D0 - 0x1CE];
    /* 0x1d0 */ RT_U4BYTE nSendBufSize;
    /* 0x1d4 */ RT_U4BYTE nRecvBufSize;
    /* 0x1d8 */ RT_U4BYTE nOverlays;
    /* 0x1dc */ RT_U4BYTE DefaultOverlayType;
    /* 0x1e0 */ RT_U2BYTE nSessionConnId;
    /* 0x1e2 */ RT_U2BYTE nCoordConnId;
    /* 0x1e4 */ RT_U4BYTE bEnabDisconnectFwd;
    /* 0x1e8 */ RT_U4BYTE bTimebaseSynced;
    /* 0x1ec */ void *pGridCallback;
    /* 0x1f0 */ RT_P2P_CB4 pErrorCallback;
    /* 0x1f4 */ RT_P2P_CB_A pf1F4;
    /* 0x1f8 */ RT_P2P_CB_B pf1F8;
    /* 0x1fc */ RT_P2P_CB pConnectCallback;
    /* 0x200 */ void (*pMsgCallback)(RT_PEER_INDEX, RT_U1BYTE *, int, void *, void *);
    /* 0x204 */ RT_P2P_CB pBroadcastCallback;
    /* 0x208 */ RT_P2P_CB_C pf208;
    /* 0x20c */ RT_P2P_CB_D pf20C;
    /* 0x210 */ RT_P2P_CB_E pf210;
    /* 0x214 */ RT_P2P_CB pCoordinateCallback;
    /* 0x218 */ void *pUserData;
} RT_P2P;

typedef struct {
    RT_U4BYTE a;
    RT_U4BYTE b;
    RT_U4BYTE c;
    RT_U4BYTE d;
} RT_P2P_INTERFACE_PARAMS;

typedef struct {
    char pad0[0x84];
    RT_U4BYTE a;
    RT_U4BYTE b;
    RT_U4BYTE d;
    RT_U4BYTE c;
} RT_UDP_INTERFACE;

typedef struct {
    void *pData;
    RT_U4BYTE nLength;
} RT_VEC_ENTRY;
typedef struct {
    RT_VEC_ENTRY e[8];
    RT_U4BYTE nTotal;
    RT_U4BYTE nCount;
} RT_VEC;
typedef struct {
    RT_U2BYTE type;
    RT_U1BYTE flag;
    RT_U1BYTE pad;
} RT_P2P_MSG4;
typedef struct {
    RT_U2BYTE type;
    RT_U2BYTE peerIndex;
    RT_U2BYTE connId;
} RT_P2P_MSG6;
typedef struct {
    RT_U1BYTE b0;
    RT_U1BYTE b1;
    RT_U1BYTE overlayIndex;
    RT_U1BYTE b3;
} RT_P2P_JOIN_MSG;
typedef struct {
    RT_U2BYTE type;
} RT_P2P_MSG2;
typedef struct {
    RT_U1BYTE b[12];
} RT_P2P_MSG12;
typedef union {
    RT_P2P_MSG12 raw;
    struct {
        RT_U1BYTE b0;
        RT_U1BYTE b1;
        RT_U1BYTE overlayIndex;
        RT_U1BYTE b3;
        RT_PEER_INDEX peerIndex;
        RT_U2BYTE pad6;
        RT_U4BYTE bIgnore;
    } s;
} RT_P2P_IGNORE_MSG;
typedef struct {
    RT_LINKADDRESS IP;
    RT_U4BYTE Port;
} RT_P2P_ADDR_PORT;
typedef struct {
    char pad0[0x24];
    int (*fn24)(int a, int b, void *key);
    int (*fn28)(int a, int b, void *key);
    char pad2c[0x54 - 0x2C];
    int (*fn54)(void *key);
} RT_CRYPT_INTERFACE;
typedef void (*RT_P2P_EVENT_HANDLER)(RT_P2P *p, void *pConnection, int Error);
typedef struct { // 0x18
    RT_LINKADDRESS ExtIP;
    RT_LINKADDRESS IntIP;
    RT_U4BYTE ExtPort;
    RT_U4BYTE IntPort;
} RT_P2P_ADDRESS_LIST;
typedef struct {
    RT_U2BYTE type;
    RT_U1BYTE overlayIndex;
    RT_U1BYTE pad;
    RT_U4BYTE Type;
} RT_P2P_OVERLAY_TYPE_MSG;
typedef struct {
    RT_U1BYTE b[8];
} RT_P2P_MSG8;
typedef union {
    RT_P2P_MSG8 raw;
    RT_P2P_OVERLAY_TYPE_MSG s;
} RT_P2P_OVERLAY_TYPE_UNION;
typedef struct {
    RT_U2BYTE type;
    RT_U1BYTE overlayIndex;
    RT_U1BYTE pad;
    RT_PEER_INDEX peerIndex;
    RT_U2BYTE pad6;
    RT_U4BYTE bIgnore;
} RT_P2P_IGNORE_SEND_MSG;
typedef struct { // 0x8c
    /* 0x00 */ void *create;
    /* 0x04 */ void *destroy;
    /* 0x08 */ void *get_current_address_type;
    /* 0x0c */ void *get_peer_address;
    /* 0x10 */ void *get_my_address;
    /* 0x14 */ void *get_my_peer_index;
    /* 0x18 */ void *get_host_index;
    /* 0x1c */ void *get_virtual_port;
    /* 0x20 */ void *get_buffer_stats;
    /* 0x24 */ void *get_peer_buffer_stats;
    /* 0x28 */ void *set_send_aggregation;
    /* 0x2c */ void *host;
    /* 0x30 */ void *incoming_peer;
    /* 0x34 */ void *connect;
    /* 0x38 */ void *disconnect;
    /* 0x3c */ void *tick;
    /* 0x40 */ void *update;
    /* 0x44 */ void *send;
    /* 0x48 */ void *send_list;
    /* 0x4c */ void *receive_broadcasts;
    /* 0x50 */ void *send_to;
    /* 0x54 */ void *get_max_peers;
    /* 0x58 */ void *set_max_peers;
    /* 0x5c */ void *set_overlay_type;
    /* 0x60 */ void *join_overlay;
    /* 0x64 */ void *quit_overlay;
    /* 0x68 */ void *quit_all_overlays;
    /* 0x6c */ void *ignore_peer_in_overlay;
    /* 0x70 */ void *get_overlay_peer_count;
    /* 0x74 */ void *is_peer_in_overlay;
    /* 0x78 */ void *send_overlay;
    /* 0x7c */ void *send_token_msg;
    /* 0x80 */ void *send_token_list_msg;
    /* 0x84 */ void *token_event_notify;
    /* 0x88 */ void *get_latency_info;
} RT_P2P_INTERFACE;
typedef struct { // 0x24
    /* 0x00 */ RT_U2BYTE type;
    /* 0x02 */ RT_U2BYTE pad2;
    /* 0x04 */ RT_LINKADDRESS ExtIP;
    /* 0x0c */ RT_LINKADDRESS IntIP;
    /* 0x14 */ RT_U2BYTE ExtPort;
    /* 0x16 */ RT_U2BYTE IntPort;
    /* 0x18 */ RT_PEER_INDEX peerIndex;
    /* 0x1a */ RT_PEER_INDEX hostIndex;
    /* 0x1c */ RT_U2BYTE connId;
    /* 0x1e */ RT_U2BYTE s24;
    /* 0x20 */ RT_U2BYTE pad20;
    /* 0x22 */ RT_U1BYTE bEnabDisconnectFwd;
    /* 0x23 */ RT_U1BYTE pad23;
} RT_P2P_NEW_PEER_MSG;
extern RT_UDP_INTERFACE *gUDPInterfacePtr;

void rt_p2p_resolve_interface(void);
RT_RESULT NetUseUDP(void);
RT_RESULT rt_udp_get_local_address(void *channel, RT_LINKADDRESS *pIP, RT_U4BYTE *pPort);
RT_RESULT rt_udp_get_resolved_address(void *channel, RT_LINKADDRESS *pIP, RT_U4BYTE *pPort);
RT_RESULT rt_udp_get_latency_info(void *pConnection, void *pInfo);

typedef struct {
    char b[6];
} RT_P2P3_MSG6;
typedef union {
    RT_P2P3_MSG6 s;
    unsigned short h[3];
} RT_P2P3_MSG6U;
extern int rt_udp_send(void *ch, void *conn, unsigned int a, void *b);
extern void *memset(void *, int, unsigned int);
extern int rt_p2p_generate_grid_add_peer(RT_P2P *p, char idx);
// Declared short so the event handlers keep retail's jal + jr instead of a tail call;
// the real return type is RT_RESULT (MEDIUS.md batch 23).
extern short rt_p2p_generic_disconnect(RT_P2P *p, void *conn, int a, int b);
extern int rt_time_start(void *t);
extern int rt_udp_deny(void *ch, void *conn);
extern int rt_msg_get_u2byte(unsigned char *buffer, unsigned short *value);
extern int rt_msg_get_ubyte(RT_U1BYTE *buffer, RT_U1BYTE *value);
extern int rt_token_is_valid(RT_U4BYTE id);
extern void *memcpy(void *, const void *, unsigned int);
typedef void (*RT_P2P_TOKEN_CB9)(void *pUserData, RT_U4BYTE a, RT_U4BYTE b, RT_U1BYTE *data, RT_U4BYTE len, RT_U4BYTE flags, RT_U2BYTE *list, RT_U4BYTE n, RT_U4BYTE type);
typedef void (*RT_P2P_TOKEN_CB7)(void *pUserData, RT_U4BYTE a, RT_U1BYTE *data, RT_U4BYTE len, RT_U4BYTE flags, RT_U4BYTE type, RT_U4BYTE peer);
void rt_p2p_reset_peer_info(RT_P2P *p, RT_P2P_PEER *peer);
void rt_p2p_get_my_peer_status(RT_P2P *p, int *status, RT_PEER_INDEX *idx);
RT_U2BYTE rt_p2p_pack_type(int type, RT_U2BYTE size);
extern RT_RESULT rt_p2p_isend_list(RT_P2P *p, RT_P2P_PEER **list, int n, unsigned short flags, RT_VEC *vec);
extern RT_RESULT rt_p2p_complete_connection(RT_P2P *p);
RT_RESULT rt_p2p_send_local_broadcast_tests(RT_P2P *p);
RT_RESULT rt_p2p_timeout_backlog_connection(RT_P2P *p);
RT_RESULT rt_p2p_send_peer_updates(RT_P2P *p);
RT_RESULT rt_p2p_timebase_query(RT_P2P *p);
extern RT_RESULT rt_timebase_is_query_ready(int *pReady);
extern RT_RESULT rt_udp_get_inactivity_timeout(RT_U4BYTE *pTimeout);
extern RT_RESULT rt_udp_set_connection_inactivity_timeout(void *pConnection, RT_U4BYTE timeout);
extern RT_RESULT rt_p2p_update_grid(RT_P2P *p, RT_OVERLAY_INFO *ov, RT_PEER_INDEX myIndex);
extern void rt_comm_linkaddress_setnull(RT_LINKADDRESS *a);
extern RT_CRYPT_INTERFACE *gCryptInterfacePtr;
int rt_p2p_isend(RT_P2P *p, RT_P2P_PEER *peer, unsigned short flags, RT_VEC *vec);
extern RT_RESULT rt_time_elapsed(RT_U4BYTE *start, RT_U4BYTE *pElapsed);
extern void rt_udp_disconnect(void *channel, void *pConnection);
extern RT_RESULT rt_udp_get_address(void *channel, void *pConnection, RT_LINKADDRESS *pIP, RT_U4BYTE *pPort);
extern RT_U4BYTE rt_comm_linkaddress_isequal(RT_LINKADDRESS LinkAddr1, RT_LINKADDRESS LinkAddr2);
extern RT_RESULT rt_udp_broadcast(void *channel, int a, RT_VEC *vec);
RT_PEER_INDEX rt_p2p_get_peer_by_connection(RT_P2P *ip2p, void *pConnection);
extern void rt_p2p_send_peer_info(RT_P2P *p, RT_P2P_PEER *peer, RT_PEER_INDEX peerIndex);
void rt_p2p_unpack_type(RT_U1BYTE *pMsg, RT_U4BYTE *pType, RT_U2BYTE *pIndex);
RT_RESULT rt_p2p_process_internal_message(RT_P2P *p, RT_PEER_INDEX peerIndex, RT_U4BYTE type, RT_U1BYTE *pData, RT_U4BYTE size, void *pArg);
extern RT_RESULT rt_timebase_get_localtime(RT_U4BYTE *pTime);
extern int rt_msg_set_u4byte(RT_U1BYTE *buffer, RT_U4BYTE value);
extern int rt_msg_set_u2byte(RT_U1BYTE *buffer, RT_U2BYTE value);
extern RT_RESULT rt_p2p_quit_overlay(RT_P2P *p, RT_U1BYTE overlayIndex);
extern RT_RESULT rt_udp_send_list(void *channel, void **pConns, RT_U4BYTE n, unsigned short flags, RT_VEC *vec);
RT_PEER_INDEX rt_p2p_find_free_peer_index(RT_P2P *p);
int rt_p2p_save_backlog_connection(RT_P2P *b, void *conn);
extern RT_RESULT rt_udp_get_virtual_port(void *pConnection, RT_U2BYTE *pPort);
RT_RESULT rt_p2p_set_host_inactivity_timeout_connection(RT_P2P *ip2p, void *pConnection);
extern void rt_udp_set_peer_id(void *pConnection, RT_U4BYTE nPeerID);
extern RT_RESULT rt_udp_accept(void *channel, void *pConnection);
extern RT_RESULT rt_udp_set_buffer_size(void *channel, void *pConnection, RT_U4BYTE which, RT_U4BYTE size);
extern int rt_msg_get_u4byte(RT_U1BYTE *buffer, RT_U4BYTE *value);
extern void rt_timebase_reset_globaltime(RT_U4BYTE t);
extern int rt_timebase_update_globaltime(RT_U4BYTE roundTrip, RT_U4BYTE serverTime);
extern RT_RESULT rt_timebase_get_globaltime(RT_U4BYTE *pTime);
void rt_p2p_disconnect(RT_P2P *p);
extern RT_RESULT rt_memory_free(void *p);
extern void rt_udp_mgr_release_channel_ref(RT_U2BYTE port);
extern RT_RESULT rt_p2p_get_peer_grid_edges(RT_P2P *p, RT_U4BYTE nPeers, RT_PEER_INDEX pos, signed char **ppEdges);
extern RT_RESULT rt_p2p_create();
RT_RESULT rt_p2p_get_current_address_type(RT_P2P *ip2p, RT_PEER_INDEX peerIndex, int *pType);
RT_RESULT rt_p2p_get_my_address(RT_P2P *ip2p, RT_U4BYTE type, RT_LINKADDRESS *pIP, RT_U4BYTE *pPort);
RT_RESULT rt_p2p_get_my_peer_index(RT_P2P *ip2p, RT_PEER_INDEX *pMyIndex);
RT_RESULT rt_p2p_get_host_index(RT_P2P *ip2p, RT_PEER_INDEX *pPeerIndex);
RT_RESULT rt_p2p_get_virtual_port(RT_P2P *ip2p, RT_U2BYTE *pnVirtualPort);
RT_RESULT rt_p2p_get_buffer_stats(RT_P2P *p, RT_U4BYTE *pSendUsed, RT_U4BYTE *pRecvUsed, RT_U4BYTE *pSendPct, RT_U4BYTE *pRecvPct);
RT_RESULT rt_p2p_get_peer_buffer_stats(RT_P2P *p, RT_PEER_INDEX peerIndex, RT_U4BYTE *pSendUsed, RT_U4BYTE *pSendSize, RT_U4BYTE *pRecvUsed, RT_U4BYTE *pRecvSize);
RT_RESULT rt_p2p_set_send_aggregation(RT_P2P *ip2p, RT_U4BYTE AggregateMsecs);
RT_RESULT rt_p2p_host(RT_P2P *p, short *pPeerIndex);
extern int rt_p2p_incoming_peer();
extern int rt_p2p_connect();
RT_RESULT rt_p2p_tick(RT_P2P *ip2p);
RT_RESULT rt_p2p_update(RT_P2P *p);
RT_RESULT rt_p2p_send(RT_P2P *p, RT_PEER_INDEX peerIndex, RT_U2BYTE flags, RT_VEC *vec);
extern void rt_p2p_send_list();
RT_RESULT rt_p2p_receive_broadcasts(RT_P2P *p, RT_U4BYTE flag);
RT_RESULT rt_p2p_send_to(RT_P2P *ip2p, RT_LINKADDRESS IPAddress, RT_U4BYTE Port, void *pVector);
RT_RESULT rt_p2p_get_max_peers(RT_P2P *ip2p, RT_U4BYTE *pMaxPeers);
RT_RESULT rt_p2p_set_max_peers(RT_P2P *ip2p, RT_U4BYTE nMaxPeers);
RT_RESULT rt_p2p_set_overlay_type(RT_P2P *p, RT_U1BYTE overlayIndex, RT_U4BYTE type);
RT_RESULT rt_p2p_join_overlay(RT_P2P *p, RT_U1BYTE overlayIndex);
RT_RESULT rt_p2p_get_overlay_peer_count(RT_P2P *ip2p, RT_U1BYTE overlayIndex, RT_U4BYTE *pCount);
RT_RESULT rt_p2p_is_peer_in_overlay(RT_P2P *ip2p, RT_U1BYTE overlayIndex, RT_PEER_INDEX peerIndex, RT_U4BYTE *pResult);

extern int rt_msg_set_ubyte(RT_U1BYTE *buffer, RT_U1BYTE value);

static inline void SendOverlayIovPush(RT_VEC *l, void *p, int n) {
    if ((int)l->nCount < 8) {
        l->e[l->nCount].pData = p;
        l->e[l->nCount].nLength = n;
        l->nTotal += n;
        l->nCount++;
    }
}
RT_RESULT rt_p2p_send_overlay(RT_P2P *session, unsigned char group_index, unsigned char stream, unsigned short send_flags, unsigned char priority, RT_VEC *spans);
typedef struct { unsigned short message_header; unsigned short sequence; unsigned short sender_index; unsigned char group_and_stream; unsigned char priority_and_flags; } SendOverlayMessage;
RT_RESULT rt_p2p_send_token_msg(RT_P2P *p, int tokenID, unsigned int ownerID, int msgType, RT_PEER_INDEX peerIndex);
RT_RESULT rt_p2p_send_token_list_msg(RT_P2P *p, unsigned int tokenID, unsigned char count, unsigned char *pList, int msgType, unsigned short *pOwners, unsigned int nOwners, RT_PEER_INDEX peerIndex);
RT_RESULT rt_p2p_get_latency_info(RT_P2P *ip2p, RT_PEER_INDEX peerIndex, void *pInfo);
extern char mediusCommInetBuffer[];
extern RT_P2P_INTERFACE *gP2PInterfacePtr;
RT_RESULT FUN_01ebc970(RT_P2P *p, RT_U2BYTE ownerID, RT_U2BYTE tokenID, unsigned char *pList, int count, unsigned int listTokenID, int event);
extern RT_RESULT rt_udp_get_buffer_stats(void *channel, void *pConnection, RT_U4BYTE which, RT_U4BYTE *pSize, RT_U4BYTE *pUsed, RT_U4BYTE *pPercent);
extern RT_RESULT rt_p2p_process_new_peer(RT_P2P *p, RT_PEER_INDEX peerIndex, RT_U1BYTE *pData, RT_U4BYTE size);
RT_RESULT rt_p2p_process_connect_complete(RT_P2P *p, RT_PEER_INDEX peerIndex, RT_U1BYTE *pData, RT_U4BYTE size);
RT_RESULT rt_p2p_process_coordinate_data(RT_P2P *p, RT_PEER_INDEX peerIndex, RT_U1BYTE *pData, RT_U4BYTE size);
RT_RESULT rt_p2p_process_broadcast_update(RT_P2P *ip2p, RT_PEER_INDEX peerIndex, RT_U1BYTE *pData, RT_U4BYTE size);
RT_RESULT rt_p2p_process_broadcast_disconnect(RT_P2P *p, RT_PEER_INDEX peerIndex, RT_U1BYTE *pData, RT_U4BYTE size);
RT_RESULT rt_p2p_process_connection_detached(RT_P2P *p, RT_PEER_INDEX peerIndex, RT_U1BYTE *pData, RT_U4BYTE size);
RT_RESULT rt_p2p_process_local_broadcast_test(RT_P2P *ip2p, RT_PEER_INDEX peerIndex, RT_U1BYTE *pData, RT_U4BYTE size);
RT_RESULT rt_p2p_process_overlay_type(RT_P2P *p, RT_PEER_INDEX peerIndex, RT_U1BYTE *pData, RT_U4BYTE size);
extern RT_RESULT rt_p2p_process_join_overlay(RT_P2P *p, RT_PEER_INDEX peerIndex, RT_U1BYTE *pData, RT_U4BYTE size);
extern RT_RESULT rt_p2p_process_join_response(RT_P2P *p, RT_PEER_INDEX peerIndex, RT_U1BYTE *pData, RT_U4BYTE size);
extern RT_RESULT rt_p2p_process_quit_overlay(RT_P2P *p, RT_PEER_INDEX peerIndex, RT_U1BYTE *pData, RT_U4BYTE size);
RT_RESULT rt_p2p_process_ignore_update(RT_P2P *p, RT_PEER_INDEX peerIndex, RT_U1BYTE *pData, RT_U4BYTE size);
extern RT_RESULT rt_p2p_process_grid_data(RT_P2P *p, RT_PEER_INDEX peerIndex, RT_U1BYTE *pData, RT_U4BYTE size);
extern RT_RESULT rt_p2p_process_token_data(RT_P2P *p, RT_PEER_INDEX peerIndex, RT_U1BYTE *pData, RT_U4BYTE size);
extern RT_RESULT rt_p2p_process_timebase_data(RT_P2P *p, RT_PEER_INDEX peerIndex, RT_U1BYTE *pData, RT_U4BYTE size);
extern RT_RESULT rt_p2p_process_game_session_key(RT_P2P *p, RT_PEER_INDEX peerIndex, RT_U1BYTE *pData, RT_U4BYTE size);
RT_RESULT rt_p2p_process_peer_host_query(RT_P2P *p, RT_PEER_INDEX peerIndex, RT_U1BYTE *pData, RT_U4BYTE size);
RT_RESULT rt_p2p_send_new_peer_info(RT_P2P *p, RT_PEER_INDEX peerIndex, RT_U4BYTE nWords);
RT_RESULT rt_p2p_get_peer_address(RT_P2P *p, RT_PEER_INDEX peerIndex, int type, RT_LINKADDRESS *pIP, RT_U4BYTE *pPort);
RT_RESULT rt_p2p_quit_all_overlays(RT_P2P *p);
void rt_p2p_handle_connect_event(RT_P2P *p, void *pConnection, int Error);
void rt_p2p_handle_connected_event(RT_P2P *p, void *pConnection);
void rt_p2p_handle_timeout_event(RT_P2P *p, void *pConnection, int Error);
int rt_p2p_handle_closed_event(RT_P2P *piP2P, void *pConnection, int Error);
int rt_p2p_handle_reset_event(RT_P2P *piP2P, void *pConnection, int Error);
int rt_p2p_handle_error_event(RT_P2P *piP2P, void *pConnection, int Error);
void rt_p2p_destroy(RT_P2P *piP2P);
RT_RESULT rt_p2p_ignore_peer_in_overlay(RT_P2P *p, RT_U1BYTE overlayIndex, RT_PEER_INDEX peerIndex, RT_U4BYTE bIgnore);

RT_RESULT MEDIUS_P2P_SECTION(NetUsePeerToPeer) NetUsePeerToPeer(RT_P2P_INTERFACE_PARAMS *pParams)
{
    rt_p2p_resolve_interface();
    NetUseUDP();
    if (gUDPInterfacePtr != 0) {
        gUDPInterfacePtr->a = pParams->a;
        gUDPInterfacePtr->b = pParams->b;
        gUDPInterfacePtr->d = pParams->d;
        gUDPInterfacePtr->c = pParams->c;
    }
    return 0;
}

void MEDIUS_P2P_SECTION(rt_p2p_resolve_interface) rt_p2p_resolve_interface(void)
{
    RT_P2P_INTERFACE *p = (RT_P2P_INTERFACE *)(mediusCommInetBuffer + 0x4070);

    p->create = rt_p2p_create;
    p->destroy = rt_p2p_destroy;
    p->get_current_address_type = rt_p2p_get_current_address_type;
    p->get_peer_address = rt_p2p_get_peer_address;
    p->get_my_address = rt_p2p_get_my_address;
    p->get_my_peer_index = rt_p2p_get_my_peer_index;
    p->get_host_index = rt_p2p_get_host_index;
    p->get_virtual_port = rt_p2p_get_virtual_port;
    p->get_buffer_stats = rt_p2p_get_buffer_stats;
    p->get_peer_buffer_stats = rt_p2p_get_peer_buffer_stats;
    p->set_send_aggregation = rt_p2p_set_send_aggregation;
    p->host = rt_p2p_host;
    p->incoming_peer = rt_p2p_incoming_peer;
    p->connect = rt_p2p_connect;
    p->disconnect = rt_p2p_disconnect;
    p->tick = rt_p2p_tick;
    p->update = rt_p2p_update;
    p->send = rt_p2p_send;
    p->send_list = rt_p2p_send_list;
    p->receive_broadcasts = rt_p2p_receive_broadcasts;
    p->send_to = rt_p2p_send_to;
    p->get_max_peers = rt_p2p_get_max_peers;
    p->set_max_peers = rt_p2p_set_max_peers;
    p->set_overlay_type = rt_p2p_set_overlay_type;
    p->join_overlay = rt_p2p_join_overlay;
    p->quit_overlay = rt_p2p_quit_overlay;
    p->quit_all_overlays = rt_p2p_quit_all_overlays;
    p->ignore_peer_in_overlay = rt_p2p_ignore_peer_in_overlay;
    p->is_peer_in_overlay = rt_p2p_is_peer_in_overlay;
    p->get_overlay_peer_count = rt_p2p_get_overlay_peer_count;
    p->send_overlay = rt_p2p_send_overlay;
    p->send_token_msg = rt_p2p_send_token_msg;
    p->send_token_list_msg = rt_p2p_send_token_list_msg;
    p->token_event_notify = FUN_01ebc970;
    p->get_latency_info = rt_p2p_get_latency_info;
    gP2PInterfacePtr = p;
}

typedef enum {
    RT_P2P_OVERLAY_NONE = 0,
    RT_P2P_OVERLAY_GRID = 1
} RT_P2P_OVERLAY_TYPE;
typedef struct { // 0x54
    /* 0x00 */ RT_U4BYTE bEnabDisconnectFwd;
    /* 0x04 */ RT_U4BYTE MaxPeers;
    /* 0x08 */ RT_U4BYTE nSendBufSize;
    /* 0x0c */ RT_U4BYTE nRecvBufSize;
    /* 0x10 */ RT_U4BYTE bLocalBroadcastTest;
    /* 0x14 */ RT_U4BYTE bOverlays;
    /* 0x18 */ RT_U4BYTE bTimebase;
    /* 0x1c */ RT_U4BYTE m1C;
    /* 0x20 */ RT_U4BYTE nOverlays;
    /* 0x24 */ RT_P2P_OVERLAY_TYPE DefaultOverlayType;
    /* 0x28 */ void *pGridCallback;
    /* 0x2c */ RT_P2P_CB_A pf2C;
    /* 0x30 */ RT_P2P_CB_B pf30;
    /* 0x34 */ RT_P2P_CB pConnectCallback;
    /* 0x38 */ void (*pMsgCallback)(RT_PEER_INDEX, RT_U1BYTE *, int, void *, void *);
    /* 0x3c */ RT_P2P_CB pBroadcastCallback;
    /* 0x40 */ RT_P2P_CB_C pf40;
    /* 0x44 */ RT_P2P_CB_D pf44;
    /* 0x48 */ RT_P2P_CB_E pf48;
    /* 0x4c */ RT_P2P_CB pCoordinateCallback;
    /* 0x50 */ void *pUserData;
} RT_P2P_CREATE_PARAMS;
typedef struct { // 0x10
    RT_U2BYTE VirtualPort;
    RT_U2BYTE pad2;
    void (*pEventCb)(void *channel, void *pConnection, int event, int Error, RT_P2P *p);
    void (*pDataCb)(void *channel, void *pConnection, RT_U1BYTE *pData, int len, int peerIndex, void *pArg, RT_P2P *p);
    RT_P2P *pUserData;
} RT_P2P_CHANNEL_REF;
extern RT_RESULT rt_memory_allocate_init_zero(void *ppMem, unsigned long size);
extern unsigned int randomMT(void);
extern RT_RESULT rt_udp_mgr_get_channel_ref(RT_P2P_CHANNEL_REF *pRef, void *pOut);
extern void rt_timebase_start(void);
void rt_udp_event_cb(void *channel, void *pConnection, int event, int Error, RT_P2P *p);
void rt_udp_data_cb(void *channel, void *pConnection, RT_U1BYTE *pData, int len, int peerIndex, void *pArg, RT_P2P *p);
RT_RESULT MEDIUS_P2P_SECTION(rt_p2p_create) rt_p2p_create(RT_P2P_CREATE_PARAMS *pParams, RT_P2P **ppP2P)
{
    RT_P2P_CHANNEL_REF ref;
    RT_P2P *p = 0;
    RT_RESULT r;
    RT_RESULT err;
    RT_U4BYTE i;

    err = rt_memory_allocate_init_zero(&p, sizeof(RT_P2P));
    if (err) return err;
    *ppP2P = p;
    p->bEnabDisconnectFwd = pParams->bEnabDisconnectFwd;
    p->MaxPeers = pParams->MaxPeers;
    p->nPendingCoordinate = 0;
    p->bLocalBroadcastTest = pParams->bLocalBroadcastTest;
    p->bTimebase = pParams->bTimebase;
    p->m1C8 = pParams->m1C;
    p->bCoordinated = 1;
    p->nSendBufSize = pParams->nSendBufSize;
    p->nRecvBufSize = pParams->nRecvBufSize;
    p->pf1F4 = pParams->pf2C;
    p->pf1F8 = pParams->pf30;
    p->pConnectCallback = pParams->pConnectCallback;
    p->pMsgCallback = pParams->pMsgCallback;
    p->pBroadcastCallback = pParams->pBroadcastCallback;
    p->pf208 = pParams->pf40;
    p->pf20C = pParams->pf44;
    p->pf210 = pParams->pf48;
    p->pCoordinateCallback = pParams->pCoordinateCallback;
    p->pUserData = pParams->pUserData;
    p->HostPeerIndex = 0xFFFE;
    p->MyPeerIndex = 0xFFFE;
    p->nSessionConnId = 1;
    rt_memory_allocate_init_zero(&p->PeerInfo, p->MaxPeers * sizeof(RT_P2P_PEER));
    if (p->PeerInfo == 0) return 100;
    rt_memory_allocate_init_zero(&p->pSendList, p->MaxPeers * sizeof(void *));
    if (p->PeerInfo == 0) return 100;
    rt_memory_allocate_init_zero(&p->pPeerList, p->MaxPeers * sizeof(void *));
    if (p->PeerInfo == 0) return 100;
    for (i = 0; i < p->MaxPeers; i++) {
        rt_memory_allocate_init_zero(&p->PeerInfo[i].pMask, ((p->MaxPeers + 31U) >> 5) * sizeof(RT_U4BYTE) + sizeof(RT_U4BYTE));
        if (p->PeerInfo[i].pMask == 0) return 100;
        p->PeerInfo[i].pConnection = 0;
        p->PeerInfo[i].pAltConnection = 0;
    }
    for (i = 0; i < 10; i++) {
        while (p->nVirtualPort == 0) p->nVirtualPort = randomMT();
        ref.VirtualPort = p->nVirtualPort;
        ref.pEventCb = rt_udp_event_cb;
        ref.pDataCb = rt_udp_data_cb;
        ref.pUserData = p;
        r = rt_udp_mgr_get_channel_ref(&ref, p);
        if (r != 0xD301) break;
        p->nVirtualPort = 0;
    }
    if (pParams->bOverlays) {
        pParams->nOverlays = pParams->nOverlays > 0x40 ? 0x40 : pParams->nOverlays;
        p->nCurrentOverlay = 0xFF;
        p->nOverlays = pParams->nOverlays;
        p->DefaultOverlayType = pParams->DefaultOverlayType;
        p->pGridCallback = pParams->pGridCallback;
        rt_memory_allocate_init_zero(&p->OverlayInfo, p->nOverlays * sizeof(RT_OVERLAY_INFO));
        if (p->OverlayInfo == 0) return 100;
        for (i = 0; i < p->nOverlays; i++) {
            p->OverlayInfo[i].Type = p->DefaultOverlayType;
            rt_memory_allocate_init_zero(&p->OverlayInfo[i].pPeers, p->MaxPeers * sizeof(void *));
            if (p->OverlayInfo[i].pPeers == 0) return 100;
        }
        rt_memory_allocate_init_zero(&p->grid, p->MaxPeers * sizeof(RT_U1BYTE) * 3);
        if (p->grid == 0) return 100;
    }
    if (p->bTimebase) rt_timebase_start();
    return r;
}

void MEDIUS_P2P_SECTION(rt_p2p_destroy) rt_p2p_destroy(RT_P2P *piP2P)
{
    RT_P2P *p = piP2P;
    RT_U4BYTE i;

    if (p == 0) return;
    if (p->OverlayInfo != 0) {
        for (i = 0; i < p->nOverlays; i++) {
            rt_memory_free(&p->OverlayInfo[i]);
        }
        rt_memory_free(&p->OverlayInfo);
        rt_memory_free(&p->grid);
    }
    for (i = 0; i < 32; i++) {
        if (p->Backlog[i].pConnection != 0) {
            rt_udp_disconnect(p->channel, p->Backlog[i].pConnection);
            p->Backlog[i].pConnection = 0;
        }
    }
    for (i = 0; i < p->MaxPeers; i++) {
        if (p->PeerInfo[i].pConnection != 0) {
            rt_udp_disconnect(p->channel, p->PeerInfo[i].pConnection);
        }
        if (p->PeerInfo[i].pAltConnection != 0) {
            rt_udp_disconnect(p->channel, p->PeerInfo[i].pAltConnection);
        }
        rt_memory_free(&p->PeerInfo[i].pMask);
    }
    rt_udp_mgr_release_channel_ref(p->nVirtualPort);
    p->channel = 0;
    rt_memory_free((void **)&p->pPeerList);
    rt_memory_free(&p->pSendList);
    rt_memory_free(&p->PeerInfo);
    rt_memory_free(&p);
}

RT_RESULT MEDIUS_P2P_SECTION(rt_p2p_get_current_address_type) rt_p2p_get_current_address_type(RT_P2P *ip2p, RT_PEER_INDEX peerIndex, int *pType)
{
    *pType = -1;
    if (ip2p == 0) {
        return 2;
    }
    if (peerIndex >= ip2p->MaxPeers) {
        return 0xD4E6;
    }
    if (ip2p->PeerInfo[peerIndex].pConnection != 0) {
        *pType = 0;
    } else if (ip2p->PeerInfo[peerIndex].pAltConnection != 0) {
        *pType = 1;
    }
    return 0;
}

RT_RESULT MEDIUS_P2P_SECTION(rt_p2p_get_peer_address) rt_p2p_get_peer_address(RT_P2P *p, RT_PEER_INDEX peerIndex, int type, RT_LINKADDRESS *pIP, RT_U4BYTE *pPort)
{
    void *conn;
    RT_RESULT result;

    if (p == 0) return 2;
    if (peerIndex >= p->MaxPeers) return 0xD4E6;
    if (type == 0) {
        conn = p->PeerInfo[peerIndex].pConnection;
        if (conn != 0) {
            result = rt_udp_get_address(p->channel, conn, pIP, pPort);
            if (result != 0) return result;
        } else {
            *pIP = p->PeerInfo[peerIndex].Address;
            *pPort = p->PeerInfo[peerIndex].Port;
        }
    } else if (type == 1) {
        conn = p->PeerInfo[peerIndex].pAltConnection;
        if (conn != 0) {
            result = rt_udp_get_address(p->channel, conn, pIP, pPort);
            if (result != 0) return result;
        } else {
            *pIP = p->PeerInfo[peerIndex].Address;
            *pPort = p->PeerInfo[peerIndex].Port;
        }
    } else {
        return 2;
    }
    return 0;
}

RT_RESULT MEDIUS_P2P_SECTION(rt_p2p_get_my_address) rt_p2p_get_my_address(RT_P2P *ip2p, RT_U4BYTE type, RT_LINKADDRESS *pIP, RT_U4BYTE *pPort)
{
    RT_RESULT result;
    if (ip2p == 0) {
        return 2;
    }
    if (type == 0) {
        result = rt_udp_get_local_address(ip2p->channel, pIP, pPort);
        if (result != 0) {
            return result;
        }
    } else if (type == 1) {
        result = rt_udp_get_resolved_address(ip2p->channel, pIP, pPort);
        if (result != 0) {
            return result;
        }
    } else {
        return 2;
    }
    return 0;
}

RT_RESULT MEDIUS_P2P_SECTION(rt_p2p_get_my_peer_index) rt_p2p_get_my_peer_index(RT_P2P *ip2p, RT_PEER_INDEX *pMyIndex)
{
    if (pMyIndex == 0) {
        return 2;
    }
    if (ip2p == 0) {
        return 2;
    }
    *pMyIndex = ip2p->MyPeerIndex;
    return 0;
}

RT_RESULT MEDIUS_P2P_SECTION(rt_p2p_get_host_index) rt_p2p_get_host_index(RT_P2P *ip2p, RT_PEER_INDEX *pPeerIndex)
{
    if (pPeerIndex == 0) {
        return 2;
    }
    if (ip2p == 0) {
        return 2;
    }
    *pPeerIndex = ip2p->HostPeerIndex;
    return 0;
}

RT_RESULT MEDIUS_P2P_SECTION(rt_p2p_get_virtual_port) rt_p2p_get_virtual_port(RT_P2P *ip2p, RT_U2BYTE *pnVirtualPort)
{
    if (pnVirtualPort == 0) {
        return 2;
    }
    *pnVirtualPort = 0;
    if (ip2p == 0) {
        return 2;
    }
    *pnVirtualPort = ip2p->nVirtualPort;
    return 0;
}

RT_RESULT MEDIUS_P2P_SECTION(rt_p2p_get_buffer_stats) rt_p2p_get_buffer_stats(RT_P2P *p, RT_U4BYTE *pSendUsed, RT_U4BYTE *pRecvUsed, RT_U4BYTE *pSendPct, RT_U4BYTE *pRecvPct)
{
    RT_U4BYTE size = 0;
    RT_U4BYTE used = 0;
    RT_U4BYTE percent = 0;
    RT_U4BYTE sendSize = 0;
    RT_U4BYTE sendUsed = 0;
    RT_U4BYTE recvSize = 0;
    RT_U4BYTE recvUsed = 0;
    RT_P2P_PEER *peer;
    RT_PEER_INDEX i;
    RT_RESULT r = 2;
    if (p == 0) return r;
    if (pSendUsed == 0) return r;
    if (pRecvUsed == 0) return r;
    if (pSendPct == 0) return r;
    if (pRecvPct == 0) return r;
    *pRecvUsed = 0;
    *pSendUsed = 0;
    *pRecvPct = 0;
    *pSendPct = 0;
    peer = p->PeerInfo;
    for (i = 0; i < p->MaxPeers; i++, peer++) {
        if (peer->pConnection && peer->bConn) {
            if (rt_udp_get_buffer_stats(p->channel, peer->pConnection, 0, &size, &used, &percent))
                return 0;
            sendSize += size;
            sendUsed += used;
            if (rt_udp_get_buffer_stats(p->channel, peer->pConnection, 1, &size, &used, &percent))
                return 0;
            recvSize += size;
            recvSize += used;
        }
        if (peer->pAltConnection && peer->bAltConn) {
            if (rt_udp_get_buffer_stats(p->channel, peer->pAltConnection, 0, &size, &used, &percent))
                return 0;
            sendSize += size;
            sendUsed += used;
            if (rt_udp_get_buffer_stats(p->channel, peer->pAltConnection, 1, &size, &used, &percent))
                return 0;
            recvSize += size;
            recvSize += used;
        }
    }
    *pSendUsed = sendUsed;
    *pRecvUsed = recvUsed;
    if (sendSize) {
        *pSendPct = sendUsed * 100 / sendSize;
        if (*pSendPct > 100) *pSendPct = 100;
    } else {
        *pSendPct = 0;
    }
    if (recvSize) {
        *pRecvPct = recvUsed * 100 / recvSize;
        if (*pRecvPct > 100) *pRecvPct = 100;
    } else {
        *pRecvPct = 0;
    }
    return 0;
}

RT_RESULT MEDIUS_P2P_SECTION(rt_p2p_get_peer_buffer_stats) rt_p2p_get_peer_buffer_stats(RT_P2P *p, RT_PEER_INDEX peerIndex, RT_U4BYTE *pSendUsed, RT_U4BYTE *pSendSize, RT_U4BYTE *pRecvUsed, RT_U4BYTE *pRecvSize)
{
    RT_U4BYTE size = 0;
    RT_U4BYTE used = 0;
    RT_U4BYTE percent = 0;
    RT_RESULT r = 2;
    if (p == 0) return r;
    if (peerIndex >= p->MaxPeers) return r;
    if (pSendUsed == 0) return r;
    if (pRecvUsed == 0) return r;
    if (pSendSize == 0) return r;
    if (pRecvSize == 0) return r;
    *pSendSize = 0;
    *pSendUsed = 0;
    *pRecvSize = 0;
    *pRecvUsed = 0;
    if (p->PeerInfo[peerIndex].pConnection) {
        if (rt_udp_get_buffer_stats(p->channel, p->PeerInfo[peerIndex].pConnection, 0, &size, &used, &percent))
            return 0;
        *pSendSize += size;
        *pSendUsed += used;
        if (rt_udp_get_buffer_stats(p->channel, p->PeerInfo[peerIndex].pConnection, 1, &size, &used, &percent))
            return 0;
        *pRecvSize += size;
        *pRecvUsed += used;
    }
    if (p->PeerInfo[peerIndex].pAltConnection) {
        if (rt_udp_get_buffer_stats(p->channel, p->PeerInfo[peerIndex].pAltConnection, 0, &size, &used, &percent))
            return 0;
        *pSendSize += size;
        *pSendUsed += used;
        if (rt_udp_get_buffer_stats(p->channel, p->PeerInfo[peerIndex].pAltConnection, 1, &size, &used, &percent))
            return 0;
        *pRecvSize += size;
        *pRecvUsed += used;
    }
    return 0;
}

RT_RESULT MEDIUS_P2P_SECTION(rt_p2p_set_send_aggregation) rt_p2p_set_send_aggregation(RT_P2P *ip2p, RT_U4BYTE AggregateMsecs)
{
    RT_RESULT result = 2;
    if (ip2p != 0) {
        result = rt_udp_set_aggregation_interval(ip2p->channel, AggregateMsecs);
    }
    return result;
}

RT_RESULT MEDIUS_P2P_SECTION(rt_p2p_host) rt_p2p_host(RT_P2P *p, short *pPeerIndex)
{
    char key[0x40];
    RT_PEER_INDEX idx = 0xFFFE;
    int status = 0;
    RT_P2P_PEER *peer;
    if (pPeerIndex == 0) {
        return 2;
    }
    *pPeerIndex = -2;
    if (p == 0) {
        return 2;
    }
    rt_p2p_get_my_peer_status(p, &status, &idx);
    if (status != 0) {
        return 0xD4E7;
    }
    peer = p->PeerInfo;
    peer->connId = p->nSessionConnId;
    *pPeerIndex = 0;
    peer->state = 9;
    peer->pAltConnection = 0;
    p->MyPeerIndex = 0;
    p->HostPeerIndex = 0;
    peer->pConnection = 0;
    if (gCryptInterfacePtr != 0) {
        gCryptInterfacePtr->fn54(key);
        gCryptInterfacePtr->fn24(-1, 0, key);
    }
    return 0;
}




void MEDIUS_P2P_SECTION(rt_p2p_disconnect) rt_p2p_disconnect(RT_P2P *p)
{
    RT_P2P_PEER *peer;
    RT_U2BYTE i;

    if (p == 0) return;
    rt_p2p_quit_all_overlays(p);
    peer = p->PeerInfo;
    for (i = 0; i < p->MaxPeers; i++, peer++) {
        if (peer->state != 0) {
            if (peer->pConnection != 0) rt_udp_disconnect(p->channel, peer->pConnection);
            if (peer->pAltConnection != 0) rt_udp_disconnect(p->channel, peer->pAltConnection);
            rt_p2p_reset_peer_info(p, peer);
            peer->pConnection = 0;
            peer->pAltConnection = 0;
        }
    }
    for (i = 0; i < 32; i++) {
        if (p->Backlog[i].pConnection != 0) {
            rt_udp_disconnect(p->channel, p->Backlog[i].pConnection);
            p->Backlog[i].pConnection = 0;
        }
    }
    p->nPendingCoordinate = 0;
    p->HostPeerIndex = 0xFFFE;
    p->MyPeerIndex = 0xFFFE;
    p->nSessionConnId = 1;
}

RT_RESULT MEDIUS_P2P_SECTION(rt_p2p_tick) rt_p2p_tick(RT_P2P *ip2p)
{
    RT_RESULT result = 2;
    if (ip2p != 0) {
        result = 0;
    }
    return result;
}

RT_RESULT MEDIUS_P2P_SECTION(rt_p2p_update) rt_p2p_update(RT_P2P *p)
{
    RT_RESULT result;
    int ready;
    if (p == 0) {
        return 2;
    }
    if ((result = rt_p2p_complete_connection(p)) != 0 ||
        (result = rt_p2p_send_local_broadcast_tests(p)) != 0 ||
        (result = rt_p2p_timeout_backlog_connection(p)) != 0 ||
        (result = rt_p2p_send_peer_updates(p)) != 0) {
        return result;
    }
    if (p->HostPeerIndex != 0xFFFE && p->HostPeerIndex != p->MyPeerIndex) {
        ready = 0;
        rt_timebase_is_query_ready(&ready);
        result = ready;
        if (result != 0) {
            rt_p2p_timebase_query(p);
        }
    }
    return 0;
}

RT_RESULT MEDIUS_P2P_SECTION(rt_p2p_send) rt_p2p_send(RT_P2P *p, RT_PEER_INDEX peerIndex, RT_U2BYTE flags, RT_VEC *vec)
{
    RT_U2BYTE msg;
    RT_RESULT r;
    RT_U4BYTE nPeers = 0;
    int bBroadcast = 0;
    int n;
    RT_PEER_INDEX i;
    RT_P2P_PEER *peer;
    if (p == 0) return 2;
    msg = rt_p2p_pack_type(10, vec->nTotal + 2);
    flags |= 0x8000;
    n = vec->nCount;
    if (n < 8) {
        vec->e[n].nLength = 2;
        vec->e[n].pData = &msg;
        vec->nTotal += 2;
        vec->nCount++;
    }
    if (peerIndex == 0xFFFF) {
        peer = p->PeerInfo;
        for (i = 0; i < p->MaxPeers; i++, peer++) {
            if (peer->BroadcastIndex) {
                if (peer->bSendBroadcasts && !(flags & 0x4000) && p->bLocalBroadcastTest) {
                    bBroadcast = 1;
                    continue;
                }
                if ((unsigned)(peer->state - 3) < 2) {
                    p->pPeerList[nPeers] = peer;
                    nPeers++;
                }
            }
        }
        r = rt_p2p_isend_list(p, p->pPeerList, nPeers, flags, vec);
        if (r != 0 && r != 0xD2F3) return r;
        r = 0;
        if (bBroadcast) {
            r = rt_udp_broadcast(p->channel, flags, vec);
            if (r) return r;
        }
    } else {
        if (peerIndex >= p->MaxPeers) return 0xD4E6;
        peer = &p->PeerInfo[peerIndex];
        if ((unsigned)(peer->state - 3) < 2)
            r = rt_p2p_isend(p, peer, flags, vec);
        else
            r = 0xD2F3;
    }
    vec->nCount--;
    vec->nTotal -= vec->e[vec->nCount].nLength;
    return r;
}

RT_RESULT rt_p2p_send_list_c(RT_P2P *p, RT_PEER_INDEX start, RT_PEER_INDEX n, RT_U1BYTE *mask, RT_U2BYTE flags, RT_VEC *vec) __asm__("rt_p2p_send_list");
RT_RESULT MEDIUS_P2P_SECTION(rt_p2p_send_list) rt_p2p_send_list_c(RT_P2P *p, RT_PEER_INDEX start, RT_PEER_INDEX n, RT_U1BYTE *mask, RT_U2BYTE flags, RT_VEC *vec)
{
    RT_U2BYTE msg;
    RT_RESULT r;
    RT_U4BYTE nPeers = 0;
    int bBroadcast = 0;
    int ni;
    RT_PEER_INDEX i;
    RT_P2P_PEER *peer;
    if (p == 0) return 2;
    if (mask == 0) return 2;
    if (n > p->MaxPeers) return 2;
    msg = rt_p2p_pack_type(10, vec->nTotal + 2);
    flags |= 0x8000;
    ni = vec->nCount;
    if (ni < 8) {
        vec->e[ni].nLength = 2;
        vec->e[ni].pData = &msg;
        vec->nTotal += 2;
        vec->nCount++;
    }
    for (i = start; i < n; i++) {
        if ((mask[i >> 3] >> (i & 7)) & 1) {
            peer = &p->PeerInfo[i];
            if (peer->bSendBroadcasts && !(flags & 0x4000) && p->bLocalBroadcastTest) {
                bBroadcast = 1;
                continue;
            }
            if ((unsigned)(peer->state - 3) < 2) {
                p->pPeerList[nPeers] = peer;
                nPeers++;
            }
        }
    }
    r = rt_p2p_isend_list(p, p->pPeerList, nPeers, flags, vec);
    if (r != 0 && r != 0xD2F3) return r;
    r = 0;
    if (bBroadcast) {
        r = rt_udp_broadcast(p->channel, flags, vec);
        if (r) return r;
    }
    vec->nCount--;
    vec->nTotal -= vec->e[vec->nCount].nLength;
    return r;
}

RT_RESULT MEDIUS_P2P_SECTION(rt_p2p_receive_broadcasts) rt_p2p_receive_broadcasts(RT_P2P *p, RT_U4BYTE flag)
{
    RT_VEC vec;
    RT_P2P_MSG4 msg;
    RT_RESULT result;
    msg.type = rt_p2p_pack_type(2, 4);
    msg.flag = flag;
    if (p == 0) {
        return 2;
    }
    vec.nCount = 0;
    vec.nTotal = 0;
    p->bReceiveBroadcasts = flag;
    vec.e[vec.nCount].pData = &msg;
    vec.e[vec.nCount].nLength = 4;
    vec.nTotal += 4;
    vec.nCount++;
    result = rt_p2p_isend_list(p, 0, 0, 0xF000, &vec);
    if (result != 0 && result != 0xD2F3) {
        return result;
    }
    return 0;
}

RT_RESULT MEDIUS_P2P_SECTION(rt_p2p_send_to) rt_p2p_send_to(RT_P2P *ip2p, RT_LINKADDRESS IPAddress, RT_U4BYTE Port, void *pVector)
{
    RT_RESULT result = 2;
    if (ip2p != 0) {
        result = rt_udp_send_unconnected(ip2p->channel, IPAddress, Port, pVector);
    }
    return result;
}

RT_RESULT MEDIUS_P2P_SECTION(rt_p2p_get_max_peers) rt_p2p_get_max_peers(RT_P2P *ip2p, RT_U4BYTE *pMaxPeers)
{
    if (pMaxPeers == 0) {
        return 2;
    }
    *pMaxPeers = 0;
    if (ip2p == 0) {
        return 2;
    }
    *pMaxPeers = ip2p->MaxPeers;
    return 0;
}

RT_RESULT MEDIUS_P2P_SECTION(rt_p2p_set_max_peers) rt_p2p_set_max_peers(RT_P2P *ip2p, RT_U4BYTE nMaxPeers)
{
    RT_RESULT result = 2;
    if (ip2p != 0) {
        ip2p->MaxPeers = nMaxPeers;
        result = 0;
    }
    return result;
}

RT_RESULT MEDIUS_P2P_SECTION(rt_p2p_set_overlay_type) rt_p2p_set_overlay_type(RT_P2P *p, RT_U1BYTE overlayIndex, RT_U4BYTE type)
{
    RT_P2P_OVERLAY_TYPE_MSG msg;
    RT_VEC vec;
    RT_PEER_INDEX myIndex = 0xFFFE;
    int status = 0;

    if (p == 0) return 2;
    if (overlayIndex >= p->nOverlays) return 2;
    if (p->OverlayInfo == 0) return 3;
    rt_p2p_get_my_peer_status(p, &status, &myIndex);
    if (status != 9) return 0xD4ED;
    if (type < 2) {
        p->OverlayInfo[overlayIndex].Type = type;
        msg.type = rt_p2p_pack_type(5, 8);
        vec.nCount = 0;
        vec.nTotal = 0;
        msg.overlayIndex = overlayIndex;
        msg.Type = type;
        vec.e[vec.nCount].pData = &msg;
        vec.e[vec.nCount].nLength = 8;
        vec.nTotal += 8;
        vec.nCount++;
        return rt_p2p_isend_list(p, 0, 0, 0xF000, &vec);
    }
    return 2;
}

RT_RESULT MEDIUS_P2P_SECTION(rt_p2p_join_overlay) rt_p2p_join_overlay(RT_P2P *p, RT_U1BYTE overlayIndex)
{
    RT_PEER_INDEX myIndex = 0xFFFE;
    int status = 0;
    RT_OVERLAY_INFO *ov;
    RT_P2P_PEER **pPeers;
    RT_P2P_JOIN_MSG msg;
    RT_VEC vec;
    RT_RESULT r;
    unsigned int i;
    if (p == 0) return 2;
    if (overlayIndex >= p->nOverlays) return 2;
    if (p->OverlayInfo == 0) return 3;
    rt_p2p_get_my_peer_status(p, &status, &myIndex);
    if (myIndex < p->MaxPeers && (unsigned)(status - 8) < 2) {
        ov = &p->OverlayInfo[overlayIndex];
        pPeers = ov->pPeers;
        i = 0;
        goto test1;
    body1:
        pPeers[i] = 0;
        i++;
    test1:
        if (i < p->MaxPeers) goto body1;
        for (i = 0; i < 3; i++)
            ov->pNeighbors[i] = 0;
        ov->nPeers = 1;
        pPeers[myIndex] = &p->PeerInfo[myIndex];
        *(RT_U2BYTE *)&msg = rt_p2p_pack_type(6, 4);
        msg.overlayIndex = overlayIndex;
        vec.nCount = 0;
        vec.nTotal = 0;
        vec.e[vec.nCount].pData = &msg;
        vec.e[vec.nCount].nLength = 4;
        vec.nTotal += 4;
        vec.nCount++;
        r = rt_p2p_isend_list(p, 0, 0, 0xF000, &vec);
        if (r != 0 && r != 0xD2F3) return r;
    } else {
        p->nCurrentOverlay = overlayIndex;
    }
    return 0;
}

RT_RESULT MEDIUS_P2P_SECTION(rt_p2p_quit_overlay) rt_p2p_quit_overlay(RT_P2P *p, RT_U1BYTE overlayIndex)
{
    RT_P2P_MSG4 msg;
    RT_VEC vec;
    RT_PEER_INDEX myIndex = 0xFFFE;
    int status = 0;
    RT_OVERLAY_INFO *pOverlay;
    RT_RESULT result;
    RT_U4BYTE i;

    if (p == 0) return 2;
    if (overlayIndex >= p->nOverlays) return 2;
    if (p->OverlayInfo == 0) return 3;
    pOverlay = &p->OverlayInfo[overlayIndex];
    rt_p2p_get_my_peer_status(p, &status, &myIndex);
    if (myIndex < p->MaxPeers) {
        if (p->nCurrentOverlay == overlayIndex) p->nCurrentOverlay = 0xFF;
        msg.type = rt_p2p_pack_type(8, 4);
        vec.nCount = 0;
        vec.nTotal = 0;
        msg.flag = overlayIndex;
        vec.e[vec.nCount].pData = &msg;
        vec.e[vec.nCount].nLength = 4;
        vec.nTotal += 4;
        vec.nCount++;
        result = rt_p2p_isend_list(p, 0, 0, 0xF000, &vec);
        if (result != 0 && result != 0xD2F3) return result;
    }
    for (i = 0; i < p->MaxPeers; i++) {
        pOverlay->pPeers[i] = 0;
    }
    memset(pOverlay->pNeighbors, 0, 0xC);
    pOverlay->nPeers = 0;
    do { } while (0);
    pOverlay->Type = p->DefaultOverlayType;
    return 0;
}

RT_RESULT MEDIUS_P2P_SECTION(rt_p2p_quit_all_overlays) rt_p2p_quit_all_overlays(RT_P2P *p)
{
    int status = 0;
    RT_PEER_INDEX idx = 0xFFFE;
    RT_U4BYTE i;
    RT_RESULT result;

    if (p != 0) {
        if (p->OverlayInfo != 0) {
            rt_p2p_get_my_peer_status(p, &status, &idx);
            if (idx >= p->MaxPeers || idx == 0xFFFE) {
                return 0;
            }
            i = 0;
            goto test;
        loop:
            if (p->OverlayInfo[i].pPeers[idx] != 0) {
                result = rt_p2p_quit_overlay(p, i);
                if (result != 0) {
                    return result;
                }
            }
            i++;
        test:
            if (i < p->nOverlays) {
                goto loop;
            }
            return 0;
        }
        return 0;
    }
    return 2;
}

RT_RESULT MEDIUS_P2P_SECTION(rt_p2p_ignore_peer_in_overlay) rt_p2p_ignore_peer_in_overlay(RT_P2P *p, RT_U1BYTE overlayIndex, RT_PEER_INDEX peerIndex, RT_U4BYTE bIgnore)
{
    RT_P2P_IGNORE_SEND_MSG msg;
    RT_VEC vec;
    RT_RESULT result = 0;
    RT_RESULT r;

    if (p == 0) return 2;
    if (overlayIndex >= p->nOverlays) return 2;
    if (p->OverlayInfo == 0) return 3;
    if (peerIndex >= p->MaxPeers) return 2;
    if (bIgnore < 4) {
        p->OverlayInfo[overlayIndex].pPeers[peerIndex]->bIgnore = bIgnore;
        msg.type = rt_p2p_pack_type(9, 12);
        vec.nCount = 0;
        vec.nTotal = 0;
        msg.overlayIndex = overlayIndex;
        msg.peerIndex = peerIndex;
        msg.bIgnore = bIgnore;
        vec.e[vec.nCount].pData = &msg;
        vec.e[vec.nCount].nLength = 12;
        vec.nTotal += 12;
        vec.nCount++;
        r = rt_p2p_isend_list(p, 0, 0, 0xF000, &vec);
        if (r) return r;
    } else {
        result = 2;
    }
    return result;
}

RT_RESULT MEDIUS_P2P_SECTION(rt_p2p_get_overlay_peer_count) rt_p2p_get_overlay_peer_count(RT_P2P *ip2p, RT_U1BYTE overlayIndex, RT_U4BYTE *pCount)
{
    if (pCount == 0) {
        return 2;
    }
    *pCount = 0;
    if (ip2p == 0) {
        return 2;
    }
    if (overlayIndex >= ip2p->nOverlays) {
        return 2;
    }
    if (ip2p->OverlayInfo == 0) {
        return 3;
    }
    *pCount = ip2p->OverlayInfo[overlayIndex].nPeers;
    return 0;
}

RT_RESULT MEDIUS_P2P_SECTION(rt_p2p_is_peer_in_overlay) rt_p2p_is_peer_in_overlay(RT_P2P *ip2p, RT_U1BYTE overlayIndex, RT_PEER_INDEX peerIndex, RT_U4BYTE *pResult)
{
    if (pResult == 0) {
        return 2;
    }
    *pResult = 0;
    if (ip2p == 0) {
        return 2;
    }
    if (overlayIndex >= ip2p->nOverlays) {
        return 2;
    }
    if (ip2p->OverlayInfo == 0) {
        return 3;
    }
    if (peerIndex >= ip2p->MaxPeers) {
        return 2;
    }
    if (ip2p->OverlayInfo[overlayIndex].pPeers[peerIndex] != 0) {
        *pResult = 1;
    }
    return 0;
}

int MEDIUS_P2P_SECTION(rt_p2p_send_overlay) rt_p2p_send_overlay(RT_P2P *session, unsigned char group_index, unsigned char stream, unsigned short send_flags, unsigned char priority, RT_VEC *spans) {
    SendOverlayMessage msg;
    unsigned short local_index;
    int local_state;
    RT_OVERLAY_INFO *group;
    unsigned int count;
    unsigned int j;

    local_index = 0xFFFE;
    local_state = 0;
    if (session == 0) {
        return 2;
    }
    if (group_index >= session->nOverlays) {
        return 2;
    }
    if (stream >= 4) {
        return 2;
    }
    if (spans == 0) {
        return 2;
    }
    rt_p2p_get_my_peer_status(session, &local_state, &local_index);
    if (local_index >= session->MaxPeers) {
        return 0xD4ED;
    }
    if (session->OverlayInfo != 0) {
        group = &session->OverlayInfo[group_index];
        rt_msg_set_u2byte((unsigned char *)&msg.message_header, rt_p2p_pack_type(11, (unsigned short)(spans->nTotal + 8)));
        rt_msg_set_u2byte((unsigned char *)&msg.sequence, session->PeerInfo[local_index].sendSeq[stream]++);
        rt_msg_set_u2byte((unsigned char *)&msg.sender_index, local_index);
        rt_msg_set_ubyte(&msg.group_and_stream, (unsigned char)(group_index | (stream << 6)));
        rt_msg_set_ubyte(&msg.priority_and_flags, ((priority & 0xF) << 4) | (send_flags & 0xF));
        SendOverlayIovPush(spans, &msg, 8);
        if (&session->PeerInfo[local_index] != group->pPeers[local_index]) {
            return 0xD4EE;
        }
        if (group->Type == 1) {
            RT_P2P_PEER *peers[3];

            count = 0;
            for (j = 0; j < 3; j++) {
                if (group->pNeighbors[j] != 0) {
                    peers[count++] = group->pNeighbors[j];
                }
            }
            rt_p2p_isend_list(session, peers, count, send_flags, spans);
            return 0;
        }
        if (group->Type == 0) {
            count = 0;
            j = 0;
            if (session->MaxPeers != 0) {
                do {
                    if (j != local_index && group->pPeers[j] != 0) {
                        session->pPeerList[count++] = group->pPeers[j];
                    }
                } while (++j < session->MaxPeers);
            }
            rt_p2p_isend_list(session, session->pPeerList, count, send_flags, spans);
        }
    }
    return 0;
}

RT_U2BYTE MEDIUS_P2P_SECTION(rt_p2p_pack_type) rt_p2p_pack_type(int type, RT_U2BYTE size)
{
    return (size & 0x7FF) | ((type & 0x1F) << 11);
}

void MEDIUS_P2P_SECTION(rt_p2p_unpack_type) rt_p2p_unpack_type(RT_U1BYTE *pMsg, RT_U4BYTE *pType, RT_U2BYTE *pIndex)
{
    RT_U2BYTE value;

    rt_msg_get_u2byte(pMsg, &value);
    *pType = value >> 11;
    *pIndex = value & 0x7FF;
}

void MEDIUS_P2P_SECTION(rt_udp_event_cb) rt_udp_event_cb(void *channel, void *pConnection, int event, int Error, RT_P2P *p)
{
    RT_P2P_EVENT_HANDLER handler = 0;

    if (p->channel != channel) rt_udp_disconnect(channel, pConnection);
    if (p->channel == channel) {
        switch (event) {
        case 0:
            handler = rt_p2p_handle_connect_event;
            break;
        case 1:
            handler = (RT_P2P_EVENT_HANDLER)rt_p2p_handle_connected_event;
            break;
        case 2:
            handler = rt_p2p_handle_timeout_event;
            break;
        case 4:
            handler = (RT_P2P_EVENT_HANDLER)rt_p2p_handle_closed_event;
            break;
        case 3:
            handler = (RT_P2P_EVENT_HANDLER)rt_p2p_handle_reset_event;
            break;
        case 5:
            handler = (RT_P2P_EVENT_HANDLER)rt_p2p_handle_error_event;
            break;
        }
        if (handler) handler(p, pConnection, Error);
    }
}

void MEDIUS_P2P_SECTION(rt_udp_data_cb) rt_udp_data_cb(void *channel, void *pConnection, RT_U1BYTE *pData, int len, int peerIndex, void *pArg, RT_P2P *p)
{
    RT_U2BYTE size;
    RT_U4BYTE type;
    if (p->channel != channel) {
        rt_udp_disconnect(channel, pConnection);
        if (p->channel != channel) {
            return;
        }
    }
    do {
        rt_p2p_unpack_type(pData, &type, &size);
        rt_p2p_process_internal_message(p, peerIndex, type, pData, size, pArg);
        pData += size;
        len -= size;
        if (size == 0) {
            break;
        }
    } while (len != 0);
}

RT_RESULT rt_p2p_set_peer_update_bit(RT_P2P *p, RT_PEER_INDEX peerIndex, RT_PEER_INDEX bit);
RT_RESULT rt_p2p_send_my_broadcast_flag(RT_P2P *p, RT_PEER_INDEX peerIndex);
typedef struct { // 0x42
    RT_U2BYTE type;
    RT_U1BYTE key[0x40];
} RT_P2P_KEY_SEND_MSG;
void MEDIUS_P2P_SECTION(rt_p2p_send_peer_info) rt_p2p_send_peer_info(RT_P2P *p, RT_P2P_PEER *peer, RT_PEER_INDEX peerIndex)
{
    RT_VEC vec;
    RT_P2P_KEY_SEND_MSG msg;
    RT_U1BYTE tmsg[10];
    RT_U4BYTE time;
    RT_U2BYTE type;
    RT_PEER_INDEX myIndex = p->MyPeerIndex;
    RT_PEER_INDEX hostIndex = p->HostPeerIndex;
    RT_PEER_INDEX i;
    RT_P2P_PEER *pi;
    RT_CRYPT_INTERFACE *crypt;
    RT_U1BYTE *pD;

    if (peer->state == 2) {
        peer->state = 3;
        if (hostIndex == myIndex) {
            if (peer->connId == 0) {
                p->nSessionConnId++;
                peer->connId = p->nSessionConnId;
            }
            if (rt_p2p_set_peer_update_bit(p, hostIndex, peerIndex)) return;
            pi = p->PeerInfo;
            for (i = 0; i < p->MaxPeers; i++, pi++) {
                if (pi->state == 3) {
                    if (i == peerIndex) continue;
                    if (i == myIndex) continue;
                    if (rt_p2p_set_peer_update_bit(p, i, peerIndex)) return;
                    if (rt_p2p_set_peer_update_bit(p, peerIndex, i)) return;
                }
            }
            if (rt_p2p_set_peer_update_bit(p, peerIndex, peerIndex)) return;
            crypt = gCryptInterfacePtr;
            if (crypt) {
                msg.type = rt_p2p_pack_type(17, 0x42);
                crypt->fn28(-1, 0, msg.key);
                vec.nCount = 0;
                vec.nTotal = 0;
                vec.e[vec.nCount].pData = &msg;
                vec.e[vec.nCount].nLength = 0x42;
                vec.nTotal += 0x42;
                vec.nCount++;
                if (rt_p2p_isend(p, peer, 0xF000, &vec)) return;
            }
        }
    } else if (peer->state == 1) {
        peer->state = 4;
    } else {
        return;
    }
    if (rt_p2p_send_my_broadcast_flag(p, peerIndex)) return;
    if (p->pf210) p->pf210(p->pUserData, peerIndex);
    if (myIndex != hostIndex) return;
    pD = tmsg;
    pD += 2;
    rt_msg_set_u4byte(pD, 0);
    pD += 4;
    rt_timebase_get_globaltime(&time);
    rt_msg_set_u4byte(pD, time);
    type = rt_p2p_pack_type(15, 10);
    pD = tmsg;
    rt_msg_set_u2byte(pD, type);
    vec.nCount = 0;
    vec.nTotal = 0;
    vec.e[vec.nCount].pData = pD;
    vec.e[vec.nCount].nLength = 10;
    vec.nTotal += 10;
    vec.nCount++;
    rt_p2p_isend(p, &p->PeerInfo[peerIndex], 0xF000, &vec);
}

void MEDIUS_P2P_SECTION(rt_p2p_handle_connect_event) rt_p2p_handle_connect_event(RT_P2P *p, void *pConnection, int Error)
{
    RT_PEER_INDEX idx = 0xFFFE;
    RT_PEER_INDEX myIndex = idx;
    int status = 0;
    RT_P2P_PEER *peer;

    rt_p2p_get_my_peer_status(p, &status, &myIndex);
    if (status == 9) {
        if (p->m1C8 == 0) {
            rt_p2p_save_backlog_connection(p, pConnection);
            return;
        }
        idx = rt_p2p_find_free_peer_index(p);
        if (idx != 0xFFFE) {
            peer = &p->PeerInfo[idx];
            rt_p2p_reset_peer_info(p, peer);
            peer->pConnection = pConnection;
            peer->state = 2;
            rt_udp_get_virtual_port(pConnection, &peer->s24);
            peer->connId = 0;
            rt_p2p_set_host_inactivity_timeout_connection(p, pConnection);
            rt_udp_set_peer_id(pConnection, idx);
            rt_udp_accept(p->channel, pConnection);
            rt_udp_set_buffer_size(p->channel, pConnection, 0, p->nSendBufSize);
            rt_udp_set_buffer_size(p->channel, pConnection, 1, p->nRecvBufSize);
        } else {
            rt_udp_deny(p->channel, pConnection);
        }
    } else {
        rt_p2p_save_backlog_connection(p, pConnection);
    }
}

void MEDIUS_P2P_SECTION(rt_p2p_handle_connected_event) rt_p2p_handle_connected_event(RT_P2P *p, void *pConnection)
{
    RT_PEER_INDEX peerIndex;
    RT_P2P_PEER *peer;
    peerIndex = rt_p2p_get_peer_by_connection(p, pConnection);
    if (peerIndex < p->MaxPeers) {
        peer = &p->PeerInfo[peerIndex];
        rt_time_start(p->LocalBroadcastTime);
        p->nLocalBroadcastTests = 0;
        if (pConnection == peer->pConnection) {
            peer->bConn = 1;
        } else if (pConnection == peer->pAltConnection) {
            peer->bAltConn = 1;
        }
        rt_p2p_send_peer_info(p, peer, peerIndex);
        return;
    }
    rt_udp_disconnect(p->channel, pConnection);
}

void MEDIUS_P2P_SECTION(rt_p2p_handle_timeout_event) rt_p2p_handle_timeout_event(RT_P2P *p, void *pConnection, int Error)
{
    RT_LINKADDRESS ip;
    RT_U4BYTE port;
    RT_PEER_INDEX peerIndex;

    if (rt_udp_get_address(p->channel, pConnection, &ip, &port) == 0) {
        peerIndex = rt_p2p_get_peer_by_connection(p, pConnection);
        if (peerIndex == 0xFFFE) {
            rt_udp_disconnect(p->channel, pConnection);
            return;
        }
        if (pConnection == p->PeerInfo[peerIndex].pConnection) {
            p->PeerInfo[peerIndex].Address = ip;
            p->PeerInfo[peerIndex].Port = port;
            if (p->PeerInfo[peerIndex].pAltConnection == 0) goto generic;
            rt_udp_disconnect(p->channel, pConnection);
            p->PeerInfo[peerIndex].pConnection = 0;
            p->PeerInfo[peerIndex].bConn = 0;
        } else if (pConnection == p->PeerInfo[peerIndex].pAltConnection) {
            p->PeerInfo[peerIndex].Address = ip;
            p->PeerInfo[peerIndex].Port = port;
            if (p->PeerInfo[peerIndex].pConnection == 0) {
            generic:
                rt_p2p_generic_disconnect(p, pConnection, 2, Error);
            } else {
                rt_udp_disconnect(p->channel, pConnection);
                p->PeerInfo[peerIndex].pAltConnection = 0;
                p->PeerInfo[peerIndex].bAltConn = 0;
            }
        }
    }
}

int MEDIUS_P2P_SECTION(rt_p2p_handle_closed_event) rt_p2p_handle_closed_event(RT_P2P *piP2P, void *pConnection, int Error)
{
    return rt_p2p_generic_disconnect(piP2P, pConnection, 3, Error);
}

int MEDIUS_P2P_SECTION(rt_p2p_handle_reset_event) rt_p2p_handle_reset_event(RT_P2P *piP2P, void *pConnection, int Error)
{
    return rt_p2p_generic_disconnect(piP2P, pConnection, 3, Error);
}

int MEDIUS_P2P_SECTION(rt_p2p_handle_error_event) rt_p2p_handle_error_event(RT_P2P *piP2P, void *pConnection, int Error)
{
    return rt_p2p_generic_disconnect(piP2P, pConnection, 3, Error);
}

RT_RESULT MEDIUS_P2P_SECTION(rt_p2p_get_peer_by_address) rt_p2p_get_peer_by_address(RT_P2P *p, RT_P2P_ADDRESS_LIST *pAddr, RT_PEER_INDEX *pIndex)
{
    RT_LINKADDRESS ip;
    RT_U4BYTE port;
    RT_PEER_INDEX i;
    int bFound;

    *pIndex = 0xFFFE;
    if (p == 0) return 2;
    for (i = 0; i < p->MaxPeers; i++) {
        bFound = 0;
        rt_p2p_get_peer_address(p, i, 0, &ip, &port);
        rt_comm_linkaddress_isequal(ip, pAddr->ExtIP);
        rt_p2p_get_peer_address(p, i, 1, &ip, &port);
        if (rt_comm_linkaddress_isequal(ip, pAddr->IntIP)) bFound = port == pAddr->IntPort;
        if (bFound) {
            *pIndex = i;
            break;
        }
    }
    return 0;
}

RT_PEER_INDEX MEDIUS_P2P_SECTION(rt_p2p_get_peer_by_connection) rt_p2p_get_peer_by_connection(RT_P2P *ip2p, void *pConnection)
{
    RT_PEER_INDEX i;
    for (i = 0; i < ip2p->MaxPeers; i++) {
        if (pConnection == ip2p->PeerInfo[i].pConnection) {
            return i;
        }
        if (pConnection == ip2p->PeerInfo[i].pAltConnection) {
            return i;
        }
    }
    return 0xFFFE;
}

void MEDIUS_P2P_SECTION(rt_p2p_get_my_peer_status) rt_p2p_get_my_peer_status(RT_P2P *p, int *status, RT_PEER_INDEX *idx)
{
    int i;
    int s = 0;
    *idx = -2;
    *status = 0;
    i = p->MaxPeers;
    while (i-- > 0) {
        s = p->PeerInfo[i].state;
        if ((unsigned int)(s - 7) < 3)
            break;
        if (s == 1) {
            *status = 7;
            return;
        }
    }
    if (i >= 0) {
        *status = s;
        *idx = i;
    }
}

RT_PEER_INDEX MEDIUS_P2P_SECTION(rt_p2p_find_free_peer_index) rt_p2p_find_free_peer_index(RT_P2P *p)
{
    RT_PEER_INDEX i;
    RT_P2P_PEER *peer;
    if (p == 0) {
        return 0xFFFE;
    }
    peer = p->PeerInfo;
    for (i = 0; i < p->MaxPeers; i++, peer++) {
        if (peer->state == 0) {
            rt_p2p_reset_peer_info(p, peer);
            return i;
        }
    }
    return 0xFFFE;
}

RT_RESULT MEDIUS_P2P_SECTION(rt_p2p_fill_new_peer_struct) rt_p2p_fill_new_peer_struct(RT_P2P *p, RT_PEER_INDEX peerIndex, RT_P2P_NEW_PEER_MSG *msg)
{
    RT_LINKADDRESS extIP;
    RT_LINKADDRESS intIP;
    RT_PEER_INDEX myIndex = 0xFFFE;
    int status = 0;
    RT_U4BYTE extPort;
    RT_U4BYTE intPort;
    RT_RESULT r;
    rt_p2p_get_my_peer_status(p, &status, &myIndex);
    memset(msg, 0, 0x24);
    msg->type = rt_p2p_pack_type(0, 0x24);
    msg->peerIndex = peerIndex;
    msg->hostIndex = myIndex;
    msg->connId = p->PeerInfo[peerIndex].connId;
    msg->s24 = p->PeerInfo[peerIndex].s24;
    msg->bEnabDisconnectFwd = p->bEnabDisconnectFwd;
    if (peerIndex == myIndex) {
        r = rt_p2p_get_my_address(p, 0, &extIP, &extPort);
        if (r) return r;
        r = rt_p2p_get_my_address(p, 1, &intIP, &intPort);
        if (r) return r;
    } else {
        r = rt_p2p_get_peer_address(p, peerIndex, 0, &extIP, &extPort);
        if (r) return r;
        r = rt_p2p_get_peer_address(p, peerIndex, 1, &intIP, &intPort);
        if (r) return r;
    }
    msg->ExtIP = extIP;
    msg->ExtPort = extPort;
    msg->IntIP = intIP;
    msg->IntPort = intPort;
    return r;
}

RT_RESULT MEDIUS_P2P_SECTION(rt_p2p_process_internal_message) rt_p2p_process_internal_message(RT_P2P *p, RT_PEER_INDEX peerIndex, RT_U4BYTE type, RT_U1BYTE *pData, RT_U4BYTE size, void *pArg)
{
    RT_RESULT r;
    switch (type) {
    case 0:
        r = rt_p2p_process_new_peer(p, peerIndex, pData, size);
        if (r) return r;
        break;
    case 1:
        r = rt_p2p_process_connect_complete(p, peerIndex, pData, size);
        if (r) return r;
        break;
    case 16:
        r = rt_p2p_process_coordinate_data(p, peerIndex, pData, size);
        if (r) return r;
        break;
    case 2:
        r = rt_p2p_process_broadcast_update(p, peerIndex, pData, size);
        if (r) return r;
        break;
    case 3:
        r = rt_p2p_process_broadcast_disconnect(p, peerIndex, pData, size);
        if (r) return r;
        break;
    case 13:
        r = rt_p2p_process_connection_detached(p, peerIndex, pData, size);
        if (r) return r;
        break;
    case 4:
        r = rt_p2p_process_local_broadcast_test(p, peerIndex, pData, size);
        if (r) return r;
        break;
    case 5:
        r = rt_p2p_process_overlay_type(p, peerIndex, pData, size);
        if (r) return r;
        break;
    case 6:
        r = rt_p2p_process_join_overlay(p, peerIndex, pData, size);
        if (r) return r;
        break;
    case 7:
        r = rt_p2p_process_join_response(p, peerIndex, pData, size);
        if (r) return r;
        break;
    case 8:
        r = rt_p2p_process_quit_overlay(p, peerIndex, pData, size);
        if (r) return r;
        break;
    case 9:
        r = rt_p2p_process_ignore_update(p, peerIndex, pData, size);
        if (r) return r;
        break;
    case 10:
        p->pMsgCallback(peerIndex, pData + 2, size - 2, pArg, p->pUserData);
        break;
    case 11:
        r = rt_p2p_process_grid_data(p, peerIndex, pData, size);
        if (r) return r;
        break;
    case 14:
        r = rt_p2p_process_token_data(p, peerIndex, pData, size);
        if (r) return r;
        break;
    case 15:
        r = rt_p2p_process_timebase_data(p, peerIndex, pData, size);
        if (r) return r;
        break;
    case 17:
        r = rt_p2p_process_game_session_key(p, peerIndex, pData, size);
        if (r) return r;
        break;
    case 18:
        r = rt_p2p_process_peer_host_query(p, peerIndex, pData, size);
        if (r) return r;
        break;
    }
    return 0;
}

typedef struct { // 0x28
    /* 0x00 */ RT_LINKADDRESS IPAddress;
    /* 0x08 */ RT_U4BYTE Port;
    /* 0x0c */ RT_U4BYTE nPeerID;
    /* 0x10 */ RT_U2BYTE VirtualPort;
    /* 0x12 */ RT_U2BYTE pad12;
    /* 0x14 */ RT_U4BYTE nSendBufSize;
    /* 0x18 */ RT_U4BYTE nRecvBufSize;
    /* 0x1c */ RT_UDP_EVENT_CALLBACK pfEventCB;
    /* 0x20 */ RT_UDP_DATA_CALLBACK pfDataCB;
    /* 0x24 */ void *UserData;
} RT_UDP_CONNECT_PARAMS;
extern RT_RESULT rt_udp_connect(void *channel, RT_UDP_CONNECT_PARAMS *pParams, void **ppConnection);
extern RT_RESULT rt_udp_pre_accept(void *channel, RT_UDP_CONNECT_PARAMS *pParams, void **ppConnection);
extern RT_U4BYTE rt_comm_linkaddress_isnull(RT_LINKADDRESS a);
RT_RESULT rt_p2p_find_backlog_connection(RT_P2P *p, RT_P2P_ADDR_PORT *pAddr, void **ppConnection);
typedef struct { // 0x1c
    /* 0x00 */ RT_LINKADDRESS InternalIP;
    /* 0x08 */ RT_LINKADDRESS ExternalIP;
    /* 0x10 */ RT_U4BYTE InternalPort;
    /* 0x14 */ RT_U4BYTE ExternalPort;
    /* 0x18 */ RT_U4BYTE nVirtualPort;
} RT_P2P_PEER_INFO;

typedef void (*RT_P2P_CONNECT_CB)();

extern int InRtIsNull(RT_LINKADDRESS) __asm__("rt_comm_linkaddress_isnull");
extern int InRtIsEqual(RT_LINKADDRESS, RT_LINKADDRESS) __asm__("rt_comm_linkaddress_isequal");
extern void InRtSetNull(void *) __asm__("rt_comm_linkaddress_setnull");
extern void InRtGetStatus(void *, int *, unsigned short *) __asm__("rt_p2p_get_my_peer_status");
extern int InRtGetPeerByAddr(void *, void *, unsigned short *) __asm__("rt_p2p_get_peer_by_address");
extern int InRtFindFree(RT_P2P *) __asm__("rt_p2p_find_free_peer_index");
extern int InRtFindBacklog(RT_P2P *, RT_UDP_CONNECT_PARAMS *, void **) __asm__("rt_p2p_find_backlog_connection");
extern void InRtSetPeerId(int *, int) __asm__("rt_udp_set_peer_id");
extern int InRtAccept(int, int *) __asm__("rt_udp_accept");
extern int InRtPreAccept(void *, RT_UDP_CONNECT_PARAMS *, void **) __asm__("rt_udp_pre_accept");
extern int InRtSetInactivity(void *, void *) __asm__("rt_p2p_set_host_inactivity_timeout_connection");
int MEDIUS_P2P_SECTION(rt_p2p_incoming_peer) rt_p2p_incoming_peer(RT_P2P *p, RT_P2P_PEER_INFO *pPeerInfo)
{
    RT_UDP_CONNECT_PARAMS cparams;
    RT_PEER_INDEX peerIndex;
    int peerState;
    RT_P2P_PEER *pInfo;
    int error;
    int next;

    peerState = 0;
    peerIndex = 0xFFFE;
    if (p == 0)
        return 2;
    if (InRtIsNull(pPeerInfo->InternalIP))
        return 2;
    if (InRtIsNull(pPeerInfo->ExternalIP))
        return 2;
    InRtGetStatus(p, &peerState, &peerIndex);
    if (peerState == 9) {
    peerIndex = -2;
    error = InRtGetPeerByAddr(p, pPeerInfo, &peerIndex);
    if (error)
        return error;
    if (peerIndex == 0xFFFE) {
    next = InRtFindFree(p);
    peerIndex = next;
    if (next == 0xFFFE)
        return 0xD4E8;
    cparams.nPeerID = peerIndex;
    pInfo = &p->PeerInfo[peerIndex];
    pInfo->connId = 0;
    if (InRtIsEqual(pPeerInfo->InternalIP, pPeerInfo->ExternalIP) && pPeerInfo->InternalPort == pPeerInfo->ExternalPort) {
        InRtSetNull(&pPeerInfo->InternalIP);
        pPeerInfo->InternalPort = 0;
    }
    cparams.nPeerID = peerIndex;
    /* Matching note: the recovered field is 32-bit RT_UDP_PORT; narrowing the
       field directly gives retail's 16-bit load and scheduler alias edges. */
    cparams.VirtualPort = (RT_U2BYTE)pPeerInfo->nVirtualPort;
    cparams.pfDataCB = rt_udp_data_cb;
    cparams.pfEventCB = rt_udp_event_cb;
    cparams.nSendBufSize = p->nSendBufSize;
    cparams.nRecvBufSize = p->nRecvBufSize;
    cparams.UserData = p;
    if (!InRtIsNull(pPeerInfo->InternalIP) && pPeerInfo->InternalPort) {
        cparams.IPAddress = pPeerInfo->InternalIP;
        cparams.Port = pPeerInfo->InternalPort;
        error = InRtFindBacklog(p, &cparams, &pInfo->pConnection);
        if (error)
            return error;
        /* Matching note: these later stores use the explicit 16-bit peer-info
           read so the alias edges around the connection calls stay identical. */
        if (pInfo->pConnection) {
            InRtSetPeerId((int *)pInfo->pConnection, peerIndex);
            InRtAccept((int)p->channel, (int *)pInfo->pConnection);
            pInfo->state = 2;
            pInfo->s24 = (*(unsigned short *)&pPeerInfo->nVirtualPort);
            InRtSetInactivity(p, pInfo->pConnection);
        } else {
            error = InRtPreAccept(p->channel, &cparams, (void **)&pInfo->pConnection);
            if (error)
                return error;
            pInfo->state = 2;
            pInfo->s24 = (*(unsigned short *)&pPeerInfo->nVirtualPort);
            InRtSetInactivity(p, pInfo->pConnection);
        }
    }
    if (!InRtIsNull(pPeerInfo->ExternalIP) && pPeerInfo->ExternalPort) {
        cparams.IPAddress = pPeerInfo->ExternalIP;
        cparams.Port = pPeerInfo->ExternalPort;
        error = InRtFindBacklog(p, &cparams, &pInfo->pAltConnection);
        if (error)
            return error;
        if (pInfo->pAltConnection) {
            InRtSetPeerId((int *)pInfo->pAltConnection, peerIndex);
            InRtAccept((int)p->channel, (int *)pInfo->pAltConnection);
            pInfo->state = 2;
            pInfo->s24 = (*(unsigned short *)&pPeerInfo->nVirtualPort);
            InRtSetInactivity(p, pInfo->pAltConnection);
        } else {
            error = InRtPreAccept(p->channel, &cparams, (void **)&pInfo->pAltConnection);
            if (error)
                return error;
            pInfo->state = 2;
            pInfo->s24 = (*(unsigned short *)&pPeerInfo->nVirtualPort);
            InRtSetInactivity(p, pInfo->pAltConnection);
        }
    }
    } else {
        return 0xD4E7;
    }
    }
    return 0;
}

int MEDIUS_P2P_SECTION(rt_p2p_connect) rt_p2p_connect(RT_P2P *p, RT_P2P_PEER_INFO *pPeerInfo, RT_P2P_CONNECT_CB pfConnectCB)
{
    RT_UDP_CONNECT_PARAMS one, two;
    unsigned short index = 0xFFFE;
    int status = 0;
    RT_P2P_PEER *slot;
    int error;

    if (p == 0)
        return 2;
    rt_p2p_get_my_peer_status(p, &status, &index);
    if (status == 0) {
        slot = p->PeerInfo;
        rt_p2p_reset_peer_info(p, slot);
        if (rt_comm_linkaddress_isequal(pPeerInfo->InternalIP, pPeerInfo->ExternalIP) && pPeerInfo->InternalPort == pPeerInfo->ExternalPort) {
            rt_comm_linkaddress_setnull(&pPeerInfo->InternalIP);
            pPeerInfo->InternalPort = 0;
        }
        if (!rt_comm_linkaddress_isnull(pPeerInfo->ExternalIP) && pPeerInfo->ExternalPort) {
            void *handle;

            memset(&two, 0, sizeof(two));
            two.IPAddress = pPeerInfo->ExternalIP;
            handle = slot->pAltConnection;
            two.Port = pPeerInfo->ExternalPort;
            two.nPeerID = 0;
            two.VirtualPort = pPeerInfo->nVirtualPort;
            two.nSendBufSize = p->nSendBufSize;
            two.nRecvBufSize = p->nRecvBufSize;
            two.pfEventCB = rt_udp_event_cb;
            two.pfDataCB = rt_udp_data_cb;
            two.UserData = p;
            if (handle)
                return 0xD2F3;
            error = rt_udp_connect(p->channel, &two, &slot->pAltConnection);
            if (error)
                return error;
            {
                unsigned short token = pPeerInfo->nVirtualPort;

                p->HostPeerIndex = 0;
                slot->state = 1;
                slot->s24 = token;
            }
        }
        if (!rt_comm_linkaddress_isnull(pPeerInfo->InternalIP) && pPeerInfo->InternalPort) {
            void *handle;

            memset(&one, 0, sizeof(one));
            one.IPAddress = pPeerInfo->InternalIP;
            one.Port = pPeerInfo->InternalPort;
            one.nPeerID = 0;
            one.VirtualPort = pPeerInfo->nVirtualPort;
            one.nSendBufSize = p->nSendBufSize;
            one.nRecvBufSize = p->nRecvBufSize;
            handle = slot->pConnection;
            one.pfEventCB = rt_udp_event_cb;
            one.pfDataCB = rt_udp_data_cb;
            one.UserData = p;
            if (handle)
                return 0xD2F3;
            error = rt_udp_connect(p->channel, &one, &slot->pConnection);
            if (error)
                return error;
            {
                unsigned short token = pPeerInfo->nVirtualPort;

                p->HostPeerIndex = 0;
                slot->state = 1;
                slot->s24 = token;
            }
        }
        if (slot->state != 1)
            return 0xD4ED;
        *(void **)&p->pErrorCallback = (void *)pfConnectCB;
        return 0;
    }
    return 0xD4E7;
}

RT_RESULT MEDIUS_P2P_SECTION(rt_p2p_process_new_peer) rt_p2p_process_new_peer(RT_P2P *p, RT_PEER_INDEX peerIndex, RT_U1BYTE *pData, RT_U4BYTE size)
{
    RT_UDP_CONNECT_PARAMS cp;
    RT_P2P_NEW_PEER_MSG msg;
    RT_PEER_INDEX myIndex = 0xFFFE;
    int status = 0;
    RT_RESULT r = 6;
    RT_RESULT r2;
    RT_P2P_PEER *peer;
    void *pMask;
    void **ppConn;
    int i;
    RT_PEER_INDEX idx;

    __builtin_memcpy(&msg, pData, sizeof(msg));
    cp.nPeerID = msg.peerIndex;
    if (msg.peerIndex >= p->MaxPeers) return 0xD4EC;
    peer = &p->PeerInfo[msg.peerIndex];
    peer->connId = msg.connId;
    if (p->nSessionConnId < msg.connId) p->nSessionConnId = msg.connId;
    rt_p2p_get_my_peer_status(p, &status, &myIndex);
    if (status != 0 && status != 7 && status != 8) goto out;
    if (p->HostPeerIndex != msg.hostIndex) {
        pMask = peer->pMask;
        *peer = *p->PeerInfo;
        peer->pMask = pMask;
        rt_p2p_reset_peer_info(p, p->PeerInfo);
        p->HostPeerIndex = msg.hostIndex;
        if (peer->pConnection) rt_udp_set_peer_id(peer->pConnection, msg.hostIndex);
        if (peer->pAltConnection) rt_udp_set_peer_id(peer->pAltConnection, msg.hostIndex);
    }
    if (msg.connId == msg.pad20) {
        if (status != 0) goto out;
        idx = cp.nPeerID;
        peer->state = 7;
        p->MyPeerIndex = idx;
        p->bEnabDisconnectFwd = msg.bEnabDisconnectFwd;
        return 0;
    }
    if (msg.peerIndex == msg.hostIndex) {
        peer->connId = msg.connId;
        return 0;
    }
    cp.nSendBufSize = p->nSendBufSize;
    cp.nRecvBufSize = p->nRecvBufSize;
    cp.pfDataCB = rt_udp_data_cb;
    cp.pfEventCB = rt_udp_event_cb;
    cp.UserData = p;
    cp.VirtualPort = msg.s24;
    cp.IPAddress = msg.ExtIP;
    cp.Port = msg.ExtPort;
    i = 2;
    ppConn = &peer->pConnection;
    do {
        if (!rt_comm_linkaddress_isnull(cp.IPAddress) && cp.Port != 0) {
            r2 = rt_p2p_find_backlog_connection(p, (RT_P2P_ADDR_PORT *)&cp, ppConn);
            if (r2) return r2;
            if (*ppConn) {
                rt_udp_set_peer_id(*ppConn, msg.peerIndex);
                r = rt_udp_accept(p->channel, *ppConn);
            } else if (msg.connId < msg.pad20) {
                r = rt_udp_connect(p->channel, &cp, ppConn);
            } else if (msg.pad20 < msg.connId) {
                r = rt_udp_pre_accept(p->channel, &cp, ppConn);
            }
            if (r) return r;
            peer->state = 2;
            peer->s24 = msg.s24;
        }
        cp.IPAddress = msg.IntIP;
        cp.Port = msg.IntPort;
        ppConn = &peer->pAltConnection;
    } while (--i);
out:
    return 0;
}

RT_RESULT MEDIUS_P2P_SECTION(rt_p2p_process_coordinate_data) rt_p2p_process_coordinate_data(RT_P2P *p, RT_PEER_INDEX peerIndex, RT_U1BYTE *pData, RT_U4BYTE size)
{
    RT_PEER_INDEX idx = 0xFFFE;
    int status = 0;
    unsigned int i;
    rt_p2p_get_my_peer_status(p, &status, &idx);
    if ((unsigned int)(status - 8) < 2) {
        p->PeerInfo[peerIndex].bCoordinateDone = 1;
        if (--p->nPendingCoordinate == 0) {
            p->pCoordinateCallback(1, 1, p->pUserData);
            p->bCoordinated = 1;
            for (i = 0; i < p->MaxPeers; i++) {
                p->PeerInfo[i].bCoordinateDone = 0;
            }
        }
    }
    return 0;
}

RT_RESULT MEDIUS_P2P_SECTION(rt_p2p_process_connect_complete) rt_p2p_process_connect_complete(RT_P2P *p, RT_PEER_INDEX peerIndex, RT_U1BYTE *pData, RT_U4BYTE size)
{
    RT_PEER_INDEX idx = 0xFFFE;
    int status = 0;
    rt_p2p_get_my_peer_status(p, &status, &idx);
    p->nConnected++;
    if ((unsigned int)(status - 8) < 2) {
        p->pConnectCallback(peerIndex, 0, p->pUserData);
    } else {
        p->PeerInfo[peerIndex].bConnectComplete = 1;
    }
    return 0;
}

RT_RESULT MEDIUS_P2P_SECTION(rt_p2p_process_broadcast_update) rt_p2p_process_broadcast_update(RT_P2P *ip2p, RT_PEER_INDEX peerIndex, RT_U1BYTE *pData, RT_U4BYTE size)
{
    RT_BROADCAST_MSG msg;
    msg = *(RT_BROADCAST_MSG *)pData;
    ip2p->PeerInfo[peerIndex].BroadcastIndex = msg.Index;
    ip2p->pBroadcastCallback(peerIndex, msg.Index, ip2p->pUserData);
    return 0;
}

RT_RESULT MEDIUS_P2P_SECTION(rt_p2p_process_connection_detached) rt_p2p_process_connection_detached(RT_P2P *p, RT_PEER_INDEX peerIndex, RT_U1BYTE *pData, RT_U4BYTE size)
{
    RT_P2P3_MSG6U m;
    if (p->MyPeerIndex != p->HostPeerIndex) {
        return 0;
    }
    m.s = *(RT_P2P3_MSG6 *)pData;
    if (p->PeerInfo[m.h[1]].pConnection == 0 && p->PeerInfo[m.h[1]].pAltConnection == 0) {
        return 0;
    }
    if (p->PeerInfo[m.h[2]].pConnection != 0) {
        rt_p2p_generic_disconnect(p, p->PeerInfo[m.h[2]].pConnection, 1, 0xD2F3);
        return 0;
    }
    if (p->PeerInfo[m.h[2]].pAltConnection != 0) {
        rt_p2p_generic_disconnect(p, p->PeerInfo[m.h[2]].pAltConnection, 1, 0xD2F3);
    }
    return 0;
}

RT_RESULT MEDIUS_P2P_SECTION(rt_p2p_process_broadcast_disconnect) rt_p2p_process_broadcast_disconnect(RT_P2P *p, RT_PEER_INDEX peerIndex, RT_U1BYTE *pData, RT_U4BYTE size)
{
    RT_P2P3_MSG6U m;
    m.s = *(RT_P2P3_MSG6 *)pData;
    if (p->PeerInfo[m.h[1]].connId != m.h[2])
        return 0;
    if (p->PeerInfo[m.h[1]].pConnection) {
        rt_p2p_generic_disconnect(p, p->PeerInfo[m.h[1]].pConnection, 1, 0xD2F3);
        return 0;
    }
    if (p->PeerInfo[m.h[1]].pAltConnection)
        rt_p2p_generic_disconnect(p, p->PeerInfo[m.h[1]].pAltConnection, 1, 0xD2F3);
    return 0;
}

RT_RESULT MEDIUS_P2P_SECTION(rt_p2p_process_local_broadcast_test) rt_p2p_process_local_broadcast_test(RT_P2P *ip2p, RT_PEER_INDEX peerIndex, RT_U1BYTE *pData, RT_U4BYTE size)
{
    if (ip2p->PeerInfo[peerIndex].bSendBroadcasts != 1) {
        ip2p->PeerInfo[peerIndex].bSendBroadcasts = 1;
    }
    return 0;
}

RT_RESULT MEDIUS_P2P_SECTION(rt_p2p_process_overlay_type) rt_p2p_process_overlay_type(RT_P2P *p, RT_PEER_INDEX peerIndex, RT_U1BYTE *pData, RT_U4BYTE size)
{
    RT_P2P_OVERLAY_TYPE_UNION msg;
    msg.raw = *(RT_P2P_MSG8 *)pData;
    if (p->OverlayInfo != 0) {
        p->OverlayInfo[msg.s.overlayIndex].Type = msg.s.Type;
    }
    return 0;
}

RT_RESULT MEDIUS_P2P_SECTION(rt_p2p_process_join_overlay) rt_p2p_process_join_overlay(RT_P2P *p, RT_PEER_INDEX peerIndex, RT_U1BYTE *pData, RT_U4BYTE size)
{
    RT_P2P_JOIN_MSG join;
    RT_P2P_MSG4 msg;
    RT_VEC vec;
    RT_RESULT result;
    RT_OVERLAY_INFO *ov = 0;
    RT_PEER_INDEX myIndex;

    if (p == 0) return 2;
    myIndex = p->MyPeerIndex;
    if (myIndex >= p->MaxPeers) return 0;
    join = *(RT_P2P_JOIN_MSG *)pData;
    if (p->OverlayInfo != 0) {
        if (p->OverlayInfo[join.overlayIndex].pPeers[myIndex] != 0) {
            ov = &p->OverlayInfo[join.overlayIndex];
            ov->pPeers[peerIndex] = &p->PeerInfo[peerIndex];
            ov->nPeers++;
            result = rt_p2p_update_grid(p, ov, myIndex);
            if (result) return result;
            msg.type = rt_p2p_pack_type(7, 4);
            vec.nCount = 0;
            vec.nTotal = 0;
            msg.flag = join.overlayIndex;
            vec.e[vec.nCount].pData = &msg;
            vec.e[vec.nCount].nLength = 4;
            vec.nTotal += 4;
            vec.nCount++;
            result = rt_p2p_isend(p, &p->PeerInfo[peerIndex], 0xF000, &vec);
            if (result) return result;
        }
    }
    return 0;
}

RT_RESULT MEDIUS_P2P_SECTION(rt_p2p_process_join_response) rt_p2p_process_join_response(RT_P2P *p, RT_PEER_INDEX peerIndex, RT_U1BYTE *pData, RT_U4BYTE size)
{
    RT_P2P_JOIN_MSG msg;
    RT_OVERLAY_INFO *pOverlay;
    RT_RESULT result;
    RT_PEER_INDEX myIndex;

    if (p == 0) return 2;
    msg = *(RT_P2P_JOIN_MSG *)pData;
    myIndex = p->MyPeerIndex;
    if (p->OverlayInfo != 0) {
        if (p->OverlayInfo[msg.overlayIndex].pPeers[myIndex] != 0) {
            pOverlay = &p->OverlayInfo[msg.overlayIndex];
            if (pOverlay->pPeers[peerIndex] == 0) {
                pOverlay->pPeers[peerIndex] = &p->PeerInfo[peerIndex];
                pOverlay->nPeers++;
                result = rt_p2p_update_grid(p, pOverlay, myIndex);
                if (result) return result;
            }
        }
    }
    return 0;
}

RT_RESULT MEDIUS_P2P_SECTION(rt_p2p_process_quit_overlay) rt_p2p_process_quit_overlay(RT_P2P *p, RT_PEER_INDEX peerIndex, RT_U1BYTE *pData, RT_U4BYTE size)
{
    RT_P2P_JOIN_MSG msg;
    RT_OVERLAY_INFO *pOverlay;
    RT_U4BYTE i;
    RT_RESULT result;
    RT_PEER_INDEX myIndex;

    if (p == 0) return 2;
    msg = *(RT_P2P_JOIN_MSG *)pData;
    myIndex = p->MyPeerIndex;
    if (p->OverlayInfo != 0) {
        if (p->OverlayInfo[msg.overlayIndex].pPeers[myIndex] != 0) {
            pOverlay = &p->OverlayInfo[msg.overlayIndex];
            for (i = 0; i < 3; i++) {
                if (pOverlay->pPeers[peerIndex] == pOverlay->pNeighbors[i]) {
                    pOverlay->pNeighbors[i] = 0;
                }
            }
            if (pOverlay->pPeers[peerIndex] != 0) {
                pOverlay->pPeers[peerIndex] = 0;
                pOverlay->nPeers--;
            }
            result = rt_p2p_update_grid(p, pOverlay, myIndex);
            if (result) return result;
        }
    }
    return 0;
}

RT_RESULT MEDIUS_P2P_SECTION(rt_p2p_process_ignore_update) rt_p2p_process_ignore_update(RT_P2P *p, RT_PEER_INDEX peerIndex, RT_U1BYTE *pData, RT_U4BYTE size)
{
    RT_P2P_IGNORE_MSG msg;
    msg.raw = *(RT_P2P_MSG12 *)pData;
    if (p->OverlayInfo != 0) {
        p->OverlayInfo[msg.s.overlayIndex].pPeers[msg.s.peerIndex]->bIgnore = msg.s.bIgnore;
    }
    return 0;
}

typedef struct {
    RT_U2BYTE type;
    RT_U2BYTE seq;
    RT_PEER_INDEX src;
    RT_U1BYTE overlayIndex;
    RT_U1BYTE pad7;
    RT_U2BYTE flags;
} RT_P2P_GRID_HDR;
typedef void (*RT_P2P_GRID_CB)(RT_PEER_INDEX src, RT_U1BYTE overlayIndex, RT_U4BYTE mode, RT_U1BYTE d, RT_U2BYTE seq, RT_U1BYTE *pData, RT_U4BYTE size, void *pUserData);

RT_RESULT MEDIUS_P2P_SECTION(rt_p2p_process_grid_data) rt_p2p_process_grid_data(RT_P2P *p, RT_PEER_INDEX peerIndex, RT_U1BYTE *pData, RT_U4BYTE size)
{
    RT_P2P_GRID_HDR hdr;
    RT_P2P_PEER *list[3];
    RT_VEC vec;
    RT_U1BYTE d;
    RT_U4BYTE nList = 0;
    RT_U4BYTE mode;
    RT_U4BYTE k;
    RT_U4BYTE ni;
    RT_OVERLAY_INFO *ov;
    RT_P2P_PEER *peer;
    RT_P2P_PEER *n;
    RT_U2BYTE *pSeq;

    vec.nCount = 0;
    vec.nTotal = 0;
    ni = vec.nCount;
    if (ni < 8) {
        vec.e[ni].pData = pData;
        vec.e[ni].nLength = size;
        vec.nTotal += size;
        vec.nCount++;
    }
    size -= 8;
    rt_msg_get_u2byte(pData + 2, &hdr.seq);
    rt_msg_get_u2byte(pData + 4, &hdr.src);
    rt_msg_get_ubyte(pData + 6, &hdr.overlayIndex);
    mode = hdr.overlayIndex >> 6;
    hdr.overlayIndex &= 0x3F;
    rt_msg_get_ubyte(pData + 7, &d);
    pData += 8;
    hdr.flags = d & 0xF;
    d = (d & 0xF0) >> 4;
    if (p->OverlayInfo == 0) goto out;
    ov = &p->OverlayInfo[hdr.overlayIndex];
    peer = &p->PeerInfo[peerIndex];
    if (ov->pPeers[peerIndex] != peer) return 0;
    if (ov->Type == 1) {
        pSeq = (RT_U2BYTE *)((mode << 1) + (hdr.src * 0x50 + (RT_U4BYTE)p->PeerInfo) + 0x36);
        if ((short)(*pSeq - hdr.seq) >= 0) {
            if (*pSeq >= 0x7FFF || (short)hdr.seq >= 0) return 0;
            *pSeq = hdr.seq;
        }
        for (k = 0; k < 3; k++) {
            n = ov->pNeighbors[k];
            if (n == &p->PeerInfo[peerIndex]) continue;
            if (n == &p->PeerInfo[hdr.src]) continue;
            if (n == 0) continue;
            list[nList] = n;
            nList++;
        }
        if (nList) {
            rt_p2p_isend_list(p, list, nList, hdr.flags, &vec);
        }
    }
    ((RT_P2P_GRID_CB)p->pGridCallback)(hdr.src, hdr.overlayIndex, mode, d, hdr.seq, pData, size, p->pUserData);
    *(RT_U2BYTE *)((mode << 1) + (hdr.src * 0x50 + (RT_U4BYTE)p->PeerInfo) + 0x36) = hdr.seq;
out:
    return 0;
}


RT_RESULT MEDIUS_P2P_SECTION(rt_p2p_send_local_broadcast_tests) rt_p2p_send_local_broadcast_tests(RT_P2P *p)
{
    RT_VEC vec;
    RT_P2P_MSG2 msg;
    RT_U4BYTE elapsed;
    if (p->bLocalBroadcastTest != 0 && p->nLocalBroadcastTests < 10) {
        rt_time_elapsed(p->LocalBroadcastTime, &elapsed);
        if (elapsed > 500) {
            msg.type = rt_p2p_pack_type(4, 2);
            vec.nCount = 0;
            vec.nTotal = 0;
            vec.e[vec.nCount].pData = &msg;
            vec.e[vec.nCount].nLength = 2;
            vec.nTotal += 2;
            vec.nCount++;
            rt_udp_broadcast(p->channel, 0, &vec);
            p->nLocalBroadcastTests++;
            rt_time_start(p->LocalBroadcastTime);
        }
    }
    return 0;
}

int MEDIUS_P2P_SECTION(rt_p2p_isend) rt_p2p_isend(RT_P2P *p, RT_P2P_PEER *peer, unsigned short flags, RT_VEC *vec)
{
    int r = 0xD2F3;
    if (peer->pConnection && peer->bConn) {
        r = rt_udp_send(p->channel, peer->pConnection, flags, vec);
        if (r)
            return r;
    } else if (peer->pAltConnection && peer->bAltConn) {
        r = rt_udp_send(p->channel, peer->pAltConnection, flags, vec);
        if (r)
            return r;
    }
    return r;
}

RT_RESULT MEDIUS_P2P_SECTION(rt_p2p_isend_list) rt_p2p_isend_list(RT_P2P *p, RT_P2P_PEER **list, int n, unsigned short flags, RT_VEC *vec)
{
    RT_U4BYTE i;
    RT_P2P_PEER *peer;
    void *conn;
    void **pOut;
    RT_RESULT result;

    if (list != 0) {
        for (i = 0; i < n; i++) {
            if (list[i]->pConnection != 0 && list[i]->bConn != 0) {
                p->pSendList[i] = list[i]->pConnection;
            } else if (list[i]->pAltConnection != 0 && list[i]->bAltConn != 0) {
                p->pSendList[i] = list[i]->pAltConnection;
            } else {
                p->pSendList[i] = 0;
            }
        }
    } else {
        n = 0;
        peer = p->PeerInfo;
        for (i = 0; i < p->MaxPeers; i++, peer++) {
            if (peer->state == 3 || peer->state == 4) {
                if (peer->pConnection != 0 && peer->bConn != 0) {
                    p->pSendList[n++] = peer->pConnection;
                } else if (peer->pAltConnection != 0 && peer->bAltConn != 0) {
                    p->pSendList[n++] = peer->pAltConnection;
                }
            }
        }
    }
    if (n != 0) {
        result = rt_udp_send_list(p->channel, p->pSendList, n, flags, vec);
    } else {
        result = 0xD2F3;
    }
    return result;
}

RT_RESULT MEDIUS_P2P_SECTION(rt_p2p_send_my_broadcast_flag) rt_p2p_send_my_broadcast_flag(RT_P2P *p, RT_PEER_INDEX peerIndex)
{
    RT_P2P_MSG4 msg;
    RT_VEC vec;
    if (peerIndex >= p->MaxPeers) {
        return 0xD4E6;
    }
    msg.type = rt_p2p_pack_type(2, 4);
    vec.nCount = 0;
    vec.nTotal = 0;
    msg.flag = p->bReceiveBroadcasts;
    vec.e[vec.nCount].pData = &msg;
    vec.e[vec.nCount].nLength = 4;
    vec.nTotal += 4;
    vec.nCount++;
    return rt_p2p_isend(p, &p->PeerInfo[peerIndex], 0xF000, &vec);
}

RT_RESULT rt_p2p_determine_new_host(RT_P2P *p, short *pHost);
RT_RESULT rt_p2p_notify_peers_disconnect_forwarding(int reason, RT_P2P *p, int state, RT_PEER_INDEX a, RT_PEER_INDEX peerIndex);
RT_RESULT rt_p2p_notify_peers_disconnect(RT_P2P *p, RT_PEER_INDEX count, RT_PEER_INDEX peerIndex);
RT_RESULT rt_p2p_set_host_invactivity_timeout_session(RT_P2P *p);
RT_RESULT rt_p2p_generic_disconnect_(RT_P2P *p, void *pConnection, int reason, int Error) __asm__("rt_p2p_generic_disconnect");

RT_RESULT MEDIUS_P2P_SECTION(rt_p2p_generic_disconnect) rt_p2p_generic_disconnect_(RT_P2P *p, void *pConnection, int reason, int Error)
{
    RT_PEER_INDEX idx[2];
    RT_VEC vec;
    RT_U2BYTE msg;
    int status = 0;
    RT_PEER_INDEX peerIndex = 0xFFFE;
    RT_PEER_INDEX invalid = 0xFFFE;
    RT_P2P_PEER *peer;
    RT_OVERLAY_INFO *ov;
    RT_U4BYTE i;
    RT_RESULT r;

    idx[0] = peerIndex;
    idx[1] = peerIndex;
    rt_p2p_get_my_peer_status(p, &status, &idx[0]);
    peerIndex = rt_p2p_get_peer_by_connection(p, pConnection);
    if (peerIndex == invalid) {
        rt_udp_disconnect(p->channel, pConnection);
        if (status != 7) {
            if (status != 0) return 0;
            __asm__(""); // fake match: scheduling
        }
        goto fatal;
    }
    peer = &p->PeerInfo[peerIndex];
    if (p->OverlayInfo != 0) {
        for (i = 0; i < p->nOverlays; i++) {
            ov = &p->OverlayInfo[i];
            if (peer == ov->pPeers[peerIndex]) {
                ov->pPeers[peerIndex] = 0;
                ov->nPeers--;
                r = rt_p2p_update_grid(p, ov, idx[0]);
                if (r) return r;
            }
        }
    }
    if (peer->pConnection != 0) {
        rt_udp_disconnect(p->channel, peer->pConnection);
        peer->pConnection = 0;
    }
    if (peer->pAltConnection != 0) {
        rt_udp_disconnect(p->channel, peer->pAltConnection);
        peer->pAltConnection = 0;
    }
    if (status == 7 && idx[0] != 0xFFFE) {
        if (peerIndex != p->HostPeerIndex) {
            peer->state = 5;
            return 0;
        }
        goto fatal;
    }
    if (status == 0 || status == 7) {
    fatal:
        rt_p2p_disconnect(p);
        if (p->pErrorCallback != 0) {
            p->pErrorCallback(0xFFFE, 0, 0xD4E5, p->pUserData);
        }
        return 0xD4E5;
    }
    p->pConnectCallback(peerIndex, 1, p->pUserData);
    if (peer->state == 3 || peer->state == 4) {
        p->nConnected--;
        if (peer->connId <= p->nCoordConnId && p->bCoordinated == 0 && peer->bCoordinateDone == 0) {
            if (--p->nPendingCoordinate == 0) {
                p->pCoordinateCallback(1, 1, p->pUserData);
                p->bCoordinated = 1;
                for (i = 0; i < p->MaxPeers; i++) {
                    p->PeerInfo[i].bCoordinateDone = 0;
                }
            }
        }
    }
    if (peer->state == 4) {
        rt_p2p_determine_new_host(p, (short *)&idx[1]);
    }
    if (p->bEnabDisconnectFwd != 0) {
        rt_p2p_notify_peers_disconnect_forwarding(reason, p, status, idx[0], peerIndex);
    } else {
        rt_p2p_notify_peers_disconnect(p, idx[0], peerIndex);
    }
    rt_p2p_reset_peer_info(p, peer);
    if (idx[1] != 0xFFFE) {
        p->pf1F8(idx[1], p->pUserData);
        if (p->bCoordinated != 0) {
            p->bCoordinated = 0;
            p->nCoordConnId = p->nSessionConnId;
            { register RT_U2BYTE c __asm__("$3") = p->nConnected; p->nPendingCoordinate += c; } // fake match: register pinning
            msg = rt_p2p_pack_type(16, 2);
            vec.nCount = 0;
            vec.nTotal = 0;
            vec.e[vec.nCount].pData = &msg;
            vec.e[vec.nCount].nLength = 2;
            vec.nTotal += 2;
            vec.nCount++;
            r = rt_p2p_isend_list(p, 0, 0, 0xF000, &vec);
            if (r != 0 && r != 0xD2F3) return r;
            if (p->nPendingCoordinate == 0) {
                p->pCoordinateCallback(1, 1, p->pUserData);
                p->bCoordinated = 1;
                for (i = 0; i < p->MaxPeers; i++) {
                    p->PeerInfo[i].bCoordinateDone = 0;
                }
            }
        }
        if (idx[1] == idx[0]) {
            rt_p2p_set_host_invactivity_timeout_session(p);
        }
    }
    if (p->pf208 != 0) {
        ((RT_P2P_TOKEN_CB9)p->pf208)(p->pUserData, peerIndex, 0, 0, 0, 0, 0, 0, 15);
    }
    return 0;
}

RT_RESULT MEDIUS_P2P_SECTION(rt_p2p_determine_new_host) rt_p2p_determine_new_host(RT_P2P *p, short *pHost)
{
    RT_PEER_INDEX i;
    RT_PEER_INDEX best;
    RT_U2BYTE minId;
    RT_P2P_PEER *peers;
    RT_P2P_PEER *peer;
    minId = 0xFFFE;
    best = 0xFFFF;
    if (pHost == 0) {
        return 2;
    }
    peer = p->PeerInfo;
    *pHost = -2;
    peers = peer;
    for (i = 0; i < p->MaxPeers; i++, peer++) {
        if ((peer->state == 3 || peer->state == 8) && peer->connId < minId) {
            best = i;
            minId = peer->connId;
        }
    }
    peer = &peers[best];
    if (peer->state == 3) {
        *pHost = best;
        peer->state = 4;
    } else if (peer->state == 8) {
        *pHost = best;
        peer->state = 9;
    }
    p->HostPeerIndex = *pHost;
    return 0;
}

RT_RESULT MEDIUS_P2P_SECTION(rt_p2p_send_connection_detached_to_host) rt_p2p_send_connection_detached_to_host(RT_P2P *p, RT_PEER_INDEX a, RT_PEER_INDEX b)
{
    RT_VEC vec;
    RT_P2P_MSG6 msg;
    if (p == 0) {
        return 2;
    }
    msg.type = rt_p2p_pack_type(0xD, 6);
    msg.peerIndex = a;
    msg.connId = b;
    vec.nCount = 0;
    vec.nTotal = 0;
    vec.e[vec.nCount].pData = &msg;
    vec.e[vec.nCount].nLength = 6;
    vec.nTotal += 6;
    vec.nCount++;
    return rt_p2p_isend(p, &p->PeerInfo[p->HostPeerIndex], 0xF000, &vec);
}

RT_RESULT MEDIUS_P2P_SECTION(rt_p2p_send_broadcast_disconnect) rt_p2p_send_broadcast_disconnect(RT_P2P *p, RT_PEER_INDEX peerIndex)
{
    RT_VEC vec;
    RT_P2P_MSG6 msg;
    msg.type = rt_p2p_pack_type(3, 6);
    msg.peerIndex = peerIndex;
    msg.connId = p->PeerInfo[peerIndex].connId;
    vec.nCount = 0;
    vec.nTotal = 0;
    vec.e[vec.nCount].pData = &msg;
    vec.e[vec.nCount].nLength = 6;
    vec.nTotal += 6;
    vec.nCount++;
    rt_p2p_isend_list(p, 0, 0, 0xF000, &vec);
    return 0;
}

RT_RESULT MEDIUS_P2P_SECTION(rt_p2p_notify_peers_disconnect_forwarding) rt_p2p_notify_peers_disconnect_forwarding(int reason, RT_P2P *p, int state, RT_PEER_INDEX a, RT_PEER_INDEX peerIndex)
{
    RT_P2P_PEER *peer;
    if (reason == 3 || reason == 1) {
        rt_p2p_send_broadcast_disconnect(p, peerIndex);
    } else if (reason == 2) {
        peer = &p->PeerInfo[peerIndex];
        if (state == 9 || peer->state == 4) {
            rt_p2p_send_broadcast_disconnect(p, peerIndex);
        } else {
            rt_p2p_send_connection_detached_to_host(p, a, peerIndex);
        }
    }
    return 0;
}

RT_RESULT MEDIUS_P2P_SECTION(rt_p2p_notify_peers_disconnect) rt_p2p_notify_peers_disconnect(RT_P2P *p, RT_PEER_INDEX count, RT_PEER_INDEX peerIndex)
{
    int found = 0;
    RT_PEER_INDEX i = 0;
    int state;
    if (count != 0) {
        if (peerIndex < count) {
            i = count - 1;
        }
    } else {
        i = p->MaxPeers - 1;
    }
    while (peerIndex < i) {
        state = p->PeerInfo[i].state;
        if (state == 3) {
            found = 1;
        }
        if (state == 4) {
            found = 1;
        }
        i--;
    }
    if (found == 0) {
        rt_p2p_send_broadcast_disconnect(p, peerIndex);
    }
    return 0;
}

int MEDIUS_P2P_SECTION(rt_p2p_save_backlog_connection) rt_p2p_save_backlog_connection(RT_P2P *b, void *conn)
{
    unsigned int i;
    unsigned int freeIdx = 32;
    for (i = 0; i < 32; i++) {
        if (b->Backlog[i].pConnection == conn)
            return 0;
        if (b->Backlog[i].pConnection == 0 && freeIdx == 32)
            freeIdx = i;
    }
    if (freeIdx != 32) {
        b->Backlog[freeIdx].pConnection = conn;
        rt_time_start(b->Backlog[freeIdx].StartTime);
        return 0;
    }
    rt_udp_deny(b->channel, conn);
    return 0;
}

RT_RESULT MEDIUS_P2P_SECTION(rt_p2p_find_backlog_connection) rt_p2p_find_backlog_connection(RT_P2P *p, RT_P2P_ADDR_PORT *pAddr, void **ppConnection)
{
    unsigned int i;
    RT_LINKADDRESS ip;
    RT_U4BYTE port;
    RT_RESULT result;
    for (i = 0; i < 32; i++) {
        if (p->Backlog[i].pConnection != 0) {
            result = rt_udp_get_address(p->channel, p->Backlog[i].pConnection, &ip, &port);
            if (result != 0) {
                return result;
            }
            if (rt_comm_linkaddress_isequal(ip, pAddr->IP) && port == pAddr->Port) {
                *ppConnection = p->Backlog[i].pConnection;
                p->Backlog[i].pConnection = 0;
                return 0;
            }
        }
    }
    return 0;
}

RT_RESULT MEDIUS_P2P_SECTION(rt_p2p_timeout_backlog_connection) rt_p2p_timeout_backlog_connection(RT_P2P *p)
{
    unsigned int i;
    RT_U4BYTE elapsed;
    for (i = 0; i < 32; i++) {
        if (p->Backlog[i].pConnection != 0) {
            rt_time_elapsed(p->Backlog[i].StartTime, &elapsed);
            if (elapsed >= 7501) {
                rt_udp_disconnect(p->channel, p->Backlog[i].pConnection);
                p->Backlog[i].pConnection = 0;
            }
        }
    }
    return 0;
}

int MEDIUS_P2P_SECTION(rt_p2p_generate_grid_fill_empties) rt_p2p_generate_grid_fill_empties(RT_P2P *p, signed char idx, signed char *pCount)
{
    signed char *myRow;
    signed char *row = 0;
    signed char i;
    int j;
    int k;
    int slot;

    myRow = (signed char *)p->grid + idx * 3;
    for (j = 0; j < 3; j++) {
        if (myRow[j] == -1) {
            for (i = 0; i < idx; i++) {
                row = (signed char *)p->grid + i * 3;
                if (row != myRow) {
                    slot = -1;
                    for (k = 0; k < 3; k++) {
                        if (row[k] == -1) {
                            if (slot == -1) slot = k;
                        } else if (row[k] == idx) {
                            slot = -1;
                            break;
                        }
                    }
                    if (slot != -1) {
                        myRow[j] = i;
                        row[slot] = idx;
                        (*pCount)++;
                        break;
                    }
                }
            }
        }
    }
    return 0;
}

int MEDIUS_P2P_SECTION(rt_p2p_generate_grid_add_peer) rt_p2p_generate_grid_add_peer(RT_P2P *p, char idx)
{
    signed char cnt = 0;
    signed char pos[2];
    signed char *edges[2];
    signed char *g;
    int c;
    int j, k, m;
    int r;
    unsigned char odd;

    r = rt_p2p_generate_grid_fill_empties(p, idx, &cnt);
    if (r) return r;
    if (cnt < 2) {
        if (idx <= 0) goto out;
        odd = idx & 1;
        if (odd == 0) {
            pos[0] = idx / 2;
            pos[1] = idx >> 2;
        } else {
            pos[0] = idx / 3;
            pos[1] = idx / 5;
        }
        c = cnt;
        edges[0] = (signed char *)p->grid + pos[0] * 3;
        edges[1] = (signed char *)p->grid + pos[1] * 3;
        for (j = 0; c < 2 && j < 2; j++) {
            for (k = 0; k < 3; k++) {
                int e = edges[j][k];
                if (e == -1) continue;
                g = (signed char *)p->grid + e;
                m = 0;
                if (g[0] == pos[j]) {
                    g[0] = -1;
                } else {
                loop:
                    m++;
                    if (m < 3) {
                        if (g[m] != pos[j]) goto loop;
                        g[m] = -1;
                    }
                }
                edges[j][k] = -1;
                c++;
                break;
            }
        }
        r = rt_p2p_generate_grid_fill_empties(p, idx, &cnt);
        if (r) return r;
    }
out:
    return 0;
}

int MEDIUS_P2P_SECTION(rt_p2p_generate_grid) rt_p2p_generate_grid(RT_P2P *p, unsigned int n)
{
    unsigned int i;
    int r;
    memset(p->grid, -1, p->MaxPeers * 3);
    for (i = 0; i < n; i++) {
        r = rt_p2p_generate_grid_add_peer(p, i);
        if (r)
            return r;
    }
    return 0;
}

extern signed char D_196B70[][3];
extern signed char D_196B78[][3];
extern signed char D_196B80[][3];
extern signed char D_196B90[][3];
extern signed char D_196BA0[][3];
extern signed char D_196BB0[][3];
extern signed char D_196BC8[][3];
extern signed char D_196BE0[][3];
extern signed char D_196BF8[][3];
extern signed char D_196C18[][3];
extern signed char D_196C38[][3];
extern signed char D_196C60[][3];
extern signed char D_196C88[][3];
extern signed char D_196CB0[][3];
extern signed char D_196CE0[][3];
extern signed char D_196D10[][3];
extern signed char D_196D40[][3];
extern signed char D_196D78[][3];
extern signed char D_196DB0[][3];
extern signed char D_196DF0[][3];
extern signed char D_196E30[][3];
extern signed char D_196E70[][3];
extern signed char D_196EB8[][3];
extern signed char D_196F00[][3];
extern signed char D_196F48[][3];
extern signed char D_196F98[][3];
extern signed char D_196FE8[][3];
extern signed char D_197040[][3];
extern signed char D_197098[][3];
extern signed char D_1970F0[][3];
extern signed char D_197150[][3];
extern signed char D_1971B0[][3];

RT_RESULT MEDIUS_P2P_SECTION(rt_p2p_get_peer_grid_edges) rt_p2p_get_peer_grid_edges(RT_P2P *p, RT_U4BYTE nPeers, RT_PEER_INDEX pos, signed char **ppEdges)
{
    RT_RESULT r = 0;
    if (pos > nPeers) return 2;
    switch (nPeers) {
    case 0: r = 4; break;
    case 1: *ppEdges = D_196B70[pos]; break;
    case 2: *ppEdges = D_196B78[pos]; break;
    case 3: *ppEdges = D_196B80[pos]; break;
    case 4: *ppEdges = D_196B90[pos]; break;
    case 5: *ppEdges = D_196BA0[pos]; break;
    case 6: *ppEdges = D_196BB0[pos]; break;
    case 7: *ppEdges = D_196BC8[pos]; break;
    case 8: *ppEdges = D_196BE0[pos]; break;
    case 9: *ppEdges = D_196BF8[pos]; break;
    case 10: *ppEdges = D_196C18[pos]; break;
    case 11: *ppEdges = D_196C38[pos]; break;
    case 12: *ppEdges = D_196C60[pos]; break;
    case 13: *ppEdges = D_196C88[pos]; break;
    case 14: *ppEdges = D_196CB0[pos]; break;
    case 15: *ppEdges = D_196CE0[pos]; break;
    case 16: *ppEdges = D_196D10[pos]; break;
    case 17: *ppEdges = D_196D40[pos]; break;
    case 18: *ppEdges = D_196D78[pos]; break;
    case 19: *ppEdges = D_196DB0[pos]; break;
    case 20: *ppEdges = D_196DF0[pos]; break;
    case 21: *ppEdges = D_196E30[pos]; break;
    case 22: *ppEdges = D_196E70[pos]; break;
    case 23: *ppEdges = D_196EB8[pos]; break;
    case 24: *ppEdges = D_196F00[pos]; break;
    case 25: *ppEdges = D_196F48[pos]; break;
    case 26: *ppEdges = D_196F98[pos]; break;
    case 27: *ppEdges = D_196FE8[pos]; break;
    case 28: *ppEdges = D_197040[pos]; break;
    case 29: *ppEdges = D_197098[pos]; break;
    case 30: *ppEdges = D_1970F0[pos]; break;
    case 31: *ppEdges = D_197150[pos]; break;
    case 32: *ppEdges = D_1971B0[pos]; break;
    default:
        r = rt_p2p_generate_grid(p, nPeers);
        *ppEdges = (signed char *)p->grid + pos * 3;
        break;
    }
    return r;
}

RT_RESULT MEDIUS_P2P_SECTION(rt_p2p_update_grid) rt_p2p_update_grid(RT_P2P *p, RT_OVERLAY_INFO *ov, RT_PEER_INDEX myIndex)
{
    signed char *edges;
    RT_PEER_INDEX pos = 0xFFFE;
    RT_U4BYTE i;
    RT_U4BYTE j;
    signed char e;
    RT_RESULT result;

    edges = 0;
    for (i = 0, j = 0; i < p->MaxPeers; i++) {
        if (ov->pPeers[i] != 0) {
            if (myIndex == i) {
                pos = j;
                break;
            }
            j++;
        }
    }
    result = rt_p2p_get_peer_grid_edges(p, ov->nPeers, pos, &edges);
    if (result != 0) return result;
    for (j = 0; j < 3; j++) {
        if (edges[j] == -1) {
            ov->pNeighbors[j] = 0;
        } else {
            e = 0;
            for (i = 0; i < p->MaxPeers; i++) {
                if (ov->pPeers[i] != 0) {
                    if (e == edges[j]) {
                        ov->pNeighbors[j] = ov->pPeers[i];
                        break;
                    }
                    e++;
                }
            }
        }
    }
    return 0;
}

extern int rt_token_build_token_msg(unsigned char *p_buffer, unsigned int max_buffer_len, unsigned int *pMsgLen, unsigned char MsgType, unsigned short TokenID, unsigned int OwnerID);

RT_RESULT MEDIUS_P2P_SECTION(rt_p2p_send_token_msg) rt_p2p_send_token_msg(RT_P2P *p, int tokenID, unsigned int ownerID, int msgType, RT_PEER_INDEX peerIndex)
{
    RT_VEC vec;
    RT_U1BYTE buf[16];
    RT_U1BYTE *pMsg = buf;
    unsigned int len = 0;
    RT_RESULT r = 2;
    if (!p) return r;
    if (peerIndex >= p->MaxPeers) return 0xD4E6;
    if (peerIndex == p->MyPeerIndex) return 0xD4E6;
    r = rt_token_build_token_msg(pMsg + 2, 5, &len, msgType, tokenID, ownerID);
    if (r) return r;
    rt_msg_set_u2byte(pMsg, rt_p2p_pack_type(0xE, len + 2));
    vec.nCount = 0;
    vec.nTotal = 0;
    {
        RT_U4BYTE n = len;
        vec.e[vec.nCount].pData = pMsg;
        vec.e[vec.nCount].nLength = n + 2;
        vec.nTotal = vec.nTotal + n + 2;
        vec.nCount++;
    }
    return rt_p2p_isend(p, &p->PeerInfo[peerIndex], 0xF000, &vec);
}

extern int rt_token_build_token_list_msg(unsigned char *p_buffer, unsigned int max_buffer_len, unsigned int *pMsgLen, unsigned char MsgType, unsigned int TokenID, unsigned char Count, unsigned char *pList, unsigned short *pOwners, unsigned int nOwners);

RT_RESULT MEDIUS_P2P_SECTION(rt_p2p_send_token_list_msg) rt_p2p_send_token_list_msg(RT_P2P *p, unsigned int tokenID, unsigned char count, unsigned char *pList, int msgType, unsigned short *pOwners, unsigned int nOwners, RT_PEER_INDEX peerIndex)
{
    RT_VEC vec;
    RT_U1BYTE buf[0x200];
    RT_U1BYTE *pMsg = buf;
    unsigned int len = 0;
    RT_RESULT r = 2;
    if (!p) return r;
    if (peerIndex >= p->MaxPeers) return 0xD4E6;
    if (peerIndex == p->MyPeerIndex) return 0xD4E6;
    r = rt_token_build_token_list_msg(pMsg + 2, 0x1FE, &len, msgType, tokenID, count, pList, pOwners, nOwners);
    if (r) return r;
    rt_msg_set_u2byte(pMsg, rt_p2p_pack_type(0xE, len + 2));
    vec.nCount = 0;
    vec.nTotal = 0;
    {
        RT_U4BYTE n = len;
        vec.e[vec.nCount].pData = pMsg;
        vec.e[vec.nCount].nLength = n + 2;
        vec.nTotal = vec.nTotal + n + 2;
        vec.nCount++;
    }
    return rt_p2p_isend(p, &p->PeerInfo[peerIndex], 0xF000, &vec);
}

RT_RESULT MEDIUS_P2P_SECTION(rt_p2p_process_token_data) rt_p2p_process_token_data(RT_P2P *p, RT_PEER_INDEX peerIndex, RT_U1BYTE *pData, RT_U4BYTE size)
{
    RT_U1BYTE buf[0x80];
    RT_U2BYTE buf2[0x3F8];
    RT_U1BYTE typeByte;
    RT_U4BYTE type;
    RT_U2BYTE u2;
    RT_U1BYTE len;
    RT_U2BYTE flags;
    RT_U4BYTE a = 0;
    RT_U4BYTE b = 0xFFFF;
    RT_U4BYTE n = 0;
    RT_U4BYTE off;
    RT_P2P_TOKEN_CB9 cb9;
    RT_P2P_TOKEN_CB7 cb7;

    len = 0;
    flags = 0;
    rt_msg_get_ubyte(pData + 2, &typeByte);
    type = typeByte;
    switch (type) {
    case 7:
    case 8:
    case 9:
    case 10:
        rt_msg_get_u2byte(pData + 3, &u2);
        a = u2;
        if (type == 7) {
            rt_msg_get_u2byte(pData + 5, &u2);
            b = u2;
        }
        if (type == 8) {
            b = p->MyPeerIndex;
        }
        break;
    case 11:
    case 12:
    case 13:
    case 14:
        rt_msg_get_ubyte(pData + 3, &len);
        off = 4;
        if (len & 0x80) {
            rt_msg_get_u2byte(pData + 4, &flags);
            off = 6;
            len &= 0x7F;
        }
        memcpy(buf, pData + off, len);
        off += len;
        switch (type) {
        case 11:
            rt_msg_get_u2byte(pData + off, &u2);
            off += 2;
            if (off < size) {
                n = u2;
                memcpy(buf2, pData + off, n * 2);
            } else {
                n = 1;
                buf2[0] = u2;
            }
            break;
        case 12:
            n = 1;
            buf2[0] = p->MyPeerIndex;
            break;
        case 13:
        case 14:
            n = 1;
            buf2[0] = -1;
            break;
        }
        break;
    case 1:
    case 2:
    case 3:
        rt_msg_get_u2byte(pData + 3, &u2);
        a = u2;
        if (!rt_token_is_valid(a)) return 2;
        break;
    case 4:
    case 5:
    case 6:
        rt_msg_get_ubyte(pData + 3, &len);
        off = 4;
        if (len & 0x80) {
            rt_msg_get_u2byte(pData + 4, &flags);
            off = 6;
            len &= 0x7F;
        }
        memcpy(buf, pData + off, len);
        break;
    default:
        return 4;
    }
    if (p->MyPeerIndex != p->HostPeerIndex) {
        cb9 = *(RT_P2P_TOKEN_CB9 *)((char *)p + 0x208);
        if (cb9 != 0) {
            cb9(p->pUserData, b, a, buf, len, flags, buf2, n, type);
        }
    } else if (p->bCoordinated != 0) {
        cb7 = *(RT_P2P_TOKEN_CB7 *)((char *)p + 0x20C);
        if (cb7 != 0) {
            cb7(p->pUserData, a, buf, len, flags, type, peerIndex);
        }
    } else {
        cb9 = *(RT_P2P_TOKEN_CB9 *)((char *)p + 0x208);
        if (cb9 != 0) {
            cb9(p->pUserData, b, a, buf, len, flags, buf2, n, type);
        }
    }
    return 0;
}

extern int rt_token_build_token_msg(unsigned char *p_buffer, unsigned int max_buffer_len, unsigned int *pMsgLen, unsigned char MsgType, unsigned short TokenID, unsigned int OwnerID);
extern int rt_token_build_token_list_msg(unsigned char *p_buffer, unsigned int max_buffer_len, unsigned int *pMsgLen, unsigned char MsgType, unsigned int TokenID, unsigned char Count, unsigned char *pList, unsigned short *pOwners, unsigned int nOwners);

RT_RESULT MEDIUS_P2P_SECTION(FUN_01ebc970) FUN_01ebc970(RT_P2P *p, RT_U2BYTE ownerID, RT_U2BYTE tokenID, unsigned char *pList, int count, unsigned int listTokenID, int event)
{
    RT_VEC vec;
    RT_U1BYTE buf[0x87];
    RT_U1BYTE *pMsg = buf;
    RT_U4BYTE len = 0;
    RT_U2BYTE owner = ownerID;
    RT_RESULT result;
    int msgType;
    RT_U4BYTE i;
    RT_U4BYTE n;
    RT_P2P_PEER *peer;

    if (event == 1) {
        msgType = pList == 0 ? 7 : 11;
    } else {
        msgType = pList == 0 ? 9 : 13;
    }
    pMsg += 2;
    if (msgType == 7 || msgType == 9) {
        result = rt_token_build_token_msg(pMsg, 0x85, &len, msgType, tokenID, ownerID);
    } else {
        result = rt_token_build_token_list_msg(pMsg, 0x85, &len, msgType, listTokenID, count, pList, &owner, 1);
    }
    if (result) return result;
    rt_msg_set_u2byte(buf, rt_p2p_pack_type(0xE, len + 2));
    vec.nCount = 0;
    vec.nTotal = 0;
    {
        RT_U4BYTE m = len;
        vec.e[vec.nCount].pData = buf;
        vec.e[vec.nCount].nLength = m + 2;
        vec.nTotal = vec.nTotal + m + 2;
        vec.nCount++;
    }
    n = 0;
    peer = p->PeerInfo;
    for (i = 0; i < p->MaxPeers; i++, peer++) {
        if (peer->state == 3) {
            if (peer->pConnection != 0 && peer->bConn != 0) {
                p->pSendList[n++] = peer->pConnection;
            } else if (peer->pAltConnection != 0 && peer->bAltConn != 0) {
                p->pSendList[n++] = peer->pAltConnection;
            }
        }
    }
    if (n != 0) {
        result = rt_udp_send_list(p->channel, p->pSendList, n, 0xF000, &vec);
        if (result) return result;
    }
    return 0;
}

RT_RESULT MEDIUS_P2P_SECTION(rt_p2p_timebase_query) rt_p2p_timebase_query(RT_P2P *p)
{
    RT_VEC vec;
    RT_U1BYTE msg[6];
    RT_U4BYTE time[2];
    RT_U1BYTE *pMsg = msg;
    RT_U1BYTE *pBody;
    if (p->HostPeerIndex >= p->MaxPeers) {
        return 0xD4E6;
    }
    if (p->HostPeerIndex == p->MyPeerIndex) {
        return 0xD4E6;
    }
    if (p->MyPeerIndex == 0xFFFE) {
        return 0;
    }
    pBody = pMsg + 2;
    rt_timebase_get_localtime(time);
    rt_msg_set_u4byte(pBody, time[0]);
    rt_msg_set_u2byte(pMsg, rt_p2p_pack_type(0xF, 6));
    vec.nCount = 0;
    vec.nTotal = 0;
    vec.e[vec.nCount].pData = pMsg;
    vec.e[vec.nCount].nLength = 6;
    vec.nTotal += 6;
    vec.nCount++;
    return rt_p2p_isend(p, &p->PeerInfo[p->HostPeerIndex], 0xF000, &vec);
}

RT_RESULT MEDIUS_P2P_SECTION(rt_p2p_process_timebase_data) rt_p2p_process_timebase_data(RT_P2P *p, RT_PEER_INDEX peerIndex, RT_U1BYTE *pData, RT_U4BYTE size)
{
    RT_U1BYTE msg[12];
    RT_VEC vec;
    RT_U4BYTE time;
    RT_U4BYTE localTime;
    RT_U4BYTE sendTime;
    RT_U4BYTE diff;
    RT_U4BYTE hostTime;
    RT_U1BYTE *pOut;
    RT_RESULT result;

    if (p == 0) return 2;
    rt_msg_get_u4byte(pData + 2, &time);
    if (peerIndex == p->HostPeerIndex) {
        sendTime = time;
        rt_timebase_get_localtime(&localTime);
        diff = localTime - sendTime;
        rt_msg_get_u4byte(pData + 6, &time);
        hostTime = time;
        if (p->bTimebaseSynced == 0) {
            p->bTimebaseSynced = 1;
            rt_timebase_reset_globaltime(hostTime);
        } else {
            rt_timebase_update_globaltime(diff, hostTime);
        }
    } else {
        pOut = msg + 2;
        rt_msg_set_u4byte(pOut, time);
        pOut += 4;
        rt_timebase_get_globaltime(&time);
        rt_msg_set_u4byte(pOut, time);
        rt_msg_set_u2byte(msg, rt_p2p_pack_type(0xF, 0xA));
        vec.nCount = 0;
        vec.nTotal = 0;
        vec.e[vec.nCount].pData = msg;
        vec.e[vec.nCount].nLength = 0xA;
        vec.nTotal += 0xA;
        vec.nCount++;
        result = rt_p2p_isend(p, &p->PeerInfo[peerIndex], 0xF000, &vec);
        if (result) return result;
    }
    return 0;
}

typedef struct {
    RT_U1BYTE b[0x42];
} RT_P2P_KEY_MSG;

RT_RESULT MEDIUS_P2P_SECTION(rt_p2p_process_game_session_key) rt_p2p_process_game_session_key(RT_P2P *p, RT_PEER_INDEX peerIndex, RT_U1BYTE *pData, RT_U4BYTE size)
{
    RT_P2P_KEY_MSG key;

    if (gCryptInterfacePtr != 0) {
        __builtin_memcpy(&key, pData, sizeof(key));
        gCryptInterfacePtr->fn24(-1, 0, key.b + 2);
    }
    return 0;
}

RT_RESULT MEDIUS_P2P_SECTION(rt_p2p_get_latency_info) rt_p2p_get_latency_info(RT_P2P *ip2p, RT_PEER_INDEX peerIndex, void *pInfo)
{
    RT_RESULT result;
    if (ip2p == 0) {
        return 2;
    }
    if (ip2p->PeerInfo[peerIndex].pConnection != 0) {
        result = rt_udp_get_latency_info(ip2p->PeerInfo[peerIndex].pConnection, pInfo);
        if (result != 0) {
            return result;
        }
    } else if (ip2p->PeerInfo[peerIndex].pAltConnection != 0) {
        result = rt_udp_get_latency_info(ip2p->PeerInfo[peerIndex].pAltConnection, pInfo);
        if (result != 0) {
            return result;
        }
    }
    return 0;
}

RT_RESULT MEDIUS_P2P_SECTION(rt_p2p_set_host_invactivity_timeout_session) rt_p2p_set_host_invactivity_timeout_session(RT_P2P *p)
{
    int i = 0;
    RT_U4BYTE timeout;
    RT_P2P_PEER *peer;
    if (p->bEnabDisconnectFwd != 0) {
        rt_udp_get_inactivity_timeout(&timeout);
        peer = p->PeerInfo;
        timeout = timeout >> 2;
        for (; i < p->MaxPeers; i++, peer++) {
            if (peer->pConnection != 0) {
                rt_udp_set_connection_inactivity_timeout(peer->pConnection, timeout);
            } else if (peer->pAltConnection != 0) {
                rt_udp_set_connection_inactivity_timeout(peer->pAltConnection, timeout);
            }
        }
    }
    return 0;
}

RT_RESULT MEDIUS_P2P_SECTION(rt_p2p_set_host_inactivity_timeout_connection) rt_p2p_set_host_inactivity_timeout_connection(RT_P2P *ip2p, void *pConnection)
{
    RT_U4BYTE timeout;
    if (ip2p->bEnabDisconnectFwd != 0) {
        rt_udp_get_inactivity_timeout(&timeout);
        timeout = timeout >> 2;
        rt_udp_set_connection_inactivity_timeout(pConnection, timeout);
    }
    return 0;
}

RT_RESULT MEDIUS_P2P_SECTION(rt_p2p_set_peer_update_bit) rt_p2p_set_peer_update_bit(RT_P2P *p, RT_PEER_INDEX peerIndex, RT_PEER_INDEX bit)
{
    RT_P2P_PEER *peer;
    RT_U4BYTE *mask;
    RT_U4BYTE idx;
    RT_U4BYTE m;

    if (p == 0) return 2;
    if (peerIndex >= p->MaxPeers) return 2;
    if (bit >= p->MaxPeers) return 2;
    peer = &p->PeerInfo[peerIndex];
    mask = peer->pMask;
    idx = (bit >> 5) + 1;
    m = 1 << (bit & 31);
    if (!(m & mask[idx])) {
        mask[idx] |= m;
        mask[0]++;
    }
    return 0;
}

RT_RESULT MEDIUS_P2P_SECTION(rt_p2p_send_new_peer_info) rt_p2p_send_new_peer_info(RT_P2P *p, RT_PEER_INDEX peerIndex, RT_U4BYTE nWords)
{
    RT_P2P_PEER *peer = &p->PeerInfo[peerIndex];
    RT_P2P_NEW_PEER_MSG msg;
    RT_VEC vec;
    RT_U4BYTE i, bit;
    RT_U4BYTE foundWord = 0, foundBit = 0, found = 0;
    RT_RESULT r;
    unsigned int m;

    if (*(int *)peer->pMask != 0) {
    r = rt_p2p_fill_new_peer_struct(p, peerIndex, &msg);
    if (r) return r;
    vec.nCount = 0;
    vec.nTotal = 0;
    vec.e[vec.nCount].pData = &msg;
    vec.e[vec.nCount].nLength = 0x24;
    vec.nTotal += 0x24;
    vec.nCount++;
    for (i = 1; i < nWords; i++) {
        for (bit = 0; bit < 32; bit++) {
            m = 1 << bit;
            if (m & ((unsigned int *)peer->pMask)[i]) {
                RT_PEER_INDEX idx = (i - 1) * 32 + bit;
                if (idx == peerIndex) {
                    found = 1;
                    foundBit = bit;
                    foundWord = i;
                } else {
                    msg.pad20 = p->PeerInfo[idx].connId;
                    rt_p2p_isend(p, &p->PeerInfo[idx], 0xF000, &vec);
                    ((unsigned int *)peer->pMask)[i] &= ~m;
                    ((unsigned int *)peer->pMask)[0]--;
                }
            }
        }
    }
    if (found) {
        RT_PEER_INDEX fi = (foundWord - 1) * 32 + foundBit;
        m = 1u << foundBit;
        msg.pad20 = p->PeerInfo[fi].connId;
        rt_p2p_isend(p, &p->PeerInfo[fi], 0xF000, &vec);
        ((unsigned int *)peer->pMask)[foundWord] &= ~m;
        ((unsigned int *)peer->pMask)[0]--;
    }
    }
    return 0;
}

RT_RESULT MEDIUS_P2P_SECTION(rt_p2p_send_peer_updates) rt_p2p_send_peer_updates(RT_P2P *p)
{
    RT_U4BYTE i;
    RT_U4BYTE nWords;
    RT_RESULT result;
    RT_P2P_PEER *peer;

    if (p == 0) return 2;
    if (p->MyPeerIndex == 0xFFFE || p->MyPeerIndex != p->HostPeerIndex) return 0;
    nWords = (((RT_U4BYTE)p->MaxPeers + 31) >> 5) + 1;
    result = rt_p2p_send_new_peer_info(p, p->HostPeerIndex, nWords);
    if (result) return result;
    for (i = 0; i < p->MaxPeers; i++) {
        peer = &p->PeerInfo[i];
        if (peer->state != 0 && peer->state != 9) {
            result = rt_p2p_send_new_peer_info(p, i, nWords);
            if (result) return result;
        }
    }
    return 0;
}

void MEDIUS_P2P_SECTION(rt_p2p_reset_peer_info) rt_p2p_reset_peer_info(RT_P2P *p, RT_P2P_PEER *peer)
{
    if (peer != 0) {
        peer->state = 0;
        peer->pConnection = 0;
        peer->pAltConnection = 0;
        peer->bConn = 0;
        peer->bAltConn = 0;
        peer->BroadcastIndex = 0;
        peer->bSendBroadcasts = 0;
        peer->bConnectComplete = 0;
        peer->bCoordinateDone = 0;
        peer->s24 = 0;
        rt_comm_linkaddress_setnull(&peer->Address);
        peer->Port = 0;
        peer->connId = 0;
        memset(peer->a36, 0, 8);
        memset(peer->sendSeq, 0, 8);
        peer->bIgnore = 0;
        memset(peer->pMask, 0, ((RT_U4BYTE)(p->MaxPeers + 31) >> 5) * 4 + 4);
    }
}

RT_RESULT MEDIUS_P2P_SECTION(rt_p2p_process_peer_host_query) rt_p2p_process_peer_host_query(RT_P2P *p, RT_PEER_INDEX peerIndex, RT_U1BYTE *pData, RT_U4BYTE size)
{
    RT_P2P3_MSG6U msg;
    RT_VEC vec;
    RT_RESULT result;

    msg.s = *(RT_P2P3_MSG6 *)pData;
    if (p->MyPeerIndex != 0xFFFE) {
        if (p->MyPeerIndex == p->HostPeerIndex) {
            if (msg.h[1] >= p->MaxPeers) return 0xD4E6;
            if (p->PeerInfo[msg.h[1]].state == 0) {
                msg.s.b[4] = 1;
            } else {
                msg.s.b[4] = 0;
            }
            vec.nCount = 0;
            vec.nTotal = 0;
            vec.e[vec.nCount].pData = &msg;
            vec.e[vec.nCount].nLength = 6;
            vec.nTotal += 6;
            vec.nCount++;
            result = rt_p2p_isend(p, &p->PeerInfo[peerIndex], 0xF000, &vec);
            if (result) return result;
        } else if (p->MyPeerIndex != 0xFFFE) {
            if (*(RT_U1BYTE *)&msg.s.b[4] != 0) {
                rt_p2p_reset_peer_info(p, &p->PeerInfo[msg.h[1]]);
                return 0;
            }
            rt_p2p_disconnect(p);
            if (p->pErrorCallback != 0) {
                p->pErrorCallback(0xFFFE, 0, 0xD4E5, p->pUserData);
            }
            return 0xD4E5;
        }
    }
    return 0;
}

typedef struct {
    RT_U2BYTE type;
    RT_PEER_INDEX peerIndex;
    RT_U1BYTE b4;
    RT_U1BYTE b5;
} RT_P2P_CONN_MSG;
RT_RESULT MEDIUS_P2P_SECTION(rt_p2p_complete_connection) rt_p2p_complete_connection(RT_P2P *p)
{
    RT_P2P_CONN_MSG msg;
    RT_VEC vec;
    RT_P2P_MSG2 msg2;
    int myState;
    RT_U4BYTE nConn = 0;
    RT_U4BYTE rank = 1;
    register RT_P2P_PEER *peers __asm__("$18"); // fake match: register pinning
    register RT_P2P_PEER *peer __asm__("$17"); // fake match: register pinning
    RT_PEER_INDEX my = 0xFFFE;
    RT_PEER_INDEX i;
    RT_U4BYTE nSent = 0;
    RT_U4BYTE nPending = 0;
    RT_U2BYTE myConn;
    RT_RESULT r;

    if (p->MyPeerIndex == my) return 0;
    my = p->MyPeerIndex;
    peers = p->PeerInfo;
    myState = peers[my].state;
    myConn = peers[my].connId;
    for (i = 0; i < p->MaxPeers; i++) {
        switch (peers[i].state) {
        case 0:
            break;
        case 1:
        case 2:
            nPending++;
            break;
        case 3:
        case 4:
            nConn++;
            if (peers[i].connId < myConn) rank++;
            break;
        case 5:
            msg.type = rt_p2p_pack_type(0x12, 6);
            msg.peerIndex = i;
            msg.b4 = 0;
            vec.nCount = 0;
            vec.nTotal = 0;
            vec.e[vec.nCount].pData = &msg;
            vec.e[vec.nCount].nLength = 6;
            vec.nTotal += 6;
            vec.nCount++;
            r = rt_p2p_isend(p, &peers[p->HostPeerIndex], 0xF000, &vec);
            if (r) return r;
            nSent++;
            peers = p->PeerInfo;
            peers[i].state = 6;
            break;
        case 6:
            nSent++;
            break;
        case 9:
            break;
        }
    }
    if (myState == 7 && nPending == 0 && nConn != 0 && nSent == 0) {
    peers[my].state = 8;
    if (p->pErrorCallback == 0) return 3;
    p->pErrorCallback(my, rank, 0, p->pUserData);
    peer = p->PeerInfo;
    for (i = 0; i < p->MaxPeers; i++, peer++) {
        if ((unsigned int)(peer->state - 3) < 2) {
            if (peer->bConnectComplete) {
                peer->bConnectComplete = 0;
                p->pConnectCallback(i, 0, p->pUserData);
            } else if (peer->connId < myConn) {
                msg2.type = rt_p2p_pack_type(1, 2);
                vec.nCount = 0;
                vec.nTotal = 0;
                vec.e[vec.nCount].pData = &msg2;
                vec.e[vec.nCount].nLength = 2;
                vec.nTotal += 2;
                vec.nCount++;
                r = rt_p2p_isend(p, peer, 0xF000, &vec);
                if (r) return r;
                p->nConnected++;
            }
        }
    }
    if (p->OverlayInfo && p->nCurrentOverlay != 0xFF) {
        rt_p2p_join_overlay(p, p->nCurrentOverlay);
        p->nCurrentOverlay = 0xFF;
    }
    }
    return 0;
}
