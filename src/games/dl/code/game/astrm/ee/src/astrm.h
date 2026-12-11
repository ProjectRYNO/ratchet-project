#ifndef ASTRM_H
#define ASTRM_H

#include "types.h"

typedef struct astrmCallback { // 0x1c, PS2 ABI
	/* 0x00 */ void (*fn_complete)();
	/* 0x04 */ void *p_cb_data;
	/* 0x08:0 */ u32 b_used : 1;
	/* 0x08:1 */ u32 stage : 2;
	/* 0x08:3 */ u32 pad29_0 : 29;
	/* 0x0c */ void *p_instance;
	/* 0x10 */ u32 handle;
	/* 0x14 */ u32 pad32_0[2];
} astrmCallback_t;

typedef struct astrmFlags { // 0x04, PS2 ABI
	/* 0x00:0 */ u32 b_is_initialized : 1;
	/* 0x00:1 */ u32 pad31_0 : 31;
} astrmFlags_t;

typedef struct astrmManager { // 0x14, PS2 ABI
	/* 0x00 */ u32 num_streams;
	/* 0x04 */ astrmFlags_t Flags;
	/* 0x08 */ u32 core_status[2];
	/* 0x10 */ u32 streams_used;
} astrmManager_t;

typedef void (*astrmSoundCompleteProc_t)(u32 result, u64 user_data);

extern astrmManager_t g_astrmmgr;
extern astrmCallback_t g_s_astrm_callbacks[16];

void astrmFreeCallback(astrmCallback_t *p_callback) __asm__("astrmFreeCallback");
void astrmCompleteProc_GetSpu2CoreStatus(u32 core_status, u64 data) __asm__("astrmCompleteProc_GetSpu2CoreStatus");
void astrmProcess() __asm__("Process");
void astrmStopAll(int b_wait) __asm__("StopAll");
void astrmBankLoadFromEE_SpuLoc_CB(u32 ee_loc, u32 spu_mem_loc, u32 spu_mem_size, astrmSoundCompleteProc_t cb_complete, u64 user_data) __asm__("BankLoadFromEE_SpuLoc_CB");

#endif
