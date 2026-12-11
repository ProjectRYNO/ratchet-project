#ifndef GADGETCACHE_H
#define GADGETCACHE_H

#include "types.h"
#include "../../../iopload.h"

typedef struct gadgetCacheSlot { // 0x10
	/* 0x00:0 */ s32 state : 8;
	/* 0x01:0 */ s32 index : 4;
	/* 0x01:4 */ s32 moby_class : 16;
	/* 0x03:4 */ s32 player : 4;
	/* 0x04 */ s32 unload_timer;
	/* 0x08 */ u32 pad32_0[2];
} gadgetCacheSlot_t;
typedef struct gadgetCacheMgr { // 0x44
	/* 0x00:0 */ u32 b_is_initialized : 1;
	/* 0x00:1 */ u32 pad31_0 : 31;
	/* 0x04 */ s16 load_requests[2];
	/* 0x08 */ u32 pad32_0[3];
	/* 0x14 */ gadgetCacheSlot_t cache_slots[3];
} gadgetCacheMgr_t;
typedef struct gadgetWadEntry { // 0x0c
	/* 0x00 */ s32 moby_class;
	/* 0x04 */ datablock sram;
} gadgetWadEntry_t;
typedef struct gadgetwad { // 0x248
	/* 0x000 */ s32 hsize;
	/* 0x004 */ s32 sector;
	/* 0x008 */ gadgetWadEntry_t gadgets[48];
} gadgetwad_t;
typedef enum streamDevice { DEVICE_CDDVD = 0, DEVICE_HOST = 1 } streamDevice_e;
typedef struct streamHost { // 0x50
	/* 0x00 */ u32 offset;
	/* 0x04 */ s32 handle;
	/* 0x08 */ u32 pad32_1_0[2];
	/* 0x10 */ char filename[64];
} streamHost_t;
typedef struct streamCdDvd { // 0x50
	/* 0x00 */ u32 lsn;
	/* 0x04 */ u32 offset;
	/* 0x08 */ u32 pad32_2_0[2];
	/* 0x10 */ u32 pad32_2_1[16];
} streamCdDvd_t;
typedef struct streamFileDesc { // 0x60
	/* 0x00 */ streamDevice_e device;
	/* 0x04 */ u32 pad32_0[3];
	/* 0x10 */ union {
		/* 0x10 */ streamHost_t Host;
		/* 0x10 */ streamCdDvd_t CdDvd;
	};
} streamFileDesc_t;
typedef struct gadgetCacheInitParams { // 0x80
	/* 0x00 */ streamFileDesc_t file_desc;
	/* 0x60 */ u32 file_length;
	/* 0x64 */ u32 buffer_handle;
	/* 0x68 */ u32 gadget_reserved_size;
	/* 0x6c */ u32 gadget_wad_address;
	/* 0x70 */ u32 num_slots;
	/* 0x74 */ u32 pad32_0[3];
} gadgetCacheInitParams_t;
extern gadgetCacheMgr_t g_s_gc_mgr;
extern gadgetwad_t g_s_gc_wad;

void gadgetCacheUpdateSlot(gadgetCacheSlot_t *p_slot) __asm__("gadgetCacheUpdateSlot");
void gadgetCacheCallback_Load(u32 ret_val, u64 data) __asm__("gadgetCacheCallback_Load");
void gadgetCacheCallback_Unload(u32 ret_val, u64 data) __asm__("gadgetCacheCallback_Unload");
u32 gadgetCacheInitialize() __asm__("Initialize___dupe2");
u32 gadgetCacheUnInitialize() __asm__("UnInitialize");
void gadgetCacheLoad(s32 moby_class, u32 player) __asm__("Load___dupe2");
u32 gadgetCacheIsLoaded(s32 moby_class) __asm__("IsLoaded");

void gadgetCacheReset() __asm__("Reset___dupe2");
void gadgetCacheProcess() __asm__("Process___dupe2");

#endif
