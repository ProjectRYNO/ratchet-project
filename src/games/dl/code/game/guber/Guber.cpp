#include "common.h"
#include "game_section.h"
#include "Guber.h"
#include "Master.h"
#include "Vehicle.h"
#include "../mobyutil.h"
#include "../mobyupd.h"

Hero *GB_GetHeroFromUID(u32 uid) __asm__("GB_GetHeroFromUID");
VehicleBase *GB_GetVehicleFromUID(u32 uid) __asm__("GB_GetVehicleFromUID");
mobyfuncs *GetMobyFunctions(MobyInstance *moby) __asm__("GetMobyFunctions");
typedef void (*guberInitInstance_t)(Guber *);

GAME_SECTION(GetObject___dupe2) Guber *GetObject(u32 uid)
{
	if (uid == 0xffffffff) return 0;
	s32 object_type = (uid >> 24) & 15;
	s32 object_index = uid & 0xfff;
	if (object_type == 0) return GB_GetHeroFromUID(uid);
	if (object_type == 2) return GB_GetVehicleFromUID(uid);
	Guber *object = (Guber *)((char *)ObjectMemory[object_type] + object_index * kObjectSizes[object_type]);
	if (object->UID == uid && object->State != 2) return object;
	for (object = ObjectList[0][object_type]; object; object = object->pNext) {
		if (object->UID == uid && object->State != 2) return object;
	}
	return 0;
}

GAME_SECTION(ReserveObject) u32 ReserveObject(s32 object_type, s32 creator_id)
{
	Guber *&free_list = ObjectList[1][object_type];
	s32 host_id = LocalHostId;
	if (creator_id != -1) host_id = creator_id;
	u32 uid;
	if (!free_list) uid = 0xffffffff;
	else uid = NewUniqueId(object_type, host_id, ((s32)free_list - (s32)ObjectMemory[object_type]) / kObjectSizes[object_type]);
	return uid;
}

GAME_SECTION(CreateReservedObject) Guber *CreateReservedObject(u32 uid, s32 master_id)
{
	s32 object_type = (uid >> 24) & 15;
	Guber *&free_list = ObjectList[1][object_type];
	Guber *object = free_list;
	Guber *&active_list = ObjectList[0][object_type];
	if (object) {
		free_list = object->pNext;
		free_list->pPrev = 0;
		object->pPrev = 0;
		object->pNext = active_list;
		if (active_list) active_list->pPrev = object;
		active_list = object;
		object->State = 1;
		object->UID = uid;
		object->MasterHostId = master_id;
		((guberInitInstance_t *)object->__vtable)[2](object);
		if (LocalHostId != -1 && master_id == LocalHostId) CreateMaster(object, true);
		return object;
	}
	return 0;
}

GAME_SECTION(GetUID) u32 GetUID(MobyInstance *moby)
{
	Guber *object = GetObject(moby);
	if (object) return object->UID;
	return 0xffffffff;
}

GAME_SECTION(GetObject___dupe3) Guber *GetObject(MobyInstance *moby)
{
	if (!moby) return 0;
	mobyfuncs *functions = GetMobyFunctions(moby);
	return ((Guber *(*)(MobyInstance *))functions->getMpObject)(moby);
}

GAME_SECTION(SetMobyObjectPtrToMe) void SetMobyObjectPtrToMe(Guber *object, MobyInstance *moby)
{
	moby->netObject = object;
}

GAME_SECTION(NewUniqueId) u32 NewUniqueId(s32 object_type, s32 host_id, s32 instance_index)
{
	s16 count = ObjectIndexUsageCount[object_type][instance_index]++;
	return (object_type << 24) | (host_id << 28) | (instance_index & 0xfff) | ((count << 12) & 0xfff000);
}

GAME_SECTION(NotifyChildSpawned) void NotifyChildSpawned(Guber *object, Guber *child) {}

GAME_SECTION(GetTeam) s32 GetTeam(Guber *object) { return 10; }

GAME_SECTION(InitInstance___dupe2) void InitInstance(Vehicle *vehicle) {}

GAME_SECTION(Update___dupe107) void Update(Vehicle *vehicle) {}
