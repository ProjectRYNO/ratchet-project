#include "common.h"
#include "game_section.h"
#include "GuberMoby.h"
#include "Guber.h"
#include "Master.h"
#include "Hero.h"
#include "HeroInitBodyState.h"
#include "game_vu0.h"
#include "../fastfunc.h"
#include "../network/nwObjects.h"
#include "GuberEvent.h"
#include "../mobyutil.h"
#include "../mobyupd.h"
#include "../network/nw.h"

namespace GuberMoby {
	extern guberMoby_t ObjectMemory[512] __asm__("_9GuberMoby_ObjectMemory");
}
s32 kGidObjectTypeShift GAME_GP_DATA = 0;
extern s32 *gNumLocalHeroes;
extern s32 worldUpdateTime;
s32 sLastPlayerDroppedTime GAME_GP_DATA = 0;
float gNetMobyKeepMasterScore GAME_GP_DATA = 0;
s32 GetBestMaster(guberMoby_t *, float &, float &) __asm__("GetBestMaster");
void Update(guberMoby_t *) __asm__("Update___dupe108");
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
void MakeNewTransferMasterEvent(guberMoby_t *, s32, u8, u8) __asm__("MakeNewTransferMasterEvent");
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

JUNK_ASM(func_0053FD48, "\taddiu $29, $29, 0x20\n\tnop\n");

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

static inline bool countConnectedHero(Hero *hero)
{
	long connected = 0;
	if (hero->state != HERO_STATE_DROPPED && hero->pNetPlayer) {
		register long ready __asm__("$2") = hero->pNetPlayer->pNetPlayerData != 0;
		connected = ready;
	}
	return connected;
}

static inline bool isConnected(Hero *hero)
{
	register long connected __asm__("$5") = 0;
	if (hero->state != HERO_STATE_DROPPED && hero->pNetPlayer) {
		register s32 ready __asm__("$2") = hero->pNetPlayer->pNetPlayerData != 0;
		connected = ready;
	}
	register s32 flag __asm__("$2") = (u8)connected;
	return flag;
}

GAME_SECTION(GetMasterHandler) s32 GetMasterHandler(guberMoby_t *self)
{
	u32 uid = self->UID;
	s32 playerCnt = -1;
	s32 numPlayers = 0;
	u32 objId = uid & 0xfff;
	if ((uid & 0xf0000000) != 0xf0000000) objId += uid >> 28;
	for (s32 i = 0; i < 10; ++i) {
		Hero *hero = g_Hero[i];
		if (hero) numPlayers += countConnectedHero(hero);
	}
	u32 target = objId % numPlayers;
	s32 i;
	for (i = 0; i < 10; ++i) {
		Hero *hero = g_Hero[i];
		if (hero && isConnected(hero)) {
			++playerCnt;
			if (playerCnt == target) break;
		}
	}
	return g_Hero[i]->pNetPlayer->netClientIndex;
}

JUNK_ASM(func_0053FEA8, "\taddiu $29, $29, 0x10\n\tnop\n");

GAME_SECTION(Update___dupe108) void Update(guberMoby_t *self)
{
	if (!self->pMoby) return;
	if (self->pNetUpdateFunc) ((void (*)(MobyInstance *))self->pNetUpdateFunc)(self->pMoby);
	if (!self->enableAutoMigrateMaster || self->State == 2 || g_nwInfo.NetFrameTime <= sLastPlayerDroppedTime + 3000) return;
	if (self->masterHandler == -1) self->masterHandler = GetMasterHandler(self);
	s64 handleUpdate = true;
	if (*gNumLocalHeroes > 2) handleUpdate = (s32)((((s32)self->pMoby >> 8) ^ worldUpdateTime) & 15) == 0;
	if (!handleUpdate || self->masterHandler != g_nwInfo.MyClientIndex) return;
	if (g_nwInfo.NetFrameTime <= self->lastMasterMigrateTime + 3000 && self->assignedMaster != -1) return;
	float bestScore, currentMasterScore;
	s32 bestMaster = GetBestMaster(self, bestScore, currentMasterScore);
	if (self->assignedMaster == -1 && bestMaster != -1) {
		MakeNewMasterEvent(self, bestMaster, self->messageNum, g_nwInfo.MyClientIndex);
		self->assignedMaster = bestMaster;
		++self->messageNum;
		self->lastAssignedTransferMaster = -1;
	} else if (self->assignedMaster != -1 && bestMaster == -1) {
		MakeNewNoMasterEvent(self, self->messageNum, g_nwInfo.MyClientIndex);
		self->assignedMaster = bestMaster;
		++self->messageNum;
		self->lastAssignedTransferMaster = bestMaster;
	} else if (self->assignedMaster != bestMaster && self->assignedMaster != -1 && bestMaster != -1 &&
		currentMasterScore > gNetMobyKeepMasterScore && (bestScore < gNetMobyKeepMasterScore || bestScore < currentMasterScore * 0.5f)) {
		MakeNewTransferMasterEvent(self, bestMaster, self->messageNum, g_nwInfo.MyClientIndex);
		self->lastAssignedTransferMaster = self->assignedMaster;
		self->assignedMaster = bestMaster;
		++self->messageNum;
	}
}

float gNetMobyPlayerAllyPenalty __asm__("D_220DE8") GAME_GP_DATA = 0;
float gNetMobyPlayerDeadPenalty __asm__("D_220DEC") GAME_GP_DATA = 0;
float gNetMobyPlayerInVehiclePenalty __asm__("D_220DF0") GAME_GP_DATA = 0;

GAME_SECTION(GetBestMaster) s32 GetBestMaster(guberMoby_t *self, float &bestScore, float &currentMasterScore)
{
	s32 bestMaster = -1;
	float updateDist = self->pMoby->updateDist;
	if (self->pMoby->updateDist == 0xff) updateDist = 1024.0f;
	float reqDistSqr = updateDist * updateDist;
	bestScore = updateDist + 1.0f;
	currentMasterScore = updateDist + 1.0f;
	for (s32 i = 0; i < 10; ++i) {
		Hero *pHero = g_Hero[i];
		if (!pHero) continue;
		MobyInstance *pMoby = self->pMoby;
		s128 one, delta, acc;
		float dist;
		s128 lenSq[1];
		VU0_OP("vmaxw.xyzw %0, vf0, vf0w" : "=j"(one));
		VU0_OP("vsub.xyz %0, %1, %2" : "=j"(delta) : "j"(pHero->pos.v), "j"(pMoby->pos.v) : "memory");
		VU0_OP("vmul.xyzw %0, %0, %0" : "+j"(delta));
		VU0_OP("vadday.x ACC, %1, %1y" : "=j"(acc) : "j"(delta));
		VU0_OP("vmaddz.x %0, %1, %0z" : "+j"(delta) : "j"(one), "j"(acc));
		s128 bits;
		VU0_OP("qmfc2.ni %0, %1" : "=r"(bits) : "j"(delta) : "memory");
		dist = vecLowFloat(bits);
		lenSq[0] = delta;
		if (dist < reqDistSqr) {
			float distance = fastSqrt(dist);
			float score = distance;
			if (pHero->mpTeam == 0 && (pMoby->triggers & 0x10))
				score += gNetMobyPlayerAllyPenalty;
			else if (pHero->mpTeam == 1 && (self->pMoby->triggers & 8))
				score += gNetMobyPlayerAllyPenalty;
			if (pHero->stateType == HERO_TYPE_DEATH) score += gNetMobyPlayerDeadPenalty;
			if (pHero->pVehicle) score += gNetMobyPlayerInVehiclePenalty;
			if (score > updateDist) score = updateDist;
			if (i == self->assignedMaster) currentMasterScore = score;
			if (score < bestScore) {
				bestScore = score;
				bestMaster = i;
			}
		}
	}
	if ((u32)bestMaster < 10 && g_Hero[bestMaster] && isConnected(g_Hero[bestMaster]))
		bestMaster = g_Hero[bestMaster]->pNetPlayer->netClientIndex;
	else bestMaster = -1;
	return bestMaster;
}

GAME_SECTION(HandleEvent___dupe3) void HandleEvent(guberMoby_t *self, guberEvent_t *event)
{
	if (self == pNetMobyClassEventHandler) {
		HandleClassEvent(self, event);
	} else {
		mobyfuncs *funcs = GetMobyFunctions(self->pMoby);
		((void (*)(MobyInstance *, guberEvent_t *))funcs->handleEvent)(self->pMoby, event);
	}
}

static inline void eventRead(guberEvent_t *event, char *value, u32 size)
{
	read(event, value, size);
}

GAME_SECTION(HandleClassEvent) void HandleClassEvent(guberMoby_t *self, guberEvent_t *event)
{
	switch (event->netEvent.eventID) {
	case 0: {
		u32 newUid, parentUid;
		s16 oClass, pvarSize;
		eventRead(event, (char *)&newUid, 4);
		eventRead(event, (char *)&oClass, 2);
		eventRead(event, (char *)&pvarSize, 2);
		eventRead(event, (char *)&parentUid, 4);
		guberMoby_t *pNetMoby = SpawnInit(oClass, pvarSize, newUid, 0, true);
		pNetMoby->masterHandler = event->netEvent.originClientIdx;
		((void (*)(guberMoby_t *, guberEvent_t *))((void **)pNetMoby->__vtable)[5])(pNetMoby, event);
		Guber *pParent = GetObject(parentUid);
		if (pParent) ((void (*)(Guber *, Guber *))((void **)pParent->__vtable)[6])(pParent, pNetMoby);
		break;
	}
	case 1: {
		s32 UID;
		u8 msgNum, reqClient;
		eventRead(event, (char *)&UID, 4);
		eventRead(event, (char *)&msgNum, 1);
		eventRead(event, (char *)&reqClient, 1);
		guberMoby_t *pNetMoby = (guberMoby_t *)GetObject(UID);
		if (pNetMoby && ((pNetMoby->UID & kGidObjectTypeMask) >> kGidObjectTypeShift) == 6 && pNetMoby->State != 2)
			OnBecomeMasterEvent(pNetMoby, msgNum, reqClient);
		break;
	}
	case 2: {
		s32 UID;
		u8 msgNum, reqClient;
		eventRead(event, (char *)&UID, 4);
		eventRead(event, (char *)&msgNum, 1);
		eventRead(event, (char *)&reqClient, 1);
		guberMoby_t *pNetMoby = (guberMoby_t *)GetObject(UID);
		if (pNetMoby && ((pNetMoby->UID & kGidObjectTypeMask) >> kGidObjectTypeShift) == 6 && pNetMoby->State != 2)
			OnNoMasterEvent(pNetMoby, msgNum, reqClient);
		break;
	}
	case 3: {
		s32 UID;
		u8 newMasterClientIdx, msgNum, reqClient;
		eventRead(event, (char *)&UID, 4);
		eventRead(event, (char *)&newMasterClientIdx, 1);
		eventRead(event, (char *)&msgNum, 1);
		eventRead(event, (char *)&reqClient, 1);
		guberMoby_t *pNetMoby = (guberMoby_t *)GetObject(UID);
		if (pNetMoby && ((pNetMoby->UID & kGidObjectTypeMask) >> kGidObjectTypeShift) == 6 && pNetMoby->State != 2)
			OnTransferMasterEvent(pNetMoby, newMasterClientIdx, msgNum, reqClient);
		break;
	}
	case 4: {
		u8 oldHandler, newHandler;
		eventRead(event, (char *)&oldHandler, 1);
		eventRead(event, (char *)&newHandler, 1);
		for (s32 i = 0; i < 512; ++i) {
			guberMoby_t *pNetMoby = &GuberMoby::ObjectMemory[i];
			if (!pNetMoby->enableAutoMigrateMaster) continue;
			if (pNetMoby->masterHandler == oldHandler) {
				pNetMoby->MasterHostId = -1;
				pNetMoby->currentMaster = -1;
				pNetMoby->assignedMaster = -1;
				pNetMoby->lastMessageNum = 0;
				pNetMoby->messageNum = 1;
				pNetMoby->masterHandler = newHandler;
			} else if (pNetMoby->assignedMaster == oldHandler) {
				pNetMoby->MasterHostId = -1;
				pNetMoby->currentMaster = -1;
				pNetMoby->assignedMaster = -1;
			}
		}
		break;
	}
	}
}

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

GAME_SECTION(MakeNewTransferMasterEvent) void MakeNewTransferMasterEvent(guberMoby_t *self, s32 newClientIdx, u8 msgNum, u8 reqClient)
{
	u8 client = newClientIdx;
	guberEvent_t *event = CreateEvent(pNetMobyClassEventHandler, 3, 0, 0);
	event->netSendTo = self->assignedMaster;
	write(event, self->UID);
	write(event, client);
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

JUNK_ASM(func_00540A90, "\taddiu $29, $29, 0x20\n\tnop\n\taddiu $29, $29, 0x20\n\tnop\n\taddiu $29, $29, 0x20\n\tnop\n");

GAME_SECTION(GetMoby___dupe3) MobyInstance *GetMoby(guberMoby_t *self)
{
	return self->pMoby;
}

GAME_SECTION(FriendlyToTeam___dupe3) bool FriendlyToTeam(guberMoby_t *pMoby, s32 team)
{
	s32 ownTeam = pMoby->teamNum;
	register bool result __asm__("$4") = false;
	if (ownTeam != 10) {
		register s16 equal __asm__("$2") = ownTeam == team;
		result = equal;
	}
	return result;
}

GAME_SECTION(GetTeam___dupe4) s32 GetTeam(guberMoby_t *self)
{
	return self->teamNum;
}

JUNK_ASM(func_00540AE0, "\tsw $2, -0x4000($28)\n\tnop\n\tdaddu $2, $0, $0\n\tnop\n\tsw $5, -0x4000($28)\n\tnop\n\taddiu $29, $29, 0x100\n\tnop\n\taddiu $29, $29, 0x10\n\tnop\n\taddiu $29, $29, 0x80\n\tnop\n\taddiu $29, $29, 0x10\n\tnop\n\taddiu $29, $29, 0x40\n\tnop\n\tnop\n\tnop\n\tsw $2, 0x1d8($4)\n\tnop\n\taddiu $29, $29, 0x60\n\tnop\n\taddiu $29, $29, 0x50\n\tnop\n");
