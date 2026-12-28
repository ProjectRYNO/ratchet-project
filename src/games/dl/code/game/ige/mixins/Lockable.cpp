#include "common.h"
#include "game_section.h"
#include "../core/core.h"

GAME_SECTION(Lockable) Lockable *Lockable_Lockable(Lockable *lockable)
{
	lockable->mLockerId = 0;
	return lockable;
}

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/ige/mixins/Lockable", func_00510BC8);

GAME_SECTION(IsLocked) bool IsLocked(Lockable *lockable)
{
	return lockable->mLockerId != 0;
}

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/ige/mixins/Lockable", func_00510BE0);
