#include "common.h"
#include "game_section.h"
#include "Guber.h"
#include "Master.h"
#include "../mobyutil.h"
#include "../mobyupd.h"

Guber *GB_GetHeroFromUID(u32 uid) __asm__("GB_GetHeroFromUID");
Guber *GB_GetVehicleFromUID(u32 uid) __asm__("GB_GetVehicleFromUID");
mobyfuncs *GetMobyFunctions(MobyInstance *moby) __asm__("GetMobyFunctions");
typedef void (*guberInitInstance_t)(Guber *);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Guber", GetObject___dupe2);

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

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Guber", CreateReservedObject);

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
