#include "common.h"

#define MEDIUS_UDPMGR_SECTION(name) __attribute__((section(".medius_udpmgr_" #name)))

// Retained assembly and compiled functions keep their original retail slots.
#if !defined(M2CTX) && !defined(PERMUTER) && !defined(ALLOW_NONMATCHING)
#undef INCLUDE_ASM
#define INCLUDE_ASM(FOLDER, NAME) \
    __asm__(".section .medius_udpmgr_" #NAME ",\"ax\",@progbits\n" \
            ".set noat\n.set noreorder\n" \
            ".include \"" FOLDER "/" #NAME ".s\"\n" \
            ".set reorder\n.set at\n.text\n")
#endif

typedef int RT_RESULT;

typedef struct {
    unsigned short id;
    unsigned short pad2;
    int a;
    int b;
    int c;
} RT_UDP_MGR_REF;

typedef struct {
    int hChannel;
    RT_UDP_MGR_REF refs[16];
    unsigned int count;
} RT_UDP_MGR;

// rt_udp channel manager state: shared channel and its channel references.
extern RT_UDP_MGR mediusUdpMgr;
RT_RESULT rt_udp_destroy(int hChannel);

void *memset(void *, int, unsigned int);
int rt_udp_create(void *pChannel, void *pParams);

int MEDIUS_UDPMGR_SECTION(rt_udp_mgr_create) rt_udp_mgr_create(int *pParams, int *pOut)
{
    int result;

    if (pParams == 0) {
        return 2;
    }
    memset(&mediusUdpMgr, 0, sizeof(RT_UDP_MGR));
    pParams[9] = 1;
    result = rt_udp_create(&mediusUdpMgr, pParams);
    if (result == 0) {
        *pOut = mediusUdpMgr.hChannel;
    }
    return result;
}

RT_RESULT MEDIUS_UDPMGR_SECTION(rt_udp_mgr_destroy) rt_udp_mgr_destroy(void)
{
    rt_udp_destroy(mediusUdpMgr.hChannel);
    memset(&mediusUdpMgr, 0, sizeof(RT_UDP_MGR));
    return 0;
}

int MEDIUS_UDPMGR_SECTION(rt_udp_mgr_get_channel_ref) rt_udp_mgr_get_channel_ref(RT_UDP_MGR_REF *pRef, int *pOut)
{
    int i;
    int slot = 16;

    if (pRef->a == 0) return 2;
    if (pRef->b == 0) return 2;
    if (pOut == 0) return 2;
    if (pRef->id == 0) return 2;
    if (mediusUdpMgr.count >= 16) {
        return 0xD301;
    }
    for (i = 0; i < 16; i++) {
        if (pRef->id == mediusUdpMgr.refs[i].id) {
            return 0xD301;
        }
        if (mediusUdpMgr.refs[i].id == 0 && slot == 16) {
            slot = i;
        }
    }
    if (slot != 16) {
        RT_UDP_MGR_REF *pSlot = &mediusUdpMgr.refs[slot];
        *pSlot = *pRef;
        {
            unsigned int c = mediusUdpMgr.count;
            *pOut = mediusUdpMgr.hChannel;
            mediusUdpMgr.count = c + 1;
        }
        return 0;
    }
    return 0xD301;
}

int MEDIUS_UDPMGR_SECTION(rt_udp_mgr_release_channel_ref) rt_udp_mgr_release_channel_ref(unsigned short id)
{
    unsigned int i;

    if (id == 0) {
        return 2;
    }
    for (i = 0; i < 16; i++) {
        if (id == mediusUdpMgr.refs[i].id) {
            memset(&mediusUdpMgr.refs[i], 0, sizeof(RT_UDP_MGR_REF));
            mediusUdpMgr.count--;
            return 0;
        }
    }
    return 2;
}

int MEDIUS_UDPMGR_SECTION(rt_udp_mgr_find_channel_ref) rt_udp_mgr_find_channel_ref(unsigned short id, RT_UDP_MGR_REF **pOut)
{
    unsigned int i;
    unsigned int slot;

    slot = 16;
    if (pOut == 0) {
        return 2;
    }
    *pOut = 0;
    for (i = 0; i < 16; i++) {
        if (id != 0 && id == mediusUdpMgr.refs[i].id) {
            *pOut = &mediusUdpMgr.refs[i];
            return 0;
        }
        if (mediusUdpMgr.refs[i].id != 0 && slot == 16) {
            slot = i;
        }
    }
    if (*pOut == 0 && slot != 16) {
        *pOut = &mediusUdpMgr.refs[slot];
    }
    return 0;
}

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/rt_udp/src/rt_udp_mgr", func_01EC2610);
