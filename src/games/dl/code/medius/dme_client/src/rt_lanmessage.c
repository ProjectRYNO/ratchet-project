#include "common.h"

#define MEDIUS_LANMSG_SECTION(name) __attribute__((section(".medius_lanmsg_" #name)))

// Retained assembly and compiled functions keep their original retail slots.
#if !defined(M2CTX) && !defined(PERMUTER) && !defined(ALLOW_NONMATCHING)
#undef INCLUDE_ASM
#define INCLUDE_ASM(FOLDER, NAME) \
    __asm__(".section .medius_lanmsg_" #NAME ",\"ax\",@progbits\n" \
            ".set noat\n.set noreorder\n" \
            ".include \"" FOLDER "/" #NAME ".s\"\n" \
            ".set reorder\n.set at\n.text\n")
#endif

typedef struct {
    /* 0x00 */ char pad00[0xA8];
    /* 0xA8 */ void *pData;
    /* 0xAC */ void *pUser;
} LAN_MESSAGE;
typedef struct {
    int v;
} __attribute__((packed)) LAN_UNALIGNED_INT;
typedef struct {
    /* 0x00 */ LAN_UNALIGNED_INT Size;
    /* 0x04 */ LAN_MESSAGE Msg;
} __attribute__((packed)) LAN_WIRE_MESSAGE;
typedef struct {
    LAN_MESSAGE Msg;
    LAN_UNALIGNED_INT Size;
} LAN_LOCAL_MESSAGE;
typedef struct {
    /* 0x00 */ void (*pTextHandler)(LAN_MESSAGE *pMessage);
    /* 0x04 */ void *pTextUser;
    /* 0x08 */ void (*pRawHandler)(LAN_MESSAGE *pMessage);
    /* 0x0C */ void *pRawUser;
} LAN_MESSAGE_HANDLERS;
extern LAN_MESSAGE_HANDLERS gLANMessage;

int MEDIUS_LANMSG_SECTION(LANTextMessageHandler) LANTextMessageHandler(unsigned int a0, unsigned int a1, unsigned int a2, LAN_WIRE_MESSAGE *pMsg)
{
    LAN_LOCAL_MESSAGE local;

    local.Size = pMsg->Size;
    local.Msg = pMsg->Msg;
    if (gLANMessage.pTextHandler) {
        local.Msg.pData = pMsg + 1;
        local.Msg.pUser = gLANMessage.pTextUser;
        gLANMessage.pTextHandler(&local.Msg);
    }
    return local.Size.v;
}

int MEDIUS_LANMSG_SECTION(LANRawMessageHandler) LANRawMessageHandler(unsigned int a0, unsigned int a1, unsigned int a2, LAN_WIRE_MESSAGE *pMsg)
{
    LAN_LOCAL_MESSAGE local;

    local.Size = pMsg->Size;
    local.Msg = pMsg->Msg;
    if (gLANMessage.pRawHandler) {
        local.Msg.pData = pMsg + 1;
        local.Msg.pUser = gLANMessage.pRawUser;
        gLANMessage.pRawHandler(&local.Msg);
    }
    return local.Size.v;
}
