#include "common.h"
#include "libcdvd.h"

/* Recovered directly from the retail boot instructions; no vendor source. */
#define CD_SECTION(name) __attribute__((section(".cdvd_" #name)))

/* Functions not yet recovered, and original padding words, stay in their own slots. */
#if !defined(M2CTX) && !defined(PERMUTER) && !defined(ALLOW_NONMATCHING)
#undef INCLUDE_ASM
#define INCLUDE_ASM(FOLDER, NAME) \
	__asm__(".section .cdvd_" #NAME ",\"ax\",@progbits\n" \
		".set noat\n.set noreorder\n" \
		".include \"" FOLDER "/" #NAME ".s\"\n" \
		".set reorder\n.set at\n.text\n")
#endif

/* Semaphore IDs are read through volatile accesses where the retail code reloads them. */
#define CD_VOLATILE(x) (*(volatile int *)&(x))

extern int sdkCdDebug;
extern int sdkCdCallbackThread;
extern int sdkCdScmdCurrent;
extern int sdkCdNcmdCurrent;
extern volatile int sdkCdCallbackSema;
extern volatile int sdkCdNcmdSema;
extern volatile int sdkCdScmdSema;
extern int sdkCdReadSema;
extern volatile int sdkCdNcmdBusy;
extern int sdkCdNcmdBound;
extern int sdkCdScmdBound;
extern volatile int sdkCdBreakStat;
extern cdvdRpcClient_t sdkCdNcmdClient;
extern cdvdRpcClient_t sdkCdScmdClient;
extern int sdkCdNcmdResult[4];
extern int sdkCdScmdResult[4];
extern int sdkCdMmodeArg;
extern int sdkCdMmodeRpc;
extern int sdkCdMmodeSendSize;
extern int sdkCdMmodeRecvSize;
extern const char sdkCdNcmdSemaName[];
extern const char sdkCdScmdSemaName[];
extern const char sdkCdReadSemaName[];
extern const char sdkCdCallbackSemaName[];
extern const char sdkCdNcmdBusyMsg[];
extern const char sdkCdNcmdBindMsg[];
extern const char sdkCdSyncMsg[];
extern const char sdkCdSyncSMsg[];
extern const char sdkCdScmdBusyMsg[];
extern const char sdkCdScmdBindMsg[];
extern int CreateSema(cdvdSemaParam_t *);
extern int DeleteSema(int);
extern int SignalSema(int);
extern int PollSema(int);
extern int DIntr(void);
extern int EIntr(void);
extern void sceSifRemoveCmdHandler(int);
extern void scePrintf(const char *, ...);
extern void sceSifInitRpc(int);
extern int sceSifBindRpc(cdvdRpcClient_t *, unsigned int, int);
extern int sceSifCallRpc(cdvdRpcClient_t *, int, int, void *, int, void *, int, void *, void *);
extern int sceSifCheckStatRpc(cdvdRpcClient_t *);
extern int DelayThread(int);
extern void sceSifWriteBackDCache(void *, int);
int sceCdSync(int mode);
int sceCdSyncS(int mode);
int _sceCd_ncmd_prechk(int command);
int _sceCd_scmd_prechk(int command);
void cmd_sem_init(void);
extern int sdkCdDiskBound;
extern cdvdRpcClient_t sdkCdDiskClient;
extern int sdkCdDiskOldFlag;
extern int sdkCdDiskArg;
extern int sdkCdDiskResult[4];
extern const char sdkCdDiskReadyMsg[];
extern const char sdkCdDiskReadyOldMsg[];
extern const char sdkCdDiskBindMsg[];
extern const char sdkCdDiskDoneMsg[];
int sceCdDiskReady_old(int mode);
/* sceCdInit: the init RPC client (server 0x80000592), its request word, call count and flags. */
extern int sdkCdSemaphoresReady;
extern int sdkCdInitUnused; /* written to -1 by sceCdInit; no reader exists in the image */
extern int sdkCdInitBindState;
extern int sdkCdInitCallCount;
extern cdvdRpcClient_t sdkCdInitClient;
extern int sdkCdInitRequestMode[4];
extern const char sdkCdInitBindMsg[];
extern const char sdkCdExitMsg[];
/* Plain (non-volatile) access to a flag declared volatile, where retail does not reload it. */
#define CD_PLAIN(x) (*(int *)&(x))
extern volatile int sdkCdReadFlags;
extern cdvdReadArg_t sdkCdReadArg;
extern unsigned char sdkCdReadBuffer[0x90];
extern int sdkCdReadStatus;
extern const char sdkCdReadStartMsg[];
extern const char sdkCdReadEndMsg[];
extern int sceCdNcmdDiskReady(void);
extern void _sceCd_cd_read_intr(void *);
extern void *sdkCdCallbackFunc;
extern volatile int sdkCdCallbackGp;
extern volatile int sdkCdLastStat;
/* D16: retail saves and loads $gp as one pair around the callback. */
#define LOAD_GP(o, m) __asm__ volatile("move %0, $28\n\tlw $28, %1" : "=r"(o) : "m"(m))
#define SET_GP(x) __asm__ volatile("move $28, %0" : : "r"(x))
extern void (*sdkCdPoffFunc)(int);
extern int sdkCdPoffGp;
extern int sdkCdPoffArg;
extern volatile int sdkCdPoffBusy;
extern int sdkCdPoffInit;
extern int iSignalSema(int);
extern int sceSifAddCmdHandler(int, void *, void *);
extern void _sceCd_Poff_Intr(void *, void *);

void *CD_SECTION(sceCdCallback) sceCdCallback(void *func)
{
	register int gp __asm__("$28");
	void *old;
	int intr;
	if (sceCdSync(1)) return 0;
	intr = DIntr();
	old = sdkCdCallbackFunc;
	sdkCdCallbackFunc = func;
	sdkCdCallbackGp = gp;
	if (intr) EIntr();
	return old;
}

void CD_SECTION(_sceCd_cd_callback) _sceCd_cd_callback(volatile int *status)
{
	sdkCdBreakStat = *status;
	sdkCdLastStat = sdkCdBreakStat;
	if (sdkCdBreakStat == 0xb) {
		sdkCdBreakStat = 0;
		sdkCdNcmdBusy = 0;
		return;
	}
	iSignalSema(CD_VOLATILE(sdkCdNcmdSema));
	if (sdkCdCallbackThread && sdkCdCallbackFunc) iSignalSema(CD_VOLATILE(sdkCdCallbackSema));
	else sdkCdNcmdBusy = 0;
	sdkCdBreakStat = 0;
}

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/sdk/cdvd/libcdvd", func_00136EB0);

/* Receive layout of sdkCdReadBuffer for a completed read: the unaligned head and tail
   bytes of each sector are copied through the uncached mirror and the cache. */
typedef struct cdvdReadEdge { // 0x90
	/* 0x00 */ int headCount;
	/* 0x04 */ int tailCount;
	/* 0x08 */ unsigned char *headDst;
	/* 0x0c */ unsigned char *tailDst;
	/* 0x10 */ unsigned char head[0x40];
	/* 0x50 */ unsigned char tail[0x40];
} cdvdReadEdge_t;

void CD_SECTION(_sceCd_cd_read_intr) _sceCd_cd_read_intr(void *arg)
{
	cdvdReadEdge_t *p;
	unsigned char *dst;
	unsigned char *uncached;
	int i;

	p = (cdvdReadEdge_t *)((unsigned int)arg | 0x20000000);
	if (p->headCount > 0) {
		uncached = (unsigned char *)((unsigned int)p->headDst | 0x20000000);
		dst = p->headDst;
		for (i = 0; i < p->headCount; i++) {
			dst[i] = uncached[i] = p->head[i];
		}
	}
	if (p->tailCount > 0) {
		uncached = (unsigned char *)((unsigned int)p->tailDst | 0x20000000);
		dst = p->tailDst;
		for (i = 0; i < p->tailCount; i++) {
			dst[i] = uncached[i] = p->tail[i];
		}
	}
	_sceCd_cd_callback(&sdkCdBreakStat);
}

void CD_SECTION(cmd_sem_init) cmd_sem_init(void)
{
	cdvdSemaParam_t param;
	if (sdkCdNcmdSema == -1 || sdkCdScmdSema == -1 || sdkCdReadSema == -1) {
		param.initCount = 1;
		param.maxCount = 1;
		param.option = sdkCdNcmdSemaName;
		CD_VOLATILE(sdkCdNcmdSema) = CreateSema(&param);
		param.option = sdkCdScmdSemaName;
		CD_VOLATILE(sdkCdScmdSema) = CreateSema(&param);
		param.option = sdkCdReadSemaName;
		CD_VOLATILE(sdkCdReadSema) = CreateSema(&param);
		param.initCount = 0;
		param.option = sdkCdCallbackSemaName;
		CD_VOLATILE(sdkCdCallbackSema) = CreateSema(&param);
		sdkCdNcmdBusy = 0;
	}
}

void CD_SECTION(cdvd_exit) cdvd_exit(void)
{
	int intr;
	if (sdkCdCallbackThread) {
		sdkCdBreakStat = -1;
		SignalSema(CD_VOLATILE(sdkCdCallbackSema));
	}
	DeleteSema(CD_VOLATILE(sdkCdNcmdSema));
	DeleteSema(CD_VOLATILE(sdkCdScmdSema));
	DeleteSema(CD_VOLATILE(sdkCdReadSema));
	DeleteSema(CD_VOLATILE(sdkCdCallbackSema));
	intr = DIntr();
	sceSifRemoveCmdHandler(0x80000012);
	if (intr) EIntr();
}

void *CD_SECTION(sceCdPOffCallback) sceCdPOffCallback(void (*func)(int), int arg)
{
	void (*old)(int);
	int intr;
	if (sdkCdPoffInit < 0) PowerOffCB();
	intr = DIntr();
	old = sdkCdPoffFunc;
	sdkCdPoffArg = arg;
	sdkCdPoffFunc = func;
	/* D16: retail stores $gp directly, after the other two stores. */
	__asm__ volatile("sw $28, %0" : "=m"(sdkCdPoffGp));
	if (intr) EIntr();
	return old;
}

void CD_SECTION(_sceCd_Poff_Intr) _sceCd_Poff_Intr(void *pkt, void *data)
{
	if (sdkCdPoffFunc && !sdkCdPoffBusy) {
		void *old;
		LOAD_GP(old, sdkCdPoffGp);
		sdkCdPoffFunc(sdkCdPoffArg);
		SET_GP(old);
	}
}

int CD_SECTION(PowerOffCB) PowerOffCB(void)
{
	int intr;
	sdkCdPoffBusy = 1;
	intr = DIntr();
	sceSifAddCmdHandler(0x80000012, _sceCd_Poff_Intr, 0);
	if (intr) EIntr();
	sdkCdPoffBusy = 0;
	sdkCdPoffInit = 1;
	return 1;
}

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/sdk/cdvd/libcdvd", func_00137248);

int CD_SECTION(_sceCd_ncmd_prechk) _sceCd_ncmd_prechk(int command)
{
	int i;
	cmd_sem_init();
	if (CD_VOLATILE(sdkCdNcmdSema) != PollSema(CD_VOLATILE(sdkCdNcmdSema))) {
		if (sdkCdDebug > 0) scePrintf(sdkCdNcmdBusyMsg, command, sdkCdNcmdCurrent);
		return 0;
	}
	sdkCdNcmdCurrent = command;
	if (sceCdSync(1)) {
		SignalSema(CD_VOLATILE(sdkCdNcmdSema));
		return 0;
	}
	sceSifInitRpc(0);
	if (sdkCdNcmdBound >= 0) return 1;
	while (1) {
		if (sceSifBindRpc(&sdkCdNcmdClient, 0x80000595, 0) < 0) {
			if (sdkCdDebug > 0) scePrintf(sdkCdNcmdBindMsg);
			i = 0x100000;
			while (i--) {}
			continue;
		}
		if (sdkCdNcmdClient.server) break;
		i = 0x100000;
		while (i--) {}
	}
	sdkCdNcmdBound = 0;
	return 1;
}

int CD_SECTION(sceCdNcmdDiskReady) sceCdNcmdDiskReady(void)
{
	int ret;
	if (!_sceCd_ncmd_prechk(2)) return 0;
	if (sceSifCallRpc(&sdkCdNcmdClient, 0xe, 0, 0, 0, sdkCdNcmdResult, 4, 0, 0) < 0) {
		SignalSema(sdkCdNcmdSema);
		return 0;
	}
	ret = *(int *)((unsigned int)sdkCdNcmdResult | 0x20000000);
	SignalSema(sdkCdNcmdSema);
	return ret;
}

int CD_SECTION(sceCdSync) sceCdSync(int mode)
{
	if (!mode) {
		if (sdkCdDebug > 0) scePrintf(sdkCdSyncMsg);
		while (sdkCdNcmdBusy || sceSifCheckStatRpc(&sdkCdNcmdClient)) DelayThread(4000);
		return 0;
	}
	if (sdkCdNcmdBusy || sceSifCheckStatRpc(&sdkCdNcmdClient)) return 1;
	return 0;
}

int CD_SECTION(sceCdSyncS) sceCdSyncS(int mode)
{
	if (!mode) {
		if (sdkCdDebug > 0) scePrintf(sdkCdSyncSMsg);
		while (sceSifCheckStatRpc(&sdkCdScmdClient)) DelayThread(4000);
		return 0;
	}
	return sceSifCheckStatRpc(&sdkCdScmdClient);
}

int CD_SECTION(_sceCd_scmd_prechk) _sceCd_scmd_prechk(int command)
{
	int i;
	cmd_sem_init();
	if (CD_VOLATILE(sdkCdScmdSema) != PollSema(CD_VOLATILE(sdkCdScmdSema))) {
		if (sdkCdDebug > 0) scePrintf(sdkCdScmdBusyMsg, command, sdkCdScmdCurrent);
		return 0;
	}
	sdkCdScmdCurrent = command;
	if (sceCdSyncS(1)) {
		SignalSema(CD_VOLATILE(sdkCdScmdSema));
		return 0;
	}
	sceSifInitRpc(0);
	if (sdkCdScmdBound >= 0) return 1;
	while (1) {
		if (sceSifBindRpc(&sdkCdScmdClient, 0x80000593, 0) < 0) {
			if (sdkCdDebug > 0) scePrintf(sdkCdScmdBindMsg);
			i = 0x100000;
			while (i--) {}
			continue;
		}
		if (sdkCdScmdClient.server) break;
		i = 0x100000;
		while (i--) {}
	}
	sdkCdScmdBound = 0;
	return 1;
}

int CD_SECTION(sceCdInit) sceCdInit(int mode)
{
	int status;
	int result;
	int delay;
	int serverStatus;
	int versionA;
	int versionB;
	int *reply;

	if (sceCdSyncS(1) != 0) {
		return 0;
	}
	sceSifInitRpc(0);
	sdkCdPoffBusy = 1;
	sdkCdInitUnused = -1;
	sdkCdNcmdBound = -1;
	sdkCdScmdBound = -1;
	sdkCdDiskBound = -1;
	sdkCdInitBindState = -1;
	sdkCdPoffInit = -1;
	sdkCdReadFlags = 0;
	sdkCdInitCallCount++;
	while (1) {
		status = sceSifBindRpc(&sdkCdInitClient, 0x80000592, 0);
		if (status < 0) {
			if (sdkCdDebug > 0) {
				scePrintf(sdkCdInitBindMsg, status, sdkCdInitCallCount);
			}
			delay = 0x100000;
			do {
				delay--;
			} while (delay != -1);
			continue;
		}
		if (sdkCdInitClient.server != 0) {
			sdkCdInitBindState = 0;
			sdkCdInitRequestMode[0] = mode;
			sceSifWriteBackDCache(sdkCdInitRequestMode, 4);
			reply = sdkCdScmdResult;
			if (sceSifCallRpc(&sdkCdInitClient, 0, 0, sdkCdInitRequestMode, 4, reply, 0x10, 0, 0) < 0) {
				sdkCdPoffBusy = 0;
				return 0;
			}
			break;
		}
		delay = 0x100000;
		do {
			delay--;
		} while (delay != -1);
	}
	versionA = *(int *)((unsigned int)&reply[1] | 0x20000000);
	versionB = *(int *)((unsigned int)&reply[2] | 0x20000000);
	serverStatus = *(int *)((unsigned int)&reply[3] | 0x20000000);
	result = 1;
	if (serverStatus != 0xFF) {
		if (serverStatus == 0xFE) {
			sdkCdDebug = 1;
		} else if (versionA / 256 < 2 || versionB / 256 < 2) {
			result = 2;
		}
	}
	sdkCdPoffBusy = 0;
	switch (mode) {
	case 5:
		if (sdkCdDebug > 0) {
			scePrintf(sdkCdExitMsg);
		}
		cdvd_exit();
		sdkCdNcmdSema = -1;
		sdkCdScmdSema = -1;
		sdkCdCallbackSema = -1;
		sdkCdSemaphoresReady = 0;
		break;
	case 0:
	case 1:
	default:
		cmd_sem_init();
		PowerOffCB();
		sdkCdSemaphoresReady = 1;
		break;
	}
	return result;
}

int CD_SECTION(sceCdDiskReady_old) sceCdDiskReady_old(int mode)
{
	int i, intr, ret;
	if (sdkCdDebug > 0) scePrintf(sdkCdDiskReadyOldMsg);
	intr = DIntr();
	sdkCdDiskOldFlag = 1;
	if (intr) EIntr();
	cmd_sem_init();
	if (CD_VOLATILE(sdkCdScmdSema) != PollSema(CD_VOLATILE(sdkCdScmdSema))) return 6;
	if (sceCdSyncS(1)) {
		SignalSema(CD_VOLATILE(sdkCdScmdSema));
		return mode != 8 ? 6 : -1;
	}
	sceSifInitRpc(0);
	if (sdkCdDiskBound < 0) {
		while (1) {
			if (sceSifBindRpc(&sdkCdDiskClient, 0x8000059a, 0) < 0) {
				if (sdkCdDebug > 0) scePrintf(sdkCdDiskBindMsg);
				i = 0x100000;
				while (i--) {}
				continue;
			}
			if (sdkCdDiskClient.server) {
				sdkCdDiskBound = 0;
				break;
			}
			i = 0x100000;
			while (i--) {}
		}
	}
	sdkCdDiskArg = mode;
	sceSifWriteBackDCache(&sdkCdDiskArg, 4);
	if (sceSifCallRpc(&sdkCdDiskClient, 0, 0, &sdkCdDiskArg, 4, sdkCdScmdResult, 4, 0, 0) < 0) {
		SignalSema(CD_VOLATILE(sdkCdScmdSema));
		return mode != 8 ? 6 : -1;
	}
	if (sdkCdDebug > 0) scePrintf(sdkCdDiskDoneMsg);
	ret = *(int *)((unsigned int)sdkCdScmdResult | 0x20000000);
	SignalSema(CD_VOLATILE(sdkCdScmdSema));
	return ret;
}

int CD_SECTION(sceCdDiskReady) sceCdDiskReady(int mode)
{
	int i, n, intr, ret;
	if (sdkCdDebug > 0) scePrintf(sdkCdDiskReadyMsg);
	cmd_sem_init();
	if (CD_VOLATILE(sdkCdReadSema) != PollSema(CD_VOLATILE(sdkCdReadSema))) return mode != 8 ? 6 : -1;
	sceSifInitRpc(0);
	n = 0;
	if (sdkCdDiskBound < 0) {
		while (1) {
			if (sceSifBindRpc(&sdkCdDiskClient, 0x8000059c, 0) < 0) {
				if (sdkCdDebug > 0) scePrintf(sdkCdDiskBindMsg);
				i = 0x100000;
				while (i--) {}
				continue;
			}
			if (sdkCdDiskClient.server) {
				sdkCdDiskBound = 0;
				break;
			}
			if (n > 0x10) {
				SignalSema(CD_VOLATILE(sdkCdReadSema));
				return sceCdDiskReady_old(mode);
			}
			i = 0x100000;
			while (i--) {}
			n++;
		}
	}
	intr = DIntr();
	sdkCdDiskOldFlag = 0;
	if (intr) EIntr();
	sdkCdDiskArg = mode;
	sceSifWriteBackDCache(&sdkCdDiskArg, 4);
	if (sceSifCallRpc(&sdkCdDiskClient, 0, 0, &sdkCdDiskArg, 4, sdkCdDiskResult, 4, 0, 0) < 0) {
		SignalSema(CD_VOLATILE(sdkCdReadSema));
		return mode != 8 ? 6 : -1;
	}
	if (sdkCdDebug > 0) scePrintf(sdkCdDiskDoneMsg);
	ret = *(int *)((unsigned int)sdkCdDiskResult | 0x20000000);
	SignalSema(CD_VOLATILE(sdkCdReadSema));
	return ret;
}

int CD_SECTION(sceCdRead) sceCdRead(unsigned int lsn, unsigned int sectors, void *buffer, cdvdRMode_t *mode)
{
	cdvdReadArg_t *arg = &sdkCdReadArg;
	int size;
	if (!(sdkCdReadFlags & 1)) {
		if (sceCdNcmdDiskReady() == 6) return 0;
	}
	if (!_sceCd_ncmd_prechk(4)) return 0;
	arg->lsn = lsn;
	arg->sectors = sectors;
	arg->buffer = buffer;
	arg->mode.trycount = mode->trycount;
	arg->mode.spindlctrl = mode->spindlctrl;
	arg->mode.datapattern = mode->datapattern;
	arg->eeBuffer = sdkCdReadBuffer;
	arg->eeStatus = &sdkCdReadStatus;
	switch (mode->datapattern) {
	case 1:
		size = sectors * 0x918;
		break;
	case 2:
		size = sectors * 0x924;
		break;
	case 0:
	default:
		size = sectors << 11;
		break;
	}
	sdkCdReadStatus = 0;
	if (!(sdkCdReadFlags & 2)) sceSifWriteBackDCache(buffer, size);
	sceSifWriteBackDCache(sdkCdReadBuffer, 0x90);
	sceSifWriteBackDCache(arg, 0x18);
	sceSifWriteBackDCache(&sdkCdReadStatus, 4);
	if (sdkCdDebug > 0) scePrintf(sdkCdReadStartMsg);
	sdkCdBreakStat = 1;
	sdkCdNcmdBusy = 1;
	if (sceSifCallRpc(&sdkCdNcmdClient, 1, 1, arg, 0x18, 0, 0, _sceCd_cd_read_intr, sdkCdReadBuffer) < 0) {
		sdkCdBreakStat = 0;
		CD_PLAIN(sdkCdNcmdBusy) = 0;
		SignalSema(CD_VOLATILE(sdkCdNcmdSema));
		return 0;
	}
	if (sdkCdDebug > 0) scePrintf(sdkCdReadEndMsg);
	return 1;
}

int CD_SECTION(sceCdGetError) sceCdGetError(void)
{
	int result;
	if (!_sceCd_scmd_prechk(3)) return -1;
	if (sceSifCallRpc(&sdkCdScmdClient, 4, 0, 0, 0, sdkCdScmdResult, 4, 0, 0) < 0) {
		SignalSema(sdkCdScmdSema);
		return -1;
	}
	result = *(int *)((unsigned int)sdkCdScmdResult | 0x20000000);
	SignalSema(sdkCdScmdSema);
	return result;
}

int CD_SECTION(sceCdBreak) sceCdBreak(void)
{
	int result;
	if (!_sceCd_scmd_prechk(0x1e)) return 0;
	sdkCdBreakStat = 8;
	if (sceSifCallRpc(&sdkCdScmdClient, 0x16, 0, 0, 0, sdkCdScmdResult, 4, 0, 0) < 0) {
		SignalSema(CD_VOLATILE(sdkCdScmdSema));
		sdkCdBreakStat = 0;
		return 0;
	}
	sdkCdBreakStat = 0;
	result = *(int *)((unsigned int)sdkCdScmdResult | 0x20000000);
	SignalSema(CD_VOLATILE(sdkCdScmdSema));
	return result;
}

int CD_SECTION(sceCdPowerOff) sceCdPowerOff(int *result)
{
	int ret;
	if (!_sceCd_scmd_prechk(0x21)) return 0;
	if (sceSifCallRpc(&sdkCdScmdClient, 0x21, 0, 0, 0, sdkCdScmdResult, 8, 0, 0) < 0) {
		SignalSema(sdkCdScmdSema);
		return 0;
	}
	*result = *(int *)(((unsigned int)sdkCdScmdResult + 4) | 0x20000000);
	ret = *(int *)((unsigned int)sdkCdScmdResult | 0x20000000);
	SignalSema(sdkCdScmdSema);
	return ret;
}

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/sdk/cdvd/libcdvd", func_001381B4);

int CD_SECTION(sceCdMmode) sceCdMmode(int mode)
{
	int *arg = &sdkCdMmodeArg;
	int ret;
	if (!_sceCd_scmd_prechk(0x22)) return 0;
	sdkCdMmodeArg = mode;
	sceSifWriteBackDCache(arg, 4);
	if (sceSifCallRpc(&sdkCdScmdClient, sdkCdMmodeRpc, 0, arg, sdkCdMmodeSendSize, sdkCdScmdResult, sdkCdMmodeRecvSize, 0, 0) < 0) {
		SignalSema(sdkCdScmdSema);
		return 0;
	}
	ret = *(int *)((unsigned int)sdkCdScmdResult | 0x20000000);
	SignalSema(sdkCdScmdSema);
	return ret;
}

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/sdk/cdvd/libcdvd", func_00138288);

int CD_SECTION(sceCdReadClock) sceCdReadClock(cdvdClock_t *clock)
{
	int ret;
	if (!_sceCd_scmd_prechk(0xf)) return 0;
	if (sceSifCallRpc(&sdkCdScmdClient, 1, 0, 0, 0, sdkCdScmdResult, 0x10, 0, 0) < 0) {
		SignalSema(sdkCdScmdSema);
		return 0;
	}
	*clock = *(cdvdClock_t *)(((unsigned int)sdkCdScmdResult + 4) | 0x20000000);
	ret = *(int *)((unsigned int)sdkCdScmdResult | 0x20000000);
	SignalSema(sdkCdScmdSema);
	return ret;
}

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/sdk/cdvd/libcdvd", func_0013834C);
