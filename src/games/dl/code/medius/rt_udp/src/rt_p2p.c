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
    /* 0x3e */ char a3E[8];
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
    /* 0x1c0 */ char pad1c0[0x1C4 - 0x1C0];
    /* 0x1c4 */ RT_U4BYTE bCoordinated;
    /* 0x1c8 */ RT_U4BYTE m1C8;
    /* 0x1cc */ RT_U2BYTE nVirtualPort;
    /* 0x1ce */ char pad1ce[0x1D0 - 0x1CE];
    /* 0x1d0 */ RT_U4BYTE nSendBufSize;
    /* 0x1d4 */ RT_U4BYTE nRecvBufSize;
    /* 0x1d8 */ RT_U4BYTE nOverlays;
    /* 0x1dc */ RT_U4BYTE DefaultOverlayType;
    /* 0x1e0 */ RT_U2BYTE nSessionConnId;
    /* 0x1e2 */ char pad1e2[2];
    /* 0x1e4 */ RT_U4BYTE bEnabDisconnectFwd;
    /* 0x1e8 */ RT_U4BYTE bTimebaseSynced;
    /* 0x1ec */ char pad1ec[0x1F0 - 0x1EC];
    /* 0x1f0 */ RT_P2P_CB4 pErrorCallback;
    /* 0x1f4 */ char pad1f4[0x1FC - 0x1F4];
    /* 0x1fc */ RT_P2P_CB pConnectCallback;
    /* 0x200 */ void (*pMsgCallback)(RT_PEER_INDEX, RT_U1BYTE *, int, void *, void *);
    /* 0x204 */ RT_P2P_CB pBroadcastCallback;
    /* 0x208 */ char pad208[0x214 - 0x208];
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
    char pad28[0x54 - 0x28];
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
void rt_p2p_reset_peer_info(RT_P2P *p, RT_P2P_PEER *peer);
void rt_p2p_get_my_peer_status(RT_P2P *p, int *status, RT_PEER_INDEX *idx);
RT_U2BYTE rt_p2p_pack_type(int type, RT_U2BYTE size);
extern RT_RESULT rt_p2p_isend_list(RT_P2P *p, RT_P2P_PEER **list, int n, int flags, RT_VEC *vec);
extern RT_RESULT rt_p2p_complete_connection(RT_P2P *p);
RT_RESULT rt_p2p_send_local_broadcast_tests(RT_P2P *p);
RT_RESULT rt_p2p_timeout_backlog_connection(RT_P2P *p);
RT_RESULT rt_p2p_send_peer_updates(RT_P2P *p);
RT_RESULT rt_p2p_timebase_query(RT_P2P *p);
extern RT_RESULT rt_timebase_is_query_ready(int *pReady);
extern RT_RESULT rt_udp_get_inactivity_timeout(RT_U4BYTE *pTimeout);
extern RT_RESULT rt_udp_set_connection_inactivity_timeout(void *pConnection, RT_U4BYTE timeout);
extern RT_RESULT rt_p2p_update_grid(RT_P2P *p, RT_OVERLAY_INFO *ov);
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
extern void rt_timebase_update_globaltime(RT_U4BYTE diff);
extern RT_RESULT rt_timebase_get_globaltime(RT_U4BYTE *pTime);
void rt_p2p_disconnect(RT_P2P *p);
extern RT_RESULT rt_memory_free(void *p);
extern void rt_udp_mgr_release_channel_ref(RT_U2BYTE port);
extern RT_RESULT rt_p2p_get_peer_grid_edges(RT_P2P *p, RT_U4BYTE nPeers, RT_PEER_INDEX pos, signed char **ppEdges);
extern void rt_p2p_create();
RT_RESULT rt_p2p_get_current_address_type(RT_P2P *ip2p, RT_PEER_INDEX peerIndex, int *pType);
RT_RESULT rt_p2p_get_my_address(RT_P2P *ip2p, RT_U4BYTE type, RT_LINKADDRESS *pIP, RT_U4BYTE *pPort);
RT_RESULT rt_p2p_get_my_peer_index(RT_P2P *ip2p, RT_PEER_INDEX *pMyIndex);
RT_RESULT rt_p2p_get_host_index(RT_P2P *ip2p, RT_PEER_INDEX *pPeerIndex);
RT_RESULT rt_p2p_get_virtual_port(RT_P2P *ip2p, RT_U2BYTE *pnVirtualPort);
RT_RESULT rt_p2p_get_buffer_stats(RT_P2P *p, RT_U4BYTE *pSendUsed, RT_U4BYTE *pRecvUsed, RT_U4BYTE *pSendPct, RT_U4BYTE *pRecvPct);
RT_RESULT rt_p2p_get_peer_buffer_stats(RT_P2P *p, RT_PEER_INDEX peerIndex, RT_U4BYTE *pSendUsed, RT_U4BYTE *pSendSize, RT_U4BYTE *pRecvUsed, RT_U4BYTE *pRecvSize);
RT_RESULT rt_p2p_set_send_aggregation(RT_P2P *ip2p, RT_U4BYTE AggregateMsecs);
RT_RESULT rt_p2p_host(RT_P2P *p, short *pPeerIndex);
extern void rt_p2p_incoming_peer();
extern void rt_p2p_connect();
RT_RESULT rt_p2p_tick(RT_P2P *ip2p);
RT_RESULT rt_p2p_update(RT_P2P *p);
extern void rt_p2p_send();
extern void rt_p2p_send_list();
RT_RESULT rt_p2p_receive_broadcasts(RT_P2P *p, RT_U4BYTE flag);
RT_RESULT rt_p2p_send_to(RT_P2P *ip2p, RT_LINKADDRESS IPAddress, RT_U4BYTE Port, void *pVector);
RT_RESULT rt_p2p_get_max_peers(RT_P2P *ip2p, RT_U4BYTE *pMaxPeers);
RT_RESULT rt_p2p_set_max_peers(RT_P2P *ip2p, RT_U4BYTE nMaxPeers);
RT_RESULT rt_p2p_set_overlay_type(RT_P2P *p, RT_U1BYTE overlayIndex, RT_U4BYTE type);
RT_RESULT rt_p2p_join_overlay(RT_P2P *p, RT_U1BYTE overlayIndex);
RT_RESULT rt_p2p_get_overlay_peer_count(RT_P2P *ip2p, RT_U1BYTE overlayIndex, RT_U4BYTE *pCount);
RT_RESULT rt_p2p_is_peer_in_overlay(RT_P2P *ip2p, RT_U1BYTE overlayIndex, RT_PEER_INDEX peerIndex, RT_U4BYTE *pResult);
extern void rt_p2p_send_overlay();
extern void rt_p2p_send_token_msg();
extern void rt_p2p_send_token_list_msg();
RT_RESULT rt_p2p_get_latency_info(RT_P2P *ip2p, RT_PEER_INDEX peerIndex, void *pInfo);
extern char mediusCommInetBuffer[];
extern RT_P2P_INTERFACE *gP2PInterfacePtr;
extern void FUN_01ebc970();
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

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/rt_udp/src/rt_p2p", rt_p2p_create);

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

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/rt_udp/src/rt_p2p", rt_p2p_get_peer_address);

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

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/rt_udp/src/rt_p2p", rt_p2p_incoming_peer);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/rt_udp/src/rt_p2p", rt_p2p_connect);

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

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/rt_udp/src/rt_p2p", rt_p2p_send);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/rt_udp/src/rt_p2p", rt_p2p_send_list);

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

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/rt_udp/src/rt_p2p", rt_p2p_quit_overlay);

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

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/rt_udp/src/rt_p2p", rt_p2p_send_overlay);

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

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/rt_udp/src/rt_p2p", rt_p2p_send_peer_info);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/rt_udp/src/rt_p2p", rt_p2p_handle_connect_event);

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

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/rt_udp/src/rt_p2p", rt_p2p_process_internal_message);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/rt_udp/src/rt_p2p", rt_p2p_process_new_peer);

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

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/rt_udp/src/rt_p2p", rt_p2p_process_join_overlay);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/rt_udp/src/rt_p2p", rt_p2p_process_join_response);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/rt_udp/src/rt_p2p", rt_p2p_process_quit_overlay);

RT_RESULT MEDIUS_P2P_SECTION(rt_p2p_process_ignore_update) rt_p2p_process_ignore_update(RT_P2P *p, RT_PEER_INDEX peerIndex, RT_U1BYTE *pData, RT_U4BYTE size)
{
    RT_P2P_IGNORE_MSG msg;
    msg.raw = *(RT_P2P_MSG12 *)pData;
    if (p->OverlayInfo != 0) {
        p->OverlayInfo[msg.s.overlayIndex].pPeers[msg.s.peerIndex]->bIgnore = msg.s.bIgnore;
    }
    return 0;
}

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/rt_udp/src/rt_p2p", rt_p2p_process_grid_data);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/rt_udp/src/rt_p2p", rt_p2p_complete_connection);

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

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/rt_udp/src/rt_p2p", rt_p2p_isend_list);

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

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/rt_udp/src/rt_p2p", rt_p2p_generic_disconnect);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/rt_udp/src/rt_p2p", rt_p2p_determine_new_host);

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

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/rt_udp/src/rt_p2p", rt_p2p_generate_grid_fill_empties);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/rt_udp/src/rt_p2p", rt_p2p_generate_grid_add_peer);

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

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/rt_udp/src/rt_p2p", rt_p2p_get_peer_grid_edges);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/rt_udp/src/rt_p2p", rt_p2p_update_grid);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/rt_udp/src/rt_p2p", rt_p2p_send_token_msg);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/rt_udp/src/rt_p2p", rt_p2p_send_token_list_msg);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/rt_udp/src/rt_p2p", rt_p2p_process_token_data);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/rt_udp/src/rt_p2p", FUN_01ebc970);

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

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/rt_udp/src/rt_p2p", rt_p2p_process_timebase_data);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/rt_udp/src/rt_p2p", rt_p2p_process_game_session_key);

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

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/rt_udp/src/rt_p2p", rt_p2p_send_new_peer_info);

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
        memset(peer->a3E, 0, 8);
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
