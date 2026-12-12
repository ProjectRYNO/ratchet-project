#include "common.h"
#include "game_section.h"
#include "GuberMoby.h"
#include "Guber.h"
#include "Master.h"
#include "Hero.h"
#include "../network/nwObjects.h"
#include "GuberEvent.h"
#include "../mobyutil.h"
#include "../mobyupd.h"
#include "../network/nw.h"

extern tNW_Info g_nwInfo;
extern Hero *g_Hero[10];
s32 GetMasterHandler(guberMoby_t *) __asm__("GetMasterHandler");
guberMoby_t *pNetMobyClassEventHandler GAME_GP_DATA = 0;
extern u32 kInvalidUID;
void HandleEvent(guberMoby_t *, guberEvent_t *) __asm__("HandleEvent___dupe3");
void HandleClassEvent(guberMoby_t *, guberEvent_t *) __asm__("HandleClassEvent");
MobyInstance *CreateMoby(s32, s32) __asm__("CreateMoby");
void MB_SpawnInit(MobyInstance *, MobyInstance *) __asm__("MB_SpawnInit");
mobyfuncs *GetMobyFunctions(MobyInstance *) __asm__("GetMobyFunctions");
u32 CreateSpawned(s16, s16, guberEvent_t **, Guber *) __asm__("CreateSpawned");
guberMoby_t *SpawnInit(s32, s32, u32, MobyInstance *, bool) __asm__("SpawnInit");
void MakeNewTransferMasterEvent(guberMoby_t *, u8, u8, u8) __asm__("MakeNewTransferMasterEvent");
void MakeNewNoMasterEvent(guberMoby_t *, u8, u8) __asm__("MakeNewNoMasterEvent");

static inline void write(guberEvent_t *event, u32 data)
{
	write(event, (char *)&data, 4);
}
static inline void write(guberEvent_t *event, s16 data)
{
	write(event, (char *)&data, 2);
}
static inline void write(guberEvent_t *event, u8 data)
{
	write(event, (char *)&data, 1);
}
s32 GB_IsClientAlive(s32) __asm__("GB_IsClientAlive");


GAME_SECTION(CreateSpawned) u32 CreateSpawned(s16 oClass, s16 pvarSize, guberEvent_t **ppSpawnEvent, Guber *pParent)
{
	u32 newUid = ReserveObject(6, -1);
	guberEvent_t *event = CreateEvent(pNetMobyClassEventHandler, 0, 0, 250);
	u32 parentUid = kInvalidUID;
	if (pParent) parentUid = pParent->UID;
	write(event, newUid);
	write(event, oClass);
	write(event, pvarSize);
	write(event, parentUid);
	if (ppSpawnEvent) *ppSpawnEvent = event;
	return newUid;
}

GAME_SECTION(SpawnInit) guberMoby_t *SpawnInit(s32 oClass, s32 pvarSize, u32 newUid, MobyInstance *pParent, bool autoMigrate)
{
	guberMoby_t *self = (guberMoby_t *)CreateReservedObject(newUid, -1);
	if (self) {
		self->pMoby = CreateMoby(oClass, pvarSize);
		MB_SpawnInit(self->pMoby, pParent);
		self->modeBits = self->pMoby->modeBits;
		self->pNetUpdateFunc = GetMobyFunctions(self->pMoby)->netUpdate;
		SetMobyObjectPtrToMe(self, self->pMoby);
		self->enableAutoMigrateMaster = autoMigrate;
	}
	return self;
}

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/GuberMoby", func_0053FD48);

GAME_SECTION(InitInstance___dupe4) void InitInstance(guberMoby_t *self)
{
	self->pMoby = 0;
	self->pNetUpdateFunc = 0;
	self->modeBits = 0;
	self->clientUpdateTime = -1;
	self->teamNum = -1;
	self->enableAutoMigrateMaster = false;
	self->lastMasterMigrateTime = 0;
	self->currentMaster = -1;
	self->assignedMaster = -1;
	self->nextMaster = -1;
	self->masterHandler = -1;
	self->masterTransferTime = -1;
	self->lastMasterMessageTime = -1;
	self->lastMessageNum = 0;
	self->lastAssignedTransferMaster = -1;
	self->messageNum = 1;
}

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/GuberMoby", GetMasterHandler);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/GuberMoby", func_0053FEA8);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/GuberMoby", Update___dupe108);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/GuberMoby", GetBestMaster);

GAME_SECTION(HandleEvent___dupe3) void HandleEvent(guberMoby_t *self, guberEvent_t *event)
{
	if (self == pNetMobyClassEventHandler) {
		HandleClassEvent(self, event);
	} else {
		mobyfuncs *funcs = GetMobyFunctions(self->pMoby);
		((void (*)(MobyInstance *, guberEvent_t *))funcs->handleEvent)(self->pMoby, event);
	}
}

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/GuberMoby", HandleClassEvent);

GAME_SECTION(isNewMessage) bool isNewMessage(guberMoby_t *self, u8 msgNum, u8 reqClient)
{
	bool isNew = false;
	bool compareNums = true;
	if (reqClient != (u8)self->masterHandler) {
		compareNums = false;
		if (GB_IsClientAlive(reqClient)) {
			self->masterHandler = reqClient;
			isNew = true;
		}
	}
	if (compareNums) {
		if (self->lastMessageNum < msgNum) isNew = true;
		else if (self->lastMessageNum > 0xc0 && msgNum < 0x40) isNew = true;
	}
	return isNew;
}

GAME_SECTION(OnBecomeMasterEvent) void OnBecomeMasterEvent(guberMoby_t *self, u8 msgNum, u8 reqClient)
{
	if (isNewMessage(self, msgNum, reqClient)) {
		self->lastMessageNum = msgNum;
		if (self->currentMaster != g_nwInfo.MyClientIndex) {
			self->currentMaster = g_nwInfo.MyClientIndex;
			self->MasterHostId = g_nwInfo.MyClientIndex;
			CreateMaster(self, false);
		}
	}
}

GAME_SECTION(OnNoMasterEvent) void OnNoMasterEvent(guberMoby_t *self, u8 msgNum, u8 reqClient)
{
	if (isNewMessage(self, msgNum, reqClient)) {
		self->lastMessageNum = msgNum;
		if (self->currentMaster == g_nwInfo.MyClientIndex) DeleteMaster(self);
		self->currentMaster = -1;
		self->MasterHostId = -1;
	}
}

GAME_SECTION(OnTransferMasterEvent) void OnTransferMasterEvent(guberMoby_t *self, s32 newClientIdx, u8 msgNum, u8 reqClient)
{
	if (self->currentMaster == g_nwInfo.MyClientIndex) DeleteMaster(self);
	MakeNewMasterEvent(self, newClientIdx, msgNum, reqClient);
	self->currentMaster = -1;
	self->MasterHostId = -1;
}

GAME_SECTION(MakeNewMasterEvent) void MakeNewMasterEvent(guberMoby_t *self, s32 newClientIdx, u8 msgNum, u8 reqClient)
{
	guberEvent_t *event = CreateEvent(pNetMobyClassEventHandler, 1, 0, 0);
	event->netSendTo = newClientIdx;
	write(event, self->UID);
	write(event, msgNum);
	write(event, reqClient);
	self->lastMasterMigrateTime = event->netEvent.createTime + event->netEvent.relDispatchTime;
}

GAME_SECTION(MakeNewTransferMasterEvent) void MakeNewTransferMasterEvent(guberMoby_t *self, u8 newClientIdx, u8 msgNum, u8 reqClient)
{
	guberEvent_t *event = CreateEvent(pNetMobyClassEventHandler, 3, 0, 0);
	event->netSendTo = self->assignedMaster;
	write(event, self->UID);
	write(event, newClientIdx);
	write(event, msgNum);
	write(event, reqClient);
	self->lastMasterMigrateTime = event->netEvent.createTime + event->netEvent.relDispatchTime;
}

GAME_SECTION(MakeNewNoMasterEvent) void MakeNewNoMasterEvent(guberMoby_t *self, u8 msgNum, u8 reqClient)
{
	guberEvent_t *event = CreateEvent(pNetMobyClassEventHandler, 2, 0, 0);
	event->netSendTo = self->assignedMaster;
	write(event, self->UID);
	write(event, msgNum);
	write(event, reqClient);
}

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/GuberMoby", func_00540A90);

GAME_SECTION(GetMoby___dupe3) MobyInstance *GetMoby(guberMoby_t *self)
{
	return self->pMoby;
}

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/GuberMoby", FriendlyToTeam___dupe3);

GAME_SECTION(GetTeam___dupe4) s32 GetTeam(guberMoby_t *self)
{
	return self->teamNum;
}

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/GuberMoby", func_00540AE0);
