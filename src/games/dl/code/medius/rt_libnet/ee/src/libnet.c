#include "common.h"

#define MEDIUS_LIBNET_SECTION(name) __attribute__((section(".medius_libnet_" #name)))

// Retained assembly and compiled functions keep their original retail slots.
#if !defined(M2CTX) && !defined(PERMUTER) && !defined(ALLOW_NONMATCHING)
#undef INCLUDE_ASM
#define INCLUDE_ASM(FOLDER, NAME) \
    __asm__(".section .medius_libnet_" #NAME ",\"ax\",@progbits\n" \
            ".set noat\n.set noreorder\n" \
            ".include \"" FOLDER "/" #NAME ".s\"\n" \
            ".set reorder\n.set at\n.text\n")
#endif

typedef struct LibnetClient { char pad[0x24]; int server; char pad2[8]; int size; } LibnetClient;

int strlen(const char *);
void *memcpy(void *, const void *, int);
char *strcpy(char *, const char *);
int CallRpc(LibnetClient *cd, int fno, void *buf, int ssize, int rsize);
int MemcpyD(LibnetClient *cd, unsigned int *net_buf, int offset, void *src, int size);
int MemcpyS(LibnetClient *cd, void *dst, unsigned int *net_buf, int offset, int size);
int GetInterfaceID(LibnetClient *cd, unsigned int *net_buf, int *if_id, int n);

int scePrintf(const char *, ...);
int sceSifMUnBindRpc(void *cd, int mode);
int sceSifMBindRpcParam(void *cd, unsigned int sid, unsigned int mode, int bufsz, int a, int b);
int sceSifMCallRpc(void *cd, int fno, int mode, void *send, int ssize, void *recv, int rsize, void *end_func, void *end_para);

int sceInetGetInterfaceList(LibnetClient *cd, unsigned int *net_buf, int *interface_id_list, int n);
int sceInetInterfaceControl(LibnetClient *cd, unsigned int *net_buf, int interface_id, int code, void *ptr, int len);
int MEDIUS_LIBNET_SECTION(CallRpc) CallRpc(LibnetClient *cd, int fno, void *buf, int ssize, int rsize)
{
    int bs;
    ssize = (ssize + 63) & ~63;
    rsize = (rsize + 63) & ~63;
    bs = cd->size;
    if (bs < ssize || bs < rsize) {
        scePrintf("[fatal error] insufficient buffer size in Libnet
");
        scePrintf("(fno=%d, ssize=%d, rsize=%d, buffer=%d)
", fno, ssize, rsize, bs);
        return -0x21F;
    }
    return sceSifMCallRpc(cd, fno, 0, buf, ssize, buf, rsize, 0, 0);
}

int MEDIUS_LIBNET_SECTION(MemcpyD) MemcpyD(LibnetClient *cd, unsigned int *net_buf, int offset, void *src, int size)
{
    int off = offset * 4;
    int avail = cd->size - off;
    if (src == 0)
        return 0;
    if (size < 0 || avail < size)
        return -0x21F;
    memcpy((void *)(off + (int)net_buf), src, size);
    return 0;
}

int MEDIUS_LIBNET_SECTION(MemcpyS) MemcpyS(LibnetClient *cd, void *dst, unsigned int *net_buf, int offset, int size)
{
    int off = offset * 4;
    int avail = cd->size - off;
    if (dst == 0)
        return 0;
    if (size < 0 || avail < size)
        return -0x21F;
    memcpy(dst, (void *)(off + (int)net_buf), size);
    return 0;
}

int MEDIUS_LIBNET_SECTION(StrcpyD) StrcpyD(LibnetClient *cd, unsigned int *net_buf, int offset, char *src)
{
    int avail = cd->size - offset * 4;
    int len;
    if (src == 0)
        return 0;
    len = strlen(src) + 1;
    if (len < 0)
        return -0x21F;
    if (avail < len)
        return -0x21F;
    strcpy((char *)net_buf + offset * 4, src);
    return len;
}

int MEDIUS_LIBNET_SECTION(sceInetName2Address) sceInetName2Address(LibnetClient *cd, unsigned int *net_buf, int flags, void *paddr, const char *name, int ms, int nretry, ...)
{
    int ret;
    char *ap;
    ap = (char *)__builtin_next_arg(nretry);
    net_buf[0] = flags;
    net_buf[1] = ms;
    net_buf[2] = nretry;
    net_buf[3] = 0;
    if (flags & 0x80)
        net_buf[3] = ((int *)ap)[-2];
    if ((ret = StrcpyD(cd, net_buf, 5, (char *)name)) < 0)
        return ret;
    net_buf[4] = ret;
    if (CallRpc(cd, 6, net_buf, ret + 20, 20) < 0)
        return -0x21E;
    if ((ret = MemcpyS(cd, (char *)paddr, net_buf, 1, 16)) < 0)
        return ret;
    return net_buf[0];
}

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/rt_libnet/ee/src/libnet", func_01E9BA60);

int MEDIUS_LIBNET_SECTION(sceInetCreate) sceInetCreate(LibnetClient *cd, unsigned int *net_buf, void *param)
{
    int ret;
    if ((ret = MemcpyD(cd, net_buf, 1, param, 0x40)) < 0)
        return ret;
    if (CallRpc(cd, 1, net_buf, 0x44, 4) < 0)
        return -0x21E;
    return net_buf[0] ? net_buf[0] : -0x21C;
}

int MEDIUS_LIBNET_SECTION(sceInetOpen) sceInetOpen(LibnetClient *cd, unsigned int *net_buf, int cid, int ms)
{
    net_buf[0] = cid;
    net_buf[1] = ms;
    if (CallRpc(cd, 2, net_buf, 8, 4) < 0)
        return -0x21E;
    return net_buf[0];
}

int MEDIUS_LIBNET_SECTION(sceInetClose) sceInetClose(LibnetClient *cd, unsigned int *net_buf, int cid, int ms)
{
    net_buf[0] = cid;
    net_buf[1] = ms;
    if (CallRpc(cd, 3, net_buf, 8, 4) < 0)
        return -0x21E;
    return net_buf[0];
}

int MEDIUS_LIBNET_SECTION(sceInetRecv) sceInetRecv(LibnetClient *cd, unsigned int *net_buf, int cid, void *ptr, int count, int *pflags, int ms)
{
    int ret;
    net_buf[0] = cid;
    if (pflags)
        net_buf[1] = *pflags;
    else
        net_buf[1] = 0;
    net_buf[3] = ms;
    net_buf[2] = count;
    if (CallRpc(cd, 4, net_buf, 16, count + 8) < 0)
        return -0x21E;
    if ((ret = net_buf[0]) < 0)
        return ret;
    if (pflags) {
        *pflags = net_buf[1];
        ret = net_buf[0];
    }
    if ((ret = MemcpyS(cd, ptr, net_buf, 2, ret)) < 0)
        return ret;
    return net_buf[0];
}

int MEDIUS_LIBNET_SECTION(sceInetSend) sceInetSend(LibnetClient *cd, unsigned int *net_buf, int cid, void *ptr, int count, int *pflags, int ms)
{
    int ret;
    net_buf[0] = cid;
    if (pflags)
        net_buf[1] = *pflags;
    else
        net_buf[1] = 0;
    net_buf[3] = ms;
    net_buf[2] = count;
    if ((ret = MemcpyD(cd, net_buf, 4, ptr, count)) < 0)
        return ret;
    if (CallRpc(cd, 5, net_buf, count + 16, 8) < 0)
        return -0x21E;
    if (pflags)
        *pflags = net_buf[1];
    return net_buf[0];
}

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/rt_libnet/ee/src/libnet", func_01E9BCE0);

int MEDIUS_LIBNET_SECTION(sceInetAbort) sceInetAbort(LibnetClient *cd, unsigned int *net_buf, int cid, int flags)
{
    net_buf[0] = cid;
    net_buf[1] = flags;
    if (CallRpc(cd, 15, net_buf, 8, 4) < 0)
        return -0x21E;
    return net_buf[0];
}

int MEDIUS_LIBNET_SECTION(sceInetControl) sceInetControl(LibnetClient *cd, unsigned int *net_buf, int cid, int code, void *ptr, int len)
{
    int ret;
    net_buf[0] = cid;
    net_buf[1] = code;
    net_buf[2] = len;
    if ((ret = MemcpyD(cd, net_buf, 3, ptr, len)) < 0)
        return ret;
    if (CallRpc(cd, 19, net_buf, len + 12, len + 12) < 0)
        return -0x21E;
    if ((ret = MemcpyS(cd, ptr, net_buf, 3, len)) < 0)
        return ret;
    return net_buf[0];
}

int MEDIUS_LIBNET_SECTION(sceInetGetInterfaceList) sceInetGetInterfaceList(LibnetClient *cd, unsigned int *net_buf, int *interface_id_list, int n)
{
    int ret;
    net_buf[0] = n;
    if (CallRpc(cd, 8, net_buf, 4, n * 4 + 4) < 0)
        return -0x21E;
    if ((ret = net_buf[0]) < 0)
        return ret;
    if ((ret = MemcpyS(cd, interface_id_list, net_buf, 1, ret * 4)) < 0)
        return ret;
    return net_buf[0];
}

int MEDIUS_LIBNET_SECTION(sceInetInterfaceControl) sceInetInterfaceControl(LibnetClient *cd, unsigned int *net_buf, int interface_id, int code, void *ptr, int len)
{
    int ret;
    net_buf[0] = interface_id;
    net_buf[1] = code;
    net_buf[2] = len;
    if ((ret = MemcpyD(cd, net_buf, 3, ptr, len)) < 0)
        return ret;
    if (CallRpc(cd, 9, net_buf, len + 12, len + 12) < 0)
        return -0x21E;
    if ((ret = MemcpyS(cd, ptr, net_buf, 3, len)) < 0)
        return ret;
    return net_buf[0];
}

int MEDIUS_LIBNET_SECTION(sceInetGetNameServers) sceInetGetNameServers(LibnetClient *cd, unsigned int *net_buf, void *addr, int n)
{
    int ret;
    net_buf[0] = n;
    if (CallRpc(cd, 11, net_buf, 4, n * 16 + 4) < 0)
        return -0x21E;
    if ((ret = net_buf[0]) < 0)
        return ret;
    if ((ret = MemcpyS(cd, addr, net_buf, 1, ret * 16)) < 0)
        return ret;
    return net_buf[0];
}

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/rt_libnet/ee/src/libnet", func_01E9BFB0);

int MEDIUS_LIBNET_SECTION(sceLibnetInitialize) sceLibnetInitialize(LibnetClient *cd, int sz, int a, int b)
{
    int i, e;
    if (sz < 0x100)
        return -0x21F;
    if (sz != ((sz + 63) & ~63))
        return -0x21F;
    for (;;) {
        if (sceSifMBindRpcParam(cd, 0x80001201, 0, sz, a, b) < 0)
            return -0x21C;
        if (cd->server != 0)
            break;
        e = -1;
        i = 0xFFFF;
        do {
            i -= 4;
            __asm__ volatile("nop");
            __asm__ volatile("nop");
            __asm__ volatile("nop");
            __asm__ volatile("nop");
            __asm__ volatile("nop");
        } while (i != e);
    }
    return 0;
}

int MEDIUS_LIBNET_SECTION(sceLibnetTerminate) sceLibnetTerminate(LibnetClient *cd)
{
    int ret;
    int i, e;
    for (;;) {
        if ((ret = sceSifMUnBindRpc(cd, 0)) < 0)
            return -0x21C;
        if (ret == 1)
            break;
        e = -1;
        i = 0xFFFF;
        do {
            i -= 4;
            __asm__ volatile("nop");
            __asm__ volatile("nop");
            __asm__ volatile("nop");
            __asm__ volatile("nop");
            __asm__ volatile("nop");
        } while (i != e);
    }
    return 0;
}

int MEDIUS_LIBNET_SECTION(sceLibnetRegisterHandler) sceLibnetRegisterHandler(LibnetClient *cd, unsigned int *net_buf)
{
    if (CallRpc(cd, 30, net_buf, 0, 4) < 0)
        return -0x21E;
    return net_buf[0];
}

int MEDIUS_LIBNET_SECTION(sceLibnetUnregisterHandler) sceLibnetUnregisterHandler(LibnetClient *cd, unsigned int *net_buf)
{
    if (CallRpc(cd, 31, net_buf, 0, 4) < 0)
        return -0x21E;
    return net_buf[0];
}

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/rt_libnet/ee/src/libnet", func_01E9C1B0);

int MEDIUS_LIBNET_SECTION(WaitInterface) WaitInterface(LibnetClient *cd, unsigned int *net_buf, int *if_id, int n, int fno)
{
    int i;
    if (CallRpc(cd, fno, net_buf, 0, n * 4 + 4) < 0)
        return -0x21E;
    for (i = 0; i < n; i++)
        if_id[i] = net_buf[i + 1];
    return net_buf[0];
}

int MEDIUS_LIBNET_SECTION(WaitInterfaceStarted) WaitInterfaceStarted(LibnetClient *cd, unsigned int *net_buf, int *if_id, int n)
{
    return WaitInterface(cd, net_buf, if_id, n, 0x22);
}

int MEDIUS_LIBNET_SECTION(GetInterfaceID) GetInterfaceID(LibnetClient *cd, unsigned int *net_buf, int *if_id, int n)
{
    int list[256];
    int flags;
    int ret, i;
    ret = sceInetGetInterfaceList(cd, net_buf, list, 256);
    if (ret < 0) return -1;
    if (ret == 0) return -2;
    for (i = 0; i < ret; i++) {
        if (sceInetInterfaceControl(cd, net_buf, list[i], 8, &flags, 4) < 0) return -1;
        if (flags & 2) break;
    }
    if (i == ret) return -2;
    *if_id = list[i];
    return 0;
}

int MEDIUS_LIBNET_SECTION(GetMyAddress) GetMyAddress(LibnetClient *cd, unsigned int *net_buf, int if_id, void *addr)
{
    return sceInetInterfaceControl(cd, net_buf, if_id, 9, addr, 16);
}

int MEDIUS_LIBNET_SECTION(WaitGetAddressAutoUpIf) WaitGetAddressAutoUpIf(LibnetClient *cd, unsigned int *net_buf, int *if_id, int n, void *addr)
{
    int ret;
    if (GetInterfaceID(cd, net_buf, if_id, n) < 0) {
        if ((ret = WaitInterfaceStarted(cd, net_buf, if_id, n)) < 0)
            return ret;
    }
    if ((ret = GetMyAddress(cd, net_buf, *if_id, addr)) < 0)
        return ret;
    return 0;
}

int MEDIUS_LIBNET_SECTION(WaitGetAddressNoAutoUpIf) WaitGetAddressNoAutoUpIf(LibnetClient *cd, unsigned int *net_buf, int *if_id, int n, void *addr)
{
    int ret;
    if ((ret = WaitInterfaceStarted(cd, net_buf, if_id, n)) < 0)
        return ret;
    if ((ret = GetMyAddress(cd, net_buf, *if_id, addr)) < 0)
        return ret;
    return 0;
}

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/rt_libnet/ee/src/libnet", func_01E9C458);

int MEDIUS_LIBNET_SECTION(sceLibnetWaitGetAddress) sceLibnetWaitGetAddress(LibnetClient *cd, unsigned int *net_buf, int *if_id, int n, void *addr, unsigned int flags)
{
    int ret;
    if (flags & 2)
        ret = WaitGetAddressAutoUpIf(cd, net_buf, if_id, n, addr);
    else
        ret = WaitGetAddressNoAutoUpIf(cd, net_buf, if_id, n, addr);
    return ret;
}

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/rt_libnet/ee/src/libnet", func_01E9C498);
