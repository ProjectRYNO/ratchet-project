// GAME_EXTRA_FLAGS: -mvu0-use-vf0-vf11
// SPDX-License-Identifier: GPL-3.0-only
/*
 * Adapted on 2027-01-02 from OpenRAC rac4-decomp contributors.
 * https://github.com/OpenRAC/rac4-decomp/tree/edeadfc0501c3dcebb85f47b45071e6ea7ea41cd
 * src/game/system/iop_module_list_load.c
 * ProjectRYNO types, symbol bindings, vector helpers and boot section layout. See drawCamera.LICENSE.
 */
#include "bootPartVector.h"

typedef struct bootBlock {
	/* 0x00 */ s32 offset;
	/* 0x04 */ s32 size;
} bootBlock_t;

typedef struct bootIopModule {
	/* 0x00 */ s32 handle;
	/* 0x04 */ s32 f4;
	/* 0x08 */ s32 used;
	/* 0x0c */ u8 padC[0x14 - 0xc];
	/* 0x14 */ s32 arguments;
	/* 0x18 */ s32 argument_text[0x50];
	/* 0x158 */ u8 loaded;
	/* 0x159 */ u8 pad159[0x15c - 0x159];
	/* 0x15c */ s32 address;
	/* 0x160 */ bootBlock_t *block;
	/* 0x164 */ u32 key;
} bootIopModule_t;

typedef struct bootIopModuleList {
	/* 0x00 */ s32 count;
	/* 0x04 */ s32 f4;
	/* 0x08 */ s32 used;
	/* 0x0c */ s32 needed;
	/* 0x10 */ bootIopModule_t modules[25];
} bootIopModuleList_t;

extern void memset(void *, s32, s32);
extern s32 sceSifAllocIopHeap(s32);
extern void sceSifFreeIopHeap(s32);
extern s32 sceSifQueryMaxFreeMemSize(void);
extern s32 sceSifQueryTotalFreeMemSize(void);
extern s32 sceSifLoadModuleBuffer(s32, s32, s32 *);
extern s32 (*GetModuleLoadCondition(u32))(void);
extern void (*GetModuleLoadCallback(u32))(void);
extern void DmaToIop(s32, s32, s32);
extern void DisplayIOPInfo(void);

/* Loads every module of a list through a buffer and counts the memory that each of them takes. */
GAME_SECTION(LoadIOPModuleQueue) void LoadIOPModuleQueue(bootIopModuleList_t *list, s32 buffer)
{
	u8 name[0x80];
	s32 own = 0;
	s32 i = 0;
	s32 start;
	s32 wanted;
	s32 (*query)(void);
	void (*begin)(void);
	s32 aligned;

	memset(name, 0, 0x80);
	if (buffer == 0) {
		s32 largest = sceSifQueryMaxFreeMemSize();

		own = 1;
		buffer = sceSifAllocIopHeap(largest - list->needed);
		if (buffer == 0) {
			return;
		}
	}
	aligned = (buffer + 3) & ~3;
	for (; i < list->count; i++) {
		if (list->modules[i].block->offset >= 0 && list->modules[i].block->size > 0) {
			query = GetModuleLoadCondition(list->modules[i].key);
			wanted = query != 0 ? query() : 1;
			if (wanted != 0) {
				DmaToIop(list->modules[i].address + list->modules[i].block->offset, aligned,
							  list->modules[i].block->size);
				start = sceSifQueryTotalFreeMemSize();
				list->modules[i].handle = sceSifLoadModuleBuffer(aligned, list->modules[i].arguments, list->modules[i].argument_text);
				if (list->modules[i].handle < 0) {
					list->modules[i].loaded = 0;
				} else {
					list->modules[i].loaded = 1;
					begin = GetModuleLoadCallback(list->modules[i].key);
					if (begin != 0) {
						begin();
					}
					list->modules[i].used = start - sceSifQueryTotalFreeMemSize();
					list->used += list->modules[i].used;
				}
				DisplayIOPInfo();
			}
		}
	}
	if (own != 0) {
		sceSifFreeIopHeap(buffer);
	}
}
