#include "common.h"
#include "game_section.h"
#include "Master.h"

typedef void (*masterMethod_t)(master_t *);

GAME_SECTION(GetMaster) master_t *GetMaster(u32 uid)
{
	s32 object_type = (uid & kGidObjectTypeMask) >> kGidObjectTypeShift;
	s32 object_index = (uid & kGidObjectIdxMask) >> kGidObjectIdxShift;
	master_t *master = (master_t *)((char *)MasterMemory[object_type] + object_index * kMasterSizes[object_type]);
	if (master->UID == uid) return master;
	for (master = MasterList[0][object_type]; master; master = master->pNext) {
		if (master->UID == uid) return master;
	}
	return 0;
}

JUNK_ASM(func_00511448, "\taddiu $29, $29, 0x10\n\tnop\n");

GAME_SECTION(CreateMaster) master_t *CreateMaster(Guber *object, bool send_create_msg)
{
	s32 object_type = (object->UID & kGidObjectTypeMask) >> kGidObjectTypeShift;
	master_t *&free_list = MasterList[1][object_type];
	master_t *master = free_list;
	master_t *&active_list = MasterList[0][object_type];
	if (master) {
		free_list = master->pNext;
		free_list->pPrev = 0;
		master->pPrev = 0;
		master->pNext = active_list;
		if (active_list) active_list->pPrev = master;
		active_list = master;
		master->UID = object->UID;
		((masterMethod_t *)master->__vtable)[3](master);
		if (send_create_msg) ((masterMethod_t *)master->__vtable)[2](master);
		return master;
	}
	return 0;
}

GAME_SECTION(DeleteMaster) master_t *DeleteMaster(Guber *object)
{
	s32 object_type = (object->UID & kGidObjectTypeMask) >> kGidObjectTypeShift;
	master_t *master = GetMaster(object->UID);
	if (!master) return 0;
	master_t *next_master = master->pNext;
	master_t *&free_list = MasterList[1][object_type];
	master_t *&active_list = MasterList[0][object_type];
	if (master->pPrev) master->pPrev->pNext = master->pNext;
	if (master->pNext) master->pNext->pPrev = master->pPrev;
	if (active_list == master) active_list = master->pNext;
	master->pPrev = 0;
	u32 invalid = 0xffffffff;
	master_t *head = free_list;
	master->UID = invalid;
	master->pNext = head;
	if (free_list) free_list->pPrev = master;
	free_list = master;
	return next_master;
}

JUNK_ASM(func_005115E8, "\taddiu $29, $29, 0x20\n\tnop\n\taddiu $29, $29, 0x10\n\tnop\n\taddiu $29, $29, 0x10\n\tnop\n\tsltu $2, $0, $2\n\tnop\n");
