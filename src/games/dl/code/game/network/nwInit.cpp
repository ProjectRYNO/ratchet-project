#include "common.h"
#include "game_section.h"
#include "types.h"
#include "nw.h"

typedef struct mallinfo {
    /* 0x00 */ int arena;
    /* 0x04 */ int ordblks;
    /* 0x08 */ int smblks;
    /* 0x0c */ int hblks;
    /* 0x10 */ int hblkhd;
    /* 0x14 */ int usmblks;
    /* 0x18 */ int fsmblks;
    /* 0x1c */ int uordblks;
    /* 0x20 */ int fordblks;
    /* 0x24 */ int keepcost;
} MallInfo;

typedef struct NMS NMS;
typedef NMS *HNMS;

s32 _nwMemUsed __asm__("D_21DFC8") GAME_GP_DATA = 0;
extern tNW_DownloadedTweaks s_dlTweaksDefault __asm__("D_1720D0");
extern stAudioInfo gstAudioInfoData __asm__("D_2120D0");
extern HNMS gpstNellyMoser __asm__("gpstNellyMoser");

extern HNMS nmsCreate(void) __asm__("nmsCreate");
extern void nmsDestroy(HNMS) __asm__("nmsDestroy");
extern s32 nwInitAudioInfoData(stAudioInfo *) __asm__("nwInitAudioInfoData");
extern s32 AppInitAudio(void) __asm__("AppInitAudio");
extern s32 AppShutdownAudio(void) __asm__("AppShutdownAudio");
extern s32 VoiceInit(void) __asm__("VoiceInit");
extern void VoiceShutdown(void) __asm__("VoiceShutdown");
extern void *memset(void *, s32, s32) __asm__("memset");
extern void *malloc(s32) __asm__("malloc");
extern void *realloc(void *, s32) __asm__("realloc");
extern void free(void *) __asm__("free");
extern void mallinfo(MallInfo *) __asm__("mallinfo");
extern s32 nwInitializeSCERT(void) __asm__("nwInitializeSCERT");
extern s32 nwRegisterAll(void) __asm__("nwRegisterAll");
extern s32 nwDisconnect(void) __asm__("nwDisconnect");
extern void nwResetNetErrors(void) __asm__("nwResetNetErrors");
extern void nwDisableGleamingTheCube(void) __asm__("nwDisableGleamingTheCube");
extern void nwGameOverObjectCleanUp(void) __asm__("nwGameOverObjectCleanUp");
extern s32 NetGetMyIpAddress(void *) __asm__("NetGetMyIpAddress");
extern void nwClearBlockedPlayers(void) __asm__("nwClearBlockedPlayers");
extern s32 NetClose(void) __asm__("NetClose");
extern s32 Level __asm__("Level");
extern void srand(s32) __asm__("srand");
extern s32 rand(void) __asm__("rand");
extern s32 NetSetDefaultNetUsePeerToPeerInParams(NetUsePeerToPeerInParams *) __asm__("NetSetDefaultNetUsePeerToPeerInParams");
extern s32 NetSetDefaultNetUseObjectsInParams(NetUseObjectsInParams *) __asm__("NetSetDefaultNetUseObjectsInParams");
extern s32 NetUseDme(void) __asm__("NetUseDme");
extern s32 NetUseRTMessage(void) __asm__("FUN_01ec3408");
extern s32 NetUsePeerToPeer(NetUsePeerToPeerInParams *) __asm__("NetUsePeerToPeer");
extern s32 NetUseCrypt(void) __asm__("NetUseCrypt");
extern s32 NetUseObjects(NetUseObjectsInParams *) __asm__("NetUseObjects");
extern s32 NetUseCommInet(void) __asm__("NetUseCommInet");
extern s32 NetUseStreamMedia(void) __asm__("NetUseStreamMedia");
extern s32 NetRegisterMemoryCallbacks(NetMemoryCallbackParams *) __asm__("NetRegisterMemoryCallbacks");
extern s32 NetSetDefaultInitializeParams(NetInitializeInParams *) __asm__("NetSetDefaultInitializeParams");
extern s32 KM_GetSoftwareKeyPair(char *, char *) __asm__("KM_GetSoftwareKeyPair");
extern s32 KM_GetSoftwareID(void) __asm__("KM_GetSoftwareID");
extern s32 NetInitialize(NetInitializeInParams *, NetInitializeOutParams *) __asm__("NetInitialize");
extern void NetSetHeartbeatInterval(s32) __asm__("NetSetHeartbeatInterval");
extern void rt_udp_enable_unexpected_port(s32) __asm__("rt_udp_enable_unexpected_port");
extern void nwSystemMessageCallback(void *) __asm__("nwSystemMessageCallback");

#define eNW_STATE_INTERFACEUP 3
#define eNW_STATE_LIBINITED 4
#define eNW_STATE_NETREGISTERED 5

static __inline__ s32 read_cycles(void) {
    unsigned int count;
    __asm__ __volatile__("mfc0 %0, $9" : "=r"(count));
    __asm__ __volatile__("sync.p");
    return count;
}

s32 nwLibInit(void) __asm__("nwLibInit");
GAME_SECTION(nwLibInit) s32 nwLibInit(void) {
    s32 i;

    gpstNellyMoser = nmsCreate();
    nwInitAudioInfoData(&gstAudioInfoData);
    if (AppInitAudio() != 0) {
        return 1;
    }
    VoiceInit();
    g_nwInfo.UniqueIdCnt = 1;
    g_nwInfo.MyConnectionIndex = 0;
    g_nwInfo.NumClients = 0;
    g_nwInfo.superCheat = 0;
    g_nwInfo.newSessionMaster = 0;
    g_nwInfo.DLTweaks = s_dlTweaksDefault;
    g_nwInfo.fastNwUpdate = 0;
    g_nwInfo.m_bFlag1681 = 0;
    for (i = 0; i < 10; i++) {
        g_nwInfo.sendMessageToPlayerClient[i] = -1;
        g_nwInfo.playerHasBeenDeleted[i] = 0;
        g_nwInfo.deletedPlayerName[i][0] = 0;
        g_nwInfo.deletedPlayerTeam[i] = 0xFF;
        g_nwInfo.deletedPlayerAccountId[i] = -1;
    }
    g_nwInfo.receivedMessage = 0;
    memset(g_nwInfo.SystemMessageQueue, 0, sizeof(g_nwInfo.SystemMessageQueue));
    if (nwInitializeSCERT() == 0) {
        g_nwInfo.State = eNW_STATE_LIBINITED;
        if (nwRegisterAll() == 0) {
            nwDisableGleamingTheCube();
            nwGameOverObjectCleanUp();
            NetGetMyIpAddress(g_nwInfo.MyIp);
            g_nwInfo.m_bVoiceEnabled = 0;
            g_nwInfo.State = eNW_STATE_NETREGISTERED;
            nwClearBlockedPlayers();
            return 0;
        }
    }
    return 1;
}

void nwResetNetErrors(void) __asm__("nwResetNetErrors");
GAME_SECTION(nwResetNetErrors) void nwResetNetErrors(void) {
    g_nwInfo.m_LastNetError = NetErrorNone;
    g_nwInfo.m_LastMediusError = 0;
    g_nwInfo.m_LastMGCLError = 0;
}

s32 nwShutdown(void) __asm__("nwShutdown");
GAME_SECTION(nwShutdown) s32 nwShutdown(void) {
    VoiceShutdown();
    AppShutdownAudio();
    nmsDestroy(gpstNellyMoser);
    gpstNellyMoser = 0;
    nwResetNetErrors();
    nwDisableGleamingTheCube();
    if (g_nwInfo.MyConnectionIndex != 0) {
        nwDisconnect();
        g_nwInfo.MyConnectionIndex = 0;
        g_nwInfo.UniqueIdCnt = 1;
        g_nwInfo.NumLocalPlayers = 1;
    }
    if (g_nwInfo.State > 3) {
        g_nwInfo.State = eNW_STATE_INTERFACEUP;
    }
    g_nwInfo.SessionMaster = 0;
    g_nwInfo.newSessionMaster = 0;
    g_nwInfo.m_bFlag1681 = 0;
    return NetClose() != 0;
}

void *nwMalloc(s32 size) __asm__("nwMalloc");
GAME_SECTION(nwMalloc) void *nwMalloc(s32 size) {
    MallInfo info;

    mallinfo(&info);
    _nwMemUsed = info.uordblks + size;
    return malloc(size);
}

void *nwRealloc(void *blockptr, s32 size) __asm__("nwRealloc");
GAME_SECTION(nwRealloc) void *nwRealloc(void *blockptr, s32 size) {
    MallInfo info;
    void *result;

    result = realloc(blockptr, size);
    mallinfo(&info);
    _nwMemUsed = info.uordblks;
    return result;
}

void nwFree(void *blockptr) __asm__("nwFree");
GAME_SECTION(nwFree) void nwFree(void *blockptr) {
    MallInfo info;

    free(blockptr);
    mallinfo(&info);
    _nwMemUsed = info.uordblks;
}

void *operatorNew(u32 size, void *block) __asm__("operator.new");
GAME_SECTION(operator.new) void *operatorNew(u32 size, void *block) {
    return block;
}

s32 nwInitAudioInfoData(stAudioInfo *info) __asm__("nwInitAudioInfoData");
GAME_SECTION(nwInitAudioInfoData) s32 nwInitAudioInfoData(stAudioInfo *info) {
    if (info == 0) {
        return 1;
    }
    info->iAudioType = 1;
    info->eAudioRecordingState = 0;
    info->bAudioPlaying = 0;
    info->iClientIndexPlaying = 0;
    info->iTickRecord = 0;
    info->iJoinedChannel = 0;
    info->bAudioObjectCreated = 0;
    info->iAudioObjectIndex = 0;
    info->iMyClientIndex = 0;
    info->pstSharedAudioControlObject = 0;
    return 0;
}

JUNK_ASM(func_0015DB78,
	"\taddiu $29,$29,0x10\n"
);

void nwBuiltinDelete(void *block) __asm__("__builtin_delete");
GAME_SECTION(__builtin_delete) void nwBuiltinDelete(void *block) {
    nwFree(block);
}

JUNK_ASM(func_0015DBA8,
	"\taddiu $29,$29,0x10\n"
	"\tnop\n"
	"\taddiu $29,$29,0x10\n"
);

s32 nwInitializeSCERT(void) __asm__("nwInitializeSCERT");
GAME_SECTION(nwInitializeSCERT) s32 nwInitializeSCERT(void) {
    NetUsePeerToPeerInParams nup2pip;
    NetUseObjectsInParams nuoip;
    NetMemoryCallbackParams nmcp;
    NetInitializeInParams initIn;
    NetInitializeOutParams initOut;
    RSA_KEYPAIR keyPair;
    s32 state = Level;
    RSA_KEYPAIR *pKeyPair;

    if (state <= 0 || (state >= 0x29 && state < 0x51) || state == 0x1A0A || state == 0x25EC) {
        srand(read_cycles());
        g_nwInfo.myUDPBindPort = rand() % 500 + 6000;
        NetSetDefaultNetUsePeerToPeerInParams(&nup2pip);
        nup2pip.bEnableLANBroadcastComms = 0;
        NetSetDefaultNetUseObjectsInParams(&nuoip);
        nuoip.MaxStructures = 8;
        nuoip.MaxFieldsPerStructure = 0x20;
        nuoip.MaxObjects = 0x40;
        nuoip.MaxDataStreamTypes = 0x10;
        nuoip.MaxDataStreams = 0x40;
        NetUseDme();
        NetUseRTMessage();
        NetUsePeerToPeer(&nup2pip);
        NetUseCrypt();
        NetUseObjects(&nuoip);
        NetUseCommInet();
        NetUseStreamMedia();
        nmcp.pfMallocCallback = nwMalloc;
        nmcp.pfReallocCallback = nwRealloc;
        nmcp.pfFreeCallback = nwFree;
        NetRegisterMemoryCallbacks(&nmcp);
        memset(&initIn, 0, sizeof(initIn));
        memset(&initOut, 0, sizeof(initOut));
        NetSetDefaultInitializeParams(&initIn);
        KM_GetSoftwareKeyPair((char *)&keyPair.publicKey, (char *)&keyPair.privateKey);
        initIn.ApplicationID = KM_GetSoftwareID();
        pKeyPair = g_nwInfo.m_bUseEncryption ? &keyPair : 0;
        initIn.pLocalKeyPair = pKeyPair;
        initIn.pApplicationKeyPair = pKeyPair;
        initIn.pfSystemMessageCallback = nwSystemMessageCallback;
        initIn.ConnectivityType = NetConnectivityInternet;
        if (NetInitialize(&initIn, &initOut) != 0) {
            return 1;
        }
        NetSetHeartbeatInterval(3000);
        rt_udp_enable_unexpected_port(1);
    }
    return 0;
}

extern int nwRegisterMessages(...) __asm__("nwRegisterMessages");
extern int nwRegisterObjects(...) __asm__("nwRegisterObjects");

int nwRegisterAll(void) __asm__("nwRegisterAll");
GAME_SECTION(nwRegisterAll) int nwRegisterAll(void) {
    int result = nwRegisterMessages();
    if (result == 0) {
        result = nwRegisterObjects();
    }
    return result;
}
