#include "common.h"
#include "game_section.h"
#include "nw.h"

extern tNW_MGCL_Data g_nwMGCL __asm__("D_173A30");
extern unsigned char g_MGCLSessionKeySeed[] __asm__("D_21E018");
extern s32 Level __asm__("Level");

extern void *memset(void *, s32, u32) __asm__("memset");
extern s32 NetUpdate(void) __asm__("NetUpdate");

void nwMGCL_Set_MediusWorldID(s32 val) __asm__("nwMGCL_Set_MediusWorldID");
s32 nwMGCL_Get_MediusWorldID(void) __asm__("nwMGCL_Get_MediusWorldID");
void nwMGCL_Set_WorldStatus(MediusWorldStatus value) __asm__("nwMGCL_Set_WorldStatus");
MediusWorldStatus nwMGCL_Get_WorldStatus(void) __asm__("nwMGCL_Get_WorldStatus");
s32 nwMGCL_Initialize_Module(s16 maxWorlds, s16 maxPlayersPerWorld, s32 disableSecurity) __asm__("nwMGCL_Initialize_Module");
MGCL_ERROR_CODE nwMGCL_Initialize_API(s32 disableSecurity) __asm__("nwMGCL_Initialize_API");
u8 nwMGCL_Connected(void) __asm__("nwMGCL_Connected");
MGCL_ERROR_CODE nwMGCL_Update(void) __asm__("nwMGCL_Update");
MGCL_ERROR_CODE nwMGCL_Startup(void) __asm__("nwMGCL_Startup");
MGCL_ERROR_CODE nwMGCL_Shutdown(void) __asm__("nwMGCL_Shutdown");
u8 nwMGCL_AmICurrentHost(void) __asm__("nwMGCL_AmICurrentHost");
void nwMGCL_SetAsCurrentHost(u8 val) __asm__("nwMGCL_SetAsCurrentHost");
u8 nwMGCL_IsConnected(void) __asm__("nwMGCL_IsConnected");

GAME_SECTION(nwMGCL_Set_MediusWorldID) void nwMGCL_Set_MediusWorldID(s32 val) {
    g_nwMGCL.m_MediusWorldID = val;
}

GAME_SECTION(nwMGCL_Get_MediusWorldID) s32 nwMGCL_Get_MediusWorldID(void) {
    return g_nwMGCL.m_MediusWorldID;
}

JUNK_ASM(func_00161138,
	"\tsw $4,0xC0($2)\n"
	"\tnop\n"
	"\tlw $2,0xC8($3)\n"
);

GAME_SECTION(nwMGCL_Set_WorldStatus) void nwMGCL_Set_WorldStatus(MediusWorldStatus value) {
    g_nwMGCL.m_WorldStatus = value;
}

GAME_SECTION(nwMGCL_Get_WorldStatus) MediusWorldStatus nwMGCL_Get_WorldStatus(void) {
    return g_nwMGCL.m_WorldStatus;
}

GAME_SECTION(nwMGCL_Initialize_Module) s32 nwMGCL_Initialize_Module(s16 maxWorlds, s16 maxPlayersPerWorld, s32 disableSecurity) {
    memset(&g_nwMGCL, 0, 0x188);
    g_nwMGCL.m_bSecurityDisabled = disableSecurity;
    g_nwMGCL.serverReport.MaxWorlds = maxWorlds;
    g_nwMGCL.serverReport.MaxPlayersPerWorld = maxPlayersPerWorld;
    g_nwMGCL.m_MGCLSessionKey[0] = g_MGCLSessionKeySeed[0];
    g_nwMGCL.m_bDone_MGCLConnect1_MAS = 0;
    g_nwMGCL.m_bDone_MGCLConnect2_MPS = 0;
    g_nwMGCL.m_bDone_MGCLSessionBegin = 0;
    g_nwMGCL.m_bDone_MGCLSessionEnd = 0;
    g_nwMGCL.m_bDone_MGCLAuthenticationSend = 0;
    g_nwMGCL.m_bMGCL_CurrentHost = 0;
    g_nwMGCL.m_bMGCL_Connected = 0;
    g_nwMGCL.m_iDone_MGCLCreateGameOnSelf = 0;
    g_nwMGCL.m_iDone_MGCLEndGameOnSelf = 0;
    g_nwMGCL.m_HostServer0_IP[0] = 0;
    g_nwMGCL.m_HostServer0_Port[0] = 0;
    g_nwMGCL.m_HostServer1_IP[0] = 0;
    g_nwMGCL.m_HostServer1_Port[0] = 0;
    g_nwMGCL.m_HostServer_WorldID = -1;
    g_nwMGCL.m_timerStarted = 0;
    g_nwMGCL.m_MediusWorldID = -1;
    g_nwMGCL.m_WorldStatus = WorldInactive;
    g_nwMGCL.serverReport.SessionKey[0] = 0;
    g_nwMGCL.serverReport.ActiveWorldCount = 0;
    g_nwMGCL.serverReport.TotalActivePlayers = 0;
    return 1;
}

GAME_SECTION(nwMGCL_Initialize_API) MGCL_ERROR_CODE nwMGCL_Initialize_API(s32 disableSecurity) {
    if (nwMGCL_Initialize_Module(1, 0xA, disableSecurity) == 0) {
        g_nwMGCL.m_bMGCL_API_Initialized = 1;
    }
    return MGCL_SUCCESS;
}

GAME_SECTION(nwMGCL_Connected) u8 nwMGCL_Connected(void) {
    return g_nwMGCL.m_bMGCL_Connected;
}

GAME_SECTION(nwMGCL_Update) MGCL_ERROR_CODE nwMGCL_Update(void) {
    if (Level > 0 && (u32)(Level - 0x29) >= 0x28U && Level != 0x1A0A && Level != 0x25EC) {
        g_nwInfo.m_LastMGCLError = MGCL_SUCCESS;
    } else {
        g_nwInfo.m_LastMGCLError = (NetUpdate() == 0) ? MGCL_SUCCESS : MGCL_UNSUCCESSFUL;
    }
    return (MGCL_ERROR_CODE)g_nwInfo.m_LastMGCLError;
}

GAME_SECTION(nwMGCL_Startup) MGCL_ERROR_CODE nwMGCL_Startup(void) {
    g_nwMGCL.m_bMGCL_Connected = 1;
    return MGCL_SUCCESS;
}

GAME_SECTION(nwMGCL_Shutdown) MGCL_ERROR_CODE nwMGCL_Shutdown(void) {
    g_nwMGCL.m_bMGCL_Connected = 0;
    return MGCL_SUCCESS;
}

GAME_SECTION(nwMGCL_AmICurrentHost) u8 nwMGCL_AmICurrentHost(void) {
    return g_nwMGCL.m_bMGCL_CurrentHost;
}

GAME_SECTION(nwMGCL_SetAsCurrentHost) void nwMGCL_SetAsCurrentHost(u8 val) {
    g_nwMGCL.m_bMGCL_CurrentHost = val;
}

GAME_SECTION(nwMGCL_IsConnected) u8 nwMGCL_IsConnected(void) {
    return g_nwMGCL.m_bMGCL_Connected;
}
