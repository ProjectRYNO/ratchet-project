#include "common.h"
#include "game_section.h"
#include "gui.h"

void Free___dupe2(ConstantBlockSizeMemoryManager *manager, void **ptr) __asm__("Free___dupe2");
GAME_SECTION(Free___dupe2) void Free___dupe2(ConstantBlockSizeMemoryManager *manager, void **ptr)
{
	*ptr = manager->mFreeList;
	manager->mFreeList = ptr;
	manager->mCurrentlyAllocated = manager->mCurrentlyAllocated - 1;
}

JUNK_ASM(func_004EED98,
	"\taddiu $29,$29,0x10\n"
	"\tnop\n"
	"\taddiu $29,$29,0x90\n"
	"\tnop\n"
	"\tsq $0,0x20($5)\n"
	"\tnop\n"
	"\tsh $3,0xB6($5)\n"
	"\tnop\n"
	"\taddiu $29,$29,0x10\n"
	"\tnop\n"
	"\taddiu $29,$29,0x20\n"
);
