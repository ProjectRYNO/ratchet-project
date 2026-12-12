#ifndef GUBER_GUBERMOBY_H
#define GUBER_GUBERMOBY_H

#include "types.h"

struct MobyInstance;

struct Gid { // 0x4
	/* 0x00:0 */ unsigned int ObjectIndex : 12;
	/* 0x01:4 */ unsigned int ObjectCount : 12;
	/* 0x03:0 */ unsigned int ObjectType : 4;
	/* 0x03:4 */ unsigned int HostId : 4;
};

struct Guber { // 0x18
	/* 0x00 */ union { // 0x4
		/* 0x00 */ unsigned int UID;
		/* 0x00 */ Gid gid;
	};
	/* 0x04 */ int MasterHostId;
	/* 0x08 */ int State;
	/* 0x0c */ Guber *pNext;
	/* 0x10 */ Guber *pPrev;
	/* 0x14 */ void *__vtable;
};

typedef struct guberMoby : Guber { // 0x54, PS2 ABI; Guber base at 0x00
	/* 0x18 */ MobyInstance *pMoby;
	/* 0x1c */ u16 modeBits;
	/* 0x20 */ void (*pNetUpdateFunc)();
	/* 0x24 */ s32 clientUpdateTime;
	/* 0x28 */ s32 teamNum;
	/* 0x2c */ u8 enableAutoMigrateMaster;
	/* 0x30 */ s32 lastMasterMigrateTime;
	/* 0x34 */ s32 currentMaster;
	/* 0x38 */ s32 nextMaster;
	/* 0x3c */ s32 masterTransferTime;
	/* 0x40 */ s32 lastMasterMessageTime;
	/* 0x44 */ s32 masterHandler;
	/* 0x48 */ s32 assignedMaster;
	/* 0x4c */ s32 lastAssignedTransferMaster;
	/* 0x50 */ u8 lastMessageNum;
	/* 0x51 */ u8 messageNum;
} guberMoby_t;

void InitInstance(guberMoby_t *) __asm__("InitInstance___dupe4");
MobyInstance *GetMoby(guberMoby_t *) __asm__("GetMoby___dupe3");
bool FriendlyToTeam(guberMoby_t *, s32) __asm__("FriendlyToTeam___dupe3");
s32 GetTeam(guberMoby_t *) __asm__("GetTeam___dupe4");
bool isNewMessage(guberMoby_t *, u8, u8) __asm__("isNewMessage");
void OnBecomeMasterEvent(guberMoby_t *, u8, u8) __asm__("OnBecomeMasterEvent");
void OnNoMasterEvent(guberMoby_t *, u8, u8) __asm__("OnNoMasterEvent");
void OnTransferMasterEvent(guberMoby_t *, s32, u8, u8) __asm__("OnTransferMasterEvent");
void MakeNewMasterEvent(guberMoby_t *, s32, u8, u8) __asm__("MakeNewMasterEvent");

#endif
