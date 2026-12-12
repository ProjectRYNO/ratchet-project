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

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Master", func_00511448);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Master", CreateMaster);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Master", DeleteMaster);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Master", func_005115E8);
