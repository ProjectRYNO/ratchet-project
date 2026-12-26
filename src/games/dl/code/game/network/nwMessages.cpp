// GAME_EXTRA_FLAGS: -G0
#include "common.h"
#include "game_section.h"
#include "nw.h"

typedef s32 (*tNW_MessageHandler)(HDME ConnectionIndex, s32 WorldID, s32 SourceClientIndex, void *MessageData);

extern u32 g_NetMessageIdAll[19] __asm__("D_002120F8");
extern tNW_MessageHandler g_RegisteredMessageHandler[19] __asm__("D_212148");
extern s32 NetRegisterApplicationMessage(u32 *messageId, tNW_MessageHandler handler) __asm__("NetRegisterApplicationMessage");

#define DEFINE_DISPATCHER(index, section, callback) \
s32 nwMessageDispatcher##index(HDME ConnectionIndex, s32 WorldID, s32 SourceClientIndex, void *MessageData) __asm__(#section); \
GAME_SECTION(section) s32 nwMessageDispatcher##index(HDME ConnectionIndex, s32 WorldID, s32 SourceClientIndex, void *MessageData) { \
	u8 clientIndex = g_nwInfo.m_ClientIndexRemapper[SourceClientIndex]; \
	s32 result; \
	if (clientIndex < 10) { \
		g_nwInfo.m_LastPacketReceived[clientIndex] = g_nwInfo.NetFrameTime; \
	} \
	result = -1; \
	if (callback != 0) { \
		result = callback(ConnectionIndex, WorldID, SourceClientIndex, MessageData); \
	} \
	return result; \
}

DEFINE_DISPATCHER(0, FUN_0015dfd8, g_RegisteredMessageHandler[0])
DEFINE_DISPATCHER(1, FUN_0015e038, g_RegisteredMessageHandler[1])
DEFINE_DISPATCHER(2, FUN_0015e098, g_RegisteredMessageHandler[2])
DEFINE_DISPATCHER(3, FUN_0015e0f8, g_RegisteredMessageHandler[3])
DEFINE_DISPATCHER(4, FUN_0015e158, g_RegisteredMessageHandler[4])

GAME_SECTION(FUN_0015e1b8) s32 nwMessageDispatcher5(HDME ConnectionIndex, s32 WorldID, s32 SourceClientIndex, void *MessageData) {
	u8 clientIndex = g_nwInfo.m_ClientIndexRemapper[SourceClientIndex];
	s32 result;

	if (clientIndex < 10) {
		g_nwInfo.m_LastPacketReceived[clientIndex] = g_nwInfo.NetFrameTime;
	}
	result = -1;
	if (g_RegisteredMessageHandler[5] != 0) {
		result = g_RegisteredMessageHandler[5](ConnectionIndex, WorldID, SourceClientIndex, MessageData);
	}
	return result;
}

DEFINE_DISPATCHER(6, FUN_0015e218, g_RegisteredMessageHandler[6])
DEFINE_DISPATCHER(7, FUN_0015e278, g_RegisteredMessageHandler[7])
DEFINE_DISPATCHER(8, FUN_0015e2d8, g_RegisteredMessageHandler[8])

GAME_SECTION(FUN_0015e338) s32 nwMessageDispatcher9(HDME ConnectionIndex, s32 WorldID, s32 SourceClientIndex, void *MessageData) {
	u8 clientIndex = g_nwInfo.m_ClientIndexRemapper[SourceClientIndex];
	s32 result;

	if (clientIndex < 10) {
		g_nwInfo.m_LastPacketReceived[clientIndex] = g_nwInfo.NetFrameTime;
		g_nwInfo.m_LastUdpPacketReceived[clientIndex] = g_nwInfo.NetFrameTime;
		g_nwInfo.m_LastUdpPacketReceivedFromAnyone = g_nwInfo.NetFrameTime;
	}
	result = -1;
	if (g_RegisteredMessageHandler[9] != 0) {
		result = g_RegisteredMessageHandler[9](ConnectionIndex, WorldID, SourceClientIndex, MessageData);
	}
	return result;
}

DEFINE_DISPATCHER(10, FUN_0015e3b8, g_RegisteredMessageHandler[10])
DEFINE_DISPATCHER(11, FUN_0015e418, g_RegisteredMessageHandler[11])
DEFINE_DISPATCHER(12, FUN_0015e478, g_RegisteredMessageHandler[12])
DEFINE_DISPATCHER(13, FUN_0015e4d8, g_RegisteredMessageHandler[13])
DEFINE_DISPATCHER(14, FUN_0015e538, g_RegisteredMessageHandler[14])
DEFINE_DISPATCHER(15, FUN_0015e598, g_RegisteredMessageHandler[15])
DEFINE_DISPATCHER(16, FUN_0015e5f8, g_RegisteredMessageHandler[16])
DEFINE_DISPATCHER(17, FUN_0015e658, g_RegisteredMessageHandler[17])
DEFINE_DISPATCHER(18, FUN_0015e6b8, g_RegisteredMessageHandler[18])

GAME_SECTION(nwRegisterMessages) s32 nwRegisterMessages(void) {
	if (NetRegisterApplicationMessage(&g_NetMessageIdAll[0], nwMessageDispatcher0) != 0) {
		return 1;
	}
	if (NetRegisterApplicationMessage(&g_NetMessageIdAll[1], nwMessageDispatcher1) != 0) {
		return 1;
	}
	if (NetRegisterApplicationMessage(&g_NetMessageIdAll[2], nwMessageDispatcher2) != 0) {
		return 1;
	}
	if (NetRegisterApplicationMessage(&g_NetMessageIdAll[3], nwMessageDispatcher3) != 0) {
		return 1;
	}
	if (NetRegisterApplicationMessage(&g_NetMessageIdAll[4], nwMessageDispatcher4) != 0) {
		return 1;
	}
	if (NetRegisterApplicationMessage(&g_NetMessageIdAll[5], nwMessageDispatcher5) != 0) {
		return 1;
	}
	if (NetRegisterApplicationMessage(&g_NetMessageIdAll[6], nwMessageDispatcher6) != 0) {
		return 1;
	}
	if (NetRegisterApplicationMessage(&g_NetMessageIdAll[7], nwMessageDispatcher7) != 0) {
		return 1;
	}
	if (NetRegisterApplicationMessage(&g_NetMessageIdAll[8], nwMessageDispatcher8) != 0) {
		return 1;
	}
	if (NetRegisterApplicationMessage(&g_NetMessageIdAll[9], nwMessageDispatcher9) != 0) {
		return 1;
	}
	if (NetRegisterApplicationMessage(&g_NetMessageIdAll[10], nwMessageDispatcher10) != 0) {
		return 1;
	}
	if (NetRegisterApplicationMessage(&g_NetMessageIdAll[11], nwMessageDispatcher11) != 0) {
		return 1;
	}
	if (NetRegisterApplicationMessage(&g_NetMessageIdAll[12], nwMessageDispatcher12) != 0) {
		return 1;
	}
	if (NetRegisterApplicationMessage(&g_NetMessageIdAll[13], nwMessageDispatcher13) != 0) {
		return 1;
	}
	if (NetRegisterApplicationMessage(&g_NetMessageIdAll[14], nwMessageDispatcher14) != 0) {
		return 1;
	}
	if (NetRegisterApplicationMessage(&g_NetMessageIdAll[15], nwMessageDispatcher15) != 0) {
		return 1;
	}
	if (NetRegisterApplicationMessage(&g_NetMessageIdAll[16], nwMessageDispatcher16) != 0) {
		return 1;
	}
	if (NetRegisterApplicationMessage(&g_NetMessageIdAll[17], nwMessageDispatcher17) == 0) {
		return NetRegisterApplicationMessage(&g_NetMessageIdAll[18], nwMessageDispatcher18) != 0;
	}
	return 1;
}
