#include "common.h"
#include "game_section.h"
#include "behaviors.h"

GAME_SECTION(ValidateExistance) bool iBehavior_ValidateExistance(iBehavior *behavior)
{
	return IsObjectIdInUse(Engine_GetCurrentCanvas(Engine_GetInstance()), behavior->m_object_to_mod);
}

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/ige/behaviors/iBehavior", func_004FEE30);

GAME_SECTION(_iObject) void iBehavior_Destroy(iBehavior *behavior, int flags)
{
	behavior->__vtable = &__vt_7iObject;

	if ((flags & 1) != 0) {
		__builtin_delete(behavior, flags & 1);
	}
}
