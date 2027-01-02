#include "common.h"
#include "game_section.h"
#include "../core/core.h"

GAME_SECTION(Lockable) Lockable *Lockable_Lockable(Lockable *lockable)
{
	lockable->mLockerId = 0;
	return lockable;
}

// D21: Unreferenced instruction fragments following a return or tail jump.
JUNK_ASM(func_00510BC8,
	"\taddiu $2, $0, 0x1\n"
	"\tnop\n");

GAME_SECTION(IsLocked) bool IsLocked(Lockable *lockable)
{
	return lockable->mLockerId != 0;
}

// D21: Unreferenced instruction fragments following a return or tail jump.
JUNK_ASM(func_00510BE0,
	"\taddiu $2, $0, 0x1\n"
	"\tnop\n");
