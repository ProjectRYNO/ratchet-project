#include "common.h"
#include "game_section.h"
#include "behaviors.h"

GAME_SECTION(ValidateExistance) bool iBehavior_ValidateExistance(iBehavior *behavior)
{
	return IsObjectIdInUse(Engine_GetCurrentCanvas(Engine_GetInstance()), behavior->m_object_to_mod);
}

// D21: Unreferenced instruction fragments following a return or tail jump.
JUNK_ASM(func_004FEE30,
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n");

GAME_SECTION(_iObject) void iBehavior_Destroy(iBehavior *behavior, int flags)
{
	behavior->__vtable = &__vt_7iObject;

	if ((flags & 1) != 0) {
		__builtin_delete(behavior, flags & 1);
	}
}
