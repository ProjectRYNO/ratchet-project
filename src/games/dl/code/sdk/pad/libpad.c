#include "common.h"
#include "libpad.h"

/* Recovered directly from the retail boot instructions (libpad 3020); no vendor source. */
#define PAD_SECTION(name) __attribute__((section(".pad_" #name)))

/* Functions still in assembly, and original padding words, stay in their own slots. */
#if !defined(M2CTX) && !defined(PERMUTER) && !defined(ALLOW_NONMATCHING)
#undef INCLUDE_ASM
#define INCLUDE_ASM(FOLDER, NAME) \
	__asm__(".section .pad_" #NAME ",\"ax\",@progbits\n" \
			".set noat\n.set noreorder\n" \
			".include \"" FOLDER "/" #NAME ".s\"\n" \
			".set reorder\n.set at\n.text\n")
#endif

extern int sdkPadInitialized;
extern int sdkPadDebug;
/* D16: retail saves and loads $gp as one pair around the callback. */
#define LOAD_GP(o, m) __asm__ volatile("move %0, $28\n\tlw $28, %1" : "=r"(o) : "m"(m))
#define SET_GP(x) __asm__ volatile("move $28, %0" : : "r"(x))
#define SYNC() __asm__ volatile("sync")
#define EI() __asm__ volatile("ei")
extern void (*sdkPadDmaCallback)(int);
extern int sdkPadInitArg;
extern int sdkPadClient[20];
extern padSlot_t sdkPadSlots[2][4];
extern int sdkPadSend[2][4][8];
extern int sdkPadBuffer[32];
extern int sdkPadGp;
extern const char sdkPadVersionError[];
extern const char sdkPadVersionFormat[];
extern const char sdkPadSendError[];
extern const char sdkPadAlignError[];
extern const char sdkPadOpenError[];
extern int sceSifCallRpc(void *, int, int, void *, int, void *, int, void *, void *);
extern int sceSifBindRpc(void *, unsigned int, int);
extern void sceSifAddCmdHandler(unsigned int, void *, void *);
extern void sceSifRemoveCmdHandler(unsigned int);
extern int sceSifDmaStat(unsigned int);
extern unsigned int sceSifSetDma(padDmaTransfer_t *, int);
extern int DIntr(void);
extern int EIntr(void);
extern void SyncDCache(void *, void *);
extern void scePrintf(const char *, ...);
extern void *memcpy(void *, const void *, unsigned int);
extern void *memset(void *, int, unsigned int);
extern void _pad_intr_hdr(padCmdPkt_t *);

int PAD_SECTION(scePadInit) scePadInit(int mode)
{
	int version, i;
	if (!sdkPadInitialized) {
		while (sceSifBindRpc(sdkPadClient, 0x80000100, 0), !sdkPadClient[9]) {
			i = 0x10000;
			while (i--) {}
		}
		while (sceSifBindRpc(&sdkPadClient[10], 0x80000101, 0), !sdkPadClient[19]) {
			i = 0x10000;
			while (i--) {}
		}
		version = scePadGetModVersion();
		if ((version >> 8) != 4) {
			if (sdkPadDebug) {
				scePrintf(sdkPadVersionError);
				scePrintf(sdkPadVersionFormat, 4, 0, version >> 8, version & 0xff);
			}
			return 0;
		}
	}
	i = scePadInit2(mode);
	sdkPadInitialized = 1;
	return i;
}

/* Interrupt handler written with inline asm in the original (gp swap, sync, ei). */
void PAD_SECTION(_pad_intr_hdr) _pad_intr_hdr(padCmdPkt_t *pkt)
{
	void (*cb)(int) = sdkPadDmaCallback;
	if (cb) {
		void *old;
		LOAD_GP(old, sdkPadGp);
		cb(pkt->arg);
		SET_GP(old);
	}
	SYNC();
	EI();
}

int PAD_SECTION(scePadInit2) scePadInit2(int mode)
{
	int slot, interrupts;

	for (slot = 0; slot < 4; slot++) {
		sdkPadSlots[0][slot].opened = 0;
		sdkPadSlots[0][slot].unk18 = 0;
		sdkPadSlots[0][slot].unk14 = 0;
		sdkPadSlots[1][slot].opened = 0;
		sdkPadSlots[1][slot].unk18 = 0;
		sdkPadSlots[1][slot].unk14 = 0;
	}
	sdkPadBuffer[0] = 0x10;
	/* Pointer view keeps retail's store order: the alias class decides what GCC may reorder. */
	*(void **)&sdkPadBuffer[4] = 0;
	sdkPadBuffer[5] = sdkPadInitArg;
	if (sceSifCallRpc(sdkPadClient, 1, 0, sdkPadBuffer, 128, sdkPadBuffer, 128, 0, 0) < 0) return 0;
	sdkPadDmaCallback = 0;
	interrupts = DIntr();
	sceSifAddCmdHandler(0x80000019, _pad_intr_hdr, 0);
	if (interrupts == 1) EIntr();
	return sdkPadBuffer[3];
}

int PAD_SECTION(scePadEnd) scePadEnd(void)
{
	int result;
	if (!sdkPadInitialized) return 1;
	scePadSetDmaCallback(0);
	sdkPadBuffer[0] = 0xf;
	if (sceSifCallRpc(sdkPadClient, 1, 0, sdkPadBuffer, 128, sdkPadBuffer, 128, 0, 0) < 0) return 0;
	sceSifRemoveCmdHandler(0x80000019);
	result = sdkPadBuffer[3];
	if (result == 1) sdkPadInitialized = 0;
	sdkPadInitArg = 0;
	return result;
}

int PAD_SECTION(_send_to_iop) _send_to_iop(int port, int slot)
{
	padDmaTransfer_t transfer[16];
	int *send = sdkPadSlots[port][slot].send;
	int count;
	unsigned int dest;
	unsigned int id;
	if (sdkPadSlots[port][slot].dmaId) {
		if (sceSifDmaStat(sdkPadSlots[port][slot].dmaId) >= 0) {
			if (sdkPadDebug) scePrintf(sdkPadSendError);
			return 0;
		}
	}
	count = send[0] + 1;
	dest = (unsigned int)sdkPadSlots[port][slot].iop + ((count & 1) << 5);
	send[0] = count;
	SyncDCache(send, (char *)send + 0x1f);
	transfer[0].dest = (void *)dest;
	transfer[0].src = send;
	transfer[0].size = 0x20;
	transfer[0].attr = 0;
	id = sceSifSetDma(transfer, 1);
	if (!id) {
		if (sdkPadDebug) scePrintf(sdkPadSendError);
		return 0;
	}
	sdkPadSlots[port][slot].dmaId = id;
	return 1;
}

int PAD_SECTION(scePadPortOpen) scePadPortOpen(int port, int slot, void *addr)
{
	int i;
	padFrame_t *frame;
	int *request;
	int *request_block;

	if ((unsigned int)addr & 0x3F) {
		if (sdkPadDebug != 0) scePrintf(sdkPadAlignError, addr);
		return 0;
	}
	if (sdkPadSlots[port][slot].opened == 1) {
		if (sdkPadDebug != 0) scePrintf(sdkPadOpenError, port, slot);
		return 0;
	}
	frame = addr;
	for (i = 0; i < 2; i++) {
		*(int *)&frame->modeTable[4] = 0;
		frame->state = 5;
		frame->reqState = 2;
		frame->unk67 = 0;
		memset(frame, 0xFF, 0x20);
		frame->length = 0;
		frame++;
	}
	request = sdkPadBuffer;
	request[0] = 1;
	request[1] = port;
	request[2] = slot;
	request[4] = (int)addr;
	if (sceSifCallRpc(sdkPadClient, 1, 0, request, 0x80, request, 0x80, 0, 0) < 0) return 0;
	request_block = sdkPadSend[port][slot];
	sdkPadSlots[port][slot].opened = 1;
	sdkPadSlots[port][slot].dma = addr;
	sdkPadSlots[port][slot].iop = *(void **)&request[5];
	sdkPadSlots[port][slot].send = request_block;
	*request_block = 0;
	sdkPadSlots[port][slot].dmaId = 0;
	return request[3];
}

int PAD_SECTION(scePadPortClose) scePadPortClose(int port, int slot)
{
	if (!sdkPadSlots[port][slot].opened) return 0;
	sdkPadBuffer[0] = 0xe;
	sdkPadBuffer[1] = port;
	sdkPadBuffer[2] = slot;
	sdkPadBuffer[4] = 1;
	if (sceSifCallRpc(sdkPadClient, 1, 0, sdkPadBuffer, 128, sdkPadBuffer, 128, 0, 0) < 0) return 0;
	sdkPadSlots[port][slot].opened = 0;
	return sdkPadBuffer[3];
}

unsigned char *PAD_SECTION(scePadGetDmaStr) scePadGetDmaStr(int port, int slot, unsigned char *copy)
{
	int interrupts = DIntr();
	unsigned char *dma = sdkPadSlots[port][slot].dma;
	int frame;
	SyncDCache(dma, dma + 0xff);
	frame = *(int *)(dma + 0x58) < *(int *)(dma + 0xd8);
	if (copy) *(padRaw_t *)copy = *(padRaw_t *)(dma + frame * 128);
	if (interrupts == 1) EIntr();
	return dma + frame * 128;
}

int PAD_SECTION(scePadRead) scePadRead(int port, int slot, unsigned char *data)
{
	unsigned char copy[128];
	if (!sdkPadSlots[port][slot].opened) return 0;
	scePadGetDmaStr(port, slot, copy);
	memcpy(data, copy, *(int *)(copy + 0x60));
	return *(int *)(copy + 0x60);
}

int PAD_SECTION(scePadGetState) scePadGetState(int port, int slot)
{
	unsigned char copy[128];
	if (!sdkPadSlots[port][slot].opened) return 99;
	scePadGetDmaStr(port, slot, copy);
	if (copy[0x70] == 6 && copy[0x71] == 2) return 5;
	return copy[0x70];
}

/* Original padding word; not an independent function. */
INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/sdk/pad/libpad", func_0013BB10);

int PAD_SECTION(scePadSetReqState) scePadSetReqState(int port, int slot, int state)
{
	int interrupts;
	unsigned char *dma;
	if (!sdkPadSlots[port][slot].opened) return 0;
	interrupts = DIntr();
	dma = scePadGetDmaStr(port, slot, 0);
	dma[0x71] = state;
	SyncDCache(dma, dma + 0x7f);
	if (interrupts == 1) EIntr();
	return 1;
}

int PAD_SECTION(scePadGetReqState) scePadGetReqState(int port, int slot)
{
	if (!sdkPadSlots[port][slot].opened) return 0;
	return scePadGetDmaStr(port, slot, 0)[0x71];
}

/* Original padding word; not an independent function. */
INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/sdk/pad/libpad", func_0013BC28);

int PAD_SECTION(scePadInfoAct) scePadInfoAct(int port, int slot, int actno, int term)
{
	padFrame_t copy;
	if (!sdkPadSlots[port][slot].opened) return 0;
	scePadGetDmaStr(port, slot, (unsigned char *)&copy);
	if (copy.ok != 1) return 0;
	if (copy.exMode < 2) return 0;
	if (actno >= copy.actCount) return 0;
	if (actno == -1) return copy.actCount;
	switch (term) {
	case 1: return copy.act[actno][0];
	case 2: return copy.act[actno][1];
	case 3: return copy.act[actno][2];
	case 4: return copy.act[actno][3];
	}
	return 0;
}

/* Original padding word; not an independent function. */
INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/sdk/pad/libpad", func_0013BD48);

int PAD_SECTION(scePadInfoMode) scePadInfoMode(int port, int slot, int term, int offs)
{
	padFrame_t copy;
	if (!sdkPadSlots[port][slot].opened) return 0;
	scePadGetDmaStr(port, slot, (unsigned char *)&copy);
	if (copy.ok != 1) return 0;
	if (copy.reqState == 2) return 0;
	switch (term) {
	case 1:
		if (copy.id == 0xf3) return 0;
		return copy.id >> 4;
	case 2:
		if (copy.exMode == 1) return 0;
		return copy.modeTable[copy.modeCurrent];
	case 3:
		if (copy.exMode == 1) return 0;
		return copy.modeCurrent;
	case 4:
		if (copy.exMode == 1) return 0;
		if (offs == -1) return copy.modeCount;
		if (offs >= copy.modeCount) return 0;
		return copy.modeTable[offs];
	}
	return 0;
}

int PAD_SECTION(scePadSetMainMode) scePadSetMainMode(int port, int slot, int offs, int lock)
{
	sdkPadBuffer[0] = 6;
	sdkPadBuffer[1] = port;
	sdkPadBuffer[2] = slot;
	sdkPadBuffer[3] = offs;
	sdkPadBuffer[4] = lock;
	if (sceSifCallRpc(sdkPadClient, 1, 0, sdkPadBuffer, 128, sdkPadBuffer, 128, 0, 0) < 0) return 0;
	if (sdkPadBuffer[5] == 1) scePadSetReqState(port, slot, 2);
	return sdkPadBuffer[5];
}

int PAD_SECTION(scePadSetActDirect) scePadSetActDirect(int port, int slot, const unsigned char *data)
{
	padFrame_t copy;
	int *send;
	int i;
	scePadGetDmaStr(port, slot, (unsigned char *)&copy);
	if (copy.ok != 1) return 0;
	send = sdkPadSlots[port][slot].send;
	{
		unsigned char *dst = (unsigned char *)(send + 3);
		for (i = 0; i < 6; i++) dst[i] = data[i];
	}
	send[1] = 1;
	send[2] = 6;
	if (_send_to_iop(port, slot) != 1) return 0;
	return 1;
}

int PAD_SECTION(scePadSetActAlign) scePadSetActAlign(int port, int slot, const unsigned char *data)
{
	int i;
	int *buffer = sdkPadBuffer;
	buffer[0] = 8;
	buffer[1] = port;
	buffer[2] = slot;
	{
		unsigned char *dst = (unsigned char *)(buffer + 3);
		for (i = 0; i < 6; i++) dst[i] = data[i];
	}
	if (sceSifCallRpc(sdkPadClient, 1, 0, buffer, 128, buffer, 128, 0, 0) < 0) return 0;
	if (buffer[5] == 1) scePadSetReqState(port, slot, 2);
	return buffer[5];
}

int PAD_SECTION(scePadSetButtonInfo) scePadSetButtonInfo(int port, int slot, int info)
{
	sdkPadBuffer[0] = 0xa;
	sdkPadBuffer[1] = port;
	sdkPadBuffer[2] = slot;
	sdkPadBuffer[3] = info;
	if (sceSifCallRpc(sdkPadClient, 1, 0, sdkPadBuffer, 128, sdkPadBuffer, 128, 0, 0) < 0) return 0;
	if (sdkPadBuffer[4] == 1) scePadSetReqState(port, slot, 2);
	return sdkPadBuffer[4];
}

int PAD_SECTION(scePadInfoPressMode) scePadInfoPressMode(int port, int slot)
{
	unsigned char copy[128];
	if (!sdkPadSlots[port][slot].opened) goto fail;
	scePadGetDmaStr(port, slot, copy);
	if (copy[0x72] != 1) { fail: return 0; }
	if (copy[0x64] < 2) goto fail;
	if (!(copy[0x66] & 2)) goto fail;
	return 1;
}

int PAD_SECTION(scePadEnterPressMode) scePadEnterPressMode(int port, int slot)
{
	if (!sdkPadSlots[port][slot].opened) return 0;
	return scePadSetButtonInfo(port, slot, 0xfff);
}

/* Original padding words; not an independent function. */
INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/sdk/pad/libpad", func_0013C268);

int PAD_SECTION(scePadGetModVersion) scePadGetModVersion(void)
{
	sdkPadBuffer[0] = 0x12;
	if (sceSifCallRpc(sdkPadClient, 1, 0, sdkPadBuffer, 128, sdkPadBuffer, 128, 0, 0) < 0) return 0;
	return sdkPadBuffer[3];
}

void *PAD_SECTION(scePadSetDmaCallback) scePadSetDmaCallback(void (*callback)(int))
{
	register int gp __asm__("$28");
	void (*old)(int) = sdkPadDmaCallback;
	int interrupts;
	int *buffer;
	if (!callback) {
		buffer = sdkPadBuffer;
		buffer[0] = 0x18;
		sdkPadDmaCallback = 0;
		buffer[1] = 0;
		while (sceSifCallRpc(sdkPadClient, 1, 0, buffer, 128, buffer, 128, 0, 0) < 0) {}
		return (void *)old;
	}
	if (!old) {
		buffer = sdkPadBuffer;
		buffer[0] = 0x18;
		buffer[1] = 1;
		while (sceSifCallRpc(sdkPadClient, 1, 0, buffer, 128, buffer, 128, 0, 0) < 0) {}
	}
	interrupts = DIntr();
	sdkPadGp = gp;
	sdkPadDmaCallback = callback;
	if (interrupts == 1) EIntr();
	return (void *)old;
}

/* Original padding bytes (stale vector-store words) before the VU0 library; not a function. */
INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/sdk/pad/libpad", func_0013C410);
