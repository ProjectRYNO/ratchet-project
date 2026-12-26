#include "common.h"
#include "game_section.h"
#include "types.h"
#include "nw.h"
typedef struct ThreadParam { // 0x30
    /* 0x00 */ int status;
    /* 0x04 */ void (*entry)(void *);
    /* 0x08 */ void *stack;
    /* 0x0c */ int stackSize;
    /* 0x10 */ void *gpReg;
    /* 0x14 */ int initPriority;
    /* 0x18 */ int currentPriority;
    /* 0x1c */ unsigned int attr;
    /* 0x20 */ unsigned int option;
    /* 0x24 */ int waitType;
    /* 0x28 */ int waitId;
    /* 0x2c */ int wakeupCount;
} ThreadParam;

typedef struct SemaParam { // 0x18
    /* 0x00 */ int currentCount;
    /* 0x04 */ int maxCount;
    /* 0x08 */ int initCount;
    /* 0x0c */ int numWaitThreads;
    /* 0x10 */ unsigned int attr;
    /* 0x14 */ unsigned int option;
} SemaParam;


extern s32 gAppThreadId __asm__("D_21DF80");
extern s32 gPowerSemaphoreId __asm__("D_21DF84");
extern s32 m_sid __asm__("D_21DB00");
extern s32 m_tid __asm__("D_21DB04");
extern u8 gPowerThreadStack[] __asm__("D_20FF40");
extern char _gp[] __asm__("_gp");

#define REG_IOP_POWER_CTRL (*(volatile unsigned long *)0x12000000UL)
#define REG_IOP_POWER_STATUS (*(volatile unsigned long *)0x120000E0UL)

void ShutdownPS2(void) __asm__("ShutdownPS2");
void PowerOffThread(void *arg) __asm__("PowerOffThread");
void PowerOffHandler(void *arg) __asm__("PowerOffHandler");
void PreparePowerOff(void) __asm__("PreparePowerOff");
void UndoPowerOff(void) __asm__("UndoPowerOff");

extern "C" {
	int ezNetCtlExit(int);
	void ezNetCnfExit();
	int sceGsSyncPath(int, int);
	void sceGsSyncVCallback(void *);
	int DisableIntc(int);
	int scePadPortClose(int, int);
	int sceMtapPortClose(int);
	int scePadEnd();
	int sceMtapEnd();
	int sceMcSync(int, int, int);
	int sceMcEnd();
	int sceGsSyncV(int);
	void ezNetCtlDownInterface();
	int sceDevctl(const char *, int, int, int, int, int);
	int printf(const char *, ...);
	int WaitSema(int);
	int SuspendThread(int);
	int iSignalSema(int);
	int GetThreadId();
	int CreateSema(SemaParam *);
	int DeleteSema(int);
	int ChangeThreadPriority(int, int);
	int CreateThread(ThreadParam *);
	int StartThread(int, int);
	int TerminateThread(int);
	int DeleteThread(int);
	int sceCdPOffCallback(void (*)(void *), int);
	int sceCdPowerOff(int *);
	int sceSifSearchModuleByName(const char *);
}

GAME_SECTION(ShutdownPS2) void ShutdownPS2(void) {
	int i;

	ezNetCtlExit(0);
	ezNetCnfExit();
	sceGsSyncPath(0, 0);
	sceGsSyncVCallback(0);
	DisableIntc(2);
	for (i = 0; i < 8; i++) {
		scePadPortClose(3 < i, i % 4);
	}
	sceMtapPortClose(0);
	sceMtapPortClose(1);
	scePadEnd();
	sceMtapEnd();
	sceMcSync(0, 0, 0);
	sceMcEnd();
	REG_IOP_POWER_CTRL = 4;
	REG_IOP_POWER_STATUS = 0;
}

GAME_SECTION(PowerOffThread) void PowerOffThread(void *arg) {
	int stat;
	int i;

	WaitSema((int)arg);
	SuspendThread(gAppThreadId);
	ezNetCtlDownInterface();
	for (i = 30; 0 < i; i--) {
		sceGsSyncV(0);
	}
	ShutdownPS2();
	do {
		while (sceDevctl("dev9x:", 0x4402, 0, 0, 0, 0) < 0) {
		}
		printf("power off request has come.\n");
	} while (0);
	while (sceCdPowerOff(&stat) == 0 || stat != 0) {
	}
	for (;;) {
	}
}

GAME_SECTION(PowerOffHandler) void PowerOffHandler(void *arg) {
	iSignalSema((int)arg);
}

GAME_SECTION(PreparePowerOff) void PreparePowerOff(void) {
	ThreadParam tparam;
	SemaParam sparam;
	int th;

	gAppThreadId = GetThreadId();
	sparam.maxCount = 1;
	sparam.initCount = 0;
	sparam.option = 0;
	m_sid = CreateSema(&sparam);
	int tid = GetThreadId();
	register int prio __asm__("$5");
	__asm__ volatile("li %0,2" : "=r"(prio));
	ChangeThreadPriority(tid, prio);
	register void *entry3 __asm__("$3");
	register void *stack5 __asm__("$5");
	register void *gp6 __asm__("$6");
	register void *size2 __asm__("$2");
	register ThreadParam *tp4 __asm__("$4");
	__asm__ volatile(
		"lui $3,%%hi(PowerOffThread)\n\t"
		"lui $5,%%hi(D_20FF40)\n\t"
		"addiu $3,$3,%%lo(PowerOffThread)\n\t"
		"lui $6,%%hi(_gp)\n\t"
		"addiu $6,$6,%%lo(_gp)\n\t"
		"addiu $5,$5,%%lo(D_20FF40)\n\t"
		"addiu $2,$0,0x2000\n\t"
		"daddu $4,$29,$0\n\t"
		"sw $3,0x4($29)\n\t"
		"sw $5,0x8($29)"
		: "=r"(entry3), "=r"(stack5), "=r"(gp6), "=r"(size2), "=r"(tp4)
		:
		: "memory");
	tparam.initPriority = 1;
	tparam.stackSize = (int)size2;
	tparam.gpReg = gp6;
	th = CreateThread(tp4);
	m_tid = th;
	StartThread(th, m_sid);
	gPowerSemaphoreId = m_sid;
	sceCdPOffCallback(PowerOffHandler, m_sid);
}

GAME_SECTION(UndoPowerOff) void UndoPowerOff(void) {
	if (sceSifSearchModuleByName("dev9") >= 0) {
		sceCdPOffCallback(0, 0);
		TerminateThread(m_tid);
		DeleteThread(m_tid);
		DeleteSema(m_sid);
		while (sceDevctl("dev9x:", 0x4402, 0, 0, 0, 0) < 0) {
		}
	}
}
