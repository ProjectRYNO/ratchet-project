#include "common.h"

#define MEDIUS_DMELOCAL_SECTION(name) __attribute__((section(".medius_dmelocal_" #name)))

// Retained assembly and compiled functions keep their original retail slots.
#if !defined(M2CTX) && !defined(PERMUTER) && !defined(ALLOW_NONMATCHING)
#undef INCLUDE_ASM
#define INCLUDE_ASM(FOLDER, NAME) \
    __asm__(".section .medius_dmelocal_" #NAME ",\"ax\",@progbits\n" \
            ".set noat\n.set noreorder\n" \
            ".include \"" FOLDER "/" #NAME ".s\"\n" \
            ".set reorder\n.set at\n.text\n")
#endif

typedef struct {
    unsigned int Addr[2];
} RT_LINKADDRESS;

typedef enum {
    NetErrorNone = 0,
    NetErrorBadPointer = 10,
    NetErrorTimedOut = 14,
    NetErrorMemory = 22,
    NetErrorInvalidArg = 23,
    NetErrorUDPError = 37
} NetErrorCode;

typedef enum {
    ConnectStatusClosed = 0,
    ConnectStatusDisconnected = 0,
    ConnectStatusOpen = 1,
    ConnectStatusPending = 2,
    ConnectStatusFailed = 3,
    ConnectStatusNeedDisconnect = 4,
    ConnectStatusDisconnecting = 5,
    ExtraConnectStaus = 0xFFFFFF
} NetConnectStatus;

typedef enum {
    NetConnectionNone = 0,
    NetConnectionTypeClientServerTCP = 1,
    NetConnectionTypePeerToPeerUDP = 2,
    NetConnectionTypeClientServerTCPAuxUDP = 3,
    NetConnectionTypeClientListenerTCP = 4,
    ExtraNetConnectionType = 0xFFFFFF
} NetConnectionType;

typedef enum {
    NetAddressNone = 0,
    NetAddressTypeExternal = 1,
    NetAddressTypeInternal = 2,
    NetAddressTypeNATService = 3,
    NetAddressTypeBinaryExternal = 4,
    NetAddressTypeBinaryInternal = 5,
    NetAddressTypeBinaryExternalVport = 6,
    NetAddressTypeBinaryInternalVport = 7,
    NetAddressTypeBinaryNATServices = 8,
    ExtraNetAddressType = -1
} NetAddressType;

enum { RT_P2P_PEER_TIMEOUT = 54505 };


typedef struct {
    /* 0x00 */ unsigned int SoftwareID;
    /* 0x04 */ RT_LINKADDRESS HostIP;
    /* 0x0C */ unsigned int HostPort;
    /* 0x10 */ int Time;
    /* 0x14 */ void *f14;
    /* 0x18 */ RT_LINKADDRESS CurrentUDPSource;
    /* 0x20 */ unsigned int CurrentUDPSourcePort;
    /* 0x24 */ int bInitialized;
    /* 0x28 */ char Mutex[4];
} DmeGlobals;

typedef struct NetTypeClientInfo NetTypeClientInfo;

typedef struct { // 0x8
    /* 0x0 */ unsigned int Secs;
    /* 0x4 */ unsigned int USecs;
} RT_TIME_STAMP;

typedef struct { // 0xc
    /* 0x0 */ void *pfTokenOwnershipNotifyCallback;
    /* 0x4 */ void *pTokenOwnershipNotifyCallbackData;
    /* 0x8 */ int bUseToken;
} NetTokenParams;

typedef struct NetTypeConnectCallbackData NetTypeConnectCallbackData;
typedef void (*NetTypeConnectCallback)(NetTypeConnectCallbackData *pData);
typedef void (*NetTypeClientConnectCallback)();
typedef void (*NetTypeSystemStatusCallback)();

typedef struct { // 0x4ac
    /* 0x000 */ NetTypeClientInfo *ppClientInfo[256];
    /* 0x400 */ NetTypeClientInfo *pMyClientInfo;
    /* 0x404 */ int MyClientIndex;
    /* 0x408 */ int SessionMasterClientIndex;
    /* 0x40c */ void *pLocalTokenSystem;
    /* 0x410 */ RT_LINKADDRESS ServerIP;
    /* 0x418 */ unsigned char ServerVersion[16];
    /* 0x428 */ NetTypeConnectCallback NetLocalConnectCallback;
    /* 0x42c */ void *NetLocalConnectCallbackData;
    /* 0x430 */ NetTypeConnectCallback NetLocalDisconnectCallback;
    /* 0x434 */ void *NetLocalDisconnectCallbackData;
    /* 0x438 */ NetTypeClientConnectCallback NetRemoteClientConnectCallback;
    /* 0x43c */ void *NetRemoteClientConnectCallbackData;
    /* 0x440 */ NetTypeClientConnectCallback NetRemoteClientDisconnectCallback;
    /* 0x444 */ void *NetRemoteClientDisconnectCallbackData;
    /* 0x448 */ NetTypeSystemStatusCallback NetSystemStatusCallback;
    /* 0x44c */ void *NetSystemStatusCallbackData;
    /* 0x450 */ int SystemStatus;
    /* 0x454 */ NetConnectStatus ConnectStatus;
    /* 0x458 */ int WorldID;
    /* 0x45c */ unsigned int WaitingForInfoCount;
    /* 0x460 */ int MaxClients;
    /* 0x464 */ int UserSpecified;
    /* 0x468 */ NetConnectionType ConnectionType;
    /* 0x46c */ unsigned int nDmeConnectionID;
    /* 0x470 */ void *nMsgConnectionID;
    /* 0x474 */ void *pP2P;
    /* 0x478 */ void *pfOwnershipUpdateCallback;
    /* 0x47c */ void *pOwnershipUpdateCallbackData;
    /* 0x480 */ void *pfOwnershipRequestCallback;
    /* 0x484 */ void *pOwnershipRequestCallbackData;
    /* 0x488 */ void *pStreamMediaInfo;
    /* 0x48c */ unsigned char bWaitP2PDisconnect;
    /* 0x490 */ RT_TIME_STAMP P2PDisconnectTS;
    /* 0x498 */ NetTokenParams TokenParams;
    /* 0x4a4 */ int bUseTimeBase;
    /* 0x4a8 */ int bTokenSystemStarted;
} NetTypeConnectionInfo;

typedef struct {
    /* 0x000 */ char pad000[0x8];
    /* 0x008 */ void (*pf08)(NetTypeConnectionInfo *pConnInfo, int ClientIndex);
    /* 0x00C */ char pad00C[0xC];
    /* 0x018 */ int (*pf18)();
    /* 0x01C */ void (*pf1C)(NetTypeConnectionInfo *pConnInfo);
    /* 0x020 */ char pad020[0x10];
    /* 0x030 */ void (*pf30)(int *pSessionMasterClientIndex, NetTypeConnectionInfo *pConnInfo);
    /* 0x034 */ char pad034[0x24];
    /* 0x058 */ void (*pf58)();
    /* 0x05C */ char pad05C[4];
    /* 0x060 */ void (*pf60)();
    /* 0x064 */ char pad064[0x30];
    /* 0x094 */ void (*pf94)(NetTypeConnectionInfo *pConnInfo, int a, int b, int c);
    /* 0x098 */ void (*pf98)();
    /* 0x09C */ void (*pf9C)();
    /* 0x0A0 */ int (*pfA0)();
    /* 0x0A4 */ void (*pfA4)();
    /* 0x0A8 */ char pad0A8[0x38];
    /* 0x0E0 */ void (*pfBroadcastUpdate)();
    /* 0x0E4 */ char pad0E4[0x10];
    /* 0x0F4 */ void (*pfF4)();
    /* 0x0F8 */ char pad0F8[0x2C];
    /* 0x124 */ int bBroadcastUpdateEnabled;
    /* 0x128 */ char pad128[8];
    /* 0x130 */ void *pF130;
    /* 0x134 */ char pad134[4];
    /* 0x138 */ NetTypeConnectionInfo *pConnInfo;
} medius_ObjectInterface;

typedef void (*NetTypePeerToPeerHostChangeCallback)(void *pData);

typedef struct { // 0x2c
    /* 0x00 */ int TargetClient;
    /* 0x04 */ char pad04[0x24];
    /* 0x28 */ int max_id;
} NetSendMessageTarget;
typedef struct {
    /* 0x00 */ NetTypeConnectionInfo *ConnectionHandle;
    /* 0x04 */ unsigned char TransportFlags;
    /* 0x08 */ int MessageType;
    /* 0x0C */ NetSendMessageTarget Target;
    /* 0x38 */ int MessageLength;
    /* 0x3C */ unsigned char *MessageData;
} NetSendMessageInParams;
typedef struct {
    /* 0x00 */ NetErrorCode ErrorCode;
    /* 0x04 */ NetSendMessageTarget Target;
} NetSendMessageOutParams;
typedef struct {
    /* 0x0 */ signed char TransportFlags;
    /* 0x4 */ NetTypeConnectionInfo *pConnInfo;
    /* 0x8 */ NetSendMessageOutParams *pOutParams;
} NetFragSendData;
typedef struct { // 0x20
    /* 0x00 */ unsigned char State;
    /* 0x04 */ RT_LINKADDRESS IP;
    /* 0x0C */ int Arg;
    /* 0x10 */ RT_TIME_STAMP TS;
    /* 0x18 */ int Latency;
    /* 0x1C */ void (*pfCallback)(int Status, char *IpAddress, int Latency);
} NetTypePingIP;
typedef struct { void *p; int len; } NetSendEntry;
typedef struct { NetSendEntry e[8]; int total; int count; } NetSendList;
typedef struct {
    /* 0x00 */ char pad00[0xC];
    /* 0x0C */ unsigned char f0C;
    /* 0x0D */ char pad0D[3];
    /* 0x10 */ unsigned char f10;
    /* 0x11 */ char pad11[3];
    /* 0x14 */ unsigned char f14;
    /* 0x15 */ char pad15[7];
    /* 0x1C */ int f1C;
} ClientInfoStatus;
typedef struct {
    /* 0x0 */ unsigned char a;
    /* 0x1 */ unsigned char ClientIndex;
    /* 0x2 */ unsigned char b;
    /* 0x3 */ unsigned char c;
    /* 0x4 */ unsigned char buf[4];
    /* 0x8 */ int d;
    /* 0xC */ int UserSpecified;
} ClientStatusMsg;
typedef struct { int Handle; NetErrorCode ErrorCode; } NetConnectOutParams;
typedef struct {
    /* 0x00 */ unsigned int Port;
    /* 0x04 */ int f04;
    /* 0x08 */ int f08;
    /* 0x0C */ int f0C;
    /* 0x10 */ int f10;
    /* 0x14 */ int f14;
    /* 0x18 */ unsigned int f18;
    /* 0x1C */ unsigned int f1C;
    /* 0x20 */ unsigned int f20;
    /* 0x24 */ int f24;
    /* 0x28 */ void *pBuffer;
    /* 0x2C */ void *pfUnconnectedData;
    /* 0x30 */ void *pfEvent;
    /* 0x34 */ void *pfData;
    /* 0x38 */ int f38;
} UdpEnableParams;
extern DmeGlobals *gDmeGlobals;
extern medius_ObjectInterface *gObjectInterfacePtr;
extern NetTypePeerToPeerHostChangeCallback gpfHostChangeCallback;
extern void *gpHostChangeCallbackData;
/* 0x00167F54: heartbeat interval in milliseconds */
extern unsigned int mediusHeartbeatInterval;
/* 0x001AFD28: local NAT service address */
extern char mediusNatServiceAddr[];
/* 0x001AF918: connection info table indexed by connection ID */
extern NetTypeConnectionInfo *mediusConnInfoTable[4];
/* 0x001AFD80: accumulated NetUpdate connection errors */
extern char mediusNetUpdateErrors[];

void rt_memory_free(void **BlockPtr);
int rt_mutex_unlock(void *mutex, unsigned int *p);
int rt_time_get_local(unsigned int *t);
void *memcpy(void *, const void *, unsigned int);
int rt_comm_linkaddress_toint(void *dst, char *src);
void DmeFree(void **BlockPtr);
NetTypeClientInfo *NetGetClientInfo(NetTypeConnectionInfo *pConnInfo, int ClientIndex);
void *DMEmalloc(unsigned int size);
typedef void (*medius_UdpCb)();
typedef struct {
    /* 0x00 */ char pad00[0x3C];
    /* 0x3C */ medius_UdpCb pfData;
    /* 0x40 */ char pad40[0xC];
    /* 0x4C */ int (*pfSendTo)(void *Time, RT_LINKADDRESS Addr, unsigned int Port, NetSendList *pList);
    /* 0x50 */ char pad50[0xC];
    /* 0x5C */ medius_UdpCb pfConnect;
    /* 0x60 */ int (*pf60)(void *);
    /* 0x64 */ int (*pf64)(void *);
    /* 0x68 */ int (*pf68)(void *);
    /* 0x6C */ int (*pfEnable)(UdpEnableParams *pParams, void **pOut);
    /* 0x70 */ int (*pfDisable)(void);
    /* 0x74 */ char pad74[0x10];
    /* 0x84 */ unsigned int Port;
} medius_UDPInterface;
extern medius_UDPInterface *gUDPInterfacePtr;
typedef struct {
    void *pfMallocCallback;
    void *pfReallocCallback;
    void *pfFreeCallback;
} NetMemoryCallbackParams;
typedef struct {
    void *pUserData;
    unsigned char severity;
    int encoding_type;
    int language_type;
    unsigned char bEndOfMessage;
    unsigned short msg_len;
    unsigned char *p_msg;
    void *pUserCallbackData;
} medius_SystemMessage;
typedef struct {
    /* 0x00 */ int bDefaultSet;
    /* 0x04 */ char pad04[0x1C];
} NetResolveAddrInParams;
extern void (*gpfSystemMessageCallback)(medius_SystemMessage *);
extern void *gpSystemMessageCallbackData;
extern int gbTimebaseEnabled;
/* 0x001AF928: per-client ping info pointers */
extern void *mediusClientPingInfo[256];
/* 0x001B1E28: last parse result per DME connection */
extern int mediusParseResult[];
int rt_memory_allocate_init_zero(void **p, unsigned long size);
int printf(const char *, ...);
int rt_mutex_lock(void *mutex, unsigned int *p);
void *memset(void *, int, unsigned int);
typedef struct { // 0x8c
    /* 0x00 */ int (*rt_p2p_create)();
    /* 0x04 */ void (*rt_p2p_destroy)(void *pP2P);
    /* 0x08 */ int (*rt_p2p_get_current_address_type)(void *pP2P, unsigned short PeerIndex, int *pClientIndex);
    /* 0x0c */ int (*rt_p2p_get_peer_address)(void *pP2P, unsigned short PeerIndex, int ClientIndex, RT_LINKADDRESS *pAddr, unsigned int *pPort);
    /* 0x10 */ int (*rt_p2p_get_my_address)();
    /* 0x14 */ int (*rt_p2p_get_my_peer_index)();
    /* 0x18 */ int (*rt_p2p_get_host_index)();
    /* 0x1c */ int (*rt_p2p_get_virtual_port)(void *pP2P, unsigned short *pVirtualPort);
    /* 0x20 */ int (*rt_p2p_get_buffer_stats)();
    /* 0x24 */ int (*rt_p2p_get_peer_buffer_stats)();
    /* 0x28 */ int (*rt_p2p_set_send_aggregation)(void *pP2P, unsigned int Interval);
    /* 0x2c */ int (*rt_p2p_host)();
    /* 0x30 */ int (*rt_p2p_incoming_peer)();
    /* 0x34 */ int (*rt_p2p_connect)();
    /* 0x38 */ void (*rt_p2p_disconnect)(void *pP2P);
    /* 0x3c */ int (*rt_p2p_tick)();
    /* 0x40 */ int (*rt_p2p_update)();
    /* 0x44 */ int (*rt_p2p_send)();
    /* 0x48 */ int (*rt_p2p_send_list)();
    /* 0x4c */ int (*rt_p2p_receive_broadcasts)(void *pP2P);
    /* 0x50 */ int (*rt_p2p_send_to)();
    /* 0x54 */ int (*rt_p2p_get_max_peers)();
    /* 0x58 */ int (*rt_p2p_set_max_peers)();
    /* 0x5c */ int (*rt_p2p_set_overlay_type)();
    /* 0x60 */ int (*rt_p2p_join_overlay)();
    /* 0x64 */ int (*rt_p2p_quit_overlay)();
    /* 0x68 */ int (*rt_p2p_quit_all_overlays)();
    /* 0x6c */ int (*rt_p2p_ignore_peer_in_overlay)();
    /* 0x70 */ int (*rt_p2p_get_overlay_peer_count)();
    /* 0x74 */ int (*rt_p2p_is_peer_in_overlay)();
    /* 0x78 */ int (*rt_p2p_send_overlay)();
    /* 0x7c */ int (*rt_p2p_send_token_msg)();
    /* 0x80 */ int (*rt_p2p_send_token_list_msg)();
    /* 0x84 */ int (*rt_p2p_token_event_notify)();
    /* 0x88 */ int (*rt_p2p_get_latency_info)();
} P2P_INTERFACE;

extern P2P_INTERFACE *gP2PInterfacePtr;
extern char *gMsgClientInterfacePtr;
NetErrorCode NetMapRtError(int RtError);
NetErrorCode NetSetDefaultStreamMediaParams(void *pParams);
void NetDestroyClientInfo(NetTypeConnectionInfo *pConnInfo, int ClientIndex);

typedef struct { // 0x1a0
    /* 0x000 */ unsigned int PingHistory[100];
    /* 0x190 */ unsigned int PopulatedHistorySamples;
    /* 0x194 */ unsigned int PingHistoryIndex;
    /* 0x198 */ unsigned int TimeStamp[2];
} NetTypeClientPingInfo;

NetTypeClientPingInfo *NetGetClientPingInfo(int ClientIndex);

typedef struct { // 0xc0
    /* 0x00 */ int bDefaultSet;
    /* 0x04 */ void *pfLocalConnectCallback;
    /* 0x08 */ void *pLocalConnectCallbackData;
    /* 0x0c */ void *pfLocalDisconnectCallback;
    /* 0x10 */ void *pLocalDisconnectCallbackData;
    /* 0x14 */ void *pfRemoteClientConnectCallback;
    /* 0x18 */ void *pRemoteClientConnectCallbackData;
    /* 0x1c */ void *pfRemoteClientDisconnectCallback;
    /* 0x20 */ void *pRemoteClientDisconnectCallbackData;
    /* 0x24 */ void *pfSystemStatusCallback;
    /* 0x28 */ void *pSystemStatusCallbackData;
    /* 0x2c */ unsigned int MaxClients;
    /* 0x30 */ char StreamMediaParams[0x70];
    /* 0xa0 */ int UserSpecified;
    /* 0xa4 */ int bEnabDisconnectFwd;
    /* 0xa8 */ NetTokenParams TokenParams;
    /* 0xb4 */ int bUseTimeBase;
    /* 0xb8 */ unsigned int SendBufferSize;
    /* 0xbc */ unsigned int RecvBufferSize;
} NetHostPeerToPeerInParams;
struct NetTypeConnectCallbackData { // 0x14
    /* 0x00 */ NetTypeConnectionInfo *ConnectionHandle;
    /* 0x04 */ NetConnectStatus ConnectStatus;
    /* 0x08 */ int FailureReason;
    /* 0x0c */ NetErrorCode ErrorCode;
    /* 0x10 */ void *pUserData;
};

typedef struct { // 0x10
    /* 0x0 */ NetAddressType AddressType;
    /* 0x4 */ RT_LINKADDRESS IP;
    /* 0xc */ unsigned int Port;
} NetIAddress;

typedef struct { // 0x20
    /* 0x00 */ NetIAddress aAddressList[2];
} NetIAddressList;

typedef struct { // 0x18
    /* 0x00 */ NetAddressType AddressType;
    /* 0x04 */ char Address[16];
    /* 0x14 */ unsigned int Port;
} NetAddress;

typedef struct { // 0x30
    /* 0x00 */ NetAddress aAddressList[2];
} NetAddressList;

/* 0x001AF8F8: this machine's external and internal addresses */
extern NetIAddressList mediusMyAddressList;

NetErrorCode NetIGetMyIntIP(RT_LINKADDRESS *pIP);
NetErrorCode NetIGetMyExtIP(RT_LINKADDRESS *pIP);
int rt_time_elapsed(RT_TIME_STAMP *pStart, unsigned int *pMsecs);
int rt_token_free_owner(unsigned int Owner, void *pTokenSystem);
NetTypeConnectionInfo *NetGetConnInfo(unsigned int ConnectionID);
NetErrorCode NetCleanupConnInfo(NetTypeConnectionInfo *pConnInfo);
void ParseMessageList(int WorldID, NetTypeConnectionInfo *pConnInfo, int SourceID, unsigned char *IncomingMessage, unsigned int MessageLength);
int NetGetMyWorldID(void);

typedef struct { // 0x74
    /* 0x00 */ int (*pf00)(NetTypeConnectionInfo *pConnInfo, int bFlag);
    /* 0x04 */ char pad04[0x4];
    /* 0x08 */ int (*pf08)(NetTypeConnectionInfo *pConnInfo);
    /* 0x0c */ int (*pf0C)(NetTypeConnectionInfo *pConnInfo, int ClientIndex);
    /* 0x10 */ int (*pf10)(NetTypeConnectionInfo *pConnInfo, int ClientIndex);
    /* 0x14 */ int (*pf14)(NetTypeConnectionInfo *pConnInfo, int ClientIndex);
    /* 0x18 */ int (*NetStreamMediaIsEnabledOnConnection)(NetTypeConnectionInfo *pConnInfo);
    /* 0x1c */ int (*pf1C)(NetTypeConnectionInfo *pConnInfo, int ClientIndex, int a);
    /* 0x20 */ int (*pf20)(NetTypeConnectionInfo *pConnInfo, int ClientIndex);
    /* 0x24 */ int (*pf24)(NetTypeConnectionInfo *pConnInfo, unsigned short *pHostIndex);
    /* 0x28 */ int (*pf28)(NetTypeConnectionInfo *pConnInfo);
    /* 0x2c */ char pad2c[0x38];
    /* 0x64 */ NetErrorCode (*StreamMediaSendHostQuery)(NetTypeConnectionInfo *pConnInfo, unsigned short HostIndex);
    /* 0x68 */ char pad68[0xC];
} STREAM_MEDIA_INTERFACE;

extern STREAM_MEDIA_INTERFACE *gStreamMediaInterfacePtr;
extern NetTypePingIP mediusPingIPs[256];
extern int mediusPingEchoActive;
NetErrorCode NetSendMessageByUDP(char Flags, NetTypeConnectionInfo *pConnInfo, NetSendMessageOutParams *pOut, NetSendList *pList);
int NetSendMessageByTCP(int flags, NetTypeConnectionInfo *c, NetSendMessageOutParams *o, void *m);
extern int D_167F70;
extern int D_167F74;
extern NetErrorCode NetAddressToBinaryAddress(NetAddress *pNetAddr, NetAddressType *pType, RT_LINKADDRESS *pBuf, unsigned short *pPort, unsigned short *pVirtualPort);
NetErrorCode NetISendMessage(NetSendMessageInParams *pInParams, NetSendMessageOutParams *pOutParams, int Index);
NetErrorCode NetCleanupClientPingInfoArray(void);
RT_LINKADDRESS NetGetServerIpAddress(NetTypeConnectionInfo *pConnInfo);
void udp_unconnected_data_cb(void *Channel, RT_LINKADDRESS SourceAddr, unsigned int SourcePort, unsigned char *pData, unsigned int nDataSize);
void udp_event_cb(int Channel, int Connection, int Event, int ErrorCode, void *UserData);
void udp_data_cb(int Channel, int Connection, unsigned char *pData, unsigned int nDataSize, unsigned int UserIndex, int bBroadcastData, void *UserData);
int rt_parse_fragment_message(int Index, int MessageType, unsigned char *pData, int nLength, int (*pfSend)(), void *pUserData);
int rt_comm_echo_shutdown(void);
int NetFragSendCB();

typedef struct { // 0x9c
    /* 0x00 */ NetConnectionType Type;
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
    /* 0x0a4 */ NetTypeConnectCallback pfLocalConnectCallback;
    /* 0x0a8 */ void *pLocalConnectCallbackData;
    /* 0x0ac */ NetTypeConnectCallback pfLocalDisconnectCallback;
    /* 0x0b0 */ void *pLocalDisconnectCallbackData;
    /* 0x0b4 */ NetTypeClientConnectCallback pfRemoteClientConnectCallback;
    /* 0x0b8 */ void *pRemoteClientConnectCallbackData;
    /* 0x0bc */ NetTypeClientConnectCallback pfRemoteClientDisconnectCallback;
    /* 0x0c0 */ void *pRemoteClientDisconnectCallbackData;
    /* 0x0c4 */ NetTypePeerToPeerHostChangeCallback pfPeerToPeerHostChangeCallback;
    /* 0x0c8 */ void *pHostChangeCallbackData;
    /* 0x0cc */ NetTypeSystemStatusCallback pfSystemStatusCallback;
    /* 0x0d0 */ void *pSystemStatusCallbackData;
    /* 0x0d4 */ char StreamMediaParams[0x70];
    /* 0x144 */ int UserSpecified;
    /* 0x148 */ int AuxUDPBindPort;
    /* 0x14c */ NetTokenParams TokenParams;
    /* 0x158 */ int bUseTimeBase;
    /* 0x15c */ unsigned int SendBufferSize;
    /* 0x160 */ unsigned int RecvBufferSize;
} NetConnectInParams;

unsigned int randomMT(void);

typedef struct { // 0xc
    /* 0x0 */ NetTypeConnectionInfo *ConnectionHandle;
    /* 0x4 */ int HostClientIndex;
    /* 0x8 */ void *pUserData;
} NetPeerToPeerHostChangeData;
int rt_comm_linkaddress_isnull(RT_LINKADDRESS LinkAddr);
int rt_comm_get_local_ip(RT_LINKADDRESS *pLinkAddr);
NetTypeConnectionInfo *NetCreateConnInfoBare(void);
void NetDestroyConnInfo(NetTypeConnectionInfo *pConnInfo);
int rt_comm_linkaddress_toext(char *, RT_LINKADDRESS);
int rt_comm_echo_update(void);
int rt_comm_echo_send(int *pSent, RT_LINKADDRESS IP, int Arg);
int rt_time_get_time_stamp(RT_TIME_STAMP *ts);
int rt_memory_register_callbacks(void *, void *);
int rt_memory_register_another_callback(void *);
int rt_parse_execute(void *, int, int, unsigned char *, unsigned int, void *);
void rt_timebase_get_globaltime(int *);

typedef enum { NetClientStatusNone, NetClientStatusNotConnected, NetClientStatusConnected, NetClientStatusJoining } NetClientStatus;
struct NetTypeClientInfo {
    /* 0x00 */ RT_LINKADDRESS IP;
    /* 0x08 */ unsigned int Port;
    /* 0x0C */ NetClientStatus ClientStatus;
    /* 0x10 */ int Field10;
    /* 0x14 */ NetConnectStatus Field14;
    /* 0x18 */ int Field18;
    /* 0x1C */ unsigned int SMMigrateOrder;
    /* 0x20 */ int bConnected;
    /* 0x24 */ int Field24;
    /* 0x28 */ int Field28;
};

void rt_comm_linkaddress_setnull(RT_LINKADDRESS *a);
int KM_GetLocalPublicKey(int, void *);
NetErrorCode NetCreateClientInfo(NetTypeConnectionInfo *pConnInfo, unsigned int ClientIndex, NetTypeClientInfo **ppClientInfo);

typedef struct { // 0x10
    /* 0x00 */ NetTypeConnectionInfo *pConnInfo;
    /* 0x04 */ int SystemStatus;
    /* 0x08 */ int Field8;
    /* 0x0C */ void *pUserData;
} NetSystemStatusCallbackParams;

typedef struct { // 0x18
    /* 0x00 */ NetTypeConnectionInfo *pConnInfo;
    /* 0x04 */ int ClientIndex;
    /* 0x08 */ char *pAddress;
    /* 0x0C */ int ClientStatus;
    /* 0x10 */ int Field10;
    /* 0x14 */ void *pUserData;
} NetRemoteClientConnectParams;
unsigned char NetClientIndexToClientIndexPacket(int ClientIndex);
NetErrorCode NetConvertTransportFlags(char TransportFlags, unsigned short *pUdpFlags);
NetErrorCode NetDisablePingIPs(void);
NetErrorCode NetProcessP2PDisconnect(void);
void MyClientConnectsPeerToPeer(NetTypeConnectionInfo *pConnInfo, int ClientIndex, int a, int b, int c);
NetErrorCode NetCheckForPingTimeouts(void);
NetErrorCode NetConnect_ClientServerTCP(NetConnectInParams *pIn, NetConnectionInfo *pInfo, NetConnectOutParams *pOut);
NetErrorCode NetConnect_PeerToPeerUDP(NetConnectInParams *pIn, NetConnectionInfo *pInfo, NetConnectOutParams *pOut);
void NetGenerateClientList(NetTypeConnectionInfo *pConnInfo, NetSendMessageTarget *pTarget);
NetErrorCode NetProcessEchoRequests(int a);
NetErrorCode NetUpdateAll(int a);
void RemoteClientConnects(NetTypeConnectionInfo *pConnInfo, int ClientIndex, RT_LINKADDRESS IP, unsigned int Port);
int RemoteClientDisconnectEvent(NetTypeConnectionInfo *pConnInfo, int ClientIndex);
void rt_parse_shutdown(void);
int rt_parse_update(void);
void rt_timebase_restart(void);

typedef struct {
    int bDefaultSet;
    NetAddress aAddressList[2];
} NetIncomingClientInParams;

typedef struct {
    int bIsSet;
    int ErrorCode;
} NetIncomingClientOutParams;

typedef struct {
    RT_LINKADDRESS Addr[2];
    unsigned int Port[2];
    unsigned int VirtualPort;
} NetIncomingPeerParams;

void MEDIUS_DMELOCAL_SECTION(NetSetHeartbeatInterval) NetSetHeartbeatInterval(unsigned int msecs)
{
    mediusHeartbeatInterval = msecs;
}

NetErrorCode MEDIUS_DMELOCAL_SECTION(NetUseDme) NetUseDme(void)
{
    return NetErrorNone;
}

unsigned int MEDIUS_DMELOCAL_SECTION(GetSoftwareID) GetSoftwareID(void)
{
    return gDmeGlobals->SoftwareID;
}

NetErrorCode MEDIUS_DMELOCAL_SECTION(NetIGetMyIntIP) NetIGetMyIntIP(RT_LINKADDRESS *pIP)
{
    NetErrorCode result;

    *pIP = mediusMyAddressList.aAddressList[1].IP;
    if (rt_comm_linkaddress_isnull(*pIP)) {
        result = NetMapRtError(rt_comm_get_local_ip(pIP));
        if (result) return result;
        mediusMyAddressList.aAddressList[1].IP = *pIP;
        mediusMyAddressList.aAddressList[1].AddressType = NetAddressTypeInternal;
        if (gUDPInterfacePtr) mediusMyAddressList.aAddressList[1].Port = gUDPInterfacePtr->Port;
    }
    return NetErrorNone;
}

NetErrorCode MEDIUS_DMELOCAL_SECTION(NetIGetMyExtIP) NetIGetMyExtIP(RT_LINKADDRESS *pIP)
{
    *pIP = mediusMyAddressList.aAddressList[0].IP;
    if (rt_comm_linkaddress_isnull(*pIP)) {
        NetIGetMyIntIP(pIP);
        mediusMyAddressList.aAddressList[0].IP = *pIP;
        mediusMyAddressList.aAddressList[0].AddressType = NetAddressTypeExternal;
        if (gUDPInterfacePtr) mediusMyAddressList.aAddressList[0].Port = gUDPInterfacePtr->Port;
    }
    return NetErrorNone;
}

void MEDIUS_DMELOCAL_SECTION(SendMyClientStatus) SendMyClientStatus(NetTypeConnectionInfo *pConnInfo, int Target)
{
    ClientStatusMsg msg;
    NetSendMessageInParams in;
    NetSendMessageOutParams out;
    ClientInfoStatus *ci;
    int r = 0;
    if (pConnInfo->MyClientIndex != 0x100) {
        ci = (ClientInfoStatus *)pConnInfo->pMyClientInfo;
        if (ci != 0) {
            msg.ClientIndex = NetClientIndexToClientIndexPacket(pConnInfo->MyClientIndex);
            msg.a = ci->f0C;
            msg.b = ci->f10;
            msg.c = ci->f14;
            msg.d = ci->f1C;
            msg.UserSpecified = pConnInfo->UserSpecified;
            if (gObjectInterfacePtr) {
                r = gObjectInterfacePtr->pf18(msg.buf);
            } else {
                *(short *)msg.buf = 0;
            }
            if (r == 0) {
                memset(&in, 0, sizeof(in));
                in.ConnectionHandle = pConnInfo;
                in.TransportFlags = 0x50;
                in.Target.max_id = pConnInfo->MaxClients;
                in.MessageType = 0x16;
                in.Target.TargetClient = Target;
                in.MessageLength = 0x10;
                in.MessageData = (unsigned char *)&msg;
                if (Target == -1) {
                    NetGenerateClientList(pConnInfo, &in.Target);
                }
                NetISendMessage(&in, &out, 0);
            }
        }
    }
}

int MEDIUS_DMELOCAL_SECTION(RtMsgToDmeConnectionIndex) RtMsgToDmeConnectionIndex(unsigned int RtMsgConnectionIndex)
{
    return (RtMsgConnectionIndex < 5) + RtMsgConnectionIndex;
}

NetErrorCode MEDIUS_DMELOCAL_SECTION(NetIGetAverageDelayToClient) NetIGetAverageDelayToClient(unsigned int *pDelay, int ClientIndex)
{
    unsigned int Pings[100];
    NetTypeClientPingInfo *pPingInfo;
    unsigned int Temp;
    int i;
    int j;

    if (!pDelay) return NetErrorInvalidArg;
    pPingInfo = NetGetClientPingInfo(ClientIndex);
    if (!pPingInfo) return 0x16;
    for (i = 0; i < 100; i++) {
        Pings[i] = pPingInfo->PingHistory[i];
    }
    for (i = 99; i > 0; i--) {
        for (j = 0; j < i; j++) {
            if (Pings[j] > Pings[j + 1]) {
                Temp = Pings[j];
                Pings[j] = Pings[j + 1];
                Pings[j + 1] = Temp;
            }
        }
    }
    *pDelay = Pings[50];
    return NetErrorNone;
}

NetErrorCode MEDIUS_DMELOCAL_SECTION(NetISetSendAggregationInterval) NetISetSendAggregationInterval(NetTypeConnectionInfo *pConnInfo, unsigned int Interval, unsigned int MaxInterval)
{
    NetErrorCode result;

    if (pConnInfo->ConnectionType == 2) {
        if (gP2PInterfacePtr->rt_p2p_set_send_aggregation(pConnInfo->pP2P, Interval)) return NetErrorUDPError;
    } else {
        result = NetMapRtError((*(int (**)(void *, unsigned int))(gMsgClientInterfacePtr + 0x48))(pConnInfo->nMsgConnectionID, Interval));
        if (result) return result;
        result = NetMapRtError((*(int (**)(void *, unsigned int))(gMsgClientInterfacePtr + 0x4C))(pConnInfo->nMsgConnectionID, MaxInterval));
        if (result) return result;
    }
    return NetErrorNone;
}

NetErrorCode MEDIUS_DMELOCAL_SECTION(NetIGetMyClientIndex) NetIGetMyClientIndex(int *ReturnedClientIndex, NetTypeConnectionInfo *pConnInfo)
{
    if (!ReturnedClientIndex) return NetErrorInvalidArg;
    *ReturnedClientIndex = 0x100;
    if (!pConnInfo) return NetErrorInvalidArg;
    *ReturnedClientIndex = pConnInfo->MyClientIndex;
    return NetErrorNone;
}

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/dme_client/src/DmeLocal", func_01EA0638);

NetErrorCode MEDIUS_DMELOCAL_SECTION(NetSetPeerToPeerHostChangeCallback) NetSetPeerToPeerHostChangeCallback(NetTypePeerToPeerHostChangeCallback pfPeerToPeerHostChangeCallback, void *pHostChangeCallbackData)
{
    gpfHostChangeCallback = pfPeerToPeerHostChangeCallback;
    gpHostChangeCallbackData = pHostChangeCallbackData;
    return NetErrorNone;
}

void MEDIUS_DMELOCAL_SECTION(NetResetTime) NetResetTime(int NewTime)
{
    gDmeGlobals->Time = NewTime;
}

void *MEDIUS_DMELOCAL_SECTION(DMEmalloc) DMEmalloc(unsigned int size)
{
    void *p = 0;
    if (rt_memory_allocate_init_zero(&p, size)) {
        printf("rt_memory_allocate failed \n");
    }
    return p;
}

void MEDIUS_DMELOCAL_SECTION(DmeFree) DmeFree(void **BlockPtr)
{
    if (*BlockPtr) {
        rt_memory_free(BlockPtr);
    }
}

NetErrorCode MEDIUS_DMELOCAL_SECTION(NetIRegisterMemoryCallbacks) NetIRegisterMemoryCallbacks(NetMemoryCallbackParams *pCallbackParams)
{
    if (!pCallbackParams) return NetErrorInvalidArg;
    if (rt_memory_register_callbacks(pCallbackParams->pfMallocCallback, pCallbackParams->pfFreeCallback)) return 0x16;
    return rt_memory_register_another_callback(pCallbackParams->pfReallocCallback) ? 0x16 : NetErrorNone;
}

NetErrorCode MEDIUS_DMELOCAL_SECTION(NetIGetMyIpAddress) NetIGetMyIpAddress(char *IpAddress)
{
    RT_LINKADDRESS addr;
    if (!IpAddress) return NetErrorInvalidArg;
    NetIGetMyExtIP(&addr);
    rt_comm_linkaddress_toext(IpAddress, addr);
    return NetErrorNone;
}

NetErrorCode MEDIUS_DMELOCAL_SECTION(NetIGetMyNetAddress) NetIGetMyNetAddress(NetAddress *pAddr, NetTypeConnectionInfo *pConnInfo)
{
    unsigned short VirtualPort;
    int result;

    NetIGetMyExtIP((RT_LINKADDRESS *)pAddr->Address);
    pAddr->AddressType = NetAddressTypeBinaryExternal;
    pAddr->Port = 0;
    if (gP2PInterfacePtr) pAddr->Port = (unsigned short)gUDPInterfacePtr->Port;
    if (pConnInfo) {
        if (pConnInfo->ConnectionType == NetConnectionTypePeerToPeerUDP) {
            VirtualPort = 0;
            result = gP2PInterfacePtr->rt_p2p_get_virtual_port(pConnInfo->pP2P, &VirtualPort);
            if (result) return result;
            pAddr->AddressType = NetAddressTypeBinaryExternalVport;
            pAddr->Port |= VirtualPort << 16;
        } else {
            pAddr->Port = 0;
        }
    }
    return NetErrorNone;
}

void MEDIUS_DMELOCAL_SECTION(RemoteClientConnects) RemoteClientConnects(NetTypeConnectionInfo *pConnInfo, int ClientIndex, RT_LINKADDRESS IP, unsigned int Port)
{
    unsigned char buf[0x4C];
    NetSendMessageInParams in;
    NetSendMessageOutParams out;
    NetSystemStatusCallbackParams msg;
    char ext[16];
    NetRemoteClientConnectParams ev;
    NetTypeClientInfo *ci;
    int sm;
    NetErrorCode err;

    sm = 0x100;
    ci = 0;
    if ((unsigned int)ClientIndex >= 0x100) return;
    if (!pConnInfo) return;
    err = NetCreateClientInfo(pConnInfo, ClientIndex, &ci);
    if (err) return;
    if (!ci) return;
    if (ci->bConnected) {
        if (pConnInfo->ConnectionType == NetConnectionTypeClientListenerTCP) return;
        SendMyClientStatus(pConnInfo, ClientIndex);
        return;
    }
    if (pConnInfo->WaitingForInfoCount) {
        if (--pConnInfo->WaitingForInfoCount == 0) {
            if (!(pConnInfo->SystemStatus & 1)) {
                if (!pConnInfo->bTokenSystemStarted) {
                    pConnInfo->SystemStatus |= 1;
                    pConnInfo->bTokenSystemStarted = 1;
                    if (pConnInfo->NetSystemStatusCallback) {
                        memset(&msg, 0, 0x10);
                        msg.SystemStatus = pConnInfo->SystemStatus;
                        msg.pUserData = pConnInfo->NetSystemStatusCallbackData;
                        msg.pConnInfo = pConnInfo;
                        msg.Field8 = 0;
                        pConnInfo->NetSystemStatusCallback(&msg);
                    }
                }
            }
        }
    }
    ci->IP = IP;
    ci->Port = Port;
    ci->bConnected = 1;
    ci = pConnInfo->pMyClientInfo;
    if (!ci) return;
    if (ci->bConnected) {
        if (pConnInfo->ConnectionType == NetConnectionTypeClientListenerTCP) {
            ci = NetGetClientInfo(pConnInfo, ClientIndex);
            if (err) return;
            if (!ci) return;
            ci->ClientStatus = 2;
            ci->Field10 = 0;
            ci->Field14 = 0;
            ci->SMMigrateOrder = 0;
            rt_comm_linkaddress_toext(ext, ci->IP);
            memset(&ev, 0, 0x18);
            ev.pAddress = ext;
            ev.pUserData = pConnInfo->NetRemoteClientConnectCallbackData;
            ev.ClientStatus = ci->ClientStatus;
            ev.pConnInfo = pConnInfo;
            ev.ClientIndex = ClientIndex;
            ev.Field10 = 0;
            pConnInfo->NetRemoteClientConnectCallback(&ev);
            ci->Field28 = 1;
        }
    }
    if (pConnInfo->ConnectStatus != ConnectStatusOpen) return;
    if (pConnInfo->ConnectionType == NetConnectionTypeClientListenerTCP) return;
    buf[1] = NetClientIndexToClientIndexPacket(pConnInfo->MyClientIndex);
    ci = NetGetClientInfo(pConnInfo, buf[1]);
    if (!ci) return;
    *(RT_LINKADDRESS *)(buf + 4) = ci->IP;
    buf[0] = pConnInfo->nDmeConnectionID;
    KM_GetLocalPublicKey(0, buf + 12);
    memset(&in, 0, 0x40);
    in.TransportFlags = 0x50;
    in.Target.max_id = pConnInfo->MaxClients;
    in.MessageType = 0x10;
    in.MessageLength = 0x4C;
    in.MessageData = buf;
    in.ConnectionHandle = pConnInfo;
    in.Target.TargetClient = ClientIndex;
    NetISendMessage(&in, &out, 0);
    SendMyClientStatus(pConnInfo, ClientIndex);
    if (gObjectInterfacePtr) {
        gObjectInterfacePtr->pf30(&sm, pConnInfo);
    }
    if (pConnInfo->ConnectionType == NetConnectionTypePeerToPeerUDP) {
        if (pConnInfo->MyClientIndex == sm) {
            NetTypeClientPingInfo *pi = NetGetClientPingInfo(ClientIndex);
            if (pi) rt_time_get_time_stamp((RT_TIME_STAMP *)pi->TimeStamp);
        }
    }
}

int MEDIUS_DMELOCAL_SECTION(RemoteClientDisconnects) RemoteClientDisconnects(NetTypeConnectionInfo *pConnInfo, int ClientIndex)
{
    NetTypeClientInfo *pClientInfo;

    pClientInfo = NetGetClientInfo(pConnInfo, ClientIndex);
    if (pClientInfo != 0) {
        memset(pClientInfo, 0, sizeof(NetTypeClientInfo));
    }
}

NetErrorCode MEDIUS_DMELOCAL_SECTION(NetIGetCurrentUDPSourceBinaryIP) NetIGetCurrentUDPSourceBinaryIP(RT_LINKADDRESS *pLinkAddr)
{
    if (!pLinkAddr) return NetErrorInvalidArg;
    *pLinkAddr = gDmeGlobals->CurrentUDPSource;
    return NetErrorNone;
}

unsigned int MEDIUS_DMELOCAL_SECTION(NetIGetLocalTime) NetIGetLocalTime(void)
{
    unsigned int t;
    rt_time_get_local(&t);
    return t;
}

unsigned int MEDIUS_DMELOCAL_SECTION(NetIGetTime) NetIGetTime(NetTypeConnectionInfo *ConnectionHandle)
{
    if (!*(int *)((char *)ConnectionHandle + 0x4A4)) return 0x2F;
    if (gbTimebaseEnabled) {
        rt_timebase_get_globaltime(&gDmeGlobals->Time);
    }
    return gDmeGlobals->Time;
}

int MEDIUS_DMELOCAL_SECTION(NetIGetConnectStatus) NetIGetConnectStatus(int *pStatus, NetTypeConnectionInfo *pConnInfo)
{
    unsigned int i;

    if (pStatus == 0) {
        return 23;
    }
    if (pConnInfo != 0) {
        for (i = 0; i < 4; i++) {
            if (pConnInfo == mediusConnInfoTable[i]) {
                *pStatus = pConnInfo->ConnectStatus;
                return 0;
            }
        }
    }
    *pStatus = 0;
    return 23;
}

NetErrorCode MEDIUS_DMELOCAL_SECTION(NetIGetValidClientCount) NetIGetValidClientCount(int *ReturnedClientCount, NetTypeConnectionInfo *pConnInfo)
{
    unsigned int i;

    i = 0;
    if (ReturnedClientCount == 0) {
        return NetErrorInvalidArg;
    }
    *ReturnedClientCount = 0;
    if (pConnInfo == 0) {
        return NetErrorInvalidArg;
    }
    for (i = 0; i < 256; i++) {
        if (pConnInfo->ppClientInfo[i] != 0 && pConnInfo->ppClientInfo[i]->bConnected != 0) {
            (*ReturnedClientCount)++;
        }
    }
    return NetErrorNone;
}

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/dme_client/src/DmeLocal", func_01EA0D08);

NetErrorCode MEDIUS_DMELOCAL_SECTION(NetISendTo) NetISendTo(RT_LINKADDRESS IP, unsigned int Port, unsigned int Class, unsigned int Id, NetSendList *pList)
{
    unsigned char hdr[2];
    int rt;

    if (Class >= 6) return NetErrorInvalidArg;
    if (Id >= 0x100) return NetErrorInvalidArg;
    if (!pList) return NetErrorInvalidArg;
    if (pList->total == 0) return NetErrorInvalidArg;
    if ((unsigned int)pList->total >= 0x1FF) return 0x1F;
    if (rt_comm_linkaddress_isnull(IP)) return NetErrorInvalidArg;
    hdr[0] = Class;
    hdr[1] = Id;
    if (pList->count < 8) {
        pList->e[pList->count].p = hdr;
        pList->e[pList->count].len = 2;
        pList->total += 2;
        pList->count++;
    }
    rt = gUDPInterfacePtr->pfSendTo(gDmeGlobals->f14, IP, Port, pList);
    pList->count--;
    pList->total -= pList->e[pList->count].len;
    return rt ? NetErrorUDPError : NetErrorNone;
}

int MEDIUS_DMELOCAL_SECTION(NetBitMaskToSendMask) NetBitMaskToSendMask(unsigned char *pDst, unsigned char *pSrc, unsigned int NumBits)
{
    unsigned int i;
    unsigned char *p;

    i = 0;
    if (NumBits != 0) {
        p = pDst;
        do {
            p[0] = pSrc[0];
            p[1] = pSrc[1];
            p[2] = (*(unsigned int *)pSrc & 0xFF0000) >> 16;
            p[3] = (*(unsigned int *)pSrc & 0xFF000000) >> 24;
            i += 32;
            pSrc += 4;
            p += 4;
        } while (i < NumBits);
    }
    return 0;
}

NetErrorCode MEDIUS_DMELOCAL_SECTION(NetSendMessageByUDP) NetSendMessageByUDP(char Flags, NetTypeConnectionInfo *pConnInfo, NetSendMessageOutParams *pOut, NetSendList *pList)
{
    unsigned char mask[0x20];
    unsigned short UdpFlags = 0;
    unsigned short MyPeer = 0xFFFE;
    NetErrorCode err;
    int rt;
    err = NetConvertTransportFlags(Flags, &UdpFlags);
    pOut->ErrorCode = err;
    if (err == 0) {
        rt = gP2PInterfacePtr->rt_p2p_get_my_peer_index(pConnInfo->pP2P, &MyPeer);
        if (pOut->Target.TargetClient == 0xFFFF) {
            rt = (gUDPInterfacePtr)->pfSendTo(gDmeGlobals->f14, NetGetServerIpAddress(pConnInfo), (unsigned short)(gUDPInterfacePtr)->Port, pList);
        } else if (pOut->Target.TargetClient == 0x100) {
            NetBitMaskToSendMask(mask, (unsigned char *)&pOut->Target.pad04, pOut->Target.max_id);
            rt = gP2PInterfacePtr->rt_p2p_send_list(pConnInfo->pP2P, 0, (unsigned short)pOut->Target.max_id, mask, UdpFlags, pList);
        } else if (pOut->Target.TargetClient != MyPeer) {
            rt = gP2PInterfacePtr->rt_p2p_send(pConnInfo->pP2P, (unsigned short)pOut->Target.TargetClient, UdpFlags, pList);
        }
        pOut->ErrorCode = NetMapRtError(rt);
        return rt;
    }
    return err;
}

extern char D_001AF2C0[];

int MEDIUS_DMELOCAL_SECTION(NetSendMessageByTCP) NetSendMessageByTCP(int flags, NetTypeConnectionInfo *pConnInfo, NetSendMessageOutParams *pOut, void *m)
{
    unsigned char mask[0x20];
    char Flags = flags;
    NetSendList *pList = m;
    char *buf = D_001AF2C0 + 0x330;
    int Target = pOut->Target.TargetClient;
    int i;
    int rt;
    int bFlag;
    int bAll = 1;
    char *mc;

    if (pList->total == 0) return NetErrorInvalidArg;
    if ((unsigned int)pList->total > 0x200) return 0x1F;
    pOut->ErrorCode = 0;
    for (i = pList->count - 1; i >= 0; i--) {
        if (pList->e[i].p) {
            if (pList->e[i].len) {
                memcpy(buf, pList->e[i].p, pList->e[i].len);
                buf += pList->e[i].len;
            }
        }
    }
    if (Flags & 1) bFlag = 1; else bFlag = 0;
    if (pOut->Target.TargetClient == 0x100) {
        NetBitMaskToSendMask(mask, (unsigned char *)&pOut->Target.pad04, pOut->Target.max_id);
        if (!(Flags & 0x80)) bAll = bFlag;
        rt = (*(int (**)(void *, int, int, unsigned char *, int, char *, int, int))(gMsgClientInterfacePtr + 0x28))(
            pConnInfo->nMsgConnectionID, 0, pOut->Target.max_id - 1, mask, Flags, D_001AF2C0 + 0x330, pList->total, bAll);
    } else {
        if (pOut->Target.TargetClient == -1) {
            Target = 0xFFFE;
        } else if (pOut->Target.TargetClient == 0xFFFF) {
            Target = 0xFFFF;
        } else if (pOut->Target.TargetClient == pConnInfo->MyClientIndex) {
            return pOut->ErrorCode;
        }
        rt = (*(int (**)(void *, int, int, char *, unsigned short, int))(gMsgClientInterfacePtr + 0x24))(
            pConnInfo->nMsgConnectionID, Target, Flags, D_001AF2C0 + 0x330, (unsigned short)pList->total, bFlag);
    }
    pOut->ErrorCode = NetMapRtError(rt);
    return rt;
}

int MEDIUS_DMELOCAL_SECTION(NetFragSendCB) NetFragSendCB(void *pMsg, NetFragSendData *d)
{
    int r;
    NetTypeConnectionInfo *c = d->pConnInfo;
    if (c == 0 || c->ConnectionType == 2) {
        r = NetSendMessageByUDP(d->TransportFlags, c, d->pOutParams, pMsg);
        if (r) return r;
    } else {
        r = NetSendMessageByTCP(d->TransportFlags, c, d->pOutParams, pMsg);
        if (r) return r;
    }
    return 0;
}

NetErrorCode MEDIUS_DMELOCAL_SECTION(NetISendMessage) NetISendMessage(NetSendMessageInParams *pInParams, NetSendMessageOutParams *pOutParams, int Index)
{
    NetFragSendData data;
    NetTypeConnectionInfo *pConnInfo;
    int result;
    unsigned char Flags;
    pConnInfo = pInParams->ConnectionHandle;
    if (pConnInfo == 0) {
        return NetErrorInvalidArg;
    }
    if (pConnInfo->ConnectionType == 4) {
        return 0xF;
    }
    pOutParams->Target = pInParams->Target;
    if (pInParams->MessageLength >= 0x1FF) {
        data.TransportFlags = pInParams->TransportFlags | 0x50;
    } else {
        data.TransportFlags = pInParams->TransportFlags;
    }
    data.pConnInfo = pConnInfo;
    data.pOutParams = pOutParams;
    result = rt_parse_fragment_message(Index, pInParams->MessageType, pInParams->MessageData, pInParams->MessageLength, NetFragSendCB, &data);
    if (result != 0 && pOutParams->ErrorCode == NetErrorNone) {
        pOutParams->ErrorCode = NetMapRtError(result);
    }
    return pOutParams->ErrorCode;
}

void MEDIUS_DMELOCAL_SECTION(ParseMessageList) ParseMessageList(int WorldID, NetTypeConnectionInfo *pConnInfo, int SourceID, unsigned char *IncomingMessage, unsigned int MessageLength)
{
    int result = rt_parse_execute(pConnInfo, WorldID, SourceID, IncomingMessage, MessageLength, 0);
    if (pConnInfo) {
        mediusParseResult[*(int *)((char *)pConnInfo + 0x46C)] = result;
    }
}

int MEDIUS_DMELOCAL_SECTION(RemoteClientDisconnectEvent) RemoteClientDisconnectEvent(NetTypeConnectionInfo *pConnInfo, int ClientIndex)
{
    NetSystemStatusCallbackParams msg;
    char ext[16];
    NetRemoteClientConnectParams ev;
    unsigned short peer;
    int cntA;
    int cntB;
    int cntC;
    int c;
    STREAM_MEDIA_INTERFACE **pSM;
    NetTypeClientInfo *ci;
    NetTypeClientInfo *my;

    if ((unsigned int)ClientIndex >= 0x100) return 0x17;
    if (!pConnInfo) return 0x17;
    ci = NetGetClientInfo(pConnInfo, ClientIndex);
    my = pConnInfo->pMyClientInfo;
    if (!ci) {
        if (pConnInfo->WaitingForInfoCount) {
            if (--pConnInfo->WaitingForInfoCount == 0) {
                cntA = 0;
                NetIGetValidClientCount(&cntA, pConnInfo);
                if (!(pConnInfo->SystemStatus & 1)) {
                    if (!pConnInfo->bTokenSystemStarted) {
                        pConnInfo->SystemStatus |= 1;
                        pConnInfo->bTokenSystemStarted = 1;
                        if (pConnInfo->NetSystemStatusCallback) {
                            memset(&msg, 0, 0x10);
                            msg.SystemStatus = pConnInfo->SystemStatus;
                            msg.pUserData = pConnInfo->NetSystemStatusCallbackData;
                            msg.pConnInfo = pConnInfo;
                            msg.Field8 = 0;
                            pConnInfo->NetSystemStatusCallback(&msg);
                        }
                    }
                }
                pSM = &gStreamMediaInterfacePtr;
                if (*pSM) {
                    if ((*pSM)->NetStreamMediaIsEnabledOnConnection(pConnInfo)) {
                        if (pConnInfo->ConnectionType != NetConnectionTypePeerToPeerUDP) {
                            c = cntA;
                            goto chk;
                        }
                    }
                }
            }
        }
    } else if (ci->bConnected) {
        if (gObjectInterfacePtr) gObjectInterfacePtr->pf08(pConnInfo, ClientIndex);
        if (my->bConnected) {
            if (pConnInfo->NetRemoteClientDisconnectCallback) {
                rt_comm_linkaddress_toext(ext, ci->IP);
                memset(&ev, 0, 0x18);
                ev.pAddress = ext;
                ev.ClientStatus = ci->ClientStatus;
                ev.pUserData = pConnInfo->NetRemoteClientDisconnectCallbackData;
                ev.pConnInfo = pConnInfo;
                ev.ClientIndex = ClientIndex;
                pConnInfo->NetRemoteClientDisconnectCallback(&ev);
            }
        }
        ((void (*)(NetTypeConnectionInfo *, int))RemoteClientDisconnects)(pConnInfo, ClientIndex);
        if (gStreamMediaInterfacePtr) {
            if (gStreamMediaInterfacePtr->NetStreamMediaIsEnabledOnConnection(pConnInfo)) {
                cntB = 0;
                NetIGetValidClientCount(&cntB, pConnInfo);
                gStreamMediaInterfacePtr->pf24(pConnInfo, &peer);
                if (cntB == 1) {
                    if (pConnInfo->WaitingForInfoCount == 0) {
                        if (peer == 0xFFFE) {
                            gStreamMediaInterfacePtr->pf0C(pConnInfo, pConnInfo->MyClientIndex);
                        }
                    }
                }
            }
        }
    } else {
        if (pConnInfo->WaitingForInfoCount) {
            if (--pConnInfo->WaitingForInfoCount == 0) {
                cntC = 0;
                NetIGetValidClientCount(&cntC, pConnInfo);
                if (!(pConnInfo->SystemStatus & 1)) {
                    if (!pConnInfo->bTokenSystemStarted) {
                        pConnInfo->SystemStatus |= 1;
                        pConnInfo->bTokenSystemStarted = 1;
                        if (pConnInfo->NetSystemStatusCallback) {
                            memset(&msg, 0, 0x10);
                            msg.SystemStatus = pConnInfo->SystemStatus;
                            msg.pUserData = pConnInfo->NetSystemStatusCallbackData;
                            msg.pConnInfo = pConnInfo;
                            msg.Field8 = 0;
                            pConnInfo->NetSystemStatusCallback(&msg);
                        }
                    }
                }
                pSM = &gStreamMediaInterfacePtr;
                if (*pSM) {
                    if ((*pSM)->NetStreamMediaIsEnabledOnConnection(pConnInfo)) {
                        if (pConnInfo->ConnectionType != NetConnectionTypePeerToPeerUDP) {
                            c = cntC;
                        chk:
                            if (c == 1) {
                                (*pSM)->pf0C(pConnInfo, pConnInfo->MyClientIndex);
                            }
                        }
                    }
                }
            }
        }
    }
    if (my->ClientStatus == 3) {
        gObjectInterfacePtr->pf94(pConnInfo, 0, 0, 0);
    }
    return 0;
}

void MEDIUS_DMELOCAL_SECTION(RemoteClientEvent) RemoteClientEvent(NetTypeConnectionInfo *pConnInfo, int ClientIndex, RT_LINKADDRESS IP, int bConnect)
{
    unsigned int Port;
    unsigned int SrcPort;
    if (rt_comm_linkaddress_isnull(IP)) return;
    if (bConnect) {
        Port = 0;
        if (gUDPInterfacePtr) Port = gUDPInterfacePtr->Port;
        pConnInfo->WaitingForInfoCount++;
        if (gStreamMediaInterfacePtr) {
            if (gStreamMediaInterfacePtr->NetStreamMediaIsEnabledOnConnection(pConnInfo)) {
                if (gStreamMediaInterfacePtr->pf10(pConnInfo, ClientIndex)) return;
            }
        }
        SrcPort = gDmeGlobals->CurrentUDPSourcePort;
        if (SrcPort == 0) SrcPort = Port;
        RemoteClientConnects(pConnInfo, ClientIndex, IP, SrcPort);
    } else {
        if (gStreamMediaInterfacePtr) {
            if (gStreamMediaInterfacePtr->NetStreamMediaIsEnabledOnConnection(pConnInfo)) {
                if (gStreamMediaInterfacePtr->pf14(pConnInfo, ClientIndex)) return;
            }
        }
        RemoteClientDisconnectEvent(pConnInfo, ClientIndex);
    }
}

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/dme_client/src/DmeLocal", NetIInitialize);

NetErrorCode MEDIUS_DMELOCAL_SECTION(NetIEnableUDP) NetIEnableUDP(void)
{
    UdpEnableParams p;
    medius_UDPInterface *u;
    if (D_167F70 == 0 && gUDPInterfacePtr) {
        memset(&p, 0, sizeof(p));
        u = gUDPInterfacePtr;
        p.Port = gUDPInterfacePtr->Port;
        p.f18 = *(unsigned int *)((char *)gUDPInterfacePtr + 0x88);
        p.f1C = *(unsigned int *)((char *)gUDPInterfacePtr + 0x8C);
        p.f20 = *(unsigned int *)((char *)gUDPInterfacePtr + 0x90);
        p.f04 = 0x100;
        p.f08 = 0x202;
        p.f0C = 0x2000;
        p.f10 = 0x2000;
        p.f14 = 0x1E;
        p.pfUnconnectedData = udp_unconnected_data_cb;
        p.pfEvent = udp_event_cb;
        p.pfData = udp_data_cb;
        if (D_167F74) {
            p.pBuffer = &mediusPingIPs[256];
        } else {
            p.pBuffer = 0;
        }
        if ((gUDPInterfacePtr)->pfEnable(&p, &gDmeGlobals->f14)) return NetErrorUDPError;
        D_167F70 = 1;
    }
    return NetErrorNone;
}

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/dme_client/src/DmeLocal", NetCreateP2PInfo);

void MEDIUS_DMELOCAL_SECTION(IncomingMessageFunc) IncomingMessageFunc(NetTypeConnectionInfo *pConnInfo, int SourceID, unsigned char *pMsg, unsigned int MsgLen)
{
    if (MsgLen) {
        rt_comm_linkaddress_setnull(&gDmeGlobals->CurrentUDPSource);
        gDmeGlobals->CurrentUDPSourcePort = 0;
        ParseMessageList(NetGetMyWorldID(), pConnInfo, SourceID, pMsg, MsgLen);
    }
}

NetErrorCode MEDIUS_DMELOCAL_SECTION(MapMsgClientFailureReason) MapMsgClientFailureReason(int *pOut, unsigned int Reason)
{
    if (pOut == 0) return NetErrorInvalidArg;
    switch (Reason) {
    case 0: *pOut = 0; break;
    case 2: *pOut = 2; break;
    case 3: *pOut = 3; break;
    case 4: *pOut = 4; break;
    case 5: *pOut = 5; break;
    case 6: *pOut = 6; break;
    case 7: *pOut = 7; break;
    case 8: *pOut = 8; break;
    case 9: *pOut = 9; break;
    case 1: *pOut = 1; break;
    default: return NetErrorInvalidArg;
    }
    return NetErrorNone;
}

void MEDIUS_DMELOCAL_SECTION(MyClientConnectsPeerToPeer) MyClientConnectsPeerToPeer(NetTypeConnectionInfo *pConnInfo, int ClientIndex, int bConnect, int Count, int Reason)
{
    NetTypeClientInfo *pCI;
    NetErrorCode err;
    NetSystemStatusCallbackParams sd;
    NetTypeConnectCallbackData Data;
    pCI = 0;
    if (pConnInfo == 0) return;
    if (pConnInfo->ConnectStatus == ConnectStatusOpen) return;
    if (bConnect) {
        if ((unsigned int)ClientIndex >= 0x100) return;
        err = NetCreateClientInfo(pConnInfo, ClientIndex, &pCI);
        if (err) return;
        if (pCI == 0) return;
        pConnInfo->pMyClientInfo = pCI;
        pCI->ClientStatus = 2;
        pConnInfo->MyClientIndex = ClientIndex;
        pConnInfo->WaitingForInfoCount = Count - 1;
        pConnInfo->ConnectStatus = ConnectStatusOpen;
        pCI->Field10 = 0;
        pCI->Field14 = 0;
        pCI->bConnected = 1;
        if (gP2PInterfacePtr->rt_p2p_get_my_address(pConnInfo->pP2P, 1, pCI, &pCI->Port)) return;
    } else {
        err = ConnectStatusFailed;
        pConnInfo->MyClientIndex = 0x100;
        pConnInfo->pMyClientInfo = 0;
        pConnInfo->ConnectStatus = err;
        if (gStreamMediaInterfacePtr) {
            if (gStreamMediaInterfacePtr->NetStreamMediaIsEnabledOnConnection(pConnInfo)) {
                gStreamMediaInterfacePtr->pf08(pConnInfo);
            }
        }
    }
    if (pConnInfo->WaitingForInfoCount == 0 && (pConnInfo->SystemStatus & 1) == 0 && pConnInfo->bTokenSystemStarted == 0) {
        pConnInfo->SystemStatus |= 1;
        pConnInfo->bTokenSystemStarted = 1;
        if (pConnInfo->NetSystemStatusCallback) {
            memset(&sd, 0, sizeof(sd));
            sd.SystemStatus = pConnInfo->SystemStatus;
            sd.pUserData = pConnInfo->NetSystemStatusCallbackData;
            sd.pConnInfo = pConnInfo;
            sd.Field8 = 0;
            pConnInfo->NetSystemStatusCallback(&sd);
        }
    }
    if (pConnInfo->NetLocalConnectCallback) {
        memset(&Data, 0, sizeof(Data));
        Data.ConnectStatus = pConnInfo->ConnectStatus;
        Data.pUserData = pConnInfo->NetLocalConnectCallbackData;
        Data.FailureReason = Reason;
        Data.ErrorCode = err;
        Data.ConnectionHandle = pConnInfo;
        pConnInfo->NetLocalConnectCallback(&Data);
        pConnInfo->NetLocalConnectCallback = 0;
        pConnInfo->NetLocalConnectCallbackData = 0;
    }
}

extern int rt_comm_linkaddress_isequal(RT_LINKADDRESS, RT_LINKADDRESS);
typedef struct { NetTypeConnectionInfo *c; int status; int pad8; int dataC; } MCCStatusMsg;

void MEDIUS_DMELOCAL_SECTION(MsgClientConnectCallback) MsgClientConnectCallback(NetTypeConnectionInfo *pConnInfo, int bSuccess, int ClientIndex, int nClients, int Reason)
{
    RT_LINKADDRESS intIP;
    RT_LINKADDRESS extIP;
    MCCStatusMsg msg;
    NetTypeConnectCallbackData Data;
    NetTypeClientInfo *ci;
    NetTypeClientInfo *p;
    int FailureReason = 0;
    int ErrorCode;
    unsigned int port;

    if (bSuccess) {
        if (pConnInfo && ClientIndex < pConnInfo->MaxClients) {
            ci = 0;
            NetCreateClientInfo(pConnInfo, ClientIndex, &ci);
            port = 0;
            if (!ci) return;
            if (gUDPInterfacePtr) port = gUDPInterfacePtr->Port;
            if (gStreamMediaInterfacePtr) {
                if (gStreamMediaInterfacePtr->NetStreamMediaIsEnabledOnConnection(pConnInfo)) {
                    if (nClients == 1) {
                        if ((*(int (**)(NetTypeConnectionInfo *, int))((char *)gStreamMediaInterfacePtr + 0xC))(pConnInfo, ClientIndex)) return;
                    }
                }
            }
            p = ci;
            pConnInfo->WaitingForInfoCount = nClients - 1;
            pConnInfo->MyClientIndex = ClientIndex;
            *(int *)&p->ClientStatus = 2;
            ErrorCode = 0;
            *(int *)&p->Field14 = 0;
            *(int *)&pConnInfo->pMyClientInfo = (int)p;
            p->Field10 = 0;
            *(int *)&pConnInfo->ConnectStatus = 1;
            FailureReason = 0;
            NetIGetMyExtIP(&extIP);
            NetIGetMyIntIP(&intIP);
            if (rt_comm_linkaddress_isequal(extIP, intIP)) {
                (*(int (**)(void *, void *))(gMsgClientInterfacePtr + 0x3C))(pConnInfo->nMsgConnectionID, &mediusMyAddressList.aAddressList[0].IP);
            }
            NetIGetMyExtIP(&ci->IP);
            {
                NetTypeClientInfo *q = ci;
                q->Port = port;
                q->bConnected = 1;
            }
            if (pConnInfo->ConnectionType == NetConnectionTypeClientListenerTCP) {
                NetISetMyClientReceiveBroadcast(pConnInfo, 1);
            }
        } else {
            if (gStreamMediaInterfacePtr) {
                if (gStreamMediaInterfacePtr->NetStreamMediaIsEnabledOnConnection(pConnInfo)) {
                    gStreamMediaInterfacePtr->pf08(pConnInfo);
                }
            }
            if (pConnInfo) {
                pConnInfo->ConnectStatus = ConnectStatusFailed;
                pConnInfo->MyClientIndex = 0x100;
                pConnInfo->pMyClientInfo = 0;
            }
            FailureReason = 1;
            ErrorCode = (ClientIndex >= pConnInfo->MaxClients) ? 0x1C : 3;
        }
    } else {
        if (gStreamMediaInterfacePtr) {
            if (gStreamMediaInterfacePtr->NetStreamMediaIsEnabledOnConnection(pConnInfo)) {
                gStreamMediaInterfacePtr->pf08(pConnInfo);
            }
        }
        if (pConnInfo) pConnInfo->ConnectStatus = ConnectStatusFailed;
        ErrorCode = 3;
        if (MapMsgClientFailureReason(&FailureReason, Reason)) FailureReason = 1;
    }
    if (pConnInfo->WaitingForInfoCount == 0) {
        if (!(pConnInfo->SystemStatus & 1)) {
            if (!pConnInfo->bTokenSystemStarted) {
                pConnInfo->SystemStatus |= 1;
                pConnInfo->bTokenSystemStarted = 1;
                if (pConnInfo->NetSystemStatusCallback) {
                    memset(&msg, 0, 0x10);
                    msg.status = pConnInfo->SystemStatus;
                    msg.dataC = (int)pConnInfo->NetSystemStatusCallbackData;
                    msg.c = pConnInfo;
                    msg.pad8 = 0;
                    ((void (*)(void *))pConnInfo->NetSystemStatusCallback)(&msg);
                }
            }
        }
    }
    if (pConnInfo->NetLocalConnectCallback) {
        memset(&Data, 0, 0x14);
        Data.ConnectionHandle = pConnInfo;
        if (pConnInfo) Data.ConnectStatus = pConnInfo->ConnectStatus;
        else Data.ConnectStatus = ConnectStatusFailed;
        Data.FailureReason = FailureReason;
        Data.ErrorCode = ErrorCode;
        Data.pUserData = pConnInfo->NetLocalConnectCallbackData;
        pConnInfo->NetLocalConnectCallback(&Data);
        pConnInfo->NetLocalConnectCallback = 0;
        pConnInfo->NetLocalConnectCallbackData = 0;
    }
}

void MEDIUS_DMELOCAL_SECTION(MsgClientDisconnectCallback) MsgClientDisconnectCallback(NetTypeConnectionInfo *pConnInfo)
{
    NetTypeConnectCallbackData Data;

    if (pConnInfo->NetLocalDisconnectCallback) {
        memset(&Data, 0, sizeof(Data));
        Data.ConnectionHandle = pConnInfo;
        pConnInfo->ConnectStatus = ConnectStatusNeedDisconnect;
        Data.ConnectStatus = ConnectStatusNeedDisconnect;
        Data.FailureReason = 1;
        Data.pUserData = pConnInfo->NetLocalDisconnectCallbackData;
        Data.ErrorCode = NetErrorNone;
        pConnInfo->NetLocalDisconnectCallback(&Data);
    }
}

NetErrorCode MEDIUS_DMELOCAL_SECTION(NetSetDefaultConnectParams) NetSetDefaultConnectParams(NetConnectInParams *pParams)
{
    if (!pParams) return NetErrorInvalidArg;
    memset(pParams, 0, sizeof(NetConnectInParams));
    pParams->MaxClients = 256;
    pParams->ConnectionInfo.Type = NetConnectionNone;
    if (gUDPInterfacePtr) {
        pParams->AuxUDPBindPort = gUDPInterfacePtr->Port + 1;
    } else {
        pParams->AuxUDPBindPort = randomMT() % 1000 + 6000;
    }
    pParams->pfLocalConnectCallback = 0;
    pParams->pfLocalDisconnectCallback = 0;
    pParams->pfRemoteClientConnectCallback = 0;
    pParams->pfRemoteClientDisconnectCallback = 0;
    pParams->pfPeerToPeerHostChangeCallback = 0;
    pParams->pHostChangeCallbackData = 0;
    pParams->TokenParams.pfTokenOwnershipNotifyCallback = 0;
    pParams->TokenParams.pTokenOwnershipNotifyCallbackData = 0;
    pParams->bUseTimeBase = 1;
    pParams->TokenParams.bUseToken = 0;
    pParams->SendBufferSize = 0x2000;
    pParams->RecvBufferSize = 0x2000;
    NetSetDefaultStreamMediaParams(pParams->StreamMediaParams);
    pParams->bDefaultSet = 1;
    return NetErrorNone;
}

NetErrorCode MEDIUS_DMELOCAL_SECTION(NetIConnect) NetIConnect(NetConnectInParams *pIn, NetConnectOutParams *pOut)
{
    NetConnectionInfo *pInfo;
    if (pOut == 0) return NetErrorInvalidArg;
    if (pIn->pfLocalConnectCallback == 0) {
        pOut->ErrorCode = NetErrorInvalidArg;
        return NetErrorInvalidArg;
    }
    pOut->ErrorCode = 3;
    pOut->Handle = 1;
    if (pIn == 0) {
        pOut->ErrorCode = NetErrorInvalidArg;
        return NetErrorInvalidArg;
    }
    if (pIn->bDefaultSet == 0) {
        pOut->ErrorCode = 0x26;
        return 0x26;
    }
    if (pIn->bUseTimeBase) {
        if (gbTimebaseEnabled) {
            pOut->ErrorCode = 0x2F;
            return 0x2F;
        }
        rt_timebase_restart();
        gbTimebaseEnabled = 1;
    }
    pInfo = &pIn->ConnectionInfo;
    if (pInfo->Type == NetConnectionTypeClientServerTCP || pInfo->Type == NetConnectionTypeClientServerTCPAuxUDP || pInfo->Type == NetConnectionTypeClientListenerTCP) {
        pOut->ErrorCode = NetConnect_ClientServerTCP(pIn, pInfo, pOut);
    } else if (pInfo->Type == NetConnectionTypePeerToPeerUDP) {
        pOut->ErrorCode = NetConnect_PeerToPeerUDP(pIn, pInfo, pOut);
    } else {
        pOut->ErrorCode = NetErrorInvalidArg;
    }
    return pOut->ErrorCode;
}

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/dme_client/src/DmeLocal", NetConnect_ClientServerTCP);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/dme_client/src/DmeLocal", NetConnect_PeerToPeerUDP);

NetErrorCode MEDIUS_DMELOCAL_SECTION(NetSetDefaultHostPeerToPeerParams) NetSetDefaultHostPeerToPeerParams(NetHostPeerToPeerInParams *pParams)
{
    if (!pParams) return NetErrorInvalidArg;
    memset(pParams, 0, sizeof(NetHostPeerToPeerInParams));
    pParams->MaxClients = 8;
    pParams->TokenParams.pfTokenOwnershipNotifyCallback = 0;
    pParams->TokenParams.pTokenOwnershipNotifyCallbackData = 0;
    pParams->bUseTimeBase = 1;
    pParams->TokenParams.bUseToken = 0;
    pParams->SendBufferSize = 0x2000;
    pParams->RecvBufferSize = 0x2000;
    NetSetDefaultStreamMediaParams(pParams->StreamMediaParams);
    pParams->bDefaultSet = 1;
    return NetErrorNone;
}

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/dme_client/src/DmeLocal", NetIHostPeerToPeer);

NetErrorCode MEDIUS_DMELOCAL_SECTION(NetISetNATServiceAddr) NetISetNATServiceAddr(void *pAddress)
{
    NetErrorCode err = NetErrorInvalidArg;
    if (pAddress) {
        memcpy(mediusNatServiceAddr, pAddress, 0x18);
        err = NetErrorNone;
    }
    return err;
}

NetErrorCode MEDIUS_DMELOCAL_SECTION(NetISetDefaultResolveAddrParams) NetISetDefaultResolveAddrParams(NetResolveAddrInParams *pParams)
{
    NetErrorCode err = NetErrorInvalidArg;
    if (pParams) {
        memset(pParams, 0, 0x20);
        pParams->bDefaultSet = 1;
        err = NetErrorNone;
    }
    return err;
}

typedef struct {
    /* 0x00 */ int bDefaultSet;
    /* 0x04 */ void (*pfCallback)(void *pData);
    /* 0x08 */ NetAddress NATServiceAddr;
} NetResolveAddrIn;
typedef struct {
    /* 0x00 */ int Status;
    /* 0x04 */ NetErrorCode ErrorCode;
} NetResolveAddrOut;
typedef struct {
    /* 0x00 */ int Type;
    /* 0x04 */ NetErrorCode ErrorCode;
    /* 0x08 */ char AddressList[0x30];
    /* 0x38 */ void (*pfCallback)(void *pData);
} NetNatResolveCbData0;
typedef struct {
    /* 0x00 */ RT_LINKADDRESS IP;
    /* 0x08 */ unsigned int Port;
    /* 0x0C */ void (*pfCallback)();
    /* 0x10 */ NetTypeConnectionInfo *pUserData;
} UdpResolveParams;
typedef struct {
    /* 0x00 */ char pad00[0x24];
    /* 0x24 */ int (*pfResolve)(void *Channel, UdpResolveParams *pParams);
} UdpResolveIf;
extern char mediusNatServiceAddr_b[] __asm__("mediusNatServiceAddr");
#define NATCB0 ((NetNatResolveCbData0 *)(mediusNatServiceAddr_b + 0x18))
#define NAT ((NetAddress *)mediusNatServiceAddr)
void udp_resolve_cb(void *pChannel, int Status, RT_LINKADDRESS IP, unsigned int Port, NetTypeConnectionInfo *pConnInfo);

NetErrorCode MEDIUS_DMELOCAL_SECTION(NetIResolveAddr) NetIResolveAddr(NetResolveAddrIn *pIn, NetResolveAddrOut *pOut)
{
    UdpResolveParams p;
    int rt;
    void *t;
    UdpResolveIf *u;

    if (!pOut) return NetErrorInvalidArg;
    pOut->ErrorCode = 0x1E;
    pOut->Status = 1;
    if (!pIn) {
        pOut->ErrorCode = NetErrorInvalidArg;
        return NetErrorInvalidArg;
    }
    if (!pIn->bDefaultSet) {
        pOut->ErrorCode = 0x26;
        return 0x26;
    }
    if (!pIn->pfCallback) goto inval;
    if (D_167F70 && NATCB0->Type && NATCB0->ErrorCode == NetErrorNone) {
        pIn->pfCallback(NATCB0);
        pOut->ErrorCode = NetErrorNone;
        return NetErrorNone;
    }
    if (pIn->NATServiceAddr.AddressType == 3) NetISetNATServiceAddr(&pIn->NATServiceAddr);
    if (NAT->AddressType != 3) {
inval:
        pOut->ErrorCode = NetErrorInvalidArg;
        return NetErrorInvalidArg;
    }
    NATCB0->pfCallback = pIn->pfCallback;
    rt_comm_linkaddress_toint(&p.IP, NAT->Address);
    p.Port = (unsigned short)NAT->Port;
    u = (UdpResolveIf *)gUDPInterfacePtr;
    p.pfCallback = udp_resolve_cb;
    p.pUserData = 0;
    t = gDmeGlobals->f14;
    rt = u->pfResolve(t, &p);
    if (rt != 0 && rt != 0xD2FE) {
        pOut->ErrorCode = NetErrorUDPError;
        return NetErrorUDPError;
    }
    pOut->ErrorCode = NetErrorNone;
    return NetErrorNone;
}

NetErrorCode MEDIUS_DMELOCAL_SECTION(NetSetIncomingClient) NetSetIncomingClient(NetTypeConnectionInfo *pConnInfo, NetIncomingClientInParams *pIn, NetIncomingClientOutParams *pOut)
{
    NetIncomingPeerParams peer;
    RT_LINKADDRESS bin;
    unsigned short port;
    unsigned short vport;
    NetAddressType type;
    unsigned int i;
    NetAddress *pa;

    if (!pOut) return NetErrorInvalidArg;
    pOut->ErrorCode = 0x1E;
    pOut->bIsSet = 1;
    if (!pIn) {
        pOut->ErrorCode = NetErrorInvalidArg;
        return NetErrorInvalidArg;
    }
    if (!pIn->bDefaultSet) {
        pOut->ErrorCode = 0x26;
        return 0x26;
    }
    if (!D_167F70) {
        pOut->ErrorCode = 0x1A;
        return 0x1A;
    }
    memset(&peer, 0, sizeof(peer));
    pa = pIn->aAddressList;
    for (i = 0; i < 2; i++, pa++) {
        NetAddressToBinaryAddress(pa, &type, &bin, &port, &vport);
        switch (type) {
        case NetAddressTypeInternal:
        case NetAddressTypeBinaryInternal:
        case NetAddressTypeBinaryInternalVport:
            peer.Addr[0] = bin;
            peer.Port[0] = port;
            peer.VirtualPort = vport;
            break;
        case NetAddressTypeExternal:
        case NetAddressTypeBinaryExternal:
        case NetAddressTypeBinaryExternalVport:
            peer.Addr[1] = bin;
            peer.Port[1] = port;
            peer.VirtualPort = vport;
            break;
        case NetAddressNone:
        case NetAddressTypeNATService:
        default:
            break;
        }
    }
    if (gP2PInterfacePtr->rt_p2p_incoming_peer(pConnInfo->pP2P, &peer)) {
        pOut->ErrorCode = 0x25;
    } else {
        pOut->ErrorCode = 0;
    }
    return pOut->ErrorCode;
}

NetErrorCode MEDIUS_DMELOCAL_SECTION(NetISetMyClientReceiveBroadcast) NetISetMyClientReceiveBroadcast(NetTypeConnectionInfo *pConnInfo, int bReceive)
{
    NetErrorCode result;

    if (!pConnInfo) return NetErrorInvalidArg;
    if (pConnInfo->ConnectionType != 2) {
        result = NetMapRtError((*(int (**)(void *))(gMsgClientInterfacePtr + 0x40))(pConnInfo->nMsgConnectionID));
        if (result) return result;
    } else {
        if (gP2PInterfacePtr->rt_p2p_receive_broadcasts(pConnInfo->pP2P)) return NetErrorUDPError;
    }
    return NetErrorNone;
}

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/dme_client/src/DmeLocal", func_01EA3B88);

typedef struct { // 0x28
    /* 0x00 */ int Size;
    struct { /* 0x04 */ NetTypeConnectionInfo *pConn; /* 0x08 */ int Error; } Conn[4];
    /* 0x24 */ int Error;
} NetUpdateErrors;
extern void rt_comm_update(void);
NetErrorCode MEDIUS_DMELOCAL_SECTION(NetUpdateAll) NetUpdateAll(int bFlag)
{
    unsigned char i;
    NetErrorCode result = 0;
    NetTypeConnectionInfo *pConn;
    NetErrorCode err;
    int n = sizeof(NetUpdateErrors);

    memset(mediusParseResult, 0, 0x10);
    memset(mediusNetUpdateErrors, 0, n);
    ((NetUpdateErrors *)mediusNetUpdateErrors)->Size = n;
    if (D_167F70) {
        if (bFlag) err = gUDPInterfacePtr->pf68(gDmeGlobals->f14) ? NetErrorUDPError : 0;
        else err = gUDPInterfacePtr->pf64(gDmeGlobals->f14) ? NetErrorUDPError : 0;
        if (err) {
            ((NetUpdateErrors *)mediusNetUpdateErrors)->Error = err;
            return err;
        }
        if (((NetUpdateErrors *)mediusNetUpdateErrors)->Error) result = ((NetUpdateErrors *)mediusNetUpdateErrors)->Error;
    }
    for (i = 0; i < 4; i++) {
        pConn = NetGetConnInfo(i);
        ((NetUpdateErrors *)mediusNetUpdateErrors)->Conn[i].pConn = pConn;
        ((NetUpdateErrors *)mediusNetUpdateErrors)->Conn[i].Error = 0;
        if (pConn) {
            if ((unsigned int)(pConn->ConnectStatus - 1) < 2) {
                if (pConn->ConnectionType != NetConnectionTypePeerToPeerUDP) {
                    err = NetMapRtError((*(int (**)(void *, int))(gMsgClientInterfacePtr + 0x1C))(pConn->nMsgConnectionID, bFlag));
                    if (err) {
                        ((NetUpdateErrors *)mediusNetUpdateErrors)->Conn[i].Error = err;
                        result = err;
                        continue;
                    }
                }
                if (pConn->pP2P && bFlag) {
                    err = gP2PInterfacePtr->rt_p2p_update(pConn->pP2P) ? NetErrorUDPError : 0;
                    if (err) {
                        ((NetUpdateErrors *)mediusNetUpdateErrors)->Conn[i].Error = err;
                        result = err;
                        continue;
                    }
                }
                if (mediusParseResult[i]) {
                    ((NetUpdateErrors *)mediusNetUpdateErrors)->Conn[i].Error = 12;
                    result = 12;
                    continue;
                }
            }
            if (gStreamMediaInterfacePtr) {
                if (gStreamMediaInterfacePtr->NetStreamMediaIsEnabledOnConnection(pConn)) {
                    err = gStreamMediaInterfacePtr->pf00(pConn, bFlag);
                    if (err) {
                        ((NetUpdateErrors *)mediusNetUpdateErrors)->Conn[i].Error = err;
                        result = err;
                    }
                }
            }
        }
    }
    rt_comm_update();
    return result;
}

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/dme_client/src/DmeLocal", func_01EA3E00);

NetErrorCode MEDIUS_DMELOCAL_SECTION(NetIUpdate) NetIUpdate(void)
{
    unsigned int t[2];
    NetErrorCode r;
    NetTypeConnectionInfo *c;
    int e;
    rt_time_get_local(t);
    r = NetUpdateAll(1);
    if (r) return r;
    if (gbTimebaseEnabled) {
        rt_timebase_get_globaltime(&gDmeGlobals->Time);
    }
    if (gObjectInterfacePtr && (c = gObjectInterfacePtr->pConnInfo) && c->ConnectStatus == 1 && c->MyClientIndex < c->MaxClients && gObjectInterfacePtr->bBroadcastUpdateEnabled) {
        gObjectInterfacePtr->pf98();
        gObjectInterfacePtr->pf9C();
    }
    r = NetCheckForPingTimeouts();
    if (r) return r;
    r = NetProcessEchoRequests(1);
    if (r) return r;
    if (gObjectInterfacePtr) {
        e = gObjectInterfacePtr->pfA0();
        if (e) return e;
    }
    r = NetMapRtError(rt_parse_update());
    if (r) return r;
    return NetProcessP2PDisconnect();
}

NetErrorCode MEDIUS_DMELOCAL_SECTION(NetIGetNetUpdateErrors) NetIGetNetUpdateErrors(void *pNetUpdateErrorStruct)
{
    NetErrorCode err = NetErrorBadPointer;
    if (pNetUpdateErrorStruct) {
        memcpy(pNetUpdateErrorStruct, mediusNetUpdateErrors, 0x28);
        err = NetErrorNone;
    }
    return err;
}

typedef struct {
    /* 0x00 */ NetTypeConnectionInfo *ConnectionHandle;
    /* 0x04 */ int Reason;
    /* 0x08 */ NetTypeConnectCallback pfCallback;
    /* 0x0C */ void *pUserData;
} NetDisconnectInParams;
int rt_time_start(RT_TIME_STAMP *ts);
void rt_token_shutdown(void *pTokenSystem);

NetErrorCode MEDIUS_DMELOCAL_SECTION(NetIDisconnect) NetIDisconnect(NetDisconnectInParams *pIn)
{
    NetTypeConnectCallbackData Data;
    NetTypeConnectionInfo *c;
    if (pIn == 0) return NetErrorInvalidArg;
    c = pIn->ConnectionHandle;
    if (c == 0) return NetErrorInvalidArg;
    if (c->bUseTimeBase) {
        gbTimebaseEnabled = 0;
    }
    if (pIn->pfCallback == 0) return NetErrorInvalidArg;
    if (gStreamMediaInterfacePtr) {
        if (gStreamMediaInterfacePtr->NetStreamMediaIsEnabledOnConnection(c)) {
            gStreamMediaInterfacePtr->pf08(c);
        }
    }
    if ((unsigned int)(c->ConnectStatus - 1) < 4) {
        c->ConnectStatus = ConnectStatusDisconnecting;
        if (D_167F70) {
            if (c->ConnectionType == 2) {
                gP2PInterfacePtr->rt_p2p_disconnect(c->pP2P);
                rt_time_start(&c->P2PDisconnectTS);
                c->NetLocalDisconnectCallback = pIn->pfCallback;
                c->NetLocalDisconnectCallbackData = pIn->pUserData;
                c->bWaitP2PDisconnect = 1;
            }
        }
        if (c->ConnectionType != 2) {
            (*(int (**)(void *, int))(gMsgClientInterfacePtr + 0x14))(c->nMsgConnectionID, pIn->Reason);
            c->ConnectStatus = ConnectStatusClosed;
            memset(&Data, 0, sizeof(Data));
            Data.pUserData = pIn->pUserData;
            Data.ConnectionHandle = c;
            Data.ConnectStatus = ConnectStatusClosed;
            Data.FailureReason = 0;
            Data.ErrorCode = NetErrorNone;
            if (D_167F70 && c->pP2P) {
                gP2PInterfacePtr->rt_p2p_disconnect(c->pP2P);
                rt_time_start(&c->P2PDisconnectTS);
                c->NetLocalDisconnectCallback = pIn->pfCallback;
                c->NetLocalDisconnectCallbackData = pIn->pUserData;
                c->bWaitP2PDisconnect = 1;
            } else {
                pIn->pfCallback(&Data);
            }
        }
    }
    if (c->TokenParams.bUseToken) {
        c->TokenParams.bUseToken = 0;
        c->bTokenSystemStarted = 0;
        rt_token_shutdown(&c->pLocalTokenSystem);
    }
    if (c->bWaitP2PDisconnect == 0) {
        NetCleanupConnInfo(c);
    }
    rt_comm_linkaddress_setnull(&gDmeGlobals->HostIP);
    gDmeGlobals->HostPort = 0;
    return NetErrorNone;
}

NetErrorCode MEDIUS_DMELOCAL_SECTION(NetIClose) NetIClose(void)
{
    int i;
    STREAM_MEDIA_INTERFACE *sm;
    medius_UDPInterface *ui;
    NetTypeConnectionInfo *c;
    NetTypeConnectionInfo *c1;
    NetDisablePingIPs();
    if (gObjectInterfacePtr) {
        c1 = gObjectInterfacePtr->pConnInfo;
        if (c1) {
            gObjectInterfacePtr->pf1C(c1);
        }
        gObjectInterfacePtr->pfA4();
        gObjectInterfacePtr->pf58();
        gObjectInterfacePtr->pf60();
        if (gObjectInterfacePtr->pF130) {
            DmeFree(&gObjectInterfacePtr->pF130);
        }
        gObjectInterfacePtr->pfF4();
    }
    rt_parse_shutdown();
    for (i = 0; i < 4;) {
        c = NetGetConnInfo(i++);
        if (c) {
            if (gStreamMediaInterfacePtr) {
                if (gStreamMediaInterfacePtr->NetStreamMediaIsEnabledOnConnection(c)) {
                    sm = gStreamMediaInterfacePtr;
                    sm->pf08(c);
                }
            }
            NetCleanupConnInfo(c);
        }
    }
    NetCleanupClientPingInfoArray();
    if (D_167F70) {
        ui = gUDPInterfacePtr;
        ui->pfDisable();
        D_167F70 = 0;
    }
    if (gMsgClientInterfacePtr) {
        (*(int (**)(void))(gMsgClientInterfacePtr + 0x10))();
    }
    gbTimebaseEnabled = 0;
    return NetErrorNone;
}

NetErrorCode MEDIUS_DMELOCAL_SECTION(NetMapRtError) NetMapRtError(int RtError)
{
    NetErrorCode e;
    switch ((unsigned int)RtError) {
    case 0: e = 0; break;
    case 0xCB21: case 0xCB22: e = 0x1E; break;
    case 2: e = 0x17; break;
    case 3: e = 0xA; break;
    case 4: e = 0x23; break;
    case 5: e = 0x11; break;
    case 0x64: e = 0x16; break;
    case 0xC350: case 0xC351: case 0xC353: case 0xC355: case 0xC356: e = 0x23; break;
    case 0xC357: e = 0x19; break;
    case 0xC358: e = 0xE; break;
    case 0xC359: e = 0x2E; break;
    case 0xC35A: e = 0xC; break;
    case 0xC35B: e = 0x2C; break;
    case 0xC35C: e = 0x2D; break;
    case 0xCB23: e = 0xF; break;
    case 0xCB24: e = 3; break;
    case 0xCB25: e = 0xE; break;
    case 0xCB26: case 0xCB27: case 0xCB2B: e = 0xD; break;
    case 0xCB28: e = 0x22; break;
    case 0xCB29: e = 0x1A; break;
    case 0xCB2A: case 0xCB2C: e = 0x25; break;
    case 0xCB2D: e = 0x10; break;
    case 0xCB2E: e = 2; break;
    case 0xCB2F: e = 0x2B; break;
    case 0xCB30: case 0xCB31: e = 0x20; break;
    default: e = 0x1E; break;
    }
    return e;
}

NetTypeClientPingInfo *MEDIUS_DMELOCAL_SECTION(NetGetClientPingInfo) NetGetClientPingInfo(int ClientIndex)
{
    NetTypeClientPingInfo *p;

    if ((unsigned int)ClientIndex < 256) {
        p = (NetTypeClientPingInfo *)mediusClientPingInfo[ClientIndex];
        if (!p) {
            p = (NetTypeClientPingInfo *)(mediusClientPingInfo[ClientIndex] = DMEmalloc(0x1A0));
        }
        return p;
    }
    return 0;
}

NetErrorCode MEDIUS_DMELOCAL_SECTION(NetCleanupClientPingInfoArray) NetCleanupClientPingInfoArray(void)
{
    int i;
    for (i = 0; i < 256; i++) {
        DmeFree(&mediusClientPingInfo[i]);
    }
    return NetErrorNone;
}

NetTypeConnectionInfo *MEDIUS_DMELOCAL_SECTION(NetGetConnInfo) NetGetConnInfo(unsigned int ConnectionID)
{
    if (ConnectionID < 4) {
        return mediusConnInfoTable[ConnectionID];
    }
    return 0;
}

NetErrorCode MEDIUS_DMELOCAL_SECTION(NetCleanupConnInfo) NetCleanupConnInfo(NetTypeConnectionInfo *pConnInfo)
{
    unsigned int i = 0;
    NetTypeClientInfo *pClientInfo;

    if (pConnInfo->pP2P) {
        gP2PInterfacePtr->rt_p2p_destroy(pConnInfo->pP2P);
        pConnInfo->pP2P = 0;
    }
    for (; i < 256; i++) {
        pClientInfo = NetGetClientInfo(pConnInfo, i);
        if (pClientInfo) memset(pClientInfo, 0, sizeof(NetTypeClientInfo));
    }
    pConnInfo->MyClientIndex = 256;
    pConnInfo->SessionMasterClientIndex = 256;
    pConnInfo->WorldID = -1;
    pConnInfo->ConnectStatus = ConnectStatusClosed;
    pConnInfo->pMyClientInfo = 0;
    pConnInfo->NetRemoteClientConnectCallback = 0;
    pConnInfo->NetRemoteClientConnectCallbackData = 0;
    pConnInfo->NetRemoteClientDisconnectCallback = 0;
    pConnInfo->NetRemoteClientDisconnectCallbackData = 0;
    pConnInfo->NetSystemStatusCallback = 0;
    pConnInfo->NetSystemStatusCallbackData = 0;
    pConnInfo->SystemStatus = 0;
    pConnInfo->WaitingForInfoCount = 0;
    NetDestroyConnInfo(pConnInfo);
    return NetErrorNone;
}

NetTypeConnectionInfo *MEDIUS_DMELOCAL_SECTION(NetCreateConnInfoBare) NetCreateConnInfoBare(void)
{
    return DMEmalloc(0x4AC);
}

NetErrorCode MEDIUS_DMELOCAL_SECTION(NetSetConnInfo) NetSetConnInfo(unsigned int ConnectionID, NetTypeConnectionInfo *pConnInfo)
{
    if (mediusConnInfoTable[ConnectionID] == 0) {
        mediusConnInfoTable[ConnectionID] = pConnInfo;
        return NetErrorNone;
    }
    return NetErrorInvalidArg;
}

NetErrorCode MEDIUS_DMELOCAL_SECTION(NetCreateConnInfo) NetCreateConnInfo(unsigned int nDmeConnectionID, NetTypeConnectionInfo **ppConnInfo)
{
    if (!ppConnInfo) return NetErrorInvalidArg;
    *ppConnInfo = 0;
    if (nDmeConnectionID >= 4) return NetErrorInvalidArg;
    if (!mediusConnInfoTable[nDmeConnectionID]) {
        mediusConnInfoTable[nDmeConnectionID] = NetCreateConnInfoBare();
        if (!mediusConnInfoTable[nDmeConnectionID]) return NetErrorMemory;
        mediusConnInfoTable[nDmeConnectionID]->nDmeConnectionID = nDmeConnectionID;
    }
    *ppConnInfo = mediusConnInfoTable[nDmeConnectionID];
    return NetErrorNone;
}

void MEDIUS_DMELOCAL_SECTION(NetDestroyConnInfoBare) NetDestroyConnInfoBare(NetTypeConnectionInfo *pConnInfo)
{
    DmeFree((void **)&pConnInfo);
}

void MEDIUS_DMELOCAL_SECTION(NetDestroyConnInfo) NetDestroyConnInfo(NetTypeConnectionInfo *pConnInfo)
{
    int i;

    if (pConnInfo) {
        for (i = 0; i < 256; i++) {
            NetDestroyClientInfo(pConnInfo, i);
        }
        DmeFree((void **)&mediusConnInfoTable[pConnInfo->nDmeConnectionID]);
    }
}

NetTypeClientInfo *MEDIUS_DMELOCAL_SECTION(NetGetClientInfo) NetGetClientInfo(NetTypeConnectionInfo *pConnInfo, int ClientIndex)
{
    if (pConnInfo && (unsigned int)ClientIndex < 0x100) {
        return pConnInfo->ppClientInfo[ClientIndex];
    }
    return 0;
}

NetErrorCode MEDIUS_DMELOCAL_SECTION(NetCreateClientInfo) NetCreateClientInfo(NetTypeConnectionInfo *pConnInfo, unsigned int ClientIndex, NetTypeClientInfo **ppClientInfo)
{
    if (!ppClientInfo) return NetErrorInvalidArg;
    *ppClientInfo = 0;
    if (ClientIndex >= 256) return NetErrorInvalidArg;
    if (!pConnInfo) return NetErrorBadPointer;
    if (!pConnInfo->ppClientInfo[ClientIndex]) {
        pConnInfo->ppClientInfo[ClientIndex] = DMEmalloc(sizeof(NetTypeClientInfo));
        if (!pConnInfo->ppClientInfo[ClientIndex]) return NetErrorMemory;
    }
    *ppClientInfo = pConnInfo->ppClientInfo[ClientIndex];
    return NetErrorNone;
}

void MEDIUS_DMELOCAL_SECTION(NetDestroyClientInfo) NetDestroyClientInfo(NetTypeConnectionInfo *pConnInfo, int ClientIndex)
{
    if (pConnInfo) {
        DmeFree((void **)&pConnInfo->ppClientInfo[ClientIndex]);
    }
}

RT_LINKADDRESS MEDIUS_DMELOCAL_SECTION(NetGetServerIpAddress) NetGetServerIpAddress(NetTypeConnectionInfo *pConnInfo)
{
    RT_LINKADDRESS addr;

    rt_comm_linkaddress_setnull(&addr);
    if (pConnInfo != 0) {
        addr = pConnInfo->ServerIP;
    }
    return addr;
}

NetErrorCode MEDIUS_DMELOCAL_SECTION(NetSetServerIpAddress) NetSetServerIpAddress(NetTypeConnectionInfo *pConnInfo, char *ServerIpAddress)
{
    NetErrorCode err = NetErrorInvalidArg;
    if (ServerIpAddress && pConnInfo) {
        rt_comm_linkaddress_toint(&pConnInfo->ServerIP, ServerIpAddress);
        err = NetErrorNone;
    }
    return err;
}

typedef struct { // 0x20
    /* 0x00 */ RT_LINKADDRESS IP;
    /* 0x08 */ unsigned int Port;
    /* 0x0C */ int Field0C;
    /* 0x10 */ void (*pfCallback)(NetErrorCode ErrorCode, char *pIpAddress, void *pUserData);
    /* 0x14 */ unsigned int TimeStamp;
    /* 0x18 */ char pad18[8];
} NetTypeEchoInfo;

extern char sdkMRpcPool[];

NetErrorCode MEDIUS_DMELOCAL_SECTION(NetCheckForPingTimeouts) NetCheckForPingTimeouts(void)
{
    char IpAddress[16];
    unsigned int now;
    unsigned int i;
    NetTypeEchoInfo *e;

    rt_time_get_local(&now);
    e = (NetTypeEchoInfo *)(sdkMRpcPool + 0x18);
    for (i = 0; i < 0x7F; i++, e++) {
        if (e->pfCallback) {
            if ((int)(now - e->TimeStamp - 30000) > 0) {
                rt_comm_linkaddress_toext(IpAddress, e->IP);
                gDmeGlobals->CurrentUDPSource = e->IP;
                gDmeGlobals->CurrentUDPSourcePort = e->Port;
                e->pfCallback(NetErrorTimedOut, IpAddress, 0);
                e->pfCallback = 0;
            }
        }
    }
    return NetErrorNone;
}

NetErrorCode MEDIUS_DMELOCAL_SECTION(NetIsPeerToPeerHost) NetIsPeerToPeerHost(NetTypeConnectionInfo *pConnInfo, int *pIsHost)
{
    unsigned short HostIndex = 0xFFFE;
    unsigned short MyIndex = 0xFFFE;
    int i;

    if (!pIsHost) {
        __asm__(""); // fake match: scheduling
        return NetErrorInvalidArg;
    }
    *pIsHost = 0;
    if (!pConnInfo) {
        i = 0;
        do {
            pConnInfo = NetGetConnInfo(i++);
            if (pConnInfo) {
                if (gP2PInterfacePtr->rt_p2p_get_host_index(pConnInfo->pP2P, &HostIndex)) return NetErrorUDPError;
                if (gP2PInterfacePtr->rt_p2p_get_my_peer_index(pConnInfo->pP2P, &MyIndex)) return NetErrorUDPError;
                if (MyIndex != 0xFFFE && HostIndex == MyIndex) goto host;
            }
        } while (i < 4);
        return NetErrorNone;
    }
    if (gP2PInterfacePtr->rt_p2p_get_host_index(pConnInfo->pP2P, &HostIndex)) return NetErrorUDPError;
    if (gP2PInterfacePtr->rt_p2p_get_my_peer_index(pConnInfo->pP2P, &MyIndex)) return NetErrorUDPError;
    if (MyIndex != 0xFFFE && HostIndex == MyIndex) {
host:
        *pIsHost = 1;
    }
    return NetErrorNone;
}

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/dme_client/src/DmeLocal", func_01EA4B88);

NetErrorCode MEDIUS_DMELOCAL_SECTION(NetProcessEchoRequests) NetProcessEchoRequests(int bNotify)
{
    char IpAddress[16];
    int sent;
    unsigned int elapsed;
    unsigned int i;
    int bCall;
    int status;
    NetTypePingIP *p;
    NetErrorCode r = NetErrorNone;
    if (mediusPingEchoActive) {
        r = NetMapRtError(rt_comm_echo_update());
        if (r == 0) {
        for (i = 0, p = mediusPingIPs; i < 0x100; i++, p++) {
            bCall = 0;
            status = 0;
            rt_comm_linkaddress_toext(IpAddress, p->IP);
            switch (p->State) {
            case 1:
                sent = 0;
                if (rt_comm_echo_send(&sent, p->IP, p->Arg) == 0) {
                    if (sent == 1) {
                        rt_time_get_time_stamp(&p->TS);
                        p->State = 2;
                    }
                }
                break;
            case 2:
                rt_time_elapsed(&p->TS, &elapsed);
                if (elapsed <= 10000) break;
                p->State = 4;
            case 4:
                if (bNotify) {
                    p->Latency = 0;
                    status = 0xE;
                    bCall = 1;
                }
                break;
            case 3:
                if (bNotify) {
                    status = 0;
                    bCall = 1;
                }
                break;
            case 0:
                break;
            default:
                p->State = 0;
                break;
            }
            if (bCall) {
                if (p->pfCallback) {
                    p->pfCallback(status, IpAddress, p->Latency);
                    p->pfCallback = 0;
                }
                p->State = 0;
            }
        }
        r = NetErrorNone;
        }
    }
    return r;
}

NetErrorCode MEDIUS_DMELOCAL_SECTION(NetDisablePingIPs) NetDisablePingIPs(void)
{
    char IpAddress[16];
    unsigned int i;
    NetTypePingIP *pPing;
    NetErrorCode result;
    for (i = 0, pPing = mediusPingIPs; i < 0x100; i++, pPing++) {
        if (pPing->State == 1 || pPing->State == 2) {
            pPing->State = 4;
        }
        if (pPing->State == 4) {
            rt_comm_linkaddress_toext(IpAddress, pPing->IP);
            if (pPing->pfCallback) {
                pPing->pfCallback(NetErrorTimedOut, IpAddress, 0);
                pPing->pfCallback = 0;
            }
            pPing->State = 0;
        }
    }
    if (mediusPingEchoActive) {
        result = NetMapRtError(rt_comm_echo_shutdown());
        if (result) {
            return result;
        }
        mediusPingEchoActive = 0;
    }
    memset(mediusPingIPs, 0, sizeof(mediusPingIPs));
    return NetErrorNone;
}

NetErrorCode MEDIUS_DMELOCAL_SECTION(NetProcessP2PDisconnect) NetProcessP2PDisconnect(void)
{
    NetTypeConnectCallbackData Data;
    unsigned int Elapsed;
    unsigned int i;
    NetTypeConnectionInfo *pConnInfo;

    for (i = 0; i < 4; i++) {
        pConnInfo = NetGetConnInfo(i);
        if (!pConnInfo) continue;
        if (!pConnInfo->bWaitP2PDisconnect) continue;
        rt_time_elapsed(&pConnInfo->P2PDisconnectTS, &Elapsed);
        if (Elapsed > 500) {
            memset(&Data, 0, sizeof(Data));
            pConnInfo->ConnectStatus = ConnectStatusClosed;
            Data.pUserData = pConnInfo->NetLocalDisconnectCallbackData;
            Data.ConnectionHandle = pConnInfo;
            Data.ConnectStatus = ConnectStatusClosed;
            Data.FailureReason = 0;
            Data.ErrorCode = NetErrorNone;
            pConnInfo->NetLocalDisconnectCallback(&Data);
            pConnInfo->bWaitP2PDisconnect = 0;
            if (pConnInfo->TokenParams.bUseToken) rt_token_free_owner(i, pConnInfo->pLocalTokenSystem);
            NetCleanupConnInfo(pConnInfo);
        }
    }
    return NetErrorNone;
}

unsigned char MEDIUS_DMELOCAL_SECTION(NetClientIndexToClientIndexPacket) NetClientIndexToClientIndexPacket(int ClientIndex)
{
    return ClientIndex;
}

NetErrorCode MEDIUS_DMELOCAL_SECTION(NetGetNatService) NetGetNatService(void **ppNatService)
{
    if (!ppNatService) return NetErrorInvalidArg;
    *ppNatService = mediusNatServiceAddr;
    return NetErrorNone;
}

NetErrorCode MEDIUS_DMELOCAL_SECTION(NetConvertTransportFlags) NetConvertTransportFlags(char TransportFlags, unsigned short *pUdpFlags)
{
    if (pUdpFlags == 0) {
        return NetErrorInvalidArg;
    }
    *pUdpFlags = 0;
    if (TransportFlags & 0x10) {
        *pUdpFlags = 0x2000;
    }
    if (TransportFlags & 0x40) {
        *pUdpFlags |= 0x4000;
    }
    if (TransportFlags & 0x80) {
        *pUdpFlags |= 0x1000;
    }
    return NetErrorNone;
}

void MEDIUS_DMELOCAL_SECTION(p2p_connect_cb) p2p_connect_cb(unsigned short PeerIndex, int a1, int Result, NetTypeConnectionInfo *pConnInfo)
{
    if (pConnInfo == 0) return;
    if (pConnInfo->ConnectionType == 2) {
        if (Result == 0 && PeerIndex != 0xFFFE) {
            MyClientConnectsPeerToPeer(pConnInfo, PeerIndex, 1, a1, 0);
            if (gStreamMediaInterfacePtr) {
                if (gStreamMediaInterfacePtr->NetStreamMediaIsEnabledOnConnection(pConnInfo)) {
                    gStreamMediaInterfacePtr->pf20(pConnInfo, PeerIndex);
                }
            }
        } else {
            MyClientConnectsPeerToPeer(pConnInfo, 0x100, 0, 0, 1);
        }
    } else {
        if (gStreamMediaInterfacePtr) {
            if (gStreamMediaInterfacePtr->NetStreamMediaIsEnabledOnConnection(pConnInfo)) {
                if (Result == 0 && PeerIndex != 0xFFFE) {
                    gStreamMediaInterfacePtr->pf20(pConnInfo, PeerIndex);
                } else {
                    gStreamMediaInterfacePtr->pf28(pConnInfo);
                    gStreamMediaInterfacePtr->StreamMediaSendHostQuery(pConnInfo, 0xFFFE);
                }
            }
        }
    }
}

void MEDIUS_DMELOCAL_SECTION(p2p_disconnect_cb) p2p_disconnect_cb(int Result, NetTypeConnectionInfo *pConnInfo)
{
    NetTypeConnectCallbackData Data;

    if (!pConnInfo) return;
    if (pConnInfo->ConnectionType != NetConnectionTypePeerToPeerUDP) return;
    if (!pConnInfo->NetLocalDisconnectCallback) return;
    memset(&Data, 0, sizeof(Data));
    Data.FailureReason = 1;
    Data.ConnectionHandle = pConnInfo;
    pConnInfo->ConnectStatus = ConnectStatusNeedDisconnect;
    Data.ConnectStatus = ConnectStatusNeedDisconnect;
    if (Result == RT_P2P_PEER_TIMEOUT) Data.ErrorCode = NetErrorTimedOut;
    else Data.ErrorCode = NetErrorUDPError;
    Data.pUserData = pConnInfo->NetLocalDisconnectCallbackData;
    pConnInfo->NetLocalDisconnectCallback(&Data);
}

void MEDIUS_DMELOCAL_SECTION(p2p_system_change_cb) p2p_system_change_cb(int SystemStatus, int bIsReady, void *pUserData)
{
    if (pUserData && *(int *)((char *)pUserData + 0x468) == 2) {
        if (bIsReady) {
            *(int *)((char *)pUserData + 0x450) |= SystemStatus;
        } else {
            *(int *)((char *)pUserData + 0x450) &= ~SystemStatus;
        }
    }
}

void MEDIUS_DMELOCAL_SECTION(p2p_host_change_cb) p2p_host_change_cb(unsigned short HostClientIndex, NetTypeConnectionInfo *pConnInfo)
{
    NetPeerToPeerHostChangeData Data;

    if (!pConnInfo) return;
    if (pConnInfo->ConnectionType == NetConnectionTypePeerToPeerUDP) {
        pConnInfo->SystemStatus &= ~1;
        if (gpfHostChangeCallback) {
            memset(&Data, 0, sizeof(Data));
            Data.ConnectionHandle = pConnInfo;
            Data.HostClientIndex = HostClientIndex;
            Data.pUserData = gpHostChangeCallbackData;
            gpfHostChangeCallback(&Data);
        }
    } else if (gStreamMediaInterfacePtr) {
        if (gStreamMediaInterfacePtr->NetStreamMediaIsEnabledOnConnection(pConnInfo))
            gStreamMediaInterfacePtr->StreamMediaSendHostQuery(pConnInfo, HostClientIndex);
    }
}

typedef struct {
    /* 0x00 */ int Type;
    /* 0x04 */ NetErrorCode ErrorCode;
    /* 0x08 */ NetAddressList AddressList;
    /* 0x38 */ void (*pfCallback)(void *pData);
} NetNatResolveCallbackData;

#define NATCB ((NetNatResolveCallbackData *)(mediusNatServiceAddr + 0x18))
extern char mediusNatServiceAddr_b[] __asm__("mediusNatServiceAddr");

void MEDIUS_DMELOCAL_SECTION(udp_resolve_cb) udp_resolve_cb(void *pChannel, int Status, RT_LINKADDRESS IP, unsigned int Port, NetTypeConnectionInfo *pConnInfo)
{
    NetAddress *dst;
    NetIAddress *src;
    unsigned int i;

    if (Status == 0) {
        mediusMyAddressList.aAddressList[0].Port = Port;
        mediusMyAddressList.aAddressList[0].IP = IP;
        if (pConnInfo) {
            if (pConnInfo->pMyClientInfo) {
                pConnInfo->pMyClientInfo->IP = IP;
                pConnInfo->pMyClientInfo->Port = Port;
            }
        }
    }
    NATCB->ErrorCode = Status ? NetErrorUDPError : NetErrorNone;
    NATCB->Type = 1;
    dst = NATCB->AddressList.aAddressList;
    src = mediusMyAddressList.aAddressList;
    for (i = 0; i < 2; i++) {
        dst->AddressType = src->AddressType;
        dst->Port = src->Port;
        rt_comm_linkaddress_toext(dst->Address, src->IP);
        src++;
        dst++;
    }
    ((NetNatResolveCallbackData *)(mediusNatServiceAddr_b + 0x18))->pfCallback(NATCB);
}

void MEDIUS_DMELOCAL_SECTION(p2p_peer_update_cb) p2p_peer_update_cb(unsigned short PeerIndex, unsigned int Event, NetTypeConnectionInfo *pConnInfo)
{
    int ClientIndex;
    if (pConnInfo == 0) return;
    switch (Event) {
    case 0:
        if (pConnInfo->ConnectionType == 2) {
            ClientIndex = -1;
            if (gP2PInterfacePtr->rt_p2p_get_current_address_type(pConnInfo->pP2P, PeerIndex, &ClientIndex)) return;
            if (gP2PInterfacePtr->rt_p2p_get_peer_address(pConnInfo->pP2P, PeerIndex, ClientIndex, &gDmeGlobals->CurrentUDPSource, &gDmeGlobals->CurrentUDPSourcePort)) return;
            pConnInfo->WaitingForInfoCount++;
            RemoteClientConnects(pConnInfo, PeerIndex, gDmeGlobals->CurrentUDPSource, gDmeGlobals->CurrentUDPSourcePort);
        }
        if (gStreamMediaInterfacePtr) {
            if (gStreamMediaInterfacePtr->NetStreamMediaIsEnabledOnConnection(pConnInfo)) {
                gStreamMediaInterfacePtr->pf1C(pConnInfo, PeerIndex, 0);
            }
        }
        break;
    case 1:
    case 2:
        if (pConnInfo->ConnectionType == 2) {
            if (gStreamMediaInterfacePtr) {
                if (gStreamMediaInterfacePtr->NetStreamMediaIsEnabledOnConnection(pConnInfo)) {
                    gStreamMediaInterfacePtr->pf14(pConnInfo, PeerIndex);
                }
            }
            RemoteClientDisconnectEvent(pConnInfo, PeerIndex);
        }
        break;
    }
}

void MEDIUS_DMELOCAL_SECTION(p2p_incoming_data_cb) p2p_incoming_data_cb(unsigned short PeerIndex, unsigned char *pData, unsigned int nDataSize, int bCheckClient, NetTypeConnectionInfo *pConnInfo)
{
    int ClientIndex = -1;

    if (gP2PInterfacePtr->rt_p2p_get_current_address_type(pConnInfo->pP2P, PeerIndex, &ClientIndex)) return;
    if (gP2PInterfacePtr->rt_p2p_get_peer_address(pConnInfo->pP2P, PeerIndex, ClientIndex, &gDmeGlobals->CurrentUDPSource,
                                                  &gDmeGlobals->CurrentUDPSourcePort)) return;
    if (bCheckClient) {
        if (!pConnInfo->ppClientInfo[PeerIndex]) return;
        if (!pConnInfo->ppClientInfo[PeerIndex]->bConnected) return;
    }
    ParseMessageList(NetGetMyWorldID(), pConnInfo, PeerIndex, pData, nDataSize);
}

int MEDIUS_DMELOCAL_SECTION(NetGetMyWorldID) NetGetMyWorldID(void)
{
    if (gObjectInterfacePtr && gObjectInterfacePtr->pConnInfo) {
        return gObjectInterfacePtr->pConnInfo->WorldID;
    }
    return -1;
}

void MEDIUS_DMELOCAL_SECTION(udp_unconnected_data_cb) udp_unconnected_data_cb(void *Channel, RT_LINKADDRESS SourceAddr, unsigned int SourcePort, unsigned char *pData, unsigned int nDataSize)
{
    gDmeGlobals->CurrentUDPSource = SourceAddr;
    gDmeGlobals->CurrentUDPSourcePort = SourcePort;
    ParseMessageList(NetGetMyWorldID(), 0, 0x100, pData, nDataSize);
}

void MEDIUS_DMELOCAL_SECTION(udp_event_cb) udp_event_cb(int Channel, int Connection, int Event, int ErrorCode, void *UserData)
{
    if (gUDPInterfacePtr == 0) {
        return;
    }
    if (Event == 0) {
        gUDPInterfacePtr->pfConnect();
    } else {
        gUDPInterfacePtr->pfData();
    }
}

void MEDIUS_DMELOCAL_SECTION(udp_data_cb) udp_data_cb(int Channel, int Connection, unsigned char *pData, unsigned int nDataSize, unsigned int UserIndex, int bBroadcastData, void *UserData)
{
    if (gUDPInterfacePtr) {
        gUDPInterfacePtr->pfData(Channel, Connection, pData, nDataSize, UserIndex, bBroadcastData, UserData);
    }
}

void MEDIUS_DMELOCAL_SECTION(p2p_broadcast_update_cb) p2p_broadcast_update_cb(unsigned short peerIndex, int bBroadcastsEnabled, void *pUserData)
{
    if (*(int *)((char *)pUserData + 0x468) == 2 && gObjectInterfacePtr != 0 && bBroadcastsEnabled != 0
        && gObjectInterfacePtr->bBroadcastUpdateEnabled != 0 && pUserData != 0) {
        gObjectInterfacePtr->pfBroadcastUpdate(pUserData, peerIndex);
    }
}

void MEDIUS_DMELOCAL_SECTION(MsgClientSystemMessageCallback) MsgClientSystemMessageCallback(void *pUserData, unsigned char severity, int encoding_type, int language_type, int bEndOfMessage, unsigned int msg_len, unsigned char *p_msg)
{
    medius_SystemMessage msg;
    if (gpfSystemMessageCallback) {
        msg.pUserData = pUserData;
        msg.severity = severity;
        msg.encoding_type = encoding_type;
        msg.language_type = language_type;
        msg.bEndOfMessage = bEndOfMessage;
        msg.msg_len = msg_len;
        msg.p_msg = p_msg;
        msg.pUserCallbackData = gpSystemMessageCallbackData;
        gpfSystemMessageCallback(&msg);
    }
}

int MEDIUS_DMELOCAL_SECTION(NetMutexLock) NetMutexLock(void)
{
    if (!gDmeGlobals->bInitialized) return 5;
    return rt_mutex_lock(gDmeGlobals->Mutex, 0);
}

int MEDIUS_DMELOCAL_SECTION(NetMutexUnlock) NetMutexUnlock(void)
{
    return rt_mutex_unlock(gDmeGlobals->Mutex, 0);
}

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/dme_client/src/DmeLocal", func_01EA5820);
