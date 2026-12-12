#ifndef GUBER_MASTER_H
#define GUBER_MASTER_H

#include "Guber.h"

typedef struct master { // 0x10, PS2 ABI
	/* 0x00 */ u32 UID;
	/* 0x04 */ struct master *pNext;
	/* 0x08 */ struct master *pPrev;
	/* 0x0c */ void *__vtable;
} master_t;

extern master_t *MasterList[2][7];
extern void *MasterMemory[7];
extern s32 kMasterSizes[7];
extern s32 kGidObjectTypeMask;
extern s32 kGidObjectTypeShift;
extern s32 kGidObjectIdxMask;
extern s32 kGidObjectIdxShift;

master_t *GetMaster(u32 uid) __asm__("GetMaster");
master_t *CreateMaster(Guber *object, bool send_create_msg) __asm__("CreateMaster");
master_t *DeleteMaster(Guber *object) __asm__("DeleteMaster");

#endif
